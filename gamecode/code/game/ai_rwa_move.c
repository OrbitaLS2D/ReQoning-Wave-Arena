/*
===========================================================================
ReQoning Wave Arena - ai_rwa_move.c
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
// RWA: bot movement: AAS navigation, strafejumping, combat strafing, projectile dodging, stuck recovery
// RWA: clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#include "g_local.h"
#include "ai_rwa.h"

extern float	pm_airaccelerate;	// RWA: bg_pmove.c

/*
==========================================================================
Safety probes
==========================================================================
*/

/*
RWA_FloorBelow: is there solid, harmless floor not far below this point?
*/
static qboolean RWA_FloorBelow( rwaBot_t *bs, vec3_t point ) {
	vec3_t	down, p;
	trace_t	tr;
	int		contents;

	VectorCopy( point, down );
	down[2] -= 120;
	trap_Trace( &tr, point, NULL, NULL, down, bs->client, MASK_PLAYERSOLID | CONTENTS_LAVA | CONTENTS_SLIME );
	if ( tr.fraction >= 1.0f || tr.startsolid ) {
		return qfalse;	// RWA: a pit, a ledge or the void
	}
	VectorCopy( tr.endpos, p );
	p[2] += 4;
	contents = trap_PointContents( p, -1 );
	if ( contents & ( CONTENTS_LAVA | CONTENTS_SLIME ) ) {
		return qfalse;
	}
	return qtrue;
}

/*
RWA_SafeDirection: can the bot move this way for dist units without walking
into a wall, off a ledge, or into lava / slime? Momentum is added to the
distance checked, and the floor is probed at several points on the way.
*/
qboolean RWA_SafeDirection( rwaBot_t *bs, vec3_t dir, float dist ) {
	vec3_t	d, end, mins, maxs, p;
	trace_t	tr;
	float	total, f;
	int		i;

	VectorCopy( dir, d );
	d[2] = 0;
	if ( VectorNormalize( d ) < 0.01f ) {
		return qtrue;
	}
	total = dist + VectorLength( bs->velocity ) * 0.3f;
	VectorSet( mins, -15, -15, -6 );	// RWA: step height clears small ledges
	VectorSet( maxs, 15, 15, 32 );
	VectorMA( bs->origin, total, d, end );
	trap_Trace( &tr, bs->origin, mins, maxs, end, bs->client, MASK_PLAYERSOLID );
	if ( tr.startsolid || tr.fraction < 0.5f ) {
		return qfalse;
	}
	for ( i = 1; i <= 3; i++ ) {
		f = tr.fraction * total * i / 3.0f;
		VectorMA( bs->origin, f, d, p );
		p[2] += 8;
		if ( !RWA_FloorBelow( bs, p ) ) {
			return qfalse;
		}
	}
	return qtrue;
}

/*
RWA_BlockedAhead: RWA: is there something low right in front (a step, a
crate, a player) that a hop would clear?
*/
static qboolean RWA_BlockedAhead( rwaBot_t *bs, vec3_t dir ) {
	vec3_t	d, end, mins, maxs;
	trace_t	tr;

	VectorCopy( dir, d );
	d[2] = 0;
	if ( VectorNormalize( d ) < 0.01f ) {
		return qtrue;	// RWA: hop in place
	}
	VectorSet( mins, -15, -15, -6 );
	VectorSet( maxs, 15, 15, 32 );
	VectorMA( bs->origin, 40, d, end );
	trap_Trace( &tr, bs->origin, mins, maxs, end, bs->client, MASK_PLAYERSOLID );
	return ( tr.fraction < 1.0f ) ? qtrue : qfalse;
}

/*
RWA_FindAir: RWA: a nearby reachable spot with air above it (straight up
first, then around), for a bot running out of breath under water.
*/
static qboolean RWA_FindAir( rwaBot_t *bs, vec3_t out ) {
	vec3_t	p, up, mins, maxs;
	trace_t	tr;
	int		i, k;
	float	a;

	VectorSet( mins, -15, -15, -24 );
	VectorSet( maxs, 15, 15, 32 );
	for ( k = 0; k <= 3; k++ ) {
		for ( i = 0; i < ( k ? 8 : 1 ); i++ ) {
			a = i * ( M_PI / 4.0f );
			VectorCopy( bs->origin, p );
			p[0] += cos( a ) * 120.0f * k;
			p[1] += sin( a ) * 120.0f * k;
			trap_Trace( &tr, bs->origin, mins, maxs, p, bs->client, MASK_PLAYERSOLID );
			if ( tr.fraction < 1.0f ) {
				continue;
			}
			VectorCopy( p, up );
			up[2] += 256;
			trap_Trace( &tr, p, mins, maxs, up, bs->client, MASK_PLAYERSOLID );
			VectorCopy( tr.endpos, up );
			up[2] += 20;
			if ( !( trap_PointContents( up, -1 ) & MASK_WATER ) ) {
				VectorCopy( up, out );
				return qtrue;
			}
		}
	}
	return qfalse;
}

void RWA_ResetMove( rwaBot_t *bs ) {
	bs->strafeJumping = qfalse;
	bs->recoverUntil = 0;
	bs->dodgeUntil = 0;
	bs->stuckCount = 0;
	bs->lastProgress = level.time;
	VectorCopy( bs->origin, bs->lastPos );
}

/*
==========================================================================
Projectile avoidance
==========================================================================
*/

static void RWA_MissileDodge( rwaBot_t *bs ) {
	int			i, owner;
	gentity_t	*m;
	vec3_t		rel, v, closest, side, up;
	float		speed2, t, dist, danger, age;

	if ( bs->sk.missileDodge <= 0 || level.time < bs->dodgeUntil ) {
		return;
	}
	for ( i = MAX_CLIENTS; i < level.num_entities; i++ ) {
		m = &g_entities[i];
		if ( !m->inuse || m->s.eType != ET_MISSILE || m->s.weapon == WP_GRAPPLING_HOOK ) {
			continue;
		}
		owner = m->r.ownerNum;
		if ( owner == bs->client || ( owner >= 0 && owner < MAX_CLIENTS && RWA_SameTeam( owner, bs->client ) ) ) {
			continue;
		}
		VectorSubtract( bs->origin, m->r.currentOrigin, rel );
		dist = VectorLength( rel );
		if ( dist > 1400 ) {
			continue;
		}
		// RWA: a human needs to notice the shot first
		age = ( level.time - m->s.pos.trTime ) / 1000.0f;
		if ( age < bs->sk.reaction * 0.6f ) {
			continue;
		}
		if ( dist > 260 && !RWA_InFov( bs, m->r.currentOrigin, bs->sk.fov + 20 ) ) {
			continue;
		}
		danger = ( m->splashRadius > 0 ? m->splashRadius : 40 ) * 0.8f + 32;
		if ( m->s.pos.trType == TR_GRAVITY ) {
			// RWA: grenades / mines: just get away from them
			if ( dist > 220 ) {
				continue;
			}
			VectorCopy( rel, side );
			side[2] = 0;
		} else {
			VectorCopy( m->s.pos.trDelta, v );
			speed2 = DotProduct( v, v );
			if ( speed2 < 1 ) {
				continue;
			}
			t = DotProduct( rel, v ) / speed2;
			if ( t < 0 || t > 1.2f ) {
				continue;	// RWA: moving away or too far off in time
			}
			VectorMA( m->r.currentOrigin, t, v, closest );
			VectorSubtract( bs->origin, closest, side );
			if ( VectorLength( side ) > danger ) {
				continue;
			}
			// RWA: step out sideways, perpendicular to the flight path
			side[2] = 0;
			if ( VectorLength( side ) < 8 ) {
				VectorSet( up, 0, 0, 1 );
				CrossProduct( v, up, side );
				if ( rand() & 1 ) {
					VectorNegate( side, side );
				}
			}
		}
		if ( RWA_Rand() > bs->sk.missileDodge ) {
			bs->dodgeUntil = level.time + 300;	// RWA: missed the chance this time
			VectorClear( bs->dodgeDir );
			return;
		}
		side[2] = 0;
		VectorNormalize( side );
		if ( !RWA_SafeDirection( bs, side, 128 ) ) {
			VectorNegate( side, side );
			if ( !RWA_SafeDirection( bs, side, 128 ) ) {
				continue;
			}
		}
		VectorCopy( side, bs->dodgeDir );
		bs->cntDodge++;
		bs->dodgeUntil = level.time + 300 + (int)( RWA_Rand() * 200 );
		return;
	}
}

/*
==========================================================================
Strafejumping
==========================================================================
*/

static void RWA_StrafeJumpCheck( rwaBot_t *bs, int tfl ) {
	vec3_t		target, dir, end, mins, maxs;
	trace_t		tr;
	float		speed, dot;

		if ( bs->strafeJumping ) {
		// RWA: keep going while the run stays straight and safe
		if ( level.time > bs->sjUntil || g_entities[bs->client].waterlevel >= 2 || bs->enemyVisible
			|| bs->goalType == RWA_GOAL_NONE || ( bs->travelType != RWA_TRAVEL_WALK && bs->onGround ) ) {
			bs->strafeJumping = qfalse;
			return;
		}
		if ( trap_BotMovementViewTarget( bs->ms, &bs->goal, tfl, 300, target ) ) {
			VectorSubtract( target, bs->origin, dir );
			dir[2] = 0;
			if ( VectorNormalize( dir ) > 1 ) {
				dot = DotProduct( dir, bs->sjDir );
				if ( dot < 0.8f ) {
					bs->strafeJumping = qfalse;	// RWA: path turns: back to running
					return;
				}
				VectorCopy( dir, bs->sjDir );
			}
		}
		if ( !RWA_SafeDirection( bs, bs->velocity, 120 ) || !RWA_SafeDirection( bs, bs->sjDir, 160 ) ) {
			bs->strafeJumping = qfalse;
		}
		return;
	}
	if ( bs->sk.strafeJump <= 0 || level.time < bs->sjCheck || !bs->onGround || bs->enemyVisible ) {
		return;
	}
	bs->sjCheck = level.time + 400 + (int)( RWA_Rand() * 400 );
	if ( bs->goalType == RWA_GOAL_NONE || bs->travelType != RWA_TRAVEL_WALK || bs->moveSpeed < 300
		|| bs->moveCrouch || bs->moveWalk || g_entities[bs->client].waterlevel >= 1 ) {
		return;
	}
	if ( RWA_Rand() > bs->sk.strafeJump ) {
		return;
	}
	// RWA: only on an open straightaway toward the goal
	if ( !trap_BotMovementViewTarget( bs->ms, &bs->goal, tfl, 400, target ) ) {
		return;
	}
	VectorSubtract( target, bs->origin, dir );
	if ( fabs( dir[2] ) > 48 ) {
		return;
	}
	dir[2] = 0;
	if ( VectorNormalize( dir ) < 280 ) {
		return;
	}
	speed = VectorLength( bs->velocity );
	if ( speed > 50 ) {
		vec3_t	vdir;
		VectorCopy( bs->velocity, vdir );
		vdir[2] = 0;
		VectorNormalize( vdir );
		if ( DotProduct( vdir, dir ) < 0.85f ) {
			return;
		}
	}
	VectorSet( mins, -15, -15, -8 );
	VectorSet( maxs, 15, 15, 32 );
	VectorMA( bs->origin, 240, dir, end );
	trap_Trace( &tr, bs->origin, mins, maxs, end, bs->client, MASK_PLAYERSOLID );
	if ( tr.fraction < 1.0f ) {
		return;
	}
	if ( !RWA_SafeDirection( bs, dir, 200 ) ) {
		return;
	}
	{
		// RWA: the weave swings sideways: floor must be there left and right too
		vec3_t	side, p;
		int		k, s2;
		VectorSet( side, -dir[1], dir[0], 0 );
		for ( k = 1; k <= 3; k++ ) {
			for ( s2 = -1; s2 <= 1; s2++ ) {
				VectorMA( bs->origin, 110.0f * k, dir, p );
				VectorMA( p, 56.0f * s2, side, p );
				p[2] += 8;
				if ( !RWA_FloorBelow( bs, p ) ) {
					return;
				}
			}
		}
	}
	VectorCopy( dir, bs->sjDir );
	bs->strafeJumping = qtrue;
	bs->cntStrafeJump++;
	bs->sjSide = ( rand() & 1 ) ? 1 : -1;
	bs->sjUntil = level.time + 2500 + (int)( 2000 * bs->sk.strafeJump );
}

/*
==========================================================================
Combat footwork
==========================================================================
*/

static void RWA_CombatMove( rwaBot_t *bs, vec3_t goalDir ) {
	gentity_t	*e;
	vec3_t		toEnemy, strafe, radial, up, dir;
	float		dist, want, lo, hi, wg, ws, wr, k;
	int			interval;

	e = &g_entities[bs->enemy];
	VectorSubtract( e->r.currentOrigin, bs->origin, toEnemy );
	toEnemy[2] = 0;
	dist = VectorNormalize( toEnemy );
	VectorSet( up, 0, 0, 1 );
	CrossProduct( toEnemy, up, strafe );

	// RWA: change strafe side on an irregular rhythm (harder to predict)
	if ( level.time >= bs->strafeChange ) {
		interval = 300 + (int)( RWA_Rand() * ( 900 - 400 * bs->sk.dodge ) );
		if ( RWA_Rand() < 0.3f * bs->sk.dodge ) {
			interval /= 2;	// RWA: quick double-tap
		}
		bs->strafeChange = level.time + interval;
		if ( RWA_Rand() < 0.75f ) {
			bs->strafeDir = -bs->strafeDir;
		}
		// RWA: novices often forget to strafe at all
		if ( RWA_Rand() > bs->sk.dodge * 1.6f + 0.1f ) {
			bs->strafeDir = 0;
		} else if ( bs->strafeDir == 0 ) {
			bs->strafeDir = ( rand() & 1 ) ? 1 : -1;
		}
	}
	VectorScale( strafe, (float)bs->strafeDir, strafe );

	want = RWA_WeaponRange( bs->weapon, &lo, &hi );
	k = RWA_Clamp( ( dist - want ) / ( want + 1.0f ), -1, 1 );
	// RWA: weaker bots keep their distance, strong aggressive ones press
	k += ( 0.5f - RWA_Strength( bs ) ) * -0.4f * ( 0.5f + bs->aggression );
	if ( dist < lo ) {
		k -= 0.6f;	// RWA: inside the weapon's comfort range: back off harder
	}
	VectorScale( toEnemy, RWA_Clamp( k, -1, 1 ), radial );

	wg = ( bs->goalType == RWA_GOAL_TEAM || bs->goalType == RWA_GOAL_RETREAT ) ? 0.9f : 0.45f;
	if ( bs->goalType == RWA_GOAL_HUNT ) {
		wg = 0;	// RWA: the enemy is in sight: hold weapon range instead of running into them
	}
	ws = 1.0f * ( 0.4f + bs->sk.dodge );
	wr = 0.6f;
	VectorScale( goalDir, wg, dir );
	VectorMA( dir, ws, strafe, dir );
	VectorMA( dir, wr, radial, dir );
	dir[2] = 0;
	if ( VectorNormalize( dir ) < 0.1f ) {
		return;
	}
	if ( !RWA_SafeDirection( bs, dir, 128 ) ) {	// RWA: a full strafe step must stay on safe floor
		// RWA: try the other strafe side, then fall back to the path
		VectorMA( dir, -2.0f * ws, strafe, dir );
		dir[2] = 0;
		VectorNormalize( dir );
		bs->strafeDir = -bs->strafeDir;
		if ( !RWA_SafeDirection( bs, dir, 128 ) ) {
			bs->strafeDir = 0;	// RWA: hemmed in by drops: hold still on the path
			return;
		}
	}
	VectorCopy( dir, bs->moveDir );
	bs->moveSpeed = 400;
	// RWA: occasional hop (skill and personality), never at novice level
	if ( bs->onGround && bs->skill >= 2 && level.time >= bs->jumpTime ) {
		bs->jumpTime = level.time + 900 + (int)( RWA_Rand() * 1800 );
		if ( RWA_Rand() < bs->jumper * bs->sk.dodge * 0.6f && RWA_SafeDirection( bs, dir, 260 ) ) {	// RWA: a hop carries far
			bs->moveJump = qtrue;
		}
	}
}

/*
==========================================================================
Think: path following plus overlays
==========================================================================
*/

void RWA_MoveThink( rwaBot_t *bs ) {
	bot_initmove_t		init;
	bot_moveresult_t	result;
	bot_input_t			bi;
	gclient_t			*cl;
	vec3_t				goalDir;
	int					tfl;
	float				moved;

	cl = g_entities[bs->client].client;
	tfl = TFL_DEFAULT;
	if ( bot_rocketjump.integer && bs->skill >= 4 && RWA_HasWeapon( bs, WP_ROCKET_LAUNCHER )
		&& RWA_Ammo( bs, WP_ROCKET_LAUNCHER ) > 3 && cl->ps.stats[STAT_HEALTH] > 70 ) {
		tfl |= TFL_ROCKETJUMP;
	}
	if ( bot_grapple.integer && RWA_HasWeapon( bs, WP_GRAPPLING_HOOK ) ) {
		tfl |= TFL_GRAPPLEHOOK;
	}

	memset( &init, 0, sizeof( init ) );
	VectorCopy( cl->ps.origin, init.origin );
	VectorCopy( cl->ps.velocity, init.velocity );
	VectorSet( init.viewoffset, 0, 0, cl->ps.viewheight );
	init.entitynum = bs->client;
	init.client = bs->client;
	init.thinktime = bs->thinktime;
	init.presencetype = ( cl->ps.pm_flags & PMF_DUCKED ) ? RWA_PRESENCE_CROUCH : RWA_PRESENCE_NORMAL;
	VectorCopy( bs->viewangles, init.viewangles );
	init.or_moveflags = 0;
	if ( bs->onGround ) {
		init.or_moveflags |= MFL_ONGROUND;
	}
	if ( cl->ps.pm_flags & PMF_TIME_WATERJUMP ) {
		init.or_moveflags |= MFL_WATERJUMP;
	}
	if ( ( cl->ps.eFlags ^ bs->lastEFlags ) & EF_TELEPORT_BIT ) {
		init.or_moveflags |= MFL_TELEPORTED;
	}
	bs->lastEFlags = cl->ps.eFlags;
	trap_BotInitMoveState( bs->ms, &init );

	VectorClear( goalDir );
	bs->travelType = 0;
	if ( bs->goalType != RWA_GOAL_NONE && bs->goal.areanum > 0 ) {
		memset( &result, 0, sizeof( result ) );
		trap_BotMoveToGoal( &result, bs->ms, &bs->goal, tfl );
		trap_EA_GetInput( bs->client, bs->thinktime, &bi );
		VectorCopy( bi.dir, bs->moveDir );
		bs->moveSpeed = bi.speed;
		bs->moveJump = ( bi.actionflags & ACTION_JUMP ) ? qtrue : qfalse;
		bs->moveCrouch = ( bi.actionflags & ACTION_CROUCH ) ? qtrue : qfalse;
		bs->moveFlags = result.flags;
		bs->travelType = result.traveltype & RWA_TRAVELTYPE_MASK;
		VectorCopy( bs->moveDir, goalDir );
		if ( result.failure ) {
			// RWA: no route right now: drop this goal for a while
			if ( bs->goalItem >= 0 ) {
				bs->avoidItem[bs->goalItem] = level.time + 8000;
			}
			RWA_ClearGoal( bs );
			trap_BotResetAvoidReach( bs->ms );
		}
		if ( result.flags & ( MOVERESULT_MOVEMENTVIEW | MOVERESULT_SWIMVIEW | MOVERESULT_MOVEMENTVIEWSET ) ) {
			if ( !bs->enemyVisible || ( result.flags & MOVERESULT_MOVEMENTVIEW ) ) {
				bs->useMoveView = qtrue;
				VectorCopy( result.ideal_viewangles, bs->moveView );
			}
		}
		if ( result.flags & MOVERESULT_MOVEMENTWEAPON ) {
			bs->weapon = result.weapon;		// RWA: rocket jump / grapple
			bs->weaponTime = level.time;
			if ( bi.actionflags & ACTION_ATTACK ) {
				bs->moveAttack = qtrue;
			}
		}
		if ( result.blocked && result.blockentity >= 0 && result.blockentity < MAX_CLIENTS && bs->recoverUntil < level.time ) {
			// RWA: someone in the way: step around them
			vec3_t	up, side;
			VectorSet( up, 0, 0, 1 );
			CrossProduct( goalDir, up, side );
			if ( bs->client & 1 ) {
				VectorNegate( side, side );
			}
			// RWA: never side-step off a ledge or into lava to get past someone
			if ( !RWA_SafeDirection( bs, side, 96 ) ) {
				VectorNegate( side, side );
			}
			if ( RWA_SafeDirection( bs, side, 96 ) ) {
				VectorCopy( side, bs->recoverDir );
				bs->recoverUntil = level.time + 400;
			}
		}
	}

	// RWA: stuck watchdog
	moved = Distance( bs->origin, bs->lastPos );
	// RWA: combat footwork, dodges and waiting on an item spot go back and
	// forth on purpose: that is not being stuck
	if ( bs->enemyVisible || level.time < bs->dodgeUntil
		|| ( bs->goalType == RWA_GOAL_TIMED && Distance( bs->origin, bs->goal.origin ) < 160
			&& level.time - bs->goalPicked < 3000 ) ) {	// RWA: a timed-item spot only excuses standing still for 3 s
		moved = 65;
	}
	if ( moved > 64 || bs->moveSpeed < 50 || ( bs->moveFlags & ( MOVERESULT_WAITING | MOVERESULT_ONTOPOF_ELEVATOR | MOVERESULT_ONTOPOF_FUNCBOB ) ) ) {
		VectorCopy( bs->origin, bs->lastPos );
		bs->lastProgress = level.time;
		if ( moved > 64 ) {
			bs->stuckCount = 0;
		}
	} else if ( level.time - bs->lastProgress > 1600 ) {
		vec3_t	dir;
		int		tries;
		bs->lastProgress = level.time;
		bs->stuckCount++;
		bs->cntStuck++;
		for ( tries = 0; tries < 8; tries++ ) {
			float	a = RWA_Rand() * 2 * M_PI;
			VectorSet( dir, cos( a ), sin( a ), 0 );
			if ( RWA_SafeDirection( bs, dir, 128 ) ) {	// RWA: the whole recovery run must be safe
				break;
			}
		}
		if ( tries >= 8 ) {
			VectorClear( dir );	// RWA: nowhere safe: just hop in place
		}
		VectorCopy( dir, bs->recoverDir );
		bs->recoverUntil = level.time + 600;
		bs->strafeJumping = qfalse;
		trap_BotResetAvoidReach( bs->ms );
		if ( bs->stuckCount >= 2 ) {
			if ( bs->goalItem >= 0 ) {
				bs->avoidItem[bs->goalItem] = level.time + 10000;
			}
			RWA_ClearGoal( bs );
			trap_BotResetMoveState( bs->ms );
			bs->stuckCount = 0;
		}
	}

	// RWA: re-check the recovery direction every think; stop at an edge
	if ( level.time < bs->recoverUntil && bs->onGround && VectorLength( bs->recoverDir ) > 0.5f
		&& !RWA_SafeDirection( bs, bs->recoverDir, 48 ) ) {
		bs->recoverUntil = 0;
	}
	if ( level.time < bs->recoverUntil ) {
		VectorCopy( bs->recoverDir, bs->moveDir );
		bs->moveSpeed = ( VectorLength( bs->recoverDir ) > 0.5f ) ? 400 : 0;
		// RWA: hop only to clear something in the way, never toward a drop
		if ( bs->onGround && bs->stuckCount > 0 && RWA_BlockedAhead( bs, bs->recoverDir ) ) {
			bs->moveJump = qtrue;
		}
		return;
	}

	if ( bs->onGround ) {
		RWA_MissileDodge( bs );
	}
	// RWA: running out of air under water: swim straight up, keep drifting toward the goal
	if ( g_entities[bs->client].waterlevel >= 3 && level.time > cl->airOutTime - 7000 ) {
		vec3_t	air;
		if ( RWA_FindAir( bs, air ) ) {
			VectorSubtract( air, bs->origin, bs->moveDir );
			VectorNormalize( bs->moveDir );
		} else {
			// RWA: no air spot found: the path is the best bet out
			VectorCopy( goalDir, bs->moveDir );
			bs->moveDir[2] += 0.3f;
		}
		bs->moveSpeed = 400;
		bs->moveJump = qtrue;
		bs->strafeJumping = qfalse;
		return;
	}
	// RWA: in the air the path code keeps air control (jump pads, ledges)
	if ( !bs->onGround ) {
		if ( bs->strafeJumping ) {
			RWA_StrafeJumpCheck( bs, tfl );
		}
		return;
	}
	if ( level.time < bs->dodgeUntil && VectorLength( bs->dodgeDir ) > 0.5f ) {
		VectorCopy( bs->dodgeDir, bs->moveDir );
		bs->moveSpeed = 400;
		bs->strafeJumping = qfalse;
		return;
	}

	if ( bs->enemyVisible && bs->enemy >= 0 && !bs->useMoveView
		&& ( bs->travelType == 0 || bs->travelType == RWA_TRAVEL_WALK || bs->travelType == RWA_TRAVEL_CROUCH ) ) {
		RWA_CombatMove( bs, goalDir );
		bs->strafeJumping = qfalse;
		return;
	}
	RWA_StrafeJumpCheck( bs, tfl );
}

/*
==========================================================================
Frame: turn the movement into a usercmd
==========================================================================
*/

static void RWA_StrafeJumpFrame( rwaBot_t *bs, usercmd_t *ucmd ) {
	gclient_t	*cl;
	vec3_t		hv, ang;
	float		speed, velYaw, wantYaw, diff, accel, c, theta, wishYaw;
	int			turn;

	cl = g_entities[bs->client].client;
	VectorCopy( cl->ps.velocity, hv );
	hv[2] = 0;
	speed = VectorLength( hv );
	vectoangles( bs->sjDir, ang );
	wantYaw = ang[YAW];
	if ( speed < 200 ) {
		velYaw = wantYaw;
	} else {
		vectoangles( hv, ang );
		velYaw = ang[YAW];
	}
	diff = AngleSubtract( wantYaw, velYaw );
	if ( fabs( diff ) > 3 ) {
		turn = diff > 0 ? 1 : -1;
	} else {
		turn = bs->sjSide;	// RWA: gentle weave down a straight
	}
	// RWA: best air-acceleration angle for Q3 physics (wishspeed minus one frame of accel)
	accel = pm_airaccelerate * 0.05f * cl->ps.speed;
	c = ( speed > 1 ) ? ( cl->ps.speed - accel ) / speed : 1;
	if ( c > 1 ) {
		c = 1;
	}
	theta = atan2( sqrt( 1.0f - c * c ), c ) * ( 180.0f / M_PI );	// RWA: acos (not in the QVM libc)
	theta *= 1.0f + RWA_CRand() * 0.2f * ( 1.0f - bs->sk.strafeJump );
	if ( theta > fabs( diff ) + 15 && fabs( diff ) > 3 ) {
		theta = fabs( diff ) + 15;
	}
	wishYaw = velYaw + turn * theta;
	ucmd->forwardmove = 127;
	if ( turn > 0 ) {
		ucmd->rightmove = -127;
		bs->viewangles[YAW] = AngleMod( wishYaw - 45 );
	} else {
		ucmd->rightmove = 127;
		bs->viewangles[YAW] = AngleMod( wishYaw + 45 );
	}
	bs->viewangles[PITCH] = 0;
	bs->angVel[0] = bs->angVel[1] = 0;
	if ( cl->ps.groundEntityNum != ENTITYNUM_NONE ) {
		// RWA: hop on landing (release the button in the air so stock no-autohop works)
		ucmd->upmove = 127;
		bs->sjSide = -bs->sjSide;
	} else {
		ucmd->upmove = 0;
	}
	if ( speed < 250 && cl->ps.groundEntityNum != ENTITYNUM_NONE ) {
		// RWA: build speed with a straight run first
		ucmd->rightmove = 0;
		bs->viewangles[YAW] = wantYaw;
	}
}

void RWA_MoveFrame( rwaBot_t *bs, usercmd_t *ucmd, float dt ) {
	gclient_t	*cl;
	vec3_t		angles, forward, right, dir;
	float		f, r, u, m, speed;

	(void)dt;
	cl = g_entities[bs->client].client;
	if ( bs->strafeJumping && !bs->aimAtEnemy && !bs->useMoveView ) {
		RWA_StrafeJumpFrame( bs, ucmd );
		return;
	}
	VectorCopy( bs->moveDir, dir );
	speed = bs->moveSpeed;
	if ( speed > 0 && VectorLength( dir ) > 0.01f ) {
		angles[YAW] = bs->viewangles[YAW];
		angles[PITCH] = ( g_entities[bs->client].waterlevel >= 2 || cl->ps.powerups[PW_FLIGHT] ) ? bs->viewangles[PITCH] : 0;
		angles[ROLL] = 0;
		AngleVectors( angles, forward, right, NULL );
		speed = speed * 127.0f / 400.0f;
		f = DotProduct( forward, dir );
		r = DotProduct( right, dir );
		u = ( g_entities[bs->client].waterlevel >= 2 || cl->ps.powerups[PW_FLIGHT] ) ? dir[2] : 0;
		m = fabs( f );
		if ( fabs( r ) > m ) {
			m = fabs( r );
		}
		if ( fabs( u ) > m ) {
			m = fabs( u );
		}
		if ( m > 0.001f ) {
			ucmd->forwardmove = (signed char)RWA_Clamp( f * speed / m, -127, 127 );
			ucmd->rightmove = (signed char)RWA_Clamp( r * speed / m, -127, 127 );
			ucmd->upmove = (signed char)RWA_Clamp( u * speed / m, -127, 127 );
		}
	}
	if ( bs->moveJump ) {
		// RWA: release between hops so a held jump never blocks the next one
		if ( bs->lastucmd.upmove > 0 && cl->ps.groundEntityNum != ENTITYNUM_NONE ) {
			ucmd->upmove = 0;
		} else {
			ucmd->upmove = 127;
		}
	} else if ( bs->moveCrouch ) {
		ucmd->upmove = -127;
	}
	if ( bs->moveWalk ) {
		ucmd->buttons |= BUTTON_WALKING;
	}
}
