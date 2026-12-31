/*
RWA: license header added (same GPL v2 terms as the rest of the code)
===========================================================================
Copyright (C) 1999-2005 Id Software, Inc.

This file is part of Quake III Arena source code.

Quake III Arena source code is free software; you can redistribute it
and/or modify it under the terms of the GNU General Public License as
published by the Free Software Foundation; either version 2 of the License,
or (at your option) any later version.

Quake III Arena source code is distributed in the hope that it will be
useful, but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with Quake III Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

#ifdef EXTERN_CG_CVAR
	#define CG_CVAR( vmCvar, cvarName, defaultString, cvarFlags ) extern vmCvar_t vmCvar;
#endif

#ifdef DECLARE_CG_CVAR
	#define CG_CVAR( vmCvar, cvarName, defaultString, cvarFlags ) vmCvar_t vmCvar;
#endif

#ifdef CG_CVAR_LIST
	#define CG_CVAR( vmCvar, cvarName, defaultString, cvarFlags ) { & vmCvar, cvarName, defaultString, cvarFlags },
#endif

CG_CVAR( cg_ignore, "cg_ignore", "0", 0 ) // used for debugging
CG_CVAR( cg_autoswitch, "cg_autoswitch", "1", CVAR_ARCHIVE )
CG_CVAR( cg_drawGun, "cg_drawGun", "1", CVAR_ARCHIVE )
CG_CVAR( cg_trueShotgun, "cg_trueShotgun", "0", CVAR_ARCHIVE )	// RWA: QL; 1 = draw the real fixed shotgun pattern, 0 = random-looking scatter (visual only)
CG_CVAR( cg_zoomFov, "cg_zoomfov", "22.5", CVAR_ARCHIVE )
CG_CVAR( cg_fov, "cg_fov", "100", CVAR_ARCHIVE ) /* RWA-DEF */
CG_CVAR( cg_viewsize, "cg_viewsize", "100", CVAR_ARCHIVE )
CG_CVAR( cg_shadows, "cg_shadows", "1", CVAR_ARCHIVE )
CG_CVAR( cg_gibs, "cg_gibs", "1", CVAR_ARCHIVE )
CG_CVAR( cg_draw2D, "cg_draw2D", "1", CVAR_ARCHIVE )
CG_CVAR( cg_drawStatus, "cg_drawStatus", "1", CVAR_ARCHIVE )
CG_CVAR( cg_drawTimer, "cg_drawTimer", "0", CVAR_ARCHIVE )
CG_CVAR( cg_drawFPS, "cg_drawFPS", "0", CVAR_ARCHIVE )
CG_CVAR( cg_drawSnapshot, "cg_drawSnapshot", "0", CVAR_ARCHIVE  )
CG_CVAR( cg_draw3dIcons, "cg_draw3dIcons", "1", CVAR_ARCHIVE )
CG_CVAR( cg_drawIcons, "cg_drawIcons", "1", CVAR_ARCHIVE )
CG_CVAR( cg_drawAmmoWarning, "cg_drawAmmoWarning", "1", CVAR_ARCHIVE )
CG_CVAR( cg_drawSpeed, "cg_drawSpeed", "0", CVAR_ARCHIVE )
CG_CVAR( cg_drawCrosshair, "cg_drawCrosshair", "4", CVAR_ARCHIVE )
CG_CVAR( cg_drawCrosshairNames, "cg_drawCrosshairNames", "1", CVAR_ARCHIVE )
CG_CVAR( cg_crosshairColor, "cg_crosshairColor", "7", CVAR_ARCHIVE )
CG_CVAR( cg_drawRewards, "cg_drawRewards", "1", CVAR_ARCHIVE )
CG_CVAR( cg_drawRewardsRowSize, "cg_drawRewardsRowSize", "1", CVAR_ARCHIVE )	// RWA: QL; medals shown side by side, 1-9 (TODO 20)
CG_CVAR( cg_wstatsTime, "cg_wstatsTime", "15", CVAR_ARCHIVE )	// RWA: seconds the end-of-match stats panel stays up, 0 = until Tab (TODO 12)
CG_CVAR( cg_autoHop, "cg_autoHop", "1", CVAR_ARCHIVE | CVAR_USERINFO )	// RWA: 1 holding jump keeps hopping, 0 release jump each time (QL style)
CG_CVAR( cg_shortName, "shortName", "", CVAR_USERINFO | CVAR_ARCHIVE )	// RWA: short name (TODO 30), "" = first 5 of the name
CG_CVAR( cg_clan, "clan", "", CVAR_USERINFO | CVAR_ARCHIVE )	// RWA: clan tag (/clan), up to 5 letters, scoreboard only
CG_CVAR( cg_drawWeaponSelect, "cg_drawWeaponSelect", "1", CVAR_ARCHIVE )
CG_CVAR( cg_crosshairSize, "cg_crosshairSize", "24", CVAR_ARCHIVE )
CG_CVAR( cg_crosshairHealth, "cg_crosshairHealth", "1", CVAR_ARCHIVE )
CG_CVAR( cg_crosshairX, "cg_crosshairX", "0", CVAR_ARCHIVE )
CG_CVAR( cg_crosshairY, "cg_crosshairY", "0", CVAR_ARCHIVE )
CG_CVAR( cg_brassTime, "cg_brassTime", "2500", CVAR_ARCHIVE )
CG_CVAR( cg_muzzleFlash, "cg_muzzleFlash", "1", CVAR_ARCHIVE )	// RWA: QL; 0 hides the flash on your own gun
CG_CVAR( cg_lightningStyle, "cg_lightningStyle", "0", CVAR_ARCHIVE )	// RWA: LG beam: 0 Original, 1 Thin, 2 Really Thin
CG_CVAR( cg_bubbleTrail, "cg_bubbleTrail", "1", CVAR_ARCHIVE )	// RWA: QL; 0 = no underwater bubble trails
CG_CVAR( cg_smoke_SG, "cg_smoke_SG", "1", CVAR_ARCHIVE )	// RWA: QL; 0 = no shotgun smoke puff
CG_CVAR( cg_smokeRadius_RL, "cg_smokeRadius_RL", "32", CVAR_ARCHIVE )	// RWA: QL; rocket smoke trail radius, 0 = none
CG_CVAR( cg_smokeRadius_GL, "cg_smokeRadius_GL", "64", CVAR_ARCHIVE )	// RWA: QL; grenade smoke trail radius, 0 = none
CG_CVAR( cg_simpleItems, "cg_simpleItems", "0", CVAR_ARCHIVE )
CG_CVAR( cg_addMarks, "cg_marks", "1", CVAR_ARCHIVE )
CG_CVAR( cg_lagometer, "cg_lagometer", "1", CVAR_ARCHIVE )
CG_CVAR( cg_railTrailTime, "cg_railTrailTime", "400", CVAR_ARCHIVE  )
CG_CVAR( cg_railTrailRadius, "cg_railTrailRadius", "0", CVAR_ARCHIVE  )
CG_CVAR( cg_gun_frame, "cg_gun_frame", "", CVAR_ROM )
CG_CVAR( cg_gun_x, "cg_gunX", "0", CVAR_ARCHIVE )
CG_CVAR( cg_gun_y, "cg_gunY", "0", CVAR_ARCHIVE )
CG_CVAR( cg_gun_z, "cg_gunZ", "0", CVAR_ARCHIVE )
CG_CVAR( cg_centertime, "cg_centertime", "3", CVAR_CHEAT )
CG_CVAR( cg_runpitch, "cg_runpitch", "0.002", CVAR_ARCHIVE )
CG_CVAR( cg_runroll, "cg_runroll", "0.005", CVAR_ARCHIVE )
CG_CVAR( cg_bobup , "cg_bobup", "0.005", CVAR_ARCHIVE )
CG_CVAR( cg_bobpitch, "cg_bobpitch", "0.002", CVAR_ARCHIVE )
CG_CVAR( cg_bobroll, "cg_bobroll", "0.002", CVAR_ARCHIVE )
/* RWA: view bob scale over cg_bobup / cg_bobpitch / cg_bobroll (TODO 29):
   0 = off, 1 = the full bob those cvars give; default 0.25 (Quake Live) */
CG_CVAR( cg_bob, "cg_bob", "0.25", CVAR_ARCHIVE )
CG_CVAR( s_ambient, "s_ambient", "1", CVAR_ARCHIVE )	// RWA: 0 mutes map speakers (target_speaker); jump pads stay
CG_CVAR( cg_swingSpeed, "cg_swingSpeed", "0.3", CVAR_CHEAT )
CG_CVAR( cg_animSpeed, "cg_animspeed", "1", CVAR_CHEAT )
CG_CVAR( cg_debugAnim, "cg_debuganim", "0", CVAR_CHEAT )
CG_CVAR( cg_debugPosition, "cg_debugposition", "0", CVAR_CHEAT )
CG_CVAR( cg_debugEvents, "cg_debugevents", "0", CVAR_CHEAT )
CG_CVAR( cg_errorDecay, "cg_errordecay", "100", 0 )
CG_CVAR( cg_nopredict, "cg_nopredict", "0", 0 )
CG_CVAR( cg_noPlayerAnims, "cg_noplayeranims", "0", CVAR_CHEAT )
CG_CVAR( cg_showmiss, "cg_showmiss", "0", 0 )
CG_CVAR( cg_footsteps, "cg_footsteps", "1", CVAR_CHEAT )
CG_CVAR( cg_tracerChance, "cg_tracerchance", "0.4", CVAR_CHEAT )
CG_CVAR( cg_tracerWidth, "cg_tracerwidth", "1", CVAR_CHEAT )
CG_CVAR( cg_tracerLength, "cg_tracerlength", "100", CVAR_CHEAT )
CG_CVAR( cg_thirdPersonRange, "cg_thirdPersonRange", "40", CVAR_CHEAT )
CG_CVAR( cg_thirdPersonAngle, "cg_thirdPersonAngle", "0", CVAR_CHEAT )
CG_CVAR( cg_thirdPerson, "cg_thirdPerson", "0", 0 )
CG_CVAR( cg_teamChatTime, "cg_teamChatTime", "3000", CVAR_ARCHIVE  )
CG_CVAR( cg_teamChatHeight, "cg_teamChatHeight", "8", CVAR_ARCHIVE  )	// RWA: was 0 (TODO 28)
CG_CVAR( cg_chatTime, "cg_chatTime", "3000", CVAR_ARCHIVE )	// RWA: HUD chat (TODO 28), ms a line stays
CG_CVAR( cg_chatHeight, "cg_chatHeight", "8", CVAR_ARCHIVE )	// RWA: HUD chat lines, 0 = off (chat only in the console)
CG_CVAR( cg_chatPosition, "cg_chatPosition", "0", CVAR_ARCHIVE )	// RWA: HUD chat: 0 bottom left, 1 top left
CG_CVAR( cg_autoAction, "cg_autoAction", "0", CVAR_ARCHIVE )	// RWA: QL; 1 demo per match, 2 end-of-match screenshot, 3 both
CG_CVAR( cg_drawHudscore, "cg_drawHudscore", "0", CVAR_ARCHIVE )	// RWA: 1 = mini scoreboard (short names) above the score boxes
CG_CVAR( cg_drawCenterPrint, "cg_drawCenterPrint", "1", CVAR_ARCHIVE )	// RWA: 0 hides all center prints (TODO 23)
CG_CVAR( cg_predictItems, "cg_predictItems", "1", CVAR_ARCHIVE )
#ifdef MISSIONPACK
CG_CVAR( cg_deferPlayers, "cg_deferPlayers", "0", CVAR_ARCHIVE )
#else
CG_CVAR( cg_deferPlayers, "cg_deferPlayers", "1", CVAR_ARCHIVE )
#endif
CG_CVAR( cg_drawTeamOverlay, "cg_drawTeamOverlay", "1", CVAR_ARCHIVE )	// RWA: 0 off, 1 top right (was default 0), 2 bottom right (TODO 7)
CG_CVAR( cg_teamOverlayUserinfo, "teamoverlay", "0", CVAR_ROM | CVAR_USERINFO )
CG_CVAR( cg_stats, "cg_stats", "0", 0 )
CG_CVAR( cg_teamChatsOnly, "cg_teamChatsOnly", "0", CVAR_ARCHIVE )
// the following variables are created in other parts of the system,
// but we also reference them here
CG_CVAR( cg_buildScript, "com_buildScript", "0", 0 )	// force loading of all possible data amd error on failures
CG_CVAR( cg_paused, "cl_paused", "0", CVAR_ROM )
CG_CVAR( cg_blood, "com_blood", "1", CVAR_ARCHIVE )
#ifdef MISSIONPACK
CG_CVAR( cg_redTeamName, "g_redteam", "", CVAR_SERVERINFO | CVAR_USERINFO )
CG_CVAR( cg_blueTeamName, "g_blueteam", "", CVAR_SERVERINFO | CVAR_USERINFO )
CG_CVAR( cg_currentSelectedPlayer, "cg_currentSelectedPlayer", "0", CVAR_ARCHIVE )
CG_CVAR( cg_currentSelectedPlayerName, "cg_currentSelectedPlayerName", "", CVAR_ARCHIVE )
CG_CVAR( cg_singlePlayer, "ui_singlePlayerActive", "0", CVAR_USERINFO )
CG_CVAR( cg_singlePlayerActive, "ui_singlePlayerActive", "0", CVAR_USERINFO )
CG_CVAR( cg_recordSPDemo, "ui_recordSPDemo", "0", CVAR_ARCHIVE )
CG_CVAR( cg_recordSPDemoName, "ui_recordSPDemoName", "", CVAR_ARCHIVE )
/* RWA: cg_hudFiles / TA HUD removed; cgame uses the stock Quake 3 HUD */
#endif
CG_CVAR( cg_cameraOrbit, "cg_cameraOrbit", "0", CVAR_CHEAT )
CG_CVAR( cg_cameraOrbitDelay, "cg_cameraOrbitDelay", "50", CVAR_ARCHIVE )
CG_CVAR( cg_timescaleFadeEnd, "cg_timescaleFadeEnd", "1", 0 )
CG_CVAR( cg_timescaleFadeSpeed, "cg_timescaleFadeSpeed", "0", 0 )
CG_CVAR( cg_timescale, "timescale", "1", 0 )
CG_CVAR( cg_scorePlum, "cg_scorePlums", "1", CVAR_USERINFO | CVAR_ARCHIVE )
CG_CVAR( cg_damagePlum, "cg_damagePlum", "g mg sg gl rl lg rg pg bfg gh cg ng pl hmg", CVAR_ARCHIVE )	// RWA: QL damage numbers, all weapons
CG_CVAR( cg_damagePlumColorStyle, "cg_damagePlumColorStyle", "1", CVAR_ARCHIVE )	// RWA: 1 fade, 2 damage colors, 3 weapon colors
CG_CVAR( cg_crosshairHitStyle, "cg_crosshairHitStyle", "1", CVAR_ARCHIVE )	// RWA: QL default Damage Color
CG_CVAR( cg_crosshairHitTime, "cg_crosshairHitTime", "200", CVAR_ARCHIVE )	// RWA: ms
CG_CVAR( cg_waterWarp, "cg_waterWarp", "1", CVAR_ARCHIVE )	// RWA: QL default on
CG_CVAR( cg_vignette, "cg_vignette", "0", CVAR_ARCHIVE )	// RWA: QL default off
CG_CVAR( cg_smoothClients, "cg_smoothClients", "0", CVAR_USERINFO | CVAR_ARCHIVE )
CG_CVAR( cg_cameraMode, "com_cameraMode", "0", CVAR_CHEAT )
CG_CVAR( cg_noTaunt, "cg_noTaunt", "0", CVAR_ARCHIVE )
CG_CVAR( cg_noProjectileTrail, "cg_noProjectileTrail", "0", CVAR_ARCHIVE )
CG_CVAR( cg_smallFont, "ui_smallFont", "0.25", CVAR_ARCHIVE )
CG_CVAR( cg_bigFont, "ui_bigFont", "0.4", CVAR_ARCHIVE )
CG_CVAR( cg_oldRail, "cg_oldRail", "1", CVAR_ARCHIVE )
CG_CVAR( cg_oldRocket, "cg_oldRocket", "1", CVAR_ARCHIVE )
CG_CVAR( cg_oldPlasma, "cg_oldPlasma", "1", CVAR_ARCHIVE )
/* RWA: CVAR_ROM 1.0 — first-person lightning always aims at the current view.
   Stock / Missionpack / MP+ / baseq3a default was 0.0 CVAR_ARCHIVE. */
CG_CVAR( cg_trueLightning, "cg_trueLightning", "1.0", CVAR_ROM )
/* RWA: strength of the view kick when hit (TODO 29): 0 = none, 1 = stock;
   default 0.25 (Quake Live). Was a timing multiplier with default 0. */
CG_CVAR( cg_kickScale, "cg_kickScale", "0.25", CVAR_ARCHIVE )
/* RWA: alpha (0-255) of the blood flash when hit by an enemy / by a
   teammate (TODO 29); 0 = off, default 200 (the stock flash) */
CG_CVAR( cg_screenDamageAlpha, "cg_screenDamageAlpha", "200", CVAR_ARCHIVE )
CG_CVAR( cg_screenDamageAlphaTeam, "cg_screenDamageAlphaTeam", "200", CVAR_ARCHIVE )
/* RWA: kill feedback (TODO 32). cg_hitBeep 0 off, 1 single tone, 2 by damage
   (default); cg_killBeep 0 off (default), 1 ding, 2 cha-ching, 3 gong, 4 rimshot.
   Replaces cg_hitSounds and the armor-based hit sounds. */
CG_CVAR( cg_hitBeep, "cg_hitBeep", "2", CVAR_ARCHIVE )
CG_CVAR( cg_killBeep, "cg_killBeep", "0", CVAR_ARCHIVE )
CG_CVAR( cg_enemyModel, "cg_enemyModel", "", CVAR_ARCHIVE )
CG_CVAR( cg_enemyColors, "cg_enemyColors", "", CVAR_ARCHIVE )
CG_CVAR( cg_teamModel, "cg_teamModel", "", CVAR_ARCHIVE )
CG_CVAR( cg_teamColors, "cg_teamColors", "", CVAR_ARCHIVE )
CG_CVAR( cg_deadBodyDarken, "cg_deadBodyDarken", "1", CVAR_ARCHIVE )
CG_CVAR( cg_fovAdjust, "cg_fovAdjust", "0", CVAR_ARCHIVE )
CG_CVAR( cg_followKiller, "cg_followKiller", "0", CVAR_ARCHIVE )
/* RWA-UNLAGGED: CVAR_ROM 1 — predict all hitscan (unlagged is always on, no g_unlagged)
   (Unlagged 2.01 / RWA 0.3.1 default was 1 ARCHIVE: 1=all 2=sg 4=mg 16=rail). */
CG_CVAR( cg_delag, "cg_delag", "1", CVAR_ROM )
/* RWA-UNLAGGED: rewind AABB debug — cheats only */
CG_CVAR( cg_drawBBox, "cg_drawBBox", "0", CVAR_CHEAT )
/* RWA-UNLAGGED: rocket/plasma visual nudge */
CG_CVAR( cg_projectileNudge, "cg_projectileNudge", "0", CVAR_ARCHIVE )
CG_CVAR( cg_predictTeleport, "cg_predictTeleport", "1", CVAR_ARCHIVE )	// RWA: predict teleports with one destination (Ratmod)

#undef CG_CVAR
