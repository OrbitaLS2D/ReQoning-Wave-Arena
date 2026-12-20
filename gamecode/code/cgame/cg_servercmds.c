// Copyright (C) 1999-2000 Id Software, Inc.
//
// cg_servercmds.c -- reliably sequenced text commands sent by the server
// these are processed at snapshot transition time, so there will definately
// be a valid snapshot this frame

#include "cg_local.h"

#ifdef MISSIONPACK // bk001204
// RWA: menudef.h moved into game/ (Team Arena ui folder removed)
#include "../game/menudef.h" // bk001205 - for Q3_ui as well

typedef struct {
	const char *order;
	int taskNum;
} orderTask_t;

static const orderTask_t validOrders[] = {
	{ VOICECHAT_GETFLAG,						TEAMTASK_OFFENSE },
	{ VOICECHAT_OFFENSE,						TEAMTASK_OFFENSE },
	{ VOICECHAT_DEFEND,							TEAMTASK_DEFENSE },
	{ VOICECHAT_DEFENDFLAG,					TEAMTASK_DEFENSE },
	{ VOICECHAT_PATROL,							TEAMTASK_PATROL },
	{ VOICECHAT_CAMP,								TEAMTASK_CAMP },
	{ VOICECHAT_FOLLOWME,						TEAMTASK_FOLLOW },
	{ VOICECHAT_RETURNFLAG,					TEAMTASK_RETRIEVE },
	{ VOICECHAT_FOLLOWFLAGCARRIER,	TEAMTASK_ESCORT }
};

static const int numValidOrders = sizeof(validOrders) / sizeof(orderTask_t);

static int CG_ValidOrder(const char *p) {
	int i;
	for (i = 0; i < numValidOrders; i++) {
		if (Q_stricmp(p, validOrders[i].order) == 0) {
			return validOrders[i].taskNum;
		}
	}
	return -1;
}
#endif

/*
=================
CG_ParseScores

=================
*/
static void CG_ParseScores( void ) {
	int		i, powerups;

	cg.numScores = atoi( CG_Argv( 1 ) );
	if ( cg.numScores > MAX_CLIENTS ) {
		cg.numScores = MAX_CLIENTS;
	}

	cg.teamScores[0] = atoi( CG_Argv( 2 ) );
	cg.teamScores[1] = atoi( CG_Argv( 3 ) );

	memset( cg.scores, 0, sizeof( cg.scores ) );
	for ( i = 0 ; i < cg.numScores ; i++ ) {
		//
		cg.scores[i].client = atoi( CG_Argv( i * 14 + 4 ) );
		cg.scores[i].score = atoi( CG_Argv( i * 14 + 5 ) );
		cg.scores[i].ping = atoi( CG_Argv( i * 14 + 6 ) );
		cg.scores[i].time = atoi( CG_Argv( i * 14 + 7 ) );
		cg.scores[i].scoreFlags = atoi( CG_Argv( i * 14 + 8 ) );
		powerups = atoi( CG_Argv( i * 14 + 9 ) );
		cg.scores[i].accuracy = atoi(CG_Argv(i * 14 + 10));
		cg.scores[i].impressiveCount = atoi(CG_Argv(i * 14 + 11));
		cg.scores[i].excellentCount = atoi(CG_Argv(i * 14 + 12));
		cg.scores[i].gauntletCount = atoi(CG_Argv(i * 14 + 13));
		cg.scores[i].defendCount = atoi(CG_Argv(i * 14 + 14));
		cg.scores[i].assistCount = atoi(CG_Argv(i * 14 + 15));
		cg.scores[i].perfect = atoi(CG_Argv(i * 14 + 16));
		cg.scores[i].captures = atoi(CG_Argv(i * 14 + 17));

		if ( cg.scores[i].client < 0 || cg.scores[i].client >= MAX_CLIENTS ) {
			cg.scores[i].client = 0;
		}
		cgs.clientinfo[ cg.scores[i].client ].score = cg.scores[i].score;
		cgs.clientinfo[ cg.scores[i].client ].powerups = powerups;

		cg.scores[i].team = cgs.clientinfo[cg.scores[i].client].team;
	}
	cg.scoresExtended = qfalse;	// RWA: old command: no kills / deaths / damage
}


/*
=================
CG_ParseRwaScores

RWA: one chunk of the "rwscores" command (g_cmds.c DeathmatchScoreboardMessage):
  rwscores <first> <total> <red> <blue> then RWA_SCORE_FIELDS ints per entry:
  client score ping minutes flags kills deaths damageGiven damageTaken
  accuracy captures assists defends thaws freezes
Chunks are collected in a staging list; cg.scores is replaced only when the
last chunk is in, so the scoreboard never shows a half list.
=================
*/
#define RWA_SCORE_FIELDS	15	// RWA: must match g_cmds.c

static score_t	rwaStage[ MAX_CLIENTS ];	// RWA: chunks collected so far
static int		rwaStageCount;				// RWA: entries in rwaStage
static int		rwaStageTotal = -1;			// RWA: entries expected, -1 = no list in progress

static void CG_ParseRwaScores( void ) {
	int		i, n, first, total, base, idx;
	score_t	*sc;

	first = atoi( CG_Argv( 1 ) );
	total = atoi( CG_Argv( 2 ) );
	if ( total < 0 || total > MAX_CLIENTS || first < 0 || first > total ) {
		rwaStageTotal = -1;
		return;
	}

	// RWA: a new list starts at entry 0; a chunk that does not continue the
	// list in progress is dropped (the next request starts over)
	if ( first == 0 ) {
		memset( rwaStage, 0, sizeof( rwaStage ) );
		rwaStageCount = 0;
		rwaStageTotal = total;
	} else if ( rwaStageTotal != total || first != rwaStageCount ) {
		rwaStageTotal = -1;
		return;
	}

	n = ( trap_Argc() - 5 ) / RWA_SCORE_FIELDS;
	for ( i = 0; i < n && first + i < total; i++ ) {
		base = 5 + i * RWA_SCORE_FIELDS;
		idx = first + i;
		sc = &rwaStage[ idx ];
		sc->client = atoi( CG_Argv( base + 0 ) );
		sc->score = atoi( CG_Argv( base + 1 ) );
		sc->ping = atoi( CG_Argv( base + 2 ) );
		sc->time = atoi( CG_Argv( base + 3 ) );
		sc->sbFlags = atoi( CG_Argv( base + 4 ) );
		sc->kills = atoi( CG_Argv( base + 5 ) );
		sc->deaths = atoi( CG_Argv( base + 6 ) );
		sc->damage = atoi( CG_Argv( base + 7 ) );
		sc->damageTaken = atoi( CG_Argv( base + 8 ) );
		sc->accuracy = atoi( CG_Argv( base + 9 ) );
		sc->captures = atoi( CG_Argv( base + 10 ) );
		sc->assistCount = atoi( CG_Argv( base + 11 ) );
		sc->defendCount = atoi( CG_Argv( base + 12 ) );
		sc->thaws = atoi( CG_Argv( base + 13 ) );
		sc->freezes = atoi( CG_Argv( base + 14 ) );
		if ( sc->client < 0 || sc->client >= MAX_CLIENTS ) {
			sc->client = 0;
		}
	}
	rwaStageCount = first + i;

	if ( rwaStageCount < rwaStageTotal ) {
		return;	// RWA: more chunks to come
	}

	// RWA: complete: publish
	cg.teamScores[0] = atoi( CG_Argv( 3 ) );
	cg.teamScores[1] = atoi( CG_Argv( 4 ) );
	memset( cg.scores, 0, sizeof( cg.scores ) );
	cg.numScores = rwaStageTotal;
	for ( i = 0; i < cg.numScores; i++ ) {
		cg.scores[i] = rwaStage[i];
		cgs.clientinfo[ cg.scores[i].client ].score = cg.scores[i].score;
		cg.scores[i].team = cgs.clientinfo[ cg.scores[i].client ].team;
	}
	cg.scoresExtended = qtrue;
	cg.scoresSerial++;	// RWA: weapon stats of older lists no longer count
	rwaStageTotal = -1;
}


/*
=================
CG_ParseRwaWeaponStats

RWA: one duel player's weapon grid (g_cmds.c RWA_WeaponStatsMessage):
  rwwstats <client> <numWeapons> then <shots> <hits> <kills> for weapons
  1 .. numWeapons - 1
The server sends it right after a complete "rwscores" list, so it is tagged
with that list's serial.
=================
*/
static void CG_ParseRwaWeaponStats( void ) {
	rwaWeaponStats_t	*ws;
	int					client, num, w, base;

	client = atoi( CG_Argv( 1 ) );
	num = atoi( CG_Argv( 2 ) );
	if ( client < 0 || client >= MAX_CLIENTS || num < 1 ) {
		return;
	}
	if ( num > WP_NUM_WEAPONS ) {
		num = WP_NUM_WEAPONS;	// RWA: ignore weapons this cgame does not know
	}
	if ( trap_Argc() < 3 + ( num - 1 ) * 3 ) {
		return;	// RWA: short command
	}
	ws = &cg.weaponStats[ client ];
	memset( ws, 0, sizeof( *ws ) );
	for ( w = WP_NONE + 1; w < num; w++ ) {
		base = 3 + ( w - 1 ) * 3;
		ws->shots[ w ] = atoi( CG_Argv( base + 0 ) );
		ws->hits[ w ] = atoi( CG_Argv( base + 1 ) );
		ws->kills[ w ] = atoi( CG_Argv( base + 2 ) );
	}
	ws->serial = cg.scoresSerial;
	ws->time = cg.time;	// RWA: stats panel
}


/*
=================
CG_ParseRwaAwards

RWA: end-of-match award counts of one player (TODO 20):
  rwawards <client> then <id> <count> pairs, ids RWA_AWARD_* / EAWARD_*
=================
*/
static void CG_ParseRwaAwards( void ) {
	int i, id, argc;

	argc = trap_Argc();
	cg.awardClient = atoi( CG_Argv( 1 ) );
	memset( cg.awardCounts, 0, sizeof( cg.awardCounts ) );
	for ( i = 2; i + 1 < argc; i += 2 ) {
		id = atoi( CG_Argv( i ) );
		if ( id >= 0 && id < RWA_AWARD_NUM ) {
			cg.awardCounts[ id ] = atoi( CG_Argv( i + 1 ) );
		}
	}
}


/*
=================
CG_ParseTeamInfo
=================
*/
static void CG_ParseTeamInfo( void ) {
	int		i;
	int		client;

	numSortedTeamPlayers = atoi( CG_Argv( 1 ) );
	if( (unsigned) numSortedTeamPlayers > TEAM_MAXOVERLAY )
		numSortedTeamPlayers = TEAM_MAXOVERLAY;

	for ( i = 0 ; i < numSortedTeamPlayers ; i++ ) {
		client = atoi( CG_Argv( i * 6 + 2 ) );
		if ( (unsigned) client >= MAX_CLIENTS )
			continue;

		sortedTeamPlayers[i] = client;

		cgs.clientinfo[ client ].location = atoi( CG_Argv( i * 6 + 3 ) );
		cgs.clientinfo[ client ].health = atoi( CG_Argv( i * 6 + 4 ) );
		cgs.clientinfo[ client ].armor = atoi( CG_Argv( i * 6 + 5 ) );
		cgs.clientinfo[ client ].curWeapon = atoi( CG_Argv( i * 6 + 6 ) );
		cgs.clientinfo[ client ].powerups = atoi( CG_Argv( i * 6 + 7 ) );
	}
}



/*
================
CG_GameTypeName

RWA: stock display name for the running gametype. Fallback when g_mode
is empty or unknown.
================
*/
const char *CG_GameTypeName( void ) {
	switch ( cgs.gametype ) {
	case GT_FFA:
		return "Free For All";
	case GT_SINGLE_PLAYER:
		return "Single Player";
	case GT_TOURNAMENT:
		return "Tournament";
	case GT_TEAM:
		return "Team Deathmatch";
	case GT_CTF:
		return "Capture The Flag";
#ifdef MISSIONPACK
	case GT_1FCTF:
		return "One Flag CTF";
	case GT_OBELISK:
		return "Overload";
	case GT_HARVESTER:
		return "Harvester";
#endif
	default:
		return "Unknown";
	}
}


/*
================
CG_ModeDisplayName

RWA: the running mode's full title when g_mode is set and known; otherwise
the gametype name. Used only where the gametype name already appears
(loading screen, warmup banner).
================
*/
const char *CG_ModeDisplayName( void ) {
	const char *mode;
	const bg_mode_t *m;

	mode = Info_ValueForKey( CG_ConfigString( CS_SERVERINFO ), "g_mode" );
	m = BG_ModeForName( mode );
	if ( m && m->title && m->title[0] ) {
		return m->title;
	}
	return CG_GameTypeName();
}


/*
================
CG_ParseGameFx

RWA: dust/breath/grapple/obelisk used to ride CS_SERVERINFO.
================
*/
void CG_ParseGameFx( void ) {
	const char *info;

	info = CG_ConfigString( CS_GAMEFX );
	// RWA: keys renamed with the cvar lockdown; stored in cgs, not client cvars
	cgs.g_grappleDelayTime = atoi( Info_ValueForKey( info, "grappleDelay" ) );
	cgs.g_grapplePull = atoi( Info_ValueForKey( info, "grapplePull" ) );
	cgs.enableDust = atoi( Info_ValueForKey( info, "dust" ) );
	cgs.enableBreath = atoi( Info_ValueForKey( info, "breath" ) );
	cgs.obeliskRespawnDelay = atoi( Info_ValueForKey( info, "obeliskRespawnDelay" ) );
}

/*
================
CG_ParseServerinfo

This is called explicitly when the gamestate is first received,
and whenever the server updates any serverinfo flagged cvars
================
*/
void CG_ParseServerinfo( void ) {
	const char	*info;
	char	*mapname;

	info = CG_ConfigString( CS_SERVERINFO );
	cgs.gametype = atoi( Info_ValueForKey( info, "g_gametype" ) );
	trap_Cvar_Set( "ui_gametype", va( "%i", cgs.gametype ) );
	// RWA: per-mode rules are hard-coded in the shared mode table, so cgame
	// derives them from the running mode (g_mode in serverinfo) instead of
	// separate cvars. A missing or unknown mode = the gametype's default rules.
	cgs.modeRules = BG_RulesForMode( Info_ValueForKey( info, "g_mode" ), cgs.gametype );
	cgs.noFootsteps = cgs.modeRules->footsteps ? qfalse : qtrue;
	cgs.teamflags = atoi( Info_ValueForKey( info, "teamflags" ) );
	cgs.fraglimit = atoi( Info_ValueForKey( info, "fraglimit" ) );
	cgs.capturelimit = atoi( Info_ValueForKey( info, "capturelimit" ) );
	cgs.timelimit = atoi( Info_ValueForKey( info, "timelimit" ) );
	cgs.maxclients = atoi( Info_ValueForKey( info, "sv_maxclients" ) );
	cgs.svFps = atoi( Info_ValueForKey( info, "sv_fps" ) );	// RWA: server frame rate (projectile nudge)
	if ( cgs.svFps < 1 ) {
		cgs.svFps = 40;	// RWA: engine default
	}
	mapname = Info_ValueForKey( info, "mapname" );
	Com_sprintf( cgs.mapname, sizeof( cgs.mapname ), "maps/%s.bsp", mapname );
    Q_strncpyz( cgs.redTeam, Info_ValueForKey( info, "g_redteam" ), sizeof(cgs.redTeam) );

    if( cgs.redTeam[0] == '\0' ) {
        Q_strncpyz( cgs.redTeam, "Red", sizeof(cgs.redTeam) );	// RWA: was ^1RED
    }

	Q_strncpyz( cgs.blueTeam, Info_ValueForKey( info, "g_blueteam" ), sizeof(cgs.blueTeam) );

    if( cgs.blueTeam[0] == '\0' ) {
        Q_strncpyz( cgs.blueTeam, "Blue", sizeof(cgs.blueTeam) );	// RWA: was ^4BLUE
    }
}


void CG_ParseSysteminfo( void ) {
	const char	*info;

	info = CG_ConfigString( CS_SYSTEMINFO );

	cgs.pmove_fixed = ( atoi( Info_ValueForKey( info, "pmove_fixed" ) ) ) ? qtrue : qfalse;
	cgs.pmove_msec = atoi( Info_ValueForKey( info, "pmove_msec" ) );
	cgs.pmove_float = ( atoi( Info_ValueForKey( info, "pmove_float" ) ) ) ? qtrue : qfalse;	// RWA
	{
		// RWA: server pmove_AutoHop (TODO 24); missing (older server) = allowed
		const char *s = Info_ValueForKey( info, "pmove_AutoHop" );
		cgs.pmove_autoHop = ( s[0] && atoi( s ) == 0 ) ? qfalse : qtrue;
	}
	if ( cgs.pmove_msec < 8 ) {
		cgs.pmove_msec = 8;
	} else if ( cgs.pmove_msec > 33 ) {
		cgs.pmove_msec = 33;
	}

	cgs.synchronousClients = ( atoi( Info_ValueForKey( info, "g_synchronousClients" ) ) ) ? qtrue : qfalse;
}


/*
==================
CG_ParseWarmup
==================
*/
static void CG_ParseWarmup( void ) {
	const char	*info;
	int			warmup;

	info = CG_ConfigString( CS_WARMUP );

	warmup = atoi( info );
	cg.warmupCount = -1;

	// RWA: ready-up counts after the -1 (see RWA_ReadyCheck in g_main.c)
	cg.warmupReady = cg.warmupReadyNeeded = 0;
	if ( warmup < 0 ) {
		const char *p = strchr( info, ' ' );

		if ( p ) {
			cg.warmupReady = atoi( p + 1 );
			p = strchr( p + 1, ' ' );
			if ( p ) {
				cg.warmupReadyNeeded = atoi( p + 1 );
			}
		}
	}

	if ( warmup ) {
		cg.timelimitWarnings |= 1 | 2 | 4;
		cg.fraglimitWarnings |= 1 | 2 | 4;
	}

	if ( cg.clientFrame == 0 ) {
		if ( warmup == 0 && cgs.gametype != GT_SINGLE_PLAYER ) {
			if ( cg.snap && ( cg.snap->ps.persistant[PERS_TEAM] != TEAM_SPECTATOR || cg.snap->ps.pm_flags & PMF_FOLLOW ) ) {
				// force sound playback in CG_WarmupEvents()
				cg.warmup = cg.time;
				cg.warmupCount = -2; // special value to silent FIGHT sound for demo playback
			}
			return;
		}
	}

	if ( warmup == 0 && cg.warmup ) {

	} else if ( warmup > 0 && cg.warmup <= 0 ) {
#ifdef MISSIONPACK
		if (cgs.gametype >= GT_CTF && cgs.gametype <= GT_HARVESTER) {
			trap_S_StartLocalSound( cgs.media.countPrepareTeamSound, CHAN_ANNOUNCER );
		} else
#endif
		{
			if ( cg.soundPlaying != cgs.media.countPrepareSound ) {
				CG_AddBufferedSound( -1 );
				CG_AddBufferedSound( cgs.media.countPrepareSound );
				cg.soundTime = cg.time + 1; // play in next frame
			}
		}
	}

	cg.warmup = warmup;
}


/*
================
CG_SetConfigValues

Called on load to set the initial values from configure strings
================
*/
void CG_SetConfigValues( void ) {
	const char *s;

	cgs.scores1 = atoi( CG_ConfigString( CS_SCORES1 ) );
	cgs.scores2 = atoi( CG_ConfigString( CS_SCORES2 ) );
	cgs.levelStartTime = atoi( CG_ConfigString( CS_LEVEL_START_TIME ) );
	if( cgs.gametype == GT_CTF ) {
		s = CG_ConfigString( CS_FLAGSTATUS );
		cgs.redflag = s[0] - '0';
		cgs.blueflag = s[1] - '0';
	}
#ifdef MISSIONPACK
	else if( cgs.gametype == GT_1FCTF ) {
		s = CG_ConfigString( CS_FLAGSTATUS );
		cgs.flagStatus = s[0] - '0';
	}
#endif
	CG_ParseWarmup();
}


/*
=====================
CG_ShaderStateChanged
=====================
*/
void CG_ShaderStateChanged(void) {
	char originalShader[MAX_QPATH];
	char newShader[MAX_QPATH];
	char timeOffset[16];
	const char *o;
	char *n,*t;

	o = CG_ConfigString( CS_SHADERSTATE );
	while (o && *o) {
		n = strchr(o, '=');
		if (n) {
			strncpy(originalShader, o, n-o);
			originalShader[n-o] = '\0';
			n++;
			t = strchr(n, ':');
			if (t) {
				strncpy(newShader, n, t-n);
				newShader[t-n] = '\0';
			} else {
				break;
			}
			t++;
			o = strchr(t, '@');
			if (o) {
				strncpy(timeOffset, t, o-t);
				timeOffset[o-t] = 0;
				o++;
				trap_R_RemapShader( originalShader, newShader, timeOffset );
			}
		} else {
			break;
		}
	}
}


/*
================
CG_ConfigStringModified

================
*/
static void CG_ConfigStringModified( void ) {
	const char	*str;
	int		num;

	num = atoi( CG_Argv( 1 ) );

	// get the gamestate from the client system, which will have the
	// new configstring already integrated
	trap_GetGameState( &cgs.gameState );

	// look up the individual string that was modified
	str = CG_ConfigString( num );

	// do something with it if necessary
	if ( num == CS_MUSIC ) {
		CG_StartMusic();
	} else if ( num == CS_SYSTEMINFO ) {
		CG_ParseSysteminfo();
	} else if ( num == CS_SERVERINFO ) {
		CG_ParseServerinfo();
	} else if ( num == CS_GAMEFX ) {
		CG_ParseGameFx();	// RWA
	} else if ( num == CS_WARMUP ) {
		CG_ParseWarmup();
	} else if ( num == CS_SCORES1 ) {
		cgs.scores1 = atoi( str );
	} else if ( num == CS_SCORES2 ) {
		cgs.scores2 = atoi( str );
	} else if ( num == CS_LEVEL_START_TIME ) {
		cgs.levelStartTime = atoi( str );
	} else if ( num == CS_VOTE_TIME ) {
		cgs.voteTime = atoi( str );
		cgs.voteModified = qtrue;
	} else if ( num == CS_VOTE_YES ) {
		cgs.voteYes = atoi( str );
		cgs.voteModified = qtrue;
	} else if ( num == CS_VOTE_NO ) {
		cgs.voteNo = atoi( str );
		cgs.voteModified = qtrue;
	} else if ( num == CS_VOTE_STRING ) {
		Q_strncpyz( cgs.voteString, str, sizeof( cgs.voteString ) );
#ifdef MISSIONPACK
		trap_S_StartLocalSound( cgs.media.voteNow, CHAN_ANNOUNCER );
#endif //MISSIONPACK
	} else if ( num >= CS_TEAMVOTE_TIME && num <= CS_TEAMVOTE_TIME + 1) {
		cgs.teamVoteTime[num-CS_TEAMVOTE_TIME] = atoi( str );
		cgs.teamVoteModified[num-CS_TEAMVOTE_TIME] = qtrue;
	} else if ( num >= CS_TEAMVOTE_YES && num <= CS_TEAMVOTE_YES + 1) {
		cgs.teamVoteYes[num-CS_TEAMVOTE_YES] = atoi( str );
		cgs.teamVoteModified[num-CS_TEAMVOTE_YES] = qtrue;
	} else if ( num >= CS_TEAMVOTE_NO && num <= CS_TEAMVOTE_NO + 1) {
		cgs.teamVoteNo[num-CS_TEAMVOTE_NO] = atoi( str );
		cgs.teamVoteModified[num-CS_TEAMVOTE_NO] = qtrue;
	} else if ( num >= CS_TEAMVOTE_STRING && num <= CS_TEAMVOTE_STRING + 1) {
		Q_strncpyz( cgs.teamVoteString[num-CS_TEAMVOTE_STRING], str, sizeof( cgs.teamVoteString[0] ) );
#ifdef MISSIONPACK
		trap_S_StartLocalSound( cgs.media.voteNow, CHAN_ANNOUNCER );
#endif
	} else if ( num == CS_INTERMISSION ) {
		cg.intermissionStarted = atoi( str );
	} else if ( num >= CS_MODELS && num < CS_MODELS+MAX_MODELS ) {
		cgs.gameModels[ num-CS_MODELS ] = trap_R_RegisterModel( str );
	} else if ( num >= CS_SOUNDS && num < CS_SOUNDS+MAX_SOUNDS ) {
		if ( str[0] != '*' ) {	// player specific sounds don't register here
			cgs.gameSounds[ num-CS_SOUNDS] = trap_S_RegisterSound( str, qfalse );
		}
	} else if ( num >= CS_PLAYERS && num < CS_PLAYERS+MAX_CLIENTS ) {
		CG_NewClientInfo( num - CS_PLAYERS );
		CG_BuildSpectatorString();
	} else if ( num == CS_FLAGSTATUS ) {
		if( cgs.gametype == GT_CTF ) {
			// format is rb where its red/blue, 0 is at base, 1 is taken, 2 is dropped
			cgs.redflag = str[0] - '0';
			cgs.blueflag = str[1] - '0';
		}
#ifdef MISSIONPACK
		else if( cgs.gametype == GT_1FCTF ) {
			cgs.flagStatus = str[0] - '0';
		}
#endif
	}
	else if ( num == CS_SHADERSTATE ) {
		CG_ShaderStateChanged();
	}
		
}


/*
=======================
CG_AddToTeamChat

=======================
*/
// RWA: chat box height can be set per box
static void CG_AddToChatBox( char msgs[][TEAMCHAT_WIDTH*3+1], int *msgTimes, int *pos, int *lastPos,
	int height, int time, const char *str ) {
	int len;
	char *p, *ls;
	int lastcolor;
	int chatHeight;

	// RWA: chat box height can be set per box
	if (height < TEAMCHAT_HEIGHT) {
		chatHeight = height;
	} else {
		chatHeight = TEAMCHAT_HEIGHT;
	}

	// RWA: chat box height can be set per box
	if (chatHeight <= 0 || time <= 0) {
		// chat box disabled, it only goes to the console
		*pos = *lastPos = 0;
		return;
	}

	len = 0;

	// RWA: chat box height can be set per box
	p = msgs[*pos % chatHeight];
	*p = 0;

	lastcolor = '7';

	ls = NULL;
	while (*str) {
		if (len > TEAMCHAT_WIDTH - 1) {
			if (ls) {
				str -= (p - ls);
				str++;
				p -= (p - ls);
			}
			*p = 0;

			// RWA: chat box height can be set per box
			msgTimes[*pos % chatHeight] = cg.time;

			(*pos)++;
			p = msgs[*pos % chatHeight];
			*p = 0;
			*p++ = Q_COLOR_ESCAPE;
			*p++ = lastcolor;
			len = 0;
			ls = NULL;
		}

		if ( Q_IsColorString( str ) ) {
			*p++ = *str++;
			lastcolor = *str;
			*p++ = *str++;
			continue;
		}
		if (*str == ' ') {
			ls = p;
		}
		*p++ = *str++;
		len++;
	}
	*p = 0;

	// RWA: chat box height can be set per box
	msgTimes[*pos % chatHeight] = cg.time;
	(*pos)++;

	if (*pos - *lastPos > chatHeight)
		*lastPos = *pos - chatHeight;
}


/*
=======================
CG_AddToTeamChat / CG_AddToChat

RWA: team chat and everyone's chat each have a HUD box (TODO 28)
=======================
*/
static void CG_AddToTeamChat( const char *str ) {
	CG_AddToChatBox( cgs.teamChatMsgs, cgs.teamChatMsgTimes, &cgs.teamChatPos, &cgs.teamLastChatPos,
		cg_teamChatHeight.integer, cg_teamChatTime.integer, str );
}

static void CG_AddToChat( const char *str ) {
	CG_AddToChatBox( cgs.chatMsgs, cgs.chatMsgTimes, &cgs.chatPos, &cgs.chatLastPos,
		cg_chatHeight.integer, cg_chatTime.integer, str );
}


/*
=======================
CG_ChatPrefix

RWA: "[skipnotify]" keeps a chat line in the console but off the engine
notify lines when its HUD box shows it (TODO 28)
=======================
*/
static const char *CG_ChatPrefix( qboolean team ) {
	if ( team ) {
		return ( cg_teamChatHeight.integer > 0 && cg_teamChatTime.integer > 0 ) ? "[skipnotify]" : "";
	}
	return ( cg_chatHeight.integer > 0 && cg_chatTime.integer > 0 ) ? "[skipnotify]" : "";
}

/*
===============
CG_MapRestart

The server has issued a map_restart, so the next snapshot
is completely new and should not be interpolated to.

A tournement restart will clear everything, but doesn't
require a reload of all the media
===============
*/
static void CG_MapRestart( void ) {
	if ( cg_showmiss.integer ) {
		CG_Printf( "CG_MapRestart\n" );
	}

	CG_InitLocalEntities();
	CG_InitMarkPolys();
	CG_ClearParticles ();

	// make sure the "3 frags left" warnings play again
	cg.fraglimitWarnings = 0;
	cg.timelimitWarnings = 0;

	cg.rewardTime = 0;
	cg.rewardStack = 0;
	cg.intermissionStarted = qfalse;
	cg.levelShot = qfalse;

	cgs.voteTime = 0;

	cg.mapRestart = qtrue;

	CG_StartMusic();

	trap_S_ClearLoopingSounds( qtrue );

	cg.allowPickupPrediction = cg.time + PICKUP_PREDICTION_DELAY;

	// we really should clear more parts of cg here and stop sounds

	// play the "fight" sound if this is a restart without warmup
	if ( cg.warmup == 0 /* && cgs.gametype == GT_TOURNAMENT */ ) {
		// force sound playback in CG_WarmupEvents()
		cg.warmup = cg.time;
		cg.warmupCount = -1;
	}

#ifdef MISSIONPACK
	if (cg_singlePlayerActive.integer) {
		trap_Cvar_Set("ui_matchStartTime", va("%i", cg.time));
		if (cg_recordSPDemo.integer && *cg_recordSPDemoName.string) {
			trap_SendConsoleCommand(va("set g_synchronousclients 1 ; record %s \n", cg_recordSPDemoName.string));
		}
	}
#endif

	trap_Cvar_Set( "cg_thirdPerson", "0" );
}

#ifdef MISSIONPACK

#define MAX_VOICEFILESIZE	16384
#define MAX_VOICEFILES		8
#define MAX_VOICECHATS		64
#define MAX_VOICESOUNDS		64
#define MAX_CHATSIZE		64
#define MAX_HEADMODELS		64

typedef struct voiceChat_s
{
	char id[64];
	int numSounds;
	sfxHandle_t sounds[MAX_VOICESOUNDS];
	char chats[MAX_VOICESOUNDS][MAX_CHATSIZE];
} voiceChat_t;

typedef struct voiceChatList_s
{
	char name[64];
	int gender;
	int numVoiceChats;
	voiceChat_t voiceChats[MAX_VOICECHATS];
} voiceChatList_t;

typedef struct headModelVoiceChat_s
{
	char headmodel[64];
	int voiceChatNum;
} headModelVoiceChat_t;

voiceChatList_t voiceChatLists[MAX_VOICEFILES];
headModelVoiceChat_t headModelVoiceChat[MAX_HEADMODELS];

/*
=================
CG_ParseVoiceChats
=================
*/
int CG_ParseVoiceChats( const char *filename, voiceChatList_t *voiceChatList, int maxVoiceChats ) {
	int	len, i;
	fileHandle_t f;
	char buf[MAX_VOICEFILESIZE];
	char **p, *ptr;
	char *token;
	voiceChat_t *voiceChats;
	qboolean compress;
	sfxHandle_t sound;

	compress = qtrue;
	if (cg_buildScript.integer) {
		compress = qfalse;
	}

	len = trap_FS_FOpenFile( filename, &f, FS_READ );
	if ( f == FS_INVALID_HANDLE ) {
		trap_Print( va( S_COLOR_RED "voice chat file not found: %s\n", filename ) );
		return qfalse;
	}
	if ( len >= MAX_VOICEFILESIZE ) {
		trap_Print( va( S_COLOR_RED "voice chat file too large: %s is %i, max allowed is %i", filename, len, MAX_VOICEFILESIZE ) );
		trap_FS_FCloseFile( f );
		return qfalse;
	}

	trap_FS_Read( buf, len, f );
	buf[len] = 0;
	trap_FS_FCloseFile( f );

	ptr = buf;
	p = &ptr;

	Com_sprintf(voiceChatList->name, sizeof(voiceChatList->name), "%s", filename);
	voiceChats = voiceChatList->voiceChats;
	for ( i = 0; i < maxVoiceChats; i++ ) {
		voiceChats[i].id[0] = 0;
	}
	token = COM_ParseExt(p, qtrue);
	if (token[0] == '\0') {
		return qtrue;
	}
	if (!Q_stricmp(token, "female")) {
		voiceChatList->gender = GENDER_FEMALE;
	}
	else if (!Q_stricmp(token, "male")) {
		voiceChatList->gender = GENDER_MALE;
	}
	else if (!Q_stricmp(token, "neuter")) {
		voiceChatList->gender = GENDER_NEUTER;
	}
	else {
		trap_Print( va( S_COLOR_RED "expected gender not found in voice chat file: %s\n", filename ) );
		return qfalse;
	}

	voiceChatList->numVoiceChats = 0;
	while ( 1 ) {
		token = COM_ParseExt(p, qtrue);
		if (token[0] == '\0') {
			return qtrue;
		}
		Com_sprintf(voiceChats[voiceChatList->numVoiceChats].id, sizeof( voiceChats[voiceChatList->numVoiceChats].id ), "%s", token);
		token = COM_ParseExt(p, qtrue);
		if (Q_stricmp(token, "{")) {
			trap_Print( va( S_COLOR_RED "expected { found %s in voice chat file: %s\n", token, filename ) );
			return qfalse;
		}
		voiceChats[voiceChatList->numVoiceChats].numSounds = 0;
		while(1) {
			token = COM_ParseExt(p, qtrue);
			if (token[0] == '\0') {
				return qtrue;
			}
			if (!Q_stricmp(token, "}"))
				break;
			sound = trap_S_RegisterSound( token, compress );
			voiceChats[voiceChatList->numVoiceChats].sounds[voiceChats[voiceChatList->numVoiceChats].numSounds] = sound;
			token = COM_ParseExt(p, qtrue);
			if (token[0] == '\0') {
				return qtrue;
			}
			Com_sprintf(voiceChats[voiceChatList->numVoiceChats].chats[
							voiceChats[voiceChatList->numVoiceChats].numSounds], MAX_CHATSIZE, "%s", token);
			if (sound)
				voiceChats[voiceChatList->numVoiceChats].numSounds++;
			if (voiceChats[voiceChatList->numVoiceChats].numSounds >= MAX_VOICESOUNDS)
				break;
		}
		voiceChatList->numVoiceChats++;
		if (voiceChatList->numVoiceChats >= maxVoiceChats)
			return qtrue;
	}
	return qtrue;
}

/*
=================
CG_LoadVoiceChats
=================
*/
void CG_LoadVoiceChats( void ) {
	int size;

	size = trap_MemoryRemaining();
	CG_ParseVoiceChats( "scripts/female1.voice", &voiceChatLists[0], MAX_VOICECHATS );
	CG_ParseVoiceChats( "scripts/female2.voice", &voiceChatLists[1], MAX_VOICECHATS );
	CG_ParseVoiceChats( "scripts/female3.voice", &voiceChatLists[2], MAX_VOICECHATS );
	CG_ParseVoiceChats( "scripts/male1.voice", &voiceChatLists[3], MAX_VOICECHATS );
	CG_ParseVoiceChats( "scripts/male2.voice", &voiceChatLists[4], MAX_VOICECHATS );
	CG_ParseVoiceChats( "scripts/male3.voice", &voiceChatLists[5], MAX_VOICECHATS );
	CG_ParseVoiceChats( "scripts/male4.voice", &voiceChatLists[6], MAX_VOICECHATS );
	CG_ParseVoiceChats( "scripts/male5.voice", &voiceChatLists[7], MAX_VOICECHATS );
	CG_Printf("voice chat memory size = %d\n", size - trap_MemoryRemaining());
}

/*
=================
CG_HeadModelVoiceChats
=================
*/
int CG_HeadModelVoiceChats( char *filename ) {
	int	len, i;
	fileHandle_t f;
	char buf[MAX_VOICEFILESIZE];
	char **p, *ptr;
	char *token;

	len = trap_FS_FOpenFile( filename, &f, FS_READ );
	if ( f == FS_INVALID_HANDLE ) {
		//trap_Print( va( "voice chat file not found: %s\n", filename ) );
		return -1;
	}
	if ( len >= MAX_VOICEFILESIZE ) {
		trap_Print( va( S_COLOR_RED "voice chat file too large: %s is %i, max allowed is %i", filename, len, MAX_VOICEFILESIZE ) );
		trap_FS_FCloseFile( f );
		return -1;
	}

	trap_FS_Read( buf, len, f );
	buf[len] = 0;
	trap_FS_FCloseFile( f );

	ptr = buf;
	p = &ptr;

	token = COM_ParseExt(p, qtrue);
	if ( token[0] == '\0' ) {
		return -1;
	}

	for ( i = 0; i < MAX_VOICEFILES; i++ ) {
		if ( !Q_stricmp(token, voiceChatLists[i].name) ) {
			return i;
		}
	}

	//FIXME: maybe try to load the .voice file which name is stored in token?

	return -1;
}


/*
=================
CG_GetVoiceChat
=================
*/
int CG_GetVoiceChat( voiceChatList_t *voiceChatList, const char *id, sfxHandle_t *snd, char **chat) {
	int i, rnd;

	for ( i = 0; i < voiceChatList->numVoiceChats; i++ ) {
		if ( !Q_stricmp( id, voiceChatList->voiceChats[i].id ) ) {
			rnd = random() * voiceChatList->voiceChats[i].numSounds;
			*snd = voiceChatList->voiceChats[i].sounds[rnd];
			*chat = voiceChatList->voiceChats[i].chats[rnd];
			return qtrue;
		}
	}
	return qfalse;
}


/*
=================
CG_VoiceChatListForClient
=================
*/
voiceChatList_t *CG_VoiceChatListForClient( int clientNum ) {
	clientInfo_t *ci;
	int voiceChatNum, i, j, k, gender;
	char filename[MAX_QPATH], headModelName[MAX_QPATH];

	if ( clientNum < 0 || clientNum >= MAX_CLIENTS ) {
		clientNum = 0;
	}
	ci = &cgs.clientinfo[ clientNum ];

	for ( k = 0; k < 2; k++ ) {
		if ( k == 0 ) {
			if (ci->headModelName[0] == '*') {
				Com_sprintf( headModelName, sizeof(headModelName), "%s/%s", ci->headModelName+1, ci->headSkinName );
			}
			else {
				Com_sprintf( headModelName, sizeof(headModelName), "%s/%s", ci->headModelName, ci->headSkinName );
			}
		}
		else {
			if (ci->headModelName[0] == '*') {
				Com_sprintf( headModelName, sizeof(headModelName), "%s", ci->headModelName+1 );
			}
			else {
				Com_sprintf( headModelName, sizeof(headModelName), "%s", ci->headModelName );
			}
		}
		// find the voice file for the head model the client uses
		for ( i = 0; i < MAX_HEADMODELS; i++ ) {
			if (!Q_stricmp(headModelVoiceChat[i].headmodel, headModelName)) {
				break;
			}
		}
		if (i < MAX_HEADMODELS) {
			return &voiceChatLists[headModelVoiceChat[i].voiceChatNum];
		}
		// find a <headmodelname>.vc file
		for ( i = 0; i < MAX_HEADMODELS; i++ ) {
			if (!strlen(headModelVoiceChat[i].headmodel)) {
				Com_sprintf(filename, sizeof(filename), "scripts/%s.vc", headModelName);
				voiceChatNum = CG_HeadModelVoiceChats(filename);
				if (voiceChatNum == -1)
					break;
				Com_sprintf(headModelVoiceChat[i].headmodel, sizeof ( headModelVoiceChat[i].headmodel ),
							"%s", headModelName);
				headModelVoiceChat[i].voiceChatNum = voiceChatNum;
				return &voiceChatLists[headModelVoiceChat[i].voiceChatNum];
			}
		}
	}
	gender = ci->gender;
	for (k = 0; k < 2; k++) {
		// just pick the first with the right gender
		for ( i = 0; i < MAX_VOICEFILES; i++ ) {
			if (strlen(voiceChatLists[i].name)) {
				if (voiceChatLists[i].gender == gender) {
					// store this head model with voice chat for future reference
					for ( j = 0; j < MAX_HEADMODELS; j++ ) {
						if (!strlen(headModelVoiceChat[j].headmodel)) {
							Com_sprintf(headModelVoiceChat[j].headmodel, sizeof ( headModelVoiceChat[j].headmodel ),
									"%s", headModelName);
							headModelVoiceChat[j].voiceChatNum = i;
							break;
						}
					}
					return &voiceChatLists[i];
				}
			}
		}
		// fall back to male gender because we don't have neuter in the mission pack
		if (gender == GENDER_MALE)
			break;
		gender = GENDER_MALE;
	}
	// store this head model with voice chat for future reference
	for ( j = 0; j < MAX_HEADMODELS; j++ ) {
		if (!strlen(headModelVoiceChat[j].headmodel)) {
			Com_sprintf(headModelVoiceChat[j].headmodel, sizeof ( headModelVoiceChat[j].headmodel ),
					"%s", headModelName);
			headModelVoiceChat[j].voiceChatNum = 0;
			break;
		}
	}
	// just return the first voice chat list
	return &voiceChatLists[0];
}

#define MAX_VOICECHATBUFFER		32

typedef struct bufferedVoiceChat_s
{
	int clientNum;
	sfxHandle_t snd;
	int voiceOnly;
	char cmd[MAX_SAY_TEXT];
	char message[MAX_SAY_TEXT];
} bufferedVoiceChat_t;

bufferedVoiceChat_t voiceChatBuffer[MAX_VOICECHATBUFFER];

/*
=================
CG_PlayVoiceChat
=================
*/
void CG_PlayVoiceChat( bufferedVoiceChat_t *vchat ) {

	// if we are going into the intermission, don't start any voices
	if ( cg.intermissionStarted ) {
		return;
	}

	if ( !cg_noVoiceChats.integer ) {
		trap_S_StartLocalSound( vchat->snd, CHAN_VOICE);
		if (vchat->clientNum != cg.snap->ps.clientNum) {
			int orderTask = CG_ValidOrder(vchat->cmd);
			if (orderTask > 0) {
				cgs.acceptOrderTime = cg.time + 5000;
				Q_strncpyz(cgs.acceptVoice, vchat->cmd, sizeof(cgs.acceptVoice));
				cgs.acceptTask = orderTask;
				cgs.acceptLeader = vchat->clientNum;
			}
		}
	}
	if (!vchat->voiceOnly && !cg_noVoiceText.integer) {
		CG_AddToTeamChat( vchat->message );
		CG_Printf( "%s%s\n", CG_ChatPrefix( qtrue ), vchat->message );	// RWA: prefix
	}
	voiceChatBuffer[cg.voiceChatBufferOut].snd = 0;
}


/*
=====================
CG_PlayBufferedVoieChats
=====================
*/
void CG_PlayBufferedVoiceChats( void ) {
	if ( cg.voiceChatTime < cg.time ) {
		if (cg.voiceChatBufferOut != cg.voiceChatBufferIn && voiceChatBuffer[cg.voiceChatBufferOut].snd) {
			//
			CG_PlayVoiceChat(&voiceChatBuffer[cg.voiceChatBufferOut]);
			//
			cg.voiceChatBufferOut = (cg.voiceChatBufferOut + 1) % MAX_VOICECHATBUFFER;
			cg.voiceChatTime = cg.time + 1000;
		}
	}
}


/*
=====================
CG_AddBufferedVoiceChat
=====================
*/
void CG_AddBufferedVoiceChat( bufferedVoiceChat_t *vchat ) {

	// if we are going into the intermission, don't start any voices
	if ( cg.intermissionStarted ) {
		return;
	}

	memcpy(&voiceChatBuffer[cg.voiceChatBufferIn], vchat, sizeof(bufferedVoiceChat_t));
	cg.voiceChatBufferIn = (cg.voiceChatBufferIn + 1) % MAX_VOICECHATBUFFER;
	if (cg.voiceChatBufferIn == cg.voiceChatBufferOut) {
		CG_PlayVoiceChat( &voiceChatBuffer[cg.voiceChatBufferOut] );
		cg.voiceChatBufferOut++;
	}
}


/*
=================
CG_VoiceChatLocal
=================
*/
void CG_VoiceChatLocal( int mode, qboolean voiceOnly, int clientNum, int color, const char *cmd ) {

	char *chat;
	voiceChatList_t *voiceChatList;
	clientInfo_t *ci;
	sfxHandle_t snd;
	bufferedVoiceChat_t vchat;

	// if we are going into the intermission, don't start any voices
	if ( cg.intermissionStarted ) {
		return;
	}

	if ( clientNum < 0 || clientNum >= MAX_CLIENTS ) {
		clientNum = 0;
	}
	ci = &cgs.clientinfo[ clientNum ];

	cgs.currentVoiceClient = clientNum;

	voiceChatList = CG_VoiceChatListForClient( clientNum );

	if ( CG_GetVoiceChat( voiceChatList, cmd, &snd, &chat ) ) {
		//
		if ( mode == SAY_TEAM || !cg_teamChatsOnly.integer ) {
			vchat.clientNum = clientNum;
			vchat.snd = snd;
			vchat.voiceOnly = voiceOnly;
			Q_strncpyz(vchat.cmd, cmd, sizeof(vchat.cmd));
			if ( mode == SAY_TELL ) {
				Com_sprintf(vchat.message, sizeof(vchat.message), "(%i) [%s]: %c%c%s", clientNum, ci->name, Q_COLOR_ESCAPE, color, chat);
			}
			else if ( mode == SAY_TEAM ) {
				Com_sprintf(vchat.message, sizeof(vchat.message), "(%i) (%s): %c%c%s", clientNum, ci->name, Q_COLOR_ESCAPE, color, chat);
			}
			else {
				Com_sprintf(vchat.message, sizeof(vchat.message), "(%i) %s: %c%c%s", clientNum, ci->name, Q_COLOR_ESCAPE, color, chat);
			}
			CG_AddBufferedVoiceChat(&vchat);
		}
	}
}


/*
=================
CG_VoiceChat
=================
*/
void CG_VoiceChat( int mode ) {
	const char *cmd;
	int clientNum, color;
	qboolean voiceOnly;

	voiceOnly = atoi(CG_Argv(1));
	clientNum = atoi(CG_Argv(2));
	color = atoi(CG_Argv(3));
	cmd = CG_Argv(4);

	if (cg_noTaunt.integer != 0) {
		if (!strcmp(cmd, VOICECHAT_KILLINSULT)  || !strcmp(cmd, VOICECHAT_TAUNT) || \
			!strcmp(cmd, VOICECHAT_DEATHINSULT) || !strcmp(cmd, VOICECHAT_KILLGAUNTLET) || \
			!strcmp(cmd, VOICECHAT_PRAISE)) {
			return;
		}
	}

	CG_VoiceChatLocal( mode, voiceOnly, clientNum, color, cmd );
}
#endif // MISSIONPACK


/*
=================
CG_RemoveChatEscapeChar
=================
*/
static void CG_RemoveChatEscapeChar( char *text ) {
	int i, l;

	l = 0;
	for ( i = 0; text[i]; i++ ) {
		if (text[i] == '\x19')
			continue;
		text[l] = text[i];
		l++;
	}
	text[l] = '\0';
}


/*
=================
CG_ParseAward

RWA: Ratmod award from the server: queue its medal and voice
=================
*/
static void CG_ParseAward( void ) {
	int award = atoi( CG_Argv( 1 ) );
	int count = atoi( CG_Argv( 2 ) );

	if ( count < 1 || award < 0 || award >= EAWARD_NUM_AWARDS ) {
		return;
	}
	if ( !cgs.media.eawardMedals[award] ) {
		return;	// RWA: no medal for this award yet
	}
	CG_PushReward( cgs.media.eawardSounds[award], cgs.media.eawardMedals[award], count );
}


/*
=================
CG_ServerCommand

The string has been tokenized and can be retrieved with
Cmd_Argc() / Cmd_Argv()
=================
*/
static void CG_ServerCommand( void ) {
	const char	*cmd, *id;
	char		text[MAX_SAY_TEXT];

	cmd = CG_Argv(0);

	if ( !cmd[0] ) {
		// server claimed the command
		return;
	}

	if ( !strcmp( cmd, "cp" ) ) {
		CG_CenterPrint( CG_Argv(1), SCREEN_HEIGHT * 0.30, BIGCHAR_WIDTH );
		return;
	}

	if ( !strcmp( cmd, "cs" ) ) {
		CG_ConfigStringModified();
		return;
	}

	if ( !strcmp( cmd, "print" ) ) {
		CG_Printf( "%s", CG_Argv(1) );
#ifdef MISSIONPACK
		cmd = CG_Argv(1);			// yes, this is obviously a hack, but so is the way we hear about
									// votes passing or failing
		if ( !Q_stricmpn( cmd, "vote failed", 11 ) || !Q_stricmpn( cmd, "team vote failed", 16 )) {
			trap_S_StartLocalSound( cgs.media.voteFailed, CHAN_ANNOUNCER );
		} else if ( !Q_stricmpn( cmd, "vote passed", 11 ) || !Q_stricmpn( cmd, "team vote passed", 16 ) ) {
			trap_S_StartLocalSound( cgs.media.votePassed, CHAN_ANNOUNCER );
		}
#endif
		return;
	}

	if ( !strcmp( cmd, "chat" ) ) {
		if ( !cg_teamChatsOnly.integer ) {
			trap_S_StartLocalSound( cgs.media.talkSound, CHAN_LOCAL_SOUND );
			Q_strncpyz( text, CG_Argv(1), MAX_SAY_TEXT );
			CG_RemoveChatEscapeChar( text );
			CG_AddToChat( text );	// RWA: HUD chat (TODO 28)
			id = CG_Argv( 2 );
			if ( *id >= '0' && *id <= '9' )
				CG_Printf( "%s(%i) %s\n", CG_ChatPrefix( qfalse ), atoi( id ), text );	// RWA: prefix
			else
				CG_Printf( "%s%s\n", CG_ChatPrefix( qfalse ), text );	// RWA: prefix
		}
		return;
	}

	if ( !strcmp( cmd, "tchat" ) ) {
		trap_S_StartLocalSound( cgs.media.talkSound, CHAN_LOCAL_SOUND );
		Q_strncpyz( text, CG_Argv(1), MAX_SAY_TEXT );
		CG_RemoveChatEscapeChar( text );
		CG_AddToTeamChat( text );
		id = CG_Argv( 2 );
		if ( *id >= '0' && *id <= '9' )
			CG_Printf( "%s(%i) %s\n", CG_ChatPrefix( qtrue ), atoi( id ), text );	// RWA: prefix
		else
			CG_Printf( "%s%s\n", CG_ChatPrefix( qtrue ), text );	// RWA: prefix
		return;
	}

#ifdef MISSIONPACK
	if ( !strcmp( cmd, "vchat" ) ) {
		CG_VoiceChat( SAY_ALL );
		return;
	}

	if ( !strcmp( cmd, "vtchat" ) ) {
		CG_VoiceChat( SAY_TEAM );
		return;
	}

	if ( !strcmp( cmd, "vtell" ) ) {
		CG_VoiceChat( SAY_TELL );
		return;
	}
#endif

	if ( !strcmp( cmd, "scores" ) ) {
		CG_ParseScores();
		return;
	}

	if ( !strcmp( cmd, "rwscores" ) ) {	// RWA: chunked scoreboard
		CG_ParseRwaScores();
		return;
	}

	if ( !strcmp( cmd, "rwwstats" ) ) {	// RWA: duel weapon grid
		CG_ParseRwaWeaponStats();
		return;
	}

	if ( !strcmp( cmd, "rwawards" ) ) {	// RWA: end-of-match award counts (TODO 20)
		CG_ParseRwaAwards();
		return;
	}

	if ( !strcmp( cmd, "award" ) ) {	// RWA: Ratmod award: "award <id> <count>"
		CG_ParseAward();
		return;
	}

	if ( !strcmp( cmd, "tinfo" ) ) {
		CG_ParseTeamInfo();
		return;
	}

	if ( !strcmp( cmd, "map_restart" ) ) {
		CG_MapRestart();
		return;
	}

	if ( Q_stricmp (cmd, "remapShader") == 0 )
	{
		if (trap_Argc() == 4)
		{
			char shader1[MAX_QPATH];
			char shader2[MAX_QPATH];
			char shader3[MAX_QPATH];

			Q_strncpyz(shader1, CG_Argv(1), sizeof(shader1));
			Q_strncpyz(shader2, CG_Argv(2), sizeof(shader2));
			Q_strncpyz(shader3, CG_Argv(3), sizeof(shader3));

			trap_R_RemapShader(shader1, shader2, shader3);
		}
		
		return;
	}

	// loaddeferred can be both a servercmd and a consolecmd
	if ( !strcmp( cmd, "loaddeferred" ) ) {	// FIXME: spelled wrong, but not changing for demo
		CG_LoadDeferredPlayers();
		return;
	}

	// clientLevelShot is sent before taking a special screenshot for
	// the menu system during development
	if ( !strcmp( cmd, "clientLevelShot" ) ) {
		cg.levelShot = qtrue;
		return;
	}

	// RWA: private ack of an end-of-match map vote so the UI can highlight the pick
	if ( !strcmp( cmd, "mvp" ) ) {
		trap_Cvar_Set( "ui_mapVotePick", CG_Argv( 1 ) );
		return;
	}

	if ( cgs.defrag && cg.demoPlayback ) {
		if ( !strcmp( cmd, "aswitch" ) || !strcmp( cmd, "stats" ) ) {
			return;
		}
	}

	CG_Printf( "Unknown client game command: %s\n", cmd );
}


/*
====================
CG_ExecuteNewServerCommands

Execute all of the server commands that were received along
with this this snapshot.
====================
*/
void CG_ExecuteNewServerCommands( int latestSequence ) {
	while ( cgs.serverCommandSequence < latestSequence ) {
		if ( trap_GetServerCommand( ++cgs.serverCommandSequence ) ) {
			CG_ServerCommand();
		}
	}
}
