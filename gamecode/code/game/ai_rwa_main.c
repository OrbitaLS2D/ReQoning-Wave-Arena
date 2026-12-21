/*
===========================================================================
ReQoning Wave Arena - ai_rwa_main.c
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
// RWA: bot AI entry points, botlib glue, think scheduling and input
// RWA: clean-room RWA bot AI, written from first principles for RWA (GPL v2).

#include "g_local.h"
#include "ai_rwa.h"

rwaBot_t	*rwaBots[MAX_CLIENTS];
rwaLevel_t	rwaLevel;

vmCvar_t	bot_thinktime;
vmCvar_t	bot_nochat;
vmCvar_t	bot_fastchat;
vmCvar_t	bot_rocketjump;
vmCvar_t	bot_grapple;
vmCvar_t	bot_pause;
static vmCvar_t	bot_developer;
static vmCvar_t	bot_report;

static int		rwaNumBots;
static int		rwaFrameTime;		// last BotAIStartFrame time
static int		rwaLibResidual;

/*
==========================================================================
Small helpers
==========================================================================
*/

float RWA_Rand( void ) {
	return ( rand() & 0x7fff ) / (float)0x7fff;
}

float RWA_CRand( void ) {
	return 2.0f * ( RWA_Rand() - 0.5f );
}

float RWA_Clamp( float v, float lo, float hi ) {
	if ( v < lo ) {
		return lo;
	}
	if ( v > hi ) {
		return hi;
	}
	return v;
}

/*
RWA_AreaForPoint: AAS area of a point. Items and flags float a little above the
floor and sometimes sit in a gap between areas, so probe down and around.
*/
int RWA_AreaForPoint( vec3_t origin ) {
	vec3_t	p, mins, maxs;
	int		area, i, areas[8], num;

	VectorCopy( origin, p );
	area = trap_AAS_PointAreaNum( p );
	if ( area > 0 && trap_AAS_AreaReachability( area ) ) {
		return area;
	}
	for ( i = 0; i < 6; i++ ) {
		p[2] = origin[2] + 24 - i * 16;
		area = trap_AAS_PointAreaNum( p );
		if ( area > 0 && trap_AAS_AreaReachability( area ) ) {
			return area;
		}
	}
	VectorSet( mins, -16, -16, -32 );
	VectorSet( maxs, 16, 16, 24 );
	VectorAdd( origin, mins, mins );
	VectorAdd( origin, maxs, maxs );
	num = trap_AAS_BBoxAreas( mins, maxs, areas, 8 );
	for ( i = 0; i < num; i++ ) {
		if ( trap_AAS_AreaReachability( areas[i] ) ) {
			return areas[i];
		}
	}
	return 0;
}

qboolean RWA_SetGoal( bot_goal_t *goal, vec3_t origin, int ent ) {
	memset( goal, 0, sizeof( *goal ) );
	VectorCopy( origin, goal->origin );
	goal->areanum = RWA_AreaForPoint( origin );
	VectorSet( goal->mins, -8, -8, -8 );
	VectorSet( goal->maxs, 8, 8, 8 );
	goal->entitynum = ent;
	goal->number = ent;
	return goal->areanum > 0 ? qtrue : qfalse;
}

static int RWA_TravelFlags( rwaBot_t *bs ) {
	int		flags;
	gclient_t *cl;

	flags = TFL_DEFAULT;
	cl = g_entities[bs->client].client;
	// RWA: rocket jumps only for skilled bots with health and rockets to spare
	if ( bot_rocketjump.integer && bs->skill >= 4 && RWA_HasWeapon( bs, WP_ROCKET_LAUNCHER )
		&& RWA_Ammo( bs, WP_ROCKET_LAUNCHER ) > 3
		&& ( cl->ps.stats[STAT_HEALTH] > 70 || cl->ps.powerups[PW_BATTLESUIT] ) ) {
		flags |= TFL_ROCKETJUMP;
	}
	if ( bot_grapple.integer && RWA_HasWeapon( bs, WP_GRAPPLING_HOOK ) ) {
		flags |= TFL_GRAPPLEHOOK;
	}
	return flags;
}

int RWA_TravelTime( rwaBot_t *bs, vec3_t origin, int areanum ) {
	if ( areanum <= 0 || bs->areanum <= 0 ) {
		return 0;
	}
	if ( areanum == bs->areanum ) {
		return 1;
	}
	return trap_AAS_AreaTravelTimeToGoalArea( bs->areanum, bs->origin, areanum, RWA_TravelFlags( bs ) );
}

qboolean RWA_IsAlive( gentity_t *ent ) {
	if ( !ent || !ent->inuse || !ent->client ) {
		return qfalse;
	}
	if ( ent->client->pers.connected != CON_CONNECTED ) {
		return qfalse;
	}
	if ( ent->client->sess.sessionTeam == TEAM_SPECTATOR ) {
		return qfalse;
	}
	if ( ent->client->ps.pm_type != PM_NORMAL ) {
		return qfalse;
	}
	if ( ent->client->ps.stats[STAT_HEALTH] <= 0 ) {
		return qfalse;
	}
	return qtrue;
}

qboolean RWA_IsTeamGame( void ) {
	return g_gametype.integer >= GT_TEAM ? qtrue : qfalse;
}

team_t RWA_Team( int client ) {
	if ( client < 0 || client >= MAX_CLIENTS || !g_entities[client].client ) {
		return TEAM_FREE;
	}
	return g_entities[client].client->sess.sessionTeam;
}

qboolean RWA_SameTeam( int a, int b ) {
	if ( a == b ) {
		return qtrue;
	}
	if ( !RWA_IsTeamGame() ) {
		return qfalse;
	}
	return RWA_Team( a ) == RWA_Team( b ) ? qtrue : qfalse;
}

const char *RWA_Name( int client, char *buf, int size ) {
	if ( client < 0 || client >= MAX_CLIENTS || !g_entities[client].client ) {
		Q_strncpyz( buf, "someone", size );
		return buf;
	}
	Q_strncpyz( buf, g_entities[client].client->pers.netname, size );
	Q_CleanStr( buf );
	return buf;
}

void RWA_Say( rwaBot_t *bs, const char *text, qboolean team ) {
	char	buf[MAX_SAY_TEXT];

	if ( bot_nochat.integer ) {
		return;
	}
	Q_strncpyz( buf, text, sizeof( buf ) );
	if ( team ) {
		trap_EA_SayTeam( bs->client, buf );
	} else {
		trap_EA_Say( bs->client, buf );
	}
}

/*
==========================================================================
Skill profile
==========================================================================
*/

// RWA: one row per skill level 1..5, human equivalents:
// 1 novice, 2 casual, 3 competent, 4 skilled, 5 pro
// RWA: aim is tuned from headless same-skill bot duels toward human hit rates:
// LG about 12 / 17 / 24 / 30 / 42 %, rail about 12 / 22 / 32 / 40 / 55 %.
// Skill 5 is sharp pro form, still human: no snap aim, no perfect tracking.
// RWA: reactions tightened (0.38 / 0.28 / 0.20 / 0.14 / 0.09 s, was 0.55 / 0.40 / 0.30 / 0.22 / 0.16):
// bots answer a new target briskly; aim scatter and turn speed still keep them human.
static const float rwaSkillTable[RWA_SKILL_MAX][18] = {
//   react turn  stiff damp  err   settle lead  fov  hear  mem  sj    dodge mdodge itime wsense splash ftol  team
	{ 0.38f, 220, 7.0f, 0.50f, 10.0f, 1.00f, 0.30f, 50, 0.60f, 2, 0.00f, 0.15f, 0.00f, 0.00f, 0.20f, 0.00f, 2.2f, 0.30f },
	{ 0.28f, 360, 10.0f, 0.60f, 5.0f, 0.80f, 0.55f, 55, 0.80f, 3, 0.20f, 0.40f, 0.20f, 0.25f, 0.45f, 0.20f, 1.7f, 0.50f },
	{ 0.20f, 520, 13.0f, 0.70f, 3.7f, 0.60f, 0.75f, 60, 1.00f, 4, 0.45f, 0.60f, 0.45f, 0.50f, 0.65f, 0.50f, 1.4f, 0.70f },
	{ 0.14f, 720, 17.0f, 0.78f, 3.1f, 0.45f, 0.88f, 65, 1.10f, 5, 0.80f, 0.80f, 0.75f, 0.80f, 0.85f, 0.80f, 1.15f, 0.85f },
	{ 0.09f, 900, 21.0f, 0.85f, 2.0f, 0.35f, 0.95f, 70, 1.20f, 6, 1.00f, 0.95f, 0.90f, 1.00f, 1.00f, 1.00f, 1.0f, 1.00f }
};

static float RWA_Char( rwaBot_t *bs, int index, float def ) {
	if ( !bs->character ) {
		return def;
	}
	return trap_Characteristic_BFloat( bs->character, index, 0, 1 );
}

static void RWA_SetupSkill( rwaBot_t *bs, float skill ) {
	const float	*row;
	rwaSkill_t	*sk;
	float		alert;
	int			s;

	s = (int)( skill + 0.5f );
	if ( s < RWA_SKILL_MIN ) {
		s = RWA_SKILL_MIN;
	}
	if ( s > RWA_SKILL_MAX ) {
		s = RWA_SKILL_MAX;
	}
	bs->skill = s;
	row = rwaSkillTable[s - 1];
	sk = &bs->sk;
	sk->reaction = row[0];
	sk->turnRate = row[1];
	sk->stiffness = row[2];
	sk->damping = row[3];
	sk->aimError = row[4];
	sk->settle = row[5];
	sk->lead = row[6];
	sk->fov = row[7];
	sk->hearing = row[8];
	sk->memory = row[9];
	sk->strafeJump = row[10];
	sk->dodge = row[11];
	sk->missileDodge = row[12];
	sk->itemTiming = row[13];
	sk->weaponSense = row[14];
	sk->splashAim = row[15];
	sk->fireTolerance = row[16];
	sk->teamSense = row[17];

	// RWA: personality from the character file when there is one, else a
	// steady per-bot flavour; it only nudges the skill row
	bs->aggression = RWA_Char( bs, CHARACTERISTIC_AGGRESSION, 0.35f + 0.3f * RWA_Rand() );
	bs->caution = RWA_Char( bs, CHARACTERISTIC_SELFPRESERVATION, 0.35f + 0.3f * RWA_Rand() );
	bs->camper = RWA_Char( bs, CHARACTERISTIC_CAMPER, 0.1f + 0.3f * RWA_Rand() );
	bs->jumper = RWA_Char( bs, CHARACTERISTIC_JUMPER, 0.2f + 0.5f * RWA_Rand() );
	bs->chatty = RWA_Char( bs, CHARACTERISTIC_CHAT_MISC, 0.2f + 0.4f * RWA_Rand() );
	alert = RWA_Char( bs, CHARACTERISTIC_ALERTNESS, 0.5f );
	sk->reaction *= 1.1f - 0.2f * alert;
	sk->fov += ( alert - 0.5f ) * 10.0f;
}

/*
==========================================================================
Client setup
==========================================================================
*/

qboolean BotAISetupClient( int client, struct bot_settings_s *settings, qboolean restart ) {
	rwaBot_t	*bs;
	int			ms;

	if ( client < 0 || client >= MAX_CLIENTS ) {
		return qfalse;
	}
	if ( !trap_AAS_Initialized() ) {
		G_Printf( S_COLOR_YELLOW "RWA bot: no AAS for this map, client %d not set up\n", client );
		return qfalse;
	}
	if ( !rwaBots[client] ) {
		rwaBots[client] = G_Alloc( sizeof( rwaBot_t ) );
		if ( !rwaBots[client] ) {
			return qfalse;
		}
		memset( rwaBots[client], 0, sizeof( rwaBot_t ) );
	}
	bs = rwaBots[client];
	if ( bs->inuse ) {
		G_Printf( S_COLOR_YELLOW "RWA bot: client %d already set up\n", client );
		return qfalse;
	}
	ms = trap_BotAllocMoveState();
	if ( !ms ) {
		return qfalse;
	}
	memset( bs, 0, sizeof( rwaBot_t ) );
	bs->inuse = qtrue;
	bs->client = client;
	bs->ms = ms;
	memcpy( &bs->settings, settings, sizeof( bot_settings_t ) );

	// RWA: the character file is optional; missing botfiles fall back to defaults
	bs->character = 0;
	if ( settings->characterfile[0] ) {
		bs->character = trap_BotLoadCharacter( settings->characterfile, RWA_Clamp( settings->skill, 1, 5 ) );
	}
	RWA_SetupSkill( bs, settings->skill );

	bs->enemy = -1;
	bs->goalEnt = -1;
	bs->goalItem = -1;
	bs->alertEnt = -1;
	bs->orderTarget = -1;
	bs->strafeDir = ( rand() & 1 ) ? 1 : -1;
	bs->lastSoundSeq = rwaLevel.soundSeq;
	bs->weapon = WP_MACHINEGUN;
	bs->lastChat = level.time;
	bs->thinkResidual = ( bot_thinktime.integer * rwaNumBots ) / 8;
	rwaNumBots++;
	if ( !restart ) {
		RWA_ChatEvent( bs, RWA_CHAT_ENTER, -1 );
	}
	return qtrue;
}

int BotAIShutdownClient( int client, qboolean restart ) {
	rwaBot_t	*bs;

	if ( client < 0 || client >= MAX_CLIENTS ) {
		return qfalse;
	}
	bs = rwaBots[client];
	if ( !bs || !bs->inuse ) {
		return qfalse;
	}
	if ( bs->ms ) {
		trap_BotFreeMoveState( bs->ms );
	}
	if ( bs->character ) {
		trap_BotFreeCharacter( bs->character );
	}
	memset( bs, 0, sizeof( rwaBot_t ) );
	rwaNumBots--;
	if ( rwaNumBots < 0 ) {
		rwaNumBots = 0;
	}
	return qtrue;
}

/*
RWA_ResetBot: map change or restart: forget the old level, keep the bot
*/
static void RWA_ResetBot( rwaBot_t *bs ) {
	int		i;

	if ( bs->ms ) {
		trap_BotResetMoveState( bs->ms );
		trap_BotResetAvoidReach( bs->ms );
	}
	RWA_SenseClear( bs );
	RWA_ClearGoal( bs );
	bs->enemy = -1;
	bs->alertEnt = -1;
	bs->alertTime = 0;
	bs->order = RWA_ORDER_NONE;
	bs->role = RWA_ROLE_NONE;
	bs->roleTime = 0;
	bs->chatAt = 0;
	bs->saidStart = qfalse;
	bs->saidEnd = qfalse;
	bs->strafeJumping = qfalse;
	bs->recoverUntil = 0;
	bs->dodgeUntil = 0;
	bs->lastSoundSeq = rwaLevel.soundSeq;
	for ( i = 0; i < RWA_MAX_ITEMS; i++ ) {
		bs->avoidItem[i] = 0;
		bs->itemTimer[i] = 0;
	}
	for ( i = 0; i < WP_NUM_WEAPONS; i++ ) {
		bs->seenShots[i] = 0;
		bs->seenHits[i] = 0;
	}
	bs->lastChat = level.time;
}

/*
==========================================================================
Library setup
==========================================================================
*/

static void RWA_LibVarFromCvar( const char *cvar, const char *libvar, const char *def ) {
	char	buf[MAX_CVAR_VALUE_STRING];

	trap_Cvar_VariableStringBuffer( cvar, buf, sizeof( buf ) );
	if ( !buf[0] ) {
		if ( !def ) {
			return;
		}
		Q_strncpyz( buf, def, sizeof( buf ) );
	}
	trap_BotLibVarSet( libvar, buf );
}

static int RWA_InitLibrary( void ) {
	char	buf[MAX_CVAR_VALUE_STRING];

	RWA_LibVarFromCvar( "sv_maxclients", "maxclients", "8" );
	Com_sprintf( buf, sizeof( buf ), "%d", MAX_GENTITIES );
	trap_BotLibVarSet( "maxentities", buf );
	RWA_LibVarFromCvar( "sv_mapChecksum", "sv_mapChecksum", NULL );
	RWA_LibVarFromCvar( "max_aaslinks", "max_aaslinks", NULL );
	RWA_LibVarFromCvar( "max_levelitems", "max_levelitems", NULL );
	RWA_LibVarFromCvar( "g_gametype", "g_gametype", "0" );
	trap_BotLibVarSet( "bot_developer", bot_developer.string );
	trap_BotLibVarSet( "nochat", "1" );		// RWA: chat is handled by ai_rwa_chat.c
	RWA_LibVarFromCvar( "bot_visualizejumppads", "bot_visualizejumppads", NULL );
	RWA_LibVarFromCvar( "bot_forceclustering", "forceclustering", NULL );
	RWA_LibVarFromCvar( "bot_forcereachability", "forcereachability", NULL );
	RWA_LibVarFromCvar( "bot_forcewrite", "forcewrite", NULL );
	RWA_LibVarFromCvar( "bot_aasoptimize", "aasoptimize", NULL );
	RWA_LibVarFromCvar( "bot_reloadcharacters", "bot_reloadcharacters", "0" );
	RWA_LibVarFromCvar( "fs_basepath", "basedir", NULL );
	RWA_LibVarFromCvar( "fs_homepath", "homedir", NULL );
	RWA_LibVarFromCvar( "fs_game", "gamedir", NULL );
	trap_BotLibDefine( "MISSIONPACK" );
	return trap_BotLibSetup();
}

int BotAISetup( int restart ) {
	trap_Cvar_Register( &bot_thinktime, "bot_thinktime", "100", CVAR_CHEAT );
	trap_Cvar_Register( &bot_nochat, "bot_nochat", "0", 0 );
	trap_Cvar_Register( &bot_fastchat, "bot_fastchat", "0", 0 );
	trap_Cvar_Register( &bot_rocketjump, "bot_rocketjump", "1", 0 );
	trap_Cvar_Register( &bot_grapple, "bot_grapple", "0", 0 );
	trap_Cvar_Register( &bot_pause, "bot_pause", "0", CVAR_CHEAT );
	trap_Cvar_Register( &bot_developer, "bot_developer", "0", CVAR_CHEAT );
	trap_Cvar_Register( &bot_report, "bot_report", "0", CVAR_CHEAT );

	if ( restart ) {
		return qtrue;
	}
	memset( rwaBots, 0, sizeof( rwaBots ) );
	rwaNumBots = 0;
	if ( RWA_InitLibrary() != BLERR_NOERROR ) {
		G_Printf( S_COLOR_YELLOW "RWA bot: botlib setup failed\n" );
		return qfalse;
	}
	return qtrue;
}

int BotAIShutdown( int restart ) {
	int		i;

	if ( restart ) {
		for ( i = 0; i < MAX_CLIENTS; i++ ) {
			if ( rwaBots[i] && rwaBots[i]->inuse ) {
				BotAIShutdownClient( i, restart );
			}
		}
	} else {
		trap_BotLibShutdown();
	}
	return qtrue;
}

int BotAILoadMap( int restart ) {
	char	serverinfo[MAX_INFO_STRING];
	int		i;

	trap_GetServerinfo( serverinfo, sizeof( serverinfo ) );
	if ( !restart ) {
		trap_BotLibLoadMap( Info_ValueForKey( serverinfo, "mapname" ) );
	}
	memset( &rwaLevel, 0, sizeof( rwaLevel ) );
	RWA_LevelItemsInit();
	RWA_TeamLevelInit();
	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		if ( rwaBots[i] && rwaBots[i]->inuse ) {
			RWA_ResetBot( rwaBots[i] );
		}
	}
	return qtrue;
}

/*
==========================================================================
Botlib world updates
==========================================================================
*/

static void RWA_UpdateBotlibEntities( void ) {
	static qboolean	cleared[MAX_GENTITIES];
	bot_entitystate_t state;
	gentity_t	*ent;
	int			i;

	for ( i = 0; i < MAX_GENTITIES; i++ ) {
		ent = &g_entities[i];
		if ( i >= level.num_entities || !ent->inuse || !ent->r.linked || ( ent->r.svFlags & SVF_NOCLIENT )
			|| ( ent->s.eType == ET_MISSILE && ent->s.weapon != WP_GRAPPLING_HOOK )
			|| ent->s.eType > ET_EVENTS
			|| ( ent->r.contents == CONTENTS_TRIGGER && ent->classname && !strcmp( ent->classname, "proxmine_trigger" ) ) ) {
			if ( !cleared[i] ) {
				cleared[i] = qtrue;
				trap_BotLibUpdateEntity( i, NULL );
			}
			continue;
		}
		memset( &state, 0, sizeof( state ) );
		VectorCopy( ent->r.currentOrigin, state.origin );
		if ( i < MAX_CLIENTS ) {
			VectorCopy( ent->s.apos.trBase, state.angles );
		} else {
			VectorCopy( ent->r.currentAngles, state.angles );
		}
		VectorCopy( ent->s.origin2, state.old_origin );
		VectorCopy( ent->r.mins, state.mins );
		VectorCopy( ent->r.maxs, state.maxs );
		state.type = ent->s.eType;
		state.flags = ent->s.eFlags;
		state.solid = ent->r.bmodel ? SOLID_BSP : SOLID_BBOX;
		state.groundent = ent->s.groundEntityNum;
		state.modelindex = ent->s.modelindex;
		state.modelindex2 = ent->s.modelindex2;
		state.frame = ent->s.frame;
		state.event = ent->s.event;
		state.eventParm = ent->s.eventParm;
		state.powerups = ent->s.powerups;
		state.legsAnim = ent->s.legsAnim;
		state.torsoAnim = ent->s.torsoAnim;
		state.weapon = ent->s.weapon;
		cleared[i] = qfalse;
		trap_BotLibUpdateEntity( i, &state );
	}
}

/*
==========================================================================
Server commands sent to the bot client
==========================================================================
*/

static void RWA_StripColors( char *text ) {
	int		i, l;

	l = 0;
	for ( i = 0; text[i]; i++ ) {
		if ( Q_IsColorString( &text[i] ) ) {
			i++;
			continue;
		}
		if ( (unsigned char)text[i] < ' ' || (unsigned char)text[i] > 0x7e ) {
			continue;
		}
		text[l++] = text[i];
	}
	text[l] = '\0';
}

// RWA: chat "<name>: <message>" <client>
static void RWA_ParseChat( rwaBot_t *bs, char *args, qboolean team ) {
	char	*msg, *end, *colon;
	int		sender;

	if ( *args != '"' ) {
		return;
	}
	msg = args + 1;
	end = NULL;
	for ( colon = msg; *colon; colon++ ) {
		if ( *colon == '"' ) {
			end = colon;	// RWA: last quote (no strrchr in the QVM libc)
		}
	}
	if ( !end ) {
		return;
	}
	*end = '\0';
	sender = atoi( end + 1 );
	if ( sender < 0 || sender >= MAX_CLIENTS || sender == bs->client ) {
		return;
	}
	RWA_StripColors( msg );
	colon = strstr( msg, ": " );
	if ( !colon ) {
		return;
	}
	msg = colon + 2;
	if ( team ) {
		RWA_TeamCommand( bs, sender, msg, qfalse );
	}
	RWA_ChatMessage( bs, sender, msg, team );
}

// RWA: vchat / vtchat / vtell "<voiceonly> <client> <color> <id>"
static void RWA_ParseVoice( rwaBot_t *bs, char *args, qboolean team ) {
	char	*p;
	int		sender;

	p = strchr( args, ' ' );
	if ( !p ) {
		return;
	}
	sender = atoi( p + 1 );
	p = strchr( p + 1, ' ' );
	if ( !p ) {
		return;
	}
	p = strchr( p + 1, ' ' );
	if ( !p ) {
		return;
	}
	if ( sender < 0 || sender >= MAX_CLIENTS || sender == bs->client ) {
		return;
	}
	if ( team ) {
		RWA_TeamCommand( bs, sender, p + 1, qtrue );
	}
}

static void RWA_ServerCommands( rwaBot_t *bs ) {
	char	buf[1024], *args;

	while ( trap_BotGetServerCommand( bs->client, buf, sizeof( buf ) ) ) {
		args = strchr( buf, ' ' );
		if ( !args ) {
			continue;
		}
		*args++ = '\0';
		if ( !Q_stricmp( buf, "chat" ) ) {
			RWA_ParseChat( bs, args, qfalse );
		} else if ( !Q_stricmp( buf, "tchat" ) ) {
			RWA_ParseChat( bs, args, qtrue );
		} else if ( !Q_stricmp( buf, "vtchat" ) || !Q_stricmp( buf, "vtell" ) ) {
			RWA_ParseVoice( bs, args, qtrue );
		}
	}
}

/*
==========================================================================
Think
==========================================================================
*/

static void RWA_BotThink( rwaBot_t *bs, float thinktime ) {
	gentity_t	*ent;
	gclient_t	*cl;

	ent = &g_entities[bs->client];
	cl = ent->client;
	bs->thinktime = thinktime;
	bs->lastThinkTime = level.time;

	trap_EA_ResetInput( bs->client );
	RWA_ServerCommands( bs );

	bs->wantFire = qfalse;
	bs->moveSpeed = 0;
	bs->moveJump = qfalse;
	bs->moveCrouch = qfalse;
	bs->moveWalk = qfalse;
	bs->useMoveView = qfalse;
	bs->holdUse = qfalse;
	bs->moveAttack = qfalse;
	VectorClear( bs->moveDir );

	if ( level.intermissiontime ) {
		if ( !bs->saidEnd ) {
			bs->saidEnd = qtrue;
			RWA_ChatEvent( bs, RWA_CHAT_WIN, -1 );
		}
		RWA_ChatThink( bs );
		return;
	}
	if ( cl->sess.sessionTeam == TEAM_SPECTATOR ) {
		return;
	}
	if ( !RWA_IsAlive( ent ) ) {
		if ( bs->wasAlive ) {
			bs->wasAlive = qfalse;
			bs->enemy = -1;
			bs->loiterSince = 0;	// RWA: dead: the anti-loiter tracker restarts on spawn
			RWA_ClearGoal( bs );
			trap_BotResetMoveState( bs->ms );
		}
		RWA_ChatThink( bs );
		return;
	}
	if ( !bs->wasAlive ) {
		// RWA: fresh spawn
		bs->wasAlive = qtrue;
		bs->enemy = -1;
		bs->lastHealth = cl->ps.stats[STAT_HEALTH];
		bs->strafeJumping = qfalse;
		bs->recoverUntil = 0;
		bs->lastProgress = level.time;
		VectorCopy( cl->ps.origin, bs->lastPos );
		VectorCopy( cl->ps.viewangles, bs->viewangles );
		VectorCopy( cl->ps.viewangles, bs->idealAngles );
		bs->angVel[0] = bs->angVel[1] = 0;
		bs->lastTargetEnt = -1;
		{
			int w;
			for ( w = 0; w < WP_NUM_WEAPONS; w++ ) {
				bs->weaponBias[w] = RWA_CRand();
			}
		}
		RWA_ClearGoal( bs );
		if ( !bs->saidStart && level.warmupTime == 0 ) {
			bs->saidStart = qtrue;
			RWA_ChatEvent( bs, RWA_CHAT_START, -1 );
		}
	}

	VectorCopy( cl->ps.origin, bs->origin );
	VectorCopy( cl->ps.origin, bs->eye );
	bs->eye[2] += cl->ps.viewheight;
	VectorCopy( cl->ps.velocity, bs->velocity );
	bs->onGround = ( cl->ps.groundEntityNum != ENTITYNUM_NONE ) ? qtrue : qfalse;
	bs->areanum = RWA_AreaForPoint( bs->origin );
	if ( !bs->loiterSince ) {
		RWA_LoiterReset( bs );	// RWA: fresh spawn: start the anti-loiter tracker here
	}

	RWA_TrackAccuracy( bs );
	RWA_SenseThink( bs );
	RWA_SelectEnemy( bs );
	if ( bs->enemyVisible ) {
		bs->cntEngaged++;	// RWA: bot_report counter
	}
	RWA_ChooseWeapon( bs );
	RWA_GoalThink( bs );
	RWA_MoveThink( bs );
	RWA_AimThink( bs );
	RWA_UseHoldable( bs );
	RWA_ChatThink( bs );
}

/*
RWA_BotFrame: every server frame: smooth the view, final fire decision and
movement, then hand the usercmd to the server
*/
static void RWA_BotFrame( rwaBot_t *bs, int time, float dt ) {
	gentity_t	*ent;
	gclient_t	*cl;
	usercmd_t	ucmd;
	int			j;

	ent = &g_entities[bs->client];
	cl = ent->client;
	memset( &ucmd, 0, sizeof( ucmd ) );
	ucmd.serverTime = time;

	if ( !level.intermissiontime && cl->sess.sessionTeam != TEAM_SPECTATOR ) {
		if ( !RWA_IsAlive( ent ) ) {
			// RWA: tap fire to respawn
			bs->respawnToggle ^= 1;
			if ( bs->respawnToggle && cl->ps.pm_type == PM_DEAD ) {
				ucmd.buttons |= BUTTON_ATTACK;
			}
		} else {
			// RWA: the server's view is the truth (teleports, spawns, pitch clamps)
			VectorCopy( cl->ps.viewangles, bs->viewangles );
			RWA_AimFrame( bs, dt );
			RWA_MoveFrame( bs, &ucmd, dt );
			if ( bs->wantFire || bs->moveAttack ) {
				ucmd.buttons |= BUTTON_ATTACK;
			}
			if ( bs->holdUse ) {
				ucmd.buttons |= BUTTON_USE_HOLDABLE;
			}
			if ( bs->weapon > WP_NONE && bs->weapon < WP_NUM_WEAPONS && RWA_HasWeapon( bs, bs->weapon ) ) {
				ucmd.weapon = bs->weapon;
			} else {
				ucmd.weapon = cl->ps.weapon;
			}
		}
	}
	if ( bs->chatAt && !bot_fastchat.integer && ( ucmd.buttons & BUTTON_ATTACK ) == 0
		&& !bs->enemyVisible && !RWA_IsFlagCarrier( bs->client ) ) {
		ucmd.buttons |= BUTTON_TALK;	// RWA: typing balloon while composing
	}
	for ( j = 0; j < 3; j++ ) {
		ucmd.angles[j] = ANGLE2SHORT( bs->viewangles[j] ) - cl->ps.delta_angles[j];
	}
	bs->lastucmd = ucmd;
	trap_BotUserCommand( bs->client, &ucmd );
}

int BotAIStartFrame( int time ) {
	int		i, elapsed, thinktime;
	rwaBot_t *bs;

	G_CheckBotSpawn();

	trap_Cvar_Update( &bot_thinktime );
	trap_Cvar_Update( &bot_nochat );
	trap_Cvar_Update( &bot_fastchat );
	trap_Cvar_Update( &bot_rocketjump );
	trap_Cvar_Update( &bot_grapple );
	trap_Cvar_Update( &bot_pause );
	trap_Cvar_Update( &bot_report );

	if ( bot_thinktime.integer > 200 ) {
		trap_Cvar_Set( "bot_thinktime", "200" );
	} else if ( bot_thinktime.integer < 50 ) {
		trap_Cvar_Set( "bot_thinktime", "50" );
	}
	elapsed = time - rwaFrameTime;
	if ( elapsed < 0 || elapsed > 1000 ) {
		elapsed = 0;
	}
	rwaFrameTime = time;
	thinktime = bot_thinktime.integer;
	if ( thinktime < 50 ) {
		thinktime = 50;
	}

	if ( bot_pause.integer ) {
		for ( i = 0; i < MAX_CLIENTS; i++ ) {
			bs = rwaBots[i];
			if ( !bs || !bs->inuse || g_entities[i].client->pers.connected != CON_CONNECTED ) {
				continue;
			}
			bs->lastucmd.forwardmove = bs->lastucmd.rightmove = bs->lastucmd.upmove = 0;
			bs->lastucmd.buttons = 0;
			bs->lastucmd.serverTime = time;
			trap_BotUserCommand( i, &bs->lastucmd );
		}
		return qtrue;
	}

	// RWA: botlib (AAS entity links, movers) runs at the think rate
	// RWA: the botlib frame also finishes loading the AAS of a new map
	rwaLibResidual += elapsed;
	if ( rwaLibResidual >= thinktime || !trap_AAS_Initialized() ) {
		rwaLibResidual %= thinktime;
		trap_BotLibStartFrame( (float)time / 1000.0f );
		if ( !trap_AAS_Initialized() ) {
			return qfalse;
		}
		RWA_UpdateBotlibEntities();
	}

	// RWA: items settle onto the floor a few frames after the map starts:
	// learn the item and objective spots once they have
	if ( !rwaLevel.lastItemRefresh && level.time > level.startTime + 1000 ) {
		RWA_LevelItemsInit();
		RWA_TeamLevelInit();
		rwaLevel.lastItemRefresh = level.time;
		for ( i = 0; i < MAX_CLIENTS; i++ ) {
			if ( rwaBots[i] && rwaBots[i]->inuse ) {
				RWA_ClearGoal( rwaBots[i] );
			}
		}
	}

	// RWA: noises are collected every frame so short events are not missed
	RWA_SenseFrame();

	for ( i = 0; i < MAX_CLIENTS; i++ ) {
		bs = rwaBots[i];
		if ( !bs || !bs->inuse ) {
			continue;
		}
		if ( g_entities[i].client->pers.connected != CON_CONNECTED ) {
			continue;
		}
		bs->thinkResidual += elapsed;
		if ( bs->thinkResidual >= thinktime ) {
			bs->thinkResidual -= thinktime;
			if ( bs->thinkResidual > thinktime ) {
				bs->thinkResidual = 0;
			}
			RWA_BotThink( bs, (float)thinktime / 1000.0f );
		}
		RWA_BotFrame( bs, time, (float)elapsed / 1000.0f );
	}
	if ( bot_report.integer ) {
		trap_Cvar_Set( "bot_report", "0" );
		for ( i = 0; i < MAX_CLIENTS; i++ ) {
			bs = rwaBots[i];
			if ( !bs || !bs->inuse ) {
				continue;
			}
			G_Printf( "bot %2d skill %d role %d goal %d enemy %d weapon %d speed %d sj %d dodge %d stuck %d timed %d wsw %d acc %d/%d hunt %d eng %d mg %d/%d lg %d/%d rl %d/%d rg %d/%d\n",	// RWA: + hunt / eng / per-weapon hits
				i, bs->skill, bs->role, bs->goalType, bs->enemy, bs->weapon,
				(int)VectorLength( g_entities[i].client->ps.velocity ), bs->cntStrafeJump, bs->cntDodge,
				bs->cntStuck, bs->cntTimed, bs->cntWeapon,
				g_entities[i].client->accuracy_hits, g_entities[i].client->accuracy_shots,
				bs->cntHunt, bs->cntEngaged / 10,
				g_entities[i].client->rwaStats.hits[WP_MACHINEGUN], g_entities[i].client->rwaStats.shots[WP_MACHINEGUN],
				g_entities[i].client->rwaStats.hits[WP_LIGHTNING], g_entities[i].client->rwaStats.shots[WP_LIGHTNING],
				g_entities[i].client->rwaStats.hits[WP_ROCKET_LAUNCHER], g_entities[i].client->rwaStats.shots[WP_ROCKET_LAUNCHER],
				g_entities[i].client->rwaStats.hits[WP_RAILGUN], g_entities[i].client->rwaStats.shots[WP_RAILGUN] );	// RWA: engaged seconds at the 100 ms think
		}
	}
	return qtrue;
}
