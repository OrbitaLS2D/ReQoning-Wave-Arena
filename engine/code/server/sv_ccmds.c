/*
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Quake III Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

#include "server.h"
#include "../../../gamecode/code/game/bg_mapfit.h" // RWA: map-fits-gametype rule shared with the game module

/*
===============================================================================

OPERATOR CONSOLE ONLY COMMANDS

These commands can only be entered from stdin or by a remote operator datagram
===============================================================================
*/


/*
==================
SV_GetPlayerByHandle

Returns the player with player id or name from Cmd_Argv(1)
==================
*/
client_t *SV_GetPlayerByHandle( void ) {
	client_t	*cl;
	int			i;
	const char		*s;
	char		cleanName[ MAX_NAME_LENGTH ];

	// make sure server is running
	if ( !com_sv_running->integer ) {
		return NULL;
	}

	if ( Cmd_Argc() < 2 ) {
		Com_Printf( "No player specified.\n" );
		return NULL;
	}

	s = Cmd_Argv(1);

	// Check whether this is a numeric player handle
	for(i = 0; s[i] >= '0' && s[i] <= '9'; i++);
	
	if(!s[i])
	{
		int plid = atoi(s);

		// Check for numeric playerid match
		if(plid >= 0 && plid < sv.maxclients)
		{
			cl = &svs.clients[plid];
			
			if (cl->state >= CS_CONNECTED)
				return cl;
		}
	}

	// check for a name match
	for ( i = 0, cl = svs.clients; i < sv.maxclients; i++, cl++ ) {
		if ( cl->state < CS_CONNECTED ) {
			continue;
		}
		if ( !Q_stricmp( cl->name, s ) ) {
			return cl;
		}

		Q_strncpyz( cleanName, cl->name, sizeof(cleanName) );
		Q_CleanStr( cleanName );
		if ( !Q_stricmp( cleanName, s ) ) {
			return cl;
		}
	}

	Com_Printf( "Player %s is not on the server\n", s );

	return NULL;
}


/*
==================
SV_GetPlayerByNum

Returns the player with idnum from Cmd_Argv(1)
==================
*/
static client_t *SV_GetPlayerByNum( void ) {
	client_t	*cl;
	int			i;
	int			idnum;
	const char		*s;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		return NULL;
	}

	if ( Cmd_Argc() < 2 ) {
		Com_Printf( "No player specified.\n" );
		return NULL;
	}

	s = Cmd_Argv(1);

	for (i = 0; s[i]; i++) {
		if (s[i] < '0' || s[i] > '9') {
			Com_Printf( "Bad slot number: %s\n", s);
			return NULL;
		}
	}
	idnum = atoi( s );
	if ( idnum < 0 || idnum >= sv.maxclients ) {
		Com_Printf( "Bad client slot: %i\n", idnum );
		return NULL;
	}

	cl = &svs.clients[idnum];
	if ( cl->state < CS_CONNECTED ) {
		Com_Printf( "Client %i is not active\n", idnum );
		return NULL;
	}
	return cl;
}

//=========================================================


/*
==================
SV_Map_f

Restart the server on a different map
==================
*/

/* RWA: map <name> [gt]; enforce arena type when the map has one. */
static int SV_GametypeForName( const char *s ) { /* RWA-GT */
	int i;
	static const char *names[] = {
		"ffa", "duel", "tourney", "tournament", "1v1",
		"sp", "tdm", "team", "ctf",
		"1fctf", "oneflag",
		"overload", "ovld", "obelisk",
		"harvester", "harvest", "harv"
	};
	static const int gts[] = { 0,1,1,1,1, 2,3,3,4, 5,5, 6,6,6, 7,7,7 };
	char buf[32];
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
	{
		int digits, n;
		digits = buf[0] ? 1 : 0;
		for ( n = 0; buf[n]; n++ ) {
			if ( buf[n] < '0' || buf[n] > '9' ) {
				digits = 0;
				break;
			}
		}
		if ( digits ) {
			n = atoi( buf );
			if ( n < 0 || n > 7 ) {	// RWA: 2 (single player) is accepted; the game turns it into FFA on a dedicated server
				return -1;
			}
			return n;
		}
	}
	return -1;
}

// RWA: the arena token table and the feasibility rule live in bg_mapfit.h (shared with the game)

// RWA: read .arena / arenas.txt the same way the game does (G_ParseInfos):
// { key value ... } blocks via COM_Parse / COM_ParseExt, comments, quotes,
// and case-insensitive keys (Info_ValueForKey). A local pointer is passed
// to COM_ParseExt so this cannot fight another parser's data pointer.
// Tokens are copied immediately (com_token is shared). We do not call
// COM_BeginParseSession, which would reset a caller's line state.
// Loops are bounded so a malformed file cannot spin. No mode names here.
#define RWA_ARENA_MAX_BLOCKS	4096
#define RWA_ARENA_MAX_PAIRS		256
#define RWA_ARENA_MAX_SKIP		1024

static qboolean SV_ScanArenaBuf( char *buf, const char *map, char *typeOut, int typeSize ) {
	const char *p;
	const char *token;
	char key[MAX_TOKEN_CHARS];
	char info[MAX_INFO_STRING];
	int blocks, pairs, skip;

	if ( !buf || !map || !typeOut || typeSize < 1 ) {
		return qfalse;
	}
	typeOut[0] = '\0';
	p = buf;

	for ( blocks = 0; blocks < RWA_ARENA_MAX_BLOCKS && p; blocks++ ) {
		token = COM_Parse( &p );
		if ( !token[0] ) {
			break;
		}
		if ( strcmp( token, "{" ) ) {
			// RWA: G_ParseInfos stops the file on a missing '{'; no print
			// (this runs on every map command, not at load)
			break;
		}

		info[0] = '\0';
		for ( pairs = 0; pairs < RWA_ARENA_MAX_PAIRS; pairs++ ) {
			token = COM_ParseExt( &p, qtrue );
			if ( !token[0] ) {
				// RWA: unexpected end of a block, same as G_ParseInfos
				break;
			}
			if ( !strcmp( token, "}" ) ) {
				break;
			}
			Q_strncpyz( key, token, sizeof( key ) );

			token = COM_ParseExt( &p, qfalse );
			if ( !token[0] ) {
				token = "<NULL>";	// RWA: G_ParseInfos uses this stand-in
			}
			Info_SetValueForKey( info, key, token );
		}
		if ( pairs >= RWA_ARENA_MAX_PAIRS ) {
			// RWA: skip to the closing '}' so the next block stays aligned
			for ( skip = 0; skip < RWA_ARENA_MAX_SKIP && p; skip++ ) {
				token = COM_ParseExt( &p, qtrue );
				if ( !token[0] || !strcmp( token, "}" ) ) {
					break;
				}
			}
		}

		if ( !Q_stricmp( Info_ValueForKey( info, "map" ), map ) ) {
			Q_strncpyz( typeOut, Info_ValueForKey( info, "type" ), typeSize );
			return qtrue;
		}
	}
	return qfalse;
}

static qboolean SV_ArenaAllowsGametype( const char *map, int gt ) { /* RWA-GT */
	char buf[65536];
	char list[4096];
	char type[128];
	char fname[MAX_QPATH];
	fileHandle_t f;
	int len, nfiles, i;
	char *p;

	type[0] = 0;
	len = FS_FOpenFileRead( "scripts/arenas.txt", &f, qfalse );
	if ( len > 0 && f ) {
		if ( len >= (int)sizeof( buf ) ) len = (int)sizeof( buf ) - 1;
		FS_Read( buf, len, f );
		FS_FCloseFile( f );
		buf[len] = 0;
		if ( SV_ScanArenaBuf( buf, map, type, sizeof( type ) ) ) {
			goto have;
		}
	}
	nfiles = FS_GetFileList( "scripts", ".arena", list, sizeof( list ) );
	p = list;
	for ( i = 0; i < nfiles && *p; i++ ) {
		Com_sprintf( fname, sizeof( fname ), "scripts/%s", p );
		p += strlen( p ) + 1;
		len = FS_FOpenFileRead( fname, &f, qfalse );
		if ( len <= 0 || !f ) continue;
		if ( len >= (int)sizeof( buf ) ) len = (int)sizeof( buf ) - 1;
		FS_Read( buf, len, f );
		FS_FCloseFile( f );
		buf[len] = 0;
		if ( SV_ScanArenaBuf( buf, map, type, sizeof( type ) ) ) {
			goto have;
		}
	}
	// RWA: no arena record names this map
	return BG_MapAllowsGametype( map, gt, qfalse, "" );
have:
	// RWA: the rule itself is shared with the game module (bg_mapfit.h)
	return BG_MapAllowsGametype( map, gt, qtrue, type );
}

static void SV_Map_f( void ) {
	const char		*cmd;
	const char		*map;
	qboolean	killBots, cheat;
	char		expanded[MAX_QPATH];
	char		mapname[MAX_QPATH];
	int			len;

	map = Cmd_Argv(1);
	if ( !map || !*map ) {
		Com_Printf( "Usage: map <mapname> [mode|gametype]\n" ); // RWA: modes too
		return;
	}

	// RWA: devmap is for development and loads any map that exists,
	// even when that map is not marked for the current mode or gametype.
	{
		const char *devcmd = Cmd_Argv( 0 );
		qboolean devmap = ( !Q_stricmp( devcmd, "devmap" ) || !Q_stricmp( devcmd, "spdevmap" ) ) ? qtrue : qfalse;

	/* RWA: optional 2nd arg. Generic gametype names/numbers are handled here
	   (arena check, latch g_gametype). A mode name is not resolved in the
	   engine (the mode list lives in the game, so other mods can run). If
	   the game is running the word is passed to applymode, which checks
	   the map and uses G_QueueMapCommand. On first load the word is stored
	   in g_modePending and the map loads; the game applies it at init. */
	{
		int gtnow;
		const char *word;

		if ( Cmd_Argc() >= 3 ) {
			word = Cmd_Argv( 2 );
			gtnow = SV_GametypeForName( word );
			if ( gtnow >= 0 ) {
				if ( !devmap && !SV_ArenaAllowsGametype( map, gtnow ) ) {	// RWA: devmap ignores the gametype list
					Com_Printf( "^1%s is not marked for that gametype.^7\n", map ); /* RWA-GT */
					return;
				}
				Cvar_Set( "g_gametype", va( "%d", gtnow ) );
				// RWA: a bare gametype, not a mode name
				Cvar_Set( "g_modePending", "" );
			} else {
				// RWA: pass the mode word through; do not resolve it here
				Cvar_Set( "g_modePending", word );
				// RWA: applymode checks that the map fits and then runs "map",
				// which would refuse a devmap and turn cheats off. devmap loads
				// the map itself and lets the game apply the pending mode.
				if ( !devmap && com_sv_running && com_sv_running->integer && sv.state == SS_GAME ) {
					Cbuf_ExecuteText( EXEC_NOW, va( "applymode %s %s\n", word, map ) );
					return;
				}
				// first load: no game yet; load the map, game applies at init
			}
		} else if ( sv_gametype->latchedString ) {
			// RWA: a voted mode/gametype is latched; check the map against that
			gtnow = atoi( sv_gametype->latchedString );
			if ( !devmap && !SV_ArenaAllowsGametype( map, gtnow ) ) {	// RWA: devmap ignores the gametype list
				Com_Printf( "^1%s is not marked for that gametype.^7\n", map ); /* RWA-GT */
				return;
			}
		} else {
			gtnow = Cvar_VariableIntegerValue( "g_gametype" );
			if ( !devmap && !SV_ArenaAllowsGametype( map, gtnow ) ) {	// RWA: devmap ignores the gametype list
				Com_Printf( "^1%s is not marked for that gametype.^7\n", map ); /* RWA-GT */
				return;
			}
		}
	}


		Com_sprintf( expanded, sizeof( expanded ), "maps/%s.bsp", map );
	// bypass pure check so we can open downloaded map
	FS_BypassPure();
	len = FS_FOpenFileRead( expanded, NULL, qfalse );
	FS_RestorePure();
	if ( len == -1 ) {
		Com_Printf( "Can't find map %s\n", expanded );
		return;
	}
	// RWA: tell the game this load came from devmap, so a pending mode is
	// applied even when the map is not marked for it. Cleared on a normal map.
	// RWA: -1 = a normal map is loading (sv_cheats still has the previous map's value)
	Cvar_Set( "rwa_devmapLoad", devmap ? "1" : "-1" );
	}

	// force latched values to get set
	Cvar_Get ("g_gametype", "0", CVAR_SERVERINFO | CVAR_USERINFO | CVAR_LATCH );

	cmd = Cmd_Argv(0);
	if( Q_stricmpn( cmd, "sp", 2 ) == 0 ) {
		Cvar_SetIntegerValue( "g_gametype", GT_SINGLE_PLAYER );
		// may not set sv_maxclients directly, always set latched
		Cvar_SetLatched( "sv_maxclients", "8" );
		cmd += 2;
		if (!Q_stricmp( cmd, "devmap" ) ) {
			cheat = qtrue;
		} else {
			cheat = qfalse;
		}
		killBots = qtrue;
	}
	else {
		if ( !Q_stricmp( cmd, "devmap" ) ) {
			cheat = qtrue;
		} else {
			cheat = qfalse;
		}
		if( sv_gametype->integer == GT_SINGLE_PLAYER ) {
			Cvar_SetIntegerValue( "g_gametype", GT_FFA );
			killBots = qtrue;
		} else {
			killBots = qfalse;
		}
	}

	// save the map name here cause on a map restart we reload the rwaconfig.cfg
	// and thus nuke the arguments of the map command
	Q_strncpyz(mapname, map, sizeof(mapname));

	// start up the map
	SV_SpawnServer( mapname, killBots );

	// set the cheat value
	// if the level was started with "map <levelname>", then
	// cheats will not be allowed.  If started with "devmap <levelname>"
	// then cheats will be allowed
	if ( cheat ) {
		Cvar_Set( "sv_cheats", "1" );
	} else {
		Cvar_Set( "sv_cheats", "0" );
	}
}


/*
================
SV_MapRestart_f

Completely restarts a level, but doesn't send a new gamestate to the clients.
This allows fair starts with variable load times.
================
*/
static void SV_MapRestart_f( void ) {
	int			i;
	client_t	*client;
	const char		*denied;
	qboolean	isBot;
	int			delay;

	// make sure we aren't restarting twice in the same frame
	if ( com_frameTime == sv.restartedServerId ) {
		return;
	}

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	if ( sv.restartTime != 0 ) {
		return;
	}

	if ( Cmd_Argc() > 1 ) {
		delay = atoi( Cmd_Argv(1) );
	} else {
		delay = 5;
	}

	// RWA: stock delayed map_restart when g_doWarmup was 0 is gone; ready-up
	// is always on, so map_restart behaves as it did with g_doWarmup 1
	// (immediate, or a full SV_SpawnServer if latched cvars changed).

	// check for changes in variables that can't just be restarted
	// check for maxclients change
	if ( sv_maxclients->modified || sv_gametype->modified || sv_pure->modified ) {
		char	mapname[MAX_QPATH];

		Com_Printf( "variable change -- restarting.\n" );
		// restart the map the slow way
		Q_strncpyz( mapname, Cvar_VariableString( "mapname" ), sizeof( mapname ) );

		SV_SpawnServer( mapname, qfalse );
		return;
	}

	// toggle the server bit so clients can detect that a
	// map_restart has happened
	svs.snapFlagServerBit ^= SNAPFLAG_SERVERCOUNT;

	// generate a new restartedServerid
	sv.restartedServerId = com_frameTime;

	// if a map_restart occurs while a client is changing maps, we need
	// to give them the correct time so that when they finish loading
	// they don't violate the backwards time check in cl_cgame.c
	for ( i = 0; i < sv.maxclients; i++ ) {
		if ( svs.clients[i].state == CS_PRIMED ) {
			svs.clients[i].oldServerTime = sv.restartTime;
		}
	}

	// reset all the vm data in place without changing memory allocation
	// note that we do NOT set sv.state = SS_LOADING, so configstrings that
	// had been changed from their default values will generate broadcast updates
	sv.state = SS_LOADING;
	sv.restarting = qtrue;

	// make sure that level time is not zero
	//sv.time = sv.time ? sv.time : 8;

	SV_RestartGameProgs();

	// run a few frames to allow everything to settle
	for ( i = 0; i < 3; i++ )
	{
		Cbuf_Wait();
		sv.time += 100;
		VM_Call( gvm, 1, GAME_RUN_FRAME, sv.time );
	}

	sv.state = SS_GAME;
	sv.restarting = qfalse;

	// connect and begin all the clients
	for ( i = 0; i < sv.maxclients; i++ ) {
		client = &svs.clients[i];

		// send the new gamestate to all connected clients
		if ( client->state < CS_CONNECTED ) {
			continue;
		}

		// don't delta from pre-map_restart messages
		client->deltaStart = client->netchan.outgoingSequence;

		if ( client->netchan.remoteAddress.type == NA_BOT ) {
			isBot = qtrue;
		} else {
			isBot = qfalse;
		}

		// add the map_restart command
		SV_AddServerCommand( client, "map_restart\n" );

		// connect the client again, without the firstTime flag
		denied = GVM_ArgPtr( VM_Call( gvm, 3, GAME_CLIENT_CONNECT, i, qfalse, isBot ) );
		if ( denied ) {
			// this generally shouldn't happen, because the client
			// was connected before the level change
			SV_DropClient( client, denied );
			Com_Printf( "SV_MapRestart_f(%d): dropped client %i - denied!\n", delay, i );
			continue;
		}

		if ( client->state == CS_ACTIVE ) {
			SV_ClientEnterWorld( client );
		}
	}

	// run another frame to allow things to look at all the players
	Cbuf_Wait();
	sv.time += 100;
	VM_Call( gvm, 1, GAME_RUN_FRAME, sv.time );
	svs.time += 100;

	for ( i = 0; i < sv.maxclients; i++ ) {
		client = &svs.clients[i];
		if ( client->state >= CS_PRIMED ) {
			// accept usercmds starting from current server time only
			// to emulate original behavior which dropped pre-restart commands via serverid check
			Com_Memset( &client->lastUsercmd, 0x0, sizeof( client->lastUsercmd ) );
			client->lastUsercmd.serverTime = sv.time - 1;
		}
	}
}


/*
==================
SV_Kick_f

Kick a user off of the server  FIXME: move to game
==================
*/
static void SV_Kick_f( void ) {
	client_t	*cl;
	int			i;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	if ( Cmd_Argc() != 2 ) {
		Com_Printf ("Usage: kick <player name>\nkick all = kick everyone\nkick allbots = kick all bots\n");
		return;
	}

	cl = SV_GetPlayerByHandle();
	if ( !cl ) {
		if ( !Q_stricmp( Cmd_Argv( 1 ), "all" ) ) {
			for ( i = 0, cl = svs.clients; i < sv.maxclients; i++, cl++ ) {
				if ( cl->state < CS_CONNECTED ) {
					continue;
				}
				if ( cl->netchan.remoteAddress.type == NA_LOOPBACK ) {
					continue;
				}
				SV_DropClient( cl, "was kicked" );
				cl->lastPacketTime = svs.time;	// in case there is a funny zombie
			}
		}
		else if ( !Q_stricmp( Cmd_Argv( 1 ), "allbots" ) ) {
			for ( i = 0, cl = svs.clients; i < sv.maxclients; i++, cl++ ) {
				if ( cl->state < CS_CONNECTED ) {
					continue;
				}
				if ( cl->netchan.remoteAddress.type != NA_BOT ) {
					continue;
				}
				SV_DropClient( cl, "was kicked" );
				cl->lastPacketTime = svs.time;	// in case there is a funny zombie
			}
		}
		return;
	}
	if ( cl->netchan.remoteAddress.type == NA_LOOPBACK ) {
		Com_Printf( "Cannot kick host player\n" );
		return;
	}

	SV_DropClient( cl, "was kicked" );
	cl->lastPacketTime = svs.time;	// in case there is a funny zombie
}

/*
==================
SV_KickBots_f

Kick all bots off of the server
==================
*/
static void SV_KickBots_f( void ) {
	client_t	*cl;
	int			i;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf("Server is not running.\n");
		return;
	}

	for( i = 0, cl = svs.clients; i < sv.maxclients; i++, cl++ ) {
		if ( cl->state < CS_CONNECTED ) {
			continue;
		}

		if ( cl->netchan.remoteAddress.type != NA_BOT ) {
			continue;
		}

		SV_DropClient( cl, "was kicked" );
		cl->lastPacketTime = svs.time; // in case there is a funny zombie
	}
}
/*
==================
SV_KickAll_f

Kick all users off of the server
==================
*/
static void SV_KickAll_f( void ) {
	client_t *cl;
	int i;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	for( i = 0, cl = svs.clients; i < sv.maxclients; i++, cl++ ) {
		if ( cl->state < CS_CONNECTED ) {
			continue;
		}

		if ( cl->netchan.remoteAddress.type == NA_LOOPBACK ) {
			continue;
		}

		SV_DropClient( cl, "was kicked" );
		cl->lastPacketTime = svs.time; // in case there is a funny zombie
	}
}

/*
==================
SV_KickNum_f

Kick a user off of the server
==================
*/
static void SV_KickNum_f( void ) {
	client_t	*cl;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	if ( Cmd_Argc() != 2 ) {
		Com_Printf ("Usage: %s <client number>\n", Cmd_Argv(0));
		return;
	}

	cl = SV_GetPlayerByNum();
	if ( !cl ) {
		return;
	}
	if ( cl->netchan.remoteAddress.type == NA_LOOPBACK ) {
		Com_Printf("Cannot kick host player\n");
		return;
	}

	SV_DropClient( cl, "was kicked" );
	cl->lastPacketTime = svs.time;	// in case there is a funny zombie
}

/*
** SV_Strlen -- skips color escape codes
*/
int SV_Strlen( const char *str ) {
	const char *s = str;
	int count = 0;

	while ( *s ) {
		if ( Q_IsColorString( s ) ) {
			s += 2;
		} else {
			count++;
			s++;
		}
	}

	return count;
}


/*
================
SV_Status_f
================
*/
static void SV_Status_f( void ) {
	int i, j, l;
	const client_t *cl;
	const playerState_t *ps;
	const char *s;
	int max_namelength;
	int max_addrlength;
	char names[ MAX_CLIENTS * MAX_NAME_LENGTH ], *np[ MAX_CLIENTS ], nl[ MAX_CLIENTS ], *nc;
	char addrs[ MAX_CLIENTS * 48 ], *ap[ MAX_CLIENTS ], al[ MAX_CLIENTS ], *ac;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	max_namelength = 4; // strlen( "name" )
	max_addrlength = 7; // strlen( "address" )

	nc = names; *nc = '\0';
	ac = addrs; *ac = '\0';

	Com_Memset( np, 0, sizeof( np ) );
	Com_Memset( nl, 0, sizeof( nl ) );

	Com_Memset( ap, 0, sizeof( ap ) );
	Com_Memset( al, 0, sizeof( al ) );

	// first pass: save and determine max.lengths of name/address fields
	for ( i = 0, cl = svs.clients; i < sv.maxclients; i++, cl++ )
	{
		if ( cl->state == CS_FREE )
			continue;

		l = strlen( cl->name ) + 1;
		strcpy( nc, cl->name );
		np[ i ] = nc; nc += l;			// name pointer in name buffer
		nl[ i ] = SV_Strlen( cl->name );// name length without color sequences
		if ( nl[ i ] > max_namelength )
			max_namelength = nl[ i ];

		s = NET_AdrToString( &cl->netchan.remoteAddress );
		l = strlen( s ) + 1;
		strcpy( ac, s );
		ap[ i ] = ac; ac += l;			// address pointer in address buffer
		al[ i ] = l - 1;				// address length
		if ( al[ i ] > max_addrlength )
			max_addrlength = al[ i ];
	}

	Com_Printf( "map: %s\n", sv_mapname->string );

#if 0
	Com_Printf( "cl score ping name                        address                     rate\n" );
	Com_Printf( "-- ----- ---- --------------------------- --------------------------- -----\n" );
#else // variable-length fields
	Com_Printf( "cl score ping name" );
	for ( i = 0; i < max_namelength - 4; i++ )
		Com_Printf( " " );
	Com_Printf( " address" );
	for ( i = 0; i < max_addrlength - 7; i++ )
		Com_Printf( " " );
	Com_Printf( " rate\n" );

	Com_Printf( "-- ----- ---- " );
	for ( i = 0; i < max_namelength; i++ )
		Com_Printf( "-" );
	Com_Printf( " " );
	for ( i = 0; i < max_addrlength; i++ )
		Com_Printf( "-" );
	Com_Printf( " -----\n" );
#endif

	for ( i = 0, cl = svs.clients; i < sv.maxclients; i++, cl++ )
	{
		if ( cl->state == CS_FREE )
			continue;

		Com_Printf( S_COLOR_WHITE "%2i ", i ); // id	// RWA: white client number
		ps = SV_GameClientNum( i );
		Com_Printf( "%5i ", ps->persistant[PERS_SCORE] );

		// ping/status
		if ( cl->state == CS_PRIMED )
			Com_Printf( " PRM " );
		else if ( cl->state == CS_CONNECTED )
			Com_Printf( " CON " );
		else if ( cl->state == CS_ZOMBIE )
			Com_Printf( " ZMB " );
		else
			Com_Printf( "%4i ", cl->ping < 999 ? cl->ping : 999 );
	
		// variable-length name field
		s = np[ i ];
		Com_Printf( S_COLOR_WHITE "%s", s );	// RWA: name keeps the player's colors
		l = max_namelength - nl[ i ];
		for ( j = 0; j < l; j++ )
			Com_Printf( " " );

		// variable-length address field
		s = ap[ i ];
		Com_Printf( S_COLOR_WHITE " %s", s );
		l = max_addrlength - al[ i ];
		for ( j = 0; j < l; j++ )
			Com_Printf( " " );

		// rate
		Com_Printf( " %5i\n", cl->rate );
	}

	Com_Printf( "\n" );
}


/*
==================
SV_ConSay_f
==================
*/
static void SV_ConSay_f( void ) {
	char	*p;
	char	text[MAX_STRING_CHARS];
	int		len;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	if ( Cmd_Argc () < 2 ) {
		return;
	}

	p = Cmd_ArgsFrom( 1 );
	len = (int)strlen( p );

	if ( len > 1000 ) {
		return;
	}

	if ( *p == '"' ) {
		p[len-1] = '\0';
		p++;
	}

	strcpy( text, "console: " );
	strcat( text, p );

	SV_SendServerCommand( NULL, "chat \"%s\"", text );
}


/*
==================
SV_ConTell_f
==================
*/
static void SV_ConTell_f( void ) {
	char	*p;
	char	text[MAX_STRING_CHARS];
	client_t	*cl;
	int		len;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	if ( Cmd_Argc() < 3 ) {
		Com_Printf( "Usage: tell <client number> <text>\n" );
		return;
	}

	cl = SV_GetPlayerByNum();
	if ( !cl ) {
		return;
	}

	p = Cmd_ArgsFrom( 2 );
	len = (int)strlen( p );

	if ( len > 1000 ) {
		return;
	}

	if ( *p == '"' ) {
		p[len-1] = '\0';
		p++;
	}

	strcpy( text, S_COLOR_MAGENTA "console: " );
	strcat( text, p );

	Com_Printf( "%s\n", text );
	SV_SendServerCommand( cl, "chat \"%s\"", text );
}


/*
==================
SV_Heartbeat_f

Also called by SV_DropClient, SV_DirectConnect, and SV_SpawnServer
==================
*/
void SV_Heartbeat_f( void ) {
	svs.nextHeartbeatTime = svs.time;
}


/*
===========
SV_Serverinfo_f

Examine the serverinfo string
===========
*/
static void SV_Serverinfo_f( void ) {
	const char *info;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	Com_Printf ("Server info settings:\n");
	info = sv.configstrings[ CS_SERVERINFO ];
	if ( info ) {
		Info_Print( info );
	}
}


/*
===========
SV_Systeminfo_f

Examine the systeminfo string
===========
*/
static void SV_Systeminfo_f( void ) {
	const char *info;
	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}
	Com_Printf( "System info settings:\n" );
	info = sv.configstrings[ CS_SYSTEMINFO ];
	if ( info ) {
		Info_Print( info );
	}
}


/*
===========
SV_DumpUser_f

Examine all a users info strings
===========
*/
static void SV_DumpUser_f( void ) {
	client_t	*cl;

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	if ( Cmd_Argc() != 2 ) {
		Com_Printf ("Usage: dumpuser <userid>\n");
		return;
	}

	cl = SV_GetPlayerByHandle();
	if ( !cl ) {
		return;
	}

	Com_Printf( "userinfo\n" );
	Com_Printf( "--------\n" );
	Info_Print( cl->userinfo );
}


/*
=================
SV_KillServer
=================
*/
static void SV_KillServer_f( void ) {
	SV_Shutdown( "killserver" );
}


/*
=================
SV_Locations
=================
*/
static void SV_Locations_f( void ) {

	// make sure server is running
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	if ( !sv_clientTLD->integer ) {
		Com_Printf( "Disabled on this server.\n" );
		return;
	}

	SV_PrintLocations_f( NULL );
}

//===========================================================

/*
==================
SV_CompleteMapName
==================
*/
static void SV_CompleteMapName( const char *args, int argNum ) {
	if ( argNum == 2 ) 	{
		if ( sv.pure != 0 ) {
			Field_CompleteFilename( "maps", "bsp", qtrue, FS_MATCH_PK3s | FS_MATCH_STICK );
		} else {
			Field_CompleteFilename( "maps", "bsp", qtrue, FS_MATCH_ANY | FS_MATCH_STICK );
		}
	}
}


/*
==================
SV_AddOperatorCommands
==================
*/
void SV_AddOperatorCommands( void ) {
	static qboolean	initialized;

	if ( initialized ) {
		return;
	}
	initialized = qtrue;

	Cmd_AddCommand ("heartbeat", SV_Heartbeat_f);
	Cmd_AddCommand ("kick", SV_Kick_f);
	Cmd_AddCommand ("kickbots", SV_KickBots_f);
	Cmd_AddCommand ("kickall", SV_KickAll_f);
	Cmd_AddCommand ("kicknum", SV_KickNum_f);
	Cmd_AddCommand ("clientkick", SV_KickNum_f); // Legacy command
	Cmd_AddCommand ("status", SV_Status_f);
	Cmd_AddCommand ("dumpuser", SV_DumpUser_f);
	Cmd_AddCommand ("map_restart", SV_MapRestart_f);
	Cmd_AddCommand ("sectorlist", SV_SectorList_f);
	Cmd_AddCommand ("map", SV_Map_f);
	Cmd_SetCommandCompletionFunc( "map", SV_CompleteMapName );
#ifndef PRE_RELEASE_DEMO
	Cmd_AddCommand ("devmap", SV_Map_f);
	Cmd_SetCommandCompletionFunc( "devmap", SV_CompleteMapName );
	Cmd_AddCommand ("spmap", SV_Map_f);
	Cmd_SetCommandCompletionFunc( "spmap", SV_CompleteMapName );
	Cmd_AddCommand ("spdevmap", SV_Map_f);
	Cmd_SetCommandCompletionFunc( "spdevmap", SV_CompleteMapName );
#endif
	Cmd_AddCommand ("killserver", SV_KillServer_f);
	Cmd_AddCommand( "filter", SV_AddFilter_f );
	Cmd_AddCommand( "filtercmd", SV_AddFilterCmd_f );
}


/*
==================
SV_RemoveOperatorCommands
==================
*/
void SV_RemoveOperatorCommands( void ) {
#if 0
	// removing these won't let the server start again
	Cmd_RemoveCommand ("heartbeat");
	Cmd_RemoveCommand ("kick");
	Cmd_RemoveCommand ("kicknum");
	Cmd_RemoveCommand ("clientkick");
	Cmd_RemoveCommand ("kickall");
	Cmd_RemoveCommand ("kickbots");
	Cmd_RemoveCommand ("status");
	Cmd_RemoveCommand ("dumpuser");
	Cmd_RemoveCommand ("map_restart");
	Cmd_RemoveCommand ("sectorlist");
#endif
}


void SV_AddDedicatedCommands( void )
{
	Cmd_AddCommand( "serverinfo", SV_Serverinfo_f );
	Cmd_AddCommand( "systeminfo", SV_Systeminfo_f );
	Cmd_AddCommand( "tell", SV_ConTell_f );
	Cmd_AddCommand( "say", SV_ConSay_f );
	Cmd_AddCommand( "locations", SV_Locations_f );
}


void SV_RemoveDedicatedCommands( void )
{
	Cmd_RemoveCommand( "serverinfo" );
	Cmd_RemoveCommand( "systeminfo" );
	Cmd_RemoveCommand( "tell" );
	Cmd_RemoveCommand( "say" );
	Cmd_RemoveCommand( "locations" );
}

// RWA: dedicated autostart (no +map). The engine only needs a bootable
// map: the first installed map named in server_mapPoolFile (text before the
// "|", mode words are not read here: the mode list stays mod-side), else
// the first installed maps/*.bsp. It loads that map as gametype 0 (FFA
// runs on any map) with sv_autoStart set; the game module then picks the
// real first map and mode with its rotation (server_rotation 0/1).
#define RWA_ENG_POOL_LINE	128

static qboolean SV_AutostartMapOk( const char *map ) {
	fileHandle_t	f;
	int				len;
	char			path[MAX_QPATH];
	const char		*p;

	if ( !map || !map[0] || strlen( map ) >= MAX_QPATH - 9 ) {
		return qfalse;
	}
	// RWA: same character rules as the game's RWA_ValidMapName
	for ( p = map; *p; p++ ) {
		if ( *p <= ' ' || *p == '/' || *p == '\\' || *p == '.' || *p == ';' || *p == '%' || *p == '"' ) {
			return qfalse;
		}
	}
	Com_sprintf( path, sizeof( path ), "maps/%s.bsp", map );
	len = FS_FOpenFileRead( path, &f, qfalse );
	if ( f ) {
		FS_FCloseFile( f );
	}
	return ( len >= 144 ) ? qtrue : qfalse;
}

// RWA: first installed map named in the pool file; out empty if none
static void SV_AutostartPoolMap( char *out, int outSize ) {
	char			file[MAX_QPATH];
	char			line[RWA_ENG_POOL_LINE];
	char			*buf;
	int				len, pos, n, i;

	out[0] = '\0';
	Cvar_VariableStringBuffer( "server_mapPoolFile", file, sizeof( file ) );
	if ( !file[0] || strstr( file, ".." ) ) {
		return;
	}
	len = FS_ReadFile( file, (void **)&buf );
	if ( len <= 0 || !buf ) {
		return;
	}
	pos = 0;
	while ( pos < len && !out[0] ) {
		n = 0;
		while ( pos < len && buf[pos] != '\n' && buf[pos] != '\r' ) {
			if ( n < (int)sizeof( line ) - 1 ) {
				line[n++] = buf[pos];
			}
			pos++;
		}
		line[n] = '\0';
		while ( pos < len && ( buf[pos] == '\n' || buf[pos] == '\r' ) ) {
			pos++;
		}
		for ( i = 0; line[i]; i++ ) {
			if ( line[i] == '|' || line[i] == '#' || ( line[i] == '/' && line[i + 1] == '/' ) ) {
				line[i] = '\0';
				break;
			}
		}
		i = 0;
		while ( line[i] == ' ' || line[i] == '\t' ) {
			i++;
		}
		n = (int)strlen( line + i );
		while ( n > 0 && ( line[i + n - 1] == ' ' || line[i + n - 1] == '\t' ) ) {
			line[i + --n] = '\0';
		}
		if ( SV_AutostartMapOk( line + i ) ) {
			Q_strncpyz( out, line + i, outSize );
		}
	}
	FS_FreeFile( buf );
}

/*
==================
SV_PoolAutostart

RWA: one-shot. After startup +commands have been executed, a dedicated
server that still has no map loads a bootstrap map (see above) and lets the
game's rotation pick the first real map. +map / +devmap win because they
run first. Listen servers are left to the UI. Returns qtrue if a map
command was issued (do not block on stdin).
==================
*/
qboolean SV_PoolAutostart( void ) {
	static qboolean	tried;
	char			map[MAX_QPATH];
	char			**list;
	int				i, n;

	if ( tried || com_sv_running->integer ) {
		return qfalse;
	}
	tried = qtrue;

	SV_AutostartPoolMap( map, sizeof( map ) );
	if ( !map[0] ) {
		list = FS_ListFiles( "maps", ".bsp", &n );
		for ( i = 0; list && i < n && !map[0]; i++ ) {
			char name[MAX_QPATH];
			int l;

			Q_strncpyz( name, list[i], sizeof( name ) );
			l = (int)strlen( name );
			if ( l > 4 && !Q_stricmp( name + l - 4, ".bsp" ) ) {
				name[l - 4] = '\0';
			}
			if ( SV_AutostartMapOk( name ) ) {
				Q_strncpyz( map, name, sizeof( map ) );
			}
		}
		if ( list ) {
			FS_FreeFileList( list );
		}
	}
	if ( !map[0] ) {
		Com_Printf( "RWA: no installed maps; not autostarting.\n" );
		return qfalse;
	}
	Com_Printf( "RWA: autostart: loading %s, the game's rotation picks the first map.\n", map );
	Cvar_Set( "g_gametype", "0" );
	Cvar_Set( "g_modePending", "" );
	Cvar_Set( "sv_autoStart", "1" );	// RWA: read by G_InitGame of this one load
	Cbuf_ExecuteText( EXEC_NOW, va( "map %s\n", map ) );
	Cvar_Set( "sv_autoStart", "0" );	// RWA: only set during the bootstrap map load
	return qtrue;
}
