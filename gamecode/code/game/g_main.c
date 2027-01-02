// Copyright (C) 1999-2000 Id Software, Inc.
//

#include "g_local.h"
#include "g_admin.h"
#include "bg_help.h"	// RWA: cnq3-style game help text

level_locals_t	level;

typedef struct {
	vmCvar_t	*vmCvar;
	const char	*cvarName;
	const char	*defaultString;
	int			cvarFlags;
	int			modificationCount;	// for tracking changes
	qboolean	trackChange;		// track this variable, and announce if changed
	qboolean	teamShader;			// track and if changed, update shader state
} cvarTable_t;

gentity_t		g_entities[MAX_GENTITIES];
gclient_t		g_clients[MAX_CLIENTS];

void G_ItemReplaced( gentity_t *ent );
void G_RegisterWeapon( void );
qboolean G_RemoveAmmo( gitem_t *item );
qboolean G_RemoveItem( gitem_t *item );
qboolean G_RemovePowerup( gitem_t *item );
void G_SetInfiniteAmmo ( gclient_t *client );
void Hook_Fire( gentity_t *ent );

#define DECLARE_G_CVAR
	#include "g_cvar.h"
#undef DECLARE_G_CVAR

static cvarTable_t gameCvarTable[] = {
	// noset vars
	{ NULL, "gamename", GAMEVERSION , CVAR_SERVERINFO | CVAR_ROM, 0, qfalse  },
	{ NULL, "gamedate", __DATE__ , CVAR_ROM, 0, qfalse  },

#define G_CVAR_LIST
	#include "g_cvar.h"
#undef G_CVAR_LIST

};


static void G_InitGame( int levelTime, int randomSeed, int restart );
static void G_RunFrame( int levelTime );
static void G_ShutdownGame( int restart );
static void CheckExitRules( void );
static void SendScoreboardMessageToAllClients( void );

// extension interface
#ifdef Q3_VM
qboolean (*trap_GetValue)( char *value, int valueSize, const char *key );
void (*trap_Cvar_SetHelp)( const char *var_name, const char *help );	// RWA
void (*trap_Cmd_SetHelp)( const char *cmd_name, const char *help );	// RWA
int (*trap_RWA_Admin)( int op, int a1, int a2, const char *s1, const char *s2, char *out, int outSize );	// RWA
#else
int dll_com_trapGetValue;
int dll_trap_Cvar_SetHelp;	// RWA
int dll_trap_Cmd_SetHelp;	// RWA
int dll_trap_RWA_Admin;	// RWA
#endif

int	svf_self_portal2;
int	svf_rwa_teammate_pvs;	// RWA: engine flag for teammate through-wall snapshots

/*
================
vmMain

This is the only way control passes into the module.
This must be the very first function compiled into the .q3vm file
================
*/
DLLEXPORT intptr_t vmMain( int command, int arg0, int arg1, int arg2 ) {
	switch ( command ) {
	case GAME_INIT:
		G_InitGame( arg0, arg1, arg2 );
		return 0;
	case GAME_SHUTDOWN:
		G_ShutdownGame( arg0 );
		return 0;
	case GAME_CLIENT_CONNECT:
		return (intptr_t)ClientConnect( arg0, arg1, arg2 );
	case GAME_CLIENT_THINK:
		if ( G_Mode()->multitourney && arg0 >= 0 && arg0 < MAX_CLIENTS ) { G_MT_LinkGameId( g_entities[arg0].rwaGameId ); }	// RWA
		ClientThink( arg0 );
		G_MT_LinkGameId( RWA_MT_GAMEID_ANY );	// RWA
		return 0;
	case GAME_CLIENT_USERINFO_CHANGED:
		ClientUserinfoChanged( arg0 );
		G_MT_LinkGameId( RWA_MT_GAMEID_ANY );	// RWA
		return 0;
	case GAME_CLIENT_DISCONNECT:
		if ( G_Mode()->multitourney && arg0 >= 0 && arg0 < MAX_CLIENTS ) { G_MT_LinkGameId( g_entities[arg0].rwaGameId ); }	// RWA
		ClientDisconnect( arg0 );
		G_MT_LinkGameId( RWA_MT_GAMEID_ANY );	// RWA
		return 0;
	case GAME_CLIENT_BEGIN:
		if ( G_Mode()->multitourney && arg0 >= 0 && arg0 < MAX_CLIENTS ) { G_MT_LinkGameId( level.clients[arg0].sess.rwaGameId ); }	// RWA
		ClientBegin( arg0 );
		G_MT_LinkGameId( RWA_MT_GAMEID_ANY );	// RWA
		return 0;
	case GAME_CLIENT_COMMAND:
		if ( G_Mode()->multitourney && arg0 >= 0 && arg0 < MAX_CLIENTS ) { G_MT_LinkGameId( g_entities[arg0].rwaGameId ); }	// RWA
		ClientCommand( arg0 );
		G_MT_LinkGameId( RWA_MT_GAMEID_ANY );	// RWA
		return 0;
	case GAME_RUN_FRAME:
		G_RunFrame( arg0 );
		return 0;
	case GAME_CONSOLE_COMMAND:
		return ConsoleCommand();
	case BOTAI_START_FRAME:
		return BotAIStartFrame( arg0 );
	}

	return -1;
}


void QDECL G_Printf( const char *fmt, ... ) {
	va_list		argptr;
	char		text[BIG_INFO_STRING];
	int			len;

	va_start( argptr, fmt );
	len = ED_vsprintf( text, fmt, argptr );
	va_end( argptr );

	text[4095] = '\0'; // truncate to 1.32b/c max print buffer size

	trap_Print( text );
}


void G_BroadcastServerCommand( int ignoreClient, const char *command ) {
	int i;
	for ( i = 0; i < level.maxclients; i++ ) {
		if ( i == ignoreClient )
			continue;
		if ( level.clients[ i ].pers.connected == CON_CONNECTED ) {
			trap_SendServerCommand( i, command );
		}
	}
}


void QDECL G_Error( const char *fmt, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start( argptr, fmt );
	ED_vsprintf( text, fmt, argptr );
	va_end( argptr );

	trap_Error( text );
}


/*
================
G_FindTeams

Chain together all entities with a matching team field.
Entity teams are used for item groups and multi-entity mover groups.

All but the first will have the FL_TEAMSLAVE flag set and teammaster field set
All but the last will have the teamchain field set to the next one
================
*/
void G_FindTeams( void ) {
	gentity_t	*e, *e2;
	int		i, j;
	int		c, c2;

	c = 0;
	c2 = 0;
	for ( i=MAX_CLIENTS, e=g_entities+i ; i < level.num_entities ; i++,e++ ){
		if (!e->inuse)
			continue;
		if (!e->team)
			continue;
		if (e->flags & FL_TEAMSLAVE)
			continue;
		e->teammaster = e;
		c++;
		c2++;
		for (j=i+1, e2=e+1 ; j < level.num_entities ; j++,e2++)
		{
			if (!e2->inuse)
				continue;
			if (!e2->team)
				continue;
			if (e2->flags & FL_TEAMSLAVE)
				continue;
			if ( G_Mode()->multitourney && e->rwaGameId != e2->rwaGameId )	// RWA
				continue;
			if (!strcmp(e->team, e2->team))
			{
				c2++;
				e2->teamchain = e->teamchain;
				e->teamchain = e2;
				e2->teammaster = e;
				e2->flags |= FL_TEAMSLAVE;

				// make sure that targets only point at the master
				if ( e2->targetname ) {
					e->targetname = e2->targetname;
					e2->targetname = NULL;
				}
			}
		}
	}

	G_Printf ("%i teams with %i entities\n", c, c2);
}


/*
=================
G_TeamIconExists

RWA: a custom team name (g_redteam / g_blueteam) only remaps the TA team
banners when team_icon/<name>_<color> art is installed; otherwise the map
keeps its own banners.
=================
*/
static qboolean G_TeamIconExists( const char *base ) {	// RWA
	fileHandle_t	f;
	static const char *ext[] = { ".tga", ".jpg", ".png" };
	int				i;

	for ( i = 0; i < 3; i++ ) {
		if ( trap_FS_FOpenFile( va( "%s%s", base, ext[i] ), &f, FS_READ ) >= 0 && f ) {
			trap_FS_FCloseFile( f );
			return qtrue;
		}
	}
	return qfalse;
}

void G_RemapTeamShaders( void ) {
#ifdef MISSIONPACK
	char string[1024];
	float f = level.time * 0.001;

    if( g_redteam.string[0] != '\0' && G_TeamIconExists( va( "team_icon/%s_red", g_redteam.string ) ) ) {	// RWA: + art check
        Com_sprintf( string, sizeof(string), "team_icon/%s_red", g_redteam.string );
        AddRemap("textures/ctf2/redteam01", string, f);
        AddRemap("textures/ctf2/redteam02", string, f);
        AddRemap("textures/ctf2/redteam03", string, f);
    } else {
        AddRemap("textures/ctf2/redteam01", "textures/ctf2/redteam01", f);
        AddRemap("textures/ctf2/redteam02", "textures/ctf2/redteam02", f);
        AddRemap("textures/ctf2/redteam03", "textures/ctf2/redteam03", f);
    }

    if( g_blueteam.string[0] != '\0' && G_TeamIconExists( va( "team_icon/%s_blue", g_blueteam.string ) ) ) {	// RWA: + art check
        Com_sprintf( string, sizeof(string), "team_icon/%s_blue", g_blueteam.string );
        AddRemap("textures/ctf2/blueteam01", string, f);
        AddRemap("textures/ctf2/blueteam02", string, f);
        AddRemap("textures/ctf2/blueteam03", string, f);
    } else {
        AddRemap("textures/ctf2/blueteam01", "textures/ctf2/blueteam01", f);
        AddRemap("textures/ctf2/blueteam02", "textures/ctf2/blueteam02", f);
        AddRemap("textures/ctf2/blueteam03", "textures/ctf2/blueteam03", f);
    }

    trap_SetConfigstring(CS_SHADERSTATE, BuildShaderStateConfig());
#endif
}


/*
=================
G_RegisterCvars
=================
*/

/* RWA: acronyms in, numbers stored. Arena type is enforced when present. */
int G_GametypeForName( const char *s ) { /* RWA-GT: acronym -> GT_ number */
	char buf[32];
	int i, n;
	static const char *names[] = {
		"ffa", "duel", "tourney", "tournament", "1v1",
		"sp", "tdm", "team", "ctf",
#ifdef MISSIONPACK
		"1fctf", "oneflag",
		"overload", "ovld", "obelisk",
		"harvester", "harvest", "harv",
#endif
	};
	static const int gts[] = {
		GT_FFA, GT_TOURNAMENT, GT_TOURNAMENT, GT_TOURNAMENT, GT_TOURNAMENT,
		GT_SINGLE_PLAYER, GT_TEAM, GT_TEAM, GT_CTF,
#ifdef MISSIONPACK
		GT_1FCTF, GT_1FCTF,
		GT_OBELISK, GT_OBELISK, GT_OBELISK,
		GT_HARVESTER, GT_HARVESTER, GT_HARVESTER,
#endif
	};

	if ( !s || !s[0] ) {
		return -1;
	}
	Q_strncpyz( buf, s, sizeof( buf ) );
	Q_strlwr( buf );
	for ( i = 0; i < (int)ARRAY_LEN( names ); i++ ) {
		if ( !Q_stricmp( buf, names[i] ) ) {
			return gts[i];
		}
	}
	/* RWA-GT: "1fctf" is not 1. Only a whole-token number counts. */
	n = buf[0] ? 1 : 0;
	for ( i = 0; buf[i]; i++ ) {
		if ( buf[i] < '0' || buf[i] > '9' ) {
			n = 0;
			break;
		}
	}
	if ( n ) {
		n = atoi( buf );
		if ( n < 0 || n >= GT_MAX_GAME_TYPE ) {	// RWA: 2 (single player) is accepted too
			return -1;
		}
		return n;
	}
	return -1;
}

const char *G_NameForGametype( int gt ) {
	switch ( gt ) {
	case GT_FFA:           return "FFA";
	case GT_TOURNAMENT:    return "DUEL";
	case GT_SINGLE_PLAYER: return "SP";
	case GT_TEAM:          return "TDM";
	case GT_CTF:           return "CTF";
#ifdef MISSIONPACK
	case GT_1FCTF:         return "1FCTF";
	case GT_OBELISK:       return "OVERLOAD";
	case GT_HARVESTER:     return "HARVESTER";
#endif
	default:               return "?";
	}
}

void G_NormalizeGametype( void ) { /* RWA-GT */
	int gt;
	char num[16];
	gt = G_GametypeForName( g_gametype.string );
	if ( gt < 0 ) {
		G_Printf( "unknown g_gametype \"%s\", defaulting to FFA\n", g_gametype.string );
		gt = GT_FFA;
	}
	// RWA: single player needs the local client and its UI; a dedicated server runs FFA instead
	if ( gt == GT_SINGLE_PLAYER && g_dedicated.integer ) {
		G_Printf( "single player is not available on a dedicated server, using FFA\n" );
		gt = GT_FFA;
	}
	Com_sprintf( num, sizeof( num ), "%d", gt );
	/* RWA: already a matching number — do not Cvar_Set, or a pending
	   CVAR_LATCH from a passed g_gametype vote would be overwritten. */
	if ( g_gametype.integer == gt && !Q_stricmp( g_gametype.string, num ) ) {
		return;
	}
	trap_Cvar_Set( "g_gametype", num );
	trap_Cvar_Update( &g_gametype );
	G_Printf( "gametype: %s (%d)\n", G_NameForGametype( gt ), gt );
}

/* RWA: name of the mode running on this map ("" = none, e.g. Overload) */
static char g_modeCurrent[32];

const char *G_CurrentModeName( void ) { // RWA
	return g_modeCurrent;
}

/*
=================
G_Mode

RWA: the rules of the running mode. Never NULL: gametypes without a mode
(Overload, Harvester) get bg_modeStock. Every per-mode rule (damage, spawn
loadout, pickups, instagib) is read from here, not from a cvar.
=================
*/
const bg_mode_t *G_Mode( void ) {
	return BG_RulesForMode( g_modeCurrent, g_gametype.integer );
}

/*
=================
G_MaxTeamPlayers

RWA: most players a team may have: the smaller of g_maxTeamPlayers and the
running mode's teamSize rule (2v2: 2, rwa: 3). 0 = no limit.
=================
*/
int G_MaxTeamPlayers( void ) {	// RWA
	int cap = g_maxTeamPlayers.integer > 0 ? g_maxTeamPlayers.integer : 0;	// RWA

	if ( G_Mode()->teamSize > 0 && ( cap <= 0 || G_Mode()->teamSize < cap ) ) {	// RWA: mode rule
		cap = G_Mode()->teamSize;	// RWA
	}
	return cap;	// RWA
}

/*
=================
G_ModeList

RWA: space separated mode names. votableOnly = available and in
server_availableModes; otherwise every available mode.
=================
*/
void G_ModeList( char *buf, int bufSize, qboolean votableOnly ) {
	int i;

	buf[0] = '\0';
	for ( i = 0; i < bg_numModes; i++ ) {
		if ( !bg_modeTable[i].available ) {
			continue;
		}
		if ( votableOnly && !BG_ModeListHas( g_serverAvailModes.string, bg_modeTable[i].name ) ) {
			continue;
		}
		if ( buf[0] ) {
			Q_strcat( buf, bufSize, " " );
		}
		Q_strcat( buf, bufSize, bg_modeTable[i].name );
	}
}

/*
=================
G_ApplyModePresets

RWA: set the mode's preset cvars. Called from G_InitMode only, before the
level starts, so nothing changes in the middle of a match.
=================
*/
static void G_ApplyModePresets( const bg_mode_t *m ) {
	// RWA: only the match limits are cvars; every other rule of the mode is
	// read straight from the mode table (G_Mode()).
	trap_Cvar_Set( "timelimit", va( "%i", m->timelimit ) );
	trap_Cvar_Set( "fraglimit", va( "%i", m->fraglimit ) );
	trap_Cvar_Set( "capturelimit", va( "%i", m->capturelimit ) );
	if ( m->roundBased ) {	// RWA: round-based mode limits
		trap_Cvar_Set( "roundlimit", va( "%i", m->roundLimit ) );
		trap_Cvar_Set( "roundtimelimit", va( "%i", m->roundTimeLimit ) );
		G_Printf( "mode %s: roundlimit %i, roundtimelimit %i, timelimit %i\n",
			m->name, m->roundLimit, m->roundTimeLimit, m->timelimit );
	} else {
		G_Printf( "mode %s: timelimit %i, fraglimit %i, capturelimit %i\n",
			m->name, m->timelimit, m->fraglimit, m->capturelimit );
	}
}

/*
=================
G_InitMode

RWA: work out the running mode on every map load / map_restart.
A pending mode (mode <name>, callvote mode, map <name> <mode>) applies its
presets here if g_gametype matches. Otherwise the previous mode stays if it
still fits g_gametype, else the gametype's default mode is used (no presets).
=================
*/
void G_InitMode( void ) {
	const bg_mode_t *m;
	char pending[MAX_CVAR_VALUE_STRING];

	m = NULL;
	Q_strncpyz( pending, g_modePending.string, sizeof( pending ) );
	if ( pending[0] ) {
		m = BG_ModeForName( pending );
		if ( !m || !m->available ) {
			G_Printf( "mode \"%s\" is not available, ignored\n", pending );
			trap_Cvar_Set( "g_modePending", "" );
			m = NULL;
		} else if ( m->gametype != g_gametype.integer ) {
			// RWA: leave g_modePending. After arenas and pools load,
			// G_FinishPendingMode latches g_gametype and restarts if the
			// map fits (the engine no longer resolves mode names).
			m = NULL;
		} else {
			trap_Cvar_Set( "g_modePending", "" );
			G_ApplyModePresets( m );
		}
	}

	if ( !m ) {
		m = BG_ModeForName( g_mode.string );
		if ( !m || !m->available || m->gametype != g_gametype.integer ) {
			m = BG_DefaultModeForGametype( g_gametype.integer );
		}
	}

	Q_strncpyz( g_modeCurrent, m ? m->name : "", sizeof( g_modeCurrent ) );
	trap_Cvar_Set( "g_mode", g_modeCurrent );
	G_Printf( "mode: %s\n", m ? m->title : "none" );
}

/*
=================
RWA: score-limit and timelimit votes last for the current map only.

rwa_limitState:
  seen adminFrag adminCap adminRound voteBits restoreBits voteFrag voteCap voteRound adminTime voteTime
An admin or vote field is "-" when unset.
Bits: 1 fraglimit, 2 capturelimit, 4 roundlimit, 8 timelimit.
=================
*/
#define RWA_LIM_FRAG	1
#define RWA_LIM_CAP		2
#define RWA_LIM_ROUND	4
#define RWA_LIM_TIME	8

static int limitIgnoreChanges;
static int limitRestart;

static void G_LimitStateRead( int *seen, char *adminF, char *adminC, char *adminR, int *votes, int *restore, char *voteF, char *voteC, char *voteR, char *adminT, char *voteT ) {
	char buf[MAX_CVAR_VALUE_STRING];
	char *tok[11];
	int n, i;
	char *p;

	trap_Cvar_Update( &g_limitState );
	Q_strncpyz( buf, g_limitState.string, sizeof( buf ) );
	for ( i = 0; i < 11; i++ ) {
		tok[i] = "-";
	}
	n = 0;
	p = buf;
	while ( *p && n < 11 ) {
		while ( *p == ' ' ) {
			p++;
		}
		if ( !*p ) {
			break;
		}
		tok[n++] = p;
		while ( *p && *p != ' ' ) {
			p++;
		}
		if ( *p ) {
			*p++ = '\0';
		}
	}
	*seen = atoi( tok[0] );
	Q_strncpyz( adminF, tok[1], 16 );
	Q_strncpyz( adminC, tok[2], 16 );
	Q_strncpyz( adminR, tok[3], 16 );
	*votes = atoi( tok[4] );
	*restore = atoi( tok[5] );
	Q_strncpyz( voteF, tok[6], 16 );
	Q_strncpyz( voteC, tok[7], 16 );
	Q_strncpyz( voteR, tok[8], 16 );
	Q_strncpyz( adminT, tok[9], 16 );
	Q_strncpyz( voteT, tok[10], 16 );
}

static void G_LimitStateWrite( int seen, const char *adminF, const char *adminC, const char *adminR, int votes, int restore, const char *voteF, const char *voteC, const char *voteR, const char *adminT, const char *voteT ) {
	trap_Cvar_Set( "rwa_limitState", va( "%i %s %s %s %i %i %s %s %s %s %s", seen, adminF, adminC, adminR, votes, restore, voteF, voteC, voteR, adminT, voteT ) );
	trap_Cvar_Update( &g_limitState );
}

static void G_SyncLimitCount( vmCvar_t *cv ) {
	int i;
	cvarTable_t *row;

	trap_Cvar_Update( cv );
	for ( i = 0, row = gameCvarTable; i < (int)ARRAY_LEN( gameCvarTable ); i++, row++ ) {
		if ( row->vmCvar == cv ) {
			row->modificationCount = cv->modificationCount;
			return;
		}
	}
}

static void G_SetLimitCvar( const char *name, vmCvar_t *cv, const char *value ) {
	limitIgnoreChanges++;
	trap_Cvar_Set( name, value );
	G_SyncLimitCount( cv );
	limitIgnoreChanges--;
}

static int G_ModeDefaultLimit( int bit ) {
	const bg_mode_t *m = G_Mode();

	if ( bit == RWA_LIM_FRAG ) {
		return m->fraglimit;
	}
	if ( bit == RWA_LIM_CAP ) {
		return m->capturelimit;
	}
	if ( bit == RWA_LIM_TIME ) {
		return m->timelimit;
	}
	return m->roundLimit;
}

static const char *G_RegisteredLimit( int bit ) {
	if ( bit == RWA_LIM_FRAG ) {
		return "20";
	}
	if ( bit == RWA_LIM_CAP ) {
		return "8";
	}
	if ( bit == RWA_LIM_TIME ) {
		return "0";
	}
	return "10";
}

static void G_LimitTarget( int bit, const char **name, vmCvar_t **cv ) {
	if ( bit == RWA_LIM_FRAG ) {
		*name = "fraglimit";
		*cv = &g_fraglimit;
	} else if ( bit == RWA_LIM_CAP ) {
		*name = "capturelimit";
		*cv = &g_capturelimit;
	} else if ( bit == RWA_LIM_TIME ) {
		*name = "timelimit";
		*cv = &g_timelimit;
	} else {
		*name = "roundlimit";
		*cv = &g_roundlimit;
	}
}

static const char *G_AdminLimit( int bit, const char *adminF, const char *adminC, const char *adminR, const char *adminT ) {
	const char *a = adminF;

	if ( bit == RWA_LIM_CAP ) {
		a = adminC;
	}
	if ( bit == RWA_LIM_ROUND ) {
		a = adminR;
	}
	if ( bit == RWA_LIM_TIME ) {
		a = adminT;
	}
	if ( !a[0] || !strcmp( a, "-" ) ) {
		return NULL;
	}
	return a;
}

static const char *G_VotedLimit( int bit, const char *voteF, const char *voteC, const char *voteR, const char *voteT ) {
	const char *a = voteF;

	if ( bit == RWA_LIM_CAP ) {
		a = voteC;
	}
	if ( bit == RWA_LIM_ROUND ) {
		a = voteR;
	}
	if ( bit == RWA_LIM_TIME ) {
		a = voteT;
	}
	if ( !a[0] || !strcmp( a, "-" ) ) {
		return NULL;
	}
	return a;
}

void G_CaptureLimitAdmin( void ) {
	int seen, votes, restore;
	char adminF[16], adminC[16], adminR[16];
	char voteF[16], voteC[16], voteR[16], adminT[16], voteT[16];

	G_LimitStateRead( &seen, adminF, adminC, adminR, &votes, &restore, voteF, voteC, voteR, adminT, voteT );
	if ( seen ) {
		return;
	}
	Q_strncpyz( adminF, "-", sizeof( adminF ) );
	Q_strncpyz( adminC, "-", sizeof( adminC ) );
	Q_strncpyz( adminR, "-", sizeof( adminR ) );
	// RWA: a config value other than the registered default is an admin override
	if ( g_fraglimit.integer != 20 ) {
		Com_sprintf( adminF, sizeof( adminF ), "%i", g_fraglimit.integer );
	}
	if ( g_capturelimit.integer != 8 ) {
		Com_sprintf( adminC, sizeof( adminC ), "%i", g_capturelimit.integer );
	}
	if ( g_roundlimit.integer != 10 ) {
		Com_sprintf( adminR, sizeof( adminR ), "%i", g_roundlimit.integer );
	}
	Q_strncpyz( adminT, "-", sizeof( adminT ) );
	if ( g_timelimit.integer != 0 ) {
		Com_sprintf( adminT, sizeof( adminT ), "%i", g_timelimit.integer );
	}
	G_LimitStateWrite( 1, adminF, adminC, adminR, 0, 0, "-", "-", "-", adminT, "-" );
}

void G_ApplyLimitBaseline( int restart ) {
	int seen, votes, restore;
	char adminF[16], adminC[16], adminR[16];
	char voteF[16], voteC[16], voteR[16], adminT[16], voteT[16];
	int bit;
	const char *admin;
	const char *voted;
	const char *name;
	vmCvar_t *cv;

	G_LimitStateRead( &seen, adminF, adminC, adminR, &votes, &restore, voteF, voteC, voteR, adminT, voteT );
	if ( !seen ) {
		return;
	}

	for ( bit = 1; bit <= 8; bit <<= 1 ) {
		G_LimitTarget( bit, &name, &cv );
		admin = G_AdminLimit( bit, adminF, adminC, adminR, adminT );
		voted = G_VotedLimit( bit, voteF, voteC, voteR, voteT );

		// RWA: map_restart is still this map, so a voted limit stays
		if ( restart && ( votes & bit ) && voted ) {
			G_SetLimitCvar( name, cv, voted );
			continue;
		}
		if ( admin ) {
			G_SetLimitCvar( name, cv, admin );
		} else if ( !restart && ( restore & bit ) ) {
			G_SetLimitCvar( name, cv, va( "%i", G_ModeDefaultLimit( bit ) ) );
		}
	}

	// RWA: mode presets during init are not admin changes
	G_SyncLimitCount( &g_fraglimit );
	G_SyncLimitCount( &g_capturelimit );
	G_SyncLimitCount( &g_roundlimit );
	G_SyncLimitCount( &g_timelimit );

	if ( !restart ) {
		G_LimitStateWrite( seen, adminF, adminC, adminR, 0, 0, "-", "-", "-", adminT, "-" );
	}
}

void G_ShutdownLimitVotes( int restart ) {
	int seen, votes, restore;
	char adminF[16], adminC[16], adminR[16];
	char voteF[16], voteC[16], voteR[16], adminT[16], voteT[16];
	int bit;
	const char *admin;
	const char *name;
	vmCvar_t *cv;

	if ( restart ) {
		return;
	}
	G_LimitStateRead( &seen, adminF, adminC, adminR, &votes, &restore, voteF, voteC, voteR, adminT, voteT );
	if ( !seen || !votes ) {
		return;
	}
	for ( bit = 1; bit <= 8; bit <<= 1 ) {
		if ( !( votes & bit ) ) {
			continue;
		}
		G_LimitTarget( bit, &name, &cv );
		admin = G_AdminLimit( bit, adminF, adminC, adminR, adminT );
		// RWA: put back the admin value, or the registered default, before a
		// config write. The next map then applies the mode default if needed.
		if ( admin ) {
			G_SetLimitCvar( name, cv, admin );
		} else {
			G_SetLimitCvar( name, cv, G_RegisteredLimit( bit ) );
		}
		restore |= bit;
	}
	G_LimitStateWrite( seen, adminF, adminC, adminR, 0, restore, voteF, voteC, voteR, adminT, voteT );
}

qboolean G_ConsoleMapLimit( void ) {
	char cmd[MAX_TOKEN_CHARS];
	char name[32];
	char value[32];
	int seen, votes, restore;
	char adminF[16], adminC[16], adminR[16];
	char voteF[16], voteC[16], voteR[16], adminT[16], voteT[16];
	int bit;
	vmCvar_t *cv;
	const char *cvarName;

	trap_Argv( 0, cmd, sizeof( cmd ) );
	if ( Q_stricmp( cmd, "rwa_maplimit" ) ) {
		return qfalse;
	}
	if ( trap_Argc() < 3 ) {
		return qtrue;
	}
	trap_Argv( 1, name, sizeof( name ) );
	trap_Argv( 2, value, sizeof( value ) );
	if ( !Q_stricmp( name, "fraglimit" ) ) {
		bit = RWA_LIM_FRAG;
	} else if ( !Q_stricmp( name, "capturelimit" ) ) {
		bit = RWA_LIM_CAP;
	} else if ( !Q_stricmp( name, "roundlimit" ) ) {
		bit = RWA_LIM_ROUND;
	} else if ( !Q_stricmp( name, "timelimit" ) ) {
		bit = RWA_LIM_TIME;
	} else {
		return qtrue;
	}
	G_LimitTarget( bit, &cvarName, &cv );
	G_SetLimitCvar( cvarName, cv, value );
	G_LimitStateRead( &seen, adminF, adminC, adminR, &votes, &restore, voteF, voteC, voteR, adminT, voteT );
	votes |= bit;
	if ( bit == RWA_LIM_FRAG ) {
		Q_strncpyz( voteF, value, sizeof( voteF ) );
	} else if ( bit == RWA_LIM_CAP ) {
		Q_strncpyz( voteC, value, sizeof( voteC ) );
	} else if ( bit == RWA_LIM_ROUND ) {
		Q_strncpyz( voteR, value, sizeof( voteR ) );
	} else {
		Q_strncpyz( voteT, value, sizeof( voteT ) );
	}
	G_LimitStateWrite( seen ? seen : 1, adminF[0] ? adminF : "-", adminC[0] ? adminC : "-", adminR[0] ? adminR : "-", votes, restore, voteF, voteC, voteR, adminT[0] ? adminT : "-", voteT );
	return qtrue;
}

static qboolean G_LimitRowChanged( vmCvar_t *cv ) {
	int i;
	cvarTable_t *row;

	for ( i = 0, row = gameCvarTable; i < (int)ARRAY_LEN( gameCvarTable ); i++, row++ ) {
		if ( row->vmCvar == cv ) {
			return row->modificationCount != cv->modificationCount;
		}
	}
	return qfalse;
}

void G_NoteLimitCvarChanges( void ) {
	int seen, votes, restore;
	char adminF[16], adminC[16], adminR[16];
	char voteF[16], voteC[16], voteR[16], adminT[16], voteT[16];
	qboolean changed = qfalse;

	if ( limitIgnoreChanges ) {
		return;
	}
	G_LimitStateRead( &seen, adminF, adminC, adminR, &votes, &restore, voteF, voteC, voteR, adminT, voteT );
	if ( !seen ) {
		return;
	}
	if ( G_LimitRowChanged( &g_fraglimit ) ) {
		Com_sprintf( adminF, sizeof( adminF ), "%i", g_fraglimit.integer );
		votes &= ~RWA_LIM_FRAG;
		restore &= ~RWA_LIM_FRAG;
		changed = qtrue;
	}
	if ( G_LimitRowChanged( &g_capturelimit ) ) {
		Com_sprintf( adminC, sizeof( adminC ), "%i", g_capturelimit.integer );
		votes &= ~RWA_LIM_CAP;
		restore &= ~RWA_LIM_CAP;
		changed = qtrue;
	}
	if ( G_LimitRowChanged( &g_roundlimit ) ) {
		Com_sprintf( adminR, sizeof( adminR ), "%i", g_roundlimit.integer );
		votes &= ~RWA_LIM_ROUND;
		restore &= ~RWA_LIM_ROUND;
		changed = qtrue;
	}
	if ( G_LimitRowChanged( &g_timelimit ) ) {
		Com_sprintf( adminT, sizeof( adminT ), "%i", g_timelimit.integer );
		votes &= ~RWA_LIM_TIME;
		restore &= ~RWA_LIM_TIME;
		changed = qtrue;
	}
	if ( changed ) {
		G_LimitStateWrite( seen, adminF, adminC, adminR, votes, restore, voteF, voteC, voteR, adminT, voteT );
	}
}

static qboolean G_IsScoreLimitVote( const char *part ) {
	while ( *part == ' ' ) {
		part++;
	}
	if ( ( !Q_stricmpn( part, "fraglimit", 9 ) && ( part[9] == ' ' || part[9] == '\0' ) ) ||
		( !Q_stricmpn( part, "capturelimit", 12 ) && ( part[12] == ' ' || part[12] == '\0' ) ) ||
		( !Q_stricmpn( part, "roundlimit", 10 ) && ( part[10] == ' ' || part[10] == '\0' ) ) ||
		( !Q_stricmpn( part, "timelimit", 9 ) && ( part[9] == ' ' || part[9] == '\0' ) ) ) {
		return qtrue;
	}
	return qfalse;
}

void G_MakeScoreLimitVotesTemporary( void ) {
	char src[MAX_CVAR_VALUE_STRING];
	char out[MAX_CVAR_VALUE_STRING];
	char *part;
	char *next;
	int len;

	Q_strncpyz( src, level.voteString, sizeof( src ) );
	out[0] = '\0';
	part = src;
	while ( part ) {
		next = strchr( part, ';' );
		if ( next ) {
			*next++ = '\0';
		}
		if ( out[0] ) {
			Q_strcat( out, sizeof( out ), ";" );
		}
		if ( G_IsScoreLimitVote( part ) ) {
			Q_strcat( out, sizeof( out ), "rwa_maplimit " );
		}
		Q_strcat( out, sizeof( out ), part );
		part = next;
	}
	len = strlen( out );
	if ( len < (int)sizeof( level.voteString ) ) {
		Q_strncpyz( level.voteString, out, sizeof( level.voteString ) );
	}
}

// RWA: called at the end of G_InitGame, after arenas and pools are loaded.
// If g_modePending still needs a different g_gametype (a first-load
// "map <name> <mode>" the engine only stored in the cvar), latch and
// map_restart when the map fits; otherwise drop the pending mode.
static void G_FinishPendingMode( void ) {
	const bg_mode_t *m;
	char pending[MAX_CVAR_VALUE_STRING];

	Q_strncpyz( pending, g_modePending.string, sizeof( pending ) );
	if ( !pending[0] ) {
		return;
	}
	m = BG_ModeForName( pending );
	if ( !m || !m->available ) {
		trap_Cvar_Set( "g_modePending", "" );
		return;
	}
	if ( m->gametype == g_gametype.integer ) {
		return;
	}
	// RWA: devmap loads any existing map and still applies the named mode
	if ( trap_Cvar_VariableIntegerValue( "rwa_devmapLoad" ) <= 0 &&
		!G_MapFitsMode( g_mapname.string, m ) ) {
		G_Printf( "Map %s does not fit mode %s; ignored\n", g_mapname.string, m->name );
		trap_Cvar_Set( "g_modePending", "" );
		return;
	}
	trap_Cvar_Set( "g_gametype", va( "%i", m->gametype ) );
	// RWA: current-map restart — only freeze once the command is queued (H1 / L1)
	G_QueueMapCommand( "map_restart 0\n", g_mapname.string,
		RWA_MAPCMD_SETPENDING | RWA_MAPCMD_LATCHGT );
	G_Printf( "mode %s: g_gametype %i, restarting\n", m->name, m->gametype );
}

/*
=================
G_EnforceDevOnlyCvars

RWA: keep servers consistent. These settings can only differ from their
locked values on a devmap or with developer 1.
=================
*/
typedef struct {
	vmCvar_t	*cvar;
	const char	*name;
	const char	*locked;
} devOnlyCvar_t;	// RWA

extern vmCvar_t bot_rocketjump;
static qboolean g_devOnlyNoted;
static int g_effectiveWarmup;

void G_EnforceDevOnlyCvars( void ) {	// RWA
	static const devOnlyCvar_t locked[] = {
		{ &g_warmup, "g_warmup", "10" },
		{ &server_teleportMissiles, "server_teleportMissiles", "1" },
		{ &bot_rocketjump, "bot_rocketjump", "1" },
		{ &g_forcerespawn, "g_forcerespawn", "20" },
		{ &pmove_fixed, "pmove_fixed", "0" },
		{ &pmove_msec, "pmove_msec", "8" },
		{ &pmove_float, "pmove_float", "1" }
	};
	vmCvar_t	*cv;
	char		changed[256];
	int			i, load, cheats;

	if ( trap_Cvar_VariableIntegerValue( "developer" ) ) {
		return;
	}
	// RWA: the engine sets sv_cheats only after SV_SpawnServer returns
	load = trap_Cvar_VariableIntegerValue( "rwa_devmapLoad" );
	if ( load > 0 ) {
		cheats = 1;
	} else if ( load < 0 ) {
		cheats = 0;
	} else {
		cheats = trap_Cvar_VariableIntegerValue( "sv_cheats" );
	}
	if ( cheats ) {
		return;
	}

	changed[0] = '\0';
	for ( i = 0; i < (int)ARRAY_LEN( locked ); i++ ) {
		cv = locked[i].cvar;
		trap_Cvar_Update( cv );
		if ( strcmp( cv->string, locked[i].locked ) ) {
			trap_Cvar_Set( locked[i].name, locked[i].locked );
			trap_Cvar_Update( cv );
			if ( changed[0] ) {
				Q_strcat( changed, sizeof( changed ), ", " );
			}
			Q_strcat( changed, sizeof( changed ), locked[i].name );
			Q_strcat( changed, sizeof( changed ), " " );
			Q_strcat( changed, sizeof( changed ), locked[i].locked );
		}
	}
	if ( changed[0] && !g_devOnlyNoted ) {
		g_devOnlyNoted = qtrue;
		G_Printf( S_COLOR_YELLOW "Dev-only settings (devmap or developer 1), using locked values: %s\n", changed );
	}
}

void G_RegisterCvars( void ) {
	qboolean remapped = qfalse;
	cvarTable_t *cv;
	int i;

	for ( i = 0, cv = gameCvarTable ; i < ARRAY_LEN( gameCvarTable ) ; i++, cv++ ) {
		trap_Cvar_Register( cv->vmCvar, cv->cvarName,
			cv->defaultString, cv->cvarFlags );
		if ( cv->vmCvar )
			cv->modificationCount = cv->vmCvar->modificationCount;

		if (cv->teamShader) {
			remapped = qtrue;
		}
	}

	if (remapped) {
		G_RemapTeamShaders();
	}

	// RWA: enforce before anything reads the settings
	g_devOnlyNoted = qfalse;
	trap_Cvar_Register( &bot_rocketjump, "bot_rocketjump", "1", 0 );
	G_EnforceDevOnlyCvars();

	// check some things
	G_NormalizeGametype();

	// RWA: remember admin score-limit overrides before mode presets change them
	G_CaptureLimitAdmin();

	// RWA: mode presets go in before anything reads the limits
	G_InitMode();

	// RWA: a score-limit vote lasts only for the map it passed on
	G_ApplyLimitBaseline( limitRestart );

	// RWA: retired settings (step 2 and its follow-up). Rules are hard-coded
	// per mode now. dmflags and g_noSelfDamage stay registered (the engine
	// lists dmflags anyway). The other old rule cvars are no longer registered at
	// all, so a stale config line can't do anything; this only tells the
	// admin once per map load that the line is ignored.
	if ( g_dmflags.integer ) {
		G_Printf( S_COLOR_YELLOW "dmflags %i is ignored in RWA. Rules are set by the mode.\n", g_dmflags.integer );
	}
	if ( g_noSelfDamage.integer ) {
		G_Printf( S_COLOR_YELLOW "g_noSelfDamage is ignored in RWA. Rules are set by the mode.\n" );
	}

	// RWA: register game cvar and command help via engine hooks.
	// The tables live in bg_help.h and cgame registers the same tables, so a
	// client on a dedicated server (which does not run the game module) still
	// sees game help.
	if ( trap_Cvar_SetHelp ) {
		for ( i = 0; i < (int)ARRAY_LEN( rwaGameCvarHelp ); i++ ) {
			trap_Cvar_SetHelp( rwaGameCvarHelp[i].name, rwaGameCvarHelp[i].help );
		}
	}
	if ( trap_Cmd_SetHelp ) {
		for ( i = 0; i < (int)ARRAY_LEN( rwaGameCmdHelp ); i++ ) {
			trap_Cmd_SetHelp( rwaGameCmdHelp[i].name, rwaGameCmdHelp[i].help );
		}
	}
	{
		static const char *retired[] = {
			"g_fallingDamage", "g_selfDamage", "g_teamDamage", "g_fixedFov", "g_footsteps",
			"g_friendlyFire",	// RWA: no team damage in any mode (TODO 41)
			"g_startWeapons", "g_noPickups", "g_startHealth", "g_startArmor", "g_instagib",
			"g_startAmmoMG", "g_startAmmoSG", "g_startAmmoGL", "g_startAmmoRL",
			"g_startAmmoLG", "g_startAmmoRG", "g_startAmmoPG", "g_startAmmoBFG",
			"g_startAmmoNG", "g_startAmmoPL", "g_startAmmoCG",
			"wpflags", "g_wpflags", "removeweapon", "g_removeweapon",
			"g_startingWeapon", "startingWeapon",
			// RWA: removed in the cvar lockdown (values are g_tuning.h constants or mode rules now)
			"g_speed", "g_gravity", "g_knockback", "g_quadfactor",
			"g_weaponrespawn", "g_weaponTeamRespawn", "g_ammoRespawn", "g_ammoTeamRespawn",
			"g_armorRespawn", "g_armorTeamRespawn", "g_healthRespawn", "g_healthTeamRespawn",
			"g_megahealthRespawn", "g_megahealthTeamRespawn", "g_powerupRespawn", "g_powerupTeamRespawn",
			"g_holdableRespawn", "g_holdableTeamRespawn",
			"g_grapple", "g_grappleDelayTime", "g_grappleHoldTime", "g_grappleSpeed", "g_grapplePull", "g_grappleDamage",
			"g_railJump", "g_railJumpDamage", "g_1FRespawn", "g_loadCustomEnts",
			"g_enableDust", "g_enableBreath", "g_obeliskHealth", "g_obeliskRegenPeriod",
			"g_obeliskRegenAmount", "g_obeliskRespawnDelay", "g_cubeTimeout", "g_proxMineTimeout",
			"removeammo", "removeitem", "removepowerup",
			"g_damageG", "g_damageMG", "g_damageTeamMG", "g_damageSG", "g_sgPellets", "g_sgPelletSpread",
			"g_damageGL", "g_splashDamageGL", "g_splashRadiusGL", "g_damageRL", "g_splashDamageRL",
			"g_splashRadiusRL", "g_velocityRL", "g_damageLG", "g_damageRG", "g_damagePG",
			"g_splashDamagePG", "g_splashRadiusPG", "g_damageBFG", "g_splashDamageBFG",
			"g_splashRadiusBFG", "g_damageNG", "g_damagePL", "g_splashRadiusPL", "g_damageCG",
			"g_unlagged", "sv_mapPoolDir", "g_ruleset"
		};
		char val[MAX_CVAR_VALUE_STRING];
		int r;

		for ( r = 0; r < (int)ARRAY_LEN( retired ); r++ ) {
			trap_Cvar_VariableStringBuffer( retired[r], val, sizeof( val ) );
			if ( val[0] && !( !strcmp( retired[r], "g_ruleset" ) && !Q_stricmp( val, "vq3" ) ) ) {
				G_Printf( S_COLOR_YELLOW "%s is ignored in RWA. Rules are set by the mode.\n", retired[r] );
			}
		}
	}
	for ( i = 0, cv = gameCvarTable ; i < ARRAY_LEN( gameCvarTable ) ; i++, cv++ ) {
		if ( cv->vmCvar ) {
			trap_Cvar_Update( cv->vmCvar );
			cv->modificationCount = cv->vmCvar->modificationCount;
		}
	}

	level.warmupModificationCount = g_warmup.modificationCount;
	g_effectiveWarmup = g_warmup.integer;	// RWA
}

/*
=================
G_RegisterWeapon
=================
*/
void G_RegisterWeapon(void) {
	if ( G_Mode()->grapple )	// RWA: mode rule (was g_grapple)
		RegisterItem( BG_FindItemForWeapon( WP_GRAPPLING_HOOK ) );

	// RWA: precache the running mode's spawn weapons (hard-coded in the mode table)
	{
		int w, bits;
		gitem_t *it;

		bits = G_Mode()->startWeapons | RWA_WPBIT( WP_GAUNTLET );
		for ( w = WP_GAUNTLET; w < WP_NUM_WEAPONS; w++ ) {
			if ( bits & RWA_WPBIT( w ) ) {
				it = BG_FindItemForWeapon( w );
				if ( it ) {
					RegisterItem( it );
				}
			}
		}
	}
}

/*
=================
G_GiveStartWeapons

RWA: spawn weapons and ammo of the running mode, straight from the mode
table. The gauntlet is always given, whatever the mode lists. Instagib
modes list rail + gauntlet in their table row.
=================
*/
void G_GiveStartWeapons( gclient_t *client ) {
	const bg_mode_t *m;
	int w, bits, ammo;

	m = G_Mode();
	bits = m->startWeapons | RWA_WPBIT( WP_GAUNTLET );
	client->ps.stats[STAT_WEAPONS] = 0;
	for ( w = WP_GAUNTLET; w < WP_NUM_WEAPONS; w++ ) {
		if ( !( bits & RWA_WPBIT( w ) ) ) {
			continue;
		}
		client->ps.stats[STAT_WEAPONS] |= 1 << w;
		ammo = BG_ModeStartAmmo( m, w );
		if ( ammo < 0 ) {
			client->ps.ammo[w] = -1;	// gauntlet, grapple
		} else {
			client->ps.ammo[w] = ammo;
		}
	}
}

/*
=================
G_RemoveAmmo
=================
*/
qboolean G_RemoveAmmo ( gitem_t *item ) {
	// RWA: bitmask is the RWA_REMOVE_AMMO constant in g_tuning.h (was a cvar)
	if ( ( ( RWA_REMOVE_AMMO & 1 ) && ( !Q_stricmp( item->classname, "ammo_bullets" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 2 ) && ( !Q_stricmp( item->classname, "ammo_shells" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 4 ) && ( !Q_stricmp( item->classname, "ammo_grenades" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 8 ) && ( !Q_stricmp( item->classname, "ammo_rockets" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 16 ) && ( !Q_stricmp( item->classname, "ammo_lightning" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 32 ) && ( !Q_stricmp( item->classname, "ammo_slugs" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 64 ) && ( !Q_stricmp( item->classname, "ammo_cells" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 128 ) && ( !Q_stricmp( item->classname, "ammo_bfg" ) ) ) )
			return qtrue;
#ifdef MISSIONPACK
	if ( ( ( RWA_REMOVE_AMMO & 256 ) && ( !Q_stricmp( item->classname, "ammo_nails" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 512 ) && ( !Q_stricmp( item->classname, "ammo_mines" ) ) )
		|| ( ( RWA_REMOVE_AMMO & 1024 ) && ( !Q_stricmp( item->classname, "ammo_belt" ) ) ) )
			return qtrue;
#endif
	return qfalse;
}

/*
=================
G_RemoveItem
=================
*/
qboolean G_RemoveItem ( gitem_t *item ) {
	// RWA: bitmask is the RWA_REMOVE_ITEM constant in g_tuning.h (was a cvar)
	if ( ( ( RWA_REMOVE_ITEM & 1 ) && ( !Q_stricmp( item->classname, "item_armor_shard" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 2 ) && ( !Q_stricmp( item->classname, "item_armor_combat" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 4 ) && ( !Q_stricmp( item->classname, "item_armor_body" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 8 ) && ( !Q_stricmp( item->classname, "item_health_small" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 16 ) && ( !Q_stricmp( item->classname, "item_health" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 32 ) && ( !Q_stricmp( item->classname, "item_health_large" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 64 ) && ( !Q_stricmp( item->classname, "item_health_mega" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 128 ) && ( !Q_stricmp( item->classname, "holdable_teleporter" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 256 ) && ( !Q_stricmp( item->classname, "holdable_medkit" ) ) ) )
			return qtrue;
#ifdef MISSIONPACK
	if ( ( ( RWA_REMOVE_ITEM & 512 ) && ( !Q_stricmp( item->classname, "holdable_kamikaze" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 1024 ) && ( !Q_stricmp( item->classname, "holdable_portal" ) ) )
		|| ( ( RWA_REMOVE_ITEM & 2048 ) && ( !Q_stricmp( item->classname, "holdable_invulnerability" ) ) ) )
			return qtrue;
#endif
	return qfalse;
}

/*
=================
G_RemovePowerup
=================
*/
qboolean G_RemovePowerup ( gitem_t *item ) {
	// RWA: bitmask is the RWA_REMOVE_POWERUP constant in g_tuning.h (was a cvar)
	if ( ( ( RWA_REMOVE_POWERUP & 1 ) && ( !Q_stricmp( item->classname, "item_quad" ) ) )
		|| ( ( RWA_REMOVE_POWERUP & 2 ) && ( !Q_stricmp( item->classname, "item_enviro" ) ) )
		|| ( ( RWA_REMOVE_POWERUP & 4 ) && ( !Q_stricmp( item->classname, "item_haste" ) ) )
		|| ( ( RWA_REMOVE_POWERUP & 8 ) && ( !Q_stricmp( item->classname, "item_invis" ) ) )
		|| ( ( RWA_REMOVE_POWERUP & 16 ) && ( !Q_stricmp( item->classname, "item_regen" ) ) )
		|| ( ( RWA_REMOVE_POWERUP & 32 ) && ( !Q_stricmp( item->classname, "item_flight" ) ) ) )
			return qtrue;
#ifdef MISSIONPACK
	if ( ( ( RWA_REMOVE_POWERUP & 64 ) && ( !Q_stricmp( item->classname, "item_scout" ) ) )
		|| ( ( RWA_REMOVE_POWERUP & 128 ) && ( !Q_stricmp( item->classname, "item_guard" ) ) )
		|| ( ( RWA_REMOVE_POWERUP & 256 ) && ( !Q_stricmp( item->classname, "item_doubler" ) ) )
		|| ( ( RWA_REMOVE_POWERUP & 512 ) && ( !Q_stricmp( item->classname, "item_ammoregen" ) ) ) )
			return qtrue;
#endif
	return qfalse;
}

/*
=================
G_SetInfiniteAmmo
=================
*/
void G_SetInfiniteAmmo ( gclient_t *client ) {
	int     i;
	for ( i = 0; i < MAX_WEAPONS; i++ ) {
		client->ps.ammo[ i ] = 999;
	}
}

/*
=================
G_UpdateRwaConfigstrings

RWA: push server_availableModes, server_availableVotes and the former
serverinfo effect/timing keys into their own configstrings (not CS_SERVERINFO).
=================
*/
void G_UpdateRwaConfigstrings( void ) {
	char fx[MAX_INFO_STRING];

	trap_SetConfigstring( CS_AVAILMODES, g_serverAvailModes.string );
	trap_SetConfigstring( CS_AVAILVOTES, g_serverAvailableVotes.string );	// RWA

	fx[0] = 0;
	// RWA: dust/breath come from worldspawn keys; the rest are g_tuning.h constants (no cvars)
	Info_SetValueForKey( fx, "dust", va( "%i", level.rwaDust ) );
	Info_SetValueForKey( fx, "breath", va( "%i", ( level.rwaBreath || G_Mode()->freeze ) ? 1 : 0 ) );	// RWA: auto cold breath in Freeze modes
	Info_SetValueForKey( fx, "grappleDelay", va( "%i", G_GrappleDelayMs() ) );
	Info_SetValueForKey( fx, "grapplePull", va( "%i", G_GrapplePull() ) );
	Info_SetValueForKey( fx, "obeliskRespawnDelay", va( "%i", RWA_OBELISK_RESPAWN_DELAY ) );
	trap_SetConfigstring( CS_GAMEFX, fx );
}

/*
=================
G_UpdateCvars
=================
*/
static void G_UpdateCvars( void ) {
	int			i;
	cvarTable_t	*cv;
	qboolean remapped = qfalse;
	// RWA: RWA configstrings update flag
	qboolean rwaCs = qfalse;

	// RWA: an admin change to a score limit becomes the override for later maps
	trap_Cvar_Update( &g_fraglimit );
	trap_Cvar_Update( &g_capturelimit );
	trap_Cvar_Update( &g_roundlimit );
	trap_Cvar_Update( &g_timelimit );
	G_NoteLimitCvarChanges();

	// RWA: force dev-only cvars and do not announce ignored changes
	G_EnforceDevOnlyCvars();
	if ( !trap_Cvar_VariableIntegerValue( "developer" ) &&
		!trap_Cvar_VariableIntegerValue( "sv_cheats" ) ) {
		for ( i = 0, cv = gameCvarTable ; i < ARRAY_LEN( gameCvarTable ) ; i++, cv++ ) {
			if ( cv->vmCvar == &g_warmup || cv->vmCvar == &g_forcerespawn ) {
				cv->modificationCount = cv->vmCvar->modificationCount;
			}
		}
		if ( g_warmup.integer == g_effectiveWarmup ) {
			level.warmupModificationCount = g_warmup.modificationCount;
		}
	}
	g_effectiveWarmup = g_warmup.integer;

	for ( i = 0, cv = gameCvarTable ; i < ARRAY_LEN( gameCvarTable ) ; i++, cv++ ) {
		if ( cv->vmCvar ) {
			trap_Cvar_Update( cv->vmCvar );

			if ( cv->modificationCount != cv->vmCvar->modificationCount ) {
				if ( cv->vmCvar == &g_gametype ) {
					G_NormalizeGametype();
				}
				if ( cv->vmCvar == &g_serverAvailModes || cv->vmCvar == &g_serverAvailableVotes ) {	// RWA
					rwaCs = qtrue;	// RWA: refresh CS after every cvar in this pass is updated
					if ( cv->vmCvar == &g_serverAvailableVotes ) {
						G_CheckAvailableVotes();	// RWA
					}
				}
				// RWA: g_mode is owned by the game; undo hand edits
				if ( cv->vmCvar == &g_mode && Q_stricmp( g_mode.string, g_modeCurrent ) ) {
					G_Printf( "g_mode is set by the game. Use: mode <name>\n" );
					trap_Cvar_Set( "g_mode", g_modeCurrent );
					trap_Cvar_Update( &g_mode );
				}
				cv->modificationCount = cv->vmCvar->modificationCount;

				if ( cv->trackChange ) {
					G_BroadcastServerCommand( -1, va("print \"Server: %s changed to %s\n\"", 
						cv->cvarName, cv->vmCvar->string ) );
				}

				if (cv->teamShader) {
					remapped = qtrue;
				}
			}
		}
	}

	if (remapped) {
		G_RemapTeamShaders();
	}
	// RWA: RWA configstrings update
	if ( rwaCs ) {
		G_UpdateRwaConfigstrings();
	}
}


static void G_LocateSpawnSpots( void ) 
{
	gentity_t			*ent;
	int i, n;

	level.spawnSpots[ SPAWN_SPOT_INTERMISSION ] = NULL;

	// locate all spawn spots
	n = 0;
	ent = g_entities + MAX_CLIENTS;
	for ( i = MAX_CLIENTS; i < MAX_GENTITIES; i++, ent++ ) {
		
		if ( !ent->inuse || !ent->classname )
			continue;

		// intermission/ffa spots
		if ( !Q_stricmpn( ent->classname, "info_player_", 12 ) ) {
			if ( !Q_stricmp( ent->classname+12, "intermission" ) ) {
				if ( level.spawnSpots[ SPAWN_SPOT_INTERMISSION ] == NULL ) {
					level.spawnSpots[ SPAWN_SPOT_INTERMISSION ] = ent; // put in the last slot
					ent->fteam = TEAM_FREE;
				}
				continue;
			}
			if ( !Q_stricmp( ent->classname+12, "deathmatch" ) ) {
				level.spawnSpots[n] = ent; n++;
				level.numSpawnSpotsFFA++;
				ent->fteam = TEAM_FREE;
				ent->count = 1;
				continue;
			}
			continue;
		}

		// team spawn spots
		if ( !Q_stricmpn( ent->classname, "team_CTF_", 9 ) ) {
			if ( !Q_stricmp( ent->classname+9, "redspawn" ) ) {
				level.spawnSpots[n] = ent; n++;
				level.numSpawnSpotsTeam++;
				ent->fteam = TEAM_RED;
				ent->count = 1; // means its not initial spawn point
				continue;
			}
			if ( !Q_stricmp( ent->classname+9, "bluespawn" ) ) {
				level.spawnSpots[n] = ent; n++;
				level.numSpawnSpotsTeam++;
				ent->fteam = TEAM_BLUE;
				ent->count = 1;
				continue;
			}
			// base spawn spots
			if ( !Q_stricmp( ent->classname+9, "redplayer" ) ) {
				level.spawnSpots[n] = ent; n++;
				level.numSpawnSpotsTeam++;
				ent->fteam = TEAM_RED;
				ent->count = 0;
				continue;
			}
			if ( !Q_stricmp( ent->classname+9, "blueplayer" ) ) {
				level.spawnSpots[n] = ent; n++;
				level.numSpawnSpotsTeam++;
				ent->fteam = TEAM_BLUE;
				ent->count = 0;
				continue;
			}
		}
	}
	level.numSpawnSpots = n;
}


/*
============
G_InitGame

============
*/
static void G_InitGame( int levelTime, int randomSeed, int restart ) {
	char value[ MAX_CVAR_VALUE_STRING ];
	int	i;

	limitRestart = restart;	// RWA: score-limit votes survive map_restart only

	G_Printf ("------- Game Initialization -------\n");
	G_Printf ("gamename: %s\n", GAMEVERSION);
	G_Printf ("gamedate: %s\n", __DATE__);
	G_Printf ("RWA gamecode %s  %s\n", RWA_GAMECODE_VERSION, __DATE__); /* RWA-VER */

	// extension interface
	trap_Cvar_VariableStringBuffer( "//trap_GetValue", value, sizeof( value ) );
	if ( value[0] ) {
#ifdef Q3_VM
		trap_GetValue = (qboolean (*)( char *, int, const char * ))~atoi( value ); // RWA: cast straight to the function pointer type (same value, no void* conversion warning)
#else
		dll_com_trapGetValue = atoi( value );
#endif
		if ( trap_GetValue( value, sizeof( value ), "SVF_SELF_PORTAL2_Q3E" ) ) {
			svf_self_portal2 = atoi( value );
		} else {
			svf_self_portal2 = 0;
		}
		// RWA: teammate through-wall snapshots (team markers)
		if ( trap_GetValue( value, sizeof( value ), "SVF_RWA_TEAMMATE_PVS" ) ) {	// RWA
			svf_rwa_teammate_pvs = atoi( value );	// RWA
		} else {	// RWA
			svf_rwa_teammate_pvs = 0;	// RWA
		}	// RWA
#ifdef Q3_VM
		if ( trap_GetValue( value, sizeof( value ), "trap_Cvar_SetHelp" ) ) {	// RWA
			trap_Cvar_SetHelp = (void (*)( const char *, const char * ))~atoi( value );
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_Cmd_SetHelp" ) ) {	// RWA
			trap_Cmd_SetHelp = (void (*)( const char *, const char * ))~atoi( value );
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_RWA_Admin" ) ) {	// RWA
			trap_RWA_Admin = (int (*)( int, int, int, const char *, const char *, char *, int ))~atoi( value );
		}
#else
		if ( trap_GetValue( value, sizeof( value ), "trap_Cvar_SetHelp" ) ) {	// RWA
			dll_trap_Cvar_SetHelp = atoi( value );
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_Cmd_SetHelp" ) ) {	// RWA
			dll_trap_Cmd_SetHelp = atoi( value );
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_RWA_Admin" ) ) {	// RWA
			dll_trap_RWA_Admin = atoi( value );
		}
#endif
	}

	srand( randomSeed );

	G_RegisterCvars();

	// RWA: show whether PVS prediction can work (0 = engine lacks SVF_SELF_PORTAL2)
	G_Printf( "RWA: g_predictPVS %i, engine SVF_SELF_PORTAL2 flag %i\n", g_predictPVS.integer, svf_self_portal2 );

	// RWA: G_ProcessIPBans retired (engine imports g_banIPs once into banlist.txt)

	G_InitMemory();

	// set some level globals
	memset( &level, 0, sizeof( level ) );
	level.time = levelTime;

	level.startTime = levelTime;

	G_MappoolSeedRng();	// RWA: vote/pool PRNG (not gameplay rand)

	level.previousTime = levelTime;
	level.msec = FRAMETIME;

	level.snd_fry = G_SoundIndex("sound/player/fry.wav");	// FIXME standing in lava / slime

	if ( g_gametype.integer != GT_SINGLE_PLAYER && g_log.string[0] ) {
		if ( g_logSync.integer ) {
			trap_FS_FOpenFile( g_log.string, &level.logFile, FS_APPEND_SYNC );
		} else {
			trap_FS_FOpenFile( g_log.string, &level.logFile, FS_APPEND );
		}
		if ( level.logFile == FS_INVALID_HANDLE ) {
			G_Printf( "WARNING: Couldn't open logfile: %s\n", g_log.string );
		} else {
			char	serverinfo[MAX_INFO_STRING];

			trap_GetServerinfo( serverinfo, sizeof( serverinfo ) );

			G_LogPrintf("------------------------------------------------------------\n" );
			G_LogPrintf("InitGame: %s\n", serverinfo );
		}
	} else {
		G_Printf( "Not logging to disk.\n" );
	}

	G_InitWorldSession();

	// initialize all entities for this game
	memset( g_entities, 0, MAX_GENTITIES * sizeof(g_entities[0]) );
	level.gentities = g_entities;

	// initialize all clients for this game
	level.maxclients = g_maxclients.integer;
	memset( g_clients, 0, MAX_CLIENTS * sizeof(g_clients[0]) );
	level.clients = g_clients;

	// set client fields on player ents
	for ( i=0 ; i<level.maxclients ; i++ ) {
		g_entities[i].client = level.clients + i;
	}

	// always leave room for the max number of clients,
	// even if they aren't all used, so numbers inside that
	// range are NEVER anything but clients
	level.num_entities = MAX_CLIENTS;

	for ( i = 0 ; i < MAX_CLIENTS ; i++ ) {
		g_entities[ i ].classname = "clientslot";
	}

	// let the server system know where the entites are
	trap_LocateGameData( level.gentities, level.num_entities, sizeof( gentity_t ), 
		&level.clients[0].ps, sizeof( level.clients[0] ) );

	// reserve some spots for dead player bodies
	InitBodyQue();

	ClearRegisteredItems();

	G_MT_Init();	// RWA: Multitourney arena count & state

	// parse the key/value pairs and spawn gentities
	G_SpawnEntitiesFromString();
	G_MT_LinkGameId( RWA_MT_GAMEID_ANY );	// RWA
	G_SetupTeleporterPrediction();	// RWA: teleporter destinations for cg_predictTeleport

	// general initialization
	G_FindTeams();

	// make sure we have flags for CTF, etc
	if( g_gametype.integer >= GT_TEAM ) {
		G_CheckTeamItems();
	}

	SaveRegisteredItems();

	G_LocateSpawnSpots();

	G_Printf ("-----------------------------------\n");

	if( g_gametype.integer == GT_SINGLE_PLAYER || trap_Cvar_VariableIntegerValue( "com_buildScript" ) ) {
		G_ModelIndex( SP_PODIUM_MODEL );
	}

	if ( trap_Cvar_VariableIntegerValue( "bot_enable" ) ) {
		BotAISetup( restart );
		BotAILoadMap( restart );
		G_InitBots( restart );
	}

	G_RemapTeamShaders();

	// don't forget to reset times
	trap_SetConfigstring( CS_INTERMISSION, "" );

	// RWA: load server_mapPoolFile (prints a summary and any skipped lines)
	G_MappoolReload( qtrue );
	G_FinishPendingMode();	// RWA: after arenas and pools (needs both)
	// RWA: one load only. A later map_restart that changes gametype must not
	// keep treating the map as a devmap load.
	if ( trap_Cvar_VariableIntegerValue( "rwa_devmapLoad" ) ) {
		trap_Cvar_Set( "rwa_devmapLoad", "0" );
	}
	trap_SetConfigstring( CS_MAPVOTE, "" );
	trap_SetConfigstring( CS_MAPVOTE_TALLY, "" );
	G_UpdateRwaConfigstrings();	// RWA: after worldspawn may have set dust/breath
	G_RoundInit();	// RWA: initialize round state machine
	G_CheckAvailableVotes();	// RWA: warn about unknown names in server_availableVotes

	if ( g_gametype.integer != GT_SINGLE_PLAYER ) {
		// RWA: a dedicated server started with no map loaded a bootstrap map
		// (engine sets sv_autoStart only while that map loads): pick the real
		// first map with the rotation now. A +map / map command wins otherwise;
		// it counts as a detour and the pool starts at line 1 afterwards.
		if ( trap_Cvar_VariableIntegerValue( "sv_autoStart" ) ) {	// RWA: engine flag for this load only
			level.denyMapRestart = qtrue;
			if ( !G_RotationAdvance( qtrue ) ) {
				G_QueueNextmap();
			}
		} else if ( trap_Cvar_VariableIntegerValue( SV_ROTATION ) == 0 ) {
			trap_Cvar_Set( SV_ROTATION, "1" );
		}
	}
}


/*
=================
G_ShutdownGame
=================
*/
static void G_ShutdownGame( int restart ) 
{
	G_Printf ("==== ShutdownGame ====\n");

	if ( level.logFile != FS_INVALID_HANDLE ) {
		G_LogPrintf("ShutdownGame:\n" );
		G_LogPrintf("------------------------------------------------------------\n" );
		trap_FS_FCloseFile( level.logFile );
		level.logFile = FS_INVALID_HANDLE;
	}

	// RWA: drop a current-map score-limit vote when leaving this map
	G_ShutdownLimitVotes( restart );

	// write all the client session data so we can get it back
	G_WriteSessionData();

	if ( trap_Cvar_VariableIntegerValue( "bot_enable" ) ) {
		BotAIShutdown( restart );
	}
}



//===================================================================

#ifndef GAME_HARD_LINKED
// this is only here so the functions in q_shared.c and bg_*.c can link

void QDECL Com_Error( int level, const char *fmt, ... ) {
	va_list		argptr;
	char		text[4096];

	va_start( argptr, fmt );
	ED_vsprintf( text, fmt, argptr );
	va_end( argptr );

	trap_Error( text );
}


void QDECL Com_Printf( const char *fmt, ... ) {
	va_list		argptr;
	char		text[4096];

	va_start( argptr, fmt );
	ED_vsprintf( text, fmt, argptr );
	va_end( argptr );

	trap_Print( text );
}

#endif

/*
========================================================================

PLAYER COUNTING / SCORE SORTING

========================================================================
*/

/*
=============
G_QueueEligible

RWA: queue for every gametype (TODO 37, behaviour after BarelyMiSSeD's
minqlx specqueue plugin; no code from it). A spectator who asked to play
while the game was full is in line ([n] on the scoreboard); one who chose
to spectate is watching ([S]). The dedicated follow and scoreboard
clients are never in line.
=============
*/
qboolean G_QueueEligible( const gclient_t *client ) {
	if ( client->pers.connected != CON_CONNECTED || client->sess.sessionTeam != TEAM_SPECTATOR ) {
		return qfalse;
	}
	if ( client->sess.spectatorState == SPECTATOR_SCOREBOARD || client->sess.spectatorClient < 0 ) {
		return qfalse;
	}
	if ( client->sess.afk ) {
		return qfalse;	// RWA: away (/afk) is out of line
	}
	return client->sess.queued;
}


/*
=============
G_QueueCompare

RWA: below zero when a is ahead of b in line. A waiting human goes ahead
of a waiting bot (bots never take a slot from a human), then the longest
wait first (spectatorTime counts up and restarts at 0 on joining the line).
=============
*/
int G_QueueCompare( const gclient_t *a, const gclient_t *b ) {
	qboolean botA = ( g_entities[ a - level.clients ].r.svFlags & SVF_BOT ) ? qtrue : qfalse;
	qboolean botB = ( g_entities[ b - level.clients ].r.svFlags & SVF_BOT ) ? qtrue : qfalse;

	if ( botA != botB ) {
		return botA ? 1 : -1;
	}
	if ( a->sess.spectatorTime != b->sess.spectatorTime ) {
		return a->sess.spectatorTime > b->sess.spectatorTime ? -1 : 1;
	}
	return (int)( a - b );
}


/*
=============
G_QueuePosition

RWA: place in line from 1; 0 when not in line.
=============
*/
int G_QueuePosition( const gclient_t *client ) {
	int i, pos;

	if ( !G_QueueEligible( client ) ) {
		return 0;
	}
	pos = 1;
	for ( i = 0; i < level.maxclients; i++ ) {
		const gclient_t *other = &level.clients[ i ];

		if ( other != client && G_QueueEligible( other ) && G_QueueCompare( other, client ) < 0 ) {
			pos++;
		}
	}
	return pos;
}


/*
=============
G_NextInLine

RWA: the first in line, or NULL.
=============
*/
gclient_t *G_NextInLine( void ) {
	gclient_t	*next;
	int			i;

	next = NULL;
	for ( i = 0; i < level.maxclients; i++ ) {
		gclient_t *client = &level.clients[ i ];

		if ( G_QueueEligible( client ) && ( !next || G_QueueCompare( client, next ) < 0 ) ) {
			next = client;
		}
	}
	return next;
}


/*
=============
G_TeamHasRoom

RWA: the team (TEAM_FREE: the FFA game) can take one more player. A human
also fits where a bot can be removed to make room (RWA_MakeRoomForHuman).
=============
*/
qboolean G_TeamHasRoom( team_t team, qboolean human ) {
	if ( g_maxGameClients.integer > 0 && level.numNonSpectatorClients >= g_maxGameClients.integer ) {
		return qfalse;
	}
	if ( team == TEAM_FREE ) {
		if ( g_gametype.integer == GT_TOURNAMENT ) {
			return level.numNonSpectatorClients < 2 ? qtrue : qfalse;
		}
		if ( g_gametype.integer == GT_FFA && g_maxPlayers.integer > 0
			&& TeamCount( -1, TEAM_FREE ) >= g_maxPlayers.integer ) {
			return ( human && RWA_TeamHasBot( TEAM_FREE ) ) ? qtrue : qfalse;
		}
		return qtrue;
	}
	if ( G_TeamLocked( team ) ) {
		return qfalse;
	}
	if ( G_MaxTeamPlayers() > 0 && TeamCount( -1, team ) >= G_MaxTeamPlayers() ) {
		return ( human && RWA_TeamHasBot( team ) ) ? qtrue : qfalse;
	}
	return qtrue;
}


/*
=============
G_CheckQueue

RWA: once a second, put the first in line in the game when a slot is free
(FFA and team gametypes; duel uses AddTournamentPlayer, which picks from
the same line). Hook for the round modes still to come (rwa, Tourney
Arena: winner stays, the loser goes to the back of the line and the next
in line comes in): they take players from G_NextInLine the same way.
=============
*/
void G_CheckQueue( void ) {
	gclient_t	*next;
	gentity_t	*ent;
	qboolean	human, red, blue;

	if ( level.intermissiontime || level.intermissionQueued ) {
		return;
	}
	if ( g_gametype.integer == GT_TOURNAMENT || g_gametype.integer == GT_SINGLE_PLAYER ) {
		return;
	}
	if ( level.time < level.queueCheckTime ) {
		return;
	}
	level.queueCheckTime = level.time + 1000;

	next = G_NextInLine();
	if ( !next ) {
		return;
	}
	ent = &g_entities[ next - level.clients ];
	human = ( ent->r.svFlags & SVF_BOT ) ? qfalse : qtrue;

	if ( g_gametype.integer >= GT_TEAM ) {
		red = G_TeamHasRoom( TEAM_RED, human );
		blue = G_TeamHasRoom( TEAM_BLUE, human );
		// RWA: never a join that the team balance would refuse every second
		if ( g_teamForceBalance.integer ) {
			int countRed = TeamCount( -1, TEAM_RED ), countBlue = TeamCount( -1, TEAM_BLUE );

			if ( countRed - countBlue > 1 ) {
				red = qfalse;
			}
			if ( countBlue - countRed > 1 ) {
				blue = qfalse;
			}
		}
		if ( red && blue ) {
			SetTeam( ent, "auto" );		// RWA: the smaller team (RWA_PickTeam)
		} else if ( red ) {
			SetTeam( ent, "red" );
		} else if ( blue ) {
			SetTeam( ent, "blue" );
		}
	} else if ( G_TeamHasRoom( TEAM_FREE, human ) ) {
		SetTeam( ent, "free" );
	}
}


/*
=============
AddTournamentPlayer

If there are less than two tournament players, put a
spectator in the game and restart
=============
*/
void AddTournamentPlayer( void ) {
	gclient_t	*nextInLine;

	if ( level.numPlayingClients >= ( G_Mode()->multitourney ? G_MT_MaxPlayingClients() : 2 ) ) {	// RWA
		return;
	}

	// never change during intermission
	if ( level.intermissiontime ) {
		return;
	}

	// RWA: the first in line (TODO 37); spectators who chose to watch are skipped
	nextInLine = G_NextInLine();

	if ( !nextInLine ) {
		return;
	}

	level.warmupTime = -1;

	// set them to free-for-all team
	SetTeam( &g_entities[ nextInLine - level.clients ], "f" );
}


/*
=======================
RemoveTournamentLoser

Make the loser a spectator at the back of the line
=======================
*/
void RemoveTournamentLoser( void ) {
	int			clientNum;

	if ( level.numPlayingClients != 2 ) {
		return;
	}

	clientNum = level.sortedClients[1];

	if ( level.clients[ clientNum ].pers.connected != CON_CONNECTED ) {
		return;
	}

	// make them a spectator
	SetTeam( &g_entities[ clientNum ], "s" );
	// RWA: winner stays; the loser goes to the back of the line (TODO 37)
	level.clients[ clientNum ].sess.queued = qtrue;
	level.clients[ clientNum ].sess.spectatorTime = 0;
	G_WriteClientSessionData( &level.clients[ clientNum ] );
}


/*
=======================
RemoveTournamentWinner
=======================
*/
void RemoveTournamentWinner( void ) {
	int			clientNum;

	if ( level.numPlayingClients != 2 ) {
		return;
	}

	clientNum = level.sortedClients[0];

	if ( level.clients[ clientNum ].pers.connected != CON_CONNECTED ) {
		return;
	}

	// make them a spectator
	SetTeam( &g_entities[ clientNum ], "s" );
	// RWA: back of the line (TODO 37)
	level.clients[ clientNum ].sess.queued = qtrue;
	level.clients[ clientNum ].sess.spectatorTime = 0;
	G_WriteClientSessionData( &level.clients[ clientNum ] );
}


/*
=======================
AdjustTournamentScores
=======================
*/
void AdjustTournamentScores( void ) {
	int			clientNum;

	clientNum = level.sortedClients[0];
	if ( level.clients[ clientNum ].pers.connected == CON_CONNECTED ) {
		level.clients[ clientNum ].sess.wins++;
		ClientUserinfoChanged( clientNum );
	}

	clientNum = level.sortedClients[1];
	if ( level.clients[ clientNum ].pers.connected == CON_CONNECTED ) {
		level.clients[ clientNum ].sess.losses++;
		ClientUserinfoChanged( clientNum );
	}

}


/*
=============
SortRanks
=============
*/
static int QDECL SortRanks( const void *a, const void *b ) {
	gclient_t	*ca, *cb;

	ca = &level.clients[*(int *)a];
	cb = &level.clients[*(int *)b];

	// sort special clients last
	if ( ca->sess.spectatorState == SPECTATOR_SCOREBOARD || ca->sess.spectatorClient < 0 ) {
		return 1;
	}
	if ( cb->sess.spectatorState == SPECTATOR_SCOREBOARD || cb->sess.spectatorClient < 0  ) {
		return -1;
	}

	// then connecting clients
	if ( ca->pers.connected == CON_CONNECTING ) {
		return 1;
	}
	if ( cb->pers.connected == CON_CONNECTING ) {
		return -1;
	}

	// then spectators
	if ( ca->sess.sessionTeam == TEAM_SPECTATOR && cb->sess.sessionTeam == TEAM_SPECTATOR ) {
		// RWA: those in line first, in line order (TODO 37), then the watchers
		qboolean qa = G_QueueEligible( ca ), qb = G_QueueEligible( cb );

		if ( qa && qb ) {
			return G_QueueCompare( ca, cb );
		}
		if ( qa != qb ) {
			return qa ? -1 : 1;
		}
		if ( ca->sess.spectatorTime > cb->sess.spectatorTime ) {
			return -1;
		}
		if ( ca->sess.spectatorTime < cb->sess.spectatorTime ) {
			return 1;
		}
		return 0;
	}
	if ( ca->sess.sessionTeam == TEAM_SPECTATOR ) {
		return 1;
	}
	if ( cb->sess.sessionTeam == TEAM_SPECTATOR ) {
		return -1;
	}

	// RWA: Multitourney: group playing clients by duel arena
	if ( G_Mode()->multitourney && ca->sess.rwaGameId != cb->sess.rwaGameId ) {
		return ( ca->sess.rwaGameId < cb->sess.rwaGameId ) ? -1 : 1;
	}

	// then sort by score
	if ( ca->ps.persistant[PERS_SCORE]
		> cb->ps.persistant[PERS_SCORE] ) {
		return -1;
	}
	if ( ca->ps.persistant[PERS_SCORE]
		< cb->ps.persistant[PERS_SCORE] ) {
		return 1;
	}
	return 0;
}


/*
============
CalculateRanks

Recalculates the score ranks of all players
This will be called on every client connect, begin, disconnect, death,
and team change.
============
*/
void CalculateRanks( void ) {
	int		i;
	int		rank;
	int		score;
	int		newScore;
	gclient_t	*cl;

	if ( level.restarted )
		return;

	G_MT_UpdateGames();	// RWA: refresh Multitourney arena rosters & SVF_CLIENTMASK

	level.follow1 = -1;
	level.follow2 = -1;
	level.numConnectedClients = 0;
	level.numNonSpectatorClients = 0;
	level.numPlayingClients = 0;
	level.numVotingClients = 0;		// don't count bots
	for (i = 0; i < ARRAY_LEN(level.numteamVotingClients); i++) {
		level.numteamVotingClients[i] = 0;
	}
	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].pers.connected != CON_DISCONNECTED ) {
			level.sortedClients[level.numConnectedClients] = i;
			level.numConnectedClients++;

			if ( level.clients[i].sess.sessionTeam != TEAM_SPECTATOR ) {
				level.numNonSpectatorClients++;
			
				// decide if this should be auto-followed
				if ( level.clients[i].pers.connected == CON_CONNECTED ) {
					level.numPlayingClients++;
					if ( !(g_entities[i].r.svFlags & SVF_BOT) ) {
						level.numVotingClients++;
						if ( level.clients[i].sess.sessionTeam == TEAM_RED )
							level.numteamVotingClients[0]++;
						else if ( level.clients[i].sess.sessionTeam == TEAM_BLUE )
							level.numteamVotingClients[1]++;
					}
					if ( level.follow1 == -1 ) {
						level.follow1 = i;
					} else if ( level.follow2 == -1 ) {
						level.follow2 = i;
					}
				}
			}
		}
	}

	qsort( level.sortedClients, level.numConnectedClients, 
		sizeof(level.sortedClients[0]), SortRanks );

	// set the rank value for all clients that are connected and not spectators
	if ( G_Mode()->multitourney ) {	// RWA: per-duel PERS_RANK
		G_MT_CalculateRanks();
	} else if ( g_gametype.integer >= GT_TEAM ) {
		// in team games, rank is just the order of the teams, 0=red, 1=blue, 2=tied
		for ( i = 0;  i < level.numConnectedClients; i++ ) {
			cl = &level.clients[ level.sortedClients[i] ];
			if ( level.teamScores[TEAM_RED] == level.teamScores[TEAM_BLUE] ) {
				cl->ps.persistant[PERS_RANK] = 2;
			} else if ( level.teamScores[TEAM_RED] > level.teamScores[TEAM_BLUE] ) {
				cl->ps.persistant[PERS_RANK] = 0;
			} else {
				cl->ps.persistant[PERS_RANK] = 1;
			}
		}
	} else {	
		rank = -1;
		score = MAX_QINT;
		for ( i = 0;  i < level.numPlayingClients; i++ ) {
			cl = &level.clients[ level.sortedClients[i] ];
			newScore = cl->ps.persistant[PERS_SCORE];
			if ( i == 0 || newScore != score ) {
				rank = i;
				// assume we aren't tied until the next client is checked
				level.clients[ level.sortedClients[i] ].ps.persistant[PERS_RANK] = rank;
			} else {
				// we are tied with the previous client
				level.clients[ level.sortedClients[i-1] ].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
				level.clients[ level.sortedClients[i] ].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
			}
			score = newScore;
			if ( g_gametype.integer == GT_SINGLE_PLAYER && level.numPlayingClients == 1 ) {
				level.clients[ level.sortedClients[i] ].ps.persistant[PERS_RANK] = rank | RANK_TIED_FLAG;
			}
		}
	}

	// set the CS_SCORES1/2 configstrings, which will be visible to everyone
	if ( g_gametype.integer >= GT_TEAM ) {
		trap_SetConfigstring( CS_SCORES1, va("%i", level.teamScores[TEAM_RED] ) );
		trap_SetConfigstring( CS_SCORES2, va("%i", level.teamScores[TEAM_BLUE] ) );
	} else {
		if ( level.numConnectedClients == 0 ) {
			trap_SetConfigstring( CS_SCORES1, va("%i", SCORE_NOT_PRESENT) );
			trap_SetConfigstring( CS_SCORES2, va("%i", SCORE_NOT_PRESENT) );
		} else if ( level.numConnectedClients == 1 ) {
			trap_SetConfigstring( CS_SCORES1, va("%i", level.clients[ level.sortedClients[0] ].ps.persistant[PERS_SCORE] ) );
			trap_SetConfigstring( CS_SCORES2, va("%i", SCORE_NOT_PRESENT) );
		} else {
			trap_SetConfigstring( CS_SCORES1, va("%i", level.clients[ level.sortedClients[0] ].ps.persistant[PERS_SCORE] ) );
			trap_SetConfigstring( CS_SCORES2, va("%i", level.clients[ level.sortedClients[1] ].ps.persistant[PERS_SCORE] ) );
		}
	}

	// see if it is time to end the level
	CheckExitRules();

	// if we are at the intermission, send the new info to everyone
	if ( level.intermissiontime ) {
		SendScoreboardMessageToAllClients();
	}
}


/*
========================================================================

MAP CHANGING

========================================================================
*/

/*
========================
SendScoreboardMessageToAllClients

Do this at BeginIntermission time and whenever ranks are recalculated
due to enters/exits/forced team changes
========================
*/
static void SendScoreboardMessageToAllClients( void ) {
	int		i;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[ i ].pers.connected == CON_CONNECTED ) {
			DeathmatchScoreboardMessage( g_entities + i );
		}
	}
}


/*
========================
MoveClientToIntermission

When the intermission starts, this will be called for all players.
If a new client connects, this will be called after the spawn function.
========================
*/
void MoveClientToIntermission( gentity_t *ent ) {
	
	gclient_t * client;
	
	client = ent->client;
	
	// take out of follow mode if needed
	if ( client->sess.spectatorState == SPECTATOR_FOLLOW ) {
		StopFollowing( ent, qtrue );
	}

	// move to the spot
	VectorCopy( level.intermission_origin, ent->s.origin );
	VectorCopy( level.intermission_origin, client->ps.origin );
	SetClientViewAngle( ent, level.intermission_angle );
	client->ps.pm_type = PM_INTERMISSION;

	// clean up powerup info
	memset( client->ps.powerups, 0, sizeof( client->ps.powerups ) );

	client->ps.eFlags = ( client->ps.eFlags & ~EF_PERSISTANT ) | ( client->ps.eFlags & EF_PERSISTANT );

	ent->s.eFlags = client->ps.eFlags;
	ent->s.eType = ET_GENERAL;
	ent->s.modelindex = 0;
	ent->s.loopSound = 0;
	ent->s.event = 0;
	ent->r.contents = 0;

	ent->s.legsAnim = LEGS_IDLE;
	ent->s.torsoAnim = TORSO_STAND;
}


/*
==================
FindIntermissionPoint

This is also used for spectator spawns
==================
*/
void FindIntermissionPoint( void ) {
	gentity_t	*ent, *target;
	vec3_t		dir;

	if ( level.intermission_spot ) // search only once
		return;

	// find the intermission spot
	ent = level.spawnSpots[ SPAWN_SPOT_INTERMISSION ];

	if ( !ent ) { // the map creator forgot to put in an intermission point...
		SelectSpawnPoint( NULL, vec3_origin, level.intermission_origin, level.intermission_angle );
	} else {
		VectorCopy (ent->s.origin, level.intermission_origin);
		VectorCopy (ent->s.angles, level.intermission_angle);
		// if it has a target, look towards it
		if ( ent->target ) {
			target = G_PickTarget( ent->target );
			if ( target ) {
				VectorSubtract( target->s.origin, level.intermission_origin, dir );
				vectoangles( dir, level.intermission_angle );
			}
		}
	}

	level.intermission_spot = qtrue;
}


/*
==================
BeginIntermission
==================
*/
void BeginIntermission( void ) {
	int			i;
	gentity_t	*client;

	if ( level.intermissiontime ) {
		return;	// already active
	}

	// if in tournement mode, change the wins / losses
	if ( g_gametype.integer == GT_TOURNAMENT ) {
		AdjustTournamentScores();
	}

	level.intermissiontime = level.time;
	FindIntermissionPoint();

	// move all clients to the intermission point
	for ( i = 0 ; i < level.maxclients ; i++ ) {
		client = g_entities + i;
		if ( !client->inuse )
			continue;

		// respawn if dead
		if ( client->health <= 0 ) {
			respawn( client );
		}

		MoveClientToIntermission( client );
	}

	// RWA: single player (both builds): q3_ui postgame + podium; was #else only
	if ( g_gametype.integer == GT_SINGLE_PLAYER ) {
		trap_Cvar_Set( "ui_singlePlayerActive", "0" );
		UpdateTournamentInfo();
		SpawnModelsOnVictoryPads();
	}

	// send the current scoring to all clients
	SendScoreboardMessageToAllClients();

	// RWA: end-of-match ballot (g_mapVote): pool map + random fitting maps
	G_StartMapVote();
}


/*
=============
ExitLevel

When the intermission has been exited, the server is either killed
or moved to a new level based on the "nextmap" cvar 
=============
*/
void ExitLevel( void ) {
	int		i;
	gclient_t *cl;

	// RWA: bot interbreeding (old id bot AI) removed with the legacy bot code

	// if we are running a tournement map, kick the loser to spectator status,
	// which will automatically grab the next spectator and restart
	// RWA: unless a duel map vote (pool 1v1 lines) ran: then change map below
	if ( g_gametype.integer == GT_TOURNAMENT && !level.mapVoteActive ) {
		if ( !level.restarted ) {
			if ( G_Mode()->multitourney ) {	// RWA
				G_MT_AdjustScoresAndRepair();
			} else {
				RemoveTournamentLoser();
			}
			// RWA: re-issue current map — only freeze once the command is queued (H1 / L1)
			G_QueueMapCommand( "map_restart 0\n", g_mapname.string, 0 );
			level.intermissiontime = 0;
		}
		return;	
	}

	level.intermissiontime = 0;

	// reset all the scores so we don't enter the intermission again
	level.teamScores[TEAM_RED] = 0;
	level.teamScores[TEAM_BLUE] = 0;
	for ( i = 0 ; i < level.maxclients ; i++ ) {
		cl = level.clients + i;
		if ( cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		cl->ps.persistant[PERS_SCORE] = 0;
	}

	// we need to do this here before changing to CON_CONNECTING
	G_WriteSessionData();

	// change all client states to connecting, so the early players into the
	// next level will know the others aren't done reconnecting
	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].pers.connected == CON_CONNECTED ) {
			level.clients[i].pers.connected = CON_CONNECTING;
		}
	}
	// RWA: a map change that the engine refuses must reload this map (G_MapCommandWatchdog),
	// because the clients above are now waiting to reconnect
	level.rwaExitReload = qtrue;

	// RWA: a finished end-of-match vote always loads the winning ballot map in
	// its slot's mode (a pool slot may switch the mode). Otherwise the rotation
	// (server_rotation 0/1) picks; a classic nextmap chain runs only when it did not.
	if ( level.mapVoteActive && G_MapVoteFinish() ) {
		return;
	}
	if ( !G_RotationAdvance( qfalse ) ) {
		// RWA: classic vstr nextmap goes through the queue/watchdog (G_QueueNextmap)
		G_QueueNextmap();
	}
}


/*
=================
G_LogPrintf

Print to the logfile with a time stamp if it is open
=================
*/
void QDECL G_LogPrintf( const char *fmt, ... ) {
	va_list		argptr;
	char		string[BIG_INFO_STRING];
	int			min, tsec, sec, len, n;

	tsec = level.time / 100;
	sec = tsec / 10;
	tsec %= 10;
	min = sec / 60;
	sec -= min * 60;

	len = Com_sprintf( string, sizeof( string ), "%3i:%02i.%i ", min, sec, tsec );

	va_start( argptr, fmt );
	ED_vsprintf( string + len, fmt,argptr );
	va_end( argptr );

	n = (int)strlen( string );

	if ( g_dedicated.integer ) {
		G_Printf( "%s", string + len );
	}

	if ( level.logFile == FS_INVALID_HANDLE ) {
		return;
	}

	trap_FS_Write( string, n, level.logFile );
}


/*
================
LogExit

Append information about this game to the log file
================
*/
void LogExit( const char *string ) {
	int				i, numSorted;
	gclient_t		*cl;
	G_LogPrintf( "Exit: %s\n", string );

	level.intermissionQueued = level.time;

	// this will keep the clients from playing any voice sounds
	// that will get cut off when the queued intermission starts
	trap_SetConfigstring( CS_INTERMISSION, "1" );

	// don't send more than 32 scores (FIXME?)
	numSorted = level.numConnectedClients;
	if ( numSorted > 32 ) {
		numSorted = 32;
	}

	if ( g_gametype.integer >= GT_TEAM ) {
		G_LogPrintf( "red:%i  blue:%i\n",
			level.teamScores[TEAM_RED], level.teamScores[TEAM_BLUE] );
	}

	for (i=0 ; i < numSorted ; i++) {
		int		ping;

		cl = &level.clients[level.sortedClients[i]];

		if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		if ( cl->pers.connected == CON_CONNECTING ) {
			continue;
		}

		ping = cl->ps.ping < 999 ? cl->ps.ping : 999;

		G_LogPrintf( "score: %i  ping: %i  client: %i %s\n", cl->ps.persistant[PERS_SCORE], ping, level.sortedClients[i],	cl->pers.netname );

	}



}


/*
=================
CheckIntermissionExit

The level will stay at the intermission for a minimum of 5 seconds
If all players wish to continue, the level will then exit.
If one or more players have not acknowledged the continue, the game will
wait 10 seconds before going on.
=================
*/
void CheckIntermissionExit( void ) {
	int			ready, notReady;
	int			i;
	gclient_t	*cl;
	int			readyMask;

	if ( g_gametype.integer == GT_SINGLE_PLAYER )
		return;

	// see which players are ready
	ready = 0;
	notReady = 0;
	readyMask = 0;
	for ( i = 0 ; i < level.maxclients ; i++) {
		cl = level.clients + i;
		if ( cl->pers.connected != CON_CONNECTED ) {
			continue;
		}

		if ( g_entities[i].r.svFlags & SVF_BOT ) {
			cl->readyToExit = qtrue;
		} 

		if ( cl->readyToExit ) {
			ready++;
			if ( i < 16 ) {
				readyMask |= 1 << i;
			}
		} else {
			notReady++;
		}
	}

	// vote in progress
	if ( level.voteTime || level.voteExecuteTime ) {
		ready  = 0;
		notReady = 1;
	}

	// copy the readyMask to each player's stats so
	// it can be displayed on the scoreboard
	for ( i = 0 ; i < level.maxclients ; i++) {
		cl = level.clients + i;
		if ( cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		cl->ps.stats[STAT_CLIENTS_READY] = readyMask;
	}

	// RWA: during an end-of-match map vote, wait until the fixed 20s vote + 3s lock finishes, then exit
	if ( level.mapVoteActive ) {
		int exitTime;
		G_MapVotePulse();
		exitTime = G_MapVoteExitTime();
		if ( exitTime > 0 && level.time < exitTime ) {
			return;
		}
		ExitLevel();
		return;
	}

	// never exit in less than five seconds
	if ( level.time < level.intermissiontime + 5000 ) {
		return;
	}

	// if nobody wants to go, clear timer
	if ( !ready && notReady ) {
		level.readyToExit = qfalse;
		return;
	}

	// if everyone wants to go, go now
	if ( !notReady ) {
		ExitLevel();
		return;
	}

	// the first person to ready starts the ten second timeout
	if ( !level.readyToExit ) {
		level.readyToExit = qtrue;
		level.exitTime = level.time + 10000;
	}

	// if we have waited ten seconds since at least one player
	// wanted to exit, go ahead
	if ( level.time < level.exitTime ) {
		return;
	}

	ExitLevel();
}


/*
=============
ScoreIsTied
=============
*/
static qboolean ScoreIsTied( void ) {
	int		a, b;

	if ( level.numPlayingClients < 2 ) {
		return qfalse;
	}
	if ( G_Mode()->multitourney ) {	// RWA
		return G_MT_ScoreIsTied();
	}
	
	if ( g_gametype.integer >= GT_TEAM ) {
		return level.teamScores[TEAM_RED] == level.teamScores[TEAM_BLUE];
	}

	a = level.clients[level.sortedClients[0]].ps.persistant[PERS_SCORE];
	b = level.clients[level.sortedClients[1]].ps.persistant[PERS_SCORE];

	return a == b;
}


/*
=================
CheckExitRules

There will be a delay between the time the exit is qualified for
and the time everyone is moved to the intermission spot, so you
can see the last frag.
=================
*/
static void CheckExitRules( void ) {
 	int			i;
	gclient_t	*cl;

	// if at the intermission, wait for all non-bots to
	// signal ready, then go to next level
	if ( level.intermissiontime ) {
		CheckIntermissionExit();
		return;
	}

	if ( level.intermissionQueued ) {
		// RWA: SP delay in both builds, keyed on the gametype (was g_singlePlayer, MISSIONPACK only)
		int time = ( g_gametype.integer == GT_SINGLE_PLAYER ) ? SP_INTERMISSION_DELAY_TIME : INTERMISSION_DELAY_TIME;
		if ( level.time - level.intermissionQueued >= time ) {
			level.intermissionQueued = 0;
			BeginIntermission();
		}
		return;
	}

	// RWA: warmup is free practice: the timelimit, fraglimit, roundlimit and
	// capturelimit only apply to the real match after ready-up (QL returns
	// here during warmup). Flag captures add to the team score during warmup,
	// and without this check reaching capturelimit ended the match and
	// started the end-of-match map vote before anyone readied up.
	if ( level.warmupTime ) {
		return;
	}

	// RWA: overtime mode rule (2v2, CPMA): a tied score when the time runs
	// out adds an overtime period; the match ends at the end of the first
	// period that is not tied. Modes with overtime 0 keep sudden death.
	if ( G_Mode()->overtime > 0 && g_timelimit.integer && !level.warmupTime ) {	// RWA
		int limit = g_timelimit.integer * 60000 + level.overtimePeriods * G_Mode()->overtime * 1000;	// RWA

		if ( level.time - level.startTime >= limit ) {	// RWA
			if ( ScoreIsTied() ) {	// RWA
				level.overtimePeriods++;	// RWA
				G_BroadcastServerCommand( -1, va( "print \"Overtime: %i:%02i added.\n\"",	// RWA
					G_Mode()->overtime / 60, G_Mode()->overtime % 60 ) );
				G_BroadcastServerCommand( -1, va( "cp \"Overtime %i\n\"", level.overtimePeriods ) );	// RWA
				return;	// RWA
			}
			G_BroadcastServerCommand( -1, "print \"Timelimit hit.\n\"" );	// RWA
			LogExit( "Timelimit hit." );	// RWA
			return;	// RWA
		}
	}

	// check for sudden death
	if ( ScoreIsTied() ) {
		// always wait for sudden death
		return;
	}

	if ( g_timelimit.integer && !level.warmupTime && G_Mode()->overtime <= 0	// RWA: overtime modes are handled above
		// RWA: freeze modes check the timelimit only when a round ends (QL),
		// so the clock never cuts a round short; a tie plays on (sudden death)
		&& !( G_Mode()->freeze && G_Mode()->roundBased && level.roundState != ROUND_OVER ) ) {
		if ( level.time - level.startTime >= g_timelimit.integer*60000 ) {
			G_BroadcastServerCommand( -1, "print \"Timelimit hit.\n\"");
			LogExit( "Timelimit hit." );
			return;
		}
	}

	if ( level.numPlayingClients < 2 ) {
		return;
	}

	// RWA: round-based modes end when a team or duelist reaches roundlimit
	if ( G_Mode()->roundBased && g_roundlimit.integer ) {
		if ( G_Mode()->infected ) {
			if ( level.teamScores[TEAM_RED] + level.teamScores[TEAM_BLUE] >= g_roundlimit.integer ) {
				G_BroadcastServerCommand( -1, "print \"Roundlimit hit.\n\"" );
				LogExit( "Roundlimit hit." );
				return;
			}
		} else if ( g_gametype.integer >= GT_TEAM ) {
			if ( level.teamScores[TEAM_RED] >= g_roundlimit.integer ) {
				G_BroadcastServerCommand( -1, "print \"Red hit the roundlimit.\n\"" );
				LogExit( "Roundlimit hit." );
				return;
			}
			if ( level.teamScores[TEAM_BLUE] >= g_roundlimit.integer ) {
				G_BroadcastServerCommand( -1, "print \"Blue hit the roundlimit.\n\"" );
				LogExit( "Roundlimit hit." );
				return;
			}
		} else {
			for ( i = 0 ; i < level.maxclients ; i++ ) {
				cl = level.clients + i;
				if ( cl->pers.connected != CON_CONNECTED || cl->sess.sessionTeam != TEAM_FREE ) {
					continue;
				}
				if ( cl->ps.persistant[PERS_SCORE] >= g_roundlimit.integer ) {
					LogExit( "Roundlimit hit." );
					G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " hit the roundlimit.\n\"",
						cl->pers.netname ) );
					return;
				}
			}
		}
	}

	if ( g_gametype.integer < GT_CTF && g_fraglimit.integer ) {
		if ( level.teamScores[TEAM_RED] >= g_fraglimit.integer ) {
			G_BroadcastServerCommand( -1, "print \"Red hit the fraglimit.\n\"" );
			LogExit( "Fraglimit hit." );
			return;
		}

		if ( level.teamScores[TEAM_BLUE] >= g_fraglimit.integer ) {
			G_BroadcastServerCommand( -1, "print \"Blue hit the fraglimit.\n\"" );
			LogExit( "Fraglimit hit." );
			return;
		}

		for ( i = 0 ; i < level.maxclients ; i++ ) {
			cl = level.clients + i;
			if ( cl->pers.connected != CON_CONNECTED ) {
				continue;
			}
			if ( cl->sess.sessionTeam != TEAM_FREE ) {
				continue;
			}

			if ( cl->ps.persistant[PERS_SCORE] >= g_fraglimit.integer ) {
				LogExit( "Fraglimit hit." );
				G_BroadcastServerCommand( -1, va("print \"%s" S_COLOR_WHITE " hit the fraglimit.\n\"",
					cl->pers.netname ) );
				return;
			}
		}
	}

	if ( g_gametype.integer >= GT_CTF && g_capturelimit.integer ) {

		if ( level.teamScores[TEAM_RED] >= g_capturelimit.integer ) {
			G_BroadcastServerCommand( -1, "print \"Red hit the capturelimit.\n\"" );
			LogExit( "Capturelimit hit." );
			return;
		}

		if ( level.teamScores[TEAM_BLUE] >= g_capturelimit.integer ) {
			G_BroadcastServerCommand( -1, "print \"Blue hit the capturelimit.\n\"" );
			LogExit( "Capturelimit hit." );
			return;
		}
	}
}


void ClearBodyQue( void ) {	// RWA: exported for g_rwa_rounds.c
	int	i;
	gentity_t	*ent;

	for ( i = 0 ; i < BODY_QUEUE_SIZE ; i++ ) {
		ent = level.bodyQue[ i ];
		if ( ent->r.linked || ent->physicsObject ) {
			trap_UnlinkEntity( ent );
			ent->physicsObject = qfalse;
		}
	}
}


static void G_WarmupEnd( void ) 
{
	gclient_t *client;
	gentity_t *ent;
	int i, t;

	// remove corpses
	ClearBodyQue();

	// return flags
	Team_ResetFlags();

	memset( level.teamScores, 0, sizeof( level.teamScores ) );

	level.warmupTime = 0;
	level.startTime = level.time;

	trap_SetConfigstring( CS_SCORES1, "0" );
	trap_SetConfigstring( CS_SCORES2, "0" );
	trap_SetConfigstring( CS_WARMUP, "" );
	trap_SetConfigstring( CS_LEVEL_START_TIME, va( "%i", level.startTime ) );
	
	client = level.clients;
	for ( i = 0; i < level.maxclients; i++, client++ ) {
		
		if ( client->pers.connected != CON_CONNECTED )
			continue;

		// reset player awards
		client->ps.persistant[PERS_IMPRESSIVE_COUNT] = 0;
		client->ps.persistant[PERS_EXCELLENT_COUNT] = 0;
		client->ps.persistant[PERS_DEFEND_COUNT] = 0;
		client->ps.persistant[PERS_ASSIST_COUNT] = 0;
		client->ps.persistant[PERS_GAUNTLET_FRAG_COUNT] = 0;

		client->ps.persistant[PERS_SCORE] = 0;
		client->ps.persistant[PERS_CAPTURES] = 0;

		// RWA: the match starts here, so the scoreboard stats start over with
		// the score (they now outlive team changes, so ClientBegin no longer
		// clears them, and this restart does not reconnect the clients)
		client->ps.persistant[PERS_KILLED] = 0;
		client->accuracy_shots = client->accuracy_hits = 0;
		memset( &client->rwaStats, 0, sizeof( client->rwaStats ) );
		G_AwardsReset( client );	// RWA: the award state starts over with the match

		client->ps.persistant[PERS_ATTACKER] = ENTITYNUM_NONE;
		client->ps.persistant[PERS_ATTACKEE_ARMOR] = 0;
		client->damage.enemy = client->damage.team = 0;

		client->ps.stats[STAT_CLIENTS_READY] = 0;
		client->ps.stats[STAT_HOLDABLE_ITEM] = 0;
		client->pers.ready = qfalse;	// RWA: ready-up is over once the match starts

		memset( &client->ps.powerups, 0, sizeof( client->ps.powerups ) );

		ClientUserinfoChanged( i ); // set max.health etc.

		if ( client->sess.sessionTeam != TEAM_SPECTATOR ) {
			ClientSpawn( level.gentities + i );
		}

		trap_SendServerCommand( i, "map_restart" );
	}

	// respawn items, remove projectiles, etc.
	ent = level.gentities + MAX_CLIENTS;
	for ( i = MAX_CLIENTS; i < level.num_entities ; i++, ent++ ) {

		if ( !ent->inuse || ent->freeAfterEvent )
			continue;

		if ( ent->tag == TAG_DONTSPAWN ) {
			ent->nextthink = 0;
			continue;
		}

		if ( ent->s.eType == ET_ITEM && ent->item ) {

			// already processed in Team_ResetFlags()
			if ( ent->item->giTag == PW_NEUTRALFLAG || ent->item->giTag == PW_REDFLAG || ent->item->giTag == PW_BLUEFLAG )
				continue;

			// remove dropped items
			if ( ent->flags & FL_DROPPED_ITEM ) {
				ent->nextthink = level.time;
				continue;
			}

			// respawn picked up items
			t = SpawnTime( ent, qtrue );
			if ( t != 0 ) {
				// hide items with defined spawn time
				ent->s.eFlags |= EF_NODRAW;
				ent->r.svFlags |= SVF_NOCLIENT;
				ent->r.contents = 0;
				ent->activator = NULL;
				ent->think = RespawnItem;
			} else {
				t = FRAMETIME;
				if ( ent->activator ) {
					ent->activator = NULL;
					ent->think = RespawnItem;
				}
			}
			if ( ent->random ) {
				t += (crandom() * ent->random) * 1000;
				if ( t < FRAMETIME ) {
					t = FRAMETIME;
				}
			}
			ent->nextthink = level.time + t;

		} else if ( ent->s.eType == ET_MISSILE ) {
			// remove all launched missiles
			G_FreeEntity( ent );
		}
	}
	G_RoundOnWarmupEnd();	// RWA: begin Round 1 countdown in round-based modes

}


/*
========================================================================

FUNCTIONS CALLED EVERY FRAME

========================================================================
*/


/*
=============
RWA_ReadyPhase

RWA: Quake Live style ready-up. While a warmup is running
(level.warmupTime != 0) players type /ready (or /readyup) and the countdown
only starts once sv_warmupReadyPercentage of the playing humans are ready.
Ready-up is a mode rule (readyUp): every mode uses it; single player does not.
=============
*/
qboolean RWA_ReadyPhase( void ) {	// RWA
	// RWA: mode rule; single player has no ready-up (bg_modeSinglePlayer)
	return ( G_Mode()->readyUp && level.warmupTime != 0 && !level.intermissiontime ) ? qtrue : qfalse;
}


/*
=============
RWA_ClientReady

RWA: bots are never ready and are not counted (QL): only humans can start a
match, so a server with only bots stays in warmup.
=============
*/
qboolean RWA_ClientReady( const gclient_t *cl ) {	// RWA
	if ( g_entities[ cl - level.clients ].r.svFlags & SVF_BOT ) {
		return qfalse;
	}
	return cl->pers.ready;
}


/*
=============
RWA_ReadyCheck

RWA: qtrue when enough playing HUMANS are ready. Bots
neither count nor block, and at least one human must be ready, so bots can
never start a match. Otherwise holds the warmup at "waiting" (aborting a
running countdown, like stock does when a player leaves) and puts
"-1 <ready> <needed>" in CS_WARMUP so cgame can show the count; atoi() of it
is still -1.
=============
*/
static qboolean RWA_ReadyCheck( void ) {	// RWA
	int			i, playing, ready, needed;
	float		pct;
	gclient_t	*cl;

	playing = ready = 0;
	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[i];
		if ( cl->pers.connected != CON_CONNECTED || cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		if ( g_entities[i].r.svFlags & SVF_BOT ) {
			continue;	// RWA: bots are not counted
		}
		playing++;
		if ( RWA_ClientReady( cl ) ) {
			ready++;
		}
	}

	pct = sv_warmupReadyPercentage.value;
	if ( pct > 1.0f ) {
		pct = 1.0f;
	}
	needed = (int)( pct * playing + 0.9999f );	// RWA: round up
	if ( needed < 1 ) {
		needed = 1;
	}
	if ( ready >= needed ) {
		return qtrue;
	}

	if ( level.warmupTime != -1 ) {
		level.warmupTime = -1;
		G_LogPrintf( "Warmup:\n" );
	}
	trap_SetConfigstring( CS_WARMUP, va( "-1 %i %i", ready, needed ) );
	return qfalse;
}


/*
=============
RWA_CheckForfeit

RWA: QL style forfeit. When a match is running and no human is playing any
more (only bots), the match is forfeited: the SAME map restarts (map_restart,
no map change, no rotation advance, no end-of-match vote) and the game goes
back to warmup, where bots fill spots per bot_minplayers and wait for a
human to /ready. Only humans who are playing count; a human who is just
spectating does not keep the match going. If other humans are still playing
nothing happens (bot_minplayers backfills as stock). Also applies in single
player (the human leaving mid-match restarts the same map with spmap, so it
stays single player).
=============
*/
static void RWA_CheckForfeit( void ) {	// RWA
	int			i;
	char		cmd[ MAX_CVAR_VALUE_STRING ];

	// match must be running (warmupTime 0), not at the end screen, not restarting
	if ( level.warmupTime != 0 || level.intermissiontime || level.restarted ) {
		return;
	}
	if ( level.numPlayingClients == 0 ) {
		return;
	}
	for ( i = 0; i < level.maxclients; i++ ) {
		if ( level.clients[i].pers.connected == CON_CONNECTED
			&& level.clients[i].sess.sessionTeam != TEAM_SPECTATOR
			&& !( g_entities[i].r.svFlags & SVF_BOT ) ) {
			return;		// a human is still playing
		}
	}

	G_LogPrintf( "Forfeit: no human players left\n" );
	G_BroadcastServerCommand( -1, "print \"All human players left. The match is forfeit; restarting the map.\n\"" );
	// RWA: same choice G_LoadMapEx makes for the current map
	if ( level.time > 12*60*60*1000 || level.denyMapRestart ) {
		// RWA: "map" turns single player into FFA (SV_Map_f); spmap keeps it
		BG_sprintf( cmd, "%s \"%s\"\n", g_gametype.integer == GT_SINGLE_PLAYER ? "spmap" : "map", g_mapname.string );
	} else {
		Q_strcpy( cmd, "map_restart 0\n" );
	}
	G_QueueMapCommand( cmd, g_mapname.string, 0 );
}


/*
=============
CheckTournament

Once a frame, check for changes in tournement player state
=============
*/
static void CheckTournament( void ) {

	// check because we run 3 game frames before calling Connect and/or ClientBegin
	// for clients on a map_restart
	if ( level.numPlayingClients == 0 ) {
		return;
	}

	if ( g_gametype.integer == GT_TOURNAMENT ) {

		// pull in a spectator if needed
		if ( level.numPlayingClients < ( G_Mode()->multitourney ? G_MT_MaxPlayingClients() : 2 ) ) {	// RWA
			AddTournamentPlayer();
		}

		// if we don't have two players, go back to "waiting for players"
		if ( G_Mode()->multitourney ? ( level.numPlayingClients < 2 ) : ( level.numPlayingClients != 2 ) ) {	// RWA
			if ( level.warmupTime != -1 ) {
				level.warmupTime = -1;
				trap_SetConfigstring( CS_WARMUP, va("%i", level.warmupTime) );
				G_LogPrintf( "Warmup:\n" );
			}
			return;
		}

		if ( level.warmupTime == 0 ) {
			return;
		}

		// if the warmup is changed at the console, restart it
		if ( g_warmup.modificationCount != level.warmupModificationCount ) {
			level.warmupModificationCount = g_warmup.modificationCount;
			level.warmupTime = -1;
		}

		// RWA: QL ready-up: hold the warmup until enough players are ready
		if ( !RWA_ReadyCheck() ) {
			return;
		}

		// if all players have arrived, start the countdown
		if ( level.warmupTime < 0 ) {
			if ( G_Mode()->multitourney ? ( level.numPlayingClients >= 2 ) : ( level.numPlayingClients == 2 ) ) {	// RWA
				if ( g_warmup.integer > 0 ) {
					level.warmupTime = level.time + g_warmup.integer * 1000;
				} else {
					level.warmupTime = 0;
				}

				trap_SetConfigstring( CS_WARMUP, va("%i", level.warmupTime) );
			}
			return;
		}

		// if the warmup time has counted down, restart
		if ( level.time > level.warmupTime ) {
			G_WarmupEnd();
			return;
		}
	} else if ( level.warmupTime != 0 && !G_Mode()->readyUp ) {
		// RWA: no ready-up (single player): a fixed startCountdown once every
		// arena bot has joined, or after startTimeout if one never does.
		// Separate from g_warmup; g_minPlayers does not gate it.
		const bg_mode_t *m = G_Mode();

		if ( level.warmupTime < 0 ) {
			if ( !G_BotsAllJoined() && level.time - level.startTime < m->startTimeout * 1000 ) {
				return;
			}
			level.warmupTime = level.time + m->startCountdown * 1000;
			trap_SetConfigstring( CS_WARMUP, va( "%i", level.warmupTime ) );
			return;
		}

		if ( level.time > level.warmupTime ) {
			G_WarmupEnd();
			return;
		}
	} else if ( level.warmupTime != 0 ) {	// RWA: QL ready-up (every mode with readyUp)

		int		counts[TEAM_NUM_TEAMS];
		qboolean	notEnough = qfalse;

		if ( g_gametype.integer >= GT_TEAM ) {
			counts[TEAM_BLUE] = TeamConnectedCount( -1, TEAM_BLUE );
			counts[TEAM_RED] = TeamConnectedCount( -1, TEAM_RED );

			// RWA: g_minTeamPlayers per team (was g_teamSizeMinimum, a fixed 1)
			if ( counts[TEAM_RED] < g_minTeamPlayers.integer || counts[TEAM_BLUE] < g_minTeamPlayers.integer
				|| counts[TEAM_RED] < 1 || counts[TEAM_BLUE] < 1 ) {
				notEnough = qtrue;
			}
		} else {
			// RWA: g_minPlayers (FFA-type); was a fixed 2. Values below 1 count as 1.
			// Tourney is handled above and still waits for exactly 2.
			int minPlayers = g_minPlayers.integer;
			if ( minPlayers < 1 ) {
				minPlayers = 1;
			}
			if ( level.numPlayingClients < minPlayers ) {
				notEnough = qtrue;
			}
		}

		if ( notEnough ) {
			if ( level.warmupTime != -1 ) {
				level.warmupTime = -1;
				trap_SetConfigstring( CS_WARMUP, va("%i", level.warmupTime) );
				G_LogPrintf( "Warmup:\n" );
			}
			return; // still waiting for team members
		}

		if ( level.warmupTime == 0 ) {
			return;
		}

		// if the warmup is changed at the console, restart it
		if ( g_warmup.modificationCount != level.warmupModificationCount ) {
			level.warmupModificationCount = g_warmup.modificationCount;
			level.warmupTime = -1;
		}

		// RWA: QL ready-up: hold the warmup until enough players are ready
		if ( !RWA_ReadyCheck() ) {
			return;
		}

		// if all players have arrived, start the countdown
		if ( level.warmupTime < 0 ) {
			if ( g_warmup.integer > 0 ) {
				level.warmupTime = level.time + g_warmup.integer * 1000;
			} else {
				level.warmupTime = 0;
			}

			trap_SetConfigstring( CS_WARMUP, va("%i", level.warmupTime) );
			return;
		}

		// if the warmup time has counted down, restart
		if ( level.time > level.warmupTime ) {
			G_WarmupEnd();
			return;
		}
	}
}


/*
==================
CheckVote
==================
*/
static void CheckVote( void ) {
	
	if ( level.voteExecuteTime ) {
		 if ( level.voteExecuteTime < level.time ) {
			level.voteExecuteTime = 0;
			// RWA: enforce vote-kick admin reason and owner protection on execution
			if ( level.voteKickTarget >= 0 &&
				( !Q_strncmp( level.voteString, "kick ", 5 ) || !Q_strncmp( level.voteString, "clientkick ", 11 ) ) ) {
				if ( trap_RWA_Admin ) {
					trap_RWA_Admin( RWA_ADMIN_DROP_CLIENT, level.voteKickTarget, 0,
						level.voteKickByAdmin ? "You were kicked by admin" : "was kicked by vote", NULL, NULL, 0 );
				}
				level.voteKickTarget = -1;
				level.voteKickByAdmin = qfalse;
			} else {
				trap_SendConsoleCommand( EXEC_APPEND, va( "%s\n", level.voteString ) );
			}
		 }
		 return;
	}

	if ( !level.voteTime ) {
		return;
	}

	if ( level.time - level.voteTime >= VOTE_TIME ) {
		G_BroadcastServerCommand( -1, "print \"Vote failed.\n\"" );
	} else {
		// ATVI Q3 1.32 Patch #9, WNF
		if ( level.voteYes > level.numVotingClients/2 ) {
			// execute the command, then remove the vote
			G_BroadcastServerCommand( -1, "print \"Vote passed.\n\"" );
			level.voteExecuteTime = level.time + 3000;
		} else if ( level.voteNo >= level.numVotingClients/2 ) {
			// same behavior as a timeout
			G_BroadcastServerCommand( -1, "print \"Vote failed.\n\"" );
		} else {
			// still waiting for a majority
			return;
		}
	}

	level.voteTime = 0;
	trap_SetConfigstring( CS_VOTE_TIME, "" );
}


/*
==================
PrintTeam
==================
*/
static void PrintTeam( team_t team, const char *message ) {
	int i;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].sess.sessionTeam != team )
			continue;
		if ( level.clients[i].pers.connected != CON_CONNECTED )
			continue;
		trap_SendServerCommand( i, message );
	}
}


/*
==================
SetLeader
==================
*/
void SetLeader( team_t team, int client ) {
	int i;

	if ( level.clients[client].pers.connected == CON_DISCONNECTED ) {
		PrintTeam( team, va("print \"%s "S_COLOR_STRIP"is not connected\n\"", level.clients[client].pers.netname) );
		return;
	}
	if (level.clients[client].sess.sessionTeam != team) {
		PrintTeam( team, va("print \"%s "S_COLOR_STRIP"is not on the team anymore\n\"", level.clients[client].pers.netname) );
		return;
	}
	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if (level.clients[i].sess.sessionTeam != team)
			continue;
		if (level.clients[i].sess.teamLeader) {
			level.clients[i].sess.teamLeader = qfalse;
			ClientUserinfoChanged( i );
		}
	}
	level.clients[client].sess.teamLeader = qtrue;
	ClientUserinfoChanged( client );
	PrintTeam( team, va("print \"%s is the new team leader\n\"", level.clients[client].pers.netname) );
}


/*
==================
CheckTeamLeader
==================
*/
void CheckTeamLeader( team_t team ) {
	int i;
	int	max_score, max_id;
	int	max_bot_score, max_bot_id;

	for ( i = 0 ; i < level.maxclients ; i++ ) {

		if ( level.clients[i].sess.sessionTeam != team || level.clients[i].pers.connected == CON_DISCONNECTED )
			continue;

		if ( level.clients[i].sess.teamLeader )
			return;
	}

	// no leaders? find player with highest score
	max_score = SHRT_MIN;
	max_id = -1;
	max_bot_score = SHRT_MIN;
	max_bot_id = -1;

	for ( i = 0 ; i < level.maxclients ; i++ ) {

		if ( level.clients[i].sess.sessionTeam != team )
			continue;

		if ( g_entities[i].r.svFlags & SVF_BOT ) {
			if ( level.clients[i].ps.persistant[PERS_SCORE] > max_bot_score ) {
				max_bot_score = level.clients[i].ps.persistant[PERS_SCORE];
				max_bot_id = i;
			}
		} else {
			if ( level.clients[i].ps.persistant[PERS_SCORE] > max_score ) {
				max_score = level.clients[i].ps.persistant[PERS_SCORE];
				max_id = i;
			}
		}
	}

	if ( max_id != -1 ) {
		SetLeader( team, max_id ); 
		return;
	}

	if ( max_bot_id != -1 ) {
		SetLeader( team, max_bot_id );
		return;
	}
}


/*
==================
CheckTeamVote
==================
*/
static void CheckTeamVote( team_t team ) {
	int cs_offset;

	if ( team == TEAM_RED )
		cs_offset = 0;
	else if ( team == TEAM_BLUE )
		cs_offset = 1;
	else
		return;

	if ( !level.teamVoteTime[cs_offset] ) {
		return;
	}
	if ( level.time - level.teamVoteTime[cs_offset] >= VOTE_TIME ) {
		G_BroadcastServerCommand( -1, "print \"Team vote failed.\n\"" );
	} else {
		if ( level.teamVoteYes[cs_offset] > level.numteamVotingClients[cs_offset]/2 ) {
			// execute the command, then remove the vote
			G_BroadcastServerCommand( -1, "print \"Team vote passed.\n\"" );
			//
			if ( !Q_strncmp( "leader", level.teamVoteString[cs_offset], 6) ) {
				//set the team leader
				SetLeader(team, atoi(level.teamVoteString[cs_offset] + 7));
			}
			else {
				trap_SendConsoleCommand( EXEC_APPEND, va("%s\n", level.teamVoteString[cs_offset] ) );
			}
		} else if ( level.teamVoteNo[cs_offset] >= level.numteamVotingClients[cs_offset]/2 ) {
			// same behavior as a timeout
			G_BroadcastServerCommand( -1, "print \"Team vote failed.\n\"" );
		} else {
			// still waiting for a majority
			return;
		}
	}
	level.teamVoteTime[cs_offset] = 0;
	trap_SetConfigstring( CS_TEAMVOTE_TIME + cs_offset, "" );

}


/*
==================
CheckCvars
==================
*/
void CheckCvars( void ) {
	static int lastMod = -1;

	if ( lastMod != g_password.modificationCount ) {
		lastMod = g_password.modificationCount;
		if ( g_password.string[0] && Q_stricmp( g_password.string, "none" ) != 0 ) {
			trap_Cvar_Set( "g_needpass", "1" );
		} else {
			trap_Cvar_Set( "g_needpass", "0" );
		}
	}
}


/*
=============
G_RunThink

Runs thinking code for this frame if necessary
=============
*/
void G_RunThink( gentity_t *ent ) {
	int	thinktime;

	thinktime = ent->nextthink;
	if (thinktime <= 0) {
		return;
	}
	if (thinktime > level.time) {
		return;
	}
	
	ent->nextthink = 0;
	if ( !ent->think ) {
		G_Error ( "NULL ent->think");
	} else {
		ent->think (ent);
	}
}


/*
================
G_RunFrame

Advances the non-player objects in the world
================
*/
static void G_RunFrame( int levelTime ) {
	int			i;
	gentity_t	*ent;
	gclient_t	*client;
	static	gentity_t *missiles[ MAX_GENTITIES - MAX_CLIENTS ];
	int		numMissiles;
	
	// if we are waiting for the level to restart, do nothing
	if ( level.restarted ) {
		// RWA: ...but not forever: if the engine refused the queued map change, resume (G_QueueMapCommand)
		G_MapCommandWatchdog( levelTime );
		if ( level.restarted ) {
			return;
		}
	}

	level.framenum++;
	level.previousTime = level.time;
	level.time = levelTime;
	level.msec = level.time - level.previousTime;

	// get any cvar changes
	G_UpdateCvars();

	numMissiles = 0;

	//
	// go through all allocated objects
	//
	ent = &g_entities[0];
	for (i=0 ; i<level.num_entities ; i++, ent++) {
		if ( !ent->inuse ) {
			continue;
		}

		// clear events that are too old
		if ( level.time - ent->eventTime > EVENT_VALID_MSEC ) {
			if ( ent->s.event ) {
				ent->s.event = 0;	// &= EV_EVENT_BITS;
				if ( ent->client ) {
					ent->client->ps.externalEvent = 0;
					// predicted events should never be set to zero
					//ent->client->ps.events[0] = 0;
					//ent->client->ps.events[1] = 0;
				}
			}
			if ( ent->freeAfterEvent ) {
				// tempEntities or dropped items completely go away after their event
				G_FreeEntity( ent );
				continue;
			} else if ( ent->unlinkAfterEvent ) {
				// items that will respawn will hide themselves after their pickup event
				ent->unlinkAfterEvent = qfalse;
				trap_UnlinkEntity( ent );
			}
		}

		// temporary entities don't think
		if ( ent->freeAfterEvent ) {
			continue;
		}

		if ( !ent->r.linked && ent->neverFree ) {
			continue;
		}

		if ( ent->s.eType == ET_MISSILE ) {
			// queue for unlagged pass
			missiles[ numMissiles ] = ent;
			numMissiles++;
			continue;
		}

		if ( ent->s.eType == ET_ITEM || ent->physicsObject ) {
			G_MT_LinkGameId( ent->rwaGameId );	// RWA
			G_RunItem( ent );
			continue;
		}

		if ( ent->s.eType == ET_MOVER ) {
			G_MT_LinkGameId( ent->rwaGameId );	// RWA
			G_RunMover( ent );
			continue;
		}

		if ( i < MAX_CLIENTS ) {
			client = ent->client;
			client->sess.spectatorTime += level.msec; 
			if ( client->pers.connected == CON_CONNECTED ) {
				G_MT_LinkGameId( ent->rwaGameId );	// RWA
				G_RunClient( ent );
			}
			continue;
		}

		G_MT_LinkGameId( ent->rwaGameId );	// RWA
		G_RunThink( ent );
	}

	if ( numMissiles ) {
		// unlagged
		G_TimeShiftAllClients( level.previousTime, NULL );
		// run missiles
		for ( i = 0; i < numMissiles; i++ ) {
			G_MT_LinkGameId( missiles[ i ]->rwaGameId );	// RWA
			G_RunMissile( missiles[ i ] );
		}
		// unlagged
		G_UnTimeShiftAllClients( NULL );
	}

	// perform final fixups on the players
	ent = &g_entities[0];
	for (i = 0 ; i < level.maxclients ; i++, ent++ ) {
		if ( ent->inuse ) {
			G_MT_LinkGameId( ent->rwaGameId );	// RWA
			ClientEndFrame( ent );
		}
	}

	G_MT_LinkGameId( RWA_MT_GAMEID_ANY );	// RWA: relink all arenas for snapshot generation

	// RWA: bots-only match: forfeit and restart the map (ready-up on)
	RWA_CheckForfeit();

	// see if it is time to do a tournement restart
	CheckTournament();

	// RWA: round state machine (CA, RWA, TA, Freeze, Infected)
	G_RoundFrame();

	// RWA: queue (TODO 37): the first in line takes a free slot
	G_CheckQueue();

	// see if it is time to end the level
	CheckExitRules();

	// update to team status?
	CheckTeamStatus();

	// cancel vote if timed out
	CheckVote();

	// check team votes
	CheckTeamVote( TEAM_RED );
	CheckTeamVote( TEAM_BLUE );

	// for tracking changes
	CheckCvars();

	if (g_listEntity.integer) {
		for (i = 0; i < MAX_GENTITIES; i++) {
			G_Printf("%4i: %s\n", i, g_entities[i].classname);
		}
		trap_Cvar_Set("g_listEntity", "0");
	}

	// unlagged
	level.frameStartTime = trap_Milliseconds();
}
