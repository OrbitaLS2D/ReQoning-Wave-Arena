// Copyright (C) 1999-2000 Id Software, Inc.
//
#include "g_local.h"

// g_client.c -- client functions that don't happen every frame

const vec3_t	playerMins = {-15, -15, -24};
const vec3_t	playerMaxs = { 15,  15,  32};

static char	ban_reason[MAX_CVAR_VALUE_STRING];

/*QUAKED info_player_deathmatch (1 0 1) (-16 -16 -24) (16 16 32) initial
potential spawning position for deathmatch games.
The first time a player enters the game, they will be at an 'initial' spot.
Targets will be fired when someone spawns in on them.
"nobots" will prevent bots from using this spot.
"nohumans" will prevent non-bots from using this spot.
*/
void SP_info_player_deathmatch( gentity_t *ent ) {
	int		i;

	G_SpawnInt( "nobots", "0", &i);
	if ( i ) {
		ent->flags |= FL_NO_BOTS;
	}
	G_SpawnInt( "nohumans", "0", &i );
	if ( i ) {
		ent->flags |= FL_NO_HUMANS;
	}
}

/*QUAKED info_player_start (1 0 0) (-16 -16 -24) (16 16 32)
equivelant to info_player_deathmatch
*/
void SP_info_player_start(gentity_t *ent) {
	ent->classname = "info_player_deathmatch";
	SP_info_player_deathmatch( ent );
}

/*QUAKED info_player_intermission (1 0 1) (-16 -16 -24) (16 16 32)
The intermission will be viewed from this point.  Target an info_notnull for the view direction.
*/
void SP_info_player_intermission( gentity_t *ent ) {

}



/*
=======================================================================

  SelectSpawnPoint

=======================================================================
*/

/*
================
SpotWouldTelefrag

================
*/
qboolean SpotWouldTelefrag( gentity_t *spot ) {
	int			i, num;
	int			touch[MAX_GENTITIES];
	gentity_t	*hit;
	vec3_t		mins, maxs;

	VectorAdd( spot->s.origin, playerMins, mins );
	VectorAdd( spot->s.origin, playerMaxs, maxs );
	num = trap_EntitiesInBox( mins, maxs, touch, MAX_GENTITIES );

	for (i=0 ; i<num ; i++) {
		hit = &g_entities[touch[i]];
		//if ( hit->client && hit->client->ps.stats[STAT_HEALTH] > 0 ) {
		if ( hit->client) {
			return qtrue;
		}

	}

	return qfalse;
}


/*
===========
SelectRandomFurthestSpawnPoint

Chooses a player start, deathmatch start, etc
============
*/
#define	MAX_SPAWN_POINTS 64
static gentity_t *SelectRandomFurthestSpawnPoint( const gentity_t *ent, vec3_t avoidPoint, vec3_t origin, vec3_t angles ) {
	gentity_t	*spot;
	vec3_t		delta;
	float		dist;
	float		list_dist[MAX_SPAWN_POINTS];
	gentity_t	*list_spot[MAX_SPAWN_POINTS];
	int			numSpots, i, j, n;
	int			selection;
	int			checkTelefrag;
	int			checkType;
	int			checkMask;
	qboolean	isBot;

	checkType = qtrue;
	checkTelefrag = qtrue;

	if ( ent )
		isBot = ((ent->r.svFlags & SVF_BOT) == SVF_BOT); 
	else
		isBot = qfalse;

	checkMask = 3;

__search:

	checkTelefrag = checkMask & 1;
	checkType = checkMask & 2;

	numSpots = 0;
	for ( n = 0 ; n < level.numSpawnSpots ; n++ ) {
		spot = level.spawnSpots[n];

		if ( spot->fteam != TEAM_FREE && level.numSpawnSpotsFFA > 0 )
			continue;

		if ( checkTelefrag && SpotWouldTelefrag( spot ) )
			continue;

		if ( checkType ) 
		{
			if ( (spot->flags & FL_NO_BOTS) && isBot )
				continue;
			if ( (spot->flags & FL_NO_HUMANS) && !isBot )
				continue;
		}

		VectorSubtract( spot->s.origin, avoidPoint, delta );
		dist = VectorLength( delta );

		for ( i = 0; i < numSpots; i++ )
		{
			if( dist > list_dist[i] )
			{
				if (numSpots >= MAX_SPAWN_POINTS)
					numSpots = MAX_SPAWN_POINTS - 1;

				for( j = numSpots; j > i; j-- )
				{
					list_dist[j] = list_dist[j-1];
					list_spot[j] = list_spot[j-1];
				}

				list_dist[i] = dist;
				list_spot[i] = spot;

				numSpots++;
				break;
			}
		}

		if(i >= numSpots && numSpots < MAX_SPAWN_POINTS)
		{
			list_dist[numSpots] = dist;
			list_spot[numSpots] = spot;
			numSpots++;
		}
	}

	if ( !numSpots ) {
		if ( checkMask <= 0 ) {
			G_Error( "Couldn't find a spawn point" );
			return NULL;
		}
		checkMask--;
		goto __search; // next attempt with different flags
	}

	// select a random spot from the spawn points furthest away
	selection = random() * (numSpots / 2);
	spot = list_spot[ selection ];

	VectorCopy( spot->s.angles, angles );
	VectorCopy( spot->s.origin, origin );
	origin[2] += 9.0f;

	return spot;
}


/*
===========
RWA_PickRankedSpawn

RWA: Quake Live spawn picker for non-round modes (FFA, duel, TDM, CTF...).
Each spot of the wanted class is scored by the distance, along the longest
axis, to the nearest live player; in team modes enemy players count
g_enemyTeamRespawnRatio (1.5) times as far. The pick is random among the
best ceil(spots * 0.5) (at least 3). classTeam: TEAM_FREE for deathmatch
spots, TEAM_RED/TEAM_BLUE for that team's spots. initial: 1 = team player
starts (initial), 0 = team respawn spots, -1 = either. Spots that would
telefrag are skipped. Returns NULL if no spot of the class is usable.
============
*/
#define RWA_MAX_RANKED_SPAWNS	26

gentity_t *RWA_PickRankedSpawn( const gentity_t *ent, team_t classTeam, int initial,
		team_t enemyTeam, vec3_t origin, vec3_t angles ) {
	gentity_t	*spot, *pick;
	gentity_t	*rankedSpot[ RWA_MAX_RANKED_SPAWNS ];
	float		rankedDist[ RWA_MAX_RANKED_SPAWNS ];
	float		best, score, d;
	int			ranked = 0, spots = 0, selection = 3, i, j, n;
	gclient_t	*cl;
	qboolean	isBot = ( ent && ( ent->r.svFlags & SVF_BOT ) ) ? qtrue : qfalse;

	for ( n = 0; n < level.numSpawnSpots; n++ ) {
		spot = level.spawnSpots[ n ];
		if ( !spot || spot->fteam != classTeam ) {
			continue;
		}
		if ( classTeam == TEAM_FREE && level.numSpawnSpotsFFA <= 0 ) {
			continue;
		}
		if ( classTeam != TEAM_FREE && initial >= 0 ) {
			if ( initial && spot->count != 0 ) {
				continue;
			}
			if ( !initial && spot->count == 0 ) {
				continue;
			}
		}
		if ( ( spot->flags & FL_NO_BOTS ) && isBot ) {
			continue;
		}
		if ( ( spot->flags & FL_NO_HUMANS ) && !isBot ) {
			continue;
		}
		if ( SpotWouldTelefrag( spot ) ) {
			continue;
		}
		spots++;
		selection = ( spots + 1 ) / 2;	// ceil( spots * 0.5 )
		if ( selection > RWA_MAX_RANKED_SPAWNS ) {
			selection = RWA_MAX_RANKED_SPAWNS;
		} else if ( selection < 3 ) {
			selection = 3;
		}

		best = -1.0f;
		for ( i = 0; i < level.maxclients; i++ ) {
			float	w = 1.0f;
			cl = &level.clients[ i ];
			if ( !g_entities[ i ].inuse || cl->pers.connected != CON_CONNECTED
				|| cl->sess.sessionTeam == TEAM_SPECTATOR || cl->ps.stats[ STAT_HEALTH ] <= 0 ) {
				continue;
			}
			if ( ent && cl == ent->client ) {
				continue;
			}
			if ( enemyTeam != TEAM_FREE && cl->sess.sessionTeam == enemyTeam ) {
				w = 1.5f;
			}
			score = 0.0f;
			for ( j = 0; j < 3; j++ ) {
				d = (float)fabs( spot->s.origin[ j ] - cl->ps.origin[ j ] );
				if ( d > score ) {
					score = d;
				}
			}
			score *= w;
			if ( best < 0.0f || score < best ) {
				best = score;
			}
		}
		if ( best < 0.0f ) {
			best = 0.0f;	// nobody alive to avoid
		}

		// insert, furthest first
		for ( j = ranked < RWA_MAX_RANKED_SPAWNS ? ranked : RWA_MAX_RANKED_SPAWNS - 1; j > 0; j-- ) {
			if ( rankedDist[ j - 1 ] >= best ) {
				break;
			}
			if ( j < RWA_MAX_RANKED_SPAWNS ) {
				rankedDist[ j ] = rankedDist[ j - 1 ];
				rankedSpot[ j ] = rankedSpot[ j - 1 ];
			}
		}
		if ( j < RWA_MAX_RANKED_SPAWNS ) {
			rankedDist[ j ] = best;
			rankedSpot[ j ] = spot;
		}
		if ( ranked < RWA_MAX_RANKED_SPAWNS ) {
			ranked++;
		}
	}

	if ( !spots ) {
		return NULL;
	}
	if ( selection > ranked ) {
		selection = ranked;
	}
	if ( selection < 1 ) {
		selection = 1;
	}
	pick = rankedSpot[ (int)( random() * selection ) % selection ];
	VectorCopy( pick->s.angles, angles );
	VectorCopy( pick->s.origin, origin );
	origin[ 2 ] += 9.0f;
	return pick;
}

/*
===========
SelectSpawnPoint

Chooses a player start, deathmatch start, etc
============
*/
gentity_t *SelectSpawnPoint( gentity_t *ent, vec3_t avoidPoint, vec3_t origin, vec3_t angles ) {
	gentity_t	*spot;

	// RWA: non-round modes use the QL ranked picker
	if ( ent && ent->client && !G_Mode()->roundBased ) {
		spot = RWA_PickRankedSpawn( ent, TEAM_FREE, -1, TEAM_FREE, origin, angles );
		if ( spot ) {
			return spot;
		}
	}
	return SelectRandomFurthestSpawnPoint( ent, avoidPoint, origin, angles );
}


/*
===========
SelectInitialSpawnPoint

Try to find a spawn point marked 'initial', otherwise
use normal spawn selection.
============
*/
gentity_t *SelectInitialSpawnPoint( gentity_t *ent, vec3_t origin, vec3_t angles ) {
	gentity_t	*spot;
	int n;

	spot = NULL;

	for ( n = 0; n < level.numSpawnSpotsFFA; n++ ) {
		spot = level.spawnSpots[ n ];
		if ( spot->fteam != TEAM_FREE )
			continue;
		if ( spot->spawnflags & 1 )
			break;
		else
			spot = NULL;
	}

	if ( !spot || SpotWouldTelefrag( spot ) ) {
		return SelectSpawnPoint( ent, vec3_origin, origin, angles );
	}

	VectorCopy( spot->s.angles, angles );
	VectorCopy( spot->s.origin, origin );
	origin[2] += 9.0f;

	return spot;
}


/*
===========
SelectSpectatorSpawnPoint

============
*/
gentity_t *SelectSpectatorSpawnPoint( vec3_t origin, vec3_t angles ) {
	FindIntermissionPoint();

	VectorCopy( level.intermission_origin, origin );
	VectorCopy( level.intermission_angle, angles );

	return level.spawnSpots[ SPAWN_SPOT_INTERMISSION ]; // was NULL
}


/*
=======================================================================

BODYQUE

=======================================================================
*/

/*
===============
InitBodyQue
===============
*/
void InitBodyQue (void) {
	int		i;
	gentity_t	*ent;

	level.bodyQueIndex = 0;
	for (i=0; i<BODY_QUEUE_SIZE ; i++) {
		ent = G_Spawn();
		ent->classname = "bodyque";
		ent->neverFree = qtrue;
		level.bodyQue[i] = ent;
	}
}

/*
=============
BodySink

After sitting around for five seconds, fall into the ground and dissapear
=============
*/
void BodySink( gentity_t *ent ) {
	if ( level.time - ent->timestamp > 6500 ) {
		// the body ques are never actually freed, they are just unlinked
		trap_UnlinkEntity( ent );
		ent->physicsObject = qfalse;
		return;	
	}
	ent->nextthink = level.time + FRAMETIME;
	ent->s.pos.trBase[2] -= 1;
}


/*
=============
CopyToBodyQue

A player is respawning, so make an entity that looks
just like the existing corpse to leave behind.
=============
*/
void CopyToBodyQue( gentity_t *ent ) {
#ifdef MISSIONPACK
	gentity_t	*e;
	int i;
#endif
	gentity_t		*body;
	int			contents;

	trap_UnlinkEntity (ent);

	// if client is in a nodrop area, don't leave the body
	contents = trap_PointContents( ent->s.origin, -1 );
	if ( contents & CONTENTS_NODROP ) {
		return;
	}

	// grab a body que and cycle to the next one
	body = level.bodyQue[ level.bodyQueIndex ];
	level.bodyQueIndex = (level.bodyQueIndex + 1) % BODY_QUEUE_SIZE;

	trap_UnlinkEntity (body);

	body->s = ent->s;
	body->s.eFlags = EF_DEAD;		// clear EF_TALK, etc
#ifdef MISSIONPACK
	if ( ent->s.eFlags & EF_KAMIKAZE ) {
		body->s.eFlags |= EF_KAMIKAZE;

		// check if there is a kamikaze timer around for this owner
		for (i = 0; i < level.num_entities; i++) {
			e = &g_entities[i];
			if (!e->inuse)
				continue;
			if (e->activator != ent)
				continue;
			if (strcmp(e->classname, "kamikaze timer"))
				continue;
			e->activator = body;
			break;
		}
	}
#endif
	body->s.powerups = 0;	// clear powerups
	body->s.loopSound = 0;	// clear lava burning
	body->s.number = body - g_entities;
	body->timestamp = level.time;
	body->physicsObject = qtrue;
	body->physicsBounce = 0;		// don't bounce
	if ( body->s.groundEntityNum == ENTITYNUM_NONE ) {
		body->s.pos.trType = TR_GRAVITY;
		body->s.pos.trTime = level.time;
		VectorCopy( ent->client->ps.velocity, body->s.pos.trDelta );
	} else {
		body->s.pos.trType = TR_STATIONARY;
	}
	body->s.event = 0;

	// change the animation to the last-frame only, so the sequence
	// doesn't repeat anew for the body
	switch ( body->s.legsAnim & ~ANIM_TOGGLEBIT ) {
	case BOTH_DEATH1:
	case BOTH_DEAD1:
		body->s.torsoAnim = body->s.legsAnim = BOTH_DEAD1;
		break;
	case BOTH_DEATH2:
	case BOTH_DEAD2:
		body->s.torsoAnim = body->s.legsAnim = BOTH_DEAD2;
		break;
	case BOTH_DEATH3:
	case BOTH_DEAD3:
	default:
		body->s.torsoAnim = body->s.legsAnim = BOTH_DEAD3;
		break;
	}

	body->r.svFlags = ent->r.svFlags;
	VectorCopy (ent->r.mins, body->r.mins);
	VectorCopy (ent->r.maxs, body->r.maxs);
	VectorCopy (ent->r.absmin, body->r.absmin);
	VectorCopy (ent->r.absmax, body->r.absmax);

	body->clipmask = CONTENTS_SOLID | CONTENTS_PLAYERCLIP;
	body->r.contents = CONTENTS_CORPSE;
	body->r.ownerNum = ent->s.number;

	body->nextthink = level.time + 5000;
	body->think = BodySink;

	body->die = body_die;

	// don't take more damage if already gibbed
	if ( ent->health <= GIB_HEALTH ) {
		body->takedamage = qfalse;
	} else {
		body->takedamage = qtrue;
	}

	VectorCopy ( body->s.pos.trBase, body->r.currentOrigin );
	trap_LinkEntity( body );
}


//======================================================================

/*
==================
SetClientViewAngle
==================
*/
void SetClientViewAngle( gentity_t *ent, vec3_t angle ) {
	int	i, cmdAngle;
	gclient_t	*client;

	client = ent->client;

	// set the delta angle
	for (i = 0 ; i < 3 ; i++) {
		cmdAngle = ANGLE2SHORT(angle[i]);
		client->ps.delta_angles[i] = cmdAngle - client->pers.cmd.angles[i];
	}
	VectorCopy( angle, ent->s.angles );
	VectorCopy( ent->s.angles, client->ps.viewangles );
}


/*
================
respawn
================
*/
void respawn( gentity_t *ent ) {
	gentity_t	*tent;

	if ( ent->health <= 0 )
		CopyToBodyQue( ent );

	ClientSpawn( ent );

	// bots doesn't need to see any effects
	if ( level.intermissiontime && ent->r.svFlags & SVF_BOT )
		return;

	// add a teleportation effect
	tent = G_TempEntity( ent->client->ps.origin, EV_PLAYER_TELEPORT_IN );
	tent->s.clientNum = ent->s.clientNum;

	// optimize bandwidth
	if ( level.intermissiontime ) {
		tent->r.svFlags = SVF_SINGLECLIENT;
		tent->r.singleClient = ent->s.clientNum;
	}
}


/*
================
TeamCount

Returns number of players on a team
================
*/
int TeamCount( int ignoreClientNum, team_t team ) {
	int		i;
	int		count = 0;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( i == ignoreClientNum ) {
			continue;
		}
		if ( level.clients[i].pers.connected == CON_DISCONNECTED ) {
			continue;
		}
		if ( level.clients[i].sess.sessionTeam == team ) {
			count++;
		}
	}

	return count;
}


/*
================
TeamConnectedCount

Returns number of active players on a team
================
*/
int TeamConnectedCount( int ignoreClientNum, team_t team ) {
	int		i;
	int		count = 0;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( i == ignoreClientNum ) {
			continue;
		}
		if ( level.clients[i].pers.connected != CON_CONNECTED ) {
			continue;
		}
		if ( level.clients[i].sess.sessionTeam == team ) {
			count++;
		}
	}

	return count;
}


/*
================
TeamLeader

Returns the client number of the team leader
================
*/
int TeamLeader( team_t team ) {
	int		i;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].pers.connected == CON_DISCONNECTED ) {
			continue;
		}
		if ( level.clients[i].sess.sessionTeam == team ) {
			if ( level.clients[i].sess.teamLeader )
				return i;
		}
	}

	return -1;
}


/*
================
PickTeam
================
*/
team_t PickTeam( int ignoreClientNum ) {
	int		counts[TEAM_NUM_TEAMS];

	// RWA: Infected mid-round joiners start as Infected (TEAM_RED)
	if ( G_Mode()->infected && !level.warmupTime && level.roundState == ROUND_ACTIVE ) {
		return TEAM_RED;
	}

	counts[TEAM_BLUE] = TeamCount( ignoreClientNum, TEAM_BLUE );
	counts[TEAM_RED] = TeamCount( ignoreClientNum, TEAM_RED );

	if ( counts[TEAM_BLUE] > counts[TEAM_RED] ) {
		return TEAM_RED;
	}
	if ( counts[TEAM_RED] > counts[TEAM_BLUE] ) {
		return TEAM_BLUE;
	}
	// equal team count, so join the team with the lowest score
	if ( level.teamScores[TEAM_BLUE] > level.teamScores[TEAM_RED] ) {
		return TEAM_RED;
	}
	return TEAM_BLUE;
}


/*
================
RWA_TeamHumanCount

RWA: TeamCount for humans only (bots are not counted).
================
*/
int RWA_TeamHumanCount( int ignoreClientNum, team_t team ) {	// RWA
	int		i;
	int		count = 0;

	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( i == ignoreClientNum ) {
			continue;
		}
		if ( level.clients[i].pers.connected == CON_DISCONNECTED ) {
			continue;
		}
		if ( g_entities[i].r.svFlags & SVF_BOT ) {
			continue;
		}
		if ( level.clients[i].sess.sessionTeam == team ) {
			count++;
		}
	}

	return count;
}


/*
================
RWA_PickTeam

RWA: QL style auto-join. A human goes to the team with fewer humans, because
a bot on the other team is removed to make room (bot_minplayers keeps the
teams even). Equal human counts, and bots, use stock PickTeam.
================
*/
team_t RWA_PickTeam( int ignoreClientNum, qboolean isBot ) {	// RWA
	int		humanRed, humanBlue;

	if ( isBot ) {
		return PickTeam( ignoreClientNum );
	}
	humanRed = RWA_TeamHumanCount( ignoreClientNum, TEAM_RED );
	humanBlue = RWA_TeamHumanCount( ignoreClientNum, TEAM_BLUE );
	if ( humanBlue > humanRed ) {
		return TEAM_RED;
	}
	if ( humanRed > humanBlue ) {
		return TEAM_BLUE;
	}
	return PickTeam( ignoreClientNum );
}


/*
===========
ClientUserInfoChanged

Called from ClientConnect when the player first connects and
directly by the server system when the player updates a userinfo variable.

The game can override any of the settings and call trap_SetUserinfo
if desired.

returns qfalse in case of invalid userinfo
============
*/
qboolean ClientUserinfoChanged( int clientNum ) {
	gentity_t *ent;
	int		teamTask, teamLeader;
	char	*s;
	char	model[MAX_QPATH];
	char	headModel[MAX_QPATH];
	char	oldname[MAX_NETNAME];
	gclient_t	*client;
	char	c1[8];
	char	c2[8];
	char	userinfo[MAX_INFO_STRING];
	char	shortName[BG_SHORTNAME_SIZE];	// RWA: TODO 30
	char	clan[BG_SHORTNAME_SIZE];	// RWA: /clan tag

	ent = g_entities + clientNum;
	client = ent->client;

	trap_GetUserinfo( clientNum, userinfo, sizeof( userinfo ) );

	// check for malformed or illegal info strings
	if ( !Info_Validate( userinfo ) ) {
		Q_strcpy( ban_reason, "bad userinfo" );
		if ( client && client->pers.connected != CON_DISCONNECTED )
			trap_DropClient( clientNum, ban_reason );
		return qfalse;
	}

	if ( client->pers.connected == CON_DISCONNECTED ) {
		// we just checked if connecting player can join server
		// so quit now as some important data like player team is still not set
		return qtrue;
	}

	// check for local client
	s = Info_ValueForKey( userinfo, "ip" );
	if ( !strcmp( s, "localhost" ) ) {
		client->pers.localClient = qtrue;
	} else {
		client->pers.localClient = qfalse;
	}

	// check the item prediction
	s = Info_ValueForKey( userinfo, "cg_predictItems" );
	if ( !atoi( s ) ) {
		client->pers.predictItemPickup = qfalse;
	} else {
		client->pers.predictItemPickup = qtrue;
	}

	// RWA: cg_autoHop userinfo (default 1); only "0" turns hold-to-hop off
	s = Info_ValueForKey( userinfo, "cg_autoHop" );
	client->pers.autoHop = ( s[0] && atoi( s ) == 0 ) ? qfalse : qtrue;

	// set name
	Q_strncpyz( oldname, client->pers.netname, sizeof( oldname ) );
	s = Info_ValueForKey( userinfo, "name" );
	BG_CleanName( s, client->pers.netname, sizeof( client->pers.netname ), "UnnamedPlayer" );

	if ( client->sess.sessionTeam == TEAM_SPECTATOR ) {
		if ( client->sess.spectatorState == SPECTATOR_SCOREBOARD ) {
			Q_strncpyz( client->pers.netname, "scoreboard", sizeof(client->pers.netname) );
		}
	}

	if ( client->pers.connected == CON_CONNECTED ) {
		if ( strcmp( oldname, client->pers.netname ) ) {
			G_BroadcastServerCommand( -1, va("print \"%s" S_COLOR_WHITE " renamed to %s\n\"", oldname, client->pers.netname) );
		}
	}

	// RWA: handicap is always 100; the userinfo value is ignored.
	// Keep the mode's max health, as QL does, when userinfo changes.
	client->pers.maxHealth = HEALTH_SOFT_LIMIT;
	if ( G_Mode()->infected && client->ps.stats[STAT_MAX_HEALTH] > 0
		&& ( client->sess.sessionTeam == TEAM_RED || client->sess.sessionTeam == TEAM_BLUE ) ) {
		client->pers.maxHealth = G_Mode()->startHealth;
		if ( client->sess.sessionTeam == TEAM_RED ) {
			client->pers.maxHealth += 50;
		}
	} else if ( G_Mode()->roundBased && !G_Mode()->infected && G_Mode()->startHealth > 0 ) {
		client->pers.maxHealth = G_Mode()->startHealth;
	}
#ifdef MISSIONPACK
	if (client->ps.powerups[PW_GUARD]) {
		client->pers.maxHealth = HEALTH_SOFT_LIMIT*2;
	}
#endif
	client->ps.stats[STAT_MAX_HEALTH] = client->pers.maxHealth;

#ifdef MISSIONPACK
	if (g_gametype.integer >= GT_TEAM) {
		client->pers.teamInfo = qtrue;
	} else {
		s = Info_ValueForKey( userinfo, "teamoverlay" );
		if ( ! *s || atoi( s ) != 0 ) {
			client->pers.teamInfo = qtrue;
		} else {
			client->pers.teamInfo = qfalse;
		}
	}
#else
	// teamInfo
	s = Info_ValueForKey( userinfo, "teamoverlay" );
	if ( ! *s || atoi( s ) != 0 ) {
		client->pers.teamInfo = qtrue;
	} else {
		client->pers.teamInfo = qfalse;
	}
#endif

	// set model
	Q_strncpyz( model, Info_ValueForKey( userinfo, "model" ), sizeof( model ) );
	Q_strncpyz( headModel, Info_ValueForKey( userinfo, "headmodel" ), sizeof( headModel ) );
	// RWA: split models are not allowed; publish the body model as the head.
	// The saved headmodel cvar is left alone and ignored.
	Q_strncpyz( headModel, model, sizeof( headModel ) );

	// team task (0 = none, 1 = offence, 2 = defence)
	teamTask = atoi(Info_ValueForKey(userinfo, "teamtask"));
	// team Leader (1 = leader, 0 is normal player)
	teamLeader = client->sess.teamLeader;

	// RWA: short name (TODO 30): the shortName userinfo, or made from the name (bots too)
	BG_ShortName( Info_ValueForKey( userinfo, "shortName" ), client->pers.netname, shortName, sizeof( shortName ) );
	// RWA: clan tag (/clan), up to 5 letters, digits or symbols, shown on the scoreboard only
	BG_ClanTag( Info_ValueForKey( userinfo, "clan" ), clan, sizeof( clan ) );

	// colors
	Q_strncpyz( c1, Info_ValueForKey( userinfo, "color1" ), sizeof( c1 ) );
	Q_strncpyz( c2, Info_ValueForKey( userinfo, "color2" ), sizeof( c2 ) );

	// send over a subset of the userinfo keys so other clients can
	// print scoreboards, display models, and play custom sounds
	if ( ent->r.svFlags & SVF_BOT ) {
		s = va("n\\%s\\t\\%i\\model\\%s\\hmodel\\%s\\c1\\%s\\c2\\%s\\hc\\%i\\w\\%i\\l\\%i\\skill\\%s\\tt\\%d\\tl\\%d\\sn\\%s\\cn\\%s",	// RWA: + sn, cn
			client->pers.netname, client->sess.sessionTeam, model, headModel, c1, c2,
			client->pers.maxHealth, client->sess.wins, client->sess.losses,
			Info_ValueForKey( userinfo, "skill" ), teamTask, teamLeader, shortName, clan );
	} else {
		s = va("n\\%s\\t\\%i\\model\\%s\\hmodel\\%s\\c1\\%s\\c2\\%s\\hc\\%i\\w\\%i\\l\\%i\\tt\\%d\\tl\\%d\\sn\\%s\\cn\\%s",	// RWA: + sn, cn
			client->pers.netname, client->sess.sessionTeam, model, headModel, c1, c2, 
			client->pers.maxHealth, client->sess.wins, client->sess.losses, teamTask, teamLeader, shortName, clan );
	}

	trap_SetConfigstring( CS_PLAYERS+clientNum, s );

	// this is not the userinfo, more like the configstring actually
	G_LogPrintf( "ClientUserinfoChanged: %i %s\n", clientNum, s );

	return qtrue;
}


/*
===========
ClientConnect

Called when a player begins connecting to the server.
Called again for every map change or tournement restart.

The session information will be valid after exit.

Return NULL if the client should be allowed, otherwise return
a string with the reason for denial.

Otherwise, the client will be sent the current gamestate
and will eventually get to ClientBegin.

firstTime will be qtrue the very first time a client connects
to the server machine, but qfalse on map changes and tournement
restarts.
============
*/
const char *ClientConnect( int clientNum, qboolean firstTime, qboolean isBot ) {
	char		*value;
//	char		*areabits;
	gclient_t	*client;
	char		userinfo[MAX_INFO_STRING];
	gentity_t	*ent;
	qboolean	isAdmin;

	if ( clientNum >= level.maxclients ) {
		return "Bad connection slot.";
	}

	ent = &g_entities[ clientNum ];
	ent->client = level.clients + clientNum;

	if ( firstTime ) {
		// cleanup previous data manually
		// because client may silently (re)connect without ClientDisconnect in case of crash for example
		if ( level.clients[ clientNum ].pers.connected != CON_DISCONNECTED )
			ClientDisconnect( clientNum );

		// remove old entity from the world
		trap_UnlinkEntity( ent );
		ent->r.contents = 0;
		ent->s.eType = ET_INVISIBLE;
		ent->s.eFlags = 0;
		ent->s.modelindex = 0;
		ent->s.clientNum = clientNum;
		ent->s.number = clientNum;
		ent->takedamage = qfalse;
	}

	ent->r.svFlags &= ~SVF_BOT;
	ent->inuse = qfalse;

	trap_GetUserinfo( clientNum, userinfo, sizeof( userinfo ) );

 	// IP filtering
 	// https://zerowing.idsoftware.com/bugzilla/show_bug.cgi?id=500
 	// recommanding PB based IP / GUID banning, the builtin system is pretty limited
 	// check to see if they are on the banned IP list
	value = Info_ValueForKey( userinfo, "ip" );

	if ( !strcmp( value, "localhost" ) && !isBot )
		isAdmin = qtrue;
	else
		isAdmin = qfalse;

	if ( !isAdmin && G_FilterPacket( value ) ) {
		return "You are banned from this server.";
	}

	// we don't check password for bots and local client
	// NOTE: local client <-> "ip" "localhost"
	// this means this client is not running in our current process
	if ( !isBot && !isAdmin ) {
		// check for a password
		if ( g_password.string[0] && Q_stricmp( g_password.string, "none" ) ) {
			value = Info_ValueForKey( userinfo, "password" );
			if ( strcmp( g_password.string, value ) )
				return "Invalid password";
		}
	}

	// they can connect
	ent->client = level.clients + clientNum;
	client = ent->client;

//	areabits = client->areabits;
	memset( client, 0, sizeof( *client ) );

	client->ps.clientNum = clientNum;

	if ( !ClientUserinfoChanged( clientNum ) ) {
		return ban_reason;
	}

	// read or initialize the session data
	if ( firstTime || level.newSession ) {
		value = Info_ValueForKey( userinfo, "team" );
		G_InitSessionData( client, value, isBot );
		G_WriteClientSessionData( client );
	}

	G_ReadClientSessionData( client );

	if( isBot ) {
		if( !G_BotConnect( clientNum, !firstTime ) ) {
			return "BotConnectfailed";
		}
		ent->r.svFlags |= SVF_BOT;
		client->sess.spectatorClient = clientNum;
	}
	ent->inuse = qtrue;

	// get and distribute relevant paramters
	G_LogPrintf( "ClientConnect: %i\n", clientNum );

	client->pers.connected = CON_CONNECTING;

	ClientUserinfoChanged( clientNum );

	// don't do the "xxx connected" messages if they were caried over from previous level
	if ( firstTime ) {
		G_BroadcastServerCommand( -1, va( "print \"%s" S_COLOR_WHITE " connected\n\"", client->pers.netname ) );

		// mute all prints until completely in game
		client->pers.inGame = qfalse;
	} else {
		client->pers.inGame = qtrue; // FIXME: read from session data?
	}

	// count current clients and rank for scoreboard
	CalculateRanks();

	// for statistics
//	client->areabits = areabits;
//	if ( !client->areabits )
//		client->areabits = G_Alloc( (trap_AAS_PointReachabilityAreaIndex( NULL ) + 7) / 8 );

	return NULL;
}


/*
===========
ClientBegin

called when a client has finished connecting, and is ready
to be placed into the level.  This will happen every level load,
and on transition between teams, but doesn't happen on respawns
============
*/
void ClientBegin( int clientNum ) {
	gentity_t	*ent;
	gclient_t	*client;
	gentity_t	*tent;
	int			flags;
	int			spawns;
	int			deaths;			// RWA: deaths survive a team change
	qboolean	keepStats;		// RWA: see below

	ent = g_entities + clientNum;

	client = level.clients + clientNum;

	if ( ent->r.linked ) {
		trap_UnlinkEntity( ent );
	}

	G_InitGentity( ent );
	ent->touch = 0;
	ent->pain = 0;
	ent->client = client;

	if ( client->pers.connected == CON_DISCONNECTED )
		return;

	client->pers.connected = CON_CONNECTED;
	client->pers.enterTime = level.time;
	client->rwaSpawnRetryTime = 0;	// RWA: a team change starts a fresh spawn
	client->rwaRoundStartSpawn = qfalse;	// RWA
	client->rwaSpawnRetries = 0;	// RWA
	client->pers.teamState.state = TEAM_BEGIN;
	spawns = client->ps.persistant[PERS_SPAWN_COUNT];
	// RWA: a player who is already in the game and goes through ClientBegin
	// again (team change, spectator <-> player) keeps kills, deaths, damage,
	// accuracy and the per-weapon counters for the rest of the map; only the
	// score and the other ps.persistant counters start over, as in stock. A
	// new map or map_restart reconnects every client (ClientConnect clears
	// the whole gclient_t first), and G_WarmupEnd clears the stats at the
	// start of the match, so those still start from zero.
	keepStats = client->pers.inGame;
	deaths = client->ps.persistant[PERS_KILLED];

	// save eflags around this, because changing teams will
	// cause this to happen with a valid entity, and we
	// want to make sure the teleport bit is set right
	// so the viewpoint doesn't interpolate through the
	// world to the new position
	flags = client->ps.eFlags;
	memset( &client->ps, 0, sizeof( client->ps ) );
	client->ps.stats[STAT_JUMPTIME] = 32767;	// RWA: no recent jump (QL chained jumps)
	client->ps.eFlags = flags;
	client->ps.persistant[PERS_SPAWN_COUNT] = spawns;
	if ( keepStats ) {
		client->ps.persistant[PERS_KILLED] = deaths;	// RWA: deaths carry over (rwaStats is left alone)
	} else {
		memset( &client->rwaStats, 0, sizeof( client->rwaStats ) );	// RWA: first join of this map
		G_AwardsReset( client );	// RWA: award state starts over with the stats
	}

	/* RWA-GT: FFA leftover TEAM_FREE is invalid once the map is a team mode */
	if ( g_gametype.integer >= GT_TEAM
		&& client->sess.sessionTeam == TEAM_FREE ) {
		client->sess.sessionTeam = PickTeam( clientNum );
	}
	if ( g_gametype.integer < GT_TEAM
		&& ( client->sess.sessionTeam == TEAM_RED
		  || client->sess.sessionTeam == TEAM_BLUE ) ) {
		client->sess.sessionTeam = TEAM_FREE;
	}

	// locate ent at a spawn point
	ClientSpawn( ent );

	if ( !client->pers.inGame ) {
		BroadcastTeamChange( client, -1 );
		if ( client->sess.sessionTeam == TEAM_RED || client->sess.sessionTeam == TEAM_BLUE )
			CheckTeamLeader( client->sess.sessionTeam );
	}

	if ( client->sess.sessionTeam != TEAM_SPECTATOR ) {
		// send event
		tent = G_TempEntity( client->ps.origin, EV_PLAYER_TELEPORT_IN );
		tent->s.clientNum = ent->s.clientNum;

		client->sess.spectatorTime = 0;

		if ( g_gametype.integer != GT_TOURNAMENT && !client->pers.inGame ) {
			G_BroadcastServerCommand( -1, va("print \"%s" S_COLOR_WHITE " entered the game\n\"", client->pers.netname) );
		}
	}
	
	client->pers.inGame = qtrue;

	G_LogPrintf( "ClientBegin: %i\n", clientNum );

	// count current clients and rank for scoreboard
	CalculateRanks();
}

void ClientBackupStats(gentity_t *ent, int *weapon, qboolean *god, int *persistantPW, int *portalID, int stats[MAX_STATS], int ammo[MAX_WEAPONS], int powerups[MAX_POWERUPS]) {
	int i = 0;
	*weapon = ent->client->ps.weapon;
	*god = (ent->flags & FL_GODMODE) ? qtrue : qfalse;
#ifdef MISSIONPACK
	*persistantPW = ent->client->persistantPowerup ? ent->client->persistantPowerup->s.number : 0;
	*portalID = ent->client->portalID;
#endif
	for( i = 0; i < MAX_STATS; i++ ) {
		if ( i == STAT_HEALTH || i == STAT_MAX_HEALTH )
			stats[i] = 0;
		else
			stats[i] = ent->client->ps.stats[i];
	}
	for( i = 0; i < MAX_WEAPONS; i++ ) {
		ammo[i] = ent->client->ps.ammo[i];
	}
	for( i = 0; i < MAX_POWERUPS; i++ ) {
		powerups[i] = ent->client->ps.powerups[i];
	}
}

void ClientRestoreStats(gentity_t *ent, int *weapon, qboolean *god, int *persistantPW, int *portalID, int stats[MAX_STATS], int ammo[MAX_WEAPONS], int powerups[MAX_POWERUPS]) {
	int i = 0;
	ent->client->ps.weapon = *weapon;
	if( *god ) {
		ent->flags |= FL_GODMODE;
	}
#ifdef MISSIONPACK
	ent->client->persistantPowerup = *persistantPW ? &g_entities[*persistantPW] : NULL;
	ent->client->portalID = *portalID;
#endif
	for( i = 0; i < MAX_STATS; i++ ) {
		if ( i == STAT_HEALTH || i == STAT_MAX_HEALTH )
			continue;
		ent->client->ps.stats[i] = stats[i];
	}
	for( i = 0; i < MAX_WEAPONS; i++ ) {
		ent->client->ps.ammo[i] = ammo[i];
	}
	for( i = 0; i < MAX_POWERUPS; i++ ) {
		ent->client->ps.powerups[i] = powerups[i];
	}

#ifdef MISSIONPACK
	if ( ent->client->ps.powerups[PW_GUARD] ) {
		ent->client->ps.stats[STAT_MAX_HEALTH] = 2*ent->client->pers.maxHealth;
		ent->health = ent->client->ps.stats[STAT_HEALTH] = ent->client->ps.stats[STAT_MAX_HEALTH];
		ent->client->ps.stats[STAT_ARMOR] = ent->client->ps.stats[STAT_MAX_HEALTH];
	}

	if ( ent->client->ps.stats[STAT_HOLDABLE_ITEM] == HI_KAMIKAZE ) {
		ent->client->ps.eFlags |= EF_KAMIKAZE;
	}
#endif

	if ( ent->client->ps.ammo[WP_MACHINEGUN] < 100 ) {
		ent->client->ps.ammo[WP_MACHINEGUN] = 100;
	}

	BG_PlayerStateToEntityState( &ent->client->ps, &ent->s, qtrue );
}

/*
===========
ClientSpawn

Called every time a client is placed fresh in the world:
after the first ClientBegin, and after each respawn
Initializes all non-persistant parts of playerState
============
*/
/*
================
RWA_DropSpawnToGround

RWA: spawn hop fix. The spawn point selection puts the player 9 units above
the spawn spot, so the player drops onto the floor. That landing can trigger
the overbounce (the ground clip leaves a small upward velocity that is then
rescaled to the full fall speed), and with pmove_float the bounce repeats
while the player stands still, until they move. Trace down from the spawn
origin and put the player on the floor, so they are grounded from the first
frame and never land. Spawns in water and spawns with no floor close below
(for example over a drop) are left as they were.
================
*/
#define RWA_SPAWN_GROUND_DIST	32.0f	// RWA: the usual spawn lift is 9 units

static void RWA_DropSpawnToGround( gentity_t *ent, vec3_t spawn_origin ) {	// RWA
	trace_t	tr;
	vec3_t	end;

	if ( trap_PointContents( spawn_origin, ent->s.number ) & MASK_WATER ) {
		return;
	}

	VectorCopy( spawn_origin, end );
	end[2] -= RWA_SPAWN_GROUND_DIST;

	trap_Trace( &tr, spawn_origin, playerMins, playerMaxs, end, ent->s.number, MASK_PLAYERSOLID );
	if ( tr.startsolid || tr.allsolid || tr.fraction == 1.0f ) {
		return;
	}
	if ( tr.plane.normal[2] < 0.7f ) {	// RWA: MIN_WALK_NORMAL; steep surfaces are not ground
		return;
	}

	VectorCopy( tr.endpos, spawn_origin );
	ent->client->ps.groundEntityNum = tr.entityNum;
	ent->s.groundEntityNum = tr.entityNum;
}


/*
================
RWA_SpawnSpotNearPlayer

RWA: round modes. True when a live player (not ent itself, not a
spectator, not eliminated, not waiting for a spawn spot) is within
RWA_SPAWN_MIN_DISTANCE of the spot, measured on the longest axis as
Quake Live does (g_spawnMinDistance, default 64).
================
*/
#define RWA_SPAWN_MIN_DISTANCE	64		// RWA: QL g_spawnMinDistance default
#define RWA_SPAWN_RETRY_MS		600		// RWA: QL deferred spawn retry delay
#define RWA_MAX_SPAWN_RETRIES	4		// RWA: QL g_maxDeferredSpawns default

static qboolean RWA_SpawnSpotNearPlayer( const gentity_t *spot, const gentity_t *ent ) {	// RWA
	int			i, j;
	gclient_t	*cl;
	float		d, best;

	for ( i = 0; i < level.maxclients; i++ ) {
		cl = &level.clients[ i ];
		if ( &g_entities[ i ] == ent || !g_entities[ i ].inuse ) {
			continue;
		}
		if ( cl->pers.connected != CON_CONNECTED || cl->sess.sessionTeam == TEAM_SPECTATOR ) {
			continue;
		}
		if ( cl->rwaEliminated || cl->rwaSpawnRetryTime ) {
			continue;
		}
		if ( cl->ps.stats[ STAT_HEALTH ] <= 0 || g_entities[ i ].health <= 0 ) {
			continue;
		}
		best = 0.0f;
		for ( j = 0; j < 3; j++ ) {
			d = (float)fabs( spot->s.origin[ j ] - cl->ps.origin[ j ] );
			if ( d > best ) {
				best = d;
			}
		}
		if ( best < RWA_SPAWN_MIN_DISTANCE ) {
			return qtrue;
		}
	}
	return qfalse;
}


/*
================
RWA_UseTeamSpawns

RWA: a red or blue player in a team mode (GT_TEAM: TDM, instagib TDM, 2v2,
Clan Arena, ReQoning Arena, Infected and the Freeze modes) uses that team's
spawn spots first. CTF modes are handled by SelectCTFSpawnPoint. FFA, duel
and Tourney Arena players are not on red or blue.
================
*/
static qboolean RWA_UseTeamSpawns( const gentity_t *ent ) {	// RWA
	if ( !ent || !ent->client || g_gametype.integer != GT_TEAM ) {	// RWA
		return qfalse;	// RWA
	}	// RWA
	return ( ent->client->sess.sessionTeam == TEAM_RED || ent->client->sess.sessionTeam == TEAM_BLUE ) ? qtrue : qfalse;	// RWA
}	// RWA

/*
================
RWA_TeamSpawnSpotAvailable

RWA: a spot of ent's own team that this player may use, that would not
telefrag, and that is not within RWA_SPAWN_MIN_DISTANCE of a live player.
================
*/
static qboolean RWA_TeamSpawnSpotAvailable( const gentity_t *spot, const gentity_t *ent ) {	// RWA
	if ( !spot || spot->fteam != ent->client->sess.sessionTeam ) {	// RWA
		return qfalse;	// RWA
	}	// RWA
	if ( ( spot->flags & FL_NO_BOTS ) && ( ent->r.svFlags & SVF_BOT ) ) {	// RWA
		return qfalse;	// RWA
	}	// RWA
	if ( ( spot->flags & FL_NO_HUMANS ) && !( ent->r.svFlags & SVF_BOT ) ) {	// RWA
		return qfalse;	// RWA
	}	// RWA
	if ( SpotWouldTelefrag( (gentity_t *)spot ) || RWA_SpawnSpotNearPlayer( spot, ent ) ) {	// RWA
		return qfalse;	// RWA
	}	// RWA
	return qtrue;	// RWA
}	// RWA

/*
================
RWA_SelectAvailableTeamSpawn

RWA: a random available spot of ent's own team, or NULL when the map has
none or every one of them is taken or too close to a live player. The
caller then falls back to the deathmatch selection.
================
*/
static gentity_t *RWA_SelectAvailableTeamSpawn( gentity_t *ent, vec3_t origin, vec3_t angles ) {	// RWA
	gentity_t	*spots[ MAX_SPAWN_POINTS ];	// RWA
	gentity_t	*spot;	// RWA
	int			n, numSpots;	// RWA

	numSpots = 0;	// RWA
	for ( n = 0; n < level.numSpawnSpots && numSpots < MAX_SPAWN_POINTS; n++ ) {	// RWA
		spot = level.spawnSpots[ n ];	// RWA
		if ( !RWA_TeamSpawnSpotAvailable( spot, ent ) ) {	// RWA
			continue;	// RWA
		}	// RWA
		spots[ numSpots++ ] = spot;	// RWA
	}	// RWA
	if ( !numSpots ) {	// RWA
		return NULL;	// RWA
	}	// RWA
	spot = spots[ (int)( random() * numSpots ) % numSpots ];	// RWA
	VectorCopy( spot->s.angles, angles );	// RWA
	VectorCopy( spot->s.origin, origin );	// RWA
	origin[ 2 ] += 9.0f;	// RWA
	return spot;	// RWA
}	// RWA

/*
================
RWA_SelectFreeRoundSpawn

RWA: round modes. Picks a spawn spot that is not near a live player, so
players never spawn on or next to each other (in round modes the countdown
blocks damage, so a stacked spawn is not resolved by a telefrag and the
players stay stuck). Keeps the spot the normal selection chose when it is
free, and otherwise a random free deathmatch spot (any spot when the map
has no deathmatch spots). A red or blue player in a team mode uses a free
spot of that team first, even when the normal selection chose a free
deathmatch spot, and only then a free deathmatch spot. Returns NULL when
every usable spot is near a live player; the caller then waits and tries again.
================
*/
static gentity_t *RWA_SelectFreeRoundSpawn( gentity_t *ent, gentity_t *spot, vec3_t origin, vec3_t angles ) {	// RWA
	gentity_t	*s;
	gentity_t	*freeSpots[ MAX_SPAWN_POINTS ];
	int			n, numFree;

	// RWA: team modes use a free spot of this player's team before any
	// deathmatch spot. Keep the chosen spot only when it is already one of them.
	if ( RWA_UseTeamSpawns( ent ) ) {	// RWA
		if ( spot && spot->fteam == ent->client->sess.sessionTeam && !RWA_SpawnSpotNearPlayer( spot, ent ) ) {	// RWA
			return spot;	// RWA
		}	// RWA
		numFree = 0;	// RWA
		for ( n = 0; n < level.numSpawnSpots && numFree < MAX_SPAWN_POINTS; n++ ) {	// RWA
			s = level.spawnSpots[ n ];	// RWA
			if ( !s || s->fteam != ent->client->sess.sessionTeam ) {	// RWA
				continue;	// RWA
			}	// RWA
			if ( ( s->flags & FL_NO_BOTS ) && ( ent->r.svFlags & SVF_BOT ) ) {	// RWA
				continue;	// RWA
			}	// RWA
			if ( ( s->flags & FL_NO_HUMANS ) && !( ent->r.svFlags & SVF_BOT ) ) {	// RWA
				continue;	// RWA
			}	// RWA
			if ( RWA_SpawnSpotNearPlayer( s, ent ) ) {	// RWA
				continue;	// RWA
			}	// RWA
			freeSpots[ numFree++ ] = s;	// RWA
		}	// RWA
		if ( numFree ) {	// RWA
			s = freeSpots[ (int)( random() * numFree ) % numFree ];	// RWA
			VectorCopy( s->s.angles, angles );	// RWA
			VectorCopy( s->s.origin, origin );	// RWA
			origin[ 2 ] += 9.0f;	// RWA
			return s;	// RWA
		}	// RWA
	}	// RWA

	if ( spot && !RWA_SpawnSpotNearPlayer( spot, ent ) ) {
		return spot;
	}

	numFree = 0;
	for ( n = 0; n < level.numSpawnSpots && numFree < MAX_SPAWN_POINTS; n++ ) {
		s = level.spawnSpots[ n ];
		if ( !s ) {
			continue;
		}
		if ( s->fteam != TEAM_FREE && level.numSpawnSpotsFFA > 0 ) {
			continue;
		}
		if ( ( s->flags & FL_NO_BOTS ) && ( ent->r.svFlags & SVF_BOT ) ) {
			continue;
		}
		if ( ( s->flags & FL_NO_HUMANS ) && !( ent->r.svFlags & SVF_BOT ) ) {
			continue;
		}
		if ( RWA_SpawnSpotNearPlayer( s, ent ) ) {
			continue;
		}
		freeSpots[ numFree++ ] = s;
	}

	if ( !numFree ) {
		return NULL;
	}

	s = freeSpots[ (int)( random() * numFree ) % numFree ];
	VectorCopy( s->s.angles, angles );
	VectorCopy( s->s.origin, origin );
	origin[ 2 ] += 9.0f;
	return s;
}


void ClientSpawn(gentity_t *ent) {
	int		index;
	vec3_t	spawn_origin, spawn_angles;
	gclient_t	*client;
	int		i;
	clientPersistant_t	saved;
	clientSession_t		savedSess;
	int		persistant[MAX_PERSISTANT];
	gentity_t	*spawnPoint;
	int		flags;
	int		savedPing;
//	char	*savedAreaBits;
	int		accuracy_hits, accuracy_shots;
	gitem_t	*wi;	// RWA: warmup weapons
	rwaStats_t	rwaStats;	// RWA: scoreboard stats survive the respawn
	rwaAwardTrack_t	awardTrack;	// RWA
	qboolean		rwaThawSpawning;	// RWA: preserve thaw respawn flag across Com_Memset: Ratmod award state survives the respawn
	qboolean		rwaRoundStartSpawn;	// RWA: preserve round-start deferred spawn across the respawn clear
	int			rwaRoundDamage;	// RWA
	int		eventSequence;
	char	userinfo[MAX_INFO_STRING];
	qboolean isSpectator;

	index = ent - g_entities;
	client = ent->client;

	if ( G_Mode()->multitourney ) {	// RWA: ensure arena assignment and link before spawn
		G_MT_UpdateGames();
		ent->rwaGameId = client->sess.rwaGameId;
		G_MT_LinkGameId( ent->rwaGameId );
	}

	trap_UnlinkEntity( ent );

	isSpectator = client->sess.sessionTeam == TEAM_SPECTATOR;
	// find a spawn point
	// do it before setting health back up, so farthest
	// ranging doesn't count this client
	if ( isSpectator ) {
		spawnPoint = SelectSpectatorSpawnPoint( spawn_origin, spawn_angles );
	} else if (g_gametype.integer >= GT_CTF ) {
		// all base oriented team games use the CTF spawn points
		spawnPoint = SelectCTFSpawnPoint( ent, client->sess.sessionTeam, client->pers.teamState.state, spawn_origin, spawn_angles );
	} else {
		// RWA: team modes try this team's own spots first. If the map has none
		// for that team, or every one is taken or too close to a live player,
		// fall back to the deathmatch selection below.
		spawnPoint = NULL;	// RWA
		if ( RWA_UseTeamSpawns( ent ) ) {	// RWA
			if ( !G_Mode()->roundBased ) {	// RWA: QL ranked picker, enemies weigh 1.5
				team_t enemy = ( client->sess.sessionTeam == TEAM_RED ) ? TEAM_BLUE : TEAM_RED;	// RWA
				spawnPoint = RWA_PickRankedSpawn( ent, client->sess.sessionTeam, -1, enemy, spawn_origin, spawn_angles );	// RWA
			}	// RWA
			if ( !spawnPoint ) {	// RWA
				spawnPoint = RWA_SelectAvailableTeamSpawn( ent, spawn_origin, spawn_angles );	// RWA
			}	// RWA
		}	// RWA
		if ( !spawnPoint ) {	// RWA
		do {
			// the first spawn should be at a good looking spot
			if ( !client->pers.initialSpawn && client->pers.localClient ) {
				client->pers.initialSpawn = qtrue;
				spawnPoint = SelectInitialSpawnPoint( ent, spawn_origin, spawn_angles );
			} else {
				// don't spawn near existing origin if possible
				spawnPoint = SelectSpawnPoint( ent, client->ps.origin, spawn_origin, spawn_angles );
			}

			// Tim needs to prevent bots from spawning at the initial point
			// on q3dm0...
			if ( ( spawnPoint->flags & FL_NO_BOTS ) && ( ent->r.svFlags & SVF_BOT ) ) {
				continue;	// try again
			}
			// just to be symetric, we have a nohumans option...
			if ( ( spawnPoint->flags & FL_NO_HUMANS ) && !( ent->r.svFlags & SVF_BOT ) ) {
				continue;	// try again
			}

			break;

		} while ( 1 );
		}	// RWA
	}

	// RWA: round modes: don't spawn on or next to a live player; if every
	// spot is taken, stay out of the world and try again shortly. After
	// RWA_MAX_SPAWN_RETRIES waits in a row, take the normally chosen spot
	// even if it is near a player, as QL does
	if ( !isSpectator && G_Mode()->roundBased && !level.warmupTime ) {	// RWA
		gentity_t *normalSpot = spawnPoint;	// RWA
		spawnPoint = RWA_SelectFreeRoundSpawn( ent, spawnPoint, spawn_origin, spawn_angles );	// RWA
		if ( !spawnPoint && client->rwaSpawnRetries >= RWA_MAX_SPAWN_RETRIES ) {	// RWA
			spawnPoint = normalSpot;	// RWA
		}	// RWA
		if ( !spawnPoint ) {	// RWA
			client->rwaSpawnRetryTime = level.time + RWA_SPAWN_RETRY_MS;	// RWA
			client->rwaSpawnRetries++;	// RWA
			// RWA: a deferral while the round is being set up belongs to that
			// round. Round 1 becomes active immediately, so the retry can land
			// during ROUND_ACTIVE and must not be treated as a mid-round join.
			if ( level.roundState == ROUND_WAITING || level.roundState == ROUND_COUNTDOWN ) {	// RWA
				client->rwaRoundStartSpawn = qtrue;	// RWA
				client->ps.pm_type = PM_FREEZE;	// RWA: wait in place, do not fly like a spectator
			} else {	// RWA
				client->ps.pm_type = PM_SPECTATOR;	// RWA
			}	// RWA
			client->sess.spectatorState = SPECTATOR_FREE;	// RWA: fly freely, don't follow anyone
			client->sess.spectatorClient = -1;	// RWA
			if ( ent->health <= 0 ) {	// RWA: still counted as in the round while waiting
				ent->health = client->ps.stats[ STAT_HEALTH ] = 1;	// RWA
			}	// RWA
			trap_UnlinkEntity( ent );	// RWA
			return;	// RWA
		}	// RWA
	}	// RWA
	client->rwaSpawnRetryTime = 0;	// RWA: spawned
	client->rwaSpawnRetries = 0;	// RWA

	client->pers.teamState.state = TEAM_ACTIVE;

#ifdef MISSIONPACK
	// always clear the kamikaze flag
	ent->s.eFlags &= ~EF_KAMIKAZE;
#endif

	// toggle the teleport bit so the client knows to not lerp
	// and never clear the voted flag
	flags = client->ps.eFlags & (EF_TELEPORT_BIT | EF_VOTED | EF_TEAMVOTED);
	flags ^= EF_TELEPORT_BIT;

	// unlagged
	G_ResetHistory( ent ); /* RWA-UNLAGGED */
	client->saved.leveltime = 0;

	// clear everything but the persistant data

	saved = client->pers;
	savedSess = client->sess;
	savedPing = client->ps.ping;
//	savedAreaBits = client->areabits;
	accuracy_hits = client->accuracy_hits;
	accuracy_shots = client->accuracy_shots;
	rwaStats = client->rwaStats;	// RWA
	awardTrack = client->awardTrack;	// RWA
	rwaThawSpawning = client->rwaThawSpawning;	// RWA
	rwaRoundStartSpawn = client->rwaRoundStartSpawn;	// RWA
	rwaRoundDamage = client->rwaRoundDamage;	// RWA
	for ( i = 0 ; i < MAX_PERSISTANT ; i++ ) {
		persistant[i] = client->ps.persistant[i];
	}
	eventSequence = client->ps.eventSequence;

	Com_Memset (client, 0, sizeof(*client));

	client->pers = saved;
	client->sess = savedSess;
	client->ps.ping = savedPing;
//	client->areabits = savedAreaBits;
	client->accuracy_hits = accuracy_hits;
	client->accuracy_shots = accuracy_shots;
	client->rwaStats = rwaStats;	// RWA
	client->awardTrack = awardTrack;	// RWA
	client->rwaThawSpawning = rwaThawSpawning;	// RWA
	client->rwaRoundStartSpawn = rwaRoundStartSpawn;	// RWA
	client->rwaRoundDamage = rwaRoundDamage;	// RWA
	client->rwaThawHelper = -1;	// RWA
	client->lastkilled_client = -1;

	for ( i = 0 ; i < MAX_PERSISTANT ; i++ ) {
		client->ps.persistant[i] = persistant[i];
	}
	client->ps.eventSequence = eventSequence;
	// increment the spawncount so the client will detect the respawn
	client->ps.persistant[PERS_SPAWN_COUNT]++;
	client->ps.persistant[PERS_TEAM] = client->sess.sessionTeam;

	client->airOutTime = level.time + 12000;

	trap_GetUserinfo( index, userinfo, sizeof(userinfo) );
	// set max health; RWA: fixed handicap 100, userinfo value ignored
	client->pers.maxHealth = HEALTH_SOFT_LIMIT;
	// clear entity values
	client->ps.stats[STAT_MAX_HEALTH] = client->pers.maxHealth;
	// RWA: QL CA: max health is the mode's starting health (200 in ca, rwa,
	// ta, rfa), so the starting health and armor do not count down
	if ( G_Mode()->roundBased && !G_Mode()->infected && G_Mode()->startHealth > 0
		&& client->pers.maxHealth >= HEALTH_SOFT_LIMIT ) {
		client->pers.maxHealth = G_Mode()->startHealth;
		client->ps.stats[STAT_MAX_HEALTH] = client->pers.maxHealth;
	}
	client->ps.eFlags = flags;

	ent->s.groundEntityNum = ENTITYNUM_NONE;
	ent->client = &level.clients[index];
	ent->inuse = qtrue;
	ent->classname = "player";
	if ( isSpectator ) {
		ent->takedamage = qfalse;
		ent->r.contents = 0;
		ent->clipmask = MASK_PLAYERSOLID & ~CONTENTS_BODY;
		client->ps.pm_type = PM_SPECTATOR;
	} else {
		ent->takedamage = qtrue;
		ent->r.contents = CONTENTS_BODY;
		ent->clipmask = MASK_PLAYERSOLID;
		// RWA: a player who was eliminated in a round mode was hidden with
		// SVF_NOCLIENT; clear it so they are visible again after respawning
		ent->r.svFlags &= ~SVF_NOCLIENT;	// RWA
		ent->s.eFlags &= ~EF_NODRAW;		// RWA
	}
	ent->die = player_die;
	ent->waterlevel = 0;
	ent->watertype = 0;
	ent->flags = 0;
	
	VectorCopy (playerMins, ent->r.mins);
	VectorCopy (playerMaxs, ent->r.maxs);

	client->ps.clientNum = index;

	// RWA: spawn loadout comes from the running mode's table row; the
	// gauntlet is always given. Instagib modes spawn rail + gauntlet.
	G_GiveStartWeapons( client );
	// RWA: QL warmup hands players (not spectators) every weapon the map
	// places, with max ammo, in FFA, Duel and TDM (FnQL g_client.c:1671-1683)
	if ( level.warmupTime && !isSpectator && !G_Mode()->instagib
		&& ( !Q_stricmp( G_Mode()->name, "ffa" ) || !Q_stricmp( G_Mode()->name, "1v1" )
			|| !Q_stricmp( G_Mode()->name, "tdm" ) ) ) {
		for ( i = WP_MACHINEGUN; i < WP_NUM_WEAPONS; i++ ) {
			wi = BG_FindItemForWeapon( i );
			if ( !wi || !Registered( wi ) ) {
				continue;
			}
			if ( ( i == WP_MACHINEGUN || i == WP_GRAPPLING_HOOK )
				&& !( client->ps.stats[STAT_WEAPONS] & ( 1 << i ) ) ) {
				continue;
			}
			client->ps.stats[STAT_WEAPONS] |= 1 << i;
			switch ( i ) {	// RWA: QL bg_weaponMaxAmmo
			case WP_MACHINEGUN: case WP_LIGHTNING: case WP_PLASMAGUN: case WP_CHAINGUN: client->ps.ammo[i] = 150; break;
			case WP_BFG: client->ps.ammo[i] = 25; break;
			case WP_NAILGUN: client->ps.ammo[i] = 25; break;
			case WP_PROX_LAUNCHER: client->ps.ammo[i] = 5; break;

			default: client->ps.ammo[i] = 25; break;
			}
		}
	}
	if ( G_Mode()->instagib ) {
		client->ps.ammo[WP_RAILGUN] = -1;	// RWA: infinite ammo in instagib modes (was 999)
	}

	client->ps.ammo[WP_GAUNTLET] = -1;
	client->ps.ammo[WP_GRAPPLING_HOOK] = -1;

	// health will count down towards max_health
	ent->health = client->ps.stats[STAT_HEALTH] = client->ps.stats[STAT_MAX_HEALTH] + 25;

	if ( G_Mode()->startHealth > 0 ) {	// RWA: mode rule (was g_startHealth)
		client->ps.stats[STAT_HEALTH] = G_Mode()->startHealth;
		if (client->ps.stats[STAT_HEALTH] > client->ps.stats[STAT_MAX_HEALTH] * 2)
			client->ps.stats[STAT_HEALTH] = client->ps.stats[STAT_MAX_HEALTH] * 2;
		ent->health = client->ps.stats[STAT_HEALTH];
	}



	if ( G_Mode()->startArmor > 0 ) {	// RWA: mode rule (was g_startArmor)
		client->ps.stats[STAT_ARMOR] = G_Mode()->startArmor;
		if (client->ps.stats[STAT_ARMOR] > client->ps.stats[STAT_MAX_HEALTH] * 2) {
			client->ps.stats[STAT_ARMOR] = client->ps.stats[STAT_MAX_HEALTH] * 2;
		}
	}

	// RWA: Infected zombie loadout & physics (TEAM_RED = zombie, TEAM_BLUE = survivor)
	client->ps.pm_flags &= ~( PMF_AIR_CONTROL | PMF_DOUBLE_JUMP | PMF_DOUBLE_JUMPED );
	if ( G_Mode()->infected ) {
		if ( client->sess.sessionTeam == TEAM_RED ) {
			client->ps.pm_flags |= PMF_AIR_CONTROL | PMF_DOUBLE_JUMP;
			client->ps.stats[STAT_WEAPONS] = ( 1 << WP_GAUNTLET );
			for ( i = WP_MACHINEGUN; i < WP_NUM_WEAPONS; i++ ) {
				client->ps.ammo[i] = 0;
			}
			client->ps.ammo[WP_GAUNTLET] = -1;
			client->pers.maxHealth = G_Mode()->startHealth + 50;	// QL g_rrInfectedZombieHealthBonus (150 + 50 = 200)
			client->ps.stats[STAT_MAX_HEALTH] = client->pers.maxHealth;
			ent->health = client->ps.stats[STAT_HEALTH] = client->pers.maxHealth;
			client->ps.stats[STAT_ARMOR] = 0;
		} else {
			// RWA: Survivors keep 150 maxHealth (QL g_startingHealth 150, g_startingHealthBonus 0, no decay)
			client->pers.maxHealth = G_Mode()->startHealth;
			client->ps.stats[STAT_MAX_HEALTH] = client->pers.maxHealth;
			ent->health = client->ps.stats[STAT_HEALTH] = client->pers.maxHealth;
			client->ps.stats[STAT_ARMOR] = 0;
		}
	}

	if ( !isSpectator ) {	// RWA: spawn hop fix: start on the ground, not 9 units above it
		RWA_DropSpawnToGround( ent, spawn_origin );	// RWA
	}

	G_SetOrigin( ent, spawn_origin );
	VectorCopy( spawn_origin, client->ps.origin );

	// the respawned flag will be cleared after the attack and jump keys come up
	client->ps.pm_flags |= PMF_RESPAWNED;

	trap_GetUsercmd( client - level.clients, &ent->client->pers.cmd );
	SetClientViewAngle( ent, spawn_angles );

	// entity should be unlinked before calling G_KillBox()	
	if (!isSpectator)
		G_KillBox(ent);

	// force the base weapon up
	client->ps.weapon = WP_MACHINEGUN;
	client->ps.weaponstate = WEAPON_READY;

	// don't allow full run speed for a bit
	client->ps.pm_flags |= PMF_TIME_KNOCKBACK;
	client->ps.pm_time = 100;

	client->respawnTime = level.time;
	client->inactivityTime = level.time + g_inactivity.integer * 1000;
	client->latched_buttons = 0;

	// set default animations
	client->ps.torsoAnim = TORSO_STAND;
	client->ps.legsAnim = LEGS_IDLE;

	if ( level.intermissiontime ) {
		MoveClientToIntermission( ent );
	} else {
		if ( !isSpectator )
			trap_LinkEntity( ent );
		// fire the targets of the spawn point
		G_UseTargets( spawnPoint, ent );

		// select the weapon in hand after any spawn given items have fired
		// RWA: the mode may name a spawn weapon (CA/FA/RWA: shotgun);
		// 0, or a weapon the player does not have, means highest held
		client->ps.weapon = WP_GAUNTLET;
		{
			int w = G_Mode()->spawnWeapon;
			if ( w > WP_NONE && w < WP_NUM_WEAPONS
				&& ( client->ps.stats[STAT_WEAPONS] & ( 1 << w ) ) ) {
				client->ps.weapon = w;
			} else {
				for ( i = WP_NUM_WEAPONS - 1 ; i > 0 ; i-- ) {
					if ( client->ps.stats[STAT_WEAPONS] & ( 1 << i ) ) {
						client->ps.weapon = i;
						break;
					}
				}
			}
		}
		if ( G_Mode()->startArmor > 0 ) {	// RWA: mode rule
			client->ps.stats[STAT_ARMOR] = G_Mode()->startArmor;
			if (client->ps.stats[STAT_ARMOR] > client->ps.stats[STAT_MAX_HEALTH] * 2) {
				client->ps.stats[STAT_ARMOR] = client->ps.stats[STAT_MAX_HEALTH] * 2;
			}
		}
	}

	// run a client frame to drop exactly to the floor,
	// initialize animations and other things
	client->ps.commandTime = level.time - 100;
	client->pers.cmd.serverTime = level.time;
	ClientThink( ent-g_entities );

	BG_PlayerStateToEntityState( &client->ps, &ent->s, qtrue );
	VectorCopy( client->ps.origin, ent->r.currentOrigin );

	// run the presend to set anything else
	ClientEndFrame( ent );

	// clear entity state values
	BG_PlayerStateToEntityState( &client->ps, &ent->s, qtrue );

	G_RoundOnClientSpawn( ent );	// RWA: late joiners wait as eliminated spectators; countdown lets players move but blocks fire
}


/*
===========
ClientDisconnect

Called when a player drops from the server.
Will not be called between levels.

This should NOT be called directly by any game logic,
call trap_DropClient(), which will call this and do
server system housekeeping.
============
*/
void ClientDisconnect( int clientNum ) {
	gentity_t	*ent;
	gentity_t	*tent;
	int			i;

	// cleanup if we are kicking a bot that
	// hasn't spawned yet
	G_RemoveQueuedBotBegin( clientNum );

	ent = g_entities + clientNum;
	if (!ent->client || ent->client->pers.connected == CON_DISCONNECTED) {
		return;
	}

	// stop any following clients
	for ( i = 0 ; i < level.maxclients ; i++ ) {
		if ( level.clients[i].sess.sessionTeam == TEAM_SPECTATOR
			&& level.clients[i].sess.spectatorState == SPECTATOR_FOLLOW
			&& level.clients[i].sess.spectatorClient == clientNum ) {
			StopFollowing( &g_entities[i], qtrue );
		}
	}

	// send effect if they were completely connected
	if ( ent->client->pers.connected == CON_CONNECTED 
		&& ent->client->sess.sessionTeam != TEAM_SPECTATOR ) {
		tent = G_TempEntity( ent->client->ps.origin, EV_PLAYER_TELEPORT_OUT );
		tent->s.clientNum = ent->s.clientNum;

		// They don't get to take powerups with them!
		// Especially important for stuff like CTF flags
		TossClientItems( ent );
#ifdef MISSIONPACK
		TossClientPersistantPowerups( ent );
		if( g_gametype.integer == GT_HARVESTER ) {
			TossClientCubes( ent );
		}
#endif

	}

	G_RevertVote( ent->client );

	G_LogPrintf( "ClientDisconnect: %i\n", clientNum );

	// if we are playing in tourney mode and losing, give a win to the other player
	if ( (g_gametype.integer == GT_TOURNAMENT )
		&& !G_Mode()->multitourney	// RWA: mt scores per-duel
		&& !level.intermissiontime
		&& !level.warmupTime && level.sortedClients[1] == clientNum ) {
		level.clients[ level.sortedClients[0] ].sess.wins++;
		ClientUserinfoChanged( level.sortedClients[0] );
	}

	trap_UnlinkEntity( ent );
	ent->s.modelindex = 0;
	ent->inuse = qfalse;
	G_FreezeClearClient( ent->client );	// RWA
	ent->client->rwaSpawnRetryTime = 0;	// RWA
	ent->client->rwaSpawnRetries = 0;	// RWA
	G_RoundOnClientDisconnect( ent );	// RWA: re-evaluate active round if a living player left
	ent->classname = "disconnected";
	ent->client->pers.connected = CON_DISCONNECTED;
	ent->client->ps.persistant[PERS_TEAM] = TEAM_FREE;
	ent->client->sess.sessionTeam = TEAM_FREE;

	trap_SetConfigstring( CS_PLAYERS + clientNum, "" );

	G_ClearClientSessionData( ent->client );

	CalculateRanks();

	if ( ent->r.svFlags & SVF_BOT ) {
		BotAIShutdownClient( clientNum, qfalse );
	}
}
