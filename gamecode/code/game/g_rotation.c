// Public Domain

#include "g_local.h"

qboolean G_MapExist( const char *map ) 
{
	fileHandle_t fh;
	int len;

	if ( !map || !*map )
		return qfalse;

	len = trap_FS_FOpenFile( va( "maps/%s.bsp", map ), &fh, FS_READ );

	if ( len < 0 )
		return qfalse;

	trap_FS_FCloseFile( fh );

	return ( len >= 144 ) ? qtrue : qfalse ;
}


static void G_LoadMapEx( const char *map, int flags );

/*
==================
G_QueueMapCommand

RWA: every game-side map change goes through here instead of setting
level.restarted right after trap_SendConsoleCommand. The engine may refuse
the command (SV_Map_f: arena not marked for the gametype, missing bsp), and
then no new game is ever started, so a bare restarted flag froze the server
forever. level.restarted still freezes G_RunFrame (as stock), but
G_MapCommandWatchdog ends it if the engine has not begun the change in time.
cmd may hold several newline separated console lines. what names the target
for the failure message.
==================
*/
void G_QueueMapCommand( const char *cmd, const char *what, int flags ) {
	char *p;

	trap_SendConsoleCommand( EXEC_APPEND, cmd );
	level.restarted = qtrue;
	level.rwaMapCmdPending = qtrue;
	level.rwaMapCmdTime = level.time;
	level.rwaMapCmdFlags = flags;
	Q_strncpyz( level.rwaMapCmdWhat, what ? what : "", sizeof( level.rwaMapCmdWhat ) );
	// RWA: shown inside a quoted print command: keep it plain
	for ( p = level.rwaMapCmdWhat; *p; p++ ) {
		if ( *p == '"' || *p == '\\' || *p == '%' || (unsigned char)*p < 32 ) {
			*p = '_';
		}
	}
}

/*
==================
G_MapCommandWatchdog

RWA: called by G_RunFrame while level.restarted holds the game. A started map
change or map_restart re-runs G_InitGame, which clears level, so a frame that
still sees the pending command after RWA_MAPCMD_TIMEOUT_MS of engine time means
the engine refused it (its reason is in the server console). Then: report, undo
what the game set up for the change, and keep running. After an end-of-match exit
the players are CON_CONNECTING, so there the current map is reloaded once instead.
==================
*/
void G_MapCommandWatchdog( int engineTime ) {
	int flags;
	char what[MAX_QPATH];

	if ( !level.rwaMapCmdPending || engineTime - level.rwaMapCmdTime < RWA_MAPCMD_TIMEOUT_MS ) {
		return;
	}
	flags = level.rwaMapCmdFlags;
	Q_strncpyz( what, level.rwaMapCmdWhat, sizeof( what ) );
	level.rwaMapCmdPending = qfalse;
	level.restarted = qfalse;
	// RWA: the frozen time is not game time; do not let one frame see it as a giant step
	level.time = engineTime - FRAMETIME;

	G_Printf( "^1Map change \"%s\" was not started by the engine (refused); the server keeps running.\n", what );
	G_BroadcastServerCommand( -1, va( "print \"^1Map change to %s failed (the server refused it).^7\n\"", what ) );

	if ( flags & RWA_MAPCMD_SETPENDING ) {
		trap_Cvar_Set( "g_modePending", "" );
	}
	if ( flags & RWA_MAPCMD_LATCHGT ) {
		// RWA: setting a latched cvar to its running value drops the latched one
		trap_Cvar_Set( "g_gametype", va( "%i", g_gametype.integer ) );
	}
	if ( level.rwaExitReload ) {
		level.rwaExitReload = qfalse;
		if ( !( flags & RWA_MAPCMD_NOFALLBACK ) ) {
			G_Printf( "Reloading the current map instead.\n" );
			G_BroadcastServerCommand( -1, "print \"Reloading the current map instead.\n\"" );
			G_LoadMapEx( NULL, RWA_MAPCMD_NOFALLBACK );
			level.rwaExitReload = qtrue;	// RWA: stays set so the fallback itself is watched too
		}
	}
}


static void G_LoadMapEx( const char *map, int flags ) // RWA: flags for G_QueueMapCommand
{
	char cmd[ MAX_CVAR_VALUE_STRING ];
	char ver[ 16 ];
	int version;

	trap_Cvar_VariableStringBuffer( "version", ver, sizeof( ver ) );
	if ( !Q_strncmp( ver, "Q3 1.32 ", 8 ) || !Q_strncmp( ver, "Q3 1.32b ", 9 ) ||
		!Q_strncmp( ver, "Q3 1.32c ", 9 ) ) 
		version = 0; // buggy vanilla binaries
	else
		version = 1;

	// RWA: never put a raw unfiltered name into a queued map command
	if ( map && *map && !RWA_ValidMapName( map ) ) {
		G_Printf( "Invalid map name.\n" );
		map = NULL;
	}

	if ( !map || !*map || !G_MapExist( map ) || !Q_stricmp( map, g_mapname.string ) ) {
		if ( level.time > 12*60*60*1000 || version == 0 || level.denyMapRestart )
			BG_sprintf( cmd, "map \"%s\"\n", g_mapname.string );
		else
			Q_strcpy( cmd, "map_restart 0\n" );
	} else {
		if ( !G_MapExist( map ) ) // required map doesn't exists, reload existing
			BG_sprintf( cmd, "map \"%s\"\n", g_mapname.string );
		else
			BG_sprintf( cmd, "map \"%s\"\n", map );
	}

	// RWA: not a bare restarted flag: the engine may refuse the map (see G_QueueMapCommand)
	G_QueueMapCommand( cmd, ( map && *map ) ? map : g_mapname.string, flags );
}



void G_LoadMap( const char *map ) 
{
	G_LoadMapEx( map, 0 ); // RWA
}


/*
==================
G_NextmapTarget

RWA: walk classic nextmap / vstr d1/d2 aliases and return the map name
for "Map change to X failed". Does not issue any commands.
==================
*/
static void G_NextmapTarget( const char *val, char *out, int outSize ) {
	char cur[MAX_CVAR_VALUE_STRING];
	int depth;

	out[0] = '\0';
	if ( !val || !out || outSize < 1 ) {
		return;
	}
	Q_strncpyz( cur, val, sizeof( cur ) );

	for ( depth = 0; depth < 32; depth++ ) {
		const char *s;
		char cmd[MAX_QPATH];
		char arg[MAX_QPATH];
		char vstr_cvar[MAX_QPATH];
		int i;
		qboolean found_vstr;

		vstr_cvar[0] = '\0';
		found_vstr = qfalse;
		s = cur;
		while ( *s ) {
			while ( *s == ' ' || *s == '\t' || *s == ';' || *s == '\n' ) {
				s++;
			}
			if ( !*s ) {
				break;
			}
			i = 0;
			while ( *s && *s != ' ' && *s != '\t' && *s != ';' && *s != '\n' && i < (int)sizeof( cmd ) - 1 ) {
				cmd[i++] = *s++;
			}
			cmd[i] = '\0';
			while ( *s == ' ' || *s == '\t' ) {
				s++;
			}
			i = 0;
			if ( *s == '"' ) {
				s++;
				while ( *s && *s != '"' && i < (int)sizeof( arg ) - 1 ) {
					arg[i++] = *s++;
				}
				if ( *s == '"' ) {
					s++;
				}
			} else {
				while ( *s && *s != ' ' && *s != '\t' && *s != ';' && *s != '\n' && i < (int)sizeof( arg ) - 1 ) {
					arg[i++] = *s++;
				}
			}
			arg[i] = '\0';
			while ( *s && *s != ';' && *s != '\n' ) {
				s++;
			}

			if ( !Q_stricmp( cmd, "map_restart" ) ) {
				Q_strncpyz( out, g_mapname.string, outSize );
				return;
			}
			if ( ( !Q_stricmp( cmd, "map" ) || !Q_stricmp( cmd, "devmap" ) ) && arg[0] ) {
				Q_strncpyz( out, arg, outSize );
				return;
			}
			if ( !Q_stricmp( cmd, "vstr" ) && arg[0] ) {
				Q_strncpyz( vstr_cvar, arg, sizeof( vstr_cvar ) );
				found_vstr = qtrue;
			}
		}
		if ( !found_vstr ) {
			return;
		}
		trap_Cvar_VariableStringBuffer( vstr_cvar, cur, sizeof( cur ) );
	}
}


/*
==================
G_QueueNextmap

RWA: leftover stock "vstr nextmap" path (ExitLevel, rotate). Exec the vstr
itself so classic chains still work:

  set d1 "map q3dm1; set nextmap vstr d2"
  set nextmap "vstr d1"

Expanding the vstr in the game and re-issuing only "map X" would drop the
trailing "set nextmap vstr d2". Queuing the vstr through G_QueueMapCommand
keeps that engine behavior and still freezes only until the map command is
accepted; the watchdog reloads the current map if the engine refuses it
(not installed, or not marked for the mode). The name is resolved only
for the failure message.
==================
*/
void G_QueueNextmap( void ) {
	char val[MAX_CVAR_VALUE_STRING];
	char what[MAX_QPATH];

	trap_Cvar_VariableStringBuffer( "nextmap", val, sizeof( val ) );
	if ( !val[0] || !Q_stricmpn( val, "map_restart ", 12 ) || !Q_stricmp( val, "map_restart" ) ) {
		G_LoadMap( NULL );
		return;
	}
	G_NextmapTarget( val, what, sizeof( what ) );
	// RWA: clients may already be CON_CONNECTING (ExitLevel); reload current if refused
	level.rwaExitReload = qtrue;
	G_QueueMapCommand( "vstr nextmap\n", what[0] ? what : "nextmap", 0 );
}
