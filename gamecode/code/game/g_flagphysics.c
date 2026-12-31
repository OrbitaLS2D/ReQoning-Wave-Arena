/*
===========================================================================
RWA: Quake Live 1-Flag CTF flag physics and capture zones, after the
clean-room FnQL-game g_flagphysics.c / g_team.c (GPL v2).
===========================================================================
*/

#include "g_local.h"

static void G_FlagTravelSound( gentity_t *flag, const char *sound ) {
	gentity_t *event = G_TempEntity( flag->r.currentOrigin, EV_GENERAL_SOUND );
	event->s.eventParm = G_SoundIndex( sound );
}

static void G_PushFlag( gentity_t *flag, const gentity_t *pad ) {
	if ( flag->fly_sound_debounce_time < level.time ) {
		flag->fly_sound_debounce_time = level.time + 1500;
		G_FlagTravelSound( flag, "sound/world/jumppad.wav" );
	}
	VectorCopy( flag->r.currentOrigin, flag->s.pos.trBase );
	VectorCopy( pad->s.origin2, flag->s.pos.trDelta );
	flag->s.pos.trTime = level.time - level.msec;
}

static qboolean G_TeleportFlag( gentity_t *flag, const gentity_t *portal ) {
	gentity_t *destination = G_PickTarget( portal->target );
	vec3_t forward;
	int axis;

	if ( !destination ) {
		G_Printf( "Couldn't find teleporter destination\n" );
		return qfalse;
	}
	G_FlagTravelSound( flag, "sound/world/teleout.wav" );
	VectorCopy( destination->s.origin, flag->r.currentOrigin );
	VectorCopy( destination->s.origin, flag->s.pos.trBase );
	AngleVectors( destination->s.angles, forward, NULL, NULL );
	for ( axis = 0; axis < 3; axis++ ) {
		float speed = forward[axis] * 400.0f;
		if ( axis == 2 ) {
			speed += 96.0f;
		}
		flag->s.pos.trDelta[axis] = (float)(int)speed;
	}
	flag->s.pos.trTime = level.time - level.msec;
	G_FlagTravelSound( flag, "sound/world/telein.wav" );
	return qtrue;
}

void G_RunFlagPhysics( gentity_t *flag ) {
	int nearby[MAX_GENTITIES], count, i, axis;
	vec3_t mins, maxs;
	gentity_t *trigger;

	for ( axis = 0; axis < 3; axis++ ) {
		mins[axis] = flag->r.currentOrigin[axis] - 15.0f;
		maxs[axis] = flag->r.currentOrigin[axis] + 15.0f;
	}
	count = trap_EntitiesInBox( mins, maxs, nearby, MAX_GENTITIES );
	for ( i = 0; i < count && i < MAX_GENTITIES && flag->inuse; i++ ) {
		if ( nearby[i] < 0 || nearby[i] >= MAX_GENTITIES ) {
			continue;
		}
		trigger = &g_entities[nearby[i]];
		if ( trigger == flag || !trigger->inuse || !trigger->classname ) {
			continue;
		}
		if ( !strcmp( trigger->classname, "trigger_push" ) ) {
			G_PushFlag( flag, trigger );
		} else if ( !strcmp( trigger->classname, "trigger_teleport" ) ) {
			if ( !G_TeleportFlag( flag, trigger ) ) {
				return;
			}
		} else if ( !strcmp( trigger->classname, "trigger_capturezone" ) && trigger->touch ) {
			trigger->touch( trigger, flag, NULL );
		}
	}
}

/*
================
Team_TouchCaptureZone

QL trigger_capturezone: an opposing carrier, or a thrown team flag, touching
the zone captures at the zone team's flag stand. count is the team score.
================
*/
void Team_TouchCaptureZone( gentity_t *zone, gentity_t *other, trace_t *trace ) {
	gentity_t *player = other, *droppedFlag = NULL, *stand;
	team_t zoneTeam, playerTeam;

	if ( !zone->team || !other ) {
		return;
	}
	if ( !strcmp( zone->team, "red" ) ) {
		zoneTeam = TEAM_RED;
	} else if ( !strcmp( zone->team, "blue" ) ) {
		zoneTeam = TEAM_BLUE;
	} else {
		return;
	}
	if ( !other->client ) {
		if ( g_gametype.integer != GT_1FCTF || !other->item || other->item->giType != IT_TEAM ) {
			return;
		}
		player = other->target_ent;
		droppedFlag = other;
	}
	if ( !player || !player->inuse || !player->client
		|| player->client->pers.connected != CON_CONNECTED ) {
		return;
	}
	playerTeam = player->client->sess.sessionTeam;
	if ( ( playerTeam != TEAM_RED && playerTeam != TEAM_BLUE ) || playerTeam == zoneTeam ) {
		return;
	}
	stand = G_Find( NULL, FOFS( classname ), zoneTeam == TEAM_RED ? "team_CTF_redflag" : "team_CTF_blueflag" );
	if ( stand ) {
		Team_TouchOurFlagDropped( stand, player, playerTeam, droppedFlag, zone->count > 0 ? zone->count : 1 );
	}
}

void SP_trigger_capturezone( gentity_t *ent ) {
	InitTrigger( ent );
	ent->touch = Team_TouchCaptureZone;
	trap_LinkEntity( ent );
}
