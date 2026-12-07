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

// RWA: ONE map-fits-gametype rule, shared by the engine (server/sv_ccmds.c,
// SV_ArenaAllowsGametype: generic gametype check on map / latched gt; no
// mode names) and the game module (g_mappool.c, G_ArenaSupportsMode /
// G_MapFitsMode: votes, mode apply, the end-of-match ballot). Both include
// this header so they cannot drift apart.
// It is self-contained (needs only q_shared.h) and builds with gcc and q3lcc.
// The static functions are all used by both users, so there are no unused-static warnings.
// No syscall is involved: each side finds the arena's "type" string with its own
// reader and hands it to this rule. Only this file may hold the rule: neither side
// may keep a private copy of it (a check script compares the two users).
#ifndef BG_MAPFIT_H
#define BG_MAPFIT_H

// RWA: gametype numbers used by the rule (same values as gametype_t in bg_public.h;
// the engine has no gametype_t, so they are spelled out here)
#define BG_MAPFIT_GT_TEAM		3
#define BG_MAPFIT_GT_CTF		4
#define BG_MAPFIT_GT_1FCTF		5
#define BG_MAPFIT_GT_COUNT		8

// RWA: is tok one of the space/tab separated words of an arena "type" list (case-insensitive)
static qboolean BG_MapTypeHasToken( const char *list, const char *tok ) {
	char w[32];
	int i;

	if ( !list || !tok ) {
		return qfalse;
	}
	while ( *list ) {
		while ( *list == ' ' || *list == '\t' ) {
			list++;
		}
		i = 0;
		while ( *list && *list != ' ' && *list != '\t' && i < (int)sizeof( w ) - 1 ) {
			w[i++] = *list++;
		}
		w[i] = 0;
		if ( w[0] && !Q_stricmp( w, tok ) ) {
			return qtrue;
		}
	}
	return qfalse;
}

// RWA: the arena "type" word that marks a gametype (out of range: ffa)
static const char *BG_ArenaTokenForGametype( int gt ) {
	static const char *tok[BG_MAPFIT_GT_COUNT] = {
		"ffa", "tourney", "single", "team", "ctf", "oneflag", "overload", "harvester"
	};

	if ( gt < 0 || gt >= BG_MAPFIT_GT_COUNT ) {
		return "ffa";
	}
	return tok[gt];
}

// RWA: white flag lives on TA maps (type has oneflag; mpq3tourney6 does); stock q3ctf* is two-flag only
static qboolean BG_MapHas1FCTFLayout( const char *map, const char *type ) {
	if ( BG_MapTypeHasToken( type, "oneflag" ) ) {
		return qtrue;
	}
	if ( !Q_stricmpn( map, "mpteam", 6 ) ) {
		return qtrue;
	}
	if ( !Q_stricmpn( map, "mpterra", 7 ) ) {
		return qtrue;
	}
	if ( !Q_stricmpn( map, "mpq3ctf", 7 ) ) {
		return qtrue;
	}
	return qfalse;
}

// RWA: may the engine load this map for this gametype?
// haveArena is qfalse when no arena record names the map (then anything goes, as in stock Q3);
// type is the record's "type" string (may be empty).
static qboolean BG_MapAllowsGametype( const char *map, int gt, qboolean haveArena, const char *type ) {
	if ( !haveArena ) {
		return qtrue;
	}
	// ffa/duel/sp/tdm may run on any map (incl. ctf);
	// ctf/1fctf/overload/harvester require the arena type token
	if ( gt <= BG_MAPFIT_GT_TEAM ) {
		return qtrue;
	}
	if ( !Q_stricmp( map, "test_bigbox" ) ) {
		return qfalse;	// debug map, ffa-family only
	}
	if ( !type || !type[0] ) {
		return qfalse;	// no type = not objective
	}
	if ( BG_MapTypeHasToken( type, BG_ArenaTokenForGametype( gt ) ) ) {
		return qtrue;
	}
	// 1fctf is a ctf layout; arenas often only say ctf
	if ( gt == BG_MAPFIT_GT_1FCTF ) {
		return BG_MapHas1FCTFLayout( map, type );
	}
	return qfalse;
}

#endif
