/*
===========================================================================
ReQoning Wave Arena - ai_rwa_combat.c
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
// bot combat: target choice, human-like aim, projectile leading, weapon choice by range and own accuracy
// clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#include "g_local.h"
#include "ai_rwa.h"

// weapon knowledge. speed 0 = hitscan.
typedef struct {
	float	speed;			// projectile speed
	qboolean gravity;		// lobbed (grenade / prox)
	float	minRange;		// comfortable range
	float	maxRange;
	float	base;			// how much a player likes it at its best range
	qboolean splash;		// splash damage (self-damage risk up close)
	float	tolerance;		// fire tolerance multiplier (spray / spread / precision)
	float	expected;		// typical hit ratio, for the accuracy estimate
	int		lowAmmo;		// ammo count that counts as running low
} rwaWeapon_t;

static const rwaWeapon_t rwaWeapons[WP_NUM_WEAPONS] = {
	{ 0,    qfalse, 0,   0,    0.00f, qfalse, 1.0f, 0.10f, 0 },	// WP_NONE
	{ 0,    qfalse, 0,   56,   0.20f, qfalse, 1.5f, 0.50f, 0 },	// WP_GAUNTLET
	{ 0,    qfalse, 0,   1600, 0.35f, qfalse, 1.7f, 0.35f, 25 },	// WP_MACHINEGUN
	{ 0,    qfalse, 0,   300,  0.70f, qfalse, 2.6f, 0.45f, 3 },	// WP_SHOTGUN
	{ 700,  qtrue,  160, 650,  0.45f, qtrue,  2.0f, 0.15f, 3 },	// WP_GRENADE_LAUNCHER
	{ RWA_VELOCITY_RL, qfalse, 140, 1000, 0.85f, qtrue, 2.0f, 0.30f, 3 },	// WP_ROCKET_LAUNCHER
	{ 0,    qfalse, 0,   740,  0.85f, qfalse, 1.7f, 0.30f, 25 },	// WP_LIGHTNING
	{ 0,    qfalse, 220, 4000, 0.80f, qfalse, 1.6f, 0.45f, 2 },	// WP_RAILGUN, fire tolerance 1.6: shoot once near the target
	{ 2000, qfalse, 90,  900,  0.70f, qtrue,  1.8f, 0.25f, 20 },	// WP_PLASMAGUN
	{ RWA_VELOCITY_BFG, qfalse, 220, 1600, 1.00f, qtrue,  2.2f, 0.40f, 2 },	// WP_BFG
	{ 0,    qfalse, 0,   0,    0.00f, qfalse, 1.0f, 0.10f, 0 },	// WP_GRAPPLING_HOOK
	{ 1000, qfalse, 0,   600,  0.65f, qfalse, 2.4f, 0.30f, 5 },	// WP_NAILGUN
	{ 700,  qtrue,  160, 600,  0.35f, qtrue,  2.0f, 0.10f, 3 },	// WP_PROX_LAUNCHER
	{ 0,    qfalse, 0,   900,  0.75f, qfalse, 1.8f, 0.30f, 40 }	// WP_CHAINGUN
};

qboolean RWA_HasWeapon( rwaBot_t *bs, int weapon ) {
	gclient_t	*cl;

	if ( weapon <= WP_NONE || weapon >= WP_NUM_WEAPONS ) {
		return qfalse;
	}
	cl = g_entities[bs->client].client;
	return ( cl->ps.stats[STAT_WEAPONS] & ( 1 << weapon ) ) ? qtrue : qfalse;
}

int RWA_Ammo( rwaBot_t *bs, int weapon ) {
	int		a;

	if ( weapon <= WP_NONE || weapon >= WP_NUM_WEAPONS ) {
		return 0;
	}
	a = g_entities[bs->client].client->ps.ammo[weapon];
	if ( a < 0 ) {
		return 999;		// infinite
	}
	return a;
}

float RWA_WeaponRange( int weapon, float *minRange, float *maxRange ) {
	if ( weapon <= WP_NONE || weapon >= WP_NUM_WEAPONS ) {
		*minRange = 0;
		*maxRange = 500;
		return 250;
	}
	*minRange = rwaWeapons[weapon].minRange;
	*maxRange = rwaWeapons[weapon].maxRange;
	// preferred fighting distance for this weapon
	switch ( weapon ) {
	case WP_GAUNTLET:	return 32;
	case WP_SHOTGUN:	return 160;
	case WP_LIGHTNING:	return 380;
	case WP_NAILGUN:	return 300;
	case WP_CHAINGUN:	return 350;
	case WP_PLASMAGUN:	return 400;
	case WP_ROCKET_LAUNCHER: return 450;
	case WP_GRENADE_LAUNCHER: return 380;
	case WP_PROX_LAUNCHER: return 380;
	case WP_BFG:		return 550;
	case WP_MACHINEGUN:	return 650;
	case WP_RAILGUN:	return 900;
	default:			return 400;
	}
}

float RWA_Strength( rwaBot_t *bs ) {
	gclient_t	*cl;
	float		s;

	cl = g_entities[bs->client].client;
	s = ( cl->ps.stats[STAT_HEALTH] + cl->ps.stats[STAT_ARMOR] ) / 200.0f;
	if ( RWA_HasWeapon( bs, WP_ROCKET_LAUNCHER ) || RWA_HasWeapon( bs, WP_LIGHTNING )
		|| RWA_HasWeapon( bs, WP_RAILGUN ) || RWA_HasWeapon( bs, WP_PLASMAGUN ) || RWA_HasWeapon( bs, WP_BFG ) ) {
		s += 0.2f;
	} else if ( !RWA_HasWeapon( bs, WP_SHOTGUN ) && !RWA_HasWeapon( bs, WP_CHAINGUN ) ) {
		s -= 0.15f;
	}
	if ( cl->ps.powerups[PW_QUAD] || cl->ps.powerups[PW_BATTLESUIT] || cl->ps.powerups[PW_INVULNERABILITY] ) {
		s += 0.5f;
	}
	return RWA_Clamp( s, 0, 1.5f );
}

/*
==========================================================================
Accuracy tracking (rwaStats per-weapon shots and hits)
==========================================================================
*/

void RWA_TrackAccuracy( rwaBot_t *bs ) {
	gclient_t	*cl;
	int			w, ds, dh;

	cl = g_entities[bs->client].client;
	for ( w = WP_GAUNTLET; w < WP_NUM_WEAPONS; w++ ) {
		ds = cl->rwaStats.shots[w] - bs->seenShots[w];
		dh = cl->rwaStats.hits[w] - bs->seenHits[w];
		bs->seenShots[w] = cl->rwaStats.shots[w];
		bs->seenHits[w] = cl->rwaStats.hits[w];
		if ( ds < 0 || dh < 0 || ds > 200 ) {
			continue;	// stats were reset (match start)
		}
		bs->accShots[w] += ds;
		bs->accHits[w] += dh;
		if ( bs->accShots[w] > 80 ) {
			// recent form counts more than old form
			bs->accShots[w] *= 0.5f;
			bs->accHits[w] *= 0.5f;
		}
	}
}

static float RWA_Accuracy( rwaBot_t *bs, int w ) {
	float	prior;

	prior = rwaWeapons[w].expected;
	return ( bs->accHits[w] + prior * 6.0f ) / ( bs->accShots[w] + 6.0f );
}

/*
==========================================================================
Target selection
==========================================================================
*/

static void RWA_SetEnemy( rwaBot_t *bs, int enemy ) {
	float	react;
	int		since;

	if ( enemy == bs->enemy ) {
		return;
	}
	since = ( enemy >= 0 && enemy < MAX_CLIENTS ) ? bs->mem[enemy].firstSeen : level.time;
	bs->enemy = enemy;
	bs->enemySince = level.time;
	bs->trackStart = level.time;
	react = bs->sk.reaction * ( 0.8f + 0.4f * RWA_Rand() );
	// re-acquiring someone just seen is quicker than a surprise
	if ( enemy >= 0 && enemy < MAX_CLIENTS && level.time - bs->mem[enemy].lastSeen < 1500 && since < level.time - 200 ) {
		react *= 0.25f;	// re-acquiring someone just seen: 0.25 of the reaction
	}
	bs->reactTime = level.time + (int)( react * 1000.0f );
}

void RWA_SelectEnemy( rwaBot_t *bs ) {
	int			i, best, obj;
	float		score, bestScore, dist;
	gentity_t	*ent;
	gclient_t	*me;
	rwaMemory_t	*m;

	me = g_entities[bs->client].client;
	best = -1;
	bestScore = 0;
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		m = &bs->mem[i];
		if ( !m->visible ) {
			continue;
		}
		ent = &g_entities[i];
		dist = Distance( bs->origin, ent->client->ps.origin );
		score = 1000.0f / ( dist + 150.0f );
		if ( i == bs->enemy ) {
			score += 1.0f;			// stick with the current fight
		}
		if ( me->lasthurt_client == i && bs->lastHealth < 100 ) {
			score += 0.8f;			// whoever is shooting me
		}
		score += ( 100 - ent->client->ps.stats[STAT_HEALTH] ) / 250.0f;
		if ( RWA_IsFlagCarrier( i ) ) {
			score += 2.5f;
		}
		if ( g_gametype.integer == GT_HARVESTER ) {
			score += ent->client->ps.generic1 * 0.3f;
		}
		if ( bs->order == RWA_ORDER_HUNT && bs->orderTarget == i ) {
			score += 3.0f;
		}
		if ( score > bestScore ) {
			bestScore = score;
			best = i;
		}
	}
	if ( best >= 0 ) {
		RWA_SetEnemy( bs, best );
		bs->enemyVisible = qtrue;
		return;
	}
	bs->enemyVisible = qfalse;
	// no one in sight: shoot the enemy obelisk when it is right there
	obj = RWA_ObjectiveTarget( bs );
	if ( obj >= 0 && RWA_CanSee( bs, &g_entities[obj], qtrue ) ) {
		RWA_SetEnemy( bs, obj );
		bs->enemyVisible = qtrue;
		return;
	}
	// keep a remembered enemy for a while (pursuit, pre-aim)
	if ( bs->enemy >= 0 && bs->enemy < MAX_CLIENTS ) {
		m = &bs->mem[bs->enemy];
		if ( RWA_IsAlive( &g_entities[bs->enemy] )
			&& ( level.time - m->lastSeen < bs->sk.memory * 1000.0f || level.time - m->lastHeard < 1500 ) ) {
			return;
		}
	}
	bs->enemy = -1;
}

/*
==========================================================================
Weapon choice (fuzzy utility: range fit x ammo x own accuracy x situation)
==========================================================================
*/

static float RWA_RangeFit( int w, float dist ) {
	float	lo, hi, f;

	lo = rwaWeapons[w].minRange;
	hi = rwaWeapons[w].maxRange;
	if ( dist < lo ) {
		f = 1.0f - ( lo - dist ) / ( lo * 0.7f + 1.0f );
		return RWA_Clamp( f, 0.1f, 1.0f );
	}
	if ( dist > hi ) {
		f = 1.0f - ( dist - hi ) / ( hi * 0.6f + 1.0f );
		return RWA_Clamp( f, 0.05f, 1.0f );
	}
	return 1.0f;
}

static float RWA_WeaponScore( rwaBot_t *bs, int w, float dist, int enemyHealth ) {
	gclient_t	*cl;
	float		s, acc, rel;
	int			ammo;

	if ( !RWA_HasWeapon( bs, w ) || w == WP_GRAPPLING_HOOK ) {
		return 0;
	}
	ammo = RWA_Ammo( bs, w );
	if ( w != WP_GAUNTLET && ammo <= 0 ) {
		return 0;
	}
	cl = g_entities[bs->client].client;
	s = rwaWeapons[w].base * RWA_RangeFit( w, dist );
	if ( w != WP_GAUNTLET && ammo <= rwaWeapons[w].lowAmmo ) {
		s *= 0.6f;
	}
	// splash weapons up close hurt the shooter
	if ( rwaWeapons[w].splash && dist < 150 && !cl->ps.powerups[PW_BATTLESUIT] && G_Mode()->selfDamage != RWA_DMG_NONE ) {
		s *= ( w == WP_PLASMAGUN ) ? 0.7f : 0.25f;
	}
	// finish weakened targets with instant-hit weapons
	if ( enemyHealth > 0 && enemyHealth < 50 && rwaWeapons[w].speed == 0 && w != WP_GAUNTLET ) {
		s *= 1.15f;
	}
	if ( cl->ps.powerups[PW_QUAD] && ( w == WP_LIGHTNING || w == WP_ROCKET_LAUNCHER || w == WP_PLASMAGUN || w == WP_RAILGUN ) ) {
		s *= 1.2f;
	}
	// favour what is working for this bot today
	acc = RWA_Accuracy( bs, w );
	rel = RWA_Clamp( acc / rwaWeapons[w].expected, 0.3f, 1.8f );
	s *= 1.0f + ( rel - 1.0f ) * 0.5f * bs->sk.weaponSense;
	// weaker players have odd favourites (rolled once per life)
	s *= 1.0f + bs->weaponBias[w] * 0.35f * ( 1.0f - bs->sk.weaponSense );
	return s;
}

void RWA_ChooseWeapon( rwaBot_t *bs ) {
	gclient_t	*cl;
	int			w, best, enemyHealth;
	float		dist, score, bestScore, cur, cooldown;
	gentity_t	*e;

	cl = g_entities[bs->client].client;
	if ( cl->ps.weaponstate == WEAPON_RAISING || cl->ps.weaponstate == WEAPON_DROPPING ) {
		return;
	}
	dist = 600;
	enemyHealth = 0;
	if ( bs->enemy >= 0 ) {
		e = &g_entities[bs->enemy];
		if ( e->client ) {
			dist = Distance( bs->origin, ( bs->enemyVisible ? e->client->ps.origin : bs->mem[bs->enemy].pos ) );
			enemyHealth = e->client->ps.stats[STAT_HEALTH];
		} else {
			dist = Distance( bs->origin, e->r.currentOrigin );
		}
	}
	// commit to a weapon for a while; humans do not flick every frame
	cooldown = 2600.0f - 1300.0f * bs->sk.weaponSense;
	if ( bs->enemyVisible ) {
		cooldown += 1500.0f;	// mid-fight, commit to the gun in hand instead of swapping back and forth
	}
	if ( bs->enemy < 0 ) {
		cooldown += 1500.0f;
	}
	if ( !RWA_HasWeapon( bs, bs->weapon ) || ( bs->weapon != WP_GAUNTLET && RWA_Ammo( bs, bs->weapon ) <= 0 ) ) {
		cooldown = 0;
	}
	if ( level.time - bs->weaponTime < cooldown ) {
		return;
	}
	best = WP_GAUNTLET;
	bestScore = 0.01f;
	for ( w = WP_GAUNTLET; w < WP_NUM_WEAPONS; w++ ) {
		score = RWA_WeaponScore( bs, w, dist, enemyHealth );
		if ( score > bestScore ) {
			bestScore = score;
			best = w;
		}
	}
	cur = RWA_WeaponScore( bs, bs->weapon, dist, enemyHealth );
	if ( best != bs->weapon && ( cur <= 0 || bestScore > cur * ( bs->enemyVisible ? 1.6f : 1.35f ) ) ) {	// 1.6x edge needed to switch mid-fight
		bs->weapon = best;
		bs->weaponTime = level.time;
		bs->cntWeapon++;
	}
}

/*
==========================================================================
Aim
==========================================================================
*/

// where to put the crosshair on this target right now (lead included)
static void RWA_TargetPoint( rwaBot_t *bs, gentity_t *e, vec3_t out, qboolean *feet ) {
	vec3_t		base, vel, pred, start;
	float		dist, t, speed, lead;
	int			i, w;
	trace_t		tr;
	gclient_t	*ec;

	*feet = qfalse;
	if ( !e->client ) {
		VectorAdd( e->r.absmin, e->r.absmax, out );
		VectorScale( out, 0.5f, out );
		return;
	}
	ec = e->client;
	VectorCopy( ec->ps.origin, base );
	VectorCopy( ec->ps.velocity, vel );
	base[2] += 6;		// upper chest
	// only the head or the legs showing over / under an edge: aim at what can be seen
	if ( !RWA_PointVisible( bs->eye, base, bs->client ) ) {
		vec3_t	alt;
		VectorCopy( ec->ps.origin, alt );
		alt[2] += ec->ps.viewheight - 2;
		if ( RWA_PointVisible( bs->eye, alt, bs->client ) ) {
			VectorCopy( alt, base );
		} else {
			alt[2] = ec->ps.origin[2] - 12;
			if ( RWA_PointVisible( bs->eye, alt, bs->client ) ) {
				VectorCopy( alt, base );
			}
		}
	}
	w = bs->weapon;
	speed = ( w > WP_NONE && w < WP_NUM_WEAPONS ) ? rwaWeapons[w].speed : 0;
	if ( speed <= 0 ) {
		// hitscan still lags a little behind fast strafers at low skill
		lead = -( 1.0f - bs->sk.lead ) * 0.06f;
		VectorMA( base, lead, vel, out );
		return;
	}
	dist = Distance( bs->eye, base );
	t = dist / speed;
	lead = bs->sk.lead;
	for ( i = 0; i < 2; i++ ) {
		VectorMA( base, t * lead, vel, pred );
		if ( ec->ps.groundEntityNum == ENTITYNUM_NONE && bs->skill >= 4 ) {
			pred[2] -= 0.5f * RWA_GRAVITY * t * t * lead;
		}
		t = Distance( bs->eye, pred ) / speed;
	}
	// do not lead into a wall
	VectorCopy( base, start );
	trap_Trace( &tr, start, NULL, NULL, pred, e->s.number, CONTENTS_SOLID );
	VectorCopy( tr.endpos, pred );

	// rockets at the feet of grounded targets (splash finds them)
	if ( w == WP_ROCKET_LAUNCHER && ec->ps.groundEntityNum != ENTITYNUM_NONE
		&& bs->sk.splashAim > 0 && pred[2] < bs->eye[2] + 40 && dist > 160
		&& ( ( bs->client + level.time / 1500 ) % 10 ) < (int)( bs->sk.splashAim * 10.0f ) ) {
		vec3_t	f;
		VectorCopy( pred, f );
		f[2] = ec->ps.origin[2] + MINS_Z + 4;
		if ( RWA_PointVisible( bs->eye, f, bs->client ) ) {
			VectorCopy( f, pred );
			*feet = qtrue;
		}
	}
	VectorCopy( pred, out );
}

// pitch for a lobbed shot (grenade, prox)
static float RWA_LobPitch( rwaBot_t *bs, vec3_t target, float speed ) {
	vec3_t	d;
	float	x, y, g, v2, root, ang;

	VectorSubtract( target, bs->eye, d );
	y = d[2];
	d[2] = 0;
	x = VectorLength( d );
	g = RWA_GRAVITY;
	v2 = speed * speed;
	root = v2 * v2 - g * ( g * x * x + 2 * y * v2 );
	if ( root < 0 || x < 1 ) {
		return -30;	// out of reach: lob high
	}
	ang = atan2( v2 - sqrt( root ), g * x ) * ( 180.0f / M_PI );
	// the launcher adds an upward kick (about 11 degrees)
	ang -= 11.0f;
	return -ang;		// Quake pitch is negative upward
}

static void RWA_UpdateNoise( rwaBot_t *bs, gentity_t *e, float dist ) {
	float	mag, settle, angSpeed;
	vec3_t	rel;
	float	settleGain, angGain, moveGain, beamGain;	// skill-scaled scatter growth
	int		interval;

	if ( level.time >= bs->aimNoiseTime ) {
		settle = 1.0f - ( level.time - bs->trackStart ) / ( bs->sk.settle * 1000.0f );
		settle = RWA_Clamp( settle, 0, 1 );
		angSpeed = 0;
		if ( e && e->client ) {
			VectorSubtract( e->client->ps.velocity, bs->velocity, rel );
			angSpeed = VectorLength( rel ) / ( dist + 1.0f ) * ( 180.0f / M_PI );
		}
		// error grows on new targets, fast movers and while moving fast.
		// that growth now shrinks with skill, so skilled bots are not blown out to
		// 3-5 degrees of scatter just because someone is strafing (skill 5 keeps
		// about half of the old growth, skill 1 keeps all of it)
		settleGain = 1.0f - 0.075f * ( bs->skill - 1 );	// 1.00 .. 0.70
		angGain = 0.006f - 0.0004f * ( bs->skill - 1 );	// 0.0060 .. 0.0044
		moveGain = 2000.0f + 250.0f * ( bs->skill - 1 );	// 2000 .. 3000
		mag = bs->sk.aimError * ( 1.0f + settleGain * settle ) * ( 1.0f + angSpeed * angGain )
			* ( 1.0f + VectorLength( bs->velocity ) / moveGain );
		// holding a beam / bullet stream on a dodging player is harder than
		// timing one rail shot: humans lose the track on every direction change
		if ( bs->weapon == WP_LIGHTNING || bs->weapon == WP_MACHINEGUN || bs->weapon == WP_CHAINGUN ) {
			beamGain = 1.5f - 0.05f * ( bs->skill - 1 );	// 1.50 .. 1.30
			mag *= beamGain;
		}
		bs->aimNoiseTarget[PITCH] = RWA_CRand() * mag * 0.6f;
		bs->aimNoiseTarget[YAW] = RWA_CRand() * mag;
		interval = 220 + (int)( RWA_Rand() * 380 );
		bs->aimNoiseTime = level.time + interval;
	}
}

void RWA_AimThink( rwaBot_t *bs ) {
	gentity_t	*e;
	vec3_t		dir, look;
	rwaMemory_t	*m;

	bs->aimAtEnemy = qfalse;
	if ( bs->enemy >= 0 && bs->enemyVisible ) {
		e = &g_entities[bs->enemy];
		bs->aimAtEnemy = qtrue;
		RWA_UpdateNoise( bs, e, Distance( bs->origin, e->r.currentOrigin ) );
		return;
	}
	bs->trackStart = level.time;
	if ( bs->useMoveView ) {
		VectorCopy( bs->moveView, bs->idealAngles );
		return;
	}
	// pre-aim where a lost enemy should reappear
	if ( bs->enemy >= 0 && bs->enemy < MAX_CLIENTS ) {
		m = &bs->mem[bs->enemy];
		VectorMA( m->pos, 0.3f * bs->sk.lead, m->vel, look );
		look[2] += DEFAULT_VIEWHEIGHT - 4;
		VectorSubtract( look, bs->eye, dir );
		vectoangles( dir, bs->idealAngles );
		return;
	}
	// turn toward a noise or a hit
	if ( bs->alertTime && level.time - bs->alertTime < 1800 ) {
		VectorSubtract( bs->alertPos, bs->eye, dir );
		dir[2] += 20;
		vectoangles( dir, bs->idealAngles );
		return;
	}
	// otherwise look where we are going, level with the horizon
	VectorCopy( bs->moveDir, dir );
	if ( VectorLength( bs->velocity ) > 120 ) {
		VectorCopy( bs->velocity, dir );
	}
	dir[2] = 0;
	if ( VectorNormalize( dir ) > 0.1f ) {
		vectoangles( dir, look );
		bs->idealAngles[YAW] = look[YAW];
		bs->idealAngles[PITCH] = 0;
	}
}

/*
RWA_ShotClear: would a shot at this point reach the target (or land
close enough to splash it)? Players do not empty a gun into a ledge.
*/
static qboolean RWA_ShotClear( rwaBot_t *bs, gentity_t *e, vec3_t target ) {
	trace_t		tr;

	trap_Trace( &tr, bs->eye, NULL, NULL, target, bs->client, MASK_SHOT );
	if ( tr.fraction >= 1.0f || tr.entityNum == e->s.number ) {
		return qtrue;
	}
	if ( bs->weapon > WP_NONE && bs->weapon < WP_NUM_WEAPONS && rwaWeapons[bs->weapon].splash
		&& Distance( tr.endpos, target ) < 90 ) {
		return qtrue;
	}
	return qfalse;
}

static qboolean RWA_FriendlyInLine( rwaBot_t *bs, vec3_t target ) {
	trace_t		tr;
	int			i;
	gentity_t	*ent;

	// with or without team damage, never waste shots into teammates
	if ( !RWA_IsTeamGame() ) {
		return qfalse;
	}
	trap_Trace( &tr, bs->eye, NULL, NULL, target, bs->client, MASK_SHOT );
	if ( tr.entityNum < MAX_CLIENTS && tr.entityNum != bs->enemy && RWA_SameTeam( tr.entityNum, bs->client ) ) {
		return qtrue;
	}
	// splash near a teammate
	if ( bs->weapon == WP_ROCKET_LAUNCHER || bs->weapon == WP_GRENADE_LAUNCHER || bs->weapon == WP_BFG ) {
		for ( i = 0; i < MAX_CLIENTS; i++ ) {
			ent = &g_entities[i];
			if ( i == bs->client || !RWA_IsAlive( ent ) || !RWA_SameTeam( i, bs->client ) ) {
				continue;
			}
			if ( Distance( ent->client->ps.origin, tr.endpos ) < 130 ) {
				return qtrue;
			}
		}
	}
	return qfalse;
}

static void RWA_SpringAxis( rwaBot_t *bs, int axis, int vaxis, float ideal, float dt, float w, float z, float maxRate, float ffRate ) {
	float	err, vel, a, h;
	int		i;

	h = dt / 4.0f;
	vel = bs->angVel[vaxis];
	for ( i = 0; i < 4; i++ ) {
		err = AngleSubtract( ideal, bs->viewangles[axis] );
		a = w * w * err + 2.0f * z * w * ( ffRate - vel );
		vel += a * h;
		vel = RWA_Clamp( vel, -maxRate, maxRate );
		bs->viewangles[axis] = AngleMod( bs->viewangles[axis] + vel * h );
	}
	bs->angVel[vaxis] = vel;
}

void RWA_AimFrame( rwaBot_t *bs, float dt ) {
	gentity_t	*e;
	vec3_t		target, dir, ang;
	float		dist, w, z, rate, errYaw, errPitch, tol, size, ffYaw, ffPitch, track;
	qboolean	feet;
	int			wp;

	if ( dt <= 0 ) {
		return;
	}
	bs->wantFire = qfalse;
	w = bs->sk.stiffness;
	z = bs->sk.damping;
	rate = bs->sk.turnRate;
	if ( bs->aimAtEnemy && bs->enemy >= 0 ) {
		e = &g_entities[bs->enemy];
		if ( !e->inuse || ( e->client && !RWA_IsAlive( e ) ) ) {
			bs->aimAtEnemy = qfalse;
		} else {
			RWA_TargetPoint( bs, e, target, &feet );
			VectorCopy( target, bs->aimPoint );
			VectorSubtract( target, bs->eye, dir );
			dist = VectorLength( dir );
			vectoangles( dir, ang );
			wp = bs->weapon;
			if ( wp == WP_GRENADE_LAUNCHER || wp == WP_PROX_LAUNCHER ) {
				ang[PITCH] = RWA_LobPitch( bs, target, rwaWeapons[wp].speed );
			}
			// follow the target's angular motion (better players match it closely)
			ffYaw = ffPitch = 0;
			if ( bs->lastTargetEnt == bs->enemy ) {
				track = 0.45f + 0.55f * bs->sk.lead;
				ffYaw = RWA_Clamp( AngleSubtract( ang[YAW], bs->lastTargetAngles[YAW] ) / dt, -rate, rate ) * track;
				ffPitch = RWA_Clamp( AngleSubtract( ang[PITCH], bs->lastTargetAngles[PITCH] ) / dt, -rate, rate ) * track;
			}
			VectorCopy( ang, bs->lastTargetAngles );
			bs->lastTargetEnt = bs->enemy;
			// smooth scatter drift (no robotic lock-on)
			bs->aimNoise[PITCH] += ( bs->aimNoiseTarget[PITCH] - bs->aimNoise[PITCH] ) * RWA_Clamp( dt * 6.0f, 0, 1 );
			bs->aimNoise[YAW] += ( bs->aimNoiseTarget[YAW] - bs->aimNoise[YAW] ) * RWA_Clamp( dt * 6.0f, 0, 1 );
			bs->idealAngles[PITCH] = ang[PITCH] + bs->aimNoise[PITCH];
			bs->idealAngles[YAW] = ang[YAW] + bs->aimNoise[YAW];
			bs->idealAngles[ROLL] = 0;
			bs->idealAngles[PITCH] = AngleNormalize180( bs->idealAngles[PITCH] );	// vectoangles pitch runs (-360, 0]
			bs->idealAngles[PITCH] = RWA_Clamp( bs->idealAngles[PITCH], -85, 85 );

			RWA_SpringAxis( bs, PITCH, 0, bs->idealAngles[PITCH], dt, w, z, rate, ffPitch );
			RWA_SpringAxis( bs, YAW, 1, bs->idealAngles[YAW], dt, w, z, rate, ffYaw );

			// fire when the crosshair is on (what the bot believes is) the target
			if ( level.time >= bs->reactTime && wp > WP_NONE && wp < WP_NUM_WEAPONS
				&& g_entities[bs->client].client->ps.weapon == wp ) {
				errYaw = fabs( AngleSubtract( bs->idealAngles[YAW], bs->viewangles[YAW] ) );
				errPitch = fabs( AngleSubtract( bs->idealAngles[PITCH], bs->viewangles[PITCH] ) );
				size = e->client ? 20.0f : 24.0f;
				tol = atan2( size, dist + 1.0f ) * ( 180.0f / M_PI ) * rwaWeapons[wp].tolerance * bs->sk.fireTolerance;
				if ( tol < 2.3f ) {
					tol = 2.3f;	// floor of 2.3 deg: pull the trigger once near the target, not after the wobble dies
				}
				if ( wp == WP_GAUNTLET && dist > 72 ) {
					tol = 0;
				}
				if ( errYaw < tol && errPitch < tol * 1.3f && dist < rwaWeapons[wp].maxRange * 1.5f + 150.0f
					&& ( wp != WP_LIGHTNING || dist < 760.0f ) ) {	// no hopeless long-range spam; the beam stops at 768
					if ( !RWA_FriendlyInLine( bs, target ) && RWA_ShotClear( bs, e, target ) ) {	// do not shoot walls
						bs->wantFire = qtrue;
						bs->fireUntil = level.time + 150;
					}
				} else if ( level.time < bs->fireUntil && rwaWeapons[wp].tolerance > 1.6f ) {
					bs->wantFire = qtrue;	// short spray past the target, like a human
				}
			}
			return;
		}
	}
	// relaxed view when not fighting
	if ( !bs->useMoveView ) {
		w *= 0.6f;
		rate *= 0.6f;
		z = 0.9f;
	}
	bs->idealAngles[PITCH] = AngleNormalize180( bs->idealAngles[PITCH] );	// vectoangles pitch runs (-360, 0]
	bs->idealAngles[PITCH] = RWA_Clamp( bs->idealAngles[PITCH], -85, 85 );
	bs->lastTargetEnt = -1;
	RWA_SpringAxis( bs, PITCH, 0, bs->idealAngles[PITCH], dt, w, z, rate, 0 );
	RWA_SpringAxis( bs, YAW, 1, bs->idealAngles[YAW], dt, w, z, rate, 0 );
}

/*
==========================================================================
Holdable items
==========================================================================
*/

void RWA_UseHoldable( rwaBot_t *bs ) {
	gclient_t	*cl;
	int			item, tag, health, i, near;
	gentity_t	*ent;

	cl = g_entities[bs->client].client;
	item = cl->ps.stats[STAT_HOLDABLE_ITEM];
	if ( item <= 0 || item >= bg_numItems ) {
		return;
	}
	tag = bg_itemlist[item].giTag;
	health = cl->ps.stats[STAT_HEALTH];
	switch ( tag ) {
	case HI_MEDKIT:
		if ( health < 30 + bs->caution * 20 ) {
			bs->holdUse = qtrue;
		}
		break;
	case HI_TELEPORTER:
		if ( health < 30 && bs->enemyVisible && !RWA_IsFlagCarrier( bs->client ) ) {
			bs->holdUse = qtrue;
		}
		break;
	case HI_INVULNERABILITY:
		if ( health < 50 && bs->enemyVisible ) {
			bs->holdUse = qtrue;
		}
		break;
	case HI_KAMIKAZE:
		near = 0;
		for ( i = 0; i < MAX_CLIENTS; i++ ) {
			ent = &g_entities[i];
			if ( bs->mem[i].visible && Distance( ent->client->ps.origin, bs->origin ) < 450 ) {
				near++;
			}
		}
		if ( ( near >= 2 && health < 40 ) || ( near >= 3 ) ) {
			bs->holdUse = qtrue;
		}
		break;
	default:
		break;
	}
}
