// Copyright (C) 1999-2000 Id Software, Inc.
//
#include "g_local.h"

#define	MISSILE_PRESTEP_TIME	50

/*
================
G_BounceMissile

================
*/
void G_BounceMissile( gentity_t *ent, trace_t *trace ) {
	vec3_t	velocity;
	float	dot;
	int		hitTime;

	// reflect the velocity on the trace plane
	hitTime = level.previousTime + ( level.time - level.previousTime ) * trace->fraction;
	BG_EvaluateTrajectoryDelta( &ent->s.pos, hitTime, velocity );
	dot = DotProduct( velocity, trace->plane.normal );
	VectorMA( velocity, -2*dot, trace->plane.normal, ent->s.pos.trDelta );

	if ( ent->s.eFlags & EF_BOUNCE_HALF ) {
		VectorScale( ent->s.pos.trDelta, 0.65, ent->s.pos.trDelta );
		// check for stop
		if ( trace->plane.normal[2] > 0.2 && VectorLength( ent->s.pos.trDelta ) < 40 ) {
			G_SetOrigin( ent, trace->endpos );
			ent->s.time = level.time / 4;
			return;
		}
	}

	VectorAdd( ent->r.currentOrigin, trace->plane.normal, ent->r.currentOrigin);
	VectorCopy( ent->r.currentOrigin, ent->s.pos.trBase );
	ent->s.pos.trTime = level.time;
}


/*
================
G_ExplodeMissile

Explode a missile without an impact
================
*/
void G_ExplodeMissile( gentity_t *ent ) {
	vec3_t		dir;
	vec3_t		origin;
	int			ownerKills = 0, ownerDeaths = 0;	// RWA: Ratmod Kamikaze award

	BG_EvaluateTrajectory( &ent->s.pos, level.time, origin );
	SnapVector( origin );
	G_SetOrigin( ent, origin );

	// we don't have a valid direction, so just point straight up
	dir[0] = dir[1] = 0;
	dir[2] = 1;

	ent->s.eType = ET_GENERAL;
	G_AddEvent( ent, EV_MISSILE_MISS, DirToByte( dir ) );

	ent->freeAfterEvent = qtrue;

	// RWA: Ratmod Kamikaze award: the owner's kills and deaths before the blast
	if ( ent->parent && ent->parent->client ) {
		ownerKills = ent->parent->client->awardTrack.kills;
		ownerDeaths = ent->parent->client->awardTrack.deaths;
	}

	// splash damage
	if ( ent->splashDamage ) {
		if( G_RadiusDamage( ent->r.currentOrigin, ent->parent, ent->splashDamage, ent->splashRadius, ent
			, ent->splashMethodOfDeath ) ) {
			g_entities[ent->r.ownerNum].client->accuracy_hits++;
			G_RwaStatHit( &g_entities[ent->r.ownerNum], ent->s.weapon );	// RWA
		}
	}

	trap_LinkEntity( ent );

	G_CheckKamikazeAward( ent->parent, ownerKills, ownerDeaths );	// RWA
}


#ifdef MISSIONPACK
/*
================
ProximityMine_Explode
================
*/
static void ProximityMine_Explode( gentity_t *mine ) {
	G_ExplodeMissile( mine );
	// if the prox mine has a trigger free it
	if (mine->activator) {
		G_FreeEntity(mine->activator);
		mine->activator = NULL;
	}
}

/*
================
ProximityMine_Die
================
*/
static void ProximityMine_Die( gentity_t *ent, gentity_t *inflictor, gentity_t *attacker, int damage, int mod ) {
	ent->think = ProximityMine_Explode;
	ent->nextthink = level.time + 1;
}

/*
================
ProximityMine_Trigger
================
*/
void ProximityMine_Trigger( gentity_t *trigger, gentity_t *other, trace_t *trace ) {
	vec3_t		v;
	gentity_t	*mine;

	if( !other->client ) {
		return;
	}

	// trigger is a cube, do a distance test now to act as if it's a sphere
	VectorSubtract( trigger->s.pos.trBase, other->s.pos.trBase, v );
	if( VectorLength( v ) > trigger->parent->splashRadius ) {
		return;
	}


	if ( g_gametype.integer >= GT_TEAM ) {
		// don't trigger same team mines
		if (trigger->parent->s.generic1 == other->client->sess.sessionTeam) {
			return;
		}
	}

	// ok, now check for ability to damage so we don't get triggered thru walls, closed doors, etc...
	if( !CanDamage( other, trigger->s.pos.trBase ) ) {
		return;
	}

	// trigger the mine!
	mine = trigger->parent;
	mine->s.loopSound = 0;
	G_AddEvent( mine, EV_PROXIMITY_MINE_TRIGGER, 0 );
	mine->nextthink = level.time + 500;

	G_FreeEntity( trigger );
}

/*
================
ProximityMine_Activate
================
*/
static void ProximityMine_Activate( gentity_t *ent ) {
	gentity_t	*trigger;
	float		r;

	ent->think = ProximityMine_Explode;
	ent->nextthink = level.time + RWA_PROXMINE_TIMEOUT_MS;	// RWA: was g_proxMineTimeout

	ent->takedamage = qtrue;
	ent->health = 1;
	ent->die = ProximityMine_Die;

	ent->s.loopSound = G_SoundIndex( "sound/weapons/proxmine/wstbtick.wav" );

	// build the proximity trigger
	trigger = G_Spawn ();

	trigger->classname = "proxmine_trigger";

	r = ent->splashRadius;
	VectorSet( trigger->r.mins, -r, -r, -r );
	VectorSet( trigger->r.maxs, r, r, r );

	G_SetOrigin( trigger, ent->s.pos.trBase );

	trigger->parent = ent;
	trigger->r.contents = CONTENTS_TRIGGER;
	trigger->touch = ProximityMine_Trigger;

	trap_LinkEntity (trigger);

	// set pointer to trigger so the entity can be freed when the mine explodes
	ent->activator = trigger;
}

/*
================
ProximityMine_ExplodeOnPlayer
================
*/
static void ProximityMine_ExplodeOnPlayer( gentity_t *mine ) {
	gentity_t	*player;

	player = mine->enemy;
	player->client->ps.eFlags &= ~EF_TICKING;

	if ( player->client->invulnerabilityTime > level.time ) {
		G_Damage( player, mine->parent, mine->parent, vec3_origin, mine->s.origin, 1000, DAMAGE_NO_KNOCKBACK, MOD_JUICED );
		player->client->invulnerabilityTime = 0;
		G_TempEntity( player->client->ps.origin, EV_JUICED );
	}
	else {
		G_SetOrigin( mine, player->s.pos.trBase );
		// make sure the explosion gets to the client
		mine->r.svFlags &= ~SVF_NOCLIENT;
		mine->splashMethodOfDeath = MOD_PROXIMITY_MINE;
		G_ExplodeMissile( mine );
	}
}

/*
================
ProximityMine_Player
================
*/
static void ProximityMine_Player( gentity_t *mine, gentity_t *player ) {
	if( mine->s.eFlags & EF_NODRAW ) {
		return;
	}

	G_AddEvent( mine, EV_PROXIMITY_MINE_STICK, 0 );

	if( player->s.eFlags & EF_TICKING ) {
		player->activator->splashDamage += mine->splashDamage;
		player->activator->splashRadius *= 1.50;
		mine->think = G_FreeEntity;
		mine->nextthink = level.time;
		return;
	}

	player->client->ps.eFlags |= EF_TICKING;
	player->activator = mine;

	mine->s.eFlags |= EF_NODRAW;
	mine->r.svFlags |= SVF_NOCLIENT;
	mine->s.pos.trType = TR_LINEAR;
	VectorClear( mine->s.pos.trDelta );

	mine->enemy = player;
	mine->think = ProximityMine_ExplodeOnPlayer;
	if ( player->client->invulnerabilityTime > level.time ) {
		mine->nextthink = level.time + 2 * 1000;
	}
	else {
		mine->nextthink = level.time + 10 * 1000;
	}
}
#endif

/*
================
G_MissileImpact
================
*/
void G_MissileImpact( gentity_t *ent, trace_t *trace ) {
	gentity_t		*other;
	qboolean		hitClient = qfalse;
#ifdef MISSIONPACK
	vec3_t			forward, impactpoint, bouncedir;
	int				eFlags;
#endif
	other = &g_entities[trace->entityNum];

	// check for bounce
	if ( !other->takedamage &&
		( ent->s.eFlags & ( EF_BOUNCE | EF_BOUNCE_HALF ) ) ) {
		G_BounceMissile( ent, trace );
		G_AddEvent( ent, EV_GRENADE_BOUNCE, 0 );
		return;
	}

#ifdef MISSIONPACK
	if ( other->takedamage ) {
		if ( ent->s.weapon != WP_PROX_LAUNCHER ) {
			if ( other->client && other->client->invulnerabilityTime > level.time ) {
				//
				VectorCopy( ent->s.pos.trDelta, forward );
				VectorNormalize( forward );
				if (G_InvulnerabilityEffect( other, forward, ent->s.pos.trBase, impactpoint, bouncedir )) {
					VectorCopy( bouncedir, trace->plane.normal );
					eFlags = ent->s.eFlags & EF_BOUNCE_HALF;
					ent->s.eFlags &= ~EF_BOUNCE_HALF;
					G_BounceMissile( ent, trace );
					ent->s.eFlags |= eFlags;
				}
				ent->target_ent = other;
				return;
			}
		}
	}
#endif
	// impact damage
	if (other->takedamage) {
		// FIXME: wrong damage direction?
		if ( ent->damage ) {
			vec3_t	velocity;

			if( LogAccuracyHit( other, &g_entities[ent->r.ownerNum] ) ) {
				g_entities[ent->r.ownerNum].client->accuracy_hits++;
				G_RwaStatHit( &g_entities[ent->r.ownerNum], ent->s.weapon );	// RWA
				hitClient = qtrue;
			}
			BG_EvaluateTrajectoryDelta( &ent->s.pos, level.time, velocity );
			if ( VectorLength( velocity ) == 0 ) {
				velocity[2] = 1;	// stepped on a grenade
			}
			G_Damage (other, ent, &g_entities[ent->r.ownerNum], velocity,
				ent->s.origin, ent->damage, 
				0, ent->methodOfDeath);
		}
	}

#ifdef MISSIONPACK
	if( ent->s.weapon == WP_PROX_LAUNCHER ) {
		if( ent->s.pos.trType != TR_GRAVITY ) {
			return;
		}

		// if it's a player, stick it on to them (flag them and remove this entity)
		if( other->s.eType == ET_PLAYER && other->health > 0 ) {
			ProximityMine_Player( ent, other );
			return;
		}

		SnapVectorTowards( trace->endpos, ent->s.pos.trBase );
		G_SetOrigin( ent, trace->endpos );
		ent->s.pos.trType = TR_STATIONARY;
		VectorClear( ent->s.pos.trDelta );

		G_AddEvent( ent, EV_PROXIMITY_MINE_STICK, trace->surfaceFlags );

		ent->think = ProximityMine_Activate;
		ent->nextthink = level.time + 2000;

		vectoangles( trace->plane.normal, ent->s.angles );
		ent->s.angles[0] += 90;

		// link the prox mine to the other entity
		ent->enemy = other;
		ent->die = ProximityMine_Die;
		VectorCopy(trace->plane.normal, ent->movedir);
		VectorSet(ent->r.mins, -4, -4, -4);
		VectorSet(ent->r.maxs, 4, 4, 4);
		trap_LinkEntity(ent);

		return;
	}
#endif

	if (!strcmp(ent->classname, "hook")) {
		gentity_t *nent;
		vec3_t v;

		nent = G_Spawn();
		if ( other->takedamage && other->client ) {

			G_AddEvent( nent, EV_MISSILE_HIT, DirToByte( trace->plane.normal ) );
			nent->s.otherEntityNum = other->s.number;

			ent->enemy = other;

			v[0] = other->r.currentOrigin[0] + (other->r.mins[0] + other->r.maxs[0]) * 0.5;
			v[1] = other->r.currentOrigin[1] + (other->r.mins[1] + other->r.maxs[1]) * 0.5;
			v[2] = other->r.currentOrigin[2] + (other->r.mins[2] + other->r.maxs[2]) * 0.5;

			SnapVectorTowards( v, ent->s.pos.trBase );	// save net bandwidth
		} else {
			VectorCopy(trace->endpos, v);
			G_AddEvent( nent, EV_MISSILE_MISS, DirToByte( trace->plane.normal ) );
			ent->enemy = NULL;
		}

		SnapVectorTowards( v, ent->s.pos.trBase );	// save net bandwidth

		nent->freeAfterEvent = qtrue;
		nent->s.weapon = ent->s.weapon;	// RWA: so clients know the impact is the hook (LG wall mark)
		// change over to a normal entity right at the point of impact
		nent->s.eType = ET_GENERAL;
		ent->s.eType = ET_GRAPPLE;

		G_SetOrigin( ent, v );
		G_SetOrigin( nent, v );

		ent->think = Weapon_HookThink;
		ent->nextthink = level.time + FRAMETIME;

		ent->parent->client->ps.pm_flags |= PMF_GRAPPLE_PULL;
		VectorCopy( ent->r.currentOrigin, ent->parent->client->ps.grapplePoint);

		trap_LinkEntity( ent );
		trap_LinkEntity( nent );

		return;
	}

	// is it cheaper in bandwidth to just remove this ent and create a new
	// one, rather than changing the missile into the explosion?

	if ( other->takedamage && other->client ) {
		G_AddEvent( ent, EV_MISSILE_HIT, DirToByte( trace->plane.normal ) );
		ent->s.otherEntityNum = other->s.number;
	} else if( trace->surfaceFlags & SURF_METALSTEPS ) {
		G_AddEvent( ent, EV_MISSILE_MISS_METAL, DirToByte( trace->plane.normal ) );
	} else {
		G_AddEvent( ent, EV_MISSILE_MISS, DirToByte( trace->plane.normal ) );
	}

	ent->freeAfterEvent = qtrue;

	// change over to a normal entity right at the point of impact
	ent->s.eType = ET_GENERAL;

	SnapVectorTowards( trace->endpos, ent->s.pos.trBase );	// save net bandwidth

	G_SetOrigin( ent, trace->endpos );

	// splash damage (doesn't apply to person directly hit)
	if ( ent->splashDamage ) {
		if( G_RadiusDamage( trace->endpos, ent->parent, ent->splashDamage, ent->splashRadius, 
			other, ent->splashMethodOfDeath ) ) {
			if( !hitClient ) {
				g_entities[ent->r.ownerNum].client->accuracy_hits++;
				G_RwaStatHit( &g_entities[ent->r.ownerNum], ent->s.weapon );	// RWA
			}
		}
	}

	trap_LinkEntity( ent );
}


#define RWA_MISSILE_EXIT_FLOOR	128	// RWA: how far under a teleporter destination its floor is looked for

/*
================
G_TeleportMissile

RWA: Ratmod G_TeleportMissile (ratoa_gamecode, GPL v2): send a missile that
hit a trigger_teleport to its destination, keeping its speed and turning its
direction with the exit; the teleport sound plays at both ends
RWA: it comes out at a standing player's eye/muzzle height over the
destination and only its heading turns (pitch is kept), so a shot goes where
it was aimed
================
*/
static void G_TeleportMissile( gentity_t *ent, trace_t *trace, gentity_t *portal ) {
	gentity_t	*dest;
	gentity_t	*tent;
	vec3_t		velocity;
	int			hitTime;
	float		inYaw;		// RWA: heading into the portal (radians)
	float		turn, s, c;	// RWA: yaw turn from the entry to the exit
	vec3_t		exitEnd;	// RWA: eye height over the destination
	trace_t		exitTr;		// RWA: low ceiling check at the exit

	dest = G_PickTarget( portal->target );
	if ( !dest ) {
		return;
	}

	tent = G_TempEntity( ent->r.currentOrigin, EV_MISSILE_TELEPORT );
	tent->r.svFlags |= SVF_BROADCAST;

	// velocity where the missile hit the portal
	hitTime = level.previousTime + ( level.time - level.previousTime ) * trace->fraction;
	BG_EvaluateTrajectoryDelta( &ent->s.pos, hitTime, velocity );

	// RWA: was Ratmod's Euler angle difference fed to AngleVectors/VectorRotate.
	// That is right for a level side entry, but through the top or bottom
	// face of the trigger (portal pitch +-90) it always sent the missile
	// along world +X whatever the destination faced, and with no plane
	// (started inside the trigger) the zero normal gave a pitched, skewed exit.
	// Now: heading into the portal = the side face it hit (pointing in), else
	// the missile's own heading, else the destination's; the velocity turns
	// about Z by (destination yaw - that heading), so level stays level and
	// up/down keep the same pitch.
	if ( ( trace->plane.normal[0] != 0 || trace->plane.normal[1] != 0 )	// RWA
		&& DotProduct( trace->plane.normal, velocity ) < 0 ) {	// RWA
		inYaw = atan2( -trace->plane.normal[1], -trace->plane.normal[0] );	// RWA
	} else if ( velocity[0] != 0 || velocity[1] != 0 ) {	// RWA
		inYaw = atan2( velocity[1], velocity[0] );	// RWA
	} else {	// RWA
		inYaw = DEG2RAD( dest->s.angles[YAW] );	// RWA: straight up/down: no turn
	}	// RWA
	turn = DEG2RAD( dest->s.angles[YAW] ) - inYaw;	// RWA
	s = sin( turn );	// RWA
	c = cos( turn );	// RWA
	ent->s.pos.trDelta[0] = c * velocity[0] - s * velocity[1];	// RWA
	ent->s.pos.trDelta[1] = s * velocity[0] + c * velocity[1];	// RWA
	ent->s.pos.trDelta[2] = velocity[2];	// RWA: pitch kept
	SnapVector( ent->s.pos.trDelta );

	ent->s.eFlags ^= EF_TELEPORT_BIT;
	ent->rwaMissileTeleported = qtrue;

	// RWA: was dest->s.origin, where a teleported player's origin goes: at
	// least DEFAULT_VIEWHEIGHT (26) under a standing player's eye and muzzle
	// height (ps.origin + viewheight in CalcMuzzlePointOrigin), more where the
	// mapper put the destination higher (24 to 88 over the floor in the id
	// maps; the player drops), so shots came out low. Come out at the eye
	// height of a player standing on the floor under the destination
	// (floor - MINS_Z + DEFAULT_VIEWHEIGHT), or 26 over the destination when
	// there is no floor within RWA_MISSILE_EXIT_FLOOR; lower under a low ceiling.
	VectorCopy( dest->s.origin, exitEnd );	// RWA
	exitEnd[2] -= RWA_MISSILE_EXIT_FLOOR;	// RWA
	trap_Trace( &exitTr, dest->s.origin, NULL, NULL, exitEnd, ENTITYNUM_NONE, MASK_SOLID );	// RWA: find the floor
	VectorCopy( dest->s.origin, exitEnd );	// RWA
	if ( exitTr.fraction < 1 && !exitTr.startsolid ) {	// RWA
		exitEnd[2] = exitTr.endpos[2] - MINS_Z + DEFAULT_VIEWHEIGHT;	// RWA
	} else {	// RWA
		exitEnd[2] += DEFAULT_VIEWHEIGHT;	// RWA
	}	// RWA
	trap_Trace( &exitTr, dest->s.origin, ent->r.mins, ent->r.maxs, exitEnd, ENTITYNUM_NONE, MASK_SOLID );	// RWA
	if ( exitTr.startsolid || exitTr.allsolid ) {	// RWA
		VectorCopy( dest->s.origin, ent->r.currentOrigin );	// RWA
	} else {	// RWA
		VectorCopy( exitTr.endpos, ent->r.currentOrigin );	// RWA
	}	// RWA
	VectorCopy( ent->r.currentOrigin, ent->s.pos.trBase );
	ent->s.pos.trTime = level.time;

	tent = G_TempEntity( ent->r.currentOrigin, EV_MISSILE_TELEPORT );
	tent->r.svFlags |= SVF_BROADCAST;
}

#define RWA_MISSILE_MAX_TELEPORTS	3	// RWA: as Ratmod's g_teleMissilesMaxTeleports default
#define RWA_MISSILE_MAX_TRIGGERS	32	// RWA: other triggers skipped per trace

/*
================
G_MissileTeleportTrace

RWA: Ratmod: trace the missile's move also against triggers; when it reaches
a trigger_teleport before anything solid it goes through (not the grappling
hook, not spectator-only teleporters, at most RWA_MISSILE_MAX_TELEPORTS
times). Returns qtrue when the missile teleported.
================
*/
static qboolean G_MissileTeleportTrace( gentity_t *ent, trace_t *tr, const vec3_t origin, int passent ) {
	trace_t		tr2;
	gentity_t	*stuckIn;
	gentity_t	*unlinkedEntities[RWA_MISSILE_MAX_TRIGGERS];
	int			unlinked = 0;
	int			i;
	qboolean	teleported = qfalse;

	do {
		trap_Trace( tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, origin, passent, ent->clipmask );
		trap_Trace( &tr2, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, origin, passent, ent->clipmask | CONTENTS_TRIGGER );

		if ( tr2.fraction == 1 || tr2.entityNum == tr->entityNum ) {
			break;
		}

		stuckIn = &g_entities[tr2.entityNum];
		if ( stuckIn->s.eType == ET_TELEPORT_TRIGGER && stuckIn->target && !( stuckIn->spawnflags & 1 )
			&& ent->rwaMissileTeleports < RWA_MISSILE_MAX_TELEPORTS ) {
			G_TeleportMissile( ent, &tr2, stuckIn );
			ent->rwaMissileTeleports++;
			tr->fraction = 1;	// don't impact
			teleported = qtrue;
			break;
		}

		// another trigger: unlink it so the next trace goes past it
		trap_UnlinkEntity( stuckIn );
		unlinkedEntities[unlinked++] = stuckIn;
	} while ( unlinked < RWA_MISSILE_MAX_TRIGGERS );

	for ( i = 0 ; i < unlinked ; i++ ) {
		trap_LinkEntity( unlinkedEntities[i] );
	}
	return teleported;
}

/*
================
G_RunMissile
================
*/
void G_RunMissile( gentity_t *ent ) {
	vec3_t		origin;
	trace_t		tr;
	int			passent;
	qboolean	teleported = qfalse;	// RWA: projectiles through teleporters
	gentity_t	*owner;		// RWA: Ratmod Kamikaze award
	int			ownerKills = 0, ownerDeaths = 0;	// RWA

	// get current position
	BG_EvaluateTrajectory( &ent->s.pos, level.time, origin );

	// if this missile bounced off an invulnerability sphere
	if ( ent->target_ent ) {
		passent = ent->target_ent->s.number;
	}
#ifdef MISSIONPACK
	// prox mines that left the owner bbox will attach to anything, even the owner
	else if (ent->s.weapon == WP_PROX_LAUNCHER && ent->count) {
		passent = ENTITYNUM_NONE;
	}
#endif
	else {
		// ignore interactions with the missile owner
		passent = ent->r.ownerNum;
	}
	// RWA: projectiles through teleporters (server_teleportMissiles), never the grappling hook
	if ( server_teleportMissiles.integer && ent->s.weapon != WP_GRAPPLING_HOOK ) {
		teleported = G_MissileTeleportTrace( ent, &tr, origin, passent );
	} else {
	// trace a line from the previous position to the current position
	trap_Trace( &tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, origin, passent, ent->clipmask );
	}	// RWA

	if ( tr.startsolid || tr.allsolid ) {
		// make sure the tr.entityNum is set to the entity we're stuck in
		trap_Trace( &tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, ent->r.currentOrigin, passent, ent->clipmask );
		tr.fraction = 0;
	}
	else if ( !teleported ) {	// RWA: a teleported missile is already at the exit
		VectorCopy( tr.endpos, ent->r.currentOrigin );
	}

	trap_LinkEntity( ent );

	if ( tr.fraction != 1 ) {
		// never explode or bounce on sky
		if ( tr.surfaceFlags & SURF_NOIMPACT ) {
			// If grapple, reset owner
			if (ent->parent && ent->parent->client && ent->parent->client->hook == ent) {
				ent->parent->client->hook = NULL;
			}
			G_FreeEntity( ent );
			return;
		}
		// RWA: Ratmod Kamikaze award: the owner's kills and deaths before the impact
		owner = ent->parent;
		if ( owner && owner->client ) {
			ownerKills = owner->client->awardTrack.kills;
			ownerDeaths = owner->client->awardTrack.deaths;
		}
		G_MissileImpact( ent, &tr );
		if ( ent->s.eType != ET_MISSILE ) {
			G_CheckKamikazeAward( owner, ownerKills, ownerDeaths );	// RWA
			return;		// exploded
		}
	}
#ifdef MISSIONPACK
	// if the prox mine wasn't yet outside the player body
	if (ent->s.weapon == WP_PROX_LAUNCHER && !ent->count) {
		// check if the prox mine is outside the owner bbox
		trap_Trace( &tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, ent->r.currentOrigin, ENTITYNUM_NONE, ent->clipmask );
		if (!tr.startsolid || tr.entityNum != ent->r.ownerNum) {
			ent->count = 1;
		}
	}
#endif
	// check think function after bouncing
	G_RunThink( ent );
}


//=============================================================================

/*
=================
fire_plasma

=================
*/
gentity_t *fire_plasma (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "plasma";
	bolt->nextthink = level.time + 10000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_PLASMAGUN;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = RWA_DAMAGE_PG;	// RWA: was g_damagePG
	bolt->splashDamage = RWA_SPLASH_DAMAGE_PG;	// RWA: was g_splashDamagePG
	bolt->splashRadius = RWA_SPLASH_RADIUS_PG;	// RWA: was g_splashRadiusPG
	bolt->methodOfDeath = MOD_PLASMA;
	bolt->splashMethodOfDeath = MOD_PLASMA_SPLASH;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	// missile owner
	bolt->s.clientNum = self->s.clientNum;
	// unlagged
	bolt->s.otherEntityNum = self->s.number;

	bolt->s.pos.trType = TR_LINEAR;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	SnapVector( bolt->s.pos.trBase );			// save net bandwidth
	VectorScale( dir, 2000, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth

	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}	

//=============================================================================


/*
=================
fire_grenade
=================
*/
gentity_t *fire_grenade (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "grenade";
	bolt->nextthink = level.time + 2500;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_GRENADE_LAUNCHER;
	bolt->s.eFlags = EF_BOUNCE_HALF;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = RWA_DAMAGE_GL;	// RWA: was g_damageGL
	bolt->splashDamage = RWA_SPLASH_DAMAGE_GL;	// RWA: was g_splashDamageGL
	bolt->splashRadius = RWA_SPLASH_RADIUS_GL;	// RWA: was g_splashRadiusGL
	bolt->methodOfDeath = MOD_GRENADE;
	bolt->splashMethodOfDeath = MOD_GRENADE_SPLASH;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	if ( self->s.powerups & (1 << PW_QUAD) )
		bolt->s.powerups |= (1 << PW_QUAD);

	// missile owner
	bolt->s.clientNum = self->s.clientNum;
	// unlagged
	bolt->s.otherEntityNum = self->s.number;

	bolt->s.pos.trType = TR_GRAVITY;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	VectorScale( dir, 700, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth

	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}

//=============================================================================


/*
=================
fire_bfg
=================
*/
gentity_t *fire_bfg (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "bfg";
	bolt->nextthink = level.time + 10000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_BFG;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = RWA_DAMAGE_BFG;	// RWA: was g_damageBFG
	bolt->splashDamage = RWA_SPLASH_DAMAGE_BFG;	// RWA: was g_splashDamageBFG
	bolt->splashRadius = RWA_SPLASH_RADIUS_BFG;	// RWA: was g_splashRadiusBFG
	bolt->methodOfDeath = MOD_BFG;
	bolt->splashMethodOfDeath = MOD_BFG_SPLASH;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	if ( self->s.powerups & (1 << PW_QUAD) )
		bolt->s.powerups |= (1 << PW_QUAD);

	// missile owner
	bolt->s.clientNum = self->s.clientNum;
	// unlagged
	bolt->s.otherEntityNum = self->s.number;

	bolt->s.pos.trType = TR_LINEAR;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	SnapVector( bolt->s.pos.trBase );			// save net bandwidth
	VectorScale( dir, RWA_VELOCITY_BFG, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth
	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}

//=============================================================================


/*
=================
fire_rocket
=================
*/
gentity_t *fire_rocket (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "rocket";
	bolt->nextthink = level.time + 15000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_ROCKET_LAUNCHER;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = RWA_DAMAGE_RL;	// RWA: was g_damageRL
	bolt->splashDamage = RWA_SPLASH_DAMAGE_RL;	// RWA: was g_splashDamageRL
	bolt->splashRadius = RWA_SPLASH_RADIUS_RL;	// RWA: was g_splashRadiusRL
	bolt->methodOfDeath = MOD_ROCKET;
	bolt->splashMethodOfDeath = MOD_ROCKET_SPLASH;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	if ( self->s.powerups & (1 << PW_QUAD) )
		bolt->s.powerups |= (1 << PW_QUAD);

	// missile owner
	bolt->s.clientNum = self->s.clientNum;
	// unlagged
	bolt->s.otherEntityNum = self->s.number;

	bolt->s.pos.trType = TR_LINEAR;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	SnapVector( bolt->s.pos.trBase );			// save net bandwidth
	VectorScale( dir, RWA_VELOCITY_RL, bolt->s.pos.trDelta );	// RWA: was g_velocityRL
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth
	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}


/*
=================
fire_grapple
=================
*/
gentity_t *fire_grapple (gentity_t *self, vec3_t start, vec3_t dir) {
	gentity_t	*hook;
	// unlagged
	int			hooktime;

	VectorNormalize (dir);

	hook = G_Spawn();
	hook->classname = "hook";
	hook->nextthink = level.time + 10000;
	hook->think = Weapon_HookFree;
	hook->s.eType = ET_MISSILE;
	hook->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	hook->s.weapon = WP_GRAPPLING_HOOK;
	hook->r.ownerNum = self->s.number;
	hook->methodOfDeath = MOD_GRAPPLE;
	hook->clipmask = MASK_SHOT;
	hook->parent = self;
	hook->target_ent = NULL;
	hook->damage = RWA_GRAPPLE_DAMAGE;	// RWA: was g_grappleDamage

	// missile owner
	hook->s.clientNum = self->s.clientNum;
	// unlagged
	hook->s.otherEntityNum = self->s.number;

	if ( self->client ) {
		hooktime = self->client->pers.cmd.serverTime + MISSILE_PRESTEP_TIME;
	} else {
		hooktime = level.time - MISSILE_PRESTEP_TIME; // // move a bit on the very first frame
	}

	hook->s.pos.trType = TR_LINEAR;
	hook->s.pos.trTime = hooktime;
	VectorCopy( start, hook->s.pos.trBase );
	SnapVector( hook->s.pos.trBase );			// save net bandwidth
	//VectorScale( dir, 800, hook->s.pos.trDelta );
	VectorScale( dir, G_GrappleSpeed(), hook->s.pos.trDelta );	// RWA: mode-scaled grapple speed (fast in rft)
	SnapVector( hook->s.pos.trDelta );			// save net bandwidth
	VectorCopy (start, hook->r.currentOrigin);

	self->client->hook = hook;

	return hook;
}


#ifdef MISSIONPACK
/*
=================
fire_nail
=================
*/
#define NAILGUN_SPREAD	RWA_NAIL_SPREAD	// RWA: QL

gentity_t *fire_nail( gentity_t *self, vec3_t start, vec3_t forward, vec3_t right, vec3_t up ) {
	gentity_t	*bolt;
	vec3_t		dir;
	vec3_t		end;
	float		r, u, scale;

	bolt = G_Spawn();
	bolt->classname = "nail";
	bolt->nextthink = level.time + RWA_NAIL_LIFETIME_MS;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_NAILGUN;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = RWA_DAMAGE_NG;	// RWA: was g_damageNG
	bolt->methodOfDeath = MOD_NAIL;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	// missile owner
	bolt->s.clientNum = self->s.clientNum;
	// unlagged
	bolt->s.otherEntityNum = self->s.number;

	bolt->s.pos.trType = TR_LINEAR;
	bolt->s.pos.trTime = level.time;
	VectorCopy( start, bolt->s.pos.trBase );

	r = random() * M_PI * 2.0f;
	u = sin(r) * crandom() * NAILGUN_SPREAD * 16;
	r = cos(r) * crandom() * NAILGUN_SPREAD * 16;
	VectorMA( start, 8192 * 16, forward, end);
	VectorMA (end, r, right, end);
	VectorMA (end, u, up, end);
	VectorSubtract( end, start, dir );
	VectorNormalize( dir );

	scale = RWA_NAIL_SPEED + random() * RWA_NAIL_SPEED_RANDOM;	// RWA: QL nail speed
	VectorScale( dir, scale, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );

	VectorCopy( start, bolt->r.currentOrigin );

	return bolt;
}	


/*
=================
fire_prox
=================
*/
gentity_t *fire_prox( gentity_t *self, vec3_t start, vec3_t dir ) {
	gentity_t	*bolt;

	VectorNormalize (dir);

	bolt = G_Spawn();
	bolt->classname = "prox mine";
	bolt->nextthink = level.time + 3000;
	bolt->think = G_ExplodeMissile;
	bolt->s.eType = ET_MISSILE;
	bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
	bolt->s.weapon = WP_PROX_LAUNCHER;
	bolt->s.eFlags = 0;
	bolt->r.ownerNum = self->s.number;
	bolt->parent = self;
	bolt->damage = 0;
	bolt->splashDamage = RWA_DAMAGE_PL;	// RWA: was g_damagePL
	bolt->splashRadius = RWA_SPLASH_RADIUS_PL;	// RWA: was g_splashRadiusPL
	bolt->methodOfDeath = MOD_PROXIMITY_MINE;
	bolt->splashMethodOfDeath = MOD_PROXIMITY_MINE;
	bolt->clipmask = MASK_SHOT;
	bolt->target_ent = NULL;

	if ( self->s.powerups & (1 << PW_QUAD) )
		bolt->s.powerups |= (1 << PW_QUAD);

	// missile owner
	bolt->s.clientNum = self->s.clientNum;
	// unlagged
	bolt->s.otherEntityNum = self->s.number;

	// count is used to check if the prox mine left the player bbox
	// if count == 1 then the prox mine left the player bbox and can attack to it
	bolt->count = 0;

	//FIXME: we prolly wanna abuse another field
	bolt->s.generic1 = self->client->sess.sessionTeam;

	bolt->s.pos.trType = TR_GRAVITY;
	bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;		// move a bit on the very first frame
	VectorCopy( start, bolt->s.pos.trBase );
	VectorScale( dir, 700, bolt->s.pos.trDelta );
	SnapVector( bolt->s.pos.trDelta );			// save net bandwidth

	VectorCopy (start, bolt->r.currentOrigin);

	return bolt;
}
#endif
