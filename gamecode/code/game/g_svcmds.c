// Copyright (C) 1999-2000 Id Software, Inc.
//

// this file holds commands that can be executed by the server console, but not remote clients

#include "g_local.h"


/*
==============================================================================

PACKET FILTERING
 

You can add or remove addresses from the filter list with:

addip <ip>
removeip <ip>

The ip address is specified in dot format, and you can use '*' to match any value
so you can specify an entire class C network with "addip 192.246.40.*"

Removeip will only remove an address specified exactly the same way.  You cannot addip a subnet, then removeip a single host.

listip
Prints the current list of filters.

g_filterban <0 or 1>

If 1 (the default), then ip addresses matching the current list will be prohibited from entering the game.  This is the default setting.

If 0, then only addresses matching the list will be allowed.  This lets you easily set up a private game, or a game that only allows players from your local network.

TTimo NOTE: for persistence, bans are stored in g_banIPs cvar MAX_CVAR_VALUE_STRING
The size of the cvar string buffer is limiting the banning to around 20 masks
this could be improved by putting some g_banIPs2 g_banIps3 etc. maybe
still, you should rely on PB for banning instead

==============================================================================
*/

typedef struct ipFilter_s
{
	unsigned	mask;
	unsigned	compare;
} ipFilter_t;

#define	MAX_IPFILTERS	1024

static ipFilter_t	ipFilters[MAX_IPFILTERS];
static int			numIPFilters;

/*
=================
StringToFilter
=================
*/
static qboolean StringToFilter (char *s, ipFilter_t *f)
{
	char	num[128];
	int		i, j;
	byte	b[4];
	byte	m[4];
	
	for (i=0 ; i<4 ; i++)
	{
		b[i] = 0;
		m[i] = 0;
	}
	
	for (i=0 ; i<4 ; i++)
	{
		if (*s < '0' || *s > '9')
		{
			if (*s == '*') // 'match any'
			{
				// b[i] and m[i] to 0
				s++;
				if (!*s)
					break;
				s++;
				continue;
			}
			G_Printf( "Bad filter address: %s\n", s );
			return qfalse;
		}
		
		j = 0;
		while (*s >= '0' && *s <= '9')
		{
			num[j++] = *s++;
		}
		num[j] = 0;
		b[i] = atoi(num);
		m[i] = 255;

		if (!*s)
			break;
		s++;
	}
	
	f->mask = *(unsigned *)m;
	f->compare = *(unsigned *)b;
	
	return qtrue;
}

/*
=================
UpdateIPBans
=================
*/
static void UpdateIPBans (void)
{
	byte	b[4];
	byte	m[4];
	int		i,j;
	char	iplist_final[MAX_CVAR_VALUE_STRING];
	char	ip[64];

	*iplist_final = 0;
	for (i = 0 ; i < numIPFilters ; i++)
	{
		if (ipFilters[i].compare == 0xffffffff)
			continue;

		*(unsigned *)b = ipFilters[i].compare;
		*(unsigned *)m = ipFilters[i].mask;
		*ip = 0;
		for (j = 0 ; j < 4 ; j++)
		{
			if (m[j]!=255)
				Q_strcat(ip, sizeof(ip), "*");
			else
				Q_strcat(ip, sizeof(ip), va("%i", b[j]));
			Q_strcat(ip, sizeof(ip), (j<3) ? "." : " ");
		}		
		if (strlen(iplist_final)+strlen(ip) < MAX_CVAR_VALUE_STRING)
		{
			Q_strcat( iplist_final, sizeof(iplist_final), ip);
		}
		else
		{
			Com_Printf("g_banIPs overflowed at MAX_CVAR_VALUE_STRING\n");
			break;
		}
	}

	trap_Cvar_Set( "g_banIPs", iplist_final );
}

/*
=================
G_FilterPacket
=================
*/
qboolean G_FilterPacket (char *from)
{
	int		i;
	unsigned	in;
	byte m[4];
	char *p;

	i = 0;
	p = from;
	while (*p && i < 4) {
		m[i] = 0;
		while (*p >= '0' && *p <= '9') {
			m[i] = m[i]*10 + (*p - '0');
			p++;
		}
		if (!*p || *p == ':')
			break;
		i++, p++;
	}
	
	in = *(unsigned *)m;

	for (i=0 ; i<numIPFilters ; i++)
		if ( (in & ipFilters[i].mask) == ipFilters[i].compare)
			return g_filterBan.integer != 0;

	return g_filterBan.integer == 0;
}

/*
=================
AddIP
=================
*/
static void AddIP( char *str )
{
	int		i;

	for (i = 0 ; i < numIPFilters ; i++)
		if (ipFilters[i].compare == 0xffffffff)
			break;		// free spot
	if (i == numIPFilters)
	{
		if (numIPFilters == MAX_IPFILTERS)
		{
			G_Printf ("IP filter list is full\n");
			return;
		}
		numIPFilters++;
	}
	
	if (!StringToFilter (str, &ipFilters[i]))
		ipFilters[i].compare = 0xffffffffu;

	UpdateIPBans();
}

/*
=================
G_ProcessIPBans
=================
*/
void G_ProcessIPBans(void) 
{
	char *s, *t;
	char		str[MAX_CVAR_VALUE_STRING];

	Q_strncpyz( str, g_banIPs.string, sizeof(str) );

	for (t = s = g_banIPs.string; *t; /* */ ) {
		s = strchr(s, ' ');
		if (!s)
			break;
		while (*s == ' ')
			*s++ = 0;
		if (*t)
			AddIP( t );
		t = s;
	}
}


/*
=================
Svcmd_AddIP_f
=================
*/
void Svcmd_AddIP_f (void)
{
	char		str[MAX_TOKEN_CHARS];

	if ( trap_Argc() < 2 ) {
		G_Printf("Usage:  addip <ip-mask>\n");
		return;
	}

	trap_Argv( 1, str, sizeof( str ) );

	AddIP( str );

}

/*
=================
Svcmd_RemoveIP_f
=================
*/
void Svcmd_RemoveIP_f (void)
{
	ipFilter_t	f;
	int			i;
	char		str[MAX_TOKEN_CHARS];

	if ( trap_Argc() < 2 ) {
		G_Printf("Usage:  sv removeip <ip-mask>\n");
		return;
	}

	trap_Argv( 1, str, sizeof( str ) );

	if (!StringToFilter (str, &f))
		return;

	for (i=0 ; i<numIPFilters ; i++) {
		if (ipFilters[i].mask == f.mask	&&
			ipFilters[i].compare == f.compare) {
			ipFilters[i].compare = 0xffffffffu;
			G_Printf ("Removed.\n");

			UpdateIPBans();
			return;
		}
	}

	G_Printf ( "Didn't find %s.\n", str );
}

/*
===================
Svcmd_EntityList_f
===================
*/
void	Svcmd_EntityList_f (void) {
	int			e;
	gentity_t		*check;

	check = g_entities;
	for (e = 0; e < level.num_entities ; e++, check++) {
		if ( !check->inuse ) {
			continue;
		}
		G_Printf("%3i:", e);
		switch ( check->s.eType ) {
		case ET_GENERAL:
			G_Printf("ET_GENERAL          ");
			break;
		case ET_PLAYER:
			G_Printf("ET_PLAYER           ");
			break;
		case ET_ITEM:
			G_Printf("ET_ITEM             ");
			break;
		case ET_MISSILE:
			G_Printf("ET_MISSILE          ");
			break;
		case ET_MOVER:
			G_Printf("ET_MOVER            ");
			break;
		case ET_BEAM:
			G_Printf("ET_BEAM             ");
			break;
		case ET_PORTAL:
			G_Printf("ET_PORTAL           ");
			break;
		case ET_SPEAKER:
			G_Printf("ET_SPEAKER          ");
			break;
		case ET_PUSH_TRIGGER:
			G_Printf("ET_PUSH_TRIGGER     ");
			break;
		case ET_TELEPORT_TRIGGER:
			G_Printf("ET_TELEPORT_TRIGGER ");
			break;
		case ET_INVISIBLE:
			G_Printf("ET_INVISIBLE        ");
			break;
		case ET_GRAPPLE:
			G_Printf("ET_GRAPPLE          ");
			break;
		default:
			G_Printf("%3i                 ", check->s.eType);
			break;
		}

		if ( check->classname ) {
			G_Printf("%s", check->classname);
		}
		G_Printf("\n");
	}
}

gclient_t	*ClientForString( const char *s ) {
	gclient_t	*cl;
	int			i;
	int			idnum;

	// numeric values are just slot numbers
	if ( s[0] >= '0' && s[0] <= '9' ) {
		idnum = atoi( s );
		if ( idnum < 0 || idnum >= level.maxclients ) {
			Com_Printf( "Bad client slot: %i\n", idnum );
			return NULL;
		}

		cl = &level.clients[idnum];
		if ( cl->pers.connected == CON_DISCONNECTED ) {
			G_Printf( "Client %i is not connected\n", idnum );
			return NULL;
		}
		return cl;
	}

	// check for a name match
	for ( i=0 ; i < level.maxclients ; i++ ) {
		cl = &level.clients[i];
		if ( cl->pers.connected == CON_DISCONNECTED ) {
			continue;
		}
		if ( !Q_stricmp( cl->pers.netname, s ) ) {
			return cl;
		}
	}

	G_Printf( "User %s is not on the server\n", s );

	return NULL;
}

/*
===================
Svcmd_ForceTeam_f

forceteam <player> <team>
===================
*/
void	Svcmd_ForceTeam_f( void ) {
	gclient_t	*cl;
	char		str[MAX_TOKEN_CHARS];

	if ( trap_Argc() < 3 ) {
		G_Printf("Usage: forceteam <player> <team>\n");
		return;
	}

	// find the player
	trap_Argv( 1, str, sizeof( str ) );
	cl = ClientForString( str );
	if ( !cl ) {
		return;
	}

	// set the team
	trap_Argv( 2, str, sizeof( str ) );
	SetTeam( &g_entities[cl - level.clients], str );
}


void Svcmd_Rotate_f( void ) {
	char	str[MAX_TOKEN_CHARS];
	int		line;	// RWA: rotate <line> jumps to that server_mapPoolFile line

	line = 0;
	if ( trap_Argc() >= 2 ) {
		trap_Argv( 1, str, sizeof( str ) );
		line = atoi( str );
	}

	if ( !G_RotationRotate( line ) ) {	// RWA: pool / random rotation (was ParseMapRotation)
		// RWA: same vstr nextmap path as ExitLevel (queue + watchdog)
		G_QueueNextmap();
	}
}


char	*ConcatArgs( int start );

/*
=================
Svcmd_Mode_f

RWA: mode [name]
No argument: print the running mode and the mode list.
With a name: pick that mode. g_gametype is set the normal latched way and
the presets apply on the next map change or map_restart, like a Q3
g_gametype change. Admins may pick any available mode; server_availableModes
only limits votes.
=================
*/
void Svcmd_Mode_f( void ) {
	char name[MAX_TOKEN_CHARS];
	char list[MAX_STRING_CHARS];
	const bg_mode_t *m;
	int i;

	if ( trap_Argc() < 2 ) {
		G_Printf( "mode: %s", G_CurrentModeName()[0] ? G_CurrentModeName() : "none" );
		if ( g_modePending.string[0] ) {
			G_Printf( "  (next: %s)", g_modePending.string );
		}
		G_Printf( "\nusage: mode <name>\n" );
		for ( i = 0; i < bg_numModes; i++ ) {
			m = &bg_modeTable[i];
			G_Printf( "  %-6s %-22s %-11s %s\n", m->name, m->title, m->group,
				!m->available ? "not available yet" :
				BG_ModeListHas( g_serverAvailModes.string, m->name ) ? "votable" : "admin only" );
		}
		G_ModeList( list, sizeof( list ), qtrue );
		G_Printf( "server_availableModes: \"%s\" -> votable: %s\n", g_serverAvailModes.string,
			list[0] ? list : "none" );
		return;
	}

	trap_Argv( 1, name, sizeof( name ) );
	m = BG_ModeForName( name );
	if ( !m ) {
		G_Printf( "Unknown mode \"%s\". Type mode for the list.\n", name );
		return;
	}
	if ( !m->available ) {
		G_Printf( "Mode %s is not available yet.\n", m->name );
		return;
	}

	trap_Cvar_Set( "g_modePending", m->name );
	// RWA: console set keeps the CVAR_LATCH behaviour of g_gametype
	trap_SendConsoleCommand( EXEC_INSERT, va( "g_gametype %i\n", m->gametype ) );
	G_BroadcastServerCommand( -1, va( "print \"Mode %s (%s) applies on the next map change or map_restart.\n\"",
		m->title, m->name ) );
}


/*
=================
Svcmd_ReadyAll_f

RWA: readyall
Admin command: ready up every playing human during a ready-up warmup, so
CheckTournament starts the match countdown on the next frame. Bots are not
readied and not counted (RWA_ClientReady), like /ready. Uses the same gates
as CheckTournament: enough players (tournament: exactly 2; team modes:
g_minTeamPlayers per team; FFA-type: g_minPlayers), and at least one
playing human.
=================
*/
void Svcmd_ReadyAll_f( void ) {	// RWA
	int			i;
	int			humans, counts[TEAM_NUM_TEAMS], minPlayers;
	gclient_t	*cl;
	qboolean	notEnough = qfalse;

	if ( !G_Mode()->readyUp ) {	// RWA: mode rule (single player has no ready-up)
		G_Printf( "readyall: this game does not use ready-up.\n" );
		return;
	}
	if ( !RWA_ReadyPhase() ) {
		G_Printf( "readyall: not in warmup.\n" );
		return;
	}
	if ( level.warmupTime > 0 ) {
		G_Printf( "readyall: the match countdown has already started.\n" );
		return;
	}

	// RWA: count the playing humans and ready them up
	humans = 0;
	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[i];
		if ( cl->pers.connected != CON_CONNECTED || cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		if ( g_entities[i].r.svFlags & SVF_BOT ) {
			continue;	// RWA: bots are not counted
		}
		humans++;
		cl->pers.ready = qtrue;
	}

	if ( humans == 0 ) {
		G_Printf( "readyall: no human players are in the game; the countdown cannot start.\n" );
		return;
	}

	// RWA: enough players to start? (same checks as CheckTournament)
	if ( g_gametype.integer == GT_TOURNAMENT ) {
		if ( level.numPlayingClients != 2 ) {
			notEnough = qtrue;
		}
	} else if ( g_gametype.integer >= GT_TEAM ) {
		counts[TEAM_BLUE] = TeamConnectedCount( -1, TEAM_BLUE );
		counts[TEAM_RED] = TeamConnectedCount( -1, TEAM_RED );
		if ( counts[TEAM_RED] < g_minTeamPlayers.integer || counts[TEAM_BLUE] < g_minTeamPlayers.integer
			|| counts[TEAM_RED] < 1 || counts[TEAM_BLUE] < 1 ) {
			notEnough = qtrue;
		}
	} else {
		minPlayers = g_minPlayers.integer;
		if ( minPlayers < 1 ) {
			minPlayers = 1;
		}
		if ( level.numPlayingClients < minPlayers ) {
			notEnough = qtrue;
		}
	}

	G_BroadcastServerCommand( -1, "print \"Admin readied all players.\n\"" );
	G_LogPrintf( "ReadyAll: %i human players readied\n", humans );

	if ( notEnough ) {
		G_Printf( "readyall: all human players are ready, but there are not enough players to start the countdown.\n" );
		return;
	}
	G_Printf( "readyall: all human players are ready.\n" );
}


/*
=================
Svcmd_Abort_f

RWA: abort
Admin command (server console / rcon): abandon the running match and go
back to warmup. The same map is restarted the way RWA_CheckForfeit does
(map_restart 0, or a reload of the map when map_restart is not possible),
so the fresh level starts in warmup with scores, rounds, awards and
ready states reset like after any map change or map_restart. A passed
/callvote abort runs this command too.
=================
*/
void Svcmd_Abort_f( void ) {	// RWA
	char	cmd[ MAX_CVAR_VALUE_STRING ];

	if ( level.restarted ) {
		G_Printf( "abort: a map change is already in progress.\n" );
		return;
	}
	if ( level.intermissiontime ) {
		G_Printf( "abort: the match is already over.\n" );
		return;
	}
	if ( level.warmupTime != 0 ) {
		G_Printf( "abort: already in warmup.\n" );
		return;
	}

	G_LogPrintf( "Abort: match aborted, back to warmup\n" );
	G_BroadcastServerCommand( -1, "print \"The match was aborted; back to warmup.\n\"" );
	// RWA: same choice G_LoadMapEx / RWA_CheckForfeit make for the current map
	if ( level.time > 12*60*60*1000 || level.denyMapRestart ) {
		BG_sprintf( cmd, "%s \"%s\"\n", g_gametype.integer == GT_SINGLE_PLAYER ? "spmap" : "map", g_mapname.string );
	} else {
		Q_strcpy( cmd, "map_restart 0\n" );
	}
	G_QueueMapCommand( cmd, g_mapname.string, 0 );
}


/*
=================
ConsoleCommand

=================
*/
qboolean	ConsoleCommand( void ) {
	char	cmd[MAX_TOKEN_CHARS];

	trap_Argv( 0, cmd, sizeof( cmd ) );

	if ( G_ConsoleMapLimit() ) {	// RWA: passed score-limit vote, this map only
		return qtrue;
	}

	if ( Q_stricmp (cmd, "entitylist") == 0 ) {
		Svcmd_EntityList_f();
		return qtrue;
	}

	if ( Q_stricmp (cmd, "forceteam") == 0 ) {
		Svcmd_ForceTeam_f();
		return qtrue;
	}

	if (Q_stricmp (cmd, "game_memory") == 0) {
		Svcmd_GameMem_f();
		return qtrue;
	}

	if (Q_stricmp (cmd, "addbot") == 0) {
		Svcmd_AddBot_f();
		return qtrue;
	}

	if (Q_stricmp (cmd, "botlist") == 0) {
		Svcmd_BotList_f();
		return qtrue;
	}

	if (Q_stricmp (cmd, "abort_podium") == 0) {
		Svcmd_AbortPodium_f();
		return qtrue;
	}

	if (Q_stricmp (cmd, "addip") == 0) {
		Svcmd_AddIP_f();
		return qtrue;
	}

	if (Q_stricmp (cmd, "removeip") == 0) {
		Svcmd_RemoveIP_f();
		return qtrue;
	}

	if (Q_stricmp (cmd, "listip") == 0) {
		trap_SendConsoleCommand( EXEC_NOW, "g_banIPs\n" );
		return qtrue;
	}

	if (Q_stricmp (cmd, "rotate") == 0) {
		Svcmd_Rotate_f();
		return qtrue;
	}

	// RWA: mode system
	if ( Q_stricmp( cmd, "mode" ) == 0 ) {
		Svcmd_Mode_f();
		return qtrue;
	}

	// RWA: admin abort of the running match, back to warmup
	if ( Q_stricmp( cmd, "abort" ) == 0 ) {
		Svcmd_Abort_f();
		return qtrue;
	}

	// RWA: admin ready-up of all playing humans in warmup
	if ( Q_stricmp( cmd, "readyall" ) == 0 ) {
		Svcmd_ReadyAll_f();
		return qtrue;
	}

	// RWA: reload and list server_mapPoolFile
	if ( Q_stricmp( cmd, "mappool_reload" ) == 0 ) {
		Svcmd_MappoolReload_f();
		return qtrue;
	}

	// RWA: passed callvote mode runs this (applies immediately, not on next map)
	if ( Q_stricmp( cmd, "applymode" ) == 0 ) {
		Svcmd_ApplyMode_f();
		return qtrue;
	}

	// RWA: passed callvote ruleset runs this (sets g_ruleset, then map_restart)
	if ( Q_stricmp( cmd, "applyruleset" ) == 0 ) {
		char value[32];

		if ( trap_Argc() < 2 ) {
			G_Printf( "Usage: applyruleset <vq3|ta>\n" );
			return qtrue;
		}
		trap_Argv( 1, value, sizeof( value ) );
		if ( Q_stricmp( value, "vq3" ) && Q_stricmp( value, "ta" ) ) {
			G_Printf( "Usage: applyruleset <vq3|ta>\n" );
			return qtrue;
		}
		trap_Cvar_Set( "g_ruleset", Q_stricmp( value, "ta" ) ? "vq3" : "ta" );
		trap_SendConsoleCommand( EXEC_APPEND, "map_restart\n" );
		return qtrue;
	}

	if (g_dedicated.integer) {
		if (Q_stricmp (cmd, "say") == 0) {
			G_BroadcastServerCommand( -1, va("print \"server: %s\"", ConcatArgs(1) ) );
			return qtrue;
		}
		// everything else will also be printed as a say command
		G_BroadcastServerCommand( -1, va("print \"server: %s\"", ConcatArgs(0) ) );
		return qtrue;
	}

	return qfalse;
}

