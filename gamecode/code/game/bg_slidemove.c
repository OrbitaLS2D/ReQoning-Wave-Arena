// Copyright (C) 1999-2000 Id Software, Inc.
//
// bg_slidemove.c -- part of bg_pmove functionality

#include "q_shared.h"
#include "bg_public.h"
#include "bg_local.h"

/*

input: origin, velocity, bounds, groundPlane, trace function

output: origin, velocity, impacts, stairup boolean

*/

/*
==================
PM_SlideMove

Returns qtrue if the velocity was clipped in some way
==================
*/
#define	MAX_CLIP_PLANES	5
qboolean	PM_SlideMove( qboolean gravity ) {
	int			bumpcount, numbumps;
	vec3_t		dir;
	float		d;
	int			numplanes;
	vec3_t		planes[MAX_CLIP_PLANES];
	vec3_t		primal_velocity;
	vec3_t		clipVelocity;
	int			i, j, k;
	trace_t	trace;
	vec3_t		end;
	float		time_left;
	float		into;
	vec3_t		endVelocity;
	vec3_t		endClipVelocity;
	
	numbumps = 4;

	VectorCopy (pm->ps->velocity, primal_velocity);

	if ( gravity ) {
		VectorCopy( pm->ps->velocity, endVelocity );
		endVelocity[2] -= pm->ps->gravity * pml.frametime;
		pm->ps->velocity[2] = ( pm->ps->velocity[2] + endVelocity[2] ) * 0.5;
		primal_velocity[2] = endVelocity[2];
		if ( pml.groundPlane ) {
			// slide along the ground plane
			PM_ClipVelocity (pm->ps->velocity, pml.groundTrace.plane.normal, 
				pm->ps->velocity, OVERCLIP );
		}
	}

	time_left = pml.frametime;

	// never turn against the ground plane
	if ( pml.groundPlane ) {
		numplanes = 1;
		VectorCopy( pml.groundTrace.plane.normal, planes[0] );
	} else {
		numplanes = 0;
	}

	// never turn against original velocity
	VectorNormalize2( pm->ps->velocity, planes[numplanes] );
	numplanes++;

	for ( bumpcount=0 ; bumpcount < numbumps ; bumpcount++ ) {

		// calculate position we are trying to move to
		VectorMA( pm->ps->origin, time_left, pm->ps->velocity, end );

		// see if we can make it there
		pm->trace ( &trace, pm->ps->origin, pm->mins, pm->maxs, end, pm->ps->clientNum, pm->tracemask);

		if (trace.allsolid) {
			// entity is completely trapped in another solid
			pm->ps->velocity[2] = 0;	// don't build up falling damage, but allow sideways acceleration
			return qtrue;
		}

		if (trace.fraction > 0) {
			// actually covered some distance
			VectorCopy (trace.endpos, pm->ps->origin);
		}

		if (trace.fraction == 1) {
			 break;		// moved the entire distance
		}

		// save entity for contact
		PM_AddTouchEnt( trace.entityNum );

		time_left -= time_left * trace.fraction;

		if (numplanes >= MAX_CLIP_PLANES) {
			// this shouldn't really happen
			VectorClear( pm->ps->velocity );
			return qtrue;
		}

		//
		// if this is the same plane we hit before, nudge velocity
		// out along it, which fixes some epsilon issues with
		// non-axial planes
		//
		for ( i = 0 ; i < numplanes ; i++ ) {
			if ( DotProduct( trace.plane.normal, planes[i] ) > 0.99 ) {
				VectorAdd( trace.plane.normal, pm->ps->velocity, pm->ps->velocity );
				break;
			}
		}
		if ( i < numplanes ) {
			continue;
		}
		VectorCopy (trace.plane.normal, planes[numplanes]);
		numplanes++;

		//
		// modify velocity so it parallels all of the clip planes
		//

		// find a plane that it enters
		for ( i = 0 ; i < numplanes ; i++ ) {
			into = DotProduct( pm->ps->velocity, planes[i] );
			if ( into >= 0.1 ) {
				continue;		// move doesn't interact with the plane
			}

			// see how hard we are hitting things
			if ( -into > pml.impactSpeed ) {
				pml.impactSpeed = -into;
			}

			// slide along the plane
			PM_ClipVelocity (pm->ps->velocity, planes[i], clipVelocity, OVERCLIP );

			// slide along the plane
			PM_ClipVelocity (endVelocity, planes[i], endClipVelocity, OVERCLIP );

			// see if there is a second plane that the new move enters
			for ( j = 0 ; j < numplanes ; j++ ) {
				if ( j == i ) {
					continue;
				}
				if ( DotProduct( clipVelocity, planes[j] ) >= 0.1 ) {
					continue;		// move doesn't interact with the plane
				}

				// try clipping the move to the plane
				PM_ClipVelocity( clipVelocity, planes[j], clipVelocity, OVERCLIP );
				PM_ClipVelocity( endClipVelocity, planes[j], endClipVelocity, OVERCLIP );

				// see if it goes back into the first clip plane
				if ( DotProduct( clipVelocity, planes[i] ) >= 0 ) {
					continue;
				}

				// slide the original velocity along the crease
				CrossProduct (planes[i], planes[j], dir);
				VectorNormalize( dir );
				d = DotProduct( dir, pm->ps->velocity );
				VectorScale( dir, d, clipVelocity );

				CrossProduct (planes[i], planes[j], dir);
				VectorNormalize( dir );
				d = DotProduct( dir, endVelocity );
				VectorScale( dir, d, endClipVelocity );

				// see if there is a third plane the the new move enters
				for ( k = 0 ; k < numplanes ; k++ ) {
					if ( k == i || k == j ) {
						continue;
					}
					if ( DotProduct( clipVelocity, planes[k] ) >= 0.1 ) {
						continue;		// move doesn't interact with the plane
					}

					// stop dead at a tripple plane interaction
					VectorClear( pm->ps->velocity );
					return qtrue;
				}
			}

			// if we have fixed all interactions, try another move
			VectorCopy( clipVelocity, pm->ps->velocity );
			VectorCopy( endClipVelocity, endVelocity );
			break;
		}
	}

	if ( gravity ) {
		VectorCopy( endVelocity, pm->ps->velocity );
	}

	// don't change velocity if in a timer (FIXME: is this correct?)
	if ( pm->ps->pm_time ) {
		VectorCopy( primal_velocity, pm->ps->velocity );
	}

	return ( bumpcount != 0 );
}

/*
==================
PM_StepSlideMove

==================
*/
/*
==================
PM_StepJump

RWA: QL pmove_StepJump (default 1): running up a step with jump held jumps
off it, which is also what lets a player holding jump hop from a jump pad up
onto the platform at the top. With QL pmove_CrouchStepJump (default 1, 0 in
the QL duel factory) a crouched player rising onto a step jumps again.
"end" is where the move was headed.
==================
*/
static void PM_StepJump( const vec3_t end ) {
	vec3_t		probeStart, probeEnd, mins, maxs, below;
	trace_t		trace;
	qboolean	crouchStep = pm->duelPhysics ? qfalse : qtrue;

	if ( !PM_CanJump() && !( crouchStep && PM_CanCrouchStepJump() ) ) {
		return;
	}

	// there must be walkable ground within a step of where the move was headed
	VectorCopy( end, probeStart );
	probeStart[2] = PM_STEP_HEIGHT + end[2];
	VectorCopy( end, probeEnd );
	probeEnd[2] = end[2] - PM_STEP_HEIGHT;
	pm->trace( &trace, probeStart, pm->mins, pm->maxs, probeEnd, pm->ps->clientNum, pm->tracemask );
	if ( trace.allsolid || trace.startsolid || trace.plane.normal[2] < MIN_WALK_NORMAL ) {
		return;
	}

	if ( PM_CanJump() ) {
		pml.stepJumping = qtrue;
		PM_DoJump();
		pml.stepJumping = qfalse;
		return;
	}

	if ( crouchStep && PM_CanCrouchStepJump() ) {
		// a slightly narrower box must find ground within 64 units below
		VectorSet( mins, pm->mins[0] + 1.0f, pm->mins[1] + 1.0f, pm->mins[2] );
		VectorSet( maxs, pm->maxs[0] - 1.0f, pm->maxs[1] - 1.0f, pm->maxs[2] );
		VectorCopy( pm->ps->origin, below );
		below[2] = pm->ps->origin[2] - 64.0f;
		pm->trace( &trace, pm->ps->origin, mins, maxs, below, pm->ps->clientNum, pm->tracemask );
		if ( trace.fraction != 1.0f ) {
			pml.noRampJump = qtrue;
			PM_DoJump();
			pml.noRampJump = qfalse;
		}
	}
}

/*
==================
PM_StepSlideMove

RWA: step height 22 (QL pmove_StepHeight). In ReQVM a rising player must hold
jump to step up; otherwise Q3's check applies (QL pmove_AirSteps 0). This
intentionally differs from QL's default pmove_AirSteps 1. ReQPM keeps the
QL pmove_AirSteps 1 behavior.
==================
*/
void PM_StepSlideMove( qboolean gravity ) {
	vec3_t		start_o, start_v;
	vec3_t		end;
	trace_t		trace;
	vec3_t		up, down;
	float		stepSize, delta;
	int			i;

	VectorCopy (pm->ps->origin, start_o);
	VectorCopy (pm->ps->velocity, start_v);

	if ( PM_SlideMove( gravity ) == 0 ) {
		return;		// we got exactly where we wanted to go first try
	}

	// where the move was headed
	for ( i = 0; i < 3; i++ ) {
		end[i] = pml.frametime * start_v[i] + start_o[i];
	}

	// RWA: ReQVM rising without jump: Q3 check (FnQL pmove_AirSteps 0).
	// Never step up while rising unless the move was headed for ground within a step.
	if ( !( pm->ps->pm_flags & PMF_AIR_CONTROL ) && start_v[2] > 0 && pm->cmd.upmove <= 0 ) {
		pm->trace( &trace, start_o, pm->mins, pm->maxs, end, pm->ps->clientNum, pm->tracemask );
		VectorCopy( trace.endpos, end );
		VectorCopy( end, down );
		down[2] = end[2] - PM_STEP_HEIGHT;
		pm->trace( &trace, end, pm->mins, pm->maxs, down, pm->ps->clientNum, pm->tracemask );
		if ( trace.fraction == 1.0f || trace.plane.normal[2] < MIN_WALK_NORMAL ) {
			return;
		}
	}

	VectorCopy (start_o, up);
	up[2] += PM_STEP_HEIGHT;

	// test the player position if they were a stepheight higher
	pm->trace (&trace, start_o, pm->mins, pm->maxs, up, pm->ps->clientNum, pm->tracemask);
	if ( trace.allsolid ) {
		if ( pm->debugLevel ) {
			Com_Printf("%i:bend can't step\n", c_pmove);
		}
		return;		// can't step up
	}

	stepSize = trace.endpos[2] - start_o[2];
	// try slidemove from this position
	VectorCopy (trace.endpos, pm->ps->origin);
	VectorCopy (start_v, pm->ps->velocity);

	PM_SlideMove( gravity );

	// push down the final amount
	VectorCopy (pm->ps->origin, down);
	down[2] -= stepSize;
	pm->trace (&trace, pm->ps->origin, pm->mins, pm->maxs, down, pm->ps->clientNum, pm->tracemask);
	if ( !trace.allsolid ) {
		VectorCopy (trace.endpos, pm->ps->origin);
	}
	if ( trace.fraction < 1.0 ) {
		PM_ClipVelocity( pm->ps->velocity, trace.plane.normal, pm->ps->velocity, OVERCLIP );
	}

	// RWA: QL only counts a step when the direct path from the start to the
	// stepped position is blocked (FnQL PM_StepSlideMove). Without this, a player
	// launched by a jump pad who brushes the pad's rim or a wall while rising
	// counted as stepping, and holding jump turned that into a step jump that
	// replaced the pad's launch with a normal jump.
	pm->trace( &trace, start_o, pm->mins, pm->maxs, pm->ps->origin, pm->ps->clientNum, pm->tracemask );
	if ( !( trace.fraction < 1.0f ) ) {
		return;
	}

	// use the step move
	delta = pm->ps->origin[2] - start_o[2];
	if ( delta > 2 && pm->ps->pm_type != PM_DEAD ) {
		if ( delta < 7 ) {
			PM_AddEvent( EV_STEP_4 );
		} else if ( delta < 11 ) {
			PM_AddEvent( EV_STEP_8 );
		} else if ( delta < 15 ) {
			PM_AddEvent( EV_STEP_12 );
		} else {
			PM_AddEvent( EV_STEP_16 );
		}
	}

	// RWA: QL stepping up in the air (pmove_AirSteps) costs 3% of the horizontal speed
	if ( !pml.groundPlane && delta > 0 && start_v[2] > 0 ) {
		pm->ps->velocity[0] *= 1.0f - 0.03f;
		pm->ps->velocity[1] *= 1.0f - 0.03f;
	}

	// RWA: QL pmove_StepJump
	if ( pm->ps->pm_type == PM_NORMAL && delta > 0 && pm->waterlevel < 2 ) {
		PM_StepJump( end );
	}

	if ( pm->debugLevel ) {
		Com_Printf("%i:stepped\n", c_pmove);
	}
}
