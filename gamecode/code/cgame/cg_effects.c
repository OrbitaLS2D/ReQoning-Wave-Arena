// Copyright (C) 1999-2000 Id Software, Inc.
//
// cg_effects.c -- these functions generate localentities, usually as a result
// of event processing

#include "cg_local.h"


/*
==================
CG_BubbleTrail

Bullets shot underwater
==================
*/
void CG_BubbleTrail( const vec3_t start, const vec3_t end, float spacing ) {
	vec3_t		move;
	vec3_t		vec;
	float		len;
	int			i;

	if ( cg_noProjectileTrail.integer || !cg_bubbleTrail.integer ) {	// RWA: + cg_bubbleTrail (QL)
		return;
	}

	VectorCopy (start, move);
	VectorSubtract (end, start, vec);
	len = VectorNormalize (vec);

	// advance a random amount first
	i = rand() % (int)spacing;
	VectorMA( move, i, vec, move );

	VectorScale (vec, spacing, vec);

	for ( ; i < len; i += spacing ) {
		localEntity_t	*le;
		refEntity_t		*re;

		le = CG_AllocLocalEntity();
		le->leFlags = LEF_PUFF_DONT_SCALE;
		le->leType = LE_MOVE_SCALE_FADE;
		le->startTime = cg.time;
		le->endTime = cg.time + 1000 + random() * 250;
		le->lifeRate = 1.0 / ( le->endTime - le->startTime );

		re = &le->refEntity;
		if ( intShaderTime )
			re->u.intShaderTime = cg.time;
		else
			re->u.shaderTime = cg.time / 1000.0f;

		re->reType = RT_SPRITE;
		re->rotation = 0;
		re->radius = 3;
		re->customShader = cgs.media.waterBubbleShader;
		re->shaderRGBA[0] = 0xff;
		re->shaderRGBA[1] = 0xff;
		re->shaderRGBA[2] = 0xff;
		re->shaderRGBA[3] = 0xff;

		le->color[3] = 1.0;

		le->pos.trType = TR_LINEAR;
		le->pos.trTime = cg.time;
		VectorCopy( move, le->pos.trBase );
		le->pos.trDelta[0] = crandom()*5;
		le->pos.trDelta[1] = crandom()*5;
		le->pos.trDelta[2] = crandom()*5 + 6;

		VectorAdd (move, vec, move);
	}
}

/*
=====================
CG_SmokePuff

Adds a smoke puff or blood trail localEntity.
=====================
*/
localEntity_t *CG_SmokePuff( const vec3_t p, const vec3_t vel, 
				   float radius,
				   float r, float g, float b, float a,
				   float duration,
				   int startTime,
				   int fadeInTime,
				   int leFlags,
				   qhandle_t hShader ) {
	static int	seed = 0x92;
	localEntity_t	*le;
	refEntity_t		*re;
//	int fadeInTime = startTime + duration / 2;

	le = CG_AllocLocalEntity();
	le->leFlags = leFlags;
	le->radius = radius;

	re = &le->refEntity;
	re->rotation = Q_random( &seed ) * 360;
	re->radius = radius;

	if ( intShaderTime )
		re->u.intShaderTime = startTime;
	else
		re->u.shaderTime = startTime / 1000.0f;

	le->leType = LE_MOVE_SCALE_FADE;
	le->startTime = startTime;
	le->fadeInTime = fadeInTime;
	le->endTime = startTime + duration;
	if ( fadeInTime > startTime ) {
		le->lifeRate = 1.0 / ( le->endTime - le->fadeInTime );
	}
	else {
		le->lifeRate = 1.0 / ( le->endTime - le->startTime );
	}
	le->color[0] = r;
	le->color[1] = g; 
	le->color[2] = b;
	le->color[3] = a;


	le->pos.trType = TR_LINEAR;
	le->pos.trTime = startTime;
	VectorCopy( vel, le->pos.trDelta );
	VectorCopy( p, le->pos.trBase );

	VectorCopy( p, re->origin );
	re->customShader = hShader;

	// rage pro can't alpha fade, so use a different shader
	if ( cgs.glconfig.hardwareType == GLHW_RAGEPRO ) {
		re->customShader = cgs.media.smokePuffRageProShader;
		re->shaderRGBA[0] = 0xff;
		re->shaderRGBA[1] = 0xff;
		re->shaderRGBA[2] = 0xff;
		re->shaderRGBA[3] = 0xff;
	} else {
		re->shaderRGBA[0] = le->color[0] * 0xff;
		re->shaderRGBA[1] = le->color[1] * 0xff;
		re->shaderRGBA[2] = le->color[2] * 0xff;
		re->shaderRGBA[3] = 0xff;
	}

	re->reType = RT_SPRITE;
	re->radius = le->radius;

	return le;
}

/*
==================
CG_SpawnEffect

Player teleporting in or out
==================
*/
void CG_SpawnEffect( const vec3_t origin ) {
	localEntity_t	*le;
	refEntity_t		*re;

	le = CG_AllocLocalEntity();
	le->leFlags = 0;
	le->leType = LE_FADE_RGB;
	le->startTime = cg.time;
	le->endTime = cg.time + 500;
	le->lifeRate = 1.0 / ( le->endTime - le->startTime );

	le->color[0] = le->color[1] = le->color[2] = le->color[3] = 1.0;

	re = &le->refEntity;

	re->reType = RT_MODEL;

	if ( intShaderTime )
		re->u.intShaderTime = cg.time;
	else
		re->u.shaderTime = cg.time / 1000.0f;

#ifndef MISSIONPACK
	re->customShader = cgs.media.teleportEffectShader;
#endif
	re->hModel = cgs.media.teleportEffectModel;
	AxisClear( re->axis );

	VectorCopy( origin, re->origin );

#ifdef MISSIONPACK
	re->origin[2] += 16;
#else
	re->origin[2] -= 24;
#endif
}


#ifdef MISSIONPACK
/*
===============
CG_LightningBoltBeam
===============
*/
void CG_LightningBoltBeam( vec3_t start, vec3_t end ) {
	localEntity_t	*le;
	refEntity_t		*beam;

	le = CG_AllocLocalEntity();
	le->leFlags = 0;
	le->leType = LE_SHOWREFENTITY;
	le->startTime = cg.time;
	le->endTime = cg.time + 50;

	beam = &le->refEntity;

	VectorCopy( start, beam->origin );
	// this is the end point
	VectorCopy( end, beam->oldorigin );

	beam->reType = RT_LIGHTNING;
	beam->customShader = cgs.media.lightningShader;
}


/*
==================
CG_KamikazeEffect
==================
*/
void CG_KamikazeEffect( vec3_t org ) {
	localEntity_t	*le;
	refEntity_t		*re;

	le = CG_AllocLocalEntity();
	le->leFlags = 0;
	le->leType = LE_KAMIKAZE;
	le->startTime = cg.time;
	le->endTime = cg.time + 3000;//2250;
	le->lifeRate = 1.0 / ( le->endTime - le->startTime );

	le->color[0] = le->color[1] = le->color[2] = le->color[3] = 1.0;

	VectorClear(le->angles.trBase);

	re = &le->refEntity;

	re->reType = RT_MODEL;

	if ( intShaderTime )
		re->u.intShaderTime = cg.time;
	else
		re->u.shaderTime = cg.time / 1000.0f;

	re->hModel = cgs.media.kamikazeEffectModel;

	VectorCopy( org, re->origin );

}

/*
==================
CG_ObeliskExplode
==================
*/
void CG_ObeliskExplode( vec3_t org, int entityNum ) {
	localEntity_t	*le;
	vec3_t origin;

	// create an explosion
	VectorCopy( org, origin );
	origin[2] += 64;
	le = CG_MakeExplosion( origin, vec3_origin,
						   cgs.media.dishFlashModel,
						   cgs.media.rocketExplosionShader,
						   600, qtrue );
	le->light = 300;
	le->lightColor[0] = 1;
	le->lightColor[1] = 0.75;
	le->lightColor[2] = 0.0;
}

/*
==================
CG_ObeliskPain
==================
*/
void CG_ObeliskPain( vec3_t org ) {
	float r;
	sfxHandle_t sfx;

	// hit sound
	r = rand() & 3;
	if ( r < 2 ) {
		sfx = cgs.media.obeliskHitSound1;
	} else if ( r == 2 ) {
		sfx = cgs.media.obeliskHitSound2;
	} else {
		sfx = cgs.media.obeliskHitSound3;
	}
	trap_S_StartSound ( org, ENTITYNUM_NONE, CHAN_BODY, sfx );
}


/*
==================
CG_InvulnerabilityImpact
==================
*/
void CG_InvulnerabilityImpact( vec3_t org, vec3_t angles ) {
	localEntity_t	*le;
	refEntity_t		*re;
	int				r;
	sfxHandle_t		sfx;

	le = CG_AllocLocalEntity();
	le->leFlags = 0;
	le->leType = LE_INVULIMPACT;
	le->startTime = cg.time;
	le->endTime = cg.time + 1000;
	le->lifeRate = 1.0 / ( le->endTime - le->startTime );

	le->color[0] = le->color[1] = le->color[2] = le->color[3] = 1.0;

	re = &le->refEntity;

	re->reType = RT_MODEL;

	if ( intShaderTime )
		re->u.intShaderTime = cg.time;
	else
		re->u.shaderTime = cg.time / 1000.0f;

	re->hModel = cgs.media.invulnerabilityImpactModel;

	VectorCopy( org, re->origin );
	AnglesToAxis( angles, re->axis );

	r = rand() & 3;
	if ( r < 2 ) {
		sfx = cgs.media.invulnerabilityImpactSound1;
	} else if ( r == 2 ) {
		sfx = cgs.media.invulnerabilityImpactSound2;
	} else {
		sfx = cgs.media.invulnerabilityImpactSound3;
	}
	trap_S_StartSound (org, ENTITYNUM_NONE, CHAN_BODY, sfx );
}

/*
==================
CG_InvulnerabilityJuiced
==================
*/
void CG_InvulnerabilityJuiced( vec3_t org ) {
	localEntity_t	*le;
	refEntity_t		*re;
	vec3_t			angles;

	le = CG_AllocLocalEntity();
	le->leFlags = 0;
	le->leType = LE_INVULJUICED;
	le->startTime = cg.time;
	le->endTime = cg.time + 10000;
	le->lifeRate = 1.0 / ( le->endTime - le->startTime );

	le->color[0] = le->color[1] = le->color[2] = le->color[3] = 1.0;

	re = &le->refEntity;

	re->reType = RT_MODEL;

	if ( intShaderTime )
		re->u.intShaderTime = cg.time;
	else
		re->u.shaderTime = cg.time / 1000.0f;

	re->hModel = cgs.media.invulnerabilityJuicedModel;

	VectorCopy( org, re->origin );
	VectorClear(angles);
	AnglesToAxis( angles, re->axis );

	trap_S_StartSound (org, ENTITYNUM_NONE, CHAN_BODY, cgs.media.invulnerabilityJuicedSound );
}
#endif


/*
==================
CG_ScorePlum
==================
*/
void CG_ScorePlum( int client, const vec3_t origin, int score ) {
	localEntity_t	*le;
	refEntity_t		*re;
	vec3_t			angles;
	static vec3_t lastPos;

	// only visualize for the client that scored
	if (client != cg.predictedPlayerState.clientNum || cg_scorePlum.integer == 0) {
		return;
	}

	le = CG_AllocLocalEntity();
	le->leFlags = 0;
	le->leType = LE_SCOREPLUM;
	le->startTime = cg.time;
	le->endTime = cg.time + 4000;
	le->lifeRate = 1.0 / ( le->endTime - le->startTime );

	
	le->color[0] = le->color[1] = le->color[2] = le->color[3] = 1.0;
	le->radius = score;
	
	VectorCopy( origin, le->pos.trBase );
	if ( origin[2] >= lastPos[2] - 20 && origin[2] <= lastPos[2] + 20 ) {
		le->pos.trBase[2] -= 20;
	}

	//CG_Printf( "Plum origin %i %i %i -- %i\n", (int)org[0], (int)org[1], (int)org[2], (int)Distance(org, lastPos));
	VectorCopy(origin, lastPos);

	re = &le->refEntity;

	re->reType = RT_SPRITE;
	re->radius = 16;

	VectorClear(angles);
	AnglesToAxis( angles, re->axis );
}


/*
====================
CG_MakeExplosion
====================
*/
localEntity_t *CG_MakeExplosion( const vec3_t origin, const vec3_t dir,
								qhandle_t hModel, qhandle_t shader,
								int msec, qboolean isSprite ) {
	float			ang;
	localEntity_t	*ex;
	int				offset;
	vec3_t			tmpVec, newOrigin;

	if ( msec <= 0 ) {
		CG_Error( "CG_MakeExplosion: msec = %i", msec );
	}

	// skew the time a bit so they aren't all in sync
	offset = rand() & 63;

	ex = CG_AllocLocalEntity();
	if ( isSprite ) {
		ex->leType = LE_SPRITE_EXPLOSION;

		// randomly rotate sprite orientation
		ex->refEntity.rotation = rand() % 360;
		VectorScale( dir, 16, tmpVec );
		VectorAdd( tmpVec, origin, newOrigin );
	} else {
		ex->leType = LE_EXPLOSION;
		VectorCopy( origin, newOrigin );

		// set axis with random rotate
		if ( !dir ) {
			AxisClear( ex->refEntity.axis );
		} else {
			ang = rand() % 360;
			VectorCopy( dir, ex->refEntity.axis[0] );
			RotateAroundDirection( ex->refEntity.axis, ang );
		}
	}

	ex->startTime = cg.time - offset;
	ex->endTime = ex->startTime + msec;

	// bias the time so all shader effects start correctly
	if ( intShaderTime )
		ex->refEntity.u.intShaderTime = ex->startTime;
	else
		ex->refEntity.u.shaderTime = ex->startTime / 1000.0f;

	ex->refEntity.hModel = hModel;
	ex->refEntity.customShader = shader;

	// set origin
	VectorCopy( newOrigin, ex->refEntity.origin );
	VectorCopy( newOrigin, ex->refEntity.oldorigin );

	ex->color[0] = ex->color[1] = ex->color[2] = 1.0;

	return ex;
}


/*
=================
CG_Bleed

This is the spurt of blood when a character gets hit
=================
*/
void CG_Bleed( const vec3_t origin, int entityNum ) {
	localEntity_t	*ex;

	if ( !cg_blood.integer ) {
		return;
	}

	ex = CG_AllocLocalEntity();
	ex->leType = LE_EXPLOSION;

	ex->startTime = cg.time;
	ex->endTime = ex->startTime + 500;
	
	VectorCopy ( origin, ex->refEntity.origin);
	ex->refEntity.reType = RT_SPRITE;
	ex->refEntity.rotation = rand() % 360;
	ex->refEntity.radius = 24;

	ex->refEntity.customShader = cgs.media.bloodExplosionShader;

	// don't show player's own blood in view
	if ( entityNum == cg.snap->ps.clientNum ) {
		ex->refEntity.renderfx |= RF_THIRD_PERSON;
	}
}



/*
==================
CG_LaunchGib
==================
*/
static void CG_LaunchGib( const vec3_t origin, const vec3_t velocity, qhandle_t hModel ) {
	localEntity_t	*le;
	refEntity_t		*re;

	le = CG_AllocLocalEntity();
	re = &le->refEntity;

	le->leType = LE_FRAGMENT;
	le->startTime = cg.time;
	le->endTime = le->startTime + 5000 + random() * 3000;

	VectorCopy( origin, re->origin );
	AxisCopy( axisDefault, re->axis );
	re->hModel = hModel;

	le->pos.trType = TR_GRAVITY;
	VectorCopy( origin, le->pos.trBase );
	VectorCopy( velocity, le->pos.trDelta );
	le->pos.trTime = cg.time;

	le->bounceFactor = 0.6f;

	le->leBounceSoundType = LEBS_BLOOD;
	le->leMarkType = LEMT_BLOOD;
}

/*
===================
CG_GibPlayer

Generated a bunch of gibs launching out from the bodies location
===================
*/
#define	GIB_VELOCITY	250
#define	GIB_JUMP		250
/*
===================
CG_GibSparks

RWA: cg_gibs 2 (QL-style sparks): a burst of small falling sparks
instead of gib models.
===================
*/
#define	GIB_SPARKS		32	// RWA
static void CG_GibSparks( const vec3_t origin ) {	// RWA
	localEntity_t	*le;
	refEntity_t		*re;
	int				i;

	for ( i = 0; i < GIB_SPARKS; i++ ) {
		le = CG_AllocLocalEntity();
		re = &le->refEntity;

		le->leType = LE_MOVE_SCALE_FADE;
		le->leFlags = LEF_PUFF_DONT_SCALE;
		le->startTime = cg.time;
		le->endTime = cg.time + 500 + ( rand() % 700 );
		le->lifeRate = 1.0f / ( le->endTime - le->startTime );
		le->radius = 2;
		le->color[0] = le->color[1] = le->color[2] = le->color[3] = 1.0f;

		le->pos.trType = TR_GRAVITY;
		le->pos.trTime = cg.time;
		VectorCopy( origin, le->pos.trBase );
		le->pos.trDelta[0] = crandom() * GIB_VELOCITY;
		le->pos.trDelta[1] = crandom() * GIB_VELOCITY;
		le->pos.trDelta[2] = GIB_JUMP * 0.5f + random() * GIB_VELOCITY;

		re->reType = RT_SPRITE;
		re->radius = 2.5f;
		re->customShader = cgs.media.tracerShader;
		re->shaderRGBA[0] = re->shaderRGBA[1] = re->shaderRGBA[2] = re->shaderRGBA[3] = 255;
		if ( intShaderTime ) {
			re->u.intShaderTime = cg.time;
		} else {
			re->u.shaderTime = cg.time / 1000.0f;
		}
		VectorCopy( origin, re->origin );
	}
}

void CG_GibPlayer( const vec3_t playerOrigin ) {
	vec3_t	origin, velocity;

	// RWA: gibs and sparks no longer depend on com_blood; cg_gibs decides them

	// RWA: cg_gibs 2: sparks instead of gib models
	if ( cg_gibs.integer == 2 ) {
		CG_GibSparks( playerOrigin );
		return;
	}

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	if ( rand() & 1 ) {
		CG_LaunchGib( origin, velocity, cgs.media.gibSkull );
	} else {
		CG_LaunchGib( origin, velocity, cgs.media.gibBrain );
	}

	// allow gibs to be turned off for speed
	if ( !cg_gibs.integer ) {
		return;
	}

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibAbdomen );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibArm );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibChest );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibFist );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibFoot );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibForearm );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibIntestine );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibLeg );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*GIB_VELOCITY;
	velocity[1] = crandom()*GIB_VELOCITY;
	velocity[2] = GIB_JUMP + crandom()*GIB_VELOCITY;
	CG_LaunchGib( origin, velocity, cgs.media.gibLeg );
}

/*
==================
CG_LaunchExplode
==================
*/
void CG_LaunchExplode( vec3_t origin, vec3_t velocity, qhandle_t hModel ) {
	localEntity_t	*le;
	refEntity_t		*re;

	le = CG_AllocLocalEntity();
	re = &le->refEntity;

	le->leType = LE_FRAGMENT;
	le->startTime = cg.time;
	le->endTime = le->startTime + 10000 + random() * 6000;

	VectorCopy( origin, re->origin );
	AxisCopy( axisDefault, re->axis );
	re->hModel = hModel;

	le->pos.trType = TR_GRAVITY;
	VectorCopy( origin, le->pos.trBase );
	VectorCopy( velocity, le->pos.trDelta );
	le->pos.trTime = cg.time;

	le->bounceFactor = 0.1f;

	le->leBounceSoundType = LEBS_BRASS;
	le->leMarkType = LEMT_NONE;
}

#define	EXP_VELOCITY	100
#define	EXP_JUMP		150
/*
===================
CG_BigExplode

Generated a bunch of gibs launching out from the bodies location
===================
*/
void CG_BigExplode( vec3_t playerOrigin ) {
	vec3_t	origin, velocity;

	if ( !cg_blood.integer ) {
		return;
	}

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*EXP_VELOCITY;
	velocity[1] = crandom()*EXP_VELOCITY;
	velocity[2] = EXP_JUMP + crandom()*EXP_VELOCITY;
	CG_LaunchExplode( origin, velocity, cgs.media.smoke2 );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*EXP_VELOCITY;
	velocity[1] = crandom()*EXP_VELOCITY;
	velocity[2] = EXP_JUMP + crandom()*EXP_VELOCITY;
	CG_LaunchExplode( origin, velocity, cgs.media.smoke2 );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*EXP_VELOCITY*1.5;
	velocity[1] = crandom()*EXP_VELOCITY*1.5;
	velocity[2] = EXP_JUMP + crandom()*EXP_VELOCITY;
	CG_LaunchExplode( origin, velocity, cgs.media.smoke2 );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*EXP_VELOCITY*2.0;
	velocity[1] = crandom()*EXP_VELOCITY*2.0;
	velocity[2] = EXP_JUMP + crandom()*EXP_VELOCITY;
	CG_LaunchExplode( origin, velocity, cgs.media.smoke2 );

	VectorCopy( playerOrigin, origin );
	velocity[0] = crandom()*EXP_VELOCITY*2.5;
	velocity[1] = crandom()*EXP_VELOCITY*2.5;
	velocity[2] = EXP_JUMP + crandom()*EXP_VELOCITY;
	CG_LaunchExplode( origin, velocity, cgs.media.smoke2 );
}


/*
==================
RWA: QL damage numbers (cg_damagePlum)

Written for RWA from the published FnQL behavior notes. Digits are RWA's
own gfx/2d/numbers art. Placement, drift, size and fade follow QL:
origin jitter +/-10, sideways drift +/-50 per second, upward 120-140 per
second plus 150*t*t, one second life, full alpha for 600 ms.
==================
*/
#define CG_MAX_DAMAGE_PLUMS 32

typedef struct {
	qboolean	active;
	int			startedAt;
	vec3_t		origin;
	vec4_t		color;
	float		horizontalSpeed, verticalSpeed;
	char		text[16];
} cgDamagePlum_t;

static cgDamagePlum_t cg_damagePlums[CG_MAX_DAMAGE_PLUMS];
static unsigned cg_damagePlumRandom = 0x92;

static const float cg_weaponPlumColors[15][4] = {
	{0.0f, 0.0f, 0.0f, 1.0f},
	{0.0f, 0.847f, 1.0f, 1.0f},
	{1.0f, 1.0f, 0.0f, 1.0f},
	{1.0f, 0.49f, 0.0f, 1.0f},
	{0.007f, 0.564f, 0.07f, 1.0f},
	{1.0f, 0.003f, 0.003f, 1.0f},
	{1.0f, 1.0f, 0.729f, 1.0f},
	{0.0f, 1.0f, 0.0f, 1.0f},
	{0.772f, 0.0f, 1.0f, 1.0f},
	{0.003f, 0.352f, 1.0f, 1.0f},
	{0.317f, 0.666f, 0.862f, 1.0f},
	{0.0f, 1.0f, 0.701f, 1.0f},
	{1.0f, 0.0f, 0.486f, 1.0f},
	{0.721f, 0.721f, 0.721f, 1.0f},
	{0.807f, 0.647f, 0.0f, 1.0f}
};

static float CG_PlumRandom( void ) {
	cg_damagePlumRandom = cg_damagePlumRandom * 69069u + 1u;
	return ( cg_damagePlumRandom & 65535u ) * ( 1.0f / 65536.0f );
}

static qboolean CG_PlumWeaponEnabled( int weapon ) {
	static const char *const tokens[] = {
		"", "g", "mg", "sg", "gl", "rl", "lg", "rg", "pg", "bfg", "gh", "ng", "pl", "cg", "hmg"
	};
	char buf[MAX_CVAR_VALUE_STRING];
	char *cursor;
	int i;

	if ( weapon <= WP_NONE || weapon >= 15 ) {
		return qfalse;
	}
	trap_Cvar_VariableStringBuffer( "cg_damagePlum", buf, sizeof( buf ) );
	cursor = buf;
	for ( i = 0; i < 16; i++ ) {
		char *token = COM_ParseExt( &cursor, qfalse );
		if ( !token[0] ) {
			break;
		}
		if ( !Q_stricmp( token, tokens[weapon] ) ) {
			return qtrue;
		}
	}
	return qfalse;
}

void CG_DamagePlum( centity_t *cent ) {
	entityState_t	*event = &cent->currentState;
	cgDamagePlum_t	*plum = NULL;
	int				i, damage = event->time;
	int				weapon = event->generic1;
	float			fraction;

	if ( !cg.snap || event->clientNum != cg.snap->ps.clientNum ) {
		return;
	}
	if ( !CG_PlumWeaponEnabled( weapon ) ) {
		return;
	}
	for ( i = 0; i < CG_MAX_DAMAGE_PLUMS; i++ ) {
		cgDamagePlum_t *candidate = &cg_damagePlums[i];
		if ( !candidate->active || (unsigned)cg.time - (unsigned)candidate->startedAt >= 1000u ) {
			plum = candidate;
			break;
		}
	}
	if ( !plum ) {
		return;
	}
	memset( plum, 0, sizeof( *plum ) );
	plum->active = qtrue;
	plum->startedAt = cg.time;
	Com_sprintf( plum->text, sizeof( plum->text ), "%i", damage );
	if ( cg_damagePlumColorStyle.integer == 3 ) {
		if ( weapon < 0 || weapon >= 15 ) {
			weapon = 0;
		}
		memcpy( plum->color, cg_weaponPlumColors[weapon], sizeof( plum->color ) );
	} else if ( cg_damagePlumColorStyle.integer == 2 ) {
		plum->color[0] = damage > 25 ? 1.0f : 0.25f;
		plum->color[1] = damage > 75 ? 0.0f : damage > 50 ? 0.5f : damage > 25 ? 1.0f : 0.5f;
		plum->color[2] = damage > 25 ? 0.0f : 1.0f;
		plum->color[3] = 1.0f;
	} else {
		fraction = damage * 0.01f;
		if ( fraction < 0 ) {
			fraction = 0;
		}
		if ( fraction > 1 ) {
			fraction = 1;
		}
		plum->color[0] = plum->color[3] = 1;
		plum->color[1] = plum->color[2] = 1 - fraction;
	}
	for ( i = 0; i < 3; i++ ) {
		plum->origin[i] = cent->lerpOrigin[i] + CG_PlumRandom() * 20 - 10;
	}
	plum->horizontalSpeed = CG_PlumRandom() * 100 - 50;
	plum->verticalSpeed = -120 - CG_PlumRandom() * 20;
}

void CG_DrawDamagePlums( void ) {
	float	size = 0.15f * 480.0f / 8.0f;	// QL: 0.15 * vidHeight / 8 pixels = 9 virtual units
	int		i;

	for ( i = 0; i < CG_MAX_DAMAGE_PLUMS; i++ ) {
		cgDamagePlum_t	*plum = &cg_damagePlums[i];
		unsigned		elapsed = (unsigned)cg.time - (unsigned)plum->startedAt;
		vec4_t			color;
		float			seconds, x, y, dx, dy;
		int				d, n, digits[8], numdigits, negative;
		float			dw;

		if ( !plum->active ) {
			continue;
		}
		if ( elapsed >= 1000u ) {
			plum->active = qfalse;
			continue;
		}
		if ( !CG_WorldToScreen( plum->origin, &x, &y ) ) {
			continue;
		}
		seconds = elapsed * 0.001f;
		// QL offsets are vx*t and vy*t + 150*t*t on the 640x480 canvas,
		// x scaled by vidWidth/640 and y by vidHeight/480.
		dx = plum->horizontalSpeed * seconds * ( cgs.glconfig.vidWidth / 640.0f ) / cgs.screenXScale;
		dy = ( plum->verticalSpeed * seconds + 150.0f * seconds * seconds ) * ( cgs.glconfig.vidHeight / 480.0f ) / cgs.screenYScale;
		x += dx;
		y += dy;
		memcpy( color, plum->color, sizeof( color ) );
		if ( elapsed > 600u ) {
			color[3] *= ( 1000u - elapsed ) / 400.0f;
		}
		d = atoi( plum->text );
		negative = qfalse;
		if ( d < 0 ) {
			negative = qtrue;
			d = -d;
		}
		numdigits = 0;
		do {
			digits[numdigits++] = d % 10;
			d /= 10;
		} while ( d && numdigits < 7 );
		if ( negative && numdigits < 8 ) {
			digits[numdigits++] = 10;
		}
		dw = size;
		trap_R_SetColor( color );
		for ( n = 0; n < numdigits; n++ ) {
			float px = x + ( numdigits - 1 - n ) * dw;
			float py = y;
			float pw = dw;
			float ph = size;
			CG_AdjustFrom640( &px, &py, &pw, &ph );
			trap_R_DrawStretchPic( px, py, pw, ph, 0, 0, 1, 1, cgs.media.numberShaders[digits[n]] );
		}
		trap_R_SetColor( NULL );
	}
}
