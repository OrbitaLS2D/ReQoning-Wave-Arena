// Copyright (C) 1999-2000 Id Software, Inc.
//

// this file holds commands that can be executed by the server console, but not remote clients

#include "g_local.h"

// RWA: IP filtering (g_banIPs / g_filterBan / addip / removeip / listip) retired;
// banlist.txt in engine sv_admin.c handles all bans and kicks.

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

	// RWA: addip / removeip / listip retired (replaced by engine ban / unban / banlist in banlist.txt)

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

