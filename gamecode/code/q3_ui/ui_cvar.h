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

#ifdef EXTERN_UI_CVAR
	#define UI_CVAR( vmCvar, cvarName, defaultString, cvarFlags ) extern vmCvar_t vmCvar;
#endif

#ifdef DECLARE_UI_CVAR
	#define UI_CVAR( vmCvar, cvarName, defaultString, cvarFlags ) vmCvar_t vmCvar;
#endif

#ifdef UI_CVAR_LIST
	#define UI_CVAR( vmCvar, cvarName, defaultString, cvarFlags ) { & vmCvar, cvarName, defaultString, cvarFlags },
#endif

UI_CVAR( ui_shortName, "shortName", "", CVAR_USERINFO | CVAR_ARCHIVE )	// RWA: short name (TODO 30), "" = first 5 of the name
UI_CVAR( ui_clan, "clan", "", CVAR_USERINFO | CVAR_ARCHIVE )	// RWA: clan tag (/clan), Setup > Player
UI_CVAR( ui_autoHop, "cg_autoHop", "1", CVAR_USERINFO | CVAR_ARCHIVE )	// RWA: cg_autoHop, registered here so Game Options shows the default before cgame loads
// RWA: every Preferences cvar the cgame owns, registered here too (same
// default and flags as cg_cvar.h) so the page shows the real defaults before
// a map has loaded and a change made from the main menu is archived (kept
// after /quit) instead of becoming a plain temporary cvar.
UI_CVAR( ui_pref_drawFPS, "cg_drawFPS", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawTimer, "cg_drawTimer", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_lagometer, "cg_lagometer", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawAmmoWarning, "cg_drawAmmoWarning", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawSpeed, "cg_drawSpeed", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawWeaponSelect, "cg_drawWeaponSelect", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawTeamOverlay, "cg_drawTeamOverlay", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawHudscore, "cg_drawHudscore", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawRewards, "cg_drawRewards", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawCenterPrint, "cg_drawCenterPrint", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_simpleItems, "cg_simpleItems", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_predictItems, "cg_predictItems", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_followKiller, "cg_followKiller", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_smoothClients, "cg_smoothClients", "0", CVAR_USERINFO | CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_deferPlayers, "cg_deferPlayers", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_autoAction, "cg_autoAction", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_fov, "cg_fov", "100", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_zoomfov, "cg_zoomfov", "22.5", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_fovAdjust, "cg_fovAdjust", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_drawGun, "cg_drawGun", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_bob, "cg_bob", "0.25", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_kickScale, "cg_kickScale", "0.25", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_screenDamageAlpha, "cg_screenDamageAlpha", "200", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_chatPosition, "cg_chatPosition", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_chatHeight, "cg_chatHeight", "8", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_chatTime, "cg_chatTime", "3000", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_teamChatHeight, "cg_teamChatHeight", "8", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_teamChatTime, "cg_teamChatTime", "3000", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_teamChatsOnly, "cg_teamChatsOnly", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_hitBeep, "cg_hitBeep", "2", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_killBeep, "cg_killBeep", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_ambient, "s_ambient", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_blood, "com_blood", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_gibs, "cg_gibs", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_deadBodyDarken, "cg_deadBodyDarken", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_shadows, "cg_shadows", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_muzzleFlash, "cg_muzzleFlash", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_oldRail, "cg_oldRail", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_lightningStyle, "cg_lightningStyle", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_bubbleTrail, "cg_bubbleTrail", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_smoke_SG, "cg_smoke_SG", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_smokeRadius_RL, "cg_smokeRadius_RL", "32", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_smokeRadius_GL, "cg_smokeRadius_GL", "64", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_trueShotgun, "cg_trueShotgun", "0", CVAR_ARCHIVE )
UI_CVAR( ui_pref_scorePlums, "cg_scorePlums", "1", CVAR_USERINFO | CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_damagePlum, "cg_damagePlum", "g mg sg gl rl lg rg pg bfg gh cg ng pl hmg", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_damagePlumColorStyle, "cg_damagePlumColorStyle", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_crosshairHitStyle, "cg_crosshairHitStyle", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_crosshairHealth, "cg_crosshairHealth", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_waterWarp, "cg_waterWarp", "1", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_vignette, "cg_vignette", "0", CVAR_ARCHIVE )	// RWA: Preferences
UI_CVAR( ui_pref_gunY, "cg_gunY", "0", CVAR_ARCHIVE )	// RWA: Preferences	// RWA: Preferences
// RWA: Start Server > Server "Match Start" values are these server cvars (same defaults as g_cvar.h)
// RWA: Practice: 1 while a game started from the Practice menu runs (the
// Esc menu shows the practice version), and the last mode and bot skill picked
UI_CVAR( ui_practice, "ui_practice", "0", 0 )	// RWA
UI_CVAR( ui_practiceMode, "ui_practiceMode", "ffa", CVAR_ARCHIVE )	// RWA
UI_CVAR( ui_practiceSkill, "ui_practiceSkill", "3", CVAR_ARCHIVE )	// RWA: 0 = Random, 1..5
UI_CVAR( ui_matchMinPlayers, "g_minPlayers", "2", CVAR_ARCHIVE )	// RWA
UI_CVAR( ui_matchMaxPlayers, "g_maxPlayers", "0", CVAR_ARCHIVE )	// RWA
UI_CVAR( ui_matchReadyPercentage, "sv_warmupReadyPercentage", "0.51", CVAR_ARCHIVE )	// RWA
UI_CVAR( ui_ffa_fraglimit, "ui_ffa_fraglimit", "20", CVAR_ARCHIVE )
UI_CVAR( ui_ffa_timelimit, "ui_ffa_timelimit", "0", CVAR_ARCHIVE )

UI_CVAR( ui_tourney_fraglimit, "ui_tourney_fraglimit", "0", CVAR_ARCHIVE )
UI_CVAR( ui_tourney_timelimit, "ui_tourney_timelimit", "15", CVAR_ARCHIVE )

UI_CVAR( ui_team_fraglimit, "ui_team_fraglimit", "0", CVAR_ARCHIVE )
UI_CVAR( ui_team_timelimit, "ui_team_timelimit", "20", CVAR_ARCHIVE )
UI_CVAR( ui_team_friendly, "ui_team_friendly",  "1", CVAR_ARCHIVE )

UI_CVAR( ui_ctf_capturelimit, "ui_ctf_capturelimit", "8", CVAR_ARCHIVE )
UI_CVAR( ui_ctf_timelimit, "ui_ctf_timelimit", "30", CVAR_ARCHIVE )
UI_CVAR( ui_ctf_friendly, "ui_ctf_friendly",  "0", CVAR_ARCHIVE )

UI_CVAR( ui_arenasFile, "g_arenasFile", "", CVAR_INIT|CVAR_ROM )
UI_CVAR( ui_botsFile, "g_botsFile", "", CVAR_ARCHIVE|CVAR_LATCH )
// RWA: ui_spScores1-5, ui_spAwards and ui_spSelection removed with the Single Player menus
UI_CVAR( ui_spVideos, "g_spVideos", "", CVAR_ARCHIVE )
UI_CVAR( ui_botSkill, "bot_skill", "3", CVAR_ARCHIVE )


UI_CVAR( ui_browserMaster, "ui_browserMaster", "0", CVAR_ARCHIVE )
UI_CVAR( ui_browserGameType, "ui_browserGameType", "0", CVAR_ARCHIVE )
UI_CVAR( ui_browserSortKey, "ui_browserSortKey", "4", CVAR_ARCHIVE )
UI_CVAR( ui_browserShowFull, "ui_browserShowFull", "1", CVAR_ARCHIVE )
UI_CVAR( ui_browserShowEmpty, "ui_browserShowEmpty", "1", CVAR_ARCHIVE )

UI_CVAR( ui_brassTime, "cg_brassTime", "2500", CVAR_ARCHIVE )
UI_CVAR( ui_drawCrosshair, "cg_drawCrosshair", "4", CVAR_ARCHIVE )
UI_CVAR( ui_drawCrosshairNames, "cg_drawCrosshairNames", "1", CVAR_ARCHIVE )
UI_CVAR( ui_marks, "cg_marks", "1", CVAR_ARCHIVE )

UI_CVAR( ui_server1, "server1", "", CVAR_ARCHIVE )
UI_CVAR( ui_server2, "server2", "", CVAR_ARCHIVE )
UI_CVAR( ui_server3, "server3", "", CVAR_ARCHIVE )
UI_CVAR( ui_server4, "server4", "", CVAR_ARCHIVE )
UI_CVAR( ui_server5, "server5", "", CVAR_ARCHIVE )
UI_CVAR( ui_server6, "server6", "", CVAR_ARCHIVE )
UI_CVAR( ui_server7, "server7", "", CVAR_ARCHIVE )
UI_CVAR( ui_server8, "server8", "", CVAR_ARCHIVE )
UI_CVAR( ui_server9, "server9", "", CVAR_ARCHIVE )
UI_CVAR( ui_server10, "server10", "", CVAR_ARCHIVE )
UI_CVAR( ui_server11, "server11", "", CVAR_ARCHIVE )
UI_CVAR( ui_server12, "server12", "", CVAR_ARCHIVE )
UI_CVAR( ui_server13, "server13", "", CVAR_ARCHIVE )
UI_CVAR( ui_server14, "server14", "", CVAR_ARCHIVE )
UI_CVAR( ui_server15, "server15", "", CVAR_ARCHIVE )
UI_CVAR( ui_server16, "server16", "", CVAR_ARCHIVE )


#undef UI_CVAR
