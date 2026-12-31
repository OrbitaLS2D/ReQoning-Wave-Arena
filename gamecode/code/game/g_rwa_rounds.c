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

// Shared round state machine for round-based modes (CA, RWA, TA, Freeze, Infected).

#include "g_local.h"

#define RWA_ROUND_COUNTDOWN_MS	10000	// RWA: QL g_roundWarmupDelay (CA-style modes, and Round 1 in every round mode)
#define RWA_FREEZE_COUNTDOWN_MS	4000	// RWA: QL g_freezeRoundDelay (freeze modes after Round 1)
#define RWA_ROUND_OVER_MS		3500
#define RWA_INFECTED_SPREAD_MS		40000	// QL g_rrInfectedSpreadTime (40s)
#define RWA_INFECTED_SPREAD_WARN_MS	10000	// QL g_rrInfectedSpreadWarningTime (10s)
#define RWA_INFECTED_SURVIVOR_BONUS	1		// QL g_rrInfectedSurvivorScoreBonus

/*
==================
G_RoundIsAlive

Returns qtrue if clientNum is a connected, non-spectator player who is
still alive in the current round.
==================
*/
qboolean G_RoundIsAlive( int clientNum ) {
	gentity_t	*ent;
	gclient_t	*cl;

	if ( clientNum < 0 || clientNum >= level.maxclients ) {
		return qfalse;
	}
	ent = &g_entities[ clientNum ];
	cl = &level.clients[ clientNum ];
	if ( !ent->inuse || cl->pers.connected != CON_CONNECTED ) {
		return qfalse;
	}
	if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
		return qfalse;
	}
	if ( cl->rwaEliminated || cl->rwaFrozen ) {
		return qfalse;
	}
	if ( ent->health <= 0 || cl->ps.pm_type == PM_DEAD ) {
		return qfalse;
	}
	return qtrue;
}

/*
==================
G_RoundIsCountdown
==================
*/
qboolean G_RoundIsCountdown( void ) {
	return ( G_Mode()->roundBased && !level.warmupTime && level.roundState == ROUND_COUNTDOWN ) ? qtrue : qfalse;
}

/*
==================
G_RoundUpdateAttackLockout

Sets or clears PMF_ATTACK_LOCKOUT on a client. In round modes, weapon fire
and holdable use are blocked during the countdown before each round.
Warmup, including the ready countdown, still allows firing. Players can
still move. Called from
ClientThink_real() before Hook_Fire and Pmove, so the flag is current for
this command and is sent to the client for prediction.
==================
*/
void G_RoundUpdateAttackLockout( gclient_t *client ) {
	qboolean	locked = qfalse;

	if ( !client ) {
		return;
	}
	if ( !G_Mode()->roundBased ) {
		// RWA: non-round modes lock weapon fire during the pre-match ready
		// countdown ("3, 2, 1, Fight"); warmup itself stays free-fire
		if ( level.warmupTime > 0 ) {
			client->ps.pm_flags |= PMF_ATTACK_LOCKOUT;
		} else {
			client->ps.pm_flags &= ~PMF_ATTACK_LOCKOUT;
		}
		return;
	}
	// RWA: warmup, both while waiting for ready and during the ready
	// countdown, still allows weapon fire. Only the countdown before a
	// round blocks it.
	if ( !level.warmupTime && level.roundState == ROUND_COUNTDOWN ) {
		locked = qtrue;		// countdown before a round
	}
	// RWA: QL also locks weapon fire once the round is over, so nobody
	// (and nobody following them) sees shots or the LG beam after the
	// deciding kill.
	if ( !level.warmupTime && level.roundState == ROUND_OVER ) {
		locked = qtrue;
	}
	if ( locked ) {
		client->ps.pm_flags |= PMF_ATTACK_LOCKOUT;
	} else {
		client->ps.pm_flags &= ~PMF_ATTACK_LOCKOUT;
	}
}

/*
==================
G_RoundBlockDamage

Blocks all damage during non-active round states (countdown, waiting,
post-round pause). Warmup keeps normal damage so players can practice.
==================
*/
qboolean G_RoundBlockDamage( void ) {
	if ( !G_Mode()->roundBased || level.warmupTime ) {
		return qfalse;
	}
	return ( level.roundState != ROUND_ACTIVE ) ? qtrue : qfalse;
}

/*
==================
G_RoundCountSides

Counts connected players, living players, and combined health+armor for
both sides. In GT_TEAM modes side A is TEAM_RED and side B is TEAM_BLUE.
In GT_TOURNAMENT side A and side B are the two active TEAM_FREE duelists.
==================
*/
static void G_RoundCountSides( int *aliveA, int *aliveB, int *totalA, int *totalB,
	int *hpA, int *hpB, int *duelistA, int *duelistB ) {
	int			i;
	gclient_t	*cl;
	gentity_t	*ent;
	int			aAlive = 0, bAlive = 0, aTotal = 0, bTotal = 0;
	int			aHp = 0, bHp = 0, dA = -1, dB = -1;

	if ( g_gametype.integer >= GT_TEAM ) {
		for ( i = 0; i < level.maxclients; i++ ) {
			cl = &level.clients[ i ];
			ent = &g_entities[ i ];
			if ( !ent->inuse || cl->pers.connected != CON_CONNECTED ) {
				continue;
			}
			if ( cl->sess.sessionTeam == TEAM_RED ) {
				aTotal++;
				if ( G_RoundIsAlive( i ) ) {
					aAlive++;
					// RWA: freeze modes break a time-out tie on health only (QL)
					aHp += cl->ps.stats[ STAT_HEALTH ] + ( G_Mode()->freeze ? 0 : cl->ps.stats[ STAT_ARMOR ] );
				}
			} else if ( cl->sess.sessionTeam == TEAM_BLUE ) {
				bTotal++;
				if ( G_RoundIsAlive( i ) ) {
					bAlive++;
					bHp += cl->ps.stats[ STAT_HEALTH ] + ( G_Mode()->freeze ? 0 : cl->ps.stats[ STAT_ARMOR ] );
				}
			}
		}
	} else {
		for ( i = 0; i < level.maxclients; i++ ) {
			cl = &level.clients[ i ];
			ent = &g_entities[ i ];
			if ( !ent->inuse || cl->pers.connected != CON_CONNECTED ) {
				continue;
			}
			if ( cl->sess.sessionTeam != TEAM_FREE ) {
				continue;
			}
			if ( dA < 0 ) {
				dA = i;
				aTotal = 1;
				if ( G_RoundIsAlive( i ) ) {
					aAlive = 1;
					aHp = cl->ps.stats[ STAT_HEALTH ] + ( G_Mode()->freeze ? 0 : cl->ps.stats[ STAT_ARMOR ] );
				}
			} else if ( dB < 0 ) {
				dB = i;
				bTotal = 1;
				if ( G_RoundIsAlive( i ) ) {
					bAlive = 1;
					bHp = cl->ps.stats[ STAT_HEALTH ] + ( G_Mode()->freeze ? 0 : cl->ps.stats[ STAT_ARMOR ] );
				}
			}
		}
	}

	if ( aliveA )	*aliveA = aAlive;
	if ( aliveB )	*aliveB = bAlive;
	if ( totalA )	*totalA = aTotal;
	if ( totalB )	*totalB = bTotal;
	if ( hpA )		*hpA = aHp;
	if ( hpB )		*hpB = bHp;
	if ( duelistA )	*duelistA = dA;
	if ( duelistB )	*duelistB = dB;
}

/*
==================
G_RoundHasEnoughPlayers
==================
*/
static qboolean G_RoundHasEnoughPlayers( void ) {
	int	totalA, totalB;

	G_RoundCountSides( NULL, NULL, &totalA, &totalB, NULL, NULL, NULL, NULL );
	if ( G_Mode()->infected ) {
		return ( totalA + totalB >= 2 ) ? qtrue : qfalse;
	}
	return ( totalA >= 1 && totalB >= 1 ) ? qtrue : qfalse;
}

/*
==================
G_InfectedPrepareRound

Moves all playing clients to TEAM_BLUE (Survivors) and picks Patient Zero
for TEAM_RED (Infected): the previous round's last survivor if still playing,
otherwise a random playing client.
==================
*/
static void G_InfectedPrepareRound( void ) {
	int			i, playing[ MAX_CLIENTS ], numPlaying = 0;
	int			patientZero = -1;
	gentity_t	*ent;
	gclient_t	*cl;

	for ( i = 0; i < level.maxclients; i++ ) {
		ent = &g_entities[ i ];
		cl = &level.clients[ i ];
		if ( !ent->inuse || cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		playing[ numPlaying++ ] = i;
		if ( cl->sess.sessionTeam != TEAM_BLUE ) {
			cl->sess.sessionTeam = TEAM_BLUE;
			ClientUserinfoChanged( i );
		}
	}
	if ( numPlaying < 1 ) {
		return;
	}
	if ( level.infectedLast >= 0 && level.infectedLast < level.maxclients ) {
		for ( i = 0; i < numPlaying; i++ ) {
			if ( playing[ i ] == level.infectedLast ) {
				patientZero = level.infectedLast;
				break;
			}
		}
	}
	if ( patientZero < 0 ) {
		patientZero = playing[ rand() % numPlaying ];
	}
	level.clients[ patientZero ].sess.sessionTeam = TEAM_RED;
	ClientUserinfoChanged( patientZero );
}

/*
==================
G_InfectedAwardSurvivalBonus

Awards +1 Survival Bonus to every remaining TEAM_BLUE survivor.
==================
*/
static void G_InfectedAwardSurvivalBonus( void ) {
	int			i;
	gclient_t	*cl;

	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[ i ];
		if ( !g_entities[ i ].inuse || cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		if ( cl->sess.sessionTeam != TEAM_BLUE ) {
			continue;
		}
		cl->ps.persistant[ PERS_SCORE ] += RWA_INFECTED_SURVIVOR_BONUS;
		trap_SendServerCommand( i, va( "print \"Survival Bonus! +%i\n\"", RWA_INFECTED_SURVIVOR_BONUS ) );
	}
	CalculateRanks();
}

/*
==================
G_InfectedCheckSpread

If no survivor has been infected for 40s (and >1 survivor remains), warns at
10s remaining and then automatically infects the lowest-ranked survivor.
==================
*/
static void G_InfectedCheckSpread( void ) {
	int			i, elapsed, survivors = 0;
	int			victim = -1;
	gclient_t	*cl;

	if ( !G_Mode()->infected || level.roundState != ROUND_ACTIVE ) {
		return;
	}
	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[ i ];
		if ( g_entities[ i ].inuse && cl->pers.connected == CON_CONNECTED && cl->sess.sessionTeam == TEAM_BLUE ) {
			survivors++;
		}
	}
	if ( survivors <= 1 ) {
		return;
	}
	elapsed = level.time - level.infectedSpreadTime;
	if ( !level.infectedSpreadWarned && elapsed >= RWA_INFECTED_SPREAD_MS - RWA_INFECTED_SPREAD_WARN_MS ) {
		level.infectedSpreadWarned = qtrue;
		G_BroadcastServerCommand( -1, va( "cp \"^3Infection spreads in %i seconds!\n\"", RWA_INFECTED_SPREAD_WARN_MS / 1000 ) );
	}
	if ( elapsed < RWA_INFECTED_SPREAD_MS ) {
		return;
	}
	// Pick the lowest-ranked survivor from sortedClients
	for ( i = level.numPlayingClients - 1; i >= 0; i-- ) {
		int slot = level.sortedClients[ i ];
		if ( slot >= 0 && slot < level.maxclients && g_entities[ slot ].inuse
			&& level.clients[ slot ].pers.connected == CON_CONNECTED
			&& level.clients[ slot ].sess.sessionTeam == TEAM_BLUE ) {
			victim = slot;
			break;
		}
	}
	if ( victim < 0 ) {
		return;
	}
	cl = &level.clients[ victim ];
	cl->sess.sessionTeam = TEAM_RED;
	ClientUserinfoChanged( victim );
	ClientSpawn( &g_entities[ victim ] );
	G_BroadcastServerCommand( -1, va( "print \"^1%s" S_COLOR_WHITE " was infected by the spread!\n\"", cl->pers.netname ) );
	{	// RWA: QL Infected announcer "Infected" (silent until recorded)
		gentity_t *te = G_TempEntity( vec3_origin, EV_GLOBAL_TEAM_SOUND );
		te->r.svFlags |= SVF_BROADCAST;
		te->s.eventParm = GTS_INFECTED;
	}
	trap_SendServerCommand( victim, "cp \"^1You are INFECTED!\n\"" );
	level.infectedSpreadTime = level.time;
	level.infectedSpreadWarned = qfalse;
	G_InfectedAwardSurvivalBonus();
	G_RoundRefreshCounts();
}

/*
==================
G_RoundUpdateConfigstring
==================
*/
void G_RoundRefreshCounts( void ) {
	if ( !G_Mode()->roundBased ) {
		return;
	}
	G_RoundCountSides( &level.roundAliveRed, &level.roundAliveBlue, NULL, NULL, NULL, NULL, NULL, NULL );
	G_RoundUpdateConfigstring();
}

void G_RoundUpdateConfigstring( void ) {
	if ( !G_Mode()->roundBased ) {
		trap_SetConfigstring( CS_ROUNDSTATE, "" );
		return;
	}
	trap_SetConfigstring( CS_ROUNDSTATE, va( "\\s\\%i\\n\\%i\\t\\%i\\r\\%i\\b\\%i\\w\\%i",
		level.roundState,
		level.roundNum,
		level.roundStateTime,
		level.roundAliveRed,
		level.roundAliveBlue,
		level.roundWinner ) );
}

/*
==================
G_RoundTeamHasLivingMate

RWA: qtrue if another player on ent's team (or, in Tourney Arena, the
other duelist) is alive in the current round.
==================
*/
qboolean G_RoundTeamHasLivingMate( gentity_t *ent ) {
	int	i;

	if ( !ent || !ent->client ) {
		return qfalse;
	}
	for ( i = 0; i < level.maxclients; i++ ) {
		if ( i == ent - g_entities || !G_RoundIsAlive( i ) ) {
			continue;
		}
		if ( g_gametype.integer >= GT_TEAM &&
			level.clients[ i ].sess.sessionTeam != ent->client->sess.sessionTeam ) {
			continue;
		}
		return qtrue;
	}
	return qfalse;
}

/*
==================
G_RoundLockedToFollow

RWA: QL g_teamSpecFreeCam 0 rule. An eliminated player in a round mode
may only follow living teammates while any of them is alive; free-float
is allowed only once the whole team is out (until the next round).
Real spectators (TEAM_SPECTATOR) are never locked.
==================
*/
qboolean G_RoundLockedToFollow( gentity_t *ent ) {
	gclient_t	*cl;

	if ( !ent || !ent->client ) {
		return qfalse;
	}
	cl = ent->client;
	if ( !G_Mode()->roundBased || level.warmupTime || !cl->rwaEliminated ) {
		return qfalse;
	}
	if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
		return qfalse;
	}
	return G_RoundTeamHasLivingMate( ent );
}

/*
==================
G_RoundPickFollowTarget

Finds a living player for an eliminated client to follow (living teammate
in team modes, or living duelist in tournament arena). Falls back to free
spectator if nobody eligible is alive.
==================
*/
void G_RoundPickFollowTarget( gentity_t *ent ) {
	gclient_t	*cl;
	int			i, selfNum;

	if ( !ent || !ent->client ) {
		return;
	}
	cl = ent->client;
	selfNum = ent - g_entities;

	for ( i = 0; i < level.maxclients; i++ ) {
		if ( i == selfNum ) {
			continue;
		}
		if ( !G_RoundIsAlive( i ) ) {
			continue;
		}
		if ( g_gametype.integer >= GT_TEAM &&
			level.clients[ i ].sess.sessionTeam != cl->sess.sessionTeam ) {
			continue;
		}
		cl->sess.spectatorState = SPECTATOR_FOLLOW;
		cl->sess.spectatorClient = i;
		return;
	}

	cl->sess.spectatorState = SPECTATOR_FREE;
	cl->sess.spectatorClient = -1;
}

/*
==================
G_RoundEliminateClient

Moves a dead or mid-round-joining player into the eliminated spectator
state for the remainder of the round without leaving their team.
==================
*/
void G_RoundEliminateClient( gentity_t *ent ) {
	gclient_t	*cl;

	if ( !ent || !ent->client ) {
		return;
	}
	cl = ent->client;
	if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
		return;
	}

	cl->rwaEliminated = qtrue;
	ent->takedamage = qfalse;
	ent->r.contents = 0;
	ent->r.svFlags |= SVF_NOCLIENT;
	ent->s.eFlags |= EF_NODRAW;
	ent->s.loopSound = 0;
	trap_UnlinkEntity( ent );

	cl->ps.pm_type = PM_SPECTATOR;
	cl->ps.stats[ STAT_HEALTH ] = ent->health = 1;
	memset( cl->ps.powerups, 0, sizeof( cl->ps.powerups ) );

	G_RoundPickFollowTarget( ent );
	G_RoundCountSides( &level.roundAliveRed, &level.roundAliveBlue, NULL, NULL, NULL, NULL, NULL, NULL );
	G_RoundUpdateConfigstring();
}

/*
==================
G_RoundCleanupEntities

Clears corpses, projectiles, and dropped items between rounds.
==================
*/
static void G_RoundCleanupEntities( void ) {
	int			i;
	gentity_t	*ent;

	ClearBodyQue();

	for ( i = MAX_CLIENTS, ent = &g_entities[ MAX_CLIENTS ]; i < level.num_entities; i++, ent++ ) {
		if ( !ent->inuse ) {
			continue;
		}
		if ( ent->s.eType == ET_MISSILE || ( ent->flags & FL_DROPPED_ITEM ) ) {
			G_FreeEntity( ent );
		}
	}
}

/*
==================
G_RoundResetFreezeLiving

Freeze Tag (ft, ift, rft) round reset for a living, unfrozen player:
the player stays where they are instead of respawning at a spawn point.
Health, armor, weapons and ammo go back to the round-start kit, the same
values ClientSpawn() gives. Carried timed powerups (Quad, Battle Suit,
Haste, Invisibility, Regeneration) are cut to 3 seconds left, as in
Quake Live; one with 3 seconds or less left keeps its own time. Holdables,
position, velocity and view are left alone.
==================
*/
#define RWA_FREEZE_POWERUP_KEEP_MS	3000

static void G_RoundResetFreezeLiving( gentity_t *ent ) {
	gclient_t	*client = ent->client;
	int			i, w;

	memset( client->ps.ammo, 0, sizeof( client->ps.ammo ) );
	G_GiveStartWeapons( client );
	if ( G_Mode()->instagib ) {
		client->ps.ammo[WP_RAILGUN] = -1;
	}
	client->ps.ammo[WP_GAUNTLET] = -1;
	client->ps.ammo[WP_GRAPPLING_HOOK] = -1;

	ent->health = client->ps.stats[STAT_HEALTH] = client->ps.stats[STAT_MAX_HEALTH] + 25;
	if ( G_Mode()->startHealth > 0 ) {
		client->ps.stats[STAT_HEALTH] = G_Mode()->startHealth;
		if ( client->ps.stats[STAT_HEALTH] > client->ps.stats[STAT_MAX_HEALTH] * 2 ) {
			client->ps.stats[STAT_HEALTH] = client->ps.stats[STAT_MAX_HEALTH] * 2;
		}
		ent->health = client->ps.stats[STAT_HEALTH];
	}

	client->ps.stats[STAT_ARMOR] = 0;
	if ( G_Mode()->startArmor > 0 ) {
		client->ps.stats[STAT_ARMOR] = G_Mode()->startArmor;
		if ( client->ps.stats[STAT_ARMOR] > client->ps.stats[STAT_MAX_HEALTH] * 2 ) {
			client->ps.stats[STAT_ARMOR] = client->ps.stats[STAT_MAX_HEALTH] * 2;
		}
	}

	for ( i = PW_QUAD; i <= PW_REGEN; i++ ) {
		if ( client->ps.powerups[i] > level.time + RWA_FREEZE_POWERUP_KEEP_MS ) {
			client->ps.powerups[i] = level.time + RWA_FREEZE_POWERUP_KEEP_MS;
		}
	}

	// weapon in hand: the mode's spawn weapon, else the highest held, as at spawn
	client->ps.weapon = WP_GAUNTLET;
	w = G_Mode()->spawnWeapon;
	if ( w > WP_NONE && w < WP_NUM_WEAPONS
		&& ( client->ps.stats[STAT_WEAPONS] & ( 1 << w ) ) ) {
		client->ps.weapon = w;
	} else {
		for ( i = WP_NUM_WEAPONS - 1; i > 0; i-- ) {
			if ( client->ps.stats[STAT_WEAPONS] & ( 1 << i ) ) {
				client->ps.weapon = i;
				break;
			}
		}
	}
	client->ps.weaponstate = WEAPON_READY;
	client->ps.weaponTime = 0;
}

/*
==================
G_RoundPreparePlayers

Starts a fresh round: clears transient entities and respawns all active
players with full loadout. Players can move during the countdown
(QL style); PMF_ATTACK_LOCKOUT blocks their weapon fire until Fight.
==================
*/
static void G_RoundPreparePlayers( int nextRoundNum ) {
	int			i;
	gentity_t	*ent;
	gclient_t	*cl;

	level.roundNum = nextRoundNum;
	level.roundWinner = -1;

	G_RoundCleanupEntities();
	if ( G_Mode()->infected ) {
		G_InfectedPrepareRound();
	}

	for ( i = 0; i < level.maxclients; i++ ) {
		ent = &g_entities[ i ];
		cl = &level.clients[ i ];
		if ( !ent->inuse || cl->pers.connected != CON_CONNECTED ) {
			continue;
		}
		if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		cl->rwaEliminated = qfalse;
		// Freeze Tag: a living, unfrozen player stays where they are;
		// only the loadout resets and carried powerups are cut to 3 s.
		// RWA: not in Freeze Arena (rfa): everyone respawns at spawn points, like CA
		if ( G_Mode()->freeze && Q_stricmp( G_Mode()->name, "rfa" )
			&& !cl->rwaFrozen && !cl->rwaSpawnRetryTime
			&& ent->health > 0 && cl->ps.pm_type != PM_SPECTATOR
			&& cl->ps.pm_type != PM_DEAD && cl->ps.pm_type != PM_FREEZE ) {
			G_RoundResetFreezeLiving( ent );
			continue;
		}
		G_FreezeClearClient( cl );
		cl->sess.spectatorState = SPECTATOR_NOT;
		cl->sess.spectatorClient = -1;
		ClientSpawn( ent );
		// RWA: no PM_FREEZE here: players move freely during the countdown
	}

	G_RoundCountSides( &level.roundAliveRed, &level.roundAliveBlue, NULL, NULL, NULL, NULL, NULL, NULL );
	G_RoundUpdateConfigstring();
}

/*
==================
G_RoundBeginActive

Makes the current round active ("Fight!"). Used when a round countdown
ends.
==================
*/
static void G_RoundRecordAwardBases( void );

static void G_RoundBeginActive( void ) {
	int			i;
	gentity_t	*ent;
	gclient_t	*cl;

	for ( i = 0; i < level.maxclients; i++ ) {
		ent = &g_entities[ i ];
		cl = &level.clients[ i ];
		if ( ent->inuse && cl->pers.connected == CON_CONNECTED &&
			cl->sess.sessionTeam != TEAM_SPECTATOR && !cl->rwaEliminated ) {
			cl->ps.pm_type = PM_NORMAL;
		}
	}
	level.roundState = ROUND_ACTIVE;
	G_RoundRecordAwardBases();	// RWA: round-end Accuracy and Perfect
	level.roundStateTime = ( g_roundtimelimit.integer > 0 )
		? ( level.time + g_roundtimelimit.integer * 1000 ) : 0;
	if ( G_Mode()->infected ) {
		level.infectedLast = -1;
		level.infectedSpreadTime = level.time;
		level.infectedSpreadWarned = qfalse;
		G_RoundCountSides( NULL, NULL, &level.roundAliveRed, &level.roundAliveBlue, NULL, NULL, NULL, NULL );
		G_RoundUpdateConfigstring();
		for ( i = 0; i < level.maxclients; i++ ) {
			if ( g_entities[ i ].inuse && level.clients[ i ].pers.connected == CON_CONNECTED ) {
				if ( level.clients[ i ].sess.sessionTeam == TEAM_RED ) {
					trap_SendServerCommand( i, "cp \"^1BITE!^7 Infect the survivors!\n\"" );
				} else if ( level.clients[ i ].sess.sessionTeam == TEAM_BLUE ) {
					trap_SendServerCommand( i, "cp \"^4SURVIVE!^7 Avoid the infected!\n\"" );
				}
			}
		}
		{	// RWA: QL Infected announcer "BITE!" to the zombies (silent until recorded)
			gentity_t *te = G_TempEntity( vec3_origin, EV_GLOBAL_TEAM_SOUND );
			te->r.svFlags |= SVF_BROADCAST;
			te->s.eventParm = GTS_INFECTED_BITE;
		}
	} else {
		G_RoundCountSides( &level.roundAliveRed, &level.roundAliveBlue, NULL, NULL, NULL, NULL, NULL, NULL );
		G_RoundUpdateConfigstring();
		G_BroadcastServerCommand( -1, va( "cp \"Round %i - Fight!\n\"", level.roundNum ) );
	}
	G_LogPrintf( "RoundStart: %i\n", level.roundNum );
}

/*
==================
G_RoundStartCountdown
==================
*/
/*
==================
G_RoundCountdownMs

RWA: QL countdown lengths. Round 1 is always 10 s. Later rounds are 10 s
in CA-style modes (ca, rwa, ta, infected) and 4 s in freeze modes (ft,
ift, rfa, rft).
==================
*/
static int G_RoundCountdownMs( int roundNum ) {
	if ( roundNum <= 1 || !G_Mode()->freeze ) {
		return RWA_ROUND_COUNTDOWN_MS;
	}
	return RWA_FREEZE_COUNTDOWN_MS;
}

static void G_RoundStartCountdown( int nextRoundNum ) {
	// RWA: enter the countdown before respawning. After a round the state is
	// still ROUND_OVER, and G_RoundOnClientSpawn() treats a spawn during
	// ROUND_OVER as a mid-round join and eliminates it, which made every
	// player a ghost and ended the next round in an instant draw.
	level.roundState = ROUND_COUNTDOWN;
	G_RoundPreparePlayers( nextRoundNum );
	level.roundStateTime = level.time + G_RoundCountdownMs( level.roundNum );

	G_BroadcastServerCommand( -1, va( "print \"Round %i starting...\\n\"", level.roundNum ) );

	G_RoundCountSides( &level.roundAliveRed, &level.roundAliveBlue, NULL, NULL, NULL, NULL, NULL, NULL );
	G_RoundUpdateConfigstring();
	G_LogPrintf( "RoundCountdown: %i\n", level.roundNum );
}

/*
==================
G_RoundBeginNext

Begins the next round. QL plays the countdown before Round 1 too (after
the ready-up restart, or when enough players arrive if the match started
waiting for players): players move but cannot fire until Fight.
==================
*/
static void G_RoundBeginNext( int nextRoundNum ) {
	G_RoundStartCountdown( nextRoundNum );
}

/*
==================
G_RoundRecordAwardBases

RWA: Quake Live style round-end awards: remember each playing client's
shots, hits and damage taken when the round goes active ("Fight!").
==================
*/
static void G_RoundRecordAwardBases( void ) {
	int			i;
	gclient_t	*cl;

	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[ i ];
		cl->awardTrack.roundInRound = qfalse;
		if ( !g_entities[ i ].inuse || cl->pers.connected != CON_CONNECTED
			|| cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		cl->awardTrack.roundShotsBase = cl->accuracy_shots;
		cl->awardTrack.roundHitsBase = cl->accuracy_hits;
		cl->awardTrack.roundTakenBase = cl->rwaStats.damageTaken;
		cl->awardTrack.roundInRound = qtrue;
	}
}

/*
==================
G_RoundEndAwards

RWA: Quake Live style round-end awards, given when a round ends.
Accuracy: every connected player who was playing from the start of the
round (not a spectator now) and fired at least one shot, if more than half
of the round's shots hit. Uses the Ratmod Accuracy medal and sound.
Perfect: players on the winning side who were playing from the start of
the round and took no enemy damage during it. No Perfect on a draw.
In GT_TOURNAMENT (Tourney Arena) the winner is a client number.
In Infected the winning side is the team that won the round (Survivors or
Infected), judged by the team each player is on when the round ends.
==================
*/
static void G_RoundEndAwards( int winner ) {
	int			i, shots, hits;
	gclient_t	*cl;
	qboolean	hasWinner, won;

	if ( g_gametype.integer >= GT_TEAM ) {
		hasWinner = ( winner == TEAM_RED || winner == TEAM_BLUE ) ? qtrue : qfalse;
	} else {
		hasWinner = ( winner >= 0 && winner < level.maxclients ) ? qtrue : qfalse;
	}

	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[ i ];
		if ( !g_entities[ i ].inuse || cl->pers.connected != CON_CONNECTED
			|| !cl->awardTrack.roundInRound ) {
			continue;
		}
		cl->awardTrack.roundInRound = qfalse;
		if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		shots = cl->accuracy_shots - cl->awardTrack.roundShotsBase;
		hits = cl->accuracy_hits - cl->awardTrack.roundHitsBase;
		if ( shots > 0 && hits * 100 / shots > 50 ) {
			G_AwardEAward( &g_entities[ i ], EAWARD_ACCURACY );
		}
		if ( !hasWinner ) {
			continue;
		}
		if ( g_gametype.integer >= GT_TEAM ) {
			won = ( cl->sess.sessionTeam == winner ) ? qtrue : qfalse;
		} else {
			won = ( i == winner ) ? qtrue : qfalse;
		}
		if ( won && cl->rwaStats.damageTaken == cl->awardTrack.roundTakenBase ) {
			G_AwardEAward( &g_entities[ i ], EAWARD_PERFECT );
		}
	}
}

/*
==================
G_RoundAnnounceResult

RWA: QL round-end announcer. The client picks the voice line for the
result; Tourney Arena plays "You win" / "You lose" for the winner and loser.
==================
*/
static void G_RoundAnnounceResult( int winner ) {
	gentity_t	*te;

	te = G_TempEntity( vec3_origin, EV_GLOBAL_TEAM_SOUND );
	te->r.svFlags |= SVF_BROADCAST;
	if ( winner < 0 ) {
		te->s.eventParm = GTS_ROUND_DRAW;
		return;
	}
	if ( g_gametype.integer >= GT_TEAM ) {
		te->s.eventParm = ( winner == TEAM_RED ) ? GTS_REDTEAM_WINS_ROUND : GTS_BLUETEAM_WINS_ROUND;
	} else {
		te->s.eventParm = GTS_REDTEAM_WINS_ROUND;
		te->s.modelindex2 = winner;
	}
}

/*
==================
G_RoundLastStandingCheck

RWA: QL last-standing warning. When a death leaves a side with exactly one
living player while the other side still has someone alive, that player
gets "You are the last standing", and that side hears the last-standing
voice line when it has been recorded.
==================
*/
static int roundLastAliveA = -1, roundLastAliveB = -1;
static int roundLastNum = -1;

static void G_RoundLastStandingCheck( void ) {
	int			aliveA, aliveB, duelistA, duelistB;
	int			i, side;
	gclient_t	*cl;

	if ( level.roundState != ROUND_ACTIVE ) {
		return;
	}
	G_RoundCountSides( &aliveA, &aliveB, NULL, NULL, NULL, NULL, &duelistA, &duelistB );
	if ( G_Mode()->infected ) {
		// Infected: count the survivors still on TEAM_BLUE
		aliveB = 0;
		for ( i = 0; i < level.maxclients; i++ ) {
			cl = &level.clients[ i ];
			if ( g_entities[ i ].inuse && cl->pers.connected == CON_CONNECTED
				&& cl->sess.sessionTeam == TEAM_BLUE && !cl->rwaEliminated ) {
				aliveB++;
			}
		}
		aliveA = 1;	// infected always have someone
	}
	if ( roundLastNum != level.roundNum ) {
		roundLastNum = level.roundNum;
		roundLastAliveA = aliveA;
		roundLastAliveB = aliveB;
		return;
	}
	for ( side = 0; side < 2; side++ ) {
		int now = side ? aliveB : aliveA;
		int was = side ? roundLastAliveB : roundLastAliveA;
		int other = side ? aliveA : aliveB;
		if ( now == 1 && was > 1 && other > 0 ) {
			for ( i = 0; i < level.maxclients; i++ ) {
				gentity_t *e = &g_entities[ i ];
				cl = &level.clients[ i ];
				if ( !e->inuse || cl->pers.connected != CON_CONNECTED
					|| cl->sess.sessionTeam == TEAM_SPECTATOR ) {
					continue;
				}
				if ( g_gametype.integer >= GT_TEAM ) {
					if ( cl->sess.sessionTeam != ( side ? TEAM_BLUE : TEAM_RED ) ) {
						continue;
					}
					if ( !G_Mode()->infected && !G_RoundIsAlive( i ) ) {
						continue;
					}
				} else {
					if ( i != ( side ? duelistB : duelistA ) || !G_RoundIsAlive( i ) ) {
						continue;
					}
				}
				trap_SendServerCommand( i, "cp \"You are the last standing\n\"" );
				if ( g_gametype.integer >= GT_TEAM ) {
					gentity_t *te = G_TempEntity( vec3_origin, EV_GLOBAL_TEAM_SOUND );
					te->r.svFlags |= SVF_BROADCAST;
					te->s.eventParm = GTS_LAST_STANDING;
					te->s.modelindex2 = cl->sess.sessionTeam;
				}
				break;
			}
		}
	}
	roundLastAliveA = aliveA;
	roundLastAliveB = aliveB;
}

/*
==================
G_RoundAwardWin

Awards a round point to the winner (TEAM_RED / TEAM_BLUE in team modes,
or clientNum in GT_TOURNAMENT; -1 for draw) and enters ROUND_OVER.
==================
*/
static void G_RoundAwardWin( int winner, qboolean byTime ) {
	const char	*suffix = byTime ? " (time)" : "";

	level.roundWinner = winner;
	level.roundState = ROUND_OVER;
	level.roundStateTime = level.time + RWA_ROUND_OVER_MS;

	if ( g_gametype.integer >= GT_TEAM ) {
		if ( winner == TEAM_RED || winner == TEAM_BLUE ) {
			const char *teamName = G_Mode()->infected
				? ( winner == TEAM_RED ? S_COLOR_RED "Infected" : S_COLOR_BLUE "Survivors" )
				: G_TeamDisplayName( (team_t)winner );

			level.teamScores[ winner ]++;
			CalculateRanks();
			G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " wins Round %i%s! (%i - %i)\n\"",
				teamName, level.roundNum, suffix,
				level.teamScores[ TEAM_RED ], level.teamScores[ TEAM_BLUE ] ) );
			G_BroadcastServerCommand( -1, va( "cp \"%s" S_COLOR_WHITE " wins Round %i\n\"",
				teamName, level.roundNum ) );
			G_LogPrintf( "RoundWin: %i %s (%i-%i)\n",
				level.roundNum, winner == TEAM_RED ? "RED" : "BLUE",
				level.teamScores[ TEAM_RED ], level.teamScores[ TEAM_BLUE ] );
		} else {
			G_BroadcastServerCommand( -1, va( "print \"Round %i: Draw%s!\n\"", level.roundNum, suffix ) );
			G_BroadcastServerCommand( -1, va( "cp \"Round %i: Draw\n\"", level.roundNum ) );
			G_LogPrintf( "RoundDraw: %i\n", level.roundNum );
		}
	} else {
		if ( winner >= 0 && winner < level.maxclients &&
			level.clients[ winner ].pers.connected == CON_CONNECTED ) {
			gclient_t *wcl = &level.clients[ winner ];

			wcl->ps.persistant[ PERS_SCORE ]++;
			CalculateRanks();
			G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " wins Round %i%s!\n\"",
				wcl->pers.netname, level.roundNum, suffix ) );
			G_BroadcastServerCommand( -1, va( "cp \"%s" S_COLOR_WHITE " wins Round %i\n\"",
				wcl->pers.netname, level.roundNum ) );
			G_LogPrintf( "RoundWin: %i %s (score %i)\n",
				level.roundNum, wcl->pers.netname, wcl->ps.persistant[ PERS_SCORE ] );
		} else {
			G_BroadcastServerCommand( -1, va( "print \"Round %i: Draw%s!\n\"", level.roundNum, suffix ) );
			G_BroadcastServerCommand( -1, va( "cp \"Round %i: Draw\n\"", level.roundNum ) );
			G_LogPrintf( "RoundDraw: %i\n", level.roundNum );
		}
	}

	G_RoundEndAwards( winner );	// RWA: round-end Accuracy and Perfect

	G_RoundAnnounceResult( winner );	// RWA: QL round-end announcer

	G_RoundCountSides( &level.roundAliveRed, &level.roundAliveBlue, NULL, NULL, NULL, NULL, NULL, NULL );
	G_RoundUpdateConfigstring();
}

/*
==================
G_RoundCheckActiveEnd

Checks whether the active round has been decided by elimination or by
round timelimit expiration.
==================
*/
static void G_RoundCheckActiveEnd( void ) {
	int	aliveA, aliveB, totalA, totalB, hpA, hpB, duelistA, duelistB;

	G_RoundCountSides( &aliveA, &aliveB, &totalA, &totalB, &hpA, &hpB, &duelistA, &duelistB );

	if ( G_Mode()->infected ) {
		if ( totalA != level.roundAliveRed || totalB != level.roundAliveBlue ) {
			level.roundAliveRed = totalA;
			level.roundAliveBlue = totalB;
			G_RoundUpdateConfigstring();
		}
		if ( totalA + totalB < 2 ) {
			level.roundState = ROUND_WAITING;
			level.roundStateTime = 0;
			level.roundWinner = -1;
			G_RoundUpdateConfigstring();
			return;
		}
		if ( totalB == 0 ) {
			G_RoundAwardWin( TEAM_RED, qfalse );
			return;
		}
		if ( totalA == 0 ) {
			G_RoundAwardWin( TEAM_BLUE, qfalse );
			return;
		}
		if ( level.roundStateTime > 0 && level.time >= level.roundStateTime ) {
			if ( totalB == 1 ) {
				int i;
				for ( i = 0; i < level.maxclients; i++ ) {
					if ( g_entities[ i ].inuse && level.clients[ i ].pers.connected == CON_CONNECTED
						&& level.clients[ i ].sess.sessionTeam == TEAM_BLUE ) {
						level.infectedLast = i;
						break;
					}
				}
			}
			G_RoundAwardWin( TEAM_BLUE, qtrue );
		}
		return;
	}

	if ( aliveA != level.roundAliveRed || aliveB != level.roundAliveBlue ) {
		level.roundAliveRed = aliveA;
		level.roundAliveBlue = aliveB;
		G_RoundUpdateConfigstring();
	}

	if ( totalA < 1 || totalB < 1 ) {
		level.roundState = ROUND_WAITING;
		level.roundStateTime = 0;
		level.roundWinner = -1;
		G_RoundUpdateConfigstring();
		return;
	}

	if ( aliveA == 0 && aliveB == 0 ) {
		G_RoundAwardWin( -1, qfalse );
		return;
	}
	if ( aliveA == 0 ) {
		G_RoundAwardWin( ( g_gametype.integer >= GT_TEAM ) ? TEAM_BLUE : duelistB, qfalse );
		return;
	}
	if ( aliveB == 0 ) {
		G_RoundAwardWin( ( g_gametype.integer >= GT_TEAM ) ? TEAM_RED : duelistA, qfalse );
		return;
	}

	if ( level.roundStateTime > 0 && level.time >= level.roundStateTime ) {
		if ( aliveA > aliveB ) {
			G_RoundAwardWin( ( g_gametype.integer >= GT_TEAM ) ? TEAM_RED : duelistA, qtrue );
		} else if ( aliveB > aliveA ) {
			G_RoundAwardWin( ( g_gametype.integer >= GT_TEAM ) ? TEAM_BLUE : duelistB, qtrue );
		} else if ( hpA > hpB ) {
			G_RoundAwardWin( ( g_gametype.integer >= GT_TEAM ) ? TEAM_RED : duelistA, qtrue );
		} else if ( hpB > hpA ) {
			G_RoundAwardWin( ( g_gametype.integer >= GT_TEAM ) ? TEAM_BLUE : duelistB, qtrue );
		} else {
			G_RoundAwardWin( -1, qtrue );
		}
	}
}

/*
==================
G_RoundInit
==================
*/
void G_RoundInit( void ) {
	level.roundNum = 0;
	level.roundStateTime = 0;
	level.roundWinner = -1;
	level.infectedLast = -1;
	level.infectedSpreadTime = 0;
	level.infectedSpreadWarned = qfalse;
	level.roundAliveRed = 0;
	level.roundAliveBlue = 0;
	level.roundState = G_Mode()->roundBased ? ROUND_WAITING : ROUND_NONE;
	G_RoundUpdateConfigstring();
}

/*
==================
G_RoundOnWarmupEnd

Called from G_WarmupEnd() once warmup finishes and scores are reset.
==================
*/
void G_RoundOnWarmupEnd( void ) {
	if ( !G_Mode()->roundBased ) {
		return;
	}
	if ( G_RoundHasEnoughPlayers() ) {
		G_RoundBeginNext( 1 );	// Round 1 countdown starts as soon as the ready countdown ends (QL)
	} else {
		level.roundState = ROUND_WAITING;
		level.roundNum = 0;
		level.roundStateTime = 0;
		level.roundWinner = -1;
		G_RoundUpdateConfigstring();
	}
}

/*
==================
G_RoundOnClientSpawn

Called at the end of ClientSpawn(). Players joining mid-round wait as
eliminated spectators until the next round; players spawning during
countdown can move but cannot fire until Fight.
==================
*/
void G_RoundOnClientSpawn( gentity_t *ent ) {
	if ( !G_Mode()->roundBased || level.warmupTime ) {
		if ( ent && ent->client ) {
			ent->client->rwaRoundStartSpawn = qfalse;	// RWA
		}
		return;
	}
	if ( !ent || !ent->client || ent->client->sess.sessionTeam == TEAM_SPECTATOR ) {
		if ( ent && ent->client ) {
			ent->client->rwaRoundStartSpawn = qfalse;	// RWA
		}
		return;
	}
	if ( ent->client->rwaThawSpawning ) {
		ent->client->rwaThawSpawning = qfalse;
		return;
	}
	// RWA: this spawn was deferred while the round was being set up.
	// Round 1 has no countdown, so the retry can happen after the round is active.
	if ( ent->client->rwaRoundStartSpawn ) {
		ent->client->rwaRoundStartSpawn = qfalse;
		return;
	}
	if ( G_Mode()->infected ) {
		return;
	}
	if ( level.roundState == ROUND_ACTIVE || level.roundState == ROUND_OVER ) {
		G_RoundEliminateClient( ent );
	}
	// RWA: no PM_FREEZE during the countdown: players move freely (QL style)
}

/*
==================
G_RoundOnClientDeath

Called from player_die() so round end triggers immediately on the
deciding kill without waiting for the death-cam beat.
==================
*/
void G_RoundOnClientDeath( gentity_t *ent ) {
	if ( !G_Mode()->roundBased || level.warmupTime ) {
		return;
	}
	if ( level.roundState != ROUND_ACTIVE ) {
		return;
	}
	if ( G_Mode()->infected && ent && ent->client ) {
		int clientNum = ent - g_entities;
		if ( ent->client->sess.sessionTeam == TEAM_BLUE ) {
			int remainingBlue;
			ent->client->sess.sessionTeam = TEAM_RED;
			ClientUserinfoChanged( clientNum );
			G_BroadcastServerCommand( -1, va( "print \"^1%s" S_COLOR_WHITE " was infected!\n\"", ent->client->pers.netname ) );
			{	// RWA: QL Infected announcer "Infected" (silent until recorded)
				gentity_t *te = G_TempEntity( vec3_origin, EV_GLOBAL_TEAM_SOUND );
				te->r.svFlags |= SVF_BROADCAST;
				te->s.eventParm = GTS_INFECTED;
			}
			trap_SendServerCommand( clientNum, "cp \"^1You are INFECTED!\n\"" );
			level.infectedSpreadTime = level.time;
			level.infectedSpreadWarned = qfalse;
			G_InfectedAwardSurvivalBonus();
			remainingBlue = TeamCount( -1, TEAM_BLUE );
			if ( remainingBlue == 0 ) {
				level.infectedLast = clientNum;
			}
		}
	}
	G_RoundCheckActiveEnd();
}

/*
==================
G_RoundOnClientDisconnect
==================
*/
void G_RoundOnClientDisconnect( gentity_t *ent ) {
	(void)ent;
	if ( !G_Mode()->roundBased || level.warmupTime ) {
		return;
	}
	if ( level.roundState == ROUND_ACTIVE ) {
		G_RoundCheckActiveEnd();
	}
}

/*
==================
G_RoundFrame

Per-frame round state machine tick, called from G_RunFrame().
==================
*/
void G_RoundFrame( void ) {
	int			i;
	gentity_t	*ent;
	gclient_t	*cl;

	if ( !G_Mode()->roundBased ) {
		return;
	}
	if ( level.intermissiontime || level.intermissionQueued ) {
		return;
	}
	if ( level.warmupTime != 0 ) {
		if ( level.roundState != ROUND_WAITING ) {
			level.roundState = ROUND_WAITING;
			level.roundStateTime = 0;
			level.roundWinner = -1;
			G_RoundUpdateConfigstring();
		}
		return;
	}

	switch ( level.roundState ) {
	case ROUND_WAITING:
		if ( G_RoundHasEnoughPlayers() ) {
			G_RoundBeginNext( level.roundNum + 1 );
		}
		break;

	case ROUND_COUNTDOWN:
		if ( !G_RoundHasEnoughPlayers() ) {
			for ( i = 0; i < level.maxclients; i++ ) {
				ent = &g_entities[ i ];
				cl = &level.clients[ i ];
				if ( ent->inuse && cl->pers.connected == CON_CONNECTED &&
					cl->sess.sessionTeam != TEAM_SPECTATOR && !cl->rwaEliminated ) {
					cl->ps.pm_type = PM_NORMAL;
				}
			}
			level.roundState = ROUND_WAITING;
			level.roundStateTime = 0;
			G_RoundUpdateConfigstring();
			break;
		}
		if ( level.time >= level.roundStateTime ) {
			G_RoundBeginActive();
		}
		break;

	case ROUND_ACTIVE:
		G_InfectedCheckSpread();
		G_RoundCheckActiveEnd();
		G_RoundLastStandingCheck();	// RWA: QL last-standing warning
		break;

	case ROUND_OVER:
		if ( level.time >= level.roundStateTime ) {
			if ( G_RoundHasEnoughPlayers() ) {
				G_RoundStartCountdown( level.roundNum + 1 );
			} else {
				level.roundState = ROUND_WAITING;
				level.roundStateTime = 0;
				G_RoundUpdateConfigstring();
			}
		}
		break;

	default:
		break;
	}
}
