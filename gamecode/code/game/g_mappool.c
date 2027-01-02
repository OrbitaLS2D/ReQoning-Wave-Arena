/*
===========================================================================
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of ReQoning Wave Arena source code.

ReQoning Wave Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

ReQoning Wave Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with ReQoning Wave Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

// RWA: the map pool (server_mapPoolFile: QL-style "map|mode" lines), the
// rotation (server_rotation 0 = random allowed mode + fitting map, 1 = the pool in
// order), mode-vote apply, and the end-of-match map vote (g_mapVote).
// Replaces the per-mode <mode>pool.txt files and sv_mapPoolDir.
#include "g_local.h"
#include "bg_mapfit.h"	// RWA: map-fits-gametype rule shared with the engine (sv_ccmds.c)

#define RWA_POOL_MAX_LINES		1024	// RWA: map lines read from server_mapPoolFile (was 256; QL allows 1024 rows)
#define RWA_POOL_MAX_LINE		128
#define RWA_POOL_FILE_MAX		( 64 * 1024 )	// RWA: was 32 KB; room for 1024 lines
#define RWA_MAPLIST_BUF			( 64 * 1024 )	// RWA: maps/*.bsp name list
#define RWA_MAPLIST_MAX			1024			// RWA: installed maps considered for random picks
#define RWA_MAPVOTE_MAX			3
#define RWA_MAPVOTE_MS			20000	// RWA: QL-style fixed end-of-match voting window (was a 15s minimum + ready exit)
#define RWA_MAPVOTE_LOCK_MS		3000	// RWA: result shown this long after voting closes, then the map changes

// RWA: one map line of the pool. Every non-blank, non-comment line counts,
// usable or not, so "rotate <n>" and the console messages name the same
// line the admin sees in the file (n = the n-th map line, comments and
// blank lines are not counted).
typedef struct {
	char			map[MAX_QPATH];
	const bg_mode_t	*mode;		// RWA: NULL when the mode word is unknown
	qboolean		usable;
	const char		*why;		// RWA: reason the line is skipped
} rwaPoolLine_t;

static rwaPoolLine_t	rwaPool[RWA_POOL_MAX_LINES];
static int				rwaPoolLines;
static int				rwaPoolUsable;
static qboolean			rwaPoolLoaded;
static char				rwaPoolLoadedFile[MAX_QPATH];	// RWA: server_mapPoolFile at load
static char				rwaPoolLoadedModes[MAX_CVAR_VALUE_STRING];	// RWA: server_availableModes at load
static char				rwaPoolFileBuf[RWA_POOL_FILE_MAX + 1];

static char				rwaMapListBuf[RWA_MAPLIST_BUF];
static const char		*rwaMapList[RWA_MAPLIST_MAX];
static int				rwaMapListCount;
static qboolean			rwaMapListLoaded;

// RWA: vote/pool PRNG only (leave rand()/bg_lib.c and other gameplay alone).
// xorshift32, unsigned 32-bit ops, QVM-safe. Zero state is remapped so
// the generator cannot stall.
static unsigned int	rwaPoolRng;

static unsigned int RWA_PoolNext( void ) {
	unsigned int x;

	x = rwaPoolRng;
	if ( x == 0 ) {
		x = 1;
	}
	x ^= x << 13;
	x ^= x >> 17;
	x ^= x << 5;
	rwaPoolRng = x;
	return x;
}

// RWA: unbiased [0, n). Rejects the incomplete last bucket so x % n is fair.
static int RWA_PoolRand( int n ) {
	unsigned int x, un, limit;

	if ( n <= 1 ) {
		return 0;
	}
	un = (unsigned int) n;
	limit = ( ~(unsigned int)0 / un ) * un;
	do {
		x = RWA_PoolNext();
	} while ( x >= limit );
	return (int)( x % un );
}

// RWA: seed once per G_InitGame from wall-clock and engine time so ballot
// order is not a short predictable cycle.
void G_MappoolSeedRng( void ) {
	qtime_t qt;
	unsigned int s;
	int realSec;

	realSec = trap_RealTime( &qt );
	s = (unsigned int) trap_Milliseconds();
	s ^= (unsigned int) level.time * 0x9E3779B9u;
	s ^= (unsigned int) realSec * 0x85EBCA6Bu;
	s ^= ( (unsigned int) qt.tm_sec << 26 )
		^ ( (unsigned int) qt.tm_min << 20 )
		^ ( (unsigned int) qt.tm_hour << 15 )
		^ ( (unsigned int) qt.tm_mday << 10 )
		^ ( (unsigned int) qt.tm_mon << 6 )
		^ (unsigned int) qt.tm_year;
	if ( s == 0 ) {
		s = 0xA5A5A5A5u;
	}
	rwaPoolRng = s;
}

qboolean RWA_ValidMapName( const char *map ) {	// RWA: shared with votes / applymode / map load
	const char *p;

	if ( !map || !map[0] || strlen( map ) >= MAX_QPATH ) {
		return qfalse;
	}
	if ( strchr( map, '/' ) || strchr( map, '\\' ) || strchr( map, '.' )
		|| strchr( map, ';' ) || strchr( map, '%' ) ) {
		return qfalse;
	}
	for ( p = map; *p; p++ ) {
		if ( *p <= 32 ) {
			return qfalse;
		}
	}
	return qtrue;
}

// RWA: would the engine's "map <name>" load this map for this mode's
// gametype? Asks the SAME rule the engine uses (bg_mapfit.h). info is the
// game's own arena record for the map (NULL when none).
static qboolean RWA_EngineWouldLoad( const char *map, const bg_mode_t *m, const char *info ) {
	return BG_MapAllowsGametype( map, m->gametype, info != NULL,
		info ? Info_ValueForKey( info, "type" ) : "" );
}

// RWA: only the flag modes (CTF, One Flag, Instagib CTF) need the arena type
// tag. Frag modes (FFA, duel, TDM and their instagib versions) run on any
// map, including maps with no .arena record.
static qboolean RWA_ModeNeedsArenaTag( const bg_mode_t *m ) {
	return (qboolean)( m->gametype >= GT_CTF );
}

qboolean G_ArenaSupportsMode( const char *map, const bg_mode_t *m ) {
	const char *info;
	const char *type;

	if ( !map || !map[0] || !m ) {
		return qfalse;
	}
	info = G_GetArenaInfoByMap( map );
	// RWA: never accept what the engine's shared rule refuses (it would refuse the map command)
	if ( !RWA_EngineWouldLoad( map, m, info ) ) {
		return qfalse;
	}
	if ( !RWA_ModeNeedsArenaTag( m ) ) {
		return qtrue;
	}
	if ( !info ) {
		return qfalse;
	}
	type = Info_ValueForKey( info, "type" );
	if ( m->gametype == GT_1FCTF ) {
		return BG_MapHas1FCTFLayout( map, type );
	}
	return BG_MapTypeHasToken( type, BG_ArenaTokenForGametype( m->gametype ) );
}

// RWA: the one fit rule for the pool, the ballot, random picks and votes:
// a valid name, installed, and (flag modes only) the arena type tag.
qboolean G_MapFitsMode( const char *map, const bg_mode_t *m ) {
	if ( !m || !RWA_ValidMapName( map ) || !G_MapExist( map ) ) {
		return qfalse;
	}
	return G_ArenaSupportsMode( map, m );
}

// RWA: is this mode on the allowed list (available and in server_availableModes)?
static qboolean RWA_ModeAllowed( const bg_mode_t *m ) {
	if ( !m || !m->available || m->gametype == GT_SINGLE_PLAYER ) {
		return qfalse;
	}
	return BG_ModeListHas( g_serverAvailModes.string, m->name );
}

/*
==================
RWA_LoadMapList

RWA: every installed maps/*.bsp, for the random picks (server_rotation 0, the
ballot, a mode vote without a map). Loaded once per map load.
==================
*/
static void RWA_LoadMapList( void ) {
	char *p;
	int i, n, len;

	if ( rwaMapListLoaded ) {
		return;
	}
	rwaMapListLoaded = qtrue;
	rwaMapListCount = 0;
	n = trap_FS_GetFileList( "maps", ".bsp", rwaMapListBuf, sizeof( rwaMapListBuf ) );
	p = rwaMapListBuf;
	for ( i = 0; i < n && rwaMapListCount < RWA_MAPLIST_MAX; i++ ) {
		len = (int)strlen( p );
		if ( len <= 0 ) {
			break;
		}
		if ( len > 4 && !Q_stricmp( p + len - 4, ".bsp" ) ) {
			p[len - 4] = '\0';	// RWA: strip the extension in place
		}
		if ( RWA_ValidMapName( p ) ) {
			rwaMapList[rwaMapListCount++] = p;
		}
		p += len + 1;
		if ( p >= rwaMapListBuf + sizeof( rwaMapListBuf ) ) {
			break;
		}
	}
}

// RWA: is map one of the usable pool lines (any mode)?
static qboolean RWA_PoolHasMap( const char *map ) {
	int i;

	for ( i = 0; i < rwaPoolLines; i++ ) {
		if ( rwaPool[i].usable && !Q_stricmp( rwaPool[i].map, map ) ) {
			return qtrue;
		}
	}
	return qfalse;
}

static qboolean RWA_VoteHasMap( const char *map );

/*
==================
RWA_PickFolderMaps

RWA: reservoir-sample up to "need" distinct installed maps that fit mode m,
are not "except" (the map just played), not already on the ballot when
notOnBallot is set, and not in the pool when notInPool is set. Returns how
many were written to out. Bounded by RWA_MAPLIST_MAX.
==================
*/
static int RWA_PickFolderMaps( const bg_mode_t *m, const char *except, qboolean notInPool,
	qboolean notOnBallot, char out[][MAX_QPATH], int need ) {
	const char *name;
	int i, n, seen, slot;

	if ( !m || need <= 0 ) {
		return 0;
	}
	RWA_LoadMapList();
	n = 0;
	seen = 0;
	for ( i = 0; i < rwaMapListCount; i++ ) {
		name = rwaMapList[i];
		if ( except && except[0] && !Q_stricmp( name, except ) ) {
			continue;
		}
		if ( notOnBallot && RWA_VoteHasMap( name ) ) {
			continue;
		}
		// RWA: the id intro map is never an end-of-match vote choice
		if ( notOnBallot && !Q_stricmp( name, "q3dm0" ) ) {
			continue;
		}
		if ( notInPool && RWA_PoolHasMap( name ) ) {
			continue;
		}
		// RWA: listed maps are installed; only the arena rule is left to check
		if ( !G_ArenaSupportsMode( name, m ) ) {
			continue;
		}
		seen++;
		if ( n < need ) {
			Q_strncpyz( out[n], name, MAX_QPATH );
			n++;
		} else {
			slot = RWA_PoolRand( seen );	// RWA: pool PRNG, unbiased
			if ( slot < need ) {
				Q_strncpyz( out[slot], name, MAX_QPATH );
			}
		}
	}
	return n;
}

// RWA: one random installed map that fits m, not "except"; NULL if none
static const char *RWA_RandomFolderMap( const bg_mode_t *m, const char *except ) {
	static char pick[1][MAX_QPATH];

	if ( RWA_PickFolderMaps( m, except, qfalse, qfalse, pick, 1 ) <= 0 ) {
		return NULL;
	}
	return pick[0];
}

/*
==================
G_MappoolReload

RWA: read server_mapPoolFile. A line is "map|mode" (QL style), "#" or "//"
starts a comment. A line is skipped (kept in the numbering) if it has no
"|", the map name fails RWA_ValidMapName, the mode is unknown, unavailable
or not in server_availableModes, the map is not installed, or it does not fit
the mode. Skipped lines are always printed; silent only drops the full list.
==================
*/
void G_MappoolReload( qboolean silent ) {
	char path[MAX_QPATH];
	char line[RWA_POOL_MAX_LINE];
	char modeName[32];
	fileHandle_t fh;
	int len, pos, n, i;
	char *bar;
	rwaPoolLine_t *pl;

	rwaPoolLines = 0;
	rwaPoolUsable = 0;
	rwaPoolLoaded = qtrue;
	Q_strncpyz( rwaPoolLoadedFile, server_mapPoolFile.string, sizeof( rwaPoolLoadedFile ) );	// RWA
	Q_strncpyz( rwaPoolLoadedModes, g_serverAvailModes.string, sizeof( rwaPoolLoadedModes ) );	// RWA
	rwaMapListLoaded = qfalse;	// RWA: re-list maps too (new paks after a restart)

	Q_strncpyz( path, server_mapPoolFile.string, sizeof( path ) );
	if ( !path[0] || strstr( path, ".." ) || path[0] == '/' || path[0] == '\\' ) {
		if ( path[0] ) {
			G_Printf( S_COLOR_YELLOW "server_mapPoolFile \"%s\" is not a valid game path.\n", path );
		}
		return;
	}
	len = trap_FS_FOpenFile( path, &fh, FS_READ );
	if ( len < 0 || fh == FS_INVALID_HANDLE ) {
		if ( !silent ) {
			G_Printf( "Map pool %s: not found.\n", path );
		}
		return;
	}
	if ( len > RWA_POOL_FILE_MAX ) {
		G_Printf( S_COLOR_YELLOW "Map pool %s is larger than %i bytes; the rest is ignored.\n", path, RWA_POOL_FILE_MAX );
		len = RWA_POOL_FILE_MAX;
	}
	trap_FS_Read( rwaPoolFileBuf, len, fh );
	trap_FS_FCloseFile( fh );
	rwaPoolFileBuf[len] = '\0';

	pos = 0;
	while ( pos < len && rwaPoolLines < RWA_POOL_MAX_LINES ) {
		n = 0;
		while ( pos < len && rwaPoolFileBuf[pos] != '\n' && rwaPoolFileBuf[pos] != '\r' ) {
			if ( n < (int)sizeof( line ) - 1 ) {
				line[n++] = rwaPoolFileBuf[pos];
			}
			pos++;
		}
		line[n] = '\0';
		while ( pos < len && ( rwaPoolFileBuf[pos] == '\n' || rwaPoolFileBuf[pos] == '\r' ) ) {
			pos++;
		}
		// RWA: comments, then trim
		for ( i = 0; line[i]; i++ ) {
			if ( line[i] == '#' || ( line[i] == '/' && line[i + 1] == '/' ) ) {
				line[i] = '\0';
				break;
			}
		}
		i = 0;
		while ( line[i] == ' ' || line[i] == '\t' ) {
			i++;
		}
		if ( i > 0 ) {
			memmove( line, line + i, strlen( line + i ) + 1 );
		}
		n = (int)strlen( line );
		while ( n > 0 && ( line[n - 1] == ' ' || line[n - 1] == '\t' ) ) {
			line[--n] = '\0';
		}
		if ( !line[0] ) {
			continue;
		}

		pl = &rwaPool[rwaPoolLines++];
		memset( pl, 0, sizeof( *pl ) );
		modeName[0] = '\0';
		bar = strchr( line, '|' );
		if ( bar ) {
			*bar = '\0';
			Q_strncpyz( modeName, bar + 1, sizeof( modeName ) );
			n = (int)strlen( line );
			while ( n > 0 && ( line[n - 1] == ' ' || line[n - 1] == '\t' ) ) {
				line[--n] = '\0';
			}
			i = 0;
			while ( modeName[i] == ' ' || modeName[i] == '\t' ) {
				i++;
			}
			if ( i > 0 ) {
				memmove( modeName, modeName + i, strlen( modeName + i ) + 1 );
			}
		}
		Q_strncpyz( pl->map, line, sizeof( pl->map ) );
		pl->mode = BG_ModeForName( modeName );
		if ( !bar || !line[0] || !modeName[0] ) {
			pl->why = "not a map|mode line";
		} else if ( !RWA_ValidMapName( line ) ) {
			pl->why = "invalid map name";
		} else if ( !pl->mode ) {
			pl->why = "unknown mode";
		} else if ( !pl->mode->available ) {
			pl->why = "mode not available yet";
		} else if ( !RWA_ModeAllowed( pl->mode ) ) {
			pl->why = "mode not in server_availableModes";
		} else if ( !G_MapExist( line ) ) {
			pl->why = "map not installed";
		} else if ( !G_MapFitsMode( line, pl->mode ) ) {
			pl->why = "map does not fit the mode";
		} else {
			pl->usable = qtrue;
			rwaPoolUsable++;
		}
		if ( !pl->usable ) {
			G_Printf( "Map pool %s line %i (%s|%s) skipped: %s.\n", path, rwaPoolLines,
				pl->map, modeName, pl->why );
		}
	}

	G_Printf( "Map pool %s: %i map line%s, %i usable.\n", path, rwaPoolLines,
		rwaPoolLines == 1 ? "" : "s", rwaPoolUsable );
	if ( silent ) {
		return;
	}
	for ( i = 0; i < rwaPoolLines; i++ ) {
		G_Printf( "  %3i  %-20s %-6s %s\n", i + 1, rwaPool[i].map,
			rwaPool[i].mode ? rwaPool[i].mode->name : "?",
			rwaPool[i].usable ? "" : rwaPool[i].why );
	}
}

static void RWA_PoolEnsureLoaded( void ) {
	// RWA: pick up cvars set in the same command batch (e.g. "server_rotation 1; rotate")
	trap_Cvar_Update( &g_serverRotation );
	trap_Cvar_Update( &server_mapPoolFile );
	trap_Cvar_Update( &g_serverAvailModes );
	trap_Cvar_Update( &g_mapVote );
	// RWA: also reload when the admin changed server_mapPoolFile or server_availableModes
	if ( !rwaPoolLoaded || Q_stricmp( rwaPoolLoadedFile, server_mapPoolFile.string )
		|| Q_stricmp( rwaPoolLoadedModes, g_serverAvailModes.string ) ) {
		G_MappoolReload( qtrue );
	}
}

// RWA: 1-based pool line to play next (sessionMapIndex survives map changes)
static int RWA_PoolPointer( void ) {
	int i;

	i = trap_Cvar_VariableIntegerValue( SV_ROTATION );
	if ( i < 1 || i > rwaPoolLines ) {
		i = 1;
	}
	return i;
}

// RWA: the pool map on "line" was played: continue after it next time
static void RWA_PoolPlayed( int line ) {
	int next;

	next = line + 1;
	if ( next > rwaPoolLines ) {
		next = 1;
	}
	trap_Cvar_Set( SV_ROTATION, va( "%i", next ) );
}

/*
==================
RWA_PoolNextUsable

RWA: first usable line at or after "from" (1-based, wraps once). gt >= 0
keeps only lines whose mode has that gametype. skipMap skips that map (in
any mode when skipMode is NULL, else only in skipMode). 0 = none.
==================
*/
static int RWA_PoolNextUsable( int from, int gt, const char *skipMap, const bg_mode_t *skipMode ) {
	int k, i;
	rwaPoolLine_t *pl;

	if ( rwaPoolLines <= 0 ) {
		return 0;
	}
	if ( from < 1 || from > rwaPoolLines ) {
		from = 1;
	}
	for ( k = 0; k < rwaPoolLines; k++ ) {
		i = ( from - 1 + k ) % rwaPoolLines;
		pl = &rwaPool[i];
		if ( !pl->usable ) {
			continue;
		}
		if ( gt >= 0 && pl->mode->gametype != gt ) {
			continue;
		}
		if ( skipMap && skipMap[0] && !Q_stricmp( pl->map, skipMap )
			&& ( !skipMode || pl->mode == skipMode ) ) {
			continue;
		}
		return i + 1;
	}
	return 0;
}

static const bg_mode_t *RWA_RunningMode( void ) {
	const bg_mode_t *m;

	m = BG_ModeForName( G_CurrentModeName() );
	if ( m ) {
		return m;
	}
	return BG_DefaultModeForGametype( g_gametype.integer );
}

void G_ApplyModeNow( const bg_mode_t *m, const char *map ) {
	const char *cur;
	const char *next;

	if ( !m || !m->available ) {
		return;
	}
	trap_Cvar_Set( "g_modePending", m->name );
	cur = g_mapname.string;

	if ( map && map[0] ) {
		if ( !RWA_ValidMapName( map ) ) {
			G_Printf( "Invalid map name.\n" );
			trap_Cvar_Set( "g_modePending", "" );
			return;
		}
		if ( !G_MapFitsMode( map, m ) ) {
			G_Printf( "Map %s does not fit mode %s.\n", map, m->name );
			trap_Cvar_Set( "g_modePending", "" );
			return;
		}
		// RWA: the engine does not resolve mode names. Latch g_gametype,
		// then a plain map command so the engine's generic arena check
		// runs; G_QueueMapCommand resumes if it refuses.
		trap_Cvar_Set( "g_gametype", va( "%i", m->gametype ) );
		G_QueueMapCommand( va( "map %s\n", map ), map,
			RWA_MAPCMD_SETPENDING | RWA_MAPCMD_LATCHGT );
		return;
	}

	// RWA: no map named. Restart here if the map fits the new mode,
	// otherwise load a random installed map that fits it.
	if ( cur[0] && G_ArenaSupportsMode( cur, m ) ) {
		// RWA: one queued unit: g_gametype latches, map_restart re-runs "map" for the new gametype
		G_QueueMapCommand( va( "g_gametype %i\nmap_restart 0\n", m->gametype ), cur,
			RWA_MAPCMD_SETPENDING | RWA_MAPCMD_LATCHGT );
		return;
	}
	next = RWA_RandomFolderMap( m, cur );	// RWA: any installed map that fits (no per-mode pools any more)
	if ( next && G_MapExist( next ) ) {
		trap_Cvar_Set( "g_gametype", va( "%i", m->gametype ) );
		G_QueueMapCommand( va( "map %s\n", next ), next,
			RWA_MAPCMD_SETPENDING | RWA_MAPCMD_LATCHGT );
		return;
	}
	trap_Cvar_Set( "g_modePending", "" );
	G_BroadcastServerCommand( -1, va( "print \"Mode %s has no installed map that fits it.\\n\"", m->title ) );	// RWA: no per-mode pools any more
}

static void RWA_StripArenaTitle( char *s ) {
	char *p, *d;

	if ( !s ) {
		return;
	}
	// RWA: longname can carry Q3 colour codes; keep them for the menu
	p = s;
	while ( *p == ' ' || *p == '"' ) {
		p++;
	}
	if ( p != s ) {
		memmove( s, p, strlen( p ) + 1 );
	}
	d = s + strlen( s );
	while ( d > s && ( d[-1] == ' ' || d[-1] == '"' ) ) {
		*--d = 0;
	}
}

// RWA: server_rotation is 0/1. Anything else (an old rotation file name) is
// treated as 0 with a warning once per map load.
static int RWA_RotationMode( void ) {
	static int warned = -1;

	if ( !Q_stricmp( g_serverRotation.string, "1" ) ) {
		return 1;
	}
	if ( g_serverRotation.string[0] && Q_stricmp( g_serverRotation.string, "0" ) && warned != level.startTime ) {
		warned = level.startTime;
		G_Printf( S_COLOR_YELLOW "server_rotation is 0 or 1 now (it was a rotation file name); \"%s\" acts as 0.\n",
			g_serverRotation.string );
	}
	return 0;
}

/*
==================
RWA_LoadTarget

RWA: load map in mode m. A different mode goes through G_ApplyModeNow
(latches g_gametype, sets g_modePending); the same mode through G_LoadMap.
Both queue the map through G_QueueMapCommand, so a refused change is
caught by the watchdog. keepIfCurrent: when the target is the running map
and mode, nothing is reloaded (first map after a dedicated autostart).
==================
*/
static void RWA_LoadTarget( const char *map, const bg_mode_t *m, qboolean keepIfCurrent ) {
	const bg_mode_t *running;

	running = RWA_RunningMode();
	if ( keepIfCurrent && m == running && !Q_stricmp( map, g_mapname.string ) ) {
		G_Printf( "Rotation: already on %s (%s).\n", map, m ? m->name : "?" );
		return;
	}
	if ( m && m != running ) {
		G_ApplyModeNow( m, map );
		return;
	}
	G_LoadMap( map );
}

// RWA: play pool line "line" now and continue after it next time
static void RWA_PlayPoolLine( int line, qboolean keepIfCurrent ) {
	rwaPoolLine_t *pl;

	pl = &rwaPool[line - 1];
	RWA_PoolPlayed( line );
	G_Printf( "Rotation: pool line %i: %s (%s)\n", line, pl->map, pl->mode->name );
	RWA_LoadTarget( pl->map, pl->mode, keepIfCurrent );
}

/*
==================
RWA_RandomModeAndMap

RWA: server_rotation 0: a random mode from the allowed list and a random
installed map that fits it (not the map just played). Modes with no
fitting map are skipped. qfalse if nothing fits.
==================
*/
static qboolean RWA_RandomModeAndMap( qboolean keepIfCurrent ) {
	const bg_mode_t *modes[RWA_MODE_TABLE_ROWS];
	const bg_mode_t *tmp;
	const char *map;
	int i, j, n;

	n = 0;
	for ( i = 0; i < bg_numModes && n < RWA_MODE_TABLE_ROWS; i++ ) {
		if ( RWA_ModeAllowed( &bg_modeTable[i] ) ) {
			modes[n++] = &bg_modeTable[i];
		}
	}
	for ( i = 0; i < n; i++ ) {
		j = i + RWA_PoolRand( n - i );	// RWA: pool PRNG, unbiased
		tmp = modes[i];
		modes[i] = modes[j];
		modes[j] = tmp;
	}
	for ( i = 0; i < n; i++ ) {
		map = RWA_RandomFolderMap( modes[i], g_mapname.string );
		if ( !map ) {
			continue;
		}
		G_Printf( "Rotation: random %s on %s\n", modes[i]->name, map );
		RWA_LoadTarget( map, modes[i], keepIfCurrent );
		return qtrue;
	}
	G_Printf( S_COLOR_YELLOW "Rotation: no allowed mode has another installed map that fits it.\n" );
	return qfalse;
}

/*
==================
G_RotationAdvance

RWA: the next map when no end-of-match vote decided it (ExitLevel, rotate,
the first map after a dedicated autostart). server_rotation 1: the next usable
pool line after the last pool map played (detours do not move it). An
empty, missing or unusable pool warns and acts as 0. server_rotation 0: a
classic nextmap chain wins if the admin set one, else a random allowed
mode and fitting map. qfalse = nothing was queued (the caller falls back
to G_QueueNextmap).
==================
*/
qboolean G_RotationAdvance( qboolean keepIfCurrent ) {
	int line;

	if ( g_gametype.integer == GT_SINGLE_PLAYER ) {
		return qfalse;
	}
	RWA_PoolEnsureLoaded();
	if ( RWA_RotationMode() == 1 ) {
		if ( rwaPoolUsable > 0 ) {
			line = RWA_PoolNextUsable( RWA_PoolPointer(), -1,
				keepIfCurrent ? NULL : g_mapname.string, RWA_RunningMode() );
			if ( !line ) {
				line = RWA_PoolNextUsable( RWA_PoolPointer(), -1, NULL, NULL );	// RWA: only the current map is usable
			}
			if ( line ) {
				RWA_PlayPoolLine( line, keepIfCurrent );
				return qtrue;
			}
		}
		G_Printf( S_COLOR_YELLOW "server_rotation 1: map pool %s has no usable lines; acting as server_rotation 0.\n",
			server_mapPoolFile.string );
	}
	{
		char nm[MAX_CVAR_VALUE_STRING];

		trap_Cvar_VariableStringBuffer( "nextmap", nm, sizeof( nm ) );
		// RWA: the engine sets nextmap "map_restart 0" on every map load; only
		// a value the admin set is a classic nextmap / vstr chain (G_QueueNextmap)
		if ( nm[0] && Q_stricmp( nm, "map_restart 0" ) && Q_stricmp( nm, "map_restart" ) ) {
			return qfalse;
		}
	}
	return RWA_RandomModeAndMap( keepIfCurrent );
}

/*
==================
G_RotationPoolActive

RWA: qtrue when server_rotation is 1 and server_mapPoolFile has at least one usable
line. callvote nextmap is offered only then.
==================
*/
qboolean G_RotationPoolActive( void ) {
	RWA_PoolEnsureLoaded();
	return ( RWA_RotationMode() == 1 && rwaPoolUsable > 0 ) ? qtrue : qfalse;
}


/*
==================
G_RotationRotate

RWA: the server / rcon command "rotate [line]". With a line number, play
that pool line (or the next usable one after it) whatever server_rotation is;
without one, the same pick as at match end. A passed callvote nextmap
runs this (nextmap itself is a cvar, not a command).
==================
*/
qboolean G_RotationRotate( int line ) {
	int use;

	if ( line <= 0 ) {
		return G_RotationAdvance( qfalse );
	}
	RWA_PoolEnsureLoaded();
	if ( line > rwaPoolLines ) {
		G_Printf( "The map pool has %i map line%s.\n", rwaPoolLines, rwaPoolLines == 1 ? "" : "s" );
		return qtrue;	// RWA: handled; nothing to load
	}
	use = RWA_PoolNextUsable( line, -1, NULL, NULL );
	if ( !use ) {
		G_Printf( "The map pool has no usable lines.\n" );
		return qtrue;
	}
	if ( use != line ) {
		G_Printf( "Pool line %i is skipped (%s); using line %i.\n", line, rwaPool[line - 1].why, use );
	}
	RWA_PlayPoolLine( use, qfalse );
	return qtrue;
}

// RWA: QL-style fixed timing: voting is open for 20s from the intermission
// start, then the result shows for 3s before the map changes. Readying up
// does not shorten it.
static int RWA_MapVoteCloseTime( void ) {
	return level.intermissiontime + RWA_MAPVOTE_MS;
}

static int RWA_MapVoteExitTime( void ) {
	return level.intermissiontime + RWA_MAPVOTE_MS + RWA_MAPVOTE_LOCK_MS;
}

// RWA: display title of ballot slot (0-based): arena longname, else map name,
// plus " (mode)" when the slot plays in another mode than the running one
static void RWA_MapVoteSlotTitle( int slot, char *title, int titleSize ) {
	const char *info;
	const char *longname;
	const bg_mode_t *sm;

	title[0] = 0;
	info = G_GetArenaInfoByMap( level.mapVoteNames[slot] );
	longname = info ? Info_ValueForKey( info, "longname" ) : "";
	if ( longname && longname[0] ) {
		Q_strncpyz( title, longname, titleSize );
		RWA_StripArenaTitle( title );
	}
	if ( !title[0] ) {
		Q_strncpyz( title, level.mapVoteNames[slot], titleSize );
	}
	sm = ( level.mapVoteModes[slot] >= 0 && level.mapVoteModes[slot] < bg_numModes )
		? &bg_modeTable[level.mapVoteModes[slot]] : NULL;
	if ( sm && sm != RWA_RunningMode() ) {
		Q_strcat( title, titleSize, va( " (%s)", sm->name ) );
	}
}

static void RWA_MapVoteSetCS( void ) {
	char maps[MAX_STRING_CHARS];
	char tally[MAX_STRING_CHARS];
	char title[MAX_QPATH];
	const char *info;
	const char *longname;
	const bg_mode_t *running;
	const bg_mode_t *sm;
	int i, n, endTime;

	maps[0] = 0;
	tally[0] = 0;
	n = level.mapVoteCount;
	running = RWA_RunningMode();
	for ( i = 0; i < n; i++ ) {
		Info_SetValueForKey( maps, va( "map_%i", i ), level.mapVoteNames[i] );
		title[0] = 0;
		info = G_GetArenaInfoByMap( level.mapVoteNames[i] );
		longname = info ? Info_ValueForKey( info, "longname" ) : "";
		if ( longname && longname[0] ) {
			Q_strncpyz( title, longname, sizeof( title ) );
			RWA_StripArenaTitle( title );
		}
		if ( !title[0] ) {
			Q_strncpyz( title, level.mapVoteNames[i], sizeof( title ) );
		}
		// RWA: a pool slot may switch the mode; say so on the card
		sm = ( level.mapVoteModes[i] >= 0 && level.mapVoteModes[i] < bg_numModes )
			? &bg_modeTable[level.mapVoteModes[i]] : NULL;
		if ( sm && sm != running ) {
			Q_strcat( title, sizeof( title ), va( " (%s)", sm->name ) );
		}
		Info_SetValueForKey( maps, va( "title_%i", i ), title );
		if ( sm ) {
			Info_SetValueForKey( maps, va( "mode_%i", i ), sm->name );	// RWA: mode the slot plays in
		}
		Info_SetValueForKey( tally, va( "%i", i ), va( "%i", level.mapVoteTally[i] ) );
	}
	// RWA: "end" is when voting closes (20s after intermission start); "lock"
	// is 1 once voting closed, while the result shows before the map changes.
	// The client counts down to "end", so it reaches 0 exactly when voting closes.
	endTime = 0;
	if ( level.mapVoteActive ) {
		endTime = RWA_MapVoteCloseTime();
		if ( level.time >= endTime ) {
			Info_SetValueForKey( maps, "lock", "1" );	// RWA
			endTime = RWA_MapVoteExitTime();
		}
	}
	if ( endTime ) {
		int left;
		Info_SetValueForKey( maps, "end", va( "%i", endTime ) );
		left = ( endTime - level.time + 999 ) / 1000;
		if ( left < 0 ) {
			left = 0;
		}
		Info_SetValueForKey( tally, "left", va( "%i", left ) );
	}
	trap_SetConfigstring( CS_MAPVOTE, maps );
	trap_SetConfigstring( CS_MAPVOTE_TALLY, tally );
}

void G_MapVoteSetCS( void ) {
	RWA_MapVoteSetCS();
}

// RWA: refresh the "left" countdown in the tally configstring once a second
void G_MapVotePulse( void ) {
	static int lastLeft = -1;
	int left, endTime;

	if ( !level.mapVoteActive ) {
		lastLeft = -1;
		return;
	}
	// RWA: count down to the voting close, then to the map change during the lock
	endTime = RWA_MapVoteCloseTime();
	if ( level.time >= endTime ) {
		endTime = RWA_MapVoteExitTime();
	}
	left = ( endTime - level.time + 999 ) / 1000;
	if ( left < 0 ) {
		left = 0;
	}
	if ( left == lastLeft ) {
		return;
	}
	lastLeft = left;
	RWA_MapVoteSetCS();
}

// RWA: strict "never the map just completed" compare
static qboolean RWA_IsCurrentMap( const char *map, const char *cur ) {
	if ( !map || !map[0] || !cur || !cur[0] ) {
		return qfalse;
	}
	return (qboolean)( !Q_stricmp( map, cur ) );
}

static qboolean RWA_VoteHasMap( const char *map ) {
	int i;

	if ( !map || !map[0] ) {
		return qfalse;
	}
	for ( i = 0; i < level.mapVoteCount; i++ ) {
		if ( !Q_stricmp( level.mapVoteNames[i], map ) ) {
			return qtrue;
		}
	}
	return qfalse;
}

// RWA: add a ballot slot: map, the mode it plays in, its pool line (0 = not a pool line)
static void RWA_AddVoteMap( const char *map, const bg_mode_t *m, int poolLine ) {
	if ( !map || !map[0] || !m || level.mapVoteCount >= RWA_MAPVOTE_MAX ) {
		return;
	}
	if ( RWA_VoteHasMap( map ) ) {
		return;
	}
	if ( !Q_stricmp( map, "q3dm0" ) ) {
		return;	// RWA: never on the end-of-match ballot (pool lines included)
	}
	Q_strncpyz( level.mapVoteNames[level.mapVoteCount], map, MAX_QPATH );
	level.mapVoteModes[level.mapVoteCount] = (int)( m - bg_modeTable );
	level.mapVoteLines[level.mapVoteCount] = poolLine;
	level.mapVoteCount++;
}

/*
==================
RWA_PoolBallot

RWA: QL-style pool-only ballot. Candidates are the usable lines of
server_mapPoolFile, never the map just played and never q3dm0, one slot per
map name. If more than 3 candidates remain, 3 distinct ones are picked at
random; otherwise all of them are used. The chosen lines are put on the
ballot in pool file order, so slot 0 is the earliest pool line offered.
Only when no other usable line exists and the current map is in the pool is
the current map offered. Nothing is ever taken from outside the pool.
==================
*/
static void RWA_PoolBallot( const char *cur ) {
	int lines[RWA_POOL_MAX_LINES];
	int n, i, j, k, tmp, pass;
	qboolean dup;

	for ( pass = 0; pass < 2; pass++ ) {
		n = 0;
		for ( i = 0; i < rwaPoolLines; i++ ) {
			if ( !rwaPool[i].usable ) {
				continue;
			}
			if ( !Q_stricmp( rwaPool[i].map, "q3dm0" ) ) {
				continue;	// RWA: never on the end-of-match ballot
			}
			if ( pass == 0 && RWA_IsCurrentMap( rwaPool[i].map, cur ) ) {
				continue;
			}
			dup = qfalse;
			for ( k = 0; k < n; k++ ) {
				if ( !Q_stricmp( rwaPool[lines[k] - 1].map, rwaPool[i].map ) ) {
					dup = qtrue;
					break;
				}
			}
			if ( !dup ) {
				lines[n++] = i + 1;
			}
		}
		if ( n > 0 ) {
			break;	// RWA: pass 1 only when the pool holds nothing but the current map
		}
	}
	if ( n > RWA_MAPVOTE_MAX ) {
		// RWA: partial shuffle, then keep 3 and restore pool order
		for ( i = 0; i < RWA_MAPVOTE_MAX; i++ ) {
			j = i + RWA_PoolRand( n - i );	// RWA: pool PRNG, unbiased
			tmp = lines[i];
			lines[i] = lines[j];
			lines[j] = tmp;
		}
		n = RWA_MAPVOTE_MAX;
		for ( i = 1; i < n; i++ ) {
			tmp = lines[i];
			j = i - 1;
			while ( j >= 0 && lines[j] > tmp ) {
				lines[j + 1] = lines[j];
				j--;
			}
			lines[j + 1] = tmp;
		}
	}
	for ( i = 0; i < n && level.mapVoteCount < RWA_MAPVOTE_MAX; i++ ) {
		RWA_AddVoteMap( rwaPool[lines[i] - 1].map, rwaPool[lines[i] - 1].mode, lines[i] );
	}
}

/*
==================
G_StartMapVote

RWA: end-of-match ballot (g_mapVote 1), QL style: up to 3 choices picked
only from the usable lines of server_mapPoolFile (RWA_PoolBallot), whatever
server_rotation is. Never the map just played unless the pool holds nothing
else, and never a random map from outside the pool.
Fewer candidates give a shorter ballot; no usable pool skips the vote and
the normal map exit (rotation / nextmap) runs.
==================
*/
void G_StartMapVote( void ) {
	const char *cur;
	int i;

	memset( level.mapVoteNames, 0, sizeof( level.mapVoteNames ) );
	memset( level.mapVoteTally, 0, sizeof( level.mapVoteTally ) );
	memset( level.mapVoteChoice, 0, sizeof( level.mapVoteChoice ) );
	for ( i = 0; i < RWA_MAPVOTE_MAX; i++ ) {
		level.mapVoteModes[i] = -1;
		level.mapVoteLines[i] = 0;
	}
	level.mapVoteCount = 0;
	level.mapVoteActive = qfalse;

	trap_Cvar_Update( &g_mapVote );	// RWA: same-batch changes
	if ( !g_mapVote.integer || g_gametype.integer == GT_SINGLE_PLAYER ) {
		RWA_MapVoteSetCS();
		return;
	}
	RWA_PoolEnsureLoaded();
	cur = g_mapname.string;

	// RWA: every mode votes only among the loaded pool's usable lines
	RWA_PoolBallot( cur );

	if ( level.mapVoteCount <= 0 ) {
		RWA_MapVoteSetCS();
		return;
	}
	level.mapVoteActive = qtrue;
	RWA_MapVoteSetCS();
	G_Printf( "Map vote options:" );
	for ( i = 0; i < level.mapVoteCount; i++ ) {
		G_Printf( " %i=%s(%s%s)", i + 1, level.mapVoteNames[i],
			bg_modeTable[level.mapVoteModes[i]].name,
			level.mapVoteLines[i] ? va( ",pool line %i", level.mapVoteLines[i] ) : "" );
	}
	G_Printf( "\n" );
	G_BroadcastServerCommand( -1,
		va( "print \"Next-map vote: type /vote 1-%i to pick a map.\n\"",
			level.mapVoteCount ) );
	// RWA: bots never vote
}

// RWA: level.time at which the intermission ends while a map vote runs
// (20s voting + 3s result lock), or 0 when no vote is running
int G_MapVoteExitTime( void ) {
	if ( !level.mapVoteActive ) {
		return 0;
	}
	return RWA_MapVoteExitTime();
}

// RWA: winning ballot slot (0-based), -1 = no vote
static int RWA_MapVoteWinnerSlot( void ) {
	int i, best, nbest, ties[RWA_MAPVOTE_MAX];

	if ( !level.mapVoteActive || level.mapVoteCount <= 0 ) {
		return -1;
	}
	best = -1;
	nbest = 0;
	for ( i = 0; i < level.mapVoteCount; i++ ) {
		if ( best < 0 || level.mapVoteTally[i] > best ) {
			best = level.mapVoteTally[i];
			nbest = 0;
			ties[nbest++] = i;
		} else if ( level.mapVoteTally[i] == best ) {
			ties[nbest++] = i;
		}
	}
	// RWA: nobody voted: the first map on the ballot (slot 0) is played
	if ( best <= 0 ) {
		return 0;
	}
	if ( nbest <= 1 ) {
		return ties[0];
	}
	// RWA: a tie between leaders is broken at random among the tied maps
	return ties[RWA_PoolRand( nbest )];	// RWA: pool PRNG, unbiased
}

/*
==================
G_MapVoteFinish

RWA: ExitLevel: load the vote winner in its slot's mode. Every slot is a
pool line, so the pool pointer moves past the winning line. qfalse
when no vote ran.
==================
*/
qboolean G_MapVoteFinish( void ) {
	int slot, i;
	const bg_mode_t *m;

	slot = RWA_MapVoteWinnerSlot();
	level.mapVoteActive = qfalse;
	if ( slot < 0 || !level.mapVoteNames[slot][0] ) {
		return qfalse;
	}
	m = ( level.mapVoteModes[slot] >= 0 && level.mapVoteModes[slot] < bg_numModes )
		? &bg_modeTable[level.mapVoteModes[slot]] : RWA_RunningMode();
	G_Printf( "Map vote winner: %s (%s)  (tally", level.mapVoteNames[slot], m ? m->name : "?" );
	for ( i = 0; i < level.mapVoteCount; i++ ) {
		G_Printf( " %s=%i", level.mapVoteNames[i], level.mapVoteTally[i] );
	}
	G_Printf( ")\n" );
	if ( level.mapVoteLines[slot] > 0 ) {
		RWA_PoolPlayed( level.mapVoteLines[slot] );
	}
	RWA_LoadTarget( level.mapVoteNames[slot], m, qfalse );
	return qtrue;
}

qboolean G_CastMapVote( gentity_t *ent, int choice ) {
	int old;
	int num;
	char title[MAX_QPATH];

	if ( !ent || !ent->client || !level.mapVoteActive ) {
		return qfalse;
	}
	if ( choice < 1 || choice > level.mapVoteCount ) {
		return qfalse;
	}
	// RWA: bots never vote
	if ( ent->r.svFlags & SVF_BOT ) {
		return qtrue;
	}
	// RWA: spectators may vote at the end of the match (like QL), whatever g_allowSpecVote is
	num = ent - g_entities;
	if ( num < 0 || num >= MAX_CLIENTS ) {
		return qfalse;
	}
	if ( level.time >= RWA_MapVoteCloseTime() ) {
		trap_SendServerCommand( num, "print \"Voting is closed.\n\"" );
		return qtrue;
	}
	old = level.mapVoteChoice[num];
	if ( old == choice ) {
		// RWA: same slot again: nothing changes, no repeat broadcast
		trap_SendServerCommand( num, va( "mvp %i", choice ) );
		return qtrue;
	}
	if ( old >= 1 && old <= level.mapVoteCount ) {
		if ( level.mapVoteTally[old - 1] > 0 ) {
			level.mapVoteTally[old - 1]--;
		}
	}
	level.mapVoteChoice[num] = choice;
	level.mapVoteTally[choice - 1]++;
	RWA_MapVoteSetCS();
	G_Printf( "Map vote: %s voted for %i (%s) tally %i\n",
		ent->client->pers.netname, choice, level.mapVoteNames[choice - 1],
		level.mapVoteTally[choice - 1] );
	// RWA: tell this client which slot they picked so the card can highlight
	trap_SendServerCommand( num, va( "mvp %i", choice ) );
	// RWA: QL-style broadcast of who voted for which map
	RWA_MapVoteSlotTitle( choice - 1, title, sizeof( title ) );
	trap_SendServerCommand( -1, va( "print \"%s voted for %s.\n\"",
		ent->client->pers.netname, title ) );
	// RWA: QL marks you ready when you pick a map (official Pak 13 notes)
	ent->client->readyToExit = qtrue;
	return qtrue;
}

void G_MappoolPrintToClient( int clientNum ) {	// RWA: !mappool
	int i, shown = 0;
	if ( !rwaPoolLoaded ) {
		G_MappoolReload( qtrue );
	}
	if ( rwaPoolLines <= 0 ) {
		trap_SendServerCommand( clientNum, "print \"Map pool is empty.\n\"" );
		return;
	}
	trap_SendServerCommand( clientNum, va( "print \"^5Map pool (%s): %d usable / %d lines\n\"", rwaPoolLoadedFile, rwaPoolUsable, rwaPoolLines ) );
	for ( i = 0; i < rwaPoolLines && shown < 40; i++ ) {
		if ( !rwaPool[i].usable ) continue;
		trap_SendServerCommand( clientNum, va( "print \"  %2d. %s | %s\n\"", i + 1, rwaPool[i].map, rwaPool[i].mode ? rwaPool[i].mode->name : "?" ) );
		shown++;
	}
	if ( rwaPoolUsable > shown ) {
		trap_SendServerCommand( clientNum, va( "print \"  ... and %d more entries.\n\"", rwaPoolUsable - shown ) );
	}
}

void Svcmd_MappoolReload_f( void ) {
	G_MappoolReload( qfalse );	// RWA: reads server_mapPoolFile and lists every line
}

void Svcmd_ApplyMode_f( void ) {
	char name[32];
	char map[MAX_QPATH];
	const bg_mode_t *m;

	if ( trap_Argc() < 2 ) {
		G_Printf( "Usage: applymode <name> [map]\n" );
		return;
	}
	trap_Argv( 1, name, sizeof( name ) );
	m = BG_ModeForName( name );
	if ( !m ) {
		G_Printf( "Unknown mode: %s\n", name );
		// RWA: the engine may have stored the word in g_modePending first
		trap_Cvar_Set( "g_modePending", "" );
		return;
	}
	if ( !m->available ) {
		G_Printf( "Mode %s is not available yet.\n", m->name );
		trap_Cvar_Set( "g_modePending", "" );
		return;
	}
	map[0] = 0;
	if ( trap_Argc() >= 3 ) {
		trap_Argv( 2, map, sizeof( map ) );
		// RWA: same name filter as pools / callvote map (not a pool-membership check)
		if ( !RWA_ValidMapName( map ) ) {
			G_Printf( "Invalid map name.\n" );
			trap_Cvar_Set( "g_modePending", "" );
			return;
		}
	}
	G_ApplyModeNow( m, map[0] ? map : NULL );
}
