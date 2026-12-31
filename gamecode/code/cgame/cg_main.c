// Copyright (C) 1999-2000 Id Software, Inc.
//
// cg_main.c -- initialization and primary entry point for cgame
#include "cg_local.h"
#include "cg_help.h"	// RWA: cnq3-style cgame help text
#include "../game/bg_help.h"	// RWA: game help, shared so dedicated-server clients see it


int enemyModelModificationCount  = -1;
int	enemyColorsModificationCount = -1;
int teamModelModificationCount  = -1;
int	teamColorsModificationCount = -1;
//static int crosshairColorModificationCount = -1;
int cg_playback_follow;

void CG_Init( int serverMessageNum, int serverCommandSequence, int clientNum );
void CG_Shutdown( void );

// extension interface
qboolean intShaderTime = qfalse;
qboolean linearLight = qfalse;

#ifdef Q3_VM
qboolean (*trap_GetValue)( char *value, int valueSize, const char *key );
void (*trap_R_AddRefEntityToScene2)( const refEntity_t *re );
void (*trap_R_AddLinearLightToScene)( const vec3_t start, const vec3_t end, float intensity, float r, float g, float b );
void (*trap_Cvar_SetHelp)( const char *var_name, const char *help );	// RWA
void (*trap_Cmd_SetHelp)( const char *cmd_name, const char *help );	// RWA
#else
int dll_com_trapGetValue;
int dll_trap_R_AddRefEntityToScene2;
int dll_trap_R_AddLinearLightToScene;
int dll_trap_Cvar_SetHelp;	// RWA
int dll_trap_Cmd_SetHelp;	// RWA
#endif

/*
================
vmMain

This is the only way control passes into the module.
This must be the very first function compiled into the .q3vm file
================
*/
DLLEXPORT intptr_t vmMain( int command, int arg0, int arg1, int arg2 ) {

	switch ( command ) {
	case CG_INIT:
		CG_Init( arg0, arg1, arg2 );
		return 0;
	case CG_SHUTDOWN:
		CG_Shutdown();
		return 0;
	case CG_CONSOLE_COMMAND:
		return CG_ConsoleCommand();
	case CG_DRAW_ACTIVE_FRAME:
		CG_DrawActiveFrame( arg0, arg1, arg2 );
		return 0;
	case CG_CROSSHAIR_PLAYER:
		return CG_CrosshairPlayer();
	case CG_LAST_ATTACKER:
		return CG_LastAttacker();
	case CG_KEY_EVENT:
		CG_KeyEvent(arg0, arg1);
		return 0;
	case CG_MOUSE_EVENT:
		CG_MouseEvent(arg0, arg1);
		return 0;
	case CG_EVENT_HANDLING:
		CG_EventHandling(arg0);
		return 0;
	default:
		CG_Error( "vmMain: unknown command %i", command );
		break;
	}
	return -1;
}


cg_t				cg;
cgs_t				cgs;
centity_t			cg_entities[MAX_GENTITIES];
weaponInfo_t		cg_weapons[MAX_WEAPONS];
itemInfo_t			cg_items[MAX_ITEMS];

#define DECLARE_CG_CVAR
	#include "cg_cvar.h"
#undef DECLARE_CG_CVAR

typedef struct {
	vmCvar_t	*vmCvar;
	const char	*cvarName;
	const char	*defaultString;
	const int	cvarFlags;
} cvarTable_t;

static const cvarTable_t cvarTable[] = {

#define CG_CVAR_LIST
	#include "cg_cvar.h"
#undef CG_CVAR_LIST

};


/*
=================
CG_RegisterCvars
=================
*/
void CG_RegisterCvars( void ) {
	int			i;
	const cvarTable_t	*cv;
	char		var[MAX_TOKEN_CHARS];

	for ( i = 0, cv = cvarTable ; i < ARRAY_LEN( cvarTable ) ; i++, cv++ ) {
		trap_Cvar_Register( cv->vmCvar, cv->cvarName,
			cv->defaultString, cv->cvarFlags );
	}

	// see if we are also running the server on this machine
	trap_Cvar_VariableStringBuffer( "sv_running", var, sizeof( var ) );
	cgs.localServer = atoi( var );

	enemyModelModificationCount = cg_enemyModel.modificationCount;
	enemyColorsModificationCount = cg_enemyColors.modificationCount;
	teamModelModificationCount = cg_teamModel.modificationCount;
	teamColorsModificationCount = cg_teamColors.modificationCount;


	trap_Cvar_Register(NULL, "model", DEFAULT_MODEL, CVAR_USERINFO | CVAR_ARCHIVE );
	trap_Cvar_Register(NULL, "headmodel", DEFAULT_MODEL, CVAR_USERINFO | CVAR_ARCHIVE );
	//trap_Cvar_Register(NULL, "team_model", DEFAULT_TEAM_MODEL, CVAR_USERINFO | CVAR_ARCHIVE );
	//trap_Cvar_Register(NULL, "team_headmodel", DEFAULT_TEAM_HEAD, CVAR_USERINFO | CVAR_ARCHIVE );

	// RWA: register cgame cvar help via engine hook
	if ( trap_Cvar_SetHelp ) {
		static const struct { const char *name; const char *help; } cgCvarHelp[] = {
			{ "cg_fov", help_cg_fov },
			{ "cg_fovAdjust", help_cg_fovAdjust },
			{ "cg_zoomfov", help_cg_zoomfov },
			{ "cg_drawGun", help_cg_drawGun },
			{ "cg_autoswitch", help_cg_autoswitch },
			{ "cg_trueShotgun", help_cg_trueShotgun },
			{ "cg_muzzleFlash", help_cg_muzzleFlash },
			{ "cg_lightningStyle", help_cg_lightningStyle },
			{ "cg_bubbleTrail", help_cg_bubbleTrail },
			{ "cg_smoke_SG", help_cg_smoke_SG },
			{ "cg_smokeRadius_RL", help_cg_smokeRadius_RL },
			{ "cg_smokeRadius_GL", help_cg_smokeRadius_GL },
			{ "cg_railTrailTime", help_cg_railTrailTime },
			{ "cg_railTrailRadius", help_cg_railTrailRadius },
			{ "cg_oldRail", help_cg_oldRail },
			{ "cg_oldRocket", help_cg_oldRocket },
			{ "cg_oldPlasma", help_cg_oldPlasma },
			{ "cg_trueLightning", help_cg_trueLightning },
			{ "cg_gunX", help_cg_gunX },
			{ "cg_gunY", help_cg_gunY },
			{ "cg_gunZ", help_cg_gunZ },
			{ "cg_brassTime", help_cg_brassTime },
			{ "cg_bob", help_cg_bob },
			{ "cg_kickScale", help_cg_kickScale },
			{ "cg_screenDamageAlpha", help_cg_screenDamageAlpha },
			{ "cg_screenDamageAlphaTeam", help_cg_screenDamageAlphaTeam },
			{ "cg_draw2D", help_cg_draw2D },
			{ "cg_drawStatus", help_cg_drawStatus },
			{ "cg_drawTimer", help_cg_drawTimer },
			{ "cg_drawFPS", help_cg_drawFPS },
			{ "cg_drawSpeed", help_cg_drawSpeed },
			{ "cg_drawSnapshot", help_cg_drawSnapshot },
			{ "cg_draw3dIcons", help_cg_draw3dIcons },
			{ "cg_drawIcons", help_cg_drawIcons },
			{ "cg_drawAmmoWarning", help_cg_drawAmmoWarning },
			{ "cg_drawWeaponSelect", help_cg_drawWeaponSelect },
			{ "cg_drawCrosshair", help_cg_drawCrosshair },
			{ "cg_drawCrosshairNames", help_cg_drawCrosshairNames },
			{ "cg_crosshairColor", help_cg_crosshairColor },
			{ "cg_crosshairSize", help_cg_crosshairSize },
			{ "cg_crosshairHealth", help_cg_crosshairHealth },
			{ "cg_crosshairX", help_cg_crosshairX },
			{ "cg_crosshairY", help_cg_crosshairY },
			{ "cg_drawRewards", help_cg_drawRewards },
			{ "cg_drawRewardsRowSize", help_cg_drawRewardsRowSize },
			{ "cg_wstatsTime", help_cg_wstatsTime },
			{ "cg_lagometer", help_cg_lagometer },
			{ "cg_drawTeamOverlay", help_cg_drawTeamOverlay },
			{ "cg_drawHudscore", help_cg_drawHudscore },
			{ "cg_drawCenterPrint", help_cg_drawCenterPrint },
			{ "cg_chatTime", help_cg_chatTime },
			{ "cg_chatHeight", help_cg_chatHeight },
			{ "cg_chatPosition", help_cg_chatPosition },
			{ "cg_teamChatTime", help_cg_teamChatTime },
			{ "cg_teamChatHeight", help_cg_teamChatHeight },
			{ "cg_teamChatsOnly", help_cg_teamChatsOnly },
			{ "cg_scorePlums", help_cg_scorePlums },
			{ "cg_autoHop", help_cg_autoHop },
			{ "shortName", help_shortName },
			{ "clan", help_clan },
			{ "cg_hitBeep", help_cg_hitBeep },
			{ "cg_killBeep", help_cg_killBeep },
			{ "s_ambient", help_s_ambient },
			{ "cg_enemyModel", help_cg_enemyModel },
			{ "cg_enemyColors", help_cg_enemyColors },
			{ "cg_teamModel", help_cg_teamModel },
			{ "cg_teamColors", help_cg_teamColors },
			{ "cg_deadBodyDarken", help_cg_deadBodyDarken },
			{ "cg_simpleItems", help_cg_simpleItems },
			{ "cg_marks", help_cg_marks },
			{ "cg_gibs", help_cg_gibs },
			{ "cg_shadows", help_cg_shadows },
			{ "cg_noTaunt", help_cg_noTaunt },
			{ "cg_noProjectileTrail", help_cg_noProjectileTrail },
			{ "cg_autoAction", help_cg_autoAction },
			{ "cg_followKiller", help_cg_followKiller },
			{ "cg_deferPlayers", help_cg_deferPlayers },
			{ "cg_predictItems", help_cg_predictItems },
			{ "cg_predictTeleport", help_cg_predictTeleport },
			{ "cg_delag", help_cg_delag },
			{ "cg_projectileNudge", help_cg_projectileNudge },
			{ "cg_smoothClients", help_cg_smoothClients },
			{ "cg_thirdPerson", help_cg_thirdPerson }
		};
		for ( i = 0; i < (int)ARRAY_LEN( cgCvarHelp ); i++ ) {
			trap_Cvar_SetHelp( cgCvarHelp[i].name, cgCvarHelp[i].help );
		}
	}

	// RWA: game cvar help is registered by the game module, which a client on a
	// dedicated server does not run. Register the same table here.
	if ( trap_Cvar_SetHelp ) {
		for ( i = 0; i < (int)ARRAY_LEN( rwaGameCvarHelp ); i++ ) {
			trap_Cvar_SetHelp( rwaGameCvarHelp[i].name, rwaGameCvarHelp[i].help );
		}
	}
}


/*																																			
===================
CG_ForceModelChange
===================
*/
void CG_ForceModelChange( void ) {
	const char *clientInfo;
	int	i;

	for ( i = 0 ; i < MAX_CLIENTS ; i++ ) {
		clientInfo = CG_ConfigString( CS_PLAYERS + i );
		if ( !clientInfo[0] ) {
			continue;
		}
		CG_NewClientInfo( i );
	}
}

/*
===================
CG_UpdateCrosshairColor
===================
*/
/*static void CG_UpdateCrosshairColor( void ) {
	const char	*s = cg_crosshairColor.string;
	int			i;

	if ( s[0] == '#' ) {
		s++;
	} else if ( s[0] == '0' && s[1] == 'x' ) {
		s += 2;
	}

	for ( i = 0; i < 4; i++ ) {
		byte	val = 0;
		char	ch = *s++;

		if ( isdigit( ch ) )
			val += ch - '0';
		else if ( 'a' <= ch && ch <= 'f' )
			val += ch - 'a' + 10;
		else if ( 'A' <= ch && ch <= 'F' )
			val += ch - 'A' + 10;
		else
			break;

		val *= 16;
		ch = *s++;

		if ( isdigit( ch ) )
			val += ch - '0';
		else if ( 'a' <= ch && ch <= 'f' )
			val += ch - 'a' + 10;
		else if ( 'A' <= ch && ch <= 'F' )
			val += ch - 'A' + 10;
		else
			break;

		cgs.crosshairColor[i] = val * (1.0f / 255.0f);
	}

	if ( i == 3 )
		cgs.crosshairColor[3] = 1.0f;	// no alpha specified, default to 1
	else if ( i != 4 )
		cgs.crosshairColor[3] = 0.0f;	// alpha 0 means use original method
}*/


/*
=================
CG_UpdateCvars
=================
*/
void CG_UpdateCvars( void ) {
	int			i;
	const cvarTable_t	*cv;

	for ( i = 0, cv = cvarTable ; i < ARRAY_LEN( cvarTable ) ; i++, cv++ ) {
		trap_Cvar_Update( cv->vmCvar );
	}

	// check for modications here

	// If team overlay is on, ask for updates from the server.  If its off,
	// let the server know so we don't receive it
	if ( drawTeamOverlayModificationCount != cg_drawTeamOverlay.modificationCount ) {
		drawTeamOverlayModificationCount = cg_drawTeamOverlay.modificationCount;
#if 0
		if ( cg_drawTeamOverlay.integer > 0 ) {
			trap_Cvar_Set( "teamoverlay", "1" );
		} else {
			trap_Cvar_Set( "teamoverlay", "0" );
		}
#endif
		// FIXME E3 HACK
		trap_Cvar_Set( "teamoverlay", "1" );
	}

	// if model changed
	if ( enemyModelModificationCount != cg_enemyModel.modificationCount	// RWA: cg_forceModel removed
		|| enemyColorsModificationCount != cg_enemyColors.modificationCount
		|| teamModelModificationCount != cg_teamModel.modificationCount
		|| teamColorsModificationCount != cg_teamColors.modificationCount ) {

		enemyModelModificationCount = cg_enemyModel.modificationCount;
		enemyColorsModificationCount = cg_enemyColors.modificationCount;
		teamModelModificationCount = cg_teamModel.modificationCount;
		teamColorsModificationCount = cg_teamColors.modificationCount;

		CG_ForceModelChange();
	}
	/*if ( crosshairColorModificationCount != cg_crosshairColor.modificationCount ) {
		crosshairColorModificationCount = cg_crosshairColor.modificationCount;
		CG_UpdateCrosshairColor();
	}*/
}


int CG_CrosshairPlayer( void ) {
	if ( cg.time > ( cg.crosshairClientTime + 1000 ) ) {
		return -1;
	}
	return cg.crosshairClientNum;
}

int CG_LastAttacker( void ) {
	if ( !cg.attackerTime ) {
		return -1;
	}
	return cg.snap->ps.persistant[PERS_ATTACKER];
}

void QDECL CG_Printf( const char *msg, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start (argptr, msg);
	ED_vsprintf (text, msg, argptr);
	va_end (argptr);

	trap_Print( text );
}

void QDECL CG_Error( const char *msg, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start (argptr, msg);
	ED_vsprintf (text, msg, argptr);
	va_end (argptr);

	trap_Error( text );
}

#ifndef CGAME_HARD_LINKED
// this is only here so the functions in q_shared.c and bg_*.c can link (FIXME)

void QDECL Com_Error( int level, const char *error, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start (argptr, error);
	ED_vsprintf (text, error, argptr);
	va_end (argptr);

	trap_Error( text );
}

void QDECL Com_Printf( const char *msg, ... ) {
	va_list		argptr;
	char		text[1024];

	va_start (argptr, msg);
	ED_vsprintf (text, msg, argptr);
	va_end (argptr);

	trap_Print( text );
}

#endif

/*
================
CG_Argv
================
*/
const char *CG_Argv( int arg ) 
{
	static char	buffer[ 2 ][ MAX_STRING_CHARS ];
	static int index = 0;

	index ^= 1;
	trap_Argv( arg, buffer[ index ], sizeof( buffer[ 0 ] ) );

	return buffer[ index ];
}


//========================================================================

/*
=================
CG_RegisterItemSounds

The server says this item is used on this level
=================
*/
static void CG_RegisterItemSounds( int itemNum ) {
	gitem_t			*item;
	char			data[MAX_QPATH];
	const char		*s, *start;
	int				len;

	item = &bg_itemlist[ itemNum ];

	if( item->pickup_sound ) {
		trap_S_RegisterSound( item->pickup_sound, qfalse );
	}

	// parse the space seperated precache string for other media
	s = item->sounds;
	if (!s || !s[0])
		return;

	while (*s) {
		start = s;
		while (*s && *s != ' ') {
			s++;
		}

		len = s-start;
		if (len >= MAX_QPATH || len < 5) {
			CG_Error( "PrecacheItem: %s has bad precache string", 
				item->classname);
			return;
		}
		memcpy (data, start, len);
		data[len] = 0;
		if ( *s ) {
			s++;
		}

		if ( !strcmp(data+len-3, "wav" )) {
			trap_S_RegisterSound( data, qfalse );
		}
	}
}


/*
=================
CG_RegisterOptionalRoundSound

RWA: use the recorded round announcer line if the file exists, otherwise
the fallback. No placeholder files are shipped.
=================
*/
static sfxHandle_t CG_RegisterOptionalRoundSound( const char *file, sfxHandle_t fallback ) {
	fileHandle_t	f;
	int				len;
	sfxHandle_t		sound;

	f = FS_INVALID_HANDLE;
	len = trap_FS_FOpenFile( file, &f, FS_READ );
	if ( f != FS_INVALID_HANDLE ) {
		trap_FS_FCloseFile( f );
		if ( len > 0 ) {
			sound = trap_S_RegisterSound( file, qtrue );
			if ( sound ) {
				return sound;
			}
		}
	}
	return fallback;
}

/*
=================
CG_RegisterSounds

called during a precache command
=================
*/
static void CG_RegisterSounds( void ) {
	int		i;
	char	items[MAX_ITEMS+1];
	char	name[MAX_QPATH];
	const char	*soundName;


	cgs.media.oneMinuteSound = trap_S_RegisterSound( "sound/feedback/1_minute.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.fiveMinuteSound = trap_S_RegisterSound( "sound/feedback/5_minute.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.suddenDeathSound = trap_S_RegisterSound( "sound/feedback/sudden_death.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.oneFragSound = trap_S_RegisterSound( "sound/feedback/1_frag.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.twoFragSound = trap_S_RegisterSound( "sound/feedback/2_frags.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.threeFragSound = trap_S_RegisterSound( "sound/feedback/3_frags.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.count3Sound = trap_S_RegisterSound( "sound/feedback/three.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.count2Sound = trap_S_RegisterSound( "sound/feedback/two.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.count1Sound = trap_S_RegisterSound( "sound/feedback/one.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.countFightSound = trap_S_RegisterSound( "sound/feedback/fight.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.countPrepareSound = trap_S_RegisterSound( "sound/feedback/prepare.wav", qtrue );	// RWA: Pew Pew Productions announcer
#ifdef MISSIONPACK
	cgs.media.countPrepareTeamSound = trap_S_RegisterSound( "sound/feedback/prepare_team.wav", qtrue );
#endif

	if ( cgs.gametype >= GT_TEAM || cg_buildScript.integer ) {

		cgs.media.captureAwardSound = trap_S_RegisterSound( "sound/teamplay/flagcapture_yourteam.wav", qtrue );
		cgs.media.redLeadsSound = trap_S_RegisterSound( "sound/feedback/redleads.wav", qtrue );	// RWA: Pew Pew Productions announcer
		cgs.media.blueLeadsSound = trap_S_RegisterSound( "sound/feedback/blueleads.wav", qtrue );	// RWA: Pew Pew Productions announcer
		cgs.media.teamsTiedSound = trap_S_RegisterSound( "sound/feedback/teamstied.wav", qtrue );	// RWA: Pew Pew Productions announcer
		cgs.media.hitTeamSound = trap_S_RegisterSound( "sound/feedback/hit_teammate.wav", qtrue );

		cgs.media.redScoredSound = trap_S_RegisterSound( "sound/teamplay/voc_red_scores.wav", qtrue );	// RWA: Pew Pew Productions announcer
		cgs.media.blueScoredSound = trap_S_RegisterSound( "sound/teamplay/voc_blue_scores.wav", qtrue );	// RWA: Pew Pew Productions announcer

		cgs.media.captureYourTeamSound = trap_S_RegisterSound( "sound/teamplay/flagcapture_yourteam.wav", qtrue );
		cgs.media.captureOpponentSound = trap_S_RegisterSound( "sound/teamplay/flagcapture_opponent.wav", qtrue );

		cgs.media.returnYourTeamSound = trap_S_RegisterSound( "sound/teamplay/flagreturn_yourteam.wav", qtrue );
		cgs.media.returnOpponentSound = trap_S_RegisterSound( "sound/teamplay/flagreturn_opponent.wav", qtrue );

		cgs.media.takenYourTeamSound = trap_S_RegisterSound( "sound/teamplay/flagtaken_yourteam.wav", qtrue );
		cgs.media.takenOpponentSound = trap_S_RegisterSound( "sound/teamplay/flagtaken_opponent.wav", qtrue );

		if ( cgs.gametype == GT_CTF || cg_buildScript.integer ) {
			cgs.media.redFlagReturnedSound = trap_S_RegisterSound( "sound/teamplay/voc_red_returned.wav", qtrue );	// RWA: Pew Pew Productions announcer
			cgs.media.blueFlagReturnedSound = trap_S_RegisterSound( "sound/teamplay/voc_blue_returned.wav", qtrue );	// RWA: Pew Pew Productions announcer
			cgs.media.enemyTookYourFlagSound = trap_S_RegisterSound( "sound/teamplay/voc_enemy_flag.wav", qtrue );	// RWA: Pew Pew Productions announcer
			cgs.media.yourTeamTookEnemyFlagSound = trap_S_RegisterSound( "sound/teamplay/voc_team_flag.wav", qtrue );	// RWA: Pew Pew Productions announcer
		}

#ifdef MISSIONPACK
		if ( cgs.gametype == GT_1FCTF || cg_buildScript.integer ) {
			// FIXME: get a replacement for this sound ?
			cgs.media.neutralFlagReturnedSound = trap_S_RegisterSound( "sound/teamplay/flagreturn_opponent.wav", qtrue );
			cgs.media.yourTeamTookTheFlagSound = trap_S_RegisterSound( "sound/teamplay/voc_team_1flag.wav", qtrue );	// RWA: Pew Pew Productions announcer
			cgs.media.enemyTookTheFlagSound = trap_S_RegisterSound( "sound/teamplay/voc_enemy_1flag.wav", qtrue );	// RWA: Pew Pew Productions announcer
		}

		if ( cgs.gametype == GT_1FCTF || cgs.gametype == GT_CTF || cg_buildScript.integer ) {
			cgs.media.youHaveFlagSound = trap_S_RegisterSound( "sound/teamplay/voc_you_flag.wav", qtrue );	// RWA: Pew Pew Productions announcer
			cgs.media.holyShitSound = trap_S_RegisterSound("sound/feedback/voc_holyshit.wav", qtrue);	// RWA: Pew Pew Productions announcer
		}

		if ( cgs.gametype == GT_OBELISK || cg_buildScript.integer ) {
			cgs.media.yourBaseIsUnderAttackSound = trap_S_RegisterSound( "sound/teamplay/voc_base_attack.wav", qtrue );	// RWA: Pew Pew Productions announcer
		}
		cgs.media.neutralFlagReturnedSound = trap_S_RegisterSound( "sound/teamplay/flagreturn_opponent.wav", qtrue );
#else
		cgs.media.youHaveFlagSound = trap_S_RegisterSound( "sound/teamplay/voc_you_flag.wav", qtrue );	// RWA: Pew Pew Productions announcer
		cgs.media.holyShitSound = trap_S_RegisterSound("sound/feedback/voc_holyshit.wav", qtrue);	// RWA: Pew Pew Productions announcer
		cgs.media.yourTeamTookTheFlagSound = trap_S_RegisterSound( "sound/teamplay/voc_team_1flag.wav", qtrue );	// RWA: Pew Pew Productions announcer
		cgs.media.enemyTookTheFlagSound = trap_S_RegisterSound( "sound/teamplay/voc_enemy_1flag.wav", qtrue );	// RWA: Pew Pew Productions announcer
#endif
	}

	cgs.media.tracerSound = trap_S_RegisterSound( "sound/weapons/machinegun/buletby1.wav", qfalse );
	cgs.media.selectSound = trap_S_RegisterSound( "sound/weapons/change.wav", qfalse );
	cgs.media.wearOffSound = trap_S_RegisterSound( "sound/items/wearoff.wav", qfalse );
	cgs.media.useNothingSound = trap_S_RegisterSound( "sound/items/use_nothing.wav", qfalse );
	cgs.media.gibSound = trap_S_RegisterSound( "sound/player/gibsplt1.wav", qfalse );
	cgs.media.gibSparkSound = trap_S_RegisterSound( "sound/player/gibspark.wav", qfalse );	// RWA: cg_gibs 2 zap
	cgs.media.gibBounce1Sound = trap_S_RegisterSound( "sound/player/gibimp1.wav", qfalse );
	cgs.media.gibBounce2Sound = trap_S_RegisterSound( "sound/player/gibimp2.wav", qfalse );
	cgs.media.gibBounce3Sound = trap_S_RegisterSound( "sound/player/gibimp3.wav", qfalse );

#ifdef MISSIONPACK
	cgs.media.useInvulnerabilitySound = trap_S_RegisterSound( "sound/items/invul_activate.wav", qfalse );
	cgs.media.invulnerabilityImpactSound1 = trap_S_RegisterSound( "sound/items/invul_impact_01.wav", qfalse );
	cgs.media.invulnerabilityImpactSound2 = trap_S_RegisterSound( "sound/items/invul_impact_02.wav", qfalse );
	cgs.media.invulnerabilityImpactSound3 = trap_S_RegisterSound( "sound/items/invul_impact_03.wav", qfalse );
	cgs.media.invulnerabilityJuicedSound = trap_S_RegisterSound( "sound/items/invul_juiced.wav", qfalse );
	cgs.media.obeliskHitSound1 = trap_S_RegisterSound( "sound/items/obelisk_hit_01.wav", qfalse );
	cgs.media.obeliskHitSound2 = trap_S_RegisterSound( "sound/items/obelisk_hit_02.wav", qfalse );
	cgs.media.obeliskHitSound3 = trap_S_RegisterSound( "sound/items/obelisk_hit_03.wav", qfalse );
	cgs.media.obeliskRespawnSound = trap_S_RegisterSound( "sound/items/obelisk_respawn.wav", qfalse );

	cgs.media.ammoregenSound = trap_S_RegisterSound("sound/items/cl_ammoregen.wav", qfalse);
	cgs.media.doublerSound = trap_S_RegisterSound("sound/items/cl_doubler.wav", qfalse);
	cgs.media.guardSound = trap_S_RegisterSound("sound/items/cl_guard.wav", qfalse);
	cgs.media.scoutSound = trap_S_RegisterSound("sound/items/cl_scout.wav", qfalse);
#endif

	cgs.media.teleInSound = trap_S_RegisterSound( "sound/world/telein.wav", qfalse );
	cgs.media.teleOutSound = trap_S_RegisterSound( "sound/world/teleout.wav", qfalse );
	cgs.media.teleShotSound = trap_S_RegisterSound( "sound/world/teleshot.wav", qfalse );	// RWA: Ratmod missile teleport sound
	cgs.media.respawnSound = trap_S_RegisterSound( "sound/items/respawn1.wav", qfalse );

	cgs.media.noAmmoSound = trap_S_RegisterSound( "sound/weapons/noammo.wav", qfalse );

	cgs.media.talkSound = trap_S_RegisterSound( "sound/player/talk.wav", qfalse );
	cgs.media.landSound = trap_S_RegisterSound( "sound/player/land1.wav", qfalse);

	// RWA: hit beeps (cg_hitBeep) and kill beeps (cg_killBeep), RWA's own sounds
	cgs.media.hitBeepSingle = trap_S_RegisterSound( "sound/feedback/hitbeep.wav", qfalse );	// RWA
	cgs.media.hitBeep[0] = trap_S_RegisterSound( "sound/feedback/hitbeep1.wav", qfalse );	// RWA: 25 damage or less
	cgs.media.hitBeep[1] = trap_S_RegisterSound( "sound/feedback/hitbeep2.wav", qfalse );	// RWA: more than 25
	cgs.media.hitBeep[2] = trap_S_RegisterSound( "sound/feedback/hitbeep3.wav", qfalse );	// RWA: more than 50
	cgs.media.hitBeep[3] = trap_S_RegisterSound( "sound/feedback/hitbeep4.wav", qfalse );	// RWA: more than 75
	cgs.media.killBeep[0] = trap_S_RegisterSound( "sound/feedback/killbeep_ding.wav", qfalse );	// RWA
	cgs.media.killBeep[1] = trap_S_RegisterSound( "sound/feedback/killbeep_chaching.wav", qfalse );	// RWA
	cgs.media.killBeep[2] = trap_S_RegisterSound( "sound/feedback/killbeep_gong.wav", qfalse );	// RWA
	cgs.media.killBeep[3] = trap_S_RegisterSound( "sound/feedback/killbeep_rimshot.wav", qfalse );	// RWA

	cgs.media.impressiveSound = trap_S_RegisterSound( "sound/feedback/impressive.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.excellentSound = trap_S_RegisterSound( "sound/feedback/excellent.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.deniedSound = trap_S_RegisterSound( "sound/feedback/denied.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.humiliationSound = trap_S_RegisterSound( "sound/feedback/humiliation.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.assistSound = trap_S_RegisterSound( "sound/feedback/assist.wav", qtrue );	// RWA: Pew Pew Productions announcer
	cgs.media.defendSound = trap_S_RegisterSound( "sound/feedback/defense.wav", qtrue );	// RWA: Pew Pew Productions announcer
#ifdef MISSIONPACK
	cgs.media.firstImpressiveSound = trap_S_RegisterSound( "sound/feedback/first_impressive.wav", qtrue );
	cgs.media.firstExcellentSound = trap_S_RegisterSound( "sound/feedback/first_excellent.wav", qtrue );
	cgs.media.firstHumiliationSound = trap_S_RegisterSound( "sound/feedback/first_gauntlet.wav", qtrue );
#endif

	cgs.media.takenLeadSound = trap_S_RegisterSound( "sound/feedback/takenlead.wav", qtrue);	// RWA: Pew Pew Productions announcer
	cgs.media.tiedLeadSound = trap_S_RegisterSound( "sound/feedback/tiedlead.wav", qtrue);	// RWA: Pew Pew Productions announcer
	cgs.media.lostLeadSound = trap_S_RegisterSound( "sound/feedback/lostlead.wav", qtrue);	// RWA: Pew Pew Productions announcer

#ifdef MISSIONPACK
	cgs.media.voteNow = trap_S_RegisterSound( "sound/feedback/vote_now.wav", qtrue);	// RWA: Pew Pew Productions announcer
	cgs.media.votePassed = trap_S_RegisterSound( "sound/feedback/vote_passed.wav", qtrue);	// RWA: Pew Pew Productions announcer
	cgs.media.voteFailed = trap_S_RegisterSound( "sound/feedback/vote_failed.wav", qtrue);	// RWA: Pew Pew Productions announcer

	// RWA: Pew Pew Productions award voices, Ratmod medals; Thaw Buddy is not awarded
	// RWA: yet, so nothing is registered for it
	cgs.media.eawardSounds[EAWARD_FRAGS] = trap_S_RegisterSound( "sound/feedback/frags.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_ACCURACY] = trap_S_RegisterSound( "sound/feedback/accuracy.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_TELEFRAG] = trap_S_RegisterSound( "sound/feedback/telefrag.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_TELEMISSILE_FRAG] = trap_S_RegisterSound( "sound/feedback/interdimensional.wav", qtrue );	// RWA
	cgs.media.eawardSounds[EAWARD_ROCKETSNIPER] = trap_S_RegisterSound( "sound/feedback/rocketsniper.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_FULLSG] = trap_S_RegisterSound( "sound/feedback/pointblank.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_IMMORTALITY] = trap_S_RegisterSound( "sound/feedback/immortal.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_AIRROCKET] = trap_S_RegisterSound( "sound/feedback/airrocket.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_AIRGRENADE] = trap_S_RegisterSound( "sound/feedback/airnade.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_ROCKETRAIL] = trap_S_RegisterSound( "sound/feedback/combokill.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_LGRAIL] = cgs.media.eawardSounds[EAWARD_ROCKETRAIL];
	cgs.media.eawardSounds[EAWARD_RAILTWO] = trap_S_RegisterSound( "sound/feedback/railmaster.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_DEADHAND] = trap_S_RegisterSound( "sound/feedback/deadhand.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_TWITCHRAIL] = trap_S_RegisterSound( "sound/feedback/aimbot.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_SHOWSTOPPER] = trap_S_RegisterSound( "sound/feedback/showstopper.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_AMBUSH] = trap_S_RegisterSound( "sound/feedback/ambush.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_KAMIKAZE] = trap_S_RegisterSound( "sound/feedback/kamikaze_medal.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_STRONGMAN] = trap_S_RegisterSound( "sound/feedback/strongman.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_HERO] = trap_S_RegisterSound( "sound/feedback/hero.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_RAT] = trap_S_RegisterSound( "sound/feedback/rat.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_BUTCHER] = trap_S_RegisterSound( "sound/feedback/butcher.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_KILLINGSPREE] = trap_S_RegisterSound( "sound/feedback/killing_spree.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_RAMPAGE] = trap_S_RegisterSound( "sound/feedback/rampage.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_MASSACRE] = trap_S_RegisterSound( "sound/feedback/masacre.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_UNSTOPPABLE] = trap_S_RegisterSound( "sound/feedback/unstoppable.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_GRIMREAPER] = trap_S_RegisterSound( "sound/feedback/grim_reaper.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_REVENGE] = trap_S_RegisterSound( "sound/feedback/revenge.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_BERSERKER] = trap_S_RegisterSound( "sound/feedback/berserker.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_VAPORIZED] = trap_S_RegisterSound( "sound/feedback/vaporized.wav", qtrue );
	cgs.media.eawardSounds[EAWARD_PERFECT] = trap_S_RegisterSound( "sound/feedback/perfect.wav", qtrue );	// RWA: round-end Perfect
#endif

	cgs.media.watrInSound = trap_S_RegisterSound( "sound/player/watr_in.wav", qfalse);
	cgs.media.watrOutSound = trap_S_RegisterSound( "sound/player/watr_out.wav", qfalse);
	cgs.media.watrUnSound = trap_S_RegisterSound( "sound/player/watr_un.wav", qfalse);

	cgs.media.jumpPadSound = trap_S_RegisterSound ("sound/world/jumppad.wav", qfalse );

	for (i=0 ; i<4 ; i++) {
		Com_sprintf (name, sizeof(name), "sound/player/footsteps/step%i.wav", i+1);
		cgs.media.footsteps[FOOTSTEP_NORMAL][i] = trap_S_RegisterSound (name, qfalse);

		Com_sprintf (name, sizeof(name), "sound/player/footsteps/boot%i.wav", i+1);
		cgs.media.footsteps[FOOTSTEP_BOOT][i] = trap_S_RegisterSound (name, qfalse);

		Com_sprintf (name, sizeof(name), "sound/player/footsteps/flesh%i.ogg", i+1);	// RWA: heel-toe flesh footsteps are Ogg
		cgs.media.footsteps[FOOTSTEP_FLESH][i] = trap_S_RegisterSound (name, qfalse);

		Com_sprintf (name, sizeof(name), "sound/player/footsteps/mech%i.wav", i+1);
		cgs.media.footsteps[FOOTSTEP_MECH][i] = trap_S_RegisterSound (name, qfalse);

		Com_sprintf (name, sizeof(name), "sound/player/footsteps/energy%i.wav", i+1);
		cgs.media.footsteps[FOOTSTEP_ENERGY][i] = trap_S_RegisterSound (name, qfalse);

		Com_sprintf (name, sizeof(name), "sound/player/footsteps/splash%i.wav", i+1);
		cgs.media.footsteps[FOOTSTEP_SPLASH][i] = trap_S_RegisterSound (name, qfalse);

		Com_sprintf (name, sizeof(name), "sound/player/footsteps/clank%i.wav", i+1);
		cgs.media.footsteps[FOOTSTEP_METAL][i] = trap_S_RegisterSound (name, qfalse);

		Com_sprintf (name, sizeof(name), "sound/player/footsteps/snow%i.wav", i+1);
		cgs.media.footsteps[FOOTSTEP_SNOW][i] = trap_S_RegisterSound (name, qfalse);

		Com_sprintf (name, sizeof(name), "sound/player/footsteps/wood%i.wav", i+1);
		cgs.media.footsteps[FOOTSTEP_WOOD][i] = trap_S_RegisterSound (name, qfalse);
	}

	// only register the items that the server says we need
	Q_strncpyz(items, CG_ConfigString(CS_ITEMS), sizeof(items));

	for ( i = 1 ; i < bg_numItems ; i++ ) {
//		if ( items[ i ] == '1' || cg_buildScript.integer ) {
			CG_RegisterItemSounds( i );
//		}
	}

	for ( i = 1 ; i < MAX_SOUNDS ; i++ ) {
		soundName = CG_ConfigString( CS_SOUNDS+i );
		if ( !soundName[0] ) {
			break;
		}
		if ( soundName[0] == '*' ) {
			continue;	// custom sound
		}
		cgs.gameSounds[i] = trap_S_RegisterSound( soundName, qfalse );
	}

	// FIXME: only needed with item
	cgs.media.flightSound = trap_S_RegisterSound( "sound/items/flight_loop.wav", qfalse );	// RWA: CC0 flight loop (pickup stays sound/items/flight.wav)
	cgs.media.medkitSound = trap_S_RegisterSound ("sound/items/use_medkit.wav", qfalse);
	cgs.media.quadSound = trap_S_RegisterSound("sound/items/damage3.wav", qfalse);
	cgs.media.sfx_ric1 = trap_S_RegisterSound ("sound/weapons/machinegun/ric1.wav", qfalse);
	cgs.media.sfx_ric2 = trap_S_RegisterSound ("sound/weapons/machinegun/ric2.wav", qfalse);
	cgs.media.sfx_ric3 = trap_S_RegisterSound ("sound/weapons/machinegun/ric3.wav", qfalse);
	//cgs.media.sfx_railg = trap_S_RegisterSound ("sound/weapons/railgun/railgf1a.wav", qfalse);
	cgs.media.sfx_rockexp = trap_S_RegisterSound ("sound/weapons/rocket/rocklx1a.wav", qfalse);
	cgs.media.sfx_plasmaexp = trap_S_RegisterSound ("sound/weapons/plasma/plasmx1a.wav", qfalse);
#ifdef MISSIONPACK
	cgs.media.sfx_proxexp = trap_S_RegisterSound( "sound/weapons/proxmine/wstbexpl.wav" , qfalse);
	cgs.media.sfx_nghit = trap_S_RegisterSound( "sound/weapons/nailgun/wnalimpd.wav" , qfalse);
	cgs.media.sfx_nghitflesh = trap_S_RegisterSound( "sound/weapons/nailgun/wnalimpl.wav" , qfalse);
	cgs.media.sfx_nghitmetal = trap_S_RegisterSound( "sound/weapons/nailgun/wnalimpm.wav", qfalse );
	cgs.media.sfx_chghit = trap_S_RegisterSound( "sound/weapons/vulcan/wvulimpd.wav", qfalse );
	cgs.media.sfx_chghitflesh = trap_S_RegisterSound( "sound/weapons/vulcan/wvulimpl.wav", qfalse );
	cgs.media.sfx_chghitmetal = trap_S_RegisterSound( "sound/weapons/vulcan/wvulimpm.wav", qfalse );
	cgs.media.weaponHoverSound = trap_S_RegisterSound( "sound/weapons/weapon_hover.wav", qfalse );
	cgs.media.kamikazeExplodeSound = trap_S_RegisterSound( "sound/items/kam_explode.wav", qfalse );
	cgs.media.kamikazeImplodeSound = trap_S_RegisterSound( "sound/items/kam_implode.wav", qfalse );
	cgs.media.kamikazeFarSound = trap_S_RegisterSound( "sound/items/kam_explode_far.wav", qfalse );
	cgs.media.winnerSound = trap_S_RegisterSound( "sound/feedback/voc_youwin.wav", qfalse );
	cgs.media.loserSound = trap_S_RegisterSound( "sound/feedback/voc_youlose.wav", qfalse );

	// RWA: round announcer; each missing recording falls back to an existing sound
	if ( cgs.modeRules && cgs.modeRules->roundBased ) {
		sfxHandle_t drawFallback = cgs.media.teamsTiedSound;

		if ( !drawFallback ) {
			drawFallback = trap_S_RegisterSound( "sound/feedback/teamstied.wav", qtrue );
		}
		cgs.media.redWinsRoundSound = CG_RegisterOptionalRoundSound( "sound/feedback/red_wins_round.ogg", cgs.media.redScoredSound );
		cgs.media.blueWinsRoundSound = CG_RegisterOptionalRoundSound( "sound/feedback/blue_wins_round.ogg", cgs.media.blueScoredSound );
		cgs.media.roundDrawSound = CG_RegisterOptionalRoundSound( "sound/feedback/round_draw.ogg", drawFallback );
		cgs.media.roundOverSound = CG_RegisterOptionalRoundSound( "sound/feedback/round_over.ogg", 0 );
		cgs.media.roundBeginsInSound = CG_RegisterOptionalRoundSound( "sound/feedback/round_begins_in.ogg", 0 );
		cgs.media.lastStandingSound = CG_RegisterOptionalRoundSound( "sound/feedback/last_standing.ogg", 0 );
		if ( cgs.modeRules->infected ) {	// RWA: QL Infected announcer; silent until recorded
			cgs.media.biteSound = CG_RegisterOptionalRoundSound( "sound/feedback/bite.ogg", 0 );
			cgs.media.infectedSound = CG_RegisterOptionalRoundSound( "sound/feedback/infected.ogg", 0 );
		}
	}

	cgs.media.wstbimplSound = trap_S_RegisterSound("sound/weapons/proxmine/wstbimpl.wav", qfalse);
	cgs.media.wstbimpmSound = trap_S_RegisterSound("sound/weapons/proxmine/wstbimpm.wav", qfalse);
	cgs.media.wstbimpdSound = trap_S_RegisterSound("sound/weapons/proxmine/wstbimpd.wav", qfalse);
	cgs.media.wstbactvSound = trap_S_RegisterSound("sound/weapons/proxmine/wstbactv.wav", qfalse);
#endif

	cgs.media.regenSound = trap_S_RegisterSound("sound/items/regen.wav", qfalse);
	cgs.media.protectSound = trap_S_RegisterSound("sound/items/protect3.wav", qfalse);
	cgs.media.n_healthSound = trap_S_RegisterSound("sound/items/n_health.wav", qfalse );
	cgs.media.hgrenb1aSound = trap_S_RegisterSound("sound/weapons/grenade/hgrenb1a.wav", qfalse);
	cgs.media.hgrenb2aSound = trap_S_RegisterSound("sound/weapons/grenade/hgrenb2a.wav", qfalse);

#ifdef MISSIONPACK
	trap_S_RegisterSound("sound/player/james/death1.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/death2.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/death3.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/jump1.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/pain25_1.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/pain75_1.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/pain100_1.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/falling1.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/gasp.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/drown.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/fall1.wav", qfalse );
	trap_S_RegisterSound("sound/player/james/taunt.wav", qfalse );

	trap_S_RegisterSound("sound/player/janet/death1.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/death2.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/death3.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/jump1.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/pain25_1.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/pain75_1.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/pain100_1.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/falling1.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/gasp.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/drown.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/fall1.wav", qfalse );
	trap_S_RegisterSound("sound/player/janet/taunt.wav", qfalse );
#endif

}


//===================================================================================


/*
=================
CG_RegisterGraphics

This function may execute for a couple of minutes with a slow disk.
=================
*/
static void CG_RegisterGraphics( void ) {
	int			i;
	char		items[MAX_ITEMS+1];
	static char		*sb_nums[11] = {
		"gfx/2d/numbers/zero_32b",
		"gfx/2d/numbers/one_32b",
		"gfx/2d/numbers/two_32b",
		"gfx/2d/numbers/three_32b",
		"gfx/2d/numbers/four_32b",
		"gfx/2d/numbers/five_32b",
		"gfx/2d/numbers/six_32b",
		"gfx/2d/numbers/seven_32b",
		"gfx/2d/numbers/eight_32b",
		"gfx/2d/numbers/nine_32b",
		"gfx/2d/numbers/minus_32b",
	};

	// clear any references to old media
	memset( &cg.refdef, 0, sizeof( cg.refdef ) );
	trap_R_ClearScene();

	CG_LoadingString( cgs.mapname );

	trap_R_LoadWorldMap( cgs.mapname );

	// precache status bar pics
	CG_LoadingString( "game media" );

	for ( i = 0 ; i < ARRAY_LEN( sb_nums ) ; i++ ) {
		cgs.media.numberShaders[i] = trap_R_RegisterShader( sb_nums[i] );
	}

	cgs.media.botSkillShaders[0] = trap_R_RegisterShader( "menu/art/skill1.tga" );
	cgs.media.botSkillShaders[1] = trap_R_RegisterShader( "menu/art/skill2.tga" );
	cgs.media.botSkillShaders[2] = trap_R_RegisterShader( "menu/art/skill3.tga" );
	cgs.media.botSkillShaders[3] = trap_R_RegisterShader( "menu/art/skill4.tga" );
	cgs.media.botSkillShaders[4] = trap_R_RegisterShader( "menu/art/skill5.tga" );
	cgs.media.readyCheckShader = trap_R_RegisterShaderNoMip( "icons/ready_check" );	// RWA: scoreboard ready check

	cgs.media.viewBloodShader = trap_R_RegisterShader( "viewBloodBlend" );

	cgs.media.deferShader = trap_R_RegisterShaderNoMip( "gfx/2d/defer.png" );

	cgs.media.scoreboardName = trap_R_RegisterShaderNoMip( "menu/tab/name.tga" );
	cgs.media.scoreboardPing = trap_R_RegisterShaderNoMip( "menu/tab/ping.tga" );
	cgs.media.scoreboardScore = trap_R_RegisterShaderNoMip( "menu/tab/score.tga" );
	cgs.media.scoreboardTime = trap_R_RegisterShaderNoMip( "menu/tab/time.tga" );

	cgs.media.smokePuffShader = trap_R_RegisterShader( "smokePuff" );
	cgs.media.smokePuffRageProShader = trap_R_RegisterShader( "smokePuffRagePro" );
	cgs.media.shotgunSmokePuffShader = trap_R_RegisterShader( "shotgunSmokePuff" );
#ifdef MISSIONPACK
	cgs.media.nailPuffShader = trap_R_RegisterShader( "nailtrail" );
	cgs.media.blueProxMine = trap_R_RegisterModel( "models/weaphits/proxmineb.md3" );
#endif
	cgs.media.plasmaBallShader = trap_R_RegisterShader( "sprites/plasma1" );
	cgs.media.bloodTrailShader = trap_R_RegisterShader( "bloodTrail" );
	cgs.media.lagometerShader = trap_R_RegisterShader("lagometer" );
	cgs.media.connectionShader = trap_R_RegisterShader( "disconnected" );

	cgs.media.waterBubbleShader = trap_R_RegisterShader( "waterBubble" );

	cgs.media.tracerShader = trap_R_RegisterShader( "gfx/misc/tracer" );
	cgs.media.selectShader = trap_R_RegisterShader( "gfx/2d/select" );

	for ( i = 0 ; i < NUM_CROSSHAIRS ; i++ ) {
		cgs.media.crosshairShader[i] = trap_R_RegisterShader( va("gfx/2d/crosshair%c", 'a'+i) );
	}

	cgs.media.backTileShader = trap_R_RegisterShader( "gfx/2d/backtile" );
	cgs.media.noammoShader = trap_R_RegisterShader( "icons/noammo" );

	// powerup shaders
	cgs.media.quadShader = trap_R_RegisterShader("powerups/quad" );
	cgs.media.quadWeaponShader = trap_R_RegisterShader("powerups/quadWeapon" );
	cgs.media.battleSuitShader = trap_R_RegisterShader("powerups/battleSuit" );
	cgs.media.frozenShader = trap_R_RegisterShader( "powerups/frozen" );	// RWA: Freeze Tag ice shell
	cgs.media.battleWeaponShader = trap_R_RegisterShader("powerups/battleWeapon" );
	cgs.media.invisShader = trap_R_RegisterShader("powerups/invisibility" );
	cgs.media.ghostWeaponShader = trap_R_RegisterShader( "ghostWeaponShader" );	// RWA
	cgs.media.vignetteShader = trap_R_RegisterShader( "gfx/2d/vignette" );	// RWA
	cgs.media.regenShader = trap_R_RegisterShader("powerups/regen" );
	cgs.media.hastePuffShader = trap_R_RegisterShader("hasteSmokePuff" );

#ifdef MISSIONPACK
	if ( cgs.gametype == GT_CTF || cgs.gametype == GT_1FCTF || cgs.gametype == GT_HARVESTER || cg_buildScript.integer ) {
#else
	if ( cgs.gametype == GT_CTF || cg_buildScript.integer ) {
#endif
		cgs.media.redCubeModel = trap_R_RegisterModel( "models/powerups/orb/r_orb.md3" );
		cgs.media.blueCubeModel = trap_R_RegisterModel( "models/powerups/orb/b_orb.md3" );
		cgs.media.redCubeIcon = trap_R_RegisterShader( "icons/skull_red" );
		cgs.media.blueCubeIcon = trap_R_RegisterShader( "icons/skull_blue" );
	}

#ifdef MISSIONPACK
	if ( cgs.gametype == GT_CTF || cgs.gametype == GT_1FCTF || cgs.gametype == GT_HARVESTER || cg_buildScript.integer ) {
#else
	if ( cgs.gametype == GT_CTF || cg_buildScript.integer ) {
#endif
		cgs.media.redFlagModel = trap_R_RegisterModel( "models/flags/r_flag.md3" );
		cgs.media.blueFlagModel = trap_R_RegisterModel( "models/flags/b_flag.md3" );
		cgs.media.redFlagShader[0] = trap_R_RegisterShaderNoMip( "icons/iconf_red1" );
		cgs.media.redFlagShader[1] = trap_R_RegisterShaderNoMip( "icons/iconf_red2" );
		cgs.media.redFlagShader[2] = trap_R_RegisterShaderNoMip( "icons/iconf_red3" );
		cgs.media.blueFlagShader[0] = trap_R_RegisterShaderNoMip( "icons/iconf_blu1" );
		cgs.media.blueFlagShader[1] = trap_R_RegisterShaderNoMip( "icons/iconf_blu2" );
		cgs.media.blueFlagShader[2] = trap_R_RegisterShaderNoMip( "icons/iconf_blu3" );

		cgs.media.flagPoleModel = trap_R_RegisterModel( "models/flag2/flagpole.md3" );
		cgs.media.flagFlapModel = trap_R_RegisterModel( "models/flag2/flagflap3.md3" );

		cgs.media.redFlagFlapSkin = trap_R_RegisterSkin( "models/flag2/red.skin" );
		cgs.media.blueFlagFlapSkin = trap_R_RegisterSkin( "models/flag2/blue.skin" );
		cgs.media.neutralFlagFlapSkin = trap_R_RegisterSkin( "models/flag2/white.skin" );
#ifdef MISSIONPACK
		cgs.media.redFlagBaseModel = trap_R_RegisterModel( "models/mapobjects/flagbase/red_base.md3" );
		cgs.media.blueFlagBaseModel = trap_R_RegisterModel( "models/mapobjects/flagbase/blue_base.md3" );
		cgs.media.neutralFlagBaseModel = trap_R_RegisterModel( "models/mapobjects/flagbase/ntrl_base.md3" );
#endif
	}

#ifdef MISSIONPACK
	if ( cgs.gametype == GT_1FCTF || cg_buildScript.integer ) {
		cgs.media.neutralFlagModel = trap_R_RegisterModel( "models/flags/n_flag.md3" );
		cgs.media.flagShader[0] = trap_R_RegisterShaderNoMip( "icons/iconf_neutral1" );
		cgs.media.flagShader[1] = trap_R_RegisterShaderNoMip( "icons/iconf_red2" );
		cgs.media.flagShader[2] = trap_R_RegisterShaderNoMip( "icons/iconf_blu2" );
		cgs.media.flagShader[3] = trap_R_RegisterShaderNoMip( "icons/iconf_neutral3" );
	}

	if ( cgs.gametype == GT_OBELISK || cg_buildScript.integer ) {
		cgs.media.overloadBaseModel = trap_R_RegisterModel( "models/powerups/overload_base.md3" );
		cgs.media.overloadTargetModel = trap_R_RegisterModel( "models/powerups/overload_target.md3" );
		cgs.media.overloadLightsModel = trap_R_RegisterModel( "models/powerups/overload_lights.md3" );
		cgs.media.overloadEnergyModel = trap_R_RegisterModel( "models/powerups/overload_energy.md3" );
	}

	if ( cgs.gametype == GT_HARVESTER || cg_buildScript.integer ) {
		cgs.media.harvesterModel = trap_R_RegisterModel( "models/powerups/harvester/harvester.md3" );
		cgs.media.harvesterRedSkin = trap_R_RegisterSkin( "models/powerups/harvester/red.skin" );
		cgs.media.harvesterBlueSkin = trap_R_RegisterSkin( "models/powerups/harvester/blue.skin" );
		cgs.media.harvesterNeutralModel = trap_R_RegisterModel( "models/powerups/obelisk/obelisk.md3" );
	}

	cgs.media.redKamikazeShader = trap_R_RegisterShader( "models/weaphits/kamikred" );
	cgs.media.dustPuffShader = trap_R_RegisterShader("hasteSmokePuff" );
#endif

	if ( cgs.gametype >= GT_TEAM || cg_buildScript.integer ) {
		cgs.media.redQuadShader = trap_R_RegisterShader("powerups/blueflag" );
		cgs.media.teamStatusBar = trap_R_RegisterShader( "gfx/2d/colorbar.png" );
#ifdef MISSIONPACK
		cgs.media.blueKamikazeShader = trap_R_RegisterShader( "models/weaphits/kamikblu" );
#endif
	}

	cgs.media.armorModel = trap_R_RegisterModel( "models/powerups/armor/armor_yel.md3" );
	cgs.media.armorIcon  = trap_R_RegisterShaderNoMip( "icons/iconr_yellow" );
	cgs.media.healthIcon = trap_R_RegisterShaderNoMip( "icons/iconh_yellow" );	// RWA: flat status bar (TODO 25)
	cgs.media.hudInfinity = trap_R_RegisterShaderNoMip( "gfx/2d/hud_infinity" );	// RWA: infinity sign for infinite ammo
	cgs.media.propFontShader = trap_R_RegisterShaderNoMip( "menu/art/font1_prop" );	// RWA: menu font for HUD text
	trap_R_RegisterFont( "fonts/michroma.ttf", 64, &cgs.media.ttfMichroma );	// RWA: Michroma TrueType HUD font
	trap_R_RegisterFont( "fonts/jetbrainsmono_extrabold.ttf", 48, &cgs.media.ttfMono );	// RWA: JetBrains Mono ExtraBold TrueType

	cgs.media.machinegunBrassModel = trap_R_RegisterModel( "models/weapons2/shells/m_shell.md3" );
	cgs.media.shotgunBrassModel = trap_R_RegisterModel( "models/weapons2/shells/s_shell.md3" );

	cgs.media.gibAbdomen = trap_R_RegisterModel( "models/gibs/abdomen.md3" );
	cgs.media.gibArm = trap_R_RegisterModel( "models/gibs/arm.md3" );
	cgs.media.gibChest = trap_R_RegisterModel( "models/gibs/chest.md3" );
	cgs.media.gibFist = trap_R_RegisterModel( "models/gibs/fist.md3" );
	cgs.media.gibFoot = trap_R_RegisterModel( "models/gibs/foot.md3" );
	cgs.media.gibForearm = trap_R_RegisterModel( "models/gibs/forearm.md3" );
	cgs.media.gibIntestine = trap_R_RegisterModel( "models/gibs/intestine.md3" );
	cgs.media.gibLeg = trap_R_RegisterModel( "models/gibs/leg.md3" );
	cgs.media.gibSkull = trap_R_RegisterModel( "models/gibs/skull.md3" );
	cgs.media.gibBrain = trap_R_RegisterModel( "models/gibs/brain.md3" );

	cgs.media.smoke2 = trap_R_RegisterModel( "models/weapons2/shells/s_shell.md3" );

	cgs.media.balloonShader = trap_R_RegisterShader( "sprites/balloon3" );

	cgs.media.bloodExplosionShader = trap_R_RegisterShader( "bloodExplosion" );

	cgs.media.bulletFlashModel = trap_R_RegisterModel("models/weaphits/bullet.md3");
	cgs.media.ringFlashModel = trap_R_RegisterModel("models/weaphits/ring02.md3");
	cgs.media.dishFlashModel = trap_R_RegisterModel("models/weaphits/boom01.md3");
#ifdef MISSIONPACK
	cgs.media.teleportEffectModel = trap_R_RegisterModel( "models/powerups/pop.md3" );
#else
	cgs.media.teleportEffectModel = trap_R_RegisterModel( "models/misc/telep.md3" );
	cgs.media.teleportEffectShader = trap_R_RegisterShader( "teleportEffect" );
#endif
#ifdef MISSIONPACK
	cgs.media.kamikazeEffectModel = trap_R_RegisterModel( "models/weaphits/kamboom2.md3" );
	cgs.media.kamikazeShockWave = trap_R_RegisterModel( "models/weaphits/kamwave.md3" );
	cgs.media.kamikazeHeadModel = trap_R_RegisterModel( "models/powerups/kamikazi.md3" );
	cgs.media.kamikazeHeadTrail = trap_R_RegisterModel( "models/powerups/trailtest.md3" );
	cgs.media.guardPowerupModel = trap_R_RegisterModel( "models/powerups/guard_player.md3" );
	cgs.media.scoutPowerupModel = trap_R_RegisterModel( "models/powerups/scout_player.md3" );
	cgs.media.doublerPowerupModel = trap_R_RegisterModel( "models/powerups/doubler_player.md3" );
	cgs.media.ammoRegenPowerupModel = trap_R_RegisterModel( "models/powerups/ammo_player.md3" );
	cgs.media.invulnerabilityImpactModel = trap_R_RegisterModel( "models/powerups/shield/impact.md3" );
	cgs.media.invulnerabilityJuicedModel = trap_R_RegisterModel( "models/powerups/shield/juicer.md3" );
	cgs.media.medkitUsageModel = trap_R_RegisterModel( "models/powerups/regen.md3" );
	cgs.media.heartShader = trap_R_RegisterShaderNoMip( "ui/assets/statusbar/selectedhealth.tga" );
	cgs.media.invulnerabilityPowerupModel = trap_R_RegisterModel( "models/powerups/shield/shield.md3" );
#endif

	cgs.media.medalImpressive = trap_R_RegisterShaderNoMip( "medal_impressive" );
	cgs.media.medalExcellent = trap_R_RegisterShaderNoMip( "medal_excellent" );
	cgs.media.medalGauntlet = trap_R_RegisterShaderNoMip( "medal_gauntlet" );
	cgs.media.medalDefend = trap_R_RegisterShaderNoMip( "medal_defend" );
	cgs.media.medalAssist = trap_R_RegisterShaderNoMip( "medal_assist" );
	cgs.media.medalCapture = trap_R_RegisterShaderNoMip( "medal_capture" );
	// RWA: Ratmod medals (scripts/gfx.shader)
	cgs.media.eawardMedals[EAWARD_FRAGS] = trap_R_RegisterShaderNoMip( "medal_frags" );	// RWA
	cgs.media.eawardMedals[EAWARD_ACCURACY] = trap_R_RegisterShaderNoMip( "medal_accuracy" );	// RWA
	cgs.media.eawardMedals[EAWARD_TELEFRAG] = trap_R_RegisterShaderNoMip( "medal_telefrag" );	// RWA
	cgs.media.eawardMedals[EAWARD_TELEMISSILE_FRAG] = trap_R_RegisterShaderNoMip( "medal_telemissilefrag" );	// RWA
	cgs.media.eawardMedals[EAWARD_ROCKETSNIPER] = trap_R_RegisterShaderNoMip( "medal_rocketsniper" );	// RWA
	cgs.media.eawardMedals[EAWARD_FULLSG] = trap_R_RegisterShaderNoMip( "medal_fullsg" );	// RWA
	cgs.media.eawardMedals[EAWARD_IMMORTALITY] = trap_R_RegisterShaderNoMip( "medal_immortality" );	// RWA
	cgs.media.eawardMedals[EAWARD_AIRROCKET] = trap_R_RegisterShaderNoMip( "medal_airrocket" );	// RWA
	cgs.media.eawardMedals[EAWARD_AIRGRENADE] = trap_R_RegisterShaderNoMip( "medal_airgrenade" );	// RWA
	cgs.media.eawardMedals[EAWARD_ROCKETRAIL] = trap_R_RegisterShaderNoMip( "medal_rocketrail" );	// RWA
	cgs.media.eawardMedals[EAWARD_LGRAIL] = trap_R_RegisterShaderNoMip( "medal_lgrail" );	// RWA
	cgs.media.eawardMedals[EAWARD_RAILTWO] = trap_R_RegisterShaderNoMip( "medal_railtwo" );	// RWA
	cgs.media.eawardMedals[EAWARD_DEADHAND] = trap_R_RegisterShaderNoMip( "medal_grave" );	// RWA
	cgs.media.eawardMedals[EAWARD_TWITCHRAIL] = trap_R_RegisterShaderNoMip( "medal_twitchrail" );	// RWA
	cgs.media.eawardMedals[EAWARD_SHOWSTOPPER] = trap_R_RegisterShaderNoMip( "medal_showstopper" );	// RWA
	cgs.media.eawardMedals[EAWARD_AMBUSH] = trap_R_RegisterShaderNoMip( "medal_ambush" );	// RWA
	cgs.media.eawardMedals[EAWARD_KAMIKAZE] = trap_R_RegisterShaderNoMip( "medal_kamikaze" );	// RWA
	cgs.media.eawardMedals[EAWARD_STRONGMAN] = trap_R_RegisterShaderNoMip( "medal_strongman" );	// RWA
	cgs.media.eawardMedals[EAWARD_HERO] = trap_R_RegisterShaderNoMip( "medal_hero" );	// RWA
	cgs.media.eawardMedals[EAWARD_RAT] = trap_R_RegisterShaderNoMip( "medal_rat" );	// RWA
	cgs.media.eawardMedals[EAWARD_BUTCHER] = trap_R_RegisterShaderNoMip( "medal_butcher" );	// RWA
	cgs.media.eawardMedals[EAWARD_KILLINGSPREE] = trap_R_RegisterShaderNoMip( "medal_killingspree" );	// RWA
	cgs.media.eawardMedals[EAWARD_RAMPAGE] = trap_R_RegisterShaderNoMip( "medal_rampage" );	// RWA
	cgs.media.eawardMedals[EAWARD_MASSACRE] = trap_R_RegisterShaderNoMip( "medal_massacre" );	// RWA
	cgs.media.eawardMedals[EAWARD_UNSTOPPABLE] = trap_R_RegisterShaderNoMip( "medal_unstoppable" );	// RWA
	cgs.media.eawardMedals[EAWARD_GRIMREAPER] = trap_R_RegisterShaderNoMip( "medal_grimreaper" );	// RWA
	cgs.media.eawardMedals[EAWARD_REVENGE] = trap_R_RegisterShaderNoMip( "medal_revenge" );	// RWA
	cgs.media.eawardMedals[EAWARD_BERSERKER] = trap_R_RegisterShaderNoMip( "medal_berserker" );	// RWA
	cgs.media.eawardMedals[EAWARD_VAPORIZED] = trap_R_RegisterShaderNoMip( "medal_vaporized" );	// RWA
	cgs.media.eawardMedals[EAWARD_PERFECT] = trap_R_RegisterShaderNoMip( "medal_perfect" );	// RWA: round-end Perfect


	memset( cg_items, 0, sizeof( cg_items ) );
	memset( cg_weapons, 0, sizeof( cg_weapons ) );

	// only register the items that the server says we need
	Q_strncpyz( items, CG_ConfigString(CS_ITEMS), sizeof( items ) );

	for ( i = 1 ; i < bg_numItems ; i++ ) {
		if ( items[ i ] == '1' || cg_buildScript.integer ) {
			CG_LoadingItem( i );
			CG_RegisterItemVisuals( i );
		}
	}

	cg.skipDFshaders = qfalse;

	// wall marks
	cgs.media.bulletMarkShader = trap_R_RegisterShader( "gfx/damage/bullet_mrk" );
	cgs.media.burnMarkShader = trap_R_RegisterShader( "gfx/damage/burn_med_mrk" );
	cgs.media.holeMarkShader = trap_R_RegisterShader( "gfx/damage/hole_lg_mrk" );
	cgs.media.energyMarkShader = trap_R_RegisterShader( "gfx/damage/plasma_mrk" );
	cgs.media.shadowMarkShader = trap_R_RegisterShader( "markShadow" );
	cgs.media.wakeMarkShader = trap_R_RegisterShader( "wake" );
	cgs.media.bloodMarkShader = trap_R_RegisterShader( "bloodMark" );

	// register the inline models
	cgs.numInlineModels = trap_CM_NumInlineModels();
	for ( i = 1 ; i < cgs.numInlineModels ; i++ ) {
		char	name[10];
		vec3_t			mins, maxs;
		int				j;

		Com_sprintf( name, sizeof(name), "*%i", i );
		cgs.inlineDrawModel[i] = trap_R_RegisterModel( name );
		trap_R_ModelBounds( cgs.inlineDrawModel[i], mins, maxs );
		for ( j = 0 ; j < 3 ; j++ ) {
			cgs.inlineModelMidpoints[i][j] = mins[j] + 0.5 * ( maxs[j] - mins[j] );
		}
	}

	// register all the server specified models
	for (i=1 ; i<MAX_MODELS ; i++) {
		const char		*modelName;

		modelName = CG_ConfigString( CS_MODELS+i );
		if ( !modelName[0] ) {
			break;
		}
		cgs.gameModels[i] = trap_R_RegisterModel( modelName );
	}
	
#ifdef MIISSIONPACK
	cgs.media.cursor = trap_R_RegisterShaderNoMip( "ui/assets/3_cursor3" );
#else	
	cgs.media.cursor = trap_R_RegisterShaderNoMip( "menu/art/3_cursor2" );
#endif
#ifdef MISSIONPACK
	// new stuff
	cgs.media.patrolShader = trap_R_RegisterShaderNoMip("ui/assets/statusbar/patrol.tga");
	cgs.media.assaultShader = trap_R_RegisterShaderNoMip("ui/assets/statusbar/assault.tga");
	cgs.media.campShader = trap_R_RegisterShaderNoMip("ui/assets/statusbar/camp.tga");
	cgs.media.followShader = trap_R_RegisterShaderNoMip("ui/assets/statusbar/follow.tga");
	cgs.media.defendShader = trap_R_RegisterShaderNoMip("ui/assets/statusbar/defend.tga");
	cgs.media.teamLeaderShader = trap_R_RegisterShaderNoMip("ui/assets/statusbar/team_leader.tga");
	cgs.media.retrieveShader = trap_R_RegisterShaderNoMip("ui/assets/statusbar/retrieve.tga");
	cgs.media.escortShader = trap_R_RegisterShaderNoMip("ui/assets/statusbar/escort.tga");
	cgs.media.sizeCursor = trap_R_RegisterShaderNoMip( "ui/assets/sizecursor.tga" );
	cgs.media.selectCursor = trap_R_RegisterShaderNoMip( "ui/assets/selectcursor.tga" );
	cgs.media.flagShaders[0] = trap_R_RegisterShaderNoMip("ui/assets/statusbar/flag_in_base.tga");
	cgs.media.flagShaders[1] = trap_R_RegisterShaderNoMip("ui/assets/statusbar/flag_capture.tga");
	cgs.media.flagShaders[2] = trap_R_RegisterShaderNoMip("ui/assets/statusbar/flag_missing.tga");

	trap_R_RegisterModel( "models/players/james/lower.md3" );
	trap_R_RegisterModel( "models/players/james/upper.md3" );
	trap_R_RegisterModel( "models/players/heads/james/james.md3" );

	trap_R_RegisterModel( "models/players/janet/lower.md3" );
	trap_R_RegisterModel( "models/players/janet/upper.md3" );
	trap_R_RegisterModel( "models/players/heads/janet/janet.md3" );

#endif
	CG_ClearParticles ();
/*
	for (i=1; i<MAX_PARTICLES_AREAS; i++)
	{
		{
			int rval;

			rval = CG_NewParticleArea ( CS_PARTICLES + i);
			if (!rval)
				break;
		}
	}
*/

	// RWA: team marker triangle and dead teammate skull
	cgs.media.rwaMarkerTriShader = trap_R_RegisterShaderNoMip( "gfx/2d/rwa_marker_tri.png" );	// RWA
	if ( cgs.modeRules && cgs.modeRules->infected ) {
		cgs.media.rwaInfectedBiteShader = trap_R_RegisterShaderNoMip( "gfx/2d/infected/bite.png" );	// RWA
	}
	cgs.media.rwaDeadSkullShader = trap_R_RegisterShaderNoMip( "icons/rwa_skull_dead.png" );	// RWA
}



/*																																			
=======================
CG_BuildSpectatorString

=======================
*/
void CG_BuildSpectatorString( void ) {
	int i;
	cg.spectatorList[0] = 0;
	for (i = 0; i < MAX_CLIENTS; i++) {
		if (cgs.clientinfo[i].infoValid && cgs.clientinfo[i].team == TEAM_SPECTATOR ) {
			Q_strcat(cg.spectatorList, sizeof(cg.spectatorList), va("%s     ", cgs.clientinfo[i].name));
		}
	}
	i = strlen(cg.spectatorList);
	if (i != cg.spectatorLen) {
		cg.spectatorLen = i;
		cg.spectatorWidth = -1;
	}
}


/*																																			
===================
CG_RegisterClients
===================
*/
static void CG_RegisterClients( void ) {
	int		i;

	CG_LoadingClient(cg.clientNum);
	CG_NewClientInfo(cg.clientNum);

	for (i=0 ; i<MAX_CLIENTS ; i++) {
		const char		*clientInfo;

		if (cg.clientNum == i) {
			continue;
		}

		clientInfo = CG_ConfigString( CS_PLAYERS+i );
		if ( !clientInfo[0]) {
			continue;
		}
		CG_LoadingClient( i );
		CG_NewClientInfo( i );
	}
	CG_BuildSpectatorString();
}

//===========================================================================

/*
=================
CG_ConfigString
=================
*/
const char *CG_ConfigString( int index ) {
	if ( index < 0 || index >= MAX_CONFIGSTRINGS ) {
		CG_Error( "CG_ConfigString: bad index: %i", index );
		return "";
	}
	return cgs.gameState.stringData + cgs.gameState.stringOffsets[ index ];
}

//==================================================================

/*
======================
CG_StartMusic

======================
*/
void CG_StartMusic( void ) {
	char	*s;
	char	parm1[MAX_QPATH], parm2[MAX_QPATH];

	// start the background music
	s = (char *)CG_ConfigString( CS_MUSIC );
	Q_strncpyz( parm1, COM_Parse( &s ), sizeof( parm1 ) );
	Q_strncpyz( parm2, COM_Parse( &s ), sizeof( parm2 ) );

	trap_S_StartBackgroundTrack( parm1, parm2 );
}

#ifdef MISSIONPACK
static float CG_Cvar_Get(const char *cvar) {
	char buff[128];
	memset(buff, 0, sizeof(buff));
	trap_Cvar_VariableStringBuffer(cvar, buff, sizeof(buff));
	return atof(buff);
}
#endif

/*
=================
CG_Init

Called after every level change or subsystem restart
Will perform callbacks to make the loading info screen update.
=================
*/
void CG_Init( int serverMessageNum, int serverCommandSequence, int clientNum ) {
	char  value[MAX_CVAR_VALUE_STRING];
	const char	*s;

	// clear everything
	memset( &cgs, 0, sizeof( cgs ) );
	memset( &cg, 0, sizeof( cg ) );
	cg.awardClient = -1;	// RWA: no award counts yet (TODO 20)
	memset( cg_entities, 0, sizeof(cg_entities) );
	memset( cg_weapons, 0, sizeof(cg_weapons) );
	memset( cg_items, 0, sizeof(cg_items) );

	cg_playback_follow = -1;

	cg.clientNum = clientNum;

	// RWA: a previous cgame may have left the notify lines hidden
	trap_Cvar_Set( "con_hideNotify", "0" );

	cgs.processedSnapshotNum = serverMessageNum;
	cgs.serverCommandSequence = serverCommandSequence;

	trap_Cvar_VariableStringBuffer( "//trap_GetValue", value, sizeof( value ) );
	if ( value[0] ) {
#ifdef Q3_VM
		trap_GetValue = (qboolean (*)( char *, int, const char * ))~atoi( value ); // RWA: cast straight to the function pointer type (same value, no void* conversion warning)
		if ( trap_GetValue( value, sizeof( value ), "trap_R_AddRefEntityToScene2" ) ) {
			trap_R_AddRefEntityToScene2 = (void (*)( const refEntity_t * ))~atoi( value ); // RWA: cast straight to the function pointer type (same value)
			intShaderTime = qtrue;
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_R_AddLinearLightToScene_Q3E" ) ) {
			trap_R_AddLinearLightToScene = (void (*)( const vec3_t, const vec3_t, float, float, float, float ))~atoi( value ); // RWA: cast straight to the function pointer type (same value)
			linearLight = qtrue;
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_Cvar_SetHelp" ) ) {	// RWA
			trap_Cvar_SetHelp = (void (*)( const char *, const char * ))~atoi( value );
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_Cmd_SetHelp" ) ) {	// RWA
			trap_Cmd_SetHelp = (void (*)( const char *, const char * ))~atoi( value );
		}
#else
		dll_com_trapGetValue = atoi( value );
		if ( trap_GetValue( value, sizeof( value ), "trap_R_AddRefEntityToScene2" ) ) {
			dll_trap_R_AddRefEntityToScene2 = atoi( value );
			intShaderTime = qtrue;
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_R_AddLinearLightToScene_Q3E" ) ) {
			dll_trap_R_AddLinearLightToScene = atoi( value );
			linearLight = qtrue;
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_Cvar_SetHelp" ) ) {	// RWA
			dll_trap_Cvar_SetHelp = atoi( value );
		}
		if ( trap_GetValue( value, sizeof( value ), "trap_Cmd_SetHelp" ) ) {	// RWA
			dll_trap_Cmd_SetHelp = atoi( value );
		}
#endif
	}

	// load a few needed things before we do any screen updates
	cgs.media.charsetShader		= trap_R_RegisterShader( "gfx/2d/bigchars" );
	cgs.media.whiteShader		= trap_R_RegisterShader( "white" );
	cgs.media.charsetProp		= trap_R_RegisterShaderNoMip( "menu/art/font1_prop.tga" );
	cgs.media.charsetPropGlow	= trap_R_RegisterShaderNoMip( "menu/art/font1_prop_glo.tga" );
	cgs.media.charsetPropB		= trap_R_RegisterShaderNoMip( "menu/art/font2_prop.tga" );

	CG_RegisterCvars();

	CG_InitConsoleCommands();

	cg.weaponSelect = cg.currentweapon = WP_MACHINEGUN;

	cgs.redflag = cgs.blueflag = -1; // For compatibily, default to unset for
	cgs.flagStatus = -1;
	// old servers

	// get the rendering configuration from the client system
	trap_GetGlconfig( &cgs.glconfig );

	cgs.screenXBias = 0.0;
	cgs.screenYBias = 0.0;
	
	if ( cgs.glconfig.vidWidth * 480 > cgs.glconfig.vidHeight * 640 ) {
		// wide screen, scale by height
		cgs.screenXScale = cgs.screenYScale = cgs.glconfig.vidHeight * (1.0/480.0);
		cgs.screenXBias = 0.5 * ( cgs.glconfig.vidWidth - ( cgs.glconfig.vidHeight * (640.0/480.0) ) );
	}
	else {
		// no wide screen, scale by width
		cgs.screenXScale = cgs.screenYScale = cgs.glconfig.vidWidth * (1.0/640.0);
		cgs.screenYBias = 0.5 * ( cgs.glconfig.vidHeight - ( cgs.glconfig.vidWidth * (480.0/640.0) ) );
	}

	cgs.screenXmin = 0.0 - (cgs.screenXBias / cgs.screenXScale);
	cgs.screenXmax = 640.0 + (cgs.screenXBias / cgs.screenXScale);

	cgs.screenYmin = 0.0 - (cgs.screenYBias / cgs.screenYScale);
	cgs.screenYmax = 480.0 + (cgs.screenYBias / cgs.screenYScale);

	cgs.cursorScaleR = 1.0 / cgs.screenXScale;
	if ( cgs.cursorScaleR < 0.5 ) {
		cgs.cursorScaleR = 0.5;
	}


#ifdef USE_NEW_FONT_RENDERER
	CG_LoadFonts();
#endif

	// get the gamestate from the client system
	trap_GetGameState( &cgs.gameState );

	// check version
	s = CG_ConfigString( CS_GAME_VERSION );
	if ( strstr( s, "defrag-" ) ) {
		cgs.defrag = qtrue;
	} else if ( strcmp( s, GAME_VERSION ) ) {
		/* RWA-DEMO: stock Q3/TA 1.32 recordings (four.dm_68 etc.) */
		if ( !strcmp( s, "baseq3-1" ) || !strcmp( s, "missionpack-1" ) ) {
			CG_Printf( "^5RWA:^7 id 1.32 demo (%s)\n", s );
		} else {
			CG_Error( "Client/Server game mismatch: %s/%s", GAME_VERSION, s );
		}
	}

	cgs.ospEnc = atoi( CG_ConfigString( 872 ) ) & 1;

	s = CG_ConfigString( CS_LEVEL_START_TIME );
	cgs.levelStartTime = atoi( s );

	CG_ParseServerinfo();
	CG_ParseGameFx();	// RWA: CS_GAMEFX (grapple / dust / breath / obelisk)
	CG_ParseRoundState();	// RWA: CS_ROUNDSTATE
	CG_ParseSysteminfo();

	// load the new map
	CG_LoadingString( "collision map" );

	trap_CM_LoadMap( cgs.mapname );


	cg.loading = qtrue;		// force players to load instead of defer

	CG_LoadingString( "sounds" );

	CG_RegisterSounds();

	CG_LoadingString( "graphics" );

	CG_RegisterGraphics();

	CG_LoadingString( "clients" );

	CG_RegisterClients();		// if low on memory, some clients will be deferred


	cg.loading = qfalse;	// future players will be deferred

	CG_InitLocalEntities();

	CG_InitMarkPolys();

	// remove the last loading update
	cg.infoScreenText[0] = 0;

	// Make sure we have update values (scores)
	// CG_SetConfigValues();

	CG_StartMusic();

	CG_LoadingString( "" );


	CG_ShaderStateChanged();

	trap_S_ClearLoopingSounds( qtrue );
}


/*
=================
CG_Shutdown

Called before every level change or subsystem restart
=================
*/
void CG_Shutdown( void ) {
	// some mods may need to do cleanup work here,
	// like closing files or archiving session data

	// RWA: never leave the notify lines hidden after the cgame is gone
	trap_Cvar_Set( "con_hideNotify", "0" );
	trap_Cvar_Set( "ui_intermission", "0" );	// RWA
}


/*
==================
CG_EventHandling
==================
 type 0 - no event handling
      1 - team menu
      2 - scoreboard
      3 - hud editor
*/
void CG_EventHandling( cgame_event_t type ) 
{

}


void CG_SetScoreCatcher( qboolean enable )
{
	int	currentCatcher, newCatcher, old_state, new_state;
	qboolean spectator;

	currentCatcher = trap_Key_GetCatcher();

	if ( currentCatcher & KEYCATCH_CONSOLE || !cg.snap )
		return;
	
	spectator = cg.snap->ps.persistant[PERS_TEAM] == TEAM_SPECTATOR || cg.demoPlayback || ( cg.snap->ps.pm_flags & PMF_FOLLOW );

	if ( enable && spectator ) {
		cgs.score_key = trap_Key_GetKey( "+scores" );
		cgs.score_catched = qtrue;
		newCatcher = currentCatcher | KEYCATCH_CGAME;
	} else {
		cgs.score_catched = qfalse;
		newCatcher = currentCatcher & ~KEYCATCH_CGAME;
	}

	if ( newCatcher != currentCatcher ) {
		if ( cgs.score_key ) {
			// keycatcher change may cause reset of all pressed buttons on new engines
			// so track state of scoreboard key and ignore first upcoming keyup event for it
			old_state = trap_Key_IsDown( cgs.score_key );
			trap_Key_SetCatcher( newCatcher );
			new_state = trap_Key_IsDown( cgs.score_key );
			if ( new_state != old_state ) {
				cgs.filterKeyUpEvent = qtrue;
			}
		} else {
			trap_Key_SetCatcher( newCatcher );
		}
	}
}


void CG_KeyEvent( int key, qboolean down ) 
{
	// process scoreboard clicks etc.
	if ( cgs.score_catched && down ) 
	{
		if ( key == /*K_TAB*/ cgs.score_key )
			return;
		if ( key == /*K_MOUSE1*/178 )
			CG_ScoreboardClick();
		else
			CG_SetScoreCatcher( qfalse );
	}
}


void CG_MouseEvent( int x, int y )
{
	cgs.cursorX += x * cgs.cursorScaleR;
	cgs.cursorY += y * cgs.cursorScaleR;

	if ( cgs.cursorX < cgs.screenXmin ) {
		cgs.cursorX = cgs.screenXmin;
	}
	else if ( cgs.cursorX > cgs.screenXmax ) {
		cgs.cursorX = cgs.screenXmax;
	}

	if ( cgs.cursorY < cgs.screenYmin ) {
		cgs.cursorY = cgs.screenYmin;
	}
	else if ( cgs.cursorY > cgs.screenYmax ) {
		cgs.cursorY = cgs.screenYmax;
	}
}
