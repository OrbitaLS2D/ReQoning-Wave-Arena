/*
===========================================================================
ReQoning Wave Arena - ai_rwa_sense.c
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
// bot perception: field of view, line of sight, hearing, damage and enemy memory
// clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#include "g_local.h"
#include "ai_rwa.h"

static int		rwaLastEvent[MAX_GENTITIES];		// last s.event seen per entity
static int		rwaLastEventTime[MAX_GENTITIES];	// last temp event time per entity
static int		rwaLastFireSound[MAX_CLIENTS];		// continuous fire (EF_FIRING) throttle

/*
==========================================================================
Sight
==========================================================================
*/

qboolean RWA_PointVisible( vec3_t from, vec3_t to, int passent ) {
	trace_t	tr;

	if ( !trap_InPVS( from, to ) ) {
		return qfalse;
	}
	trap_Trace( &tr, from, NULL, NULL, to, passent, CONTENTS_SOLID );
	return ( tr.fraction >= 1.0f ) ? qtrue : qfalse;
}

qboolean RWA_InFov( rwaBot_t *bs, vec3_t point, float halfFov ) {
	vec3_t	dir, angles;
	float	dy, dp;

	VectorSubtract( point, bs->eye, dir );
	vectoangles( dir, angles );
	dy = fabs( AngleSubtract( angles[YAW], bs->viewangles[YAW] ) );
	dp = fabs( AngleSubtract( angles[PITCH], bs->viewangles[PITCH] ) );
	// vertical view is narrower than horizontal (4:3 to 16:9 screens)
	return ( dy <= halfFov && dp <= halfFov * 0.8f ) ? qtrue : qfalse;
}

/*
RWA_CanSee: can the bot see this entity right now (head or body, optional FOV cone)
*/
qboolean RWA_CanSee( rwaBot_t *bs, gentity_t *ent, qboolean useFov ) {
	vec3_t	head, body;
	float	dist;

	if ( !ent || !ent->inuse ) {
		return qfalse;
	}
	if ( ent->client ) {
		VectorCopy( ent->client->ps.origin, body );
		VectorCopy( body, head );
		head[2] += ent->client->ps.viewheight;
	} else {
		VectorAdd( ent->r.absmin, ent->r.absmax, body );
		VectorScale( body, 0.5f, body );
		VectorCopy( body, head );
		head[2] = ent->r.absmax[2] - 4;
	}
	dist = Distance( bs->eye, body );
	// peripheral awareness up close, otherwise a real view cone
	if ( useFov && dist > 160 ) {
		if ( !RWA_InFov( bs, body, bs->sk.fov ) && !RWA_InFov( bs, head, bs->sk.fov ) ) {
			return qfalse;
		}
	}
	if ( ent->client && ent->client->ps.powerups[PW_INVIS] ) {
		// invisible players are only spotted close up or while shooting
		if ( dist > 320 && !( ent->s.eFlags & EF_FIRING ) && RWA_Rand() > 0.15f ) {
			return qfalse;
		}
	}
	if ( RWA_PointVisible( bs->eye, head, bs->client ) ) {
		return qtrue;
	}
	return RWA_PointVisible( bs->eye, body, bs->client );
}

/*
==========================================================================
Noises (collected every server frame for all bots)
==========================================================================
*/

static void RWA_AddSound( vec3_t origin, int type, int source, float radius, int item ) {
	rwaSound_t	*s;

	s = &rwaLevel.sounds[rwaLevel.soundSeq % RWA_MAX_SOUNDS];
	VectorCopy( origin, s->origin );
	s->time = level.time;
	s->type = type;
	s->source = source;
	s->radius = radius;
	s->item = item;
	rwaLevel.soundSeq++;
}

// the map item a pickup came from (same item kind near the spot)
static int RWA_PickupItem( vec3_t origin, int itemNum ) {
	int		i, best;
	float	d, bestd;
	rwaItem_t *it;

	best = -1;
	bestd = 128;
	for ( i = 0; i < rwaLevel.numItems; i++ ) {
		it = &rwaLevel.items[i];
		if ( !it->item || ( it->item - bg_itemlist ) != itemNum ) {
			continue;
		}
		d = Distance( origin, it->origin );
		if ( d < bestd ) {
			bestd = d;
			best = i;
		}
	}
	return best;
}

static void RWA_Obituary( int target, int attacker, int mod ) {
	int		i;
	rwaBot_t *bs;

	if ( mod == MOD_THAW ) {
		return;	// RWA: a thaw is not a death; don't treat it as a kill or forget the thawed player
	}

	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		bs = rwaBots[i];
		if ( !bs || !bs->inuse ) {
			continue;
		}
		if ( bs->enemy == target ) {
			bs->enemy = -1;
		}
		if ( target >= 0 && target < MAX_CLIENTS ) {
			bs->mem[target].lastSeen = 0;
			bs->mem[target].lastHeard = 0;
			bs->mem[target].visible = qfalse;
		}
		bs->chatMod = mod;
		if ( i == attacker && target != attacker && target >= 0 && target < MAX_CLIENTS ) {
			RWA_ChatEvent( bs, RWA_CHAT_KILL, target );
		} else if ( i == target ) {
			if ( attacker == target || attacker < 0 || attacker >= MAX_CLIENTS ) {
				RWA_ChatEvent( bs, RWA_CHAT_SUICIDE, -1 );
			} else {
				RWA_ChatEvent( bs, ( mod == MOD_RAILGUN && RWA_Rand() < 0.3f ) ? RWA_CHAT_PRAISE : RWA_CHAT_DEATH, attacker );
			}
		} else if ( target != attacker && ( attacker < 0 || attacker >= MAX_CLIENTS ) ) {
			// someone else died by the world: enemy_suicide
			RWA_ChatEvent( bs, RWA_CHAT_ENEMY_SUICIDE, target );
		} else if ( target == attacker && target >= 0 && target < MAX_CLIENTS ) {
			RWA_ChatEvent( bs, RWA_CHAT_ENEMY_SUICIDE, target );
		}
	}
}

static void RWA_EntityEvent( gentity_t *ent, int ev, int source ) {
	vec3_t	org;
	int		item;

	VectorCopy( ent->r.currentOrigin, org );
	switch ( ev ) {
	case EV_FOOTSTEP:
	case EV_FOOTSTEP_METAL:
	case EV_FOOTSTEP_SNOW:
	case EV_FOOTSTEP_WOOD:
	case EV_FOOTSPLASH:
	case EV_FOOTWADE:
	case EV_SWIM:
		RWA_AddSound( org, RWA_SND_STEP, source, 450, -1 );
		break;
	case EV_JUMP:
	case EV_JUMP_PAD:
	case EV_FALL_SHORT:
	case EV_FALL_MEDIUM:
	case EV_FALL_FAR:
		RWA_AddSound( org, RWA_SND_JUMP, source, 600, -1 );
		break;
	case EV_FIRE_WEAPON:
		RWA_AddSound( org, RWA_SND_FIRE, source, 1700, -1 );
		break;
	case EV_ITEM_PICKUP:
		item = -1;
		if ( ent->s.eventParm > 0 && ent->s.eventParm < bg_numItems ) {
			item = RWA_PickupItem( org, ent->s.eventParm );
		}
		RWA_AddSound( org, RWA_SND_PICKUP, source, 750, item );
		break;
	case EV_GLOBAL_ITEM_PICKUP:
		item = -1;
		if ( ent->s.eventParm > 0 && ent->s.eventParm < bg_numItems ) {
			item = RWA_PickupItem( org, ent->s.eventParm );
		}
		RWA_AddSound( org, RWA_SND_POWERUP, source, 99999, item );
		break;
	case EV_PLAYER_TELEPORT_IN:
	case EV_PLAYER_TELEPORT_OUT:
		RWA_AddSound( org, RWA_SND_TELEPORT, ent->s.clientNum, 900, -1 );
		break;
	case EV_PAIN:
		RWA_AddSound( org, RWA_SND_PAIN, source, 550, -1 );
		break;
	case EV_OBITUARY:
		RWA_Obituary( ent->s.otherEntityNum, ent->s.otherEntityNum2, ent->s.eventParm );
		break;
	default:
		break;
	}
}

void RWA_SenseFrame( void ) {
	int			i, ev;
	gentity_t	*ent;

	for ( i = 0; i < level.num_entities; i++ ) {
		ent = &g_entities[i];
		if ( !ent->inuse ) {
			continue;
		}
		if ( ent->s.eType > ET_EVENTS ) {
			// freestanding temp event entity
			if ( rwaLastEventTime[i] == ent->eventTime && rwaLastEvent[i] == ent->s.eType ) {
				continue;
			}
			rwaLastEventTime[i] = ent->eventTime;
			rwaLastEvent[i] = ent->s.eType;
			if ( level.time - ent->eventTime > EVENT_VALID_MSEC ) {
				continue;
			}
			RWA_EntityEvent( ent, ent->s.eType - ET_EVENTS, -1 );
			continue;
		}
		if ( i < MAX_CLIENTS && ent->client ) {
			if ( ( ent->s.eFlags & EF_FIRING ) && level.time - rwaLastFireSound[i] > 300 ) {
				rwaLastFireSound[i] = level.time;
				RWA_AddSound( ent->r.currentOrigin, RWA_SND_FIRE, i, 1500, -1 );
			}
		}
		if ( ent->s.event == rwaLastEvent[i] ) {
			continue;
		}
		rwaLastEvent[i] = ent->s.event;
		ev = ent->s.event & ~EV_EVENT_BITS;
		if ( !ev ) {
			continue;
		}
		RWA_EntityEvent( ent, ev, ( i < MAX_CLIENTS ) ? i : -1 );
	}
}

/*
==========================================================================
Per-bot perception
==========================================================================
*/

void RWA_SenseClear( rwaBot_t *bs ) {
	memset( bs->mem, 0, sizeof( bs->mem ) );
	bs->alertTime = 0;
	bs->alertEnt = -1;
}

void RWA_NoteItemTaken( rwaBot_t *bs, int index, float accuracy ) {
	gentity_t	*ent;
	float		err;

	if ( index < 0 || index >= rwaLevel.numItems || !rwaLevel.items[index].major ) {
		return;
	}
	ent = &g_entities[rwaLevel.items[index].ent];
	if ( !ent->inuse || ent->nextthink <= level.time ) {
		return;
	}
	// a human tracks the clock with some slop; worse players are further off
	err = ( 1.0f - accuracy ) * 6000.0f;
	bs->itemTimer[index] = ent->nextthink + (int)( RWA_CRand() * err * 0.5f + err * 0.25f );
}

// a noise or a hit tells roughly where someone is
static void RWA_Alert( rwaBot_t *bs, int source, vec3_t origin, float fuzz ) {
	rwaMemory_t	*m;
	vec3_t		p;

	VectorCopy( origin, p );
	p[0] += RWA_CRand() * fuzz;
	p[1] += RWA_CRand() * fuzz;
	if ( source >= 0 && source < MAX_CLIENTS ) {
		m = &bs->mem[source];
		m->lastHeard = level.time;
		if ( !m->visible ) {
			VectorCopy( p, m->pos );
			VectorClear( m->vel );
		}
	}
	if ( bs->enemy < 0 || !bs->enemyVisible ) {
		bs->alertTime = level.time;
		bs->alertEnt = source;
		VectorCopy( p, bs->alertPos );
	}
}

static void RWA_Hearing( rwaBot_t *bs ) {
	int			seq, first;
	rwaSound_t	*s;
	float		dist, fuzz;

	first = bs->lastSoundSeq;
	if ( rwaLevel.soundSeq - first > RWA_MAX_SOUNDS ) {
		first = rwaLevel.soundSeq - RWA_MAX_SOUNDS;
	}
	fuzz = 40.0f + ( RWA_SKILL_MAX - bs->skill ) * 45.0f;
	for ( seq = first; seq < rwaLevel.soundSeq; seq++ ) {
		s = &rwaLevel.sounds[seq % RWA_MAX_SOUNDS];
		if ( s->source == bs->client ) {
			if ( s->type == RWA_SND_PICKUP && s->item >= 0 ) {
				RWA_NoteItemTaken( bs, s->item, 0.4f + 0.6f * bs->sk.itemTiming );
			}
			continue;
		}
		dist = Distance( s->origin, bs->origin );
		if ( s->type == RWA_SND_POWERUP ) {
			if ( s->item >= 0 && bs->sk.itemTiming > 0 ) {
				RWA_NoteItemTaken( bs, s->item, bs->sk.itemTiming );
			}
			if ( dist > 1500 ) {
				continue;
			}
		} else if ( dist > s->radius * bs->sk.hearing ) {
			continue;
		}
		if ( s->type == RWA_SND_PICKUP && s->item >= 0 && bs->sk.itemTiming > 0 ) {
			RWA_NoteItemTaken( bs, s->item, bs->sk.itemTiming * 0.85f );
		}
		if ( s->source < 0 || s->source >= MAX_CLIENTS || RWA_SameTeam( s->source, bs->client ) ) {
			continue;
		}
		if ( !RWA_IsAlive( &g_entities[s->source] ) ) {
			continue;
		}
		RWA_Alert( bs, s->source, s->origin, fuzz * ( dist / 1000.0f + 0.3f ) );
	}
	bs->lastSoundSeq = rwaLevel.soundSeq;
}

static void RWA_Damage( rwaBot_t *bs ) {
	gclient_t	*cl;
	int			health, att;

	cl = g_entities[bs->client].client;
	health = cl->ps.stats[STAT_HEALTH];
	if ( health < bs->lastHealth ) {
		att = cl->lasthurt_client;
		if ( att >= 0 && att < MAX_CLIENTS && att != bs->client && !RWA_SameTeam( att, bs->client )
			&& RWA_IsAlive( &g_entities[att] ) ) {
			// the damage indicator points at the shooter
			RWA_Alert( bs, att, g_entities[att].client->ps.origin, 30.0f + ( RWA_SKILL_MAX - bs->skill ) * 30.0f );
			RWA_ChatHitTalking( bs, att, cl->lasthurt_mod );
		}
	}
	bs->lastHealth = health;
}

static void RWA_Sight( rwaBot_t *bs ) {
	int			i;
	gentity_t	*ent;
	rwaMemory_t	*m;

	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		m = &bs->mem[i];
		ent = &g_entities[i];
		if ( i == bs->client || !RWA_IsAlive( ent ) || RWA_SameTeam( i, bs->client ) || !G_MT_SameGame( i, bs->client ) ) {
			m->visible = qfalse;
			continue;
		}
		if ( RWA_CanSee( bs, ent, qtrue ) ) {
			if ( !m->visible ) {
				m->firstSeen = level.time;
				m->prevSeen = m->lastSeen;
			}
			m->visible = qtrue;
			m->lastSeen = level.time;
			VectorCopy( ent->client->ps.origin, m->pos );
			VectorCopy( ent->client->ps.velocity, m->vel );
		} else {
			m->visible = qfalse;
		}
	}
}

// look at major item spots now and then; a missing item gets a re-check time
static void RWA_ItemSight( rwaBot_t *bs ) {
	int			i;
	rwaItem_t	*it;
	gentity_t	*ent;
	vec3_t		p;

	if ( bs->sk.itemTiming <= 0 ) {
		return;
	}
	for ( i = ( level.time / 100 + bs->client ) % 4; i < rwaLevel.numItems; i += 4 ) {
		it = &rwaLevel.items[i];
		if ( !it->major || bs->itemTimer[i] > level.time ) {
			continue;
		}
		ent = &g_entities[it->ent];
		if ( !ent->inuse || !G_MT_EntityInGame( ent, g_entities[bs->client].rwaGameId ) ) {
			continue;
		}
		VectorCopy( it->origin, p );
		p[2] += 16;
		if ( Distance( p, bs->eye ) > 2000 || !RWA_InFov( bs, p, bs->sk.fov ) || !RWA_PointVisible( bs->eye, p, bs->client ) ) {
			continue;
		}
		if ( RWA_ItemPresent( i ) ) {
			bs->itemTimer[i] = 0;
		} else if ( ent->nextthink > level.time ) {
			// gone, and nobody saw when: come back and check in a while
			bs->itemTimer[i] = level.time + 6000 + (int)( RWA_Rand() * 10000 );
			if ( bs->itemTimer[i] > ent->nextthink + 8000 ) {
				bs->itemTimer[i] = ent->nextthink + 8000;
			}
		}
	}
}

void RWA_SenseThink( rwaBot_t *bs ) {
	RWA_Sight( bs );
	RWA_Hearing( bs );
	RWA_Damage( bs );
	RWA_ItemSight( bs );
}
