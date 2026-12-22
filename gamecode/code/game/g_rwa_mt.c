/*
===========================================================================
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions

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
along with ReQoning Wave Arena source code; if not, write to the Free
Software Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA
02110-1301 USA
===========================================================================
*/

// Multitourney (mt / "ReQ1v1"): multiple simultaneous isolated 1v1 duels
// on one map using per-arena entity duplication, dynamic entity linking,
// and SVF_CLIENTMASK snapshot filtering.

#include "g_local.h"

/*
==================
G_MT_Init

Initializes Multitourney state for the current level.
==================
*/
void G_MT_Init( void ) {
	int n;

	memset( level.rwaMtGames, 0, sizeof( level.rwaMtGames ) );
	level.rwaMtCurrentGame = RWA_MT_GAMEID_ANY;

	if ( !G_Mode()->multitourney ) {
		level.rwaMtNumGames = 0;
		return;
	}

	n = g_mtGames.integer;
	if ( n < 1 ) {
		n = 1;
	} else if ( n > RWA_MT_MAX_GAMES ) {
		n = RWA_MT_MAX_GAMES;
	}
	level.rwaMtNumGames = n;
}

/*
==================
G_MT_ValidGameId
==================
*/
qboolean G_MT_ValidGameId( int gameId ) {
	return ( gameId >= 0 && gameId < level.rwaMtNumGames ) ? qtrue : qfalse;
}

/*
==================
G_MT_EntityInGame
==================
*/
qboolean G_MT_EntityInGame( const gentity_t *ent, int gameId ) {
	if ( !G_Mode()->multitourney || gameId == RWA_MT_GAMEID_ANY ) {
		return qtrue;
	}
	if ( !ent ) {
		return qfalse;
	}
	return ( ent->rwaGameId == gameId || ent->rwaGameId == RWA_MT_GAMEID_ANY ) ? qtrue : qfalse;
}

/*
==================
G_MT_SameGame

Returns qtrue if both clients are in the same duel arena (or if not in mt).
==================
*/
qboolean G_MT_SameGame( int c1, int c2 ) {
	if ( !G_Mode()->multitourney ) {
		return qtrue;
	}
	if ( c1 < 0 || c1 >= level.maxclients || c2 < 0 || c2 >= level.maxclients ) {
		return qfalse;
	}
	if ( !G_MT_ValidGameId( level.clients[c1].sess.rwaGameId ) ) {
		return qfalse;
	}
	return ( level.clients[c1].sess.rwaGameId == level.clients[c2].sess.rwaGameId ) ? qtrue : qfalse;
}

/*
==================
G_MT_MaxPlayingClients
==================
*/
int G_MT_MaxPlayingClients( void ) {
	int maxP;

	if ( !G_Mode()->multitourney ) {
		return 2;
	}
	maxP = level.rwaMtNumGames * 2;
	if ( maxP < 2 ) {
		maxP = 2;
	}
	if ( maxP > 32 ) {
		maxP = 32;
	}
	return maxP;
}

/*
==================
G_MT_SetGameIdMask

Assigns an entity to gameId and updates its SVF_CLIENTMASK so only players
and spectators viewing that arena receive snapshots of it.
==================
*/
void G_MT_SetGameIdMask( gentity_t *ent, int gameId ) {
	if ( !ent ) {
		return;
	}
	ent->rwaGameId = gameId;

	if ( !G_Mode()->multitourney ) {
		return;
	}

	// SVF_SINGLECLIENT and SVF_CLIENTMASK share ent->r.singleClient.
	// Single-client entities stay targeted to that one client.
	if ( ent->r.svFlags & SVF_SINGLECLIENT ) {
		ent->r.svFlags &= ~SVF_CLIENTMASK;
		return;
	}

	if ( gameId == RWA_MT_GAMEID_ANY ) {
		ent->r.svFlags &= ~SVF_CLIENTMASK;
		return;
	}

	ent->r.svFlags |= SVF_CLIENTMASK;
	if ( !G_MT_ValidGameId( gameId ) ) {
		ent->r.singleClient = 0;
		return;
	}
	ent->r.singleClient = level.rwaMtGames[gameId].clientMask & ~( ent->rwaClientExcludeMask );
}

/*
==================
G_MT_LinkGameId

Switches the world's linked entities to those belonging to gameId (plus
shared GAMEID_ANY entities) so physics, traces, radius damage, and triggers
only interact within one duel arena. Pass RWA_MT_GAMEID_ANY to relink all
entities before returning to the engine for snapshot generation.
==================
*/
void G_MT_LinkGameId( int gameId ) {
	int			i;
	gentity_t	*ent;
	int			prevGame;

	if ( !G_Mode()->multitourney ) {
		return;
	}

	if ( !G_MT_ValidGameId( gameId ) ) {
		gameId = RWA_MT_GAMEID_ANY;
	}

	prevGame = level.rwaMtCurrentGame;

	if ( gameId == RWA_MT_GAMEID_ANY ) {
		for ( i = 0, ent = g_entities; i < level.num_entities; i++, ent++ ) {
			if ( !ent->inuse ) {
				continue;
			}
			G_MT_SetGameIdMask( ent, ent->rwaGameId );
			if ( G_MT_EntityInGame( ent, prevGame ) ) {
				ent->rwaWasLinked = ent->r.linked;
			}
			if ( !ent->r.linked && ent->rwaWasLinked ) {
				trap_LinkEntity( ent );
			}
		}
		level.rwaMtCurrentGame = RWA_MT_GAMEID_ANY;
		return;
	}

	if ( gameId == prevGame ) {
		return;
	}

	for ( i = 0, ent = g_entities; i < level.num_entities; i++, ent++ ) {
		if ( !ent->inuse ) {
			continue;
		}
		if ( G_MT_EntityInGame( ent, prevGame ) ) {
			ent->rwaWasLinked = ent->r.linked;
		}
		if ( G_MT_EntityInGame( ent, gameId ) ) {
			if ( !ent->r.linked && ent->rwaWasLinked ) {
				trap_LinkEntity( ent );
			}
		} else {
			if ( ent->r.linked ) {
				trap_UnlinkEntity( ent );
			}
		}
	}
	level.rwaMtCurrentGame = gameId;
}

/*
==================
G_MT_FindSlotForPlayer

Finds an arena with room (< 2 players). Prefers an arena that already has
1 player waiting so duels pair up immediately.
==================
*/
static int G_MT_FindSlotForPlayer( void ) {
	int g;

	for ( g = 0; g < level.rwaMtNumGames; g++ ) {
		if ( level.rwaMtGames[g].numPlayers == 1 ) {
			return g;
		}
	}
	for ( g = 0; g < level.rwaMtNumGames; g++ ) {
		if ( level.rwaMtGames[g].numPlayers == 0 ) {
			return g;
		}
	}
	return -1;
}

/*
==================
G_MT_UpdateGames

Rebuilds per-arena player lists and SVF_CLIENTMASK bitmasks from connected
clients, pairing any unpaired TEAM_FREE players into open arenas and
syncing spectators to their viewed or followed arena.
==================
*/
void G_MT_UpdateGames( void ) {
	int			i, g;
	gclient_t	*cl;
	gentity_t	*ent;

	if ( !G_Mode()->multitourney || level.rwaMtNumGames <= 0 ) {
		return;
	}

	for ( g = 0; g < level.rwaMtNumGames; g++ ) {
		level.rwaMtGames[g].numPlayers = 0;
		level.rwaMtGames[g].clients[0] = -1;
		level.rwaMtGames[g].clients[1] = -1;
		level.rwaMtGames[g].clientMask = 0;
	}

	// Pass 1: keep TEAM_FREE players in their assigned arena if valid and open
	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[i];
		if ( cl->pers.connected == CON_DISCONNECTED || cl->sess.sessionTeam != TEAM_FREE ) {
			continue;
		}
		g = cl->sess.rwaGameId;
		if ( G_MT_ValidGameId( g ) && level.rwaMtGames[g].numPlayers < 2 ) {
			rwaMtGame_t *game = &level.rwaMtGames[g];
			game->clients[game->numPlayers++] = i;
			if ( i < 32 ) {
				game->clientMask |= ( 1 << i );
			}
			g_entities[i].rwaGameId = g;
		} else {
			cl->sess.rwaGameId = RWA_MT_GAMEID_ANY;
		}
	}

	// Pass 2: assign any remaining TEAM_FREE players to an open arena
	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[i];
		if ( cl->pers.connected == CON_DISCONNECTED || cl->sess.sessionTeam != TEAM_FREE ) {
			continue;
		}
		if ( G_MT_ValidGameId( cl->sess.rwaGameId ) ) {
			continue;
		}
		g = G_MT_FindSlotForPlayer();
		if ( g >= 0 ) {
			rwaMtGame_t *game = &level.rwaMtGames[g];
			cl->sess.rwaGameId = g;
			game->clients[game->numPlayers++] = i;
			if ( i < 32 ) {
				game->clientMask |= ( 1 << i );
			}
			g_entities[i].rwaGameId = g;
		} else {
			cl->sess.rwaGameId = 0;
			g_entities[i].rwaGameId = 0;
		}
	}

	// Pass 3: add spectators to the clientMask of the arena they are viewing
	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[i];
		if ( cl->pers.connected == CON_DISCONNECTED || cl->sess.sessionTeam != TEAM_SPECTATOR ) {
			continue;
		}
		if ( cl->sess.spectatorState == SPECTATOR_FOLLOW
			&& cl->sess.spectatorClient >= 0
			&& cl->sess.spectatorClient < level.maxclients
			&& level.clients[cl->sess.spectatorClient].pers.connected == CON_CONNECTED
			&& level.clients[cl->sess.spectatorClient].sess.sessionTeam == TEAM_FREE ) {
			cl->sess.rwaGameId = level.clients[cl->sess.spectatorClient].sess.rwaGameId;
		}
		if ( !G_MT_ValidGameId( cl->sess.rwaGameId ) ) {
			cl->sess.rwaGameId = 0;
		}
		g = cl->sess.rwaGameId;
		if ( i < 32 ) {
			level.rwaMtGames[g].clientMask |= ( 1 << i );
		}
		g_entities[i].rwaGameId = g;
	}

	// Refresh SVF_CLIENTMASK on all in-use entities
	for ( i = 0, ent = g_entities; i < level.num_entities; i++, ent++ ) {
		if ( !ent->inuse ) {
			continue;
		}
		G_MT_SetGameIdMask( ent, ent->rwaGameId );
	}
}

/*
==================
G_MT_CalculateRanks

Sets PERS_RANK per duel arena (0 = leading, 1 = trailing, RANK_TIED_FLAG = tied).
==================
*/
void G_MT_CalculateRanks( void ) {
	int g;

	if ( !G_Mode()->multitourney ) {
		return;
	}

	for ( g = 0; g < level.rwaMtNumGames; g++ ) {
		rwaMtGame_t *game = &level.rwaMtGames[g];
		if ( game->numPlayers == 2 ) {
			gclient_t *c0 = &level.clients[game->clients[0]];
			gclient_t *c1 = &level.clients[game->clients[1]];
			int s0 = c0->ps.persistant[PERS_SCORE];
			int s1 = c1->ps.persistant[PERS_SCORE];

			if ( s0 > s1 ) {
				c0->ps.persistant[PERS_RANK] = 0;
				c1->ps.persistant[PERS_RANK] = 1;
			} else if ( s1 > s0 ) {
				c0->ps.persistant[PERS_RANK] = 1;
				c1->ps.persistant[PERS_RANK] = 0;
			} else {
				c0->ps.persistant[PERS_RANK] = RANK_TIED_FLAG;
				c1->ps.persistant[PERS_RANK] = RANK_TIED_FLAG;
			}
		} else if ( game->numPlayers == 1 ) {
			level.clients[game->clients[0]].ps.persistant[PERS_RANK] = 0;
		}
	}
}

/*
==================
G_MT_ScoreIsTied

Returns qtrue if any active 2-player duel is currently tied.
==================
*/
qboolean G_MT_ScoreIsTied( void ) {
	int g;

	for ( g = 0; g < level.rwaMtNumGames; g++ ) {
		rwaMtGame_t *game = &level.rwaMtGames[g];
		if ( game->numPlayers == 2 ) {
			int s0 = level.clients[game->clients[0]].ps.persistant[PERS_SCORE];
			int s1 = level.clients[game->clients[1]].ps.persistant[PERS_SCORE];
			if ( s0 == s1 ) {
				return qtrue;
			}
		}
	}
	return qfalse;
}

/*
==================
G_MT_CompareRepair

Sorts eligible players for next-match pairing by W/L differential
(wins - losses), highest first. On ties, queued spectators are prioritized
so waiting players rotate in fairly.
==================
*/
static int QDECL G_MT_CompareRepair( const void *a, const void *b ) {
	const gclient_t *ca = &level.clients[*(const int *)a];
	const gclient_t *cb = &level.clients[*(const int *)b];
	int da = ca->sess.wins - ca->sess.losses;
	int db = cb->sess.wins - cb->sess.losses;

	if ( da != db ) {
		return ( da > db ) ? -1 : 1;
	}
	if ( ca->sess.sessionTeam == TEAM_SPECTATOR && cb->sess.sessionTeam != TEAM_SPECTATOR ) {
		return -1;
	}
	if ( cb->sess.sessionTeam == TEAM_SPECTATOR && ca->sess.sessionTeam != TEAM_SPECTATOR ) {
		return 1;
	}
	if ( ca->sess.spectatorTime != cb->sess.spectatorTime ) {
		return ( ca->sess.spectatorTime > cb->sess.spectatorTime ) ? -1 : 1;
	}
	return 0;
}

/*
==================
G_MT_AdjustScoresAndRepair

Called at match end before map_restart: records win/loss for every completed
2-player duel, then re-pairs active + queued players across arenas by W/L
differential so stronger players face stronger players.
==================
*/
void G_MT_AdjustScoresAndRepair( void ) {
	int			g, i;
	int			pool[MAX_CLIENTS];
	int			numPool = 0;
	int			maxPlaying;

	if ( !G_Mode()->multitourney ) {
		return;
	}

	G_MT_UpdateGames();

	// 1. Award wins and losses per completed 2-player duel
	for ( g = 0; g < level.rwaMtNumGames; g++ ) {
		rwaMtGame_t *game = &level.rwaMtGames[g];
		if ( game->numPlayers == 2 ) {
			int c0 = game->clients[0];
			int c1 = game->clients[1];
			int s0 = level.clients[c0].ps.persistant[PERS_SCORE];
			int s1 = level.clients[c1].ps.persistant[PERS_SCORE];

			if ( s0 >= s1 ) {
				level.clients[c0].sess.wins++;
				level.clients[c1].sess.losses++;
			} else {
				level.clients[c1].sess.wins++;
				level.clients[c0].sess.losses++;
			}
			ClientUserinfoChanged( c0 );
			ClientUserinfoChanged( c1 );
		}
	}

	// 2. Collect all current players and queued spectators
	for ( i = 0; i < level.maxclients; i++ ) {
		gclient_t *cl = &level.clients[i];
		if ( cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		if ( cl->sess.sessionTeam == TEAM_FREE
			|| ( cl->sess.sessionTeam == TEAM_SPECTATOR && cl->sess.queued && !cl->sess.afk ) ) {
			pool[numPool++] = i;
		}
	}

	if ( numPool < 2 ) {
		return;
	}

	qsort( pool, numPool, sizeof( pool[0] ), G_MT_CompareRepair );

	maxPlaying = G_MT_MaxPlayingClients();
	for ( i = 0; i < numPool; i++ ) {
		gclient_t *cl = &level.clients[pool[i]];
		if ( i < maxPlaying ) {
			cl->sess.sessionTeam = TEAM_FREE;
			cl->sess.queued = qfalse;
			cl->sess.rwaGameId = i / 2;
		} else {
			cl->sess.sessionTeam = TEAM_SPECTATOR;
			cl->sess.queued = qtrue;
			cl->sess.rwaGameId = 0;
		}
		G_WriteClientSessionData( cl );
	}

	G_BroadcastServerCommand( -1, "print \"Re-pairing duel arenas by W/L record.\n\"" );
}

/*
==================
G_MT_Cmd_Game_f

Console command: \game [0..N-1] (alias \arena)
Lists active duel arenas, or lets a spectator switch which arena they view.
==================
*/
void G_MT_Cmd_Game_f( gentity_t *ent ) {
	char	arg[32];
	int		g;

	if ( !G_Mode()->multitourney ) {
		trap_SendServerCommand( ent - g_entities, "print \"The game command is only available in ReQ1v1 (mt) mode.\n\"" );
		return;
	}

	if ( trap_Argc() < 2 ) {
		char buf[MAX_STRING_CHARS];

		Com_sprintf( buf, sizeof( buf ), "ReQ1v1 arenas (%i active slots):\n", level.rwaMtNumGames );
		for ( g = 0; g < level.rwaMtNumGames; g++ ) {
			rwaMtGame_t *game = &level.rwaMtGames[g];
			if ( game->numPlayers == 2 ) {
				gclient_t *c0 = &level.clients[game->clients[0]];
				gclient_t *c1 = &level.clients[game->clients[1]];
				Q_strcat( buf, sizeof( buf ), va( "  [%i] %s" S_COLOR_WHITE " (%i) vs %s" S_COLOR_WHITE " (%i)\n",
					g, c0->pers.netname, c0->ps.persistant[PERS_SCORE],
					c1->pers.netname, c1->ps.persistant[PERS_SCORE] ) );
			} else if ( game->numPlayers == 1 ) {
				gclient_t *c0 = &level.clients[game->clients[0]];
				Q_strcat( buf, sizeof( buf ), va( "  [%i] %s" S_COLOR_WHITE " (waiting for opponent)\n",
					g, c0->pers.netname ) );
			} else {
				Q_strcat( buf, sizeof( buf ), va( "  [%i] (empty)\n", g ) );
			}
		}
		trap_SendServerCommand( ent - g_entities, va( "print \"%s\"", buf ) );
		return;
	}

	if ( ent->client->sess.sessionTeam != TEAM_SPECTATOR ) {
		trap_SendServerCommand( ent - g_entities, "print \"Only spectators can switch arenas with /game.\n\"" );
		return;
	}

	trap_Argv( 1, arg, sizeof( arg ) );
	g = atoi( arg );
	if ( !G_MT_ValidGameId( g ) ) {
		trap_SendServerCommand( ent - g_entities, va( "print \"Invalid arena %i (valid: 0..%i).\n\"",
			g, level.rwaMtNumGames - 1 ) );
		return;
	}

	if ( ent->client->sess.spectatorState == SPECTATOR_FOLLOW ) {
		StopFollowing( ent, qtrue );
	}
	ent->client->sess.rwaGameId = g;
	ent->rwaGameId = g;
	G_MT_UpdateGames();
	G_WriteClientSessionData( ent->client );
	trap_SendServerCommand( ent - g_entities, va( "print \"Now spectating arena %i.\n\"", g ) );
}
