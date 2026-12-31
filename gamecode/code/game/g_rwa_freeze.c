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

// Freeze Tag mechanics (ft, ift, rft) and mode-scaled off-hand grapple helpers.

#include "g_local.h"

/*
==================
G_GrappleSpeed / G_GrapplePull / G_GrappleDelayMs

Modes with grapple == 2 (rft) use fast ufreeze-style hook parameters;
all other modes keep stock grapple constants unchanged.
==================
*/
int G_GrappleSpeed( void ) {
	return ( G_Mode()->grapple >= 2 ) ? RWA_GRAPPLE_FAST_SPEED : RWA_GRAPPLE_SPEED;
}

int G_GrapplePull( void ) {
	return ( G_Mode()->grapple >= 2 ) ? RWA_GRAPPLE_FAST_PULL : RWA_GRAPPLE_PULL;
}

int G_GrappleDelayMs( void ) {
	return ( G_Mode()->grapple >= 2 ) ? RWA_GRAPPLE_FAST_DELAY_MS : RWA_GRAPPLE_DELAY_MS;
}

/*
==================
G_FreezeClearClient

Resets all Freeze Tag state on a client.
==================
*/
void G_FreezeClearClient( gclient_t *cl ) {
	if ( !cl ) {
		return;
	}
	cl->rwaFrozen = qfalse;
	cl->rwaFreezeRespawn = qfalse;
	cl->rwaFreezeTime = 0;
	cl->rwaThawTimeLeft = 0;
	cl->rwaThawHelper = -1;
	cl->rwaThawHudTime = 0;
	cl->ps.powerups[PW_FROZEN] = 0;
	cl->ps.stats[STAT_THAW] = 0;
}

#define RWA_FREEZE_ENV_RESPAWN_MS	5000	// QL g_freezeEnvironmentalRespawnDelay
#define RWA_FREEZE_RESPAWN_MIN_MS	2100	// QL g_respawn_delay_min

/*
==================
G_FreezeRemove

RWA: QL G_FreezeRemove. The frozen shell is shattered and removed. If the
team still has someone alive, the player becomes dead and respawns alive
(after 2100 ms, on attack, or forced 2400 ms later). If nobody on the team
is alive the round is lost and the player waits for the next round.
==================
*/
static void G_FreezeRemove( gentity_t *ent ) {
	gclient_t	*cl = ent->client;
	gentity_t	*te;
	int			i, alive = 0;

	G_FreezeClearClient( cl );
	cl->ps.pm_type = PM_DEAD;
	ent->health = cl->ps.stats[STAT_HEALTH] = GIB_HEALTH;
	cl->respawnTime = level.time + RWA_FREEZE_RESPAWN_MIN_MS;

	for ( i = 0; i < level.maxclients; i++ ) {
		if ( i != ent - g_entities && G_RoundIsAlive( i )
			&& level.clients[ i ].sess.sessionTeam == cl->sess.sessionTeam ) {
			alive++;
		}
	}
	if ( !alive || level.warmupTime ) {
		cl->rwaFreezeRespawn = qfalse;
		ent->takedamage = qfalse;
		ent->r.contents = 0;
		trap_UnlinkEntity( ent );
		G_RoundRefreshCounts();
		return;
	}

	te = G_TempEntity( ent->r.currentOrigin, EV_OBITUARY );
	te->s.eventParm = MOD_THAW;
	te->s.otherEntityNum = (int)( ent - g_entities );
	te->s.otherEntityNum2 = ENTITYNUM_WORLD;
	te->r.svFlags = SVF_BROADCAST;

	te = G_TempEntity( ent->r.currentOrigin, EV_GLOBAL_TEAM_SOUND );
	te->r.svFlags |= SVF_BROADCAST;
	te->s.eventParm = ( cl->sess.sessionTeam == TEAM_RED ) ? GTS_RED_RETURN : GTS_BLUE_RETURN;

	GibEntity( ent, ENTITYNUM_WORLD );
	cl->rwaFreezeRespawn = qtrue;
	G_RoundRefreshCounts();
}

/*
==================
G_FreezeEnvironmentalDamage

RWA: QL rule for a frozen body hit by the environment. Falling, crush and
telefrag shatter it at once; lava, slime and the void shatter it once it
has been frozen for 5 s. Returns qtrue if the body was removed.
==================
*/
qboolean G_FreezeEnvironmentalDamage( gentity_t *targ, int mod ) {
	gclient_t	*cl;

	if ( !targ || !targ->client || !targ->client->rwaFrozen || !G_Mode()->freeze ) {
		return qfalse;
	}
	cl = targ->client;
	if ( mod == MOD_FALLING || mod == MOD_TELEFRAG || mod == MOD_CRUSH
		|| ( ( mod == MOD_SLIME || mod == MOD_LAVA || mod == MOD_SUICIDE || mod == MOD_TRIGGER_HURT )
			&& level.time > cl->rwaFreezeTime + RWA_FREEZE_ENV_RESPAWN_MS ) ) {
		G_FreezeRemove( targ );
		return qtrue;
	}
	return qfalse;
}

/*
==================
G_FreezePlayer

Freezes a killed player in place instead of turning them into a corpse.
==================
*/
void G_FreezePlayer( gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int meansOfDeath ) {
	gclient_t	*cl;
	int			thawMs, autoMs;

	(void)inflictor;
	(void)attacker;

	if ( !self || !self->client ) {
		return;
	}
	cl = self->client;

	G_FreezeClearClient( cl );	// clears any old respawn flag

	thawMs = G_Mode()->thawTime;
	if ( thawMs <= 0 ) {
		thawMs = 2000;
	}
	autoMs = G_Mode()->autoThawTime;

	// Clear timed powerups before setting PW_FROZEN.
	memset( cl->ps.powerups, 0, sizeof( cl->ps.powerups ) );

	cl->rwaFrozen = qtrue;
	cl->rwaFreezeTime = level.time;
	cl->rwaThawTimeLeft = thawMs;
	cl->rwaThawHelper = -1;
	cl->rwaThawHudTime = 0;

	cl->ps.powerups[PW_FROZEN] = ( !level.warmupTime && autoMs > 0 )
		? ( level.time + autoMs ) : INT_MAX;
	cl->ps.pm_type = PM_FREEZE;
	cl->ps.stats[STAT_THAW] = 0;
	cl->ps.stats[STAT_HEALTH] = 1;
	VectorClear( cl->ps.velocity );

	self->health = 1;
	self->takedamage = qtrue;	// RWA: shots still hit the frozen body so they can knock it around
	self->flags &= ~FL_NO_KNOCKBACK;	// RWA: death set this; frozen bodies still take weapon knockback
	self->r.contents = CONTENTS_BODY;
	self->s.loopSound = 0;

	BG_PlayerStateToEntityState( &cl->ps, &self->s, qtrue );
	trap_LinkEntity( self );

	// RWA: QL G_FreezeDeath: a freeze by falling, crush or telefrag shatters
	// the shell at once (lava, slime and the void do it after 5 s, in G_Damage)
	if ( meansOfDeath == MOD_FALLING || meansOfDeath == MOD_TELEFRAG || meansOfDeath == MOD_CRUSH ) {
		G_FreezeRemove( self );
	}

	G_RoundOnClientDeath( self );
}

/*
==================
G_FreezeThaw

Thaws a frozen player, awards the helper (+2 points + assist), and respawns
the thawed player into the active round.
==================
*/
void G_FreezeThaw( gentity_t *ent, gentity_t *helper ) {
	gclient_t	*cl;
	gentity_t	*te;
	team_t		team;

	if ( !ent || !ent->client || !ent->client->rwaFrozen ) {
		return;
	}
	cl = ent->client;
	team = cl->sess.sessionTeam;

	G_FreezeClearClient( cl );

	if ( helper && helper->client && !level.warmupTime ) {
		AddScore( helper, ent->r.currentOrigin, RWA_FREEZE_THAW_POINTS );
		helper->client->ps.persistant[PERS_ASSIST_COUNT]++;
		helper->client->ps.eFlags &= ~( EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT |
			EF_AWARD_GAUNTLET | EF_AWARD_ASSIST | EF_AWARD_DEFEND | EF_AWARD_CAP );
		helper->client->ps.eFlags |= EF_AWARD_ASSIST;
		helper->client->rewardTime = level.time + REWARD_SPRITE_TIME;
		helper->client->ps.stats[STAT_THAW] = 0;
		helper->client->rwaThawHudTime = 0;

		G_LogPrintf( "Thaw: %i %i: %s thawed %s\n",
			(int)( helper - g_entities ), (int)( ent - g_entities ),
			helper->client->pers.netname, cl->pers.netname );
	} else if ( !level.warmupTime ) {
		G_LogPrintf( "AutoThaw: %i: %s auto-thawed\n",
			(int)( ent - g_entities ), cl->pers.netname );
	}

	if ( !level.warmupTime ) {
		// RWA: the client shows the thaw message from this obituary event (as FnQL)
		te = G_TempEntity( ent->r.currentOrigin, EV_OBITUARY );
		te->s.eventParm = MOD_THAW;
		te->s.otherEntityNum = (int)( ent - g_entities );
		te->s.otherEntityNum2 = ( helper && helper->client ) ? (int)( helper - g_entities ) : ENTITYNUM_WORLD;
		te->r.svFlags = SVF_BROADCAST;

		te = G_TempEntity( ent->r.currentOrigin, EV_GLOBAL_TEAM_SOUND );
		te->r.svFlags |= SVF_BROADCAST;
		te->s.eventParm = ( team == TEAM_RED ) ? GTS_RED_RETURN : GTS_BLUE_RETURN;
	}

	cl->ps.pm_type = PM_NORMAL;
	cl->rwaThawSpawning = qtrue;
	ClientSpawn( ent );

	G_RoundRefreshCounts();
}

/*
==================
G_FreezeCanHelperThaw

Returns qtrue if other is a living, unfrozen teammate within thaw radius
with clear line of sight (no thawing through solid walls).
==================
*/
static qboolean G_FreezeCanHelperThaw( gentity_t *frozen, gentity_t *other ) {
	vec3_t	diff;
	trace_t	tr;

	if ( !other || other == frozen || !other->inuse || !other->client ) {
		return qfalse;
	}
	if ( !G_RoundIsAlive( (int)( other - g_entities ) ) ) {
		return qfalse;
	}
	if ( !OnSameTeam( frozen, other ) ) {
		return qfalse;
	}
	VectorSubtract( other->client->ps.origin, frozen->client->ps.origin, diff );
	if ( VectorLength( diff ) > RWA_FREEZE_THAW_RADIUS ) {
		return qfalse;
	}
	trap_Trace( &tr, frozen->client->ps.origin, NULL, NULL, other->client->ps.origin,
		ENTITYNUM_NONE, CONTENTS_SOLID );
	if ( tr.fraction < 1.0f ) {
		return qfalse;
	}
	return qtrue;
}

/*
==================
G_FreezeThink

Per-command tick for a frozen player: handles autothaw, teammate proximity
thawing, thaw progress HUD updates, and progress decay when unattended.
==================
*/
void G_FreezeThink( gentity_t *ent, int msec ) {
	gclient_t	*cl;
	gentity_t	*helper;
	int			i, thawMs, pct;

	if ( !ent || !ent->client || !ent->client->rwaFrozen ) {
		return;
	}
	cl = ent->client;
	cl->ps.pm_type = PM_FREEZE;
	ent->health = 1;
	cl->ps.stats[STAT_HEALTH] = 1;
	ent->takedamage = qtrue;	// RWA: shots still hit the frozen body so they can knock it around
	ent->flags &= ~FL_NO_KNOCKBACK;	// RWA: keep frozen bodies knockable

	if ( !level.warmupTime && level.roundState != ROUND_ACTIVE ) {
		return;
	}

	// Autothaw after mode autoThawTime (120 s in QL ft/ift/rft).
	if ( !level.warmupTime && G_Mode()->autoThawTime > 0 &&
		level.time - cl->rwaFreezeTime >= G_Mode()->autoThawTime ) {
		G_FreezeThaw( ent, NULL );
		return;
	}

	thawMs = G_Mode()->thawTime;
	if ( thawMs <= 0 ) {
		thawMs = 2000;
	}

	// Prefer the teammate who started thawing if still in range and LOS.
	helper = NULL;
	if ( !level.warmupTime ) {
		if ( cl->rwaThawHelper >= 0 && cl->rwaThawHelper < level.maxclients ) {
			gentity_t *prev = &g_entities[ cl->rwaThawHelper ];
			if ( G_FreezeCanHelperThaw( ent, prev ) ) {
				helper = prev;
			}
		}
		if ( !helper ) {
			for ( i = 0; i < level.maxclients; i++ ) {
				gentity_t *cand = &g_entities[ i ];
				if ( G_FreezeCanHelperThaw( ent, cand ) ) {
					helper = cand;
					break;
				}
			}
		}
	}

	if ( helper || level.warmupTime ) {
		cl->rwaThawTimeLeft -= msec;
		if ( cl->rwaThawTimeLeft < 0 ) {
			cl->rwaThawTimeLeft = 0;
		}
		pct = ( ( thawMs - cl->rwaThawTimeLeft ) * 100 ) / thawMs;
		if ( pct < 1 ) {
			pct = 1;
		} else if ( pct > 100 ) {
			pct = 100;
		}
		cl->ps.stats[STAT_THAW] = pct;

		if ( helper ) {
			cl->rwaThawHelper = (int)( helper - g_entities );
			if ( pct > helper->client->ps.stats[STAT_THAW] || level.time > helper->client->rwaThawHudTime ) {
				helper->client->ps.stats[STAT_THAW] = pct;
			}
			helper->client->rwaThawHudTime = level.time + 200;
		}
	} else {
		cl->rwaThawHelper = -1;
		cl->rwaThawTimeLeft += msec;
		if ( cl->rwaThawTimeLeft > thawMs ) {
			cl->rwaThawTimeLeft = thawMs;
		}
		pct = ( ( thawMs - cl->rwaThawTimeLeft ) * 100 ) / thawMs;
		if ( pct < 0 ) {
			pct = 0;
		} else if ( pct > 100 ) {
			pct = 100;
		}
		cl->ps.stats[STAT_THAW] = pct;
	}

	if ( cl->rwaThawTimeLeft <= 0 ) {
		G_FreezeThaw( ent, helper );
	}
}
