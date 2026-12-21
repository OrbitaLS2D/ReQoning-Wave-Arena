/*
===========================================================================
ReQoning Wave Arena - ai_rwa_goal.c
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions

This file is part of ReQoning Wave Arena.

ReQoning Wave Arena is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

ReQoning Wave Arena is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with ReQoning Wave Arena; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/
// RWA: bot goals: utility scoring of items by need and travel time, major item respawn timing, pursuit and roaming
// RWA: clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#include "g_local.h"
#include "ai_rwa.h"

#define RWA_GOAL_RECHECK	700		// RWA: ms between goal re-evaluations (was 1500)
// RWA: anti-loiter: hanging within RWA_LOITER_RADIUS of one spot for RWA_LOITER_TIME
#define RWA_LOITER_RADIUS	200
#define RWA_LOITER_TIME		3500
#define RWA_LOITER_LEAVE	4000	// RWA: keep the leave-this-area goal this long
// RWA: timed items: only head out if it is back within this many seconds of arriving (was 2 + 4 * itemTiming)
#define RWA_TIMED_SLACK_BASE	1.0f
#define RWA_TIMED_SLACK_SKILL	1.5f

/*
==========================================================================
Level items
==========================================================================
*/

static qboolean RWA_IsMajor( gitem_t *item ) {
	switch ( item->giType ) {
	case IT_ARMOR:
		return item->quantity >= 50 ? qtrue : qfalse;
	case IT_HEALTH:
		return item->quantity >= 100 ? qtrue : qfalse;
	case IT_POWERUP:
	case IT_PERSISTANT_POWERUP:
		return qtrue;
	default:
		return qfalse;
	}
}

void RWA_LevelItemsInit( void ) {
	int			i;
	gentity_t	*ent;
	rwaItem_t	*it;

	rwaLevel.numItems = 0;
	for ( i = MAX_CLIENTS; i < level.num_entities && rwaLevel.numItems < RWA_MAX_ITEMS; i++ ) {
		ent = &g_entities[i];
		if ( !ent->inuse || !ent->item || ( ent->flags & FL_DROPPED_ITEM ) ) {
			continue;
		}
		if ( ent->item->giType == IT_TEAM ) {
			continue;	// RWA: flags belong to the team module
		}
		it = &rwaLevel.items[rwaLevel.numItems];
		it->ent = i;
		it->item = ent->item;
		VectorCopy( ent->s.origin, it->origin );
		it->areanum = RWA_AreaForPoint( it->origin );
		it->major = RWA_IsMajor( ent->item );
		if ( it->areanum <= 0 ) {
			continue;	// RWA: unreachable for AAS
		}
		rwaLevel.numItems++;
	}
}

int RWA_ItemIndexForEnt( int ent ) {
	int		i;

	for ( i = 0; i < rwaLevel.numItems; i++ ) {
		if ( rwaLevel.items[i].ent == ent ) {
			return i;
		}
	}
	return -1;
}

qboolean RWA_ItemPresent( int index ) {
	gentity_t	*ent;

	if ( index < 0 || index >= rwaLevel.numItems ) {
		return qfalse;
	}
	ent = &g_entities[rwaLevel.items[index].ent];
	if ( !ent->inuse || !ent->item ) {
		return qfalse;
	}
	if ( ( ent->s.eFlags & EF_NODRAW ) || ( ent->r.svFlags & SVF_NOCLIENT ) || !ent->r.linked ) {
		return qfalse;
	}
	return qtrue;
}

/*
==========================================================================
Item value (what this item is worth to this bot right now)
==========================================================================
*/

static float RWA_WeaponWorth( int w ) {
	switch ( w ) {
	case WP_ROCKET_LAUNCHER:	return 1.2f;
	case WP_LIGHTNING:			return 1.1f;
	case WP_RAILGUN:			return 1.1f;
	case WP_BFG:				return 1.3f;
	case WP_PLASMAGUN:			return 0.95f;
	case WP_CHAINGUN:			return 0.9f;
	case WP_SHOTGUN:			return 0.8f;
	case WP_NAILGUN:			return 0.8f;
	case WP_GRENADE_LAUNCHER:	return 0.55f;
	case WP_PROX_LAUNCHER:		return 0.45f;
	case WP_MACHINEGUN:			return 0.3f;
	default:					return 0.1f;
	}
}

float RWA_ItemValue( rwaBot_t *bs, gitem_t *item ) {
	gclient_t	*cl;
	int			health, armor, maxh, q;
	float		v;

	cl = g_entities[bs->client].client;
	health = cl->ps.stats[STAT_HEALTH];
	armor = cl->ps.stats[STAT_ARMOR];
	maxh = cl->ps.stats[STAT_MAX_HEALTH];
	if ( maxh <= 0 ) {
		maxh = 100;
	}
	q = item->quantity;
	switch ( item->giType ) {
	case IT_HEALTH:
		if ( q >= 100 ) {
			// RWA: mega is worth taking even healthy (denies it to others)
			v = 0.6f + ( 2 * maxh - health ) / 150.0f;
		} else if ( q <= 5 ) {
			v = ( health < 2 * maxh ) ? 0.08f : 0;
		} else if ( health >= maxh ) {
			v = 0;
		} else {
			v = ( ( q < maxh - health ) ? q : ( maxh - health ) ) / 60.0f;
		}
		v *= 1.0f + bs->caution * ( health < 60 ? 1.5f : 0.3f );
		return v;
	case IT_ARMOR:
		if ( armor >= 200 ) {
			return 0;
		}
		if ( q <= 5 ) {
			return 0.08f;
		}
		v = ( ( q < 200 - armor ) ? q : ( 200 - armor ) ) / 70.0f;
		if ( q >= 100 ) {
			v += 0.5f;
		}
		return v;
	case IT_WEAPON:
		if ( !RWA_HasWeapon( bs, item->giTag ) ) {
			return RWA_WeaponWorth( item->giTag ) * 1.2f;
		}
		return ( RWA_Ammo( bs, item->giTag ) < 10 ) ? 0.35f : 0.05f;
	case IT_AMMO:
		if ( !RWA_HasWeapon( bs, item->giTag ) ) {
			return 0.02f;
		}
		return ( RWA_Ammo( bs, item->giTag ) < 15 ) ? 0.4f * RWA_WeaponWorth( item->giTag ) : 0.06f;
	case IT_POWERUP:
		switch ( item->giTag ) {
		case PW_QUAD:		return 2.2f;
		case PW_BATTLESUIT:	return 1.6f;
		case PW_REGEN:		return 1.4f;
		case PW_HASTE:		return 1.0f;
		case PW_INVIS:		return 1.0f;
		case PW_FLIGHT:		return 0.7f;
		default:			return 0.8f;
		}
	case IT_PERSISTANT_POWERUP:
		return cl->ps.stats[STAT_PERSISTANT_POWERUP] ? 0 : 1.0f;
	case IT_HOLDABLE:
		return cl->ps.stats[STAT_HOLDABLE_ITEM] ? 0 : 0.6f;
	case IT_TEAM:
		if ( g_gametype.integer == GT_HARVESTER ) {
			return 0.9f;
		}
		return 0;
	default:
		return 0;
	}
}

/*
==========================================================================
Goal selection
==========================================================================
*/

void RWA_ClearGoal( rwaBot_t *bs ) {
	bs->goalType = RWA_GOAL_NONE;
	bs->goalEnt = -1;
	bs->goalItem = -1;
	bs->goalExpire = 0;
	memset( &bs->goal, 0, sizeof( bs->goal ) );
}

// RWA: restart the anti-loiter tracker here
void RWA_LoiterReset( rwaBot_t *bs ) {
	VectorCopy( bs->origin, bs->loiterPos );
	bs->loiterSince = level.time;
	bs->loiterUntil = 0;
}

static void RWA_StartGoal( rwaBot_t *bs, int type, bot_goal_t *goal, int ent, int item ) {
	qboolean	same;

	same = ( type == bs->goalType && ent == bs->goalEnt && item == bs->goalItem ) ? qtrue : qfalse;
	bs->goalType = type;
	bs->goal = *goal;
	bs->goalEnt = ent;
	bs->goalItem = item;
	if ( !same ) {
		bs->goalPicked = level.time;
		if ( type == RWA_GOAL_TIMED ) {
			bs->cntTimed++;
		}
	}
	bs->goalExpire = level.time + RWA_GOAL_RECHECK + (int)( RWA_Rand() * 200 );	// RWA: jitter 500 -> 200 ms
	bs->goalHealth = g_entities[bs->client].client->ps.stats[STAT_HEALTH]	// RWA: remember the stack for the damage re-check
		+ g_entities[bs->client].client->ps.stats[STAT_ARMOR];
}

// RWA: a teammate that is clearly closer and needs it more gets the item
static qboolean RWA_TeammateCloser( rwaBot_t *bs, vec3_t origin, float myDist ) {
	int			i;
	gentity_t	*ent;

	if ( !RWA_IsTeamGame() || bs->sk.teamSense < 0.5f ) {
		return qfalse;
	}
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		ent = &g_entities[i];
		if ( i == bs->client || !RWA_IsAlive( ent ) || !RWA_SameTeam( i, bs->client ) ) {
			continue;
		}
		if ( Distance( ent->client->ps.origin, origin ) < myDist * 0.5f && myDist > 300 ) {
			return qtrue;
		}
	}
	return qfalse;
}

// RWA: best item to go for, or -1. retreat favours health/armor away from danger
static float RWA_BestItem( rwaBot_t *bs, qboolean retreat, int *bestIndex, int *bestEnt, bot_goal_t *bestGoal, int *bestType ) {
	int			i, tt, wait;
	float		v, score, best, secs, slack, dEnemy, dMe;
	rwaItem_t	*it;
	gentity_t	*ent, *enemy;
	qboolean	present;
	bot_goal_t	g;

	best = 0;
	*bestIndex = -1;
	*bestEnt = -1;
	*bestType = RWA_GOAL_NONE;
	enemy = ( bs->enemy >= 0 && bs->enemy < MAX_CLIENTS && bs->enemyVisible ) ? &g_entities[bs->enemy] : NULL;
	slack = RWA_TIMED_SLACK_BASE + RWA_TIMED_SLACK_SKILL * bs->sk.itemTiming;	// RWA: 1.0..2.5 s (was 2..6 s): no early camping

	for ( i = 0; i < rwaLevel.numItems; i++ ) {
		it = &rwaLevel.items[i];
		if ( bs->avoidItem[i] > level.time ) {
			continue;
		}
		if ( G_Mode()->noPickups && it->item->giType != IT_TEAM ) {
			continue;
		}
		present = RWA_ItemPresent( i );
		wait = 0;
		if ( !present ) {
			// RWA: timed major items: head there just before they come back
			if ( !it->major || bs->itemTimer[i] <= 0 || bs->sk.itemTiming <= 0 ) {
				continue;
			}
			wait = bs->itemTimer[i] - level.time;
			if ( wait < -3000 ) {
				bs->itemTimer[i] = 0;	// RWA: guessed wrong; forget it
				continue;
			}
		}
		v = RWA_ItemValue( bs, it->item );
		if ( retreat && it->item->giType != IT_HEALTH && it->item->giType != IT_ARMOR ) {
			v *= 0.2f;
		} else if ( retreat ) {
			v *= 3.0f;
		}
		if ( v <= 0.02f ) {
			continue;
		}
		tt = RWA_TravelTime( bs, it->origin, it->areanum );
		if ( tt <= 0 ) {
			continue;
		}
		secs = tt / 100.0f;
		if ( !present ) {
			if ( wait / 1000.0f > secs + slack ) {
				continue;	// RWA: too early to go
			}
			v *= 1.1f;
		}
		dMe = Distance( bs->origin, it->origin );
		if ( RWA_TeammateCloser( bs, it->origin, dMe ) && !it->major ) {
			continue;
		}
		score = v / ( 1.0f + secs / ( 2.0f + 2.0f * bs->aggression ) );
		if ( enemy ) {
			dEnemy = Distance( enemy->client->ps.origin, it->origin );
			if ( retreat && dEnemy < dMe ) {
				score *= 0.3f;
			}
		}
		if ( i == bs->goalItem ) {
			score *= 1.2f;	// RWA: commitment
		}
		if ( score > best ) {
			best = score;
			*bestIndex = i;
			*bestEnt = it->ent;
			*bestType = present ? RWA_GOAL_ITEM : RWA_GOAL_TIMED;
		}
	}
	if ( *bestIndex >= 0 ) {
		it = &rwaLevel.items[*bestIndex];
		memset( bestGoal, 0, sizeof( *bestGoal ) );
		VectorCopy( it->origin, bestGoal->origin );
		bestGoal->areanum = it->areanum;
		VectorSet( bestGoal->mins, -8, -8, -8 );
		VectorSet( bestGoal->maxs, 8, 8, 8 );
		bestGoal->entitynum = it->ent;
		bestGoal->number = it->ent;
	}

	// RWA: dropped items (weapons, powerups, skulls) lying around
	for ( i = MAX_CLIENTS; i < level.num_entities; i++ ) {
		ent = &g_entities[i];
		if ( !ent->inuse || !ent->item || !( ent->flags & FL_DROPPED_ITEM ) ) {
			continue;
		}
		if ( ent->item->giType == IT_TEAM && g_gametype.integer != GT_HARVESTER ) {
			continue;
		}
		if ( Distance( ent->r.currentOrigin, bs->origin ) > 1200 ) {
			continue;
		}
		v = RWA_ItemValue( bs, ent->item );
		if ( ent->item->giType == IT_TEAM && ent->spawnflags == (int)RWA_Team( bs->client ) ) {
			v = 0.35f;	// RWA: own skull: picking it up denies the enemy
		}
		if ( retreat && ent->item->giType != IT_HEALTH && ent->item->giType != IT_ARMOR ) {
			v *= 0.2f;
		}
		if ( v <= 0.02f ) {
			continue;
		}
		if ( !RWA_SetGoal( &g, ent->r.currentOrigin, i ) ) {
			continue;
		}
		tt = RWA_TravelTime( bs, g.origin, g.areanum );
		if ( tt <= 0 ) {
			continue;
		}
		score = v / ( 1.0f + ( tt / 100.0f ) / 2.5f );
		if ( i == bs->goalEnt ) {
			score *= 1.2f;
		}
		if ( score > best ) {
			best = score;
			*bestIndex = -1;
			*bestEnt = i;
			*bestType = RWA_GOAL_ITEM;
			*bestGoal = g;
		}
	}
	return best;
}

static qboolean RWA_RoamGoal( rwaBot_t *bs, bot_goal_t *goal ) {
	int			i, n, tries;
	gentity_t	*spot;

	for ( tries = 0; tries < 8; tries++ ) {
		if ( rwaLevel.numItems > 0 && ( rand() & 1 ) ) {
			i = rand() % rwaLevel.numItems;
			if ( tries < 6 && Distance( rwaLevel.items[i].origin, bs->origin ) < 600 ) {
				continue;	// RWA: roam somewhere else, not a spot right next to us
			}
			if ( RWA_SetGoal( goal, rwaLevel.items[i].origin, -1 ) && RWA_TravelTime( bs, goal->origin, goal->areanum ) > 0 ) {
				return qtrue;
			}
			continue;
		}
		// RWA: a random deathmatch spawn point
		n = rand() % 16;
		spot = NULL;
		for ( i = 0; i <= n; i++ ) {
			spot = G_Find( spot, FOFS( classname ), "info_player_deathmatch" );
			if ( !spot ) {
				spot = G_Find( NULL, FOFS( classname ), "info_player_deathmatch" );
			}
		}
		if ( spot && tries < 6 && Distance( spot->s.origin, bs->origin ) < 600 ) {
			continue;	// RWA: roam somewhere else, not a spot right next to us
		}
		if ( spot && RWA_SetGoal( goal, spot->s.origin, -1 ) && RWA_TravelTime( bs, goal->origin, goal->areanum ) > 0 ) {
			return qtrue;
		}
	}
	return qfalse;
}

static qboolean RWA_GoalValid( rwaBot_t *bs ) {
	gentity_t	*ent;

	switch ( bs->goalType ) {
	case RWA_GOAL_NONE:
		return qfalse;
	case RWA_GOAL_ITEM:
		if ( bs->goalItem >= 0 ) {
			return RWA_ItemPresent( bs->goalItem );
		}
		if ( bs->goalEnt >= 0 ) {
			ent = &g_entities[bs->goalEnt];
			return ( ent->inuse && ent->item && ent->r.linked && !( ent->r.svFlags & SVF_NOCLIENT ) ) ? qtrue : qfalse;
		}
		return qfalse;
	case RWA_GOAL_TIMED:
		if ( RWA_ItemPresent( bs->goalItem ) ) {
			bs->goalType = RWA_GOAL_ITEM;	// RWA: it just came back: grab it
			return qtrue;
		}
		return ( bs->goalItem >= 0 && bs->itemTimer[bs->goalItem] > level.time - 3000 ) ? qtrue : qfalse;
	case RWA_GOAL_HUNT:
		return ( bs->enemy >= 0 && bs->enemy < MAX_CLIENTS ) ? qtrue : qfalse;
	default:
		return qtrue;
	}
}

/*
RWA_FightScore: RWA: how much this bot wants to go after its enemy right
now, on the same scale as RWA_BestItem. Reads the enemy's stack the way a
player does: better players track it closely, novices guess.
*/
static float RWA_FightScore( rwaBot_t *bs, float strength ) {
	gentity_t	*e;
	rwaMemory_t	*m;
	float		fresh, est, know, s, d, age;
	int			last;

	e = &g_entities[bs->enemy];
	if ( !RWA_IsAlive( e ) || RWA_IsFlagCarrier( bs->client ) ) {
		return 0;
	}
	m = &bs->mem[bs->enemy];
	if ( bs->enemyVisible ) {
		fresh = 1.0f;
		d = Distance( bs->origin, e->client->ps.origin );
	} else {
		last = ( m->lastSeen > m->lastHeard ) ? m->lastSeen : m->lastHeard;
		age = ( level.time - last ) / 1000.0f;
		fresh = 1.0f - age / ( bs->sk.memory + 0.01f );
		if ( fresh <= 0 ) {
			return 0;
		}
		d = Distance( bs->origin, m->pos );
	}
	est = ( e->client->ps.stats[STAT_HEALTH] + e->client->ps.stats[STAT_ARMOR] ) / 200.0f;
	know = 0.3f + 0.7f * bs->sk.itemTiming;
	est = est * know + 0.75f * ( 1.0f - know );
	s = 0.32f + 0.5f * bs->aggression + ( strength - est ) * 0.8f;	// RWA: keener to fight (was 0.2 + 0.45 * aggression)
	if ( bs->enemyVisible ) {
		s += 0.15f;
	}
	s *= fresh / ( 1.0f + d / 2500.0f );
	return RWA_Clamp( s, 0, 1.2f );
}

void RWA_GoalThink( rwaBot_t *bs ) {
	bot_goal_t	tgoal, igoal;
	int			tent, iindex, ient, itype;
	float		tprio, iscore, strength, d, fight;	// RWA: fight score
	qboolean	retreat, reached;
	qboolean	urgent;		// RWA: damage, new enemy, timed-item give-up or loitering: re-choose now
	int			health;
	gentity_t	*e;
	rwaMemory_t	*m;
	gclient_t	*cl;

	cl = g_entities[bs->client].client;
	urgent = qfalse;

	// RWA: arrived?
	reached = qfalse;
	if ( bs->goalType != RWA_GOAL_NONE && bs->goalType != RWA_GOAL_TIMED && bs->goalType != RWA_GOAL_TEAM ) {
		d = Distance( bs->origin, bs->goal.origin );
		if ( d < 36 || ( bs->goalType == RWA_GOAL_ROAM && d < 96 ) ) {
			reached = qtrue;
			if ( bs->goalItem >= 0 ) {
				bs->avoidItem[bs->goalItem] = level.time + 3000;
			}
		}
	}
	if ( bs->goalType == RWA_GOAL_TIMED && bs->goalItem >= 0 && bs->itemTimer[bs->goalItem] < level.time - 3000 ) {
		bs->itemTimer[bs->goalItem] = 0;
		reached = qtrue;
	}
	// RWA: never stand around on a timed item spot: if it is still more than 2.5 s
	// away once we are there, leave it alone for a while and go elsewhere
	if ( bs->goalType == RWA_GOAL_TIMED && bs->goalItem >= 0 && Distance( bs->origin, bs->goal.origin ) < 160
		&& bs->itemTimer[bs->goalItem] > level.time + 2500 ) {
		bs->avoidItem[bs->goalItem] = level.time + 8000;
		reached = qtrue;
	}

	// RWA: taking damage or picking up a new enemy: re-think the goal promptly
	health = cl->ps.stats[STAT_HEALTH] + cl->ps.stats[STAT_ARMOR];
	if ( health < bs->goalHealth - 10 ) {
		urgent = qtrue;
	}
	bs->goalHealth = health;
	if ( bs->enemy >= 0 && bs->enemySince != bs->seenEnemySince ) {
		bs->seenEnemySince = bs->enemySince;
		if ( bs->goalType != RWA_GOAL_HUNT && bs->goalType != RWA_GOAL_RETREAT ) {
			urgent = qtrue;
		}
	}

	tprio = 0;
	tent = -1;
	if ( RWA_IsTeamGame() ) {
		RWA_TeamThink( bs, &tgoal, &tent, &tprio );
		if ( bs->goalType == RWA_GOAL_TEAM && tprio > 0 ) {
			bs->goal = tgoal;	// RWA: moving objectives (carriers, teammates)
			bs->goalEnt = tent;
		}
	}
	if ( bs->goalType == RWA_GOAL_HUNT && bs->enemy >= 0 && bs->enemy < MAX_CLIENTS ) {
		m = &bs->mem[bs->enemy];
		if ( bs->enemyVisible ) {
			RWA_SetGoal( &bs->goal, g_entities[bs->enemy].client->ps.origin, -1 );
		} else {
			RWA_SetGoal( &bs->goal, m->pos, -1 );
		}
	}

	// RWA: anti-loiter: track how long we stay within one small area
	if ( bs->loiterSince == 0 || Distance( bs->origin, bs->loiterPos ) > RWA_LOITER_RADIUS ) {
		VectorCopy( bs->origin, bs->loiterPos );
		bs->loiterSince = level.time;
	}
	if ( bs->loiterUntil && level.time < bs->loiterUntil && bs->goalType == RWA_GOAL_ROAM && !bs->enemyVisible
		&& Distance( bs->origin, bs->goal.origin ) > 96 ) {	// RWA: until it gets there	// RWA: an enemy in sight ends the leave-early
		return;		// RWA: on the way out of the old area: keep going
	}
	bs->loiterUntil = 0;
	if ( level.time - bs->loiterSince > RWA_LOITER_TIME && !RWA_IsFlagCarrier( bs->client )
		&& !( bs->order == RWA_ORDER_CAMP && level.time < bs->orderUntil ) ) {
		qboolean	closeFight;
		closeFight = qfalse;
		// RWA: an active close-range fight is fine; a stale standoff is not
		if ( bs->enemyVisible && bs->enemy >= 0 && bs->enemy < MAX_CLIENTS
			&& Distance( bs->origin, g_entities[bs->enemy].client->ps.origin ) < 600
			&& level.time - bs->enemySince < 6000 ) {
			closeFight = qtrue;
		}
		if ( !closeFight && tprio < 2.0f && RWA_RoamGoal( bs, &tgoal ) ) {
			if ( bs->goalItem >= 0 ) {
				bs->avoidItem[bs->goalItem] = level.time + 8000;
			}
			RWA_StartGoal( bs, RWA_GOAL_ROAM, &tgoal, -1, -1 );
			bs->loiterUntil = level.time + RWA_LOITER_LEAVE;
			VectorCopy( bs->origin, bs->loiterPos );
			bs->loiterSince = level.time;
			return;
		}
		if ( closeFight ) {
			bs->loiterSince = level.time;	// RWA: fighting up close: not loitering
		}
	}


	if ( !reached && !urgent && RWA_GoalValid( bs ) && level.time < bs->goalExpire ) {
		return;
	}

	strength = RWA_Strength( bs );
	retreat = ( bs->enemyVisible && bs->enemy < MAX_CLIENTS && strength < 0.18f + 0.18f * bs->caution ) ? qtrue : qfalse;	// RWA: retreat later (was 0.25 + 0.25 * caution)
	iscore = RWA_BestItem( bs, retreat, &iindex, &ient, &igoal, &itype );

	// RWA: urgent team jobs (carry the flag home, return our flag, ...) win
	if ( tprio >= 2.0f || ( tprio > 0 && tprio * 0.5f >= iscore ) ) {
		RWA_StartGoal( bs, RWA_GOAL_TEAM, &tgoal, tent, -1 );
		return;
	}
	if ( retreat && iindex >= 0 ) {
		RWA_StartGoal( bs, RWA_GOAL_RETREAT, &igoal, ient, iindex );
		return;
	}
	// RWA: fight or collect: with the stack (or the nerve) keep pressure on
	// the enemy instead of drifting off to small items; big items still win
	if ( !retreat && bs->enemy >= 0 && bs->enemy < MAX_CLIENTS ) {
		fight = RWA_FightScore( bs, strength );
		if ( fight > iscore && fight > tprio * 0.6f ) {
			e = &g_entities[bs->enemy];
			if ( RWA_SetGoal( &tgoal, bs->enemyVisible ? e->client->ps.origin : bs->mem[bs->enemy].pos, -1 ) ) {
				RWA_StartGoal( bs, RWA_GOAL_HUNT, &tgoal, bs->enemy, -1 );
				bs->cntHunt++;	// RWA: bot_report counter
				return;
			}
		}
	}
	if ( ient >= 0 && iscore > 0.05f ) {
		RWA_StartGoal( bs, itype, &igoal, ient, iindex );
		return;
	}
	if ( tprio > 0 ) {
		RWA_StartGoal( bs, RWA_GOAL_TEAM, &tgoal, tent, -1 );
		return;
	}
	// RWA: pursue a remembered enemy if we feel strong enough
	if ( bs->enemy >= 0 && bs->enemy < MAX_CLIENTS && !bs->enemyVisible && strength > 0.45f - 0.3f * bs->aggression ) {
		m = &bs->mem[bs->enemy];
		if ( RWA_SetGoal( &tgoal, m->pos, -1 ) ) {
			RWA_StartGoal( bs, RWA_GOAL_HUNT, &tgoal, -1, -1 );
			return;
		}
	}
	// RWA: investigate a recent noise
	if ( bs->alertTime && level.time - bs->alertTime < 3000 && strength > 0.5f && bs->aggression > 0.3f ) {
		if ( RWA_SetGoal( &tgoal, bs->alertPos, -1 ) ) {
			RWA_StartGoal( bs, RWA_GOAL_ROAM, &tgoal, -1, -1 );
			return;
		}
	}
	if ( bs->goalType == RWA_GOAL_ROAM && !reached && level.time < bs->goalPicked + 8000 ) {	// RWA: roam goal kept at most 8 s (was 15 s)
		bs->goalExpire = level.time + RWA_GOAL_RECHECK;
		return;
	}
	if ( RWA_RoamGoal( bs, &tgoal ) ) {
		RWA_StartGoal( bs, RWA_GOAL_ROAM, &tgoal, -1, -1 );
		return;
	}
	RWA_ClearGoal( bs );
}
