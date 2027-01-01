/*
===========================================================================
ReQoning Wave Arena - ai_rwa_team.c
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
// bot teamplay: roles, CTF / One Flag / Overload / Harvester objectives, TDM support, team orders
// clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#include "g_local.h"
#include "ai_rwa.h"

#define RWA_ORDER_TIME		120000	// orders last two minutes
#define RWA_ROLE_RECHECK	6000

// RWA: team tasks and callouts (defined at the end of this file)
static int		rwaTaskTeam[TEAM_NUM_TEAMS];
static int		rwaTaskUntil[TEAM_NUM_TEAMS];
static qboolean RWA_TeamBroadcast( rwaBot_t *bs, int sender, const char *msg );
static const char *RWA_TaskName( rwaBot_t *bs );

static int RWA_EnemyTeam( int team ) {
	return ( team == TEAM_RED ) ? TEAM_BLUE : TEAM_RED;
}

static int RWA_FlagPowerup( int team ) {
	if ( team == TEAM_RED ) {
		return PW_REDFLAG;
	}
	if ( team == TEAM_BLUE ) {
		return PW_BLUEFLAG;
	}
	return PW_NEUTRALFLAG;
}

qboolean RWA_IsFlagCarrier( int client ) {
	gclient_t	*cl;

	if ( client < 0 || client >= MAX_CLIENTS || !g_entities[client].client ) {
		return qfalse;
	}
	cl = g_entities[client].client;
	return ( cl->ps.powerups[PW_REDFLAG] || cl->ps.powerups[PW_BLUEFLAG] || cl->ps.powerups[PW_NEUTRALFLAG] ) ? qtrue : qfalse;
}

/*
==========================================================================
Level setup
==========================================================================
*/

static void RWA_SetBase( int team, vec3_t origin ) {
	VectorCopy( origin, rwaLevel.basePos[team] );
	rwaLevel.baseArea[team] = RWA_AreaForPoint( origin );
	rwaLevel.haveBase[team] = ( rwaLevel.baseArea[team] > 0 ) ? qtrue : qfalse;
}

void RWA_TeamLevelInit( void ) {
	gentity_t	*ent, *marker;
	int			i, t;
	static const char *flagNames[3] = { "team_CTF_neutralflag", "team_CTF_redflag", "team_CTF_blueflag" };
	static const char *obeliskNames[3] = { "team_neutralobelisk", "team_redobelisk", "team_blueobelisk" };

	for ( t = 0; t < TEAM_NUM_TEAMS; t++ ) {
		rwaLevel.flagBase[t] = -1;
		rwaLevel.obelisk[t] = -1;
		rwaLevel.haveBase[t] = qfalse;
	}
	rwaLevel.haveCenter = qfalse;
	for ( t = 0; t < 3; t++ ) {
		ent = NULL;
		while ( ( ent = G_Find( ent, FOFS( classname ), flagNames[t] ) ) != NULL ) {
			if ( ent->flags & FL_DROPPED_ITEM ) {
				continue;
			}
			rwaLevel.flagBase[t] = ent - g_entities;
			if ( t == 0 ) {
				VectorCopy( ent->s.origin, rwaLevel.centerPos );
				rwaLevel.centerArea = RWA_AreaForPoint( ent->s.origin );
				rwaLevel.haveCenter = qtrue;
			} else {
				RWA_SetBase( t, ent->s.origin );
			}
			break;
		}
		marker = G_Find( NULL, FOFS( classname ), obeliskNames[t] );
		if ( marker ) {
			if ( t == 0 ) {
				VectorCopy( marker->s.origin, rwaLevel.centerPos );
				rwaLevel.centerArea = RWA_AreaForPoint( marker->s.origin );
				rwaLevel.haveCenter = qtrue;
			} else if ( g_gametype.integer == GT_OBELISK || g_gametype.integer == GT_HARVESTER ) {
				RWA_SetBase( t, marker->s.origin );
			}
			for ( i = MAX_CLIENTS; i < level.num_entities; i++ ) {
				ent = &g_entities[i];
				if ( ent->inuse && ent->activator == marker && ent->takedamage ) {
					rwaLevel.obelisk[t] = i;
					break;
				}
			}
		}
	}
}

/*
==========================================================================
Flag state
==========================================================================
*/

// client carrying this team's flag, or -1
static int RWA_FlagCarrier( int flagTeam ) {
	int		i, pw;

	pw = RWA_FlagPowerup( flagTeam );
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( RWA_IsAlive( &g_entities[i] ) && g_entities[i].client->ps.powerups[pw] ) {
			return i;
		}
	}
	return -1;
}

// dropped flag entity of this team, or -1
static int RWA_DroppedFlag( int flagTeam ) {
	int			i, pw;
	gentity_t	*ent;

	pw = RWA_FlagPowerup( flagTeam );
	for ( i = MAX_CLIENTS; i < level.num_entities; i++ ) {
		ent = &g_entities[i];
		if ( ent->inuse && ent->item && ( ent->flags & FL_DROPPED_ITEM ) && ent->item->giType == IT_TEAM
			&& ent->item->giTag == pw ) {
			return i;
		}
	}
	return -1;
}

static qboolean RWA_FlagAtBase( int flagTeam ) {
	gentity_t	*ent;

	if ( rwaLevel.flagBase[flagTeam] < 0 ) {
		return qfalse;
	}
	ent = &g_entities[rwaLevel.flagBase[flagTeam]];
	return ( ent->inuse && !( ent->r.svFlags & SVF_NOCLIENT ) && !( ent->s.eFlags & EF_NODRAW ) ) ? qtrue : qfalse;
}

int RWA_ObjectiveTarget( rwaBot_t *bs ) {
	int			t, o;
	gentity_t	*ent;

	if ( g_gametype.integer != GT_OBELISK ) {
		return -1;
	}
	t = RWA_EnemyTeam( RWA_Team( bs->client ) );
	o = rwaLevel.obelisk[t];
	if ( o < 0 ) {
		return -1;
	}
	ent = &g_entities[o];
	if ( !ent->inuse || !ent->takedamage || ent->health <= 0 ) {
		return -1;
	}
	if ( Distance( bs->origin, ent->r.currentOrigin ) > 1600 ) {
		return -1;
	}
	return o;
}

/*
==========================================================================
Roles
==========================================================================
*/

static void RWA_AssignRole( rwaBot_t *bs ) {
	int		i, n, bots, index, defenders, team, humanTask;
	gentity_t *ent;

	if ( bs->order == RWA_ORDER_DEFEND && level.time < bs->orderUntil ) {
		bs->role = RWA_ROLE_DEFEND;
		return;
	}
	if ( bs->order == RWA_ORDER_ATTACK && level.time < bs->orderUntil ) {
		bs->role = RWA_ROLE_ATTACK;
		return;
	}
	if ( bs->role != RWA_ROLE_NONE && level.time < bs->roleTime ) {
		return;
	}
	bs->roleTime = level.time + RWA_ROLE_RECHECK;
	team = RWA_Team( bs->client );
	n = 0;
	bots = 0;
	index = 0;
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		ent = &g_entities[i];
		if ( !ent->inuse || !ent->client || ent->client->pers.connected != CON_CONNECTED
			|| (int)ent->client->sess.sessionTeam != team ) {
			continue;
		}
		n++;
		if ( ent->r.svFlags & SVF_BOT ) {
			if ( i == bs->client ) {
				index = bots;
			}
			bots++;
		}
	}
	// RWA: a human teammate's task shifts the bots (taskOffense: more bots defend, taskDefense: more attack)
	humanTask = TEAMTASK_NONE;
	if ( ( team == TEAM_RED || team == TEAM_BLUE ) && level.time < rwaTaskUntil[team] ) {
		humanTask = rwaTaskTeam[team];
	}
	// about a third defends; one midfielder on bigger teams; the rest attack
	if ( n <= 1 ) {
		defenders = 0;
	} else if ( n <= 3 ) {
		defenders = 1;
	} else {
		defenders = ( n + 1 ) / 3;
	}
	if ( humanTask == TEAMTASK_OFFENSE && defenders < bots ) {
		defenders++;
	} else if ( humanTask == TEAMTASK_DEFENSE && defenders > 0 ) {
		defenders--;
	}
	if ( index < defenders ) {
		bs->role = RWA_ROLE_DEFEND;
	} else if ( n >= 4 && index == defenders ) {
		bs->role = RWA_ROLE_SUPPORT;
	} else {
		bs->role = RWA_ROLE_ATTACK;
	}
}

/*
==========================================================================
Objectives
==========================================================================
*/

static qboolean RWA_GoalAt( bot_goal_t *goal, vec3_t origin, int ent ) {
	return RWA_SetGoal( goal, origin, ent );
}

// a spot near our base to guard (changes now and then)
static qboolean RWA_GuardGoal( rwaBot_t *bs, int team, bot_goal_t *goal, float *prio ) {
	int		i, tries;
	float	d;

	if ( !rwaLevel.haveBase[team] ) {
		return qfalse;
	}
	d = Distance( bs->origin, rwaLevel.basePos[team] );
	if ( d > 700 ) {
		*prio = 1.2f;
		return RWA_GoalAt( goal, rwaLevel.basePos[team], -1 );
	}
	// close to base: drift between nearby spots instead of standing still
	*prio = 0.4f + 0.4f * bs->camper;
	if ( bs->orderPos[0] == 0 && bs->orderPos[1] == 0 ) {
		VectorCopy( rwaLevel.basePos[team], bs->orderPos );
	}
	if ( ( level.time / 4000 + bs->client ) % 3 == 0 ) {
		for ( tries = 0; tries < 4 && rwaLevel.numItems > 0; tries++ ) {
			i = rand() % rwaLevel.numItems;
			if ( Distance( rwaLevel.items[i].origin, rwaLevel.basePos[team] ) < 650 ) {
				VectorCopy( rwaLevel.items[i].origin, bs->orderPos );
				break;
			}
		}
	}
	if ( Distance( bs->orderPos, rwaLevel.basePos[team] ) > 700 ) {
		VectorCopy( rwaLevel.basePos[team], bs->orderPos );
	}
	return RWA_GoalAt( goal, bs->orderPos, -1 );
}

static qboolean RWA_ChaseCarrier( rwaBot_t *bs, int carrier, int fallbackTeam, bot_goal_t *goal, float *prio, float base ) {
	rwaMemory_t	*m;

	m = &bs->mem[carrier];
	if ( m->visible || level.time - m->lastSeen < 4000 || level.time - m->lastHeard < 2000 ) {
		*prio = base;
		return RWA_GoalAt( goal, m->visible ? g_entities[carrier].client->ps.origin : m->pos, carrier );
	}
	// carriers run home: cut them off there
	if ( rwaLevel.haveBase[fallbackTeam] ) {
		*prio = base * 0.8f;
		return RWA_GoalAt( goal, rwaLevel.basePos[fallbackTeam], -1 );
	}
	return qfalse;
}

static qboolean RWA_CTFThink( rwaBot_t *bs, bot_goal_t *goal, int *goalEnt, float *prio ) {
	int		team, enemy, carrier, dropped, mate;
	float	str;

	team = RWA_Team( bs->client );
	enemy = RWA_EnemyTeam( team );
	str = RWA_Strength( bs );

	// I have their flag: go home
	if ( g_entities[bs->client].client->ps.powerups[RWA_FlagPowerup( enemy )] ) {
		*prio = 3.0f;
		return RWA_GoalAt( goal, rwaLevel.basePos[team], -1 );
	}
	// our flag is lying around: return it
	dropped = RWA_DroppedFlag( team );
	if ( dropped >= 0 && ( bs->role != RWA_ROLE_ATTACK || Distance( bs->origin, g_entities[dropped].r.currentOrigin ) < 1500
		|| ( bs->order == RWA_ORDER_RETURN && level.time < bs->orderUntil ) ) ) {
		*prio = 2.5f;
		*goalEnt = dropped;
		return RWA_GoalAt( goal, g_entities[dropped].r.currentOrigin, dropped );
	}
	// our flag is being carried off: chase (attackers keep pushing)
	carrier = RWA_FlagCarrier( team );
	if ( carrier >= 0 && ( bs->role != RWA_ROLE_ATTACK || ( bs->order == RWA_ORDER_RETURN && level.time < bs->orderUntil ) ) ) {
		if ( RWA_ChaseCarrier( bs, carrier, enemy, goal, prio, 2.2f ) ) {
			*goalEnt = carrier;
			return qtrue;
		}
	}
	// a teammate has their flag: escort
	mate = RWA_FlagCarrier( enemy );
	if ( mate >= 0 && mate != bs->client ) {
		if ( bs->role == RWA_ROLE_SUPPORT || ( bs->order == RWA_ORDER_ESCORT && level.time < bs->orderUntil )
			|| ( bs->role == RWA_ROLE_ATTACK && Distance( bs->origin, g_entities[mate].client->ps.origin ) < 900 ) ) {
			*prio = 1.6f;
			*goalEnt = mate;
			return RWA_GoalAt( goal, g_entities[mate].client->ps.origin, mate );
		}
	}
	if ( bs->role == RWA_ROLE_DEFEND ) {
		return RWA_GuardGoal( bs, team, goal, prio );
	}
	// go get their flag
	dropped = RWA_DroppedFlag( enemy );
	if ( dropped >= 0 && ( bs->role == RWA_ROLE_ATTACK || Distance( bs->origin, g_entities[dropped].r.currentOrigin ) < 1200 ) ) {
		*prio = 2.0f;
		*goalEnt = dropped;
		return RWA_GoalAt( goal, g_entities[dropped].r.currentOrigin, dropped );
	}
	if ( mate < 0 && RWA_FlagAtBase( enemy ) && rwaLevel.haveBase[enemy] ) {
		if ( bs->role == RWA_ROLE_ATTACK ) {
			*prio = ( str > 0.45f ) ? 1.6f : 0.6f;
			return RWA_GoalAt( goal, rwaLevel.basePos[enemy], rwaLevel.flagBase[enemy] );
		}
	}
	// support holds the middle between the bases
	if ( bs->role == RWA_ROLE_SUPPORT && rwaLevel.haveBase[team] && rwaLevel.haveBase[enemy] ) {
		vec3_t	mid;
		VectorAdd( rwaLevel.basePos[team], rwaLevel.basePos[enemy], mid );
		VectorScale( mid, 0.5f, mid );
		*prio = 0.5f;
		return RWA_GoalAt( goal, mid, -1 );
	}
	return qfalse;
}

static qboolean RWA_OneFlagThink( rwaBot_t *bs, bot_goal_t *goal, int *goalEnt, float *prio ) {
	int		team, enemy, carrier, dropped;

	team = RWA_Team( bs->client );
	enemy = RWA_EnemyTeam( team );
	if ( g_entities[bs->client].client->ps.powerups[PW_NEUTRALFLAG] ) {
		*prio = 3.0f;
		return RWA_GoalAt( goal, rwaLevel.basePos[enemy], -1 );
	}
	carrier = RWA_FlagCarrier( TEAM_FREE );
	if ( carrier >= 0 ) {
		if ( RWA_SameTeam( carrier, bs->client ) ) {
			if ( bs->role != RWA_ROLE_DEFEND ) {
				*prio = 1.6f;
				*goalEnt = carrier;
				return RWA_GoalAt( goal, g_entities[carrier].client->ps.origin, carrier );
			}
		} else if ( bs->role != RWA_ROLE_DEFEND ) {
			if ( RWA_ChaseCarrier( bs, carrier, team, goal, prio, 2.0f ) ) {
				*goalEnt = carrier;
				return qtrue;
			}
		}
		return RWA_GuardGoal( bs, team, goal, prio );
	}
	if ( bs->role == RWA_ROLE_DEFEND ) {
		return RWA_GuardGoal( bs, team, goal, prio );
	}
	dropped = RWA_DroppedFlag( TEAM_FREE );
	if ( dropped >= 0 ) {
		*prio = 2.0f;
		*goalEnt = dropped;
		return RWA_GoalAt( goal, g_entities[dropped].r.currentOrigin, dropped );
	}
	if ( rwaLevel.haveCenter ) {
		*prio = 1.6f;
		return RWA_GoalAt( goal, rwaLevel.centerPos, rwaLevel.flagBase[TEAM_FREE] );
	}
	return qfalse;
}

static qboolean RWA_ObeliskThink( rwaBot_t *bs, bot_goal_t *goal, int *goalEnt, float *prio ) {
	int		team, enemy;

	team = RWA_Team( bs->client );
	enemy = RWA_EnemyTeam( team );
	if ( bs->role == RWA_ROLE_DEFEND ) {
		return RWA_GuardGoal( bs, team, goal, prio );
	}
	if ( !rwaLevel.haveBase[enemy] ) {
		return qfalse;
	}
	*prio = ( RWA_Strength( bs ) > 0.45f ) ? 1.5f : 0.6f;
	*goalEnt = rwaLevel.obelisk[enemy];
	return RWA_GoalAt( goal, rwaLevel.basePos[enemy], -1 );
}

static qboolean RWA_HarvesterThink( rwaBot_t *bs, bot_goal_t *goal, int *goalEnt, float *prio ) {
	int		team, enemy, skulls;

	team = RWA_Team( bs->client );
	enemy = RWA_EnemyTeam( team );
	skulls = g_entities[bs->client].client->ps.generic1;
	// bank skulls at the enemy obelisk
	if ( skulls > 0 && rwaLevel.haveBase[enemy]
		&& ( skulls >= 2 + (int)( 3 * bs->aggression ) || Distance( bs->origin, rwaLevel.basePos[enemy] ) < 1200 ) ) {
		*prio = 2.2f;
		return RWA_GoalAt( goal, rwaLevel.basePos[enemy], -1 );
	}
	if ( bs->role == RWA_ROLE_DEFEND ) {
		return RWA_GuardGoal( bs, team, goal, prio );
	}
	// skulls appear at the center: hang around there (item goals pick them up)
	if ( rwaLevel.haveCenter && Distance( bs->origin, rwaLevel.centerPos ) > 500 ) {
		*prio = 0.9f;
		return RWA_GoalAt( goal, rwaLevel.centerPos, -1 );
	}
	(void)goalEnt;
	return qfalse;
}

// Freeze Tag: seek and stand by the nearest frozen teammate to thaw them
static qboolean RWA_FreezeThink( rwaBot_t *bs, bot_goal_t *goal, int *goalEnt, float *prio ) {
	int			i, best;
	float		d, bestd;
	gentity_t	*ent;
	qboolean	enemyClose;

	best = -1;
	bestd = 99999.0f;
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( i == bs->client ) {
			continue;
		}
		ent = &g_entities[i];
		if ( !ent->inuse || !ent->client || ent->client->pers.connected != CON_CONNECTED ) {
			continue;
		}
		if ( !ent->client->rwaFrozen || !RWA_SameTeam( i, bs->client ) ) {
			continue;
		}
		d = Distance( bs->origin, ent->client->ps.origin );
		if ( d < bestd ) {
			bestd = d;
			best = i;
		}
	}
	if ( best < 0 ) {
		return qfalse;
	}
	enemyClose = ( bs->enemyVisible && bs->enemy >= 0 && bs->enemy < MAX_CLIENTS &&
		Distance( bs->origin, g_entities[bs->enemy].client->ps.origin ) < 450.0f ) ? qtrue : qfalse;
	*prio = enemyClose ? 1.4f : 2.4f;
	*goalEnt = best;
	return RWA_GoalAt( goal, g_entities[best].client->ps.origin, best );
}

// TDM: go help a teammate who is fighting nearby, stay loosely grouped
static qboolean RWA_TDMThink( rwaBot_t *bs, bot_goal_t *goal, int *goalEnt, float *prio ) {
	int			seq, first, best, i;
	rwaSound_t	*s;
	float		d, bestd;
	gentity_t	*ent;

	if ( bs->enemyVisible ) {
		return qfalse;
	}
	best = -1;
	bestd = 1400 * bs->sk.teamSense + 200;
	first = rwaLevel.soundSeq - RWA_MAX_SOUNDS;
	if ( first < 0 ) {
		first = 0;
	}
	for ( seq = first; seq < rwaLevel.soundSeq; seq++ ) {
		s = &rwaLevel.sounds[seq % RWA_MAX_SOUNDS];
		if ( s->type != RWA_SND_FIRE || level.time - s->time > 2000 || s->source < 0 || s->source == bs->client
			|| s->source >= MAX_CLIENTS || !RWA_SameTeam( s->source, bs->client ) ) {
			continue;
		}
		d = Distance( s->origin, bs->origin );
		if ( d < bestd && d > 250 ) {
			bestd = d;
			best = s->source;
		}
	}
	if ( best >= 0 && RWA_IsAlive( &g_entities[best] ) ) {
		*prio = 0.9f * bs->sk.teamSense + 0.2f * bs->aggression;
		*goalEnt = best;
		return RWA_GoalAt( goal, g_entities[best].client->ps.origin, best );
	}
	// cautious bots drift toward the nearest teammate
	if ( bs->caution > 0.55f ) {
		best = -1;
		bestd = 99999;
		for ( i = 0; i < MAX_CLIENTS; i++ ) {
			ent = &g_entities[i];
			if ( i == bs->client || !RWA_IsAlive( ent ) || !RWA_SameTeam( i, bs->client ) ) {
				continue;
			}
			d = Distance( ent->client->ps.origin, bs->origin );
			if ( d < bestd ) {
				bestd = d;
				best = i;
			}
		}
		if ( best >= 0 && bestd > 700 ) {
			*prio = 0.3f;
			*goalEnt = best;
			return RWA_GoalAt( goal, g_entities[best].client->ps.origin, best );
		}
	}
	return qfalse;
}

void RWA_TeamThink( rwaBot_t *bs, bot_goal_t *goal, int *goalEnt, float *prio ) {
	gentity_t	*t;
	rwaMemory_t	*m;
	qboolean	ok;

	*prio = 0;
	*goalEnt = -1;
	ok = qfalse;
	memset( goal, 0, sizeof( *goal ) );
	if ( bs->order != RWA_ORDER_NONE && level.time > bs->orderUntil ) {
		bs->order = RWA_ORDER_NONE;
		bs->roleTime = 0;
	}
	RWA_AssignRole( bs );

	// RWA: a patrol order roams the map instead of taking a team objective
	if ( bs->order == RWA_ORDER_PATROL && level.time < bs->orderUntil ) {
		return;
	}

	// personal orders first
	switch ( bs->order ) {
	case RWA_ORDER_FOLLOW:
		t = ( bs->orderTarget >= 0 && bs->orderTarget < MAX_CLIENTS ) ? &g_entities[bs->orderTarget] : NULL;
		if ( t && RWA_IsAlive( t ) && RWA_SameTeam( bs->orderTarget, bs->client ) ) {
			*prio = 1.3f;
			*goalEnt = bs->orderTarget;
			if ( RWA_GoalAt( goal, t->client->ps.origin, bs->orderTarget ) ) {
				return;
			}
		}
		break;
	case RWA_ORDER_CAMP:
		*prio = 1.4f;
		if ( RWA_GoalAt( goal, bs->orderPos, -1 ) ) {
			return;
		}
		break;
	case RWA_ORDER_GETITEM:
		if ( bs->orderTarget >= 0 && bs->orderTarget < rwaLevel.numItems && RWA_ItemPresent( bs->orderTarget ) ) {
			*prio = 1.5f;
			*goalEnt = rwaLevel.items[bs->orderTarget].ent;
			if ( RWA_GoalAt( goal, rwaLevel.items[bs->orderTarget].origin, *goalEnt ) ) {
				return;
			}
		}
		bs->order = RWA_ORDER_NONE;
		break;
	case RWA_ORDER_HUNT:
		if ( bs->orderTarget >= 0 && bs->orderTarget < MAX_CLIENTS && RWA_IsAlive( &g_entities[bs->orderTarget] ) ) {
			m = &bs->mem[bs->orderTarget];
			if ( m->lastSeen || m->lastHeard ) {
				*prio = 1.0f;
				if ( RWA_GoalAt( goal, m->pos, -1 ) ) {
					return;
				}
			}
		}
		break;
	default:
		break;
	}
	*prio = 0;
	*goalEnt = -1;

	if ( G_Mode()->freeze ) {
		ok = RWA_FreezeThink( bs, goal, goalEnt, prio );
		if ( ok ) {
			return;
		}
	}

	switch ( g_gametype.integer ) {
	case GT_CTF:
		ok = RWA_CTFThink( bs, goal, goalEnt, prio );
		break;
	case GT_1FCTF:
		ok = RWA_OneFlagThink( bs, goal, goalEnt, prio );
		break;
	case GT_OBELISK:
		ok = RWA_ObeliskThink( bs, goal, goalEnt, prio );
		break;
	case GT_HARVESTER:
		ok = RWA_HarvesterThink( bs, goal, goalEnt, prio );
		break;
	case GT_TEAM:
		ok = RWA_TDMThink( bs, goal, goalEnt, prio );
		break;
	default:
		break;
	}
	if ( !ok || goal->areanum <= 0 ) {
		*prio = 0;
		*goalEnt = -1;
	}
}

/*
==========================================================================
Orders from teammates
==========================================================================
*/

static int RWA_FindClient( const char *name, int sender ) {
	int		i;
	char	buf[MAX_NETNAME];

	if ( !Q_stricmp( name, "me" ) || !name[0] ) {
		return sender;
	}
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( !g_entities[i].inuse || !g_entities[i].client || g_entities[i].client->pers.connected != CON_CONNECTED ) {
			continue;
		}
		RWA_Name( i, buf, sizeof( buf ) );
		if ( !Q_stricmpn( buf, name, strlen( buf ) ) || !Q_stricmp( buf, name ) ) {
			return i;
		}
	}
	return -1;
}

static int RWA_FindItemByName( const char *name ) {
	int		i;
	char	buf[64];

	for ( i = 0; i < rwaLevel.numItems; i++ ) {
		Q_strncpyz( buf, rwaLevel.items[i].item->pickup_name, sizeof( buf ) );
		Q_strlwr( buf );
		if ( strstr( buf, name ) || strstr( name, buf ) ) {
			return i;
		}
	}
	return -1;
}

static void RWA_Ack( rwaBot_t *bs, const char *text ) {
	if ( level.time - bs->lastTeamSay < 3000 ) {
		return;
	}
	bs->lastTeamSay = level.time;
	RWA_Say( bs, text, qtrue );
}

static void RWA_SetOrder( rwaBot_t *bs, int order, int target, int sender, const char *ack ) {
	bs->order = order;
	bs->orderTarget = target;
	bs->orderFrom = sender;
	bs->orderUntil = level.time + RWA_ORDER_TIME;
	bs->roleTime = 0;
	bs->goalExpire = 0;		// re-plan right away
	if ( ack ) {
		RWA_Ack( bs, ack );
	}
}

void RWA_TeamCommand( rwaBot_t *bs, int sender, const char *text ) {
	char		msg[MAX_SAY_TEXT], me[MAX_NETNAME], *cmd;
	int			len, t;

	if ( !RWA_IsTeamGame() || sender == bs->client || !RWA_SameTeam( sender, bs->client ) ) {
		return;
	}
	Q_strncpyz( msg, text, sizeof( msg ) );
	Q_strlwr( msg );

	// "<botname> <order>" (Team Orders menu) or "everyone <order>"
	RWA_Name( bs->client, me, sizeof( me ) );
	Q_strlwr( me );
	len = strlen( me );
	if ( len > 0 && !Q_stricmpn( msg, me, len ) && ( msg[len] == ' ' || msg[len] == ',' ) ) {
		cmd = msg + len;
	} else if ( !Q_stricmpn( msg, "everyone ", 9 ) ) {
		cmd = msg + 8;
	} else if ( RWA_TeamBroadcast( bs, sender, msg ) ) {
		return;		// RWA: leader questions, "what is my job", taskOwnFlag
	} else {
		return;
	}
	while ( *cmd == ' ' || *cmd == ',' ) {
		cmd++;
	}

	if ( strstr( cmd, "escort the flag carrier" ) ) {
		RWA_SetOrder( bs, RWA_ORDER_ESCORT, -1, sender, "Escorting the carrier." );
	} else if ( !Q_stricmpn( cmd, "follow ", 7 ) || !Q_stricmpn( cmd, "help ", 5 ) || !Q_stricmpn( cmd, "escort ", 7 ) ) {
		t = RWA_FindClient( strchr( cmd, ' ' ) + 1, sender );
		if ( t >= 0 && RWA_SameTeam( t, bs->client ) && t != bs->client ) {
			RWA_SetOrder( bs, RWA_ORDER_FOLLOW, t, sender, "On my way." );
		}
	} else if ( strstr( cmd, "return the flag" ) ) {
		RWA_SetOrder( bs, RWA_ORDER_RETURN, -1, sender, "Going for our flag." );
	} else if ( strstr( cmd, "get the flag" ) || strstr( cmd, "attack" ) || strstr( cmd, "lead the way" )
		|| strstr( cmd, "offense" ) ) {
		RWA_SetOrder( bs, RWA_ORDER_ATTACK, -1, sender, "Heading out on offense." );
	} else if ( strstr( cmd, "harvest" ) ) {
		// RWA: "harvest" is kept parsed; it becomes the Kill Confirmed collect-tags order. KC isn't built yet.
		RWA_SetOrder( bs, RWA_ORDER_ATTACK, -1, sender, "Heading out on offense." );
	} else if ( strstr( cmd, "defend" ) || strstr( cmd, "guard" ) ) {
		RWA_SetOrder( bs, RWA_ORDER_DEFEND, -1, sender, "I'll hold the base." );
	} else if ( !Q_stricmpn( cmd, "kill ", 5 ) ) {
		t = RWA_FindClient( cmd + 5, -1 );
		if ( t >= 0 && !RWA_SameTeam( t, bs->client ) ) {
			RWA_SetOrder( bs, RWA_ORDER_HUNT, t, sender, "Hunting them down." );
		}
	} else if ( !Q_stricmpn( cmd, "camp", 4 ) ) {
		VectorCopy( g_entities[sender].client->ps.origin, bs->orderPos );
		t = ( cmd[4] == ' ' ) ? RWA_FindItemByName( cmd + 5 ) : -1;
		if ( t >= 0 ) {
			VectorCopy( rwaLevel.items[t].origin, bs->orderPos );
		}
		RWA_SetOrder( bs, RWA_ORDER_CAMP, -1, sender, "Holding this spot." );
		bs->orderUntil = level.time + RWA_ORDER_TIME / 2;
	} else if ( !Q_stricmpn( cmd, "patrol", 6 ) ) {
		RWA_SetOrder( bs, RWA_ORDER_PATROL, -1, sender, "Patrolling." );
	} else if ( !Q_stricmpn( cmd, "get ", 4 ) ) {
		t = RWA_FindItemByName( cmd + 4 );
		if ( t >= 0 ) {
			RWA_SetOrder( bs, RWA_ORDER_GETITEM, t, sender, "Getting it." );
		}
	} else if ( !Q_stricmpn( cmd, "dismissed", 9 ) ) {
		RWA_SetOrder( bs, RWA_ORDER_NONE, -1, sender, "Okay." );
		bs->orderUntil = 0;
	} else if ( !Q_stricmpn( cmd, "report", 6 ) || strstr( cmd, "what is my job" ) ) {	// RWA: "What is my job" from the old Team Orders menu
		bs->lastTeamSay = 0;
		RWA_Ack( bs, va( "I'm %s.", RWA_TaskName( bs ) ) );
	}
}

/*
==========================================================================
RWA: team tasks, bot orders and team callouts (TODO 20)
==========================================================================
*/

#define RWA_TASK_TIME		120000	// a teammate's task shapes the bot roles for two minutes
#define RWA_CALLOUT_BOT_MS	8000	// per bot
#define RWA_CALLOUT_TEAM_MS	4000	// per team

static int	rwaSeenTask[MAX_CLIENTS];
static int	rwaTaskWho[TEAM_NUM_TEAMS];
static int	rwaTeamSayAt[TEAM_NUM_TEAMS];		// last bot team callout
static int	rwaCarrier[3];						// who carries each flag (0 neutral, 1 red, 2 blue), -1 none
static int	rwaCarrierInit;
static int	rwaBaseAlertAt[TEAM_NUM_TEAMS];
static int	rwaCallFlags[MAX_CLIENTS];			// what this bot already announced this carry
static int	rwaOrdersInit;

static qboolean RWA_IsBot( int client ) {
	return ( g_entities[client].r.svFlags & SVF_BOT ) ? qtrue : qfalse;
}

static qboolean RWA_FlagMode( void ) {
	return ( g_gametype.integer == GT_CTF || g_gametype.integer == GT_1FCTF ) ? qtrue : qfalse;
}

// team callout with per-bot and per-team rate limits
static qboolean RWA_Callout( rwaBot_t *bs, const char *text, qboolean force ) {
	int	team = RWA_Team( bs->client );

	if ( team != TEAM_RED && team != TEAM_BLUE ) {
		return qfalse;
	}
	if ( !force && ( level.time - bs->lastTeamSay < RWA_CALLOUT_BOT_MS
		|| level.time - rwaTeamSayAt[team] < RWA_CALLOUT_TEAM_MS ) ) {
		return qfalse;
	}
	if ( force && level.time - bs->lastTeamSay < 3000 ) {
		return qfalse;
	}
	bs->lastTeamSay = level.time;
	rwaTeamSayAt[team] = level.time;
	RWA_Say( bs, text, qtrue );
	return qtrue;
}

// first bot on the team (answers team-wide questions, so only one bot replies)
static rwaBot_t *RWA_Speaker( int team ) {
	int	i;

	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( rwaBots[i] && rwaBots[i]->inuse && g_entities[i].client
			&& g_entities[i].client->pers.connected == CON_CONNECTED && (int)RWA_Team( i ) == team ) {
			return rwaBots[i];
		}
	}
	return NULL;
}

static int RWA_TeamLeaderOf( int team ) {
	int	i;

	for ( i = 0; i < level.maxclients; i++ ) {
		if ( level.clients[i].pers.connected == CON_CONNECTED && level.clients[i].sess.sessionTeam == team
			&& level.clients[i].sess.teamLeader ) {
			return i;
		}
	}
	return -1;
}

static const char *RWA_TaskName( rwaBot_t *bs ) {
	static const char *roleNames[4] = { "roaming", "on offense", "defending the base", "holding the middle" };

	if ( bs->order != RWA_ORDER_NONE && level.time < bs->orderUntil ) {
		switch ( bs->order ) {
		case RWA_ORDER_FOLLOW:	return "following a teammate";
		case RWA_ORDER_ATTACK:	return "on offense";
		case RWA_ORDER_DEFEND:	return "defending the base";
		case RWA_ORDER_RETURN:	return "getting our flag back";
		case RWA_ORDER_ESCORT:	return "escorting the flag carrier";
		case RWA_ORDER_CAMP:	return "camping";
		case RWA_ORDER_PATROL:	return "on patrol";
		default:				break;
		}
	}
	return roleNames[( bs->role >= 0 && bs->role < 4 ) ? bs->role : 0];
}

// a human teammate set a team task (taskOffense etc.)
static void RWA_HumanTask( int who, int task ) {
	int			team = RWA_Team( who );
	int			i, n = 0;
	rwaBot_t	*bs, *speaker;
	char		name[MAX_NETNAME];
	const char	*reply = NULL;

	if ( team != TEAM_RED && team != TEAM_BLUE ) {
		return;
	}
	rwaTaskTeam[team] = task;
	rwaTaskWho[team] = who;
	rwaTaskUntil[team] = level.time + RWA_TASK_TIME;
	RWA_Name( who, name, sizeof( name ) );

	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		bs = rwaBots[i];
		if ( !bs || !bs->inuse || !g_entities[i].client || g_entities[i].client->pers.connected != CON_CONNECTED
			|| (int)RWA_Team( i ) != team ) {
			continue;
		}
		n++;
		bs->roleTime = 0;	// pick roles again with the new task
		switch ( task ) {
		case TEAMTASK_RETRIEVE:
			RWA_SetOrder( bs, RWA_ORDER_RETURN, -1, who, NULL );
			break;
		case TEAMTASK_ESCORT:
			RWA_SetOrder( bs, RWA_ORDER_ESCORT, -1, who, NULL );
			break;
		case TEAMTASK_FOLLOW:
			RWA_SetOrder( bs, RWA_ORDER_FOLLOW, who, who, NULL );
			break;
		default:
			break;
		}
	}
	if ( !n ) {
		return;
	}
	speaker = RWA_Speaker( team );
	if ( !speaker ) {
		return;
	}
	switch ( task ) {
	case TEAMTASK_OFFENSE:
		reply = RWA_FlagMode() ? "Okay, I'll cover the base." : "Okay, I'll back you up.";
		break;
	case TEAMTASK_DEFENSE:
		reply = RWA_FlagMode() ? "Okay, I'll get the flag." : "Okay, I'll take offense.";
		break;
	case TEAMTASK_PATROL:
		reply = "Roger, patrolling too.";
		break;
	case TEAMTASK_CAMP:
		reply = "Copy.";
		break;
	case TEAMTASK_FOLLOW:
		reply = va( "Following %s.", name );
		break;
	case TEAMTASK_RETRIEVE:
		reply = "Getting our flag back.";
		break;
	case TEAMTASK_ESCORT:
		reply = "Escorting the flag carrier.";
		break;
	default:
		break;
	}
	if ( reply ) {
		speaker->lastTeamSay = 0;
		RWA_Callout( speaker, reply, qtrue );
	}
}

void RWA_TeamTaskChanged( int client, int task ) {
	if ( client < 0 || client >= MAX_CLIENTS || !g_entities[client].client ) {
		return;
	}
	if ( !RWA_IsTeamGame() || RWA_IsBot( client ) || task == rwaSeenTask[client] ) {
		rwaSeenTask[client] = task;
		return;
	}
	rwaSeenTask[client] = task;
	if ( task != TEAMTASK_NONE ) {
		RWA_HumanTask( client, task );
	}
}

// unaddressed team chat: leader questions, "what is my job", taskOwnFlag
static qboolean RWA_TeamBroadcast( rwaBot_t *bs, int sender, const char *msg ) {
	int			team = RWA_Team( bs->client );
	int			leader;
	char		name[MAX_NETNAME];
	rwaBot_t	*speaker = RWA_Speaker( team );
	qboolean	answer = ( speaker == bs ) ? qtrue : qfalse;

	if ( strstr( msg, "who is the leader" ) || strstr( msg, "who's the leader" ) || strstr( msg, "who is leader" )
		|| strstr( msg, "who is our leader" ) ) {
		if ( answer ) {
			leader = RWA_TeamLeaderOf( team );
			bs->lastTeamSay = 0;
			if ( leader >= 0 ) {
				RWA_Name( leader, name, sizeof( name ) );
				RWA_Callout( bs, va( "%s is our leader.", name ), qtrue );
			} else {
				RWA_Callout( bs, "We have no leader right now.", qtrue );
			}
		}
		return qtrue;
	}
	if ( strstr( msg, "i am the leader" ) || strstr( msg, "i'm the leader" ) ) {
		if ( answer ) {
			RWA_Name( sender, name, sizeof( name ) );
			bs->lastTeamSay = 0;
			RWA_Callout( bs, va( "Okay %s, you're the leader.", name ), qtrue );
		}
		return qtrue;
	}
	if ( strstr( msg, "quit being the leader" ) || strstr( msg, "not the leader" ) ) {
		if ( answer ) {
			bs->lastTeamSay = 0;
			RWA_Callout( bs, "Okay.", qtrue );
		}
		return qtrue;
	}
	if ( strstr( msg, "what is my job" ) || strstr( msg, "what's my job" ) || !Q_stricmp( msg, "report" ) ) {
		// every bot reports its own job
		bs->lastTeamSay = 0;
		RWA_Callout( bs, va( "I'm %s.", RWA_TaskName( bs ) ), qtrue );
		return qtrue;
	}
	if ( strstr( msg, "got the flag" ) || strstr( msg, "have the flag" ) || strstr( msg, "have your flag" ) ) {
		// taskOwnFlag: a teammate has the enemy flag, escort them
		if ( RWA_FlagMode() && RWA_IsFlagCarrier( sender ) ) {
			RWA_SetOrder( bs, RWA_ORDER_ESCORT, -1, sender, NULL );
			if ( answer ) {
				RWA_Name( sender, name, sizeof( name ) );
				RWA_Callout( bs, va( "Escorting %s.", name ), qtrue );
			}
		}
		return qtrue;
	}
	return qfalse;
}

static int RWA_FlagCarrierIdx( int idx ) {
	int		i, pw;
	static const int pwFor[3] = { PW_NEUTRALFLAG, PW_REDFLAG, PW_BLUEFLAG };

	pw = pwFor[idx];
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( RWA_IsAlive( &g_entities[i] ) && g_entities[i].client->ps.powerups[pw] ) {
			return i;
		}
	}
	return -1;
}

static void RWA_AnnounceCarry( int idx, int carrier ) {
	int			flagTeam, botTeam, i;
	rwaBot_t	*bs;
	char		name[MAX_NETNAME];

	RWA_Name( carrier, name, sizeof( name ) );
	if ( g_gametype.integer == GT_1FCTF ) {
		botTeam = RWA_Team( carrier );
		bs = RWA_IsBot( carrier ) ? rwaBots[carrier] : NULL;
		if ( bs && bs->inuse ) {
			RWA_Callout( bs, "I've got the flag!", qfalse );
		}
		for ( i = 0; i < MAX_CLIENTS; i++ ) {
			if ( rwaBots[i] && rwaBots[i]->inuse && i != carrier && (int)RWA_Team( i ) != botTeam
				&& g_entities[i].client->pers.connected == CON_CONNECTED ) {
				if ( RWA_Callout( rwaBots[i], va( "%s is carrying the flag!", name ), qfalse ) ) {
					break;
				}
			}
		}
		return;
	}
	flagTeam = ( idx == 1 ) ? TEAM_RED : TEAM_BLUE;
	if ( (int)RWA_Team( carrier ) == flagTeam ) {
		return;		// carrying own flag (not in CTF)
	}
	// the carrier's team: the carrier bot says it has the flag
	if ( RWA_IsBot( carrier ) && rwaBots[carrier] && rwaBots[carrier]->inuse ) {
		RWA_Callout( rwaBots[carrier], "I've got the enemy flag!", qfalse );
	}
	// the flag's team: one bot warns
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		bs = rwaBots[i];
		if ( bs && bs->inuse && g_entities[i].client->pers.connected == CON_CONNECTED && (int)RWA_Team( i ) == flagTeam ) {
			if ( RWA_Callout( bs, va( "Enemy has our flag! %s is carrying our flag.", name ), qfalse ) ) {
				break;
			}
		}
	}
}

// called once per server frame
void RWA_TeamOrdersFrame( void ) {
	int			i, t, team, enemy, carrier, c;
	rwaBot_t	*bs;
	char		name[MAX_NETNAME];
	char		userinfo[MAX_INFO_STRING];

	if ( !rwaOrdersInit ) {
		rwaOrdersInit = 1;
		for ( i = 0; i < TEAM_NUM_TEAMS; i++ ) {
			rwaTeamSayAt[i] = -100000;
			rwaBaseAlertAt[i] = -100000;
			rwaTaskUntil[i] = 0;
		}
	}
	if ( !RWA_IsTeamGame() ) {
		return;
	}

	// humans: notice team task changes (also catches userinfo set at connect)
	for ( i = 0; i < level.maxclients; i++ ) {
		if ( level.clients[i].pers.connected != CON_CONNECTED || RWA_IsBot( i ) ) {
			continue;
		}
		trap_GetUserinfo( i, userinfo, sizeof( userinfo ) );
		t = atoi( Info_ValueForKey( userinfo, "teamtask" ) );
		if ( t != rwaSeenTask[i] ) {
			RWA_TeamTaskChanged( i, t );
		}
	}

	if ( !RWA_FlagMode() ) {
		return;
	}

	// flag pickups
	for ( i = 0; i < 3; i++ ) {
		c = RWA_FlagCarrierIdx( i );
		if ( !rwaCarrierInit ) {
			rwaCarrier[i] = c;
			continue;
		}
		if ( c != rwaCarrier[i] ) {
			rwaCarrier[i] = c;
			if ( c >= 0 ) {
				RWA_AnnounceCarry( i, c );
			}
		}
	}
	rwaCarrierInit = 1;

	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		bs = rwaBots[i];
		if ( !bs || !bs->inuse || !g_entities[i].client || g_entities[i].client->pers.connected != CON_CONNECTED ) {
			continue;
		}
		team = RWA_Team( i );
		if ( ( team != TEAM_RED && team != TEAM_BLUE ) || !RWA_IsAlive( &g_entities[i] ) ) {
			rwaCallFlags[i] = 0;
			continue;
		}
		enemy = RWA_EnemyTeam( team );

		// escorting a teammate who has the flag
		carrier = ( g_gametype.integer == GT_1FCTF ) ? RWA_FlagCarrierIdx( 0 ) : RWA_FlagCarrierIdx( enemy == TEAM_RED ? 1 : 2 );
		if ( carrier >= 0 && carrier != i && (int)RWA_Team( carrier ) == team ) {
			if ( !( rwaCallFlags[i] & 1 ) && bs->goalEnt == carrier
				&& Distance( bs->origin, g_entities[carrier].client->ps.origin ) < 800 ) {
				RWA_Name( carrier, name, sizeof( name ) );
				if ( RWA_Callout( bs, va( "Escorting %s.", name ), qfalse ) ) {
					rwaCallFlags[i] |= 1;
				}
			}
		} else {
			rwaCallFlags[i] &= ~1;
		}

		// going for our flag
		if ( g_gametype.integer == GT_CTF ) {
			carrier = RWA_FlagCarrierIdx( team == TEAM_RED ? 1 : 2 );
			if ( carrier >= 0 && ( bs->goalEnt == carrier || bs->role == RWA_ROLE_DEFEND ) ) {
				if ( !( rwaCallFlags[i] & 2 ) ) {
					if ( RWA_Callout( bs, "Getting our flag back.", qfalse ) ) {
						rwaCallFlags[i] |= 2;
					}
				}
			} else {
				rwaCallFlags[i] &= ~2;
			}

			// base under attack: an enemy near our flag stand
			if ( rwaLevel.haveBase[team] && level.time - rwaBaseAlertAt[team] > 30000 ) {
				for ( t = 0; t < MAX_CLIENTS; t++ ) {
					if ( t != i && RWA_IsAlive( &g_entities[t] ) && (int)RWA_Team( t ) == enemy
						&& Distance( g_entities[t].client->ps.origin, rwaLevel.basePos[team] ) < 600 ) {
						if ( RWA_Callout( bs, "Base under attack!", qfalse ) ) {
							rwaBaseAlertAt[team] = level.time;
						}
						break;
					}
				}
			}
		}
	}
}
