/*
===========================================================================
ReQoning Wave Arena - cg_help.h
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
// Editable client game (cgame) help text for RWA cvars and commands.
// Format: first line is the short description; remaining lines are full help.

#ifndef CG_HELP_H
#define CG_HELP_H

// --- Weapons & View ---

#define help_cg_fov \
"horizontal field of view in degrees\n" \
"Default is " S_COLOR_VAL "100" S_COLOR_HELP ". Higher values show more peripheral vision."

#define help_cg_fovAdjust \
"aspect-ratio FOV adjustment mode\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Standard horizontal scaling\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Maintain vertical FOV on widescreen monitors"

#define help_cg_zoomfov \
"field of view in degrees while holding " S_COLOR_CMD "+zoom" S_COLOR_HELP "\n" \
"Default is " S_COLOR_VAL "22.5" S_COLOR_HELP "."

#define help_cg_drawGun \
"controls visibility of the first-person weapon model\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hidden\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Visible"

#define help_cg_autoswitch \
"automatically switches to a newly picked up weapon\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled (keep current weapon)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_cg_trueShotgun \
"visual shotgun pellet pattern style\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Random-looking visual scatter\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Draw the actual fixed pellet pattern (visual only)"

#define help_cg_muzzleFlash \
"first-person weapon muzzle flash visibility\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hide muzzle flash on your own weapon\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Show muzzle flash"

#define help_cg_lightningStyle \
"Lightning Gun beam visual thickness\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Original\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Thin\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Really thin"

#define help_cg_bubbleTrail \
"underwater projectile bubble trails\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_cg_smoke_SG \
"shotgun muzzle smoke puff\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_cg_smokeRadius_RL \
"rocket smoke trail puff radius\n" \
"Default is " S_COLOR_VAL "32" S_COLOR_HELP ". Set to " S_COLOR_VAL "0 " S_COLOR_HELP "to disable rocket smoke trails."

#define help_cg_smokeRadius_GL \
"grenade smoke trail puff radius\n" \
"Default is " S_COLOR_VAL "64" S_COLOR_HELP ". Set to " S_COLOR_VAL "0 " S_COLOR_HELP "to disable grenade smoke trails."

#define help_cg_railTrailTime \
"duration in milliseconds that railgun trails remain visible\n" \
"Default is " S_COLOR_VAL "400" S_COLOR_HELP "."

#define help_cg_railTrailRadius \
"railgun spiral ring radius (0 uses standard radius)"

#define help_cg_oldRail \
"railgun beam rendering style\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Modern core/rings\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Classic Q3 railgun beam"

#define help_cg_oldRocket \
"rocket explosion and trail style\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Modern\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Classic Q3 style"

#define help_cg_oldPlasma \
"plasma bolt visual style\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Modern\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Classic Q3 style"

#define help_cg_trueLightning \
"Lightning Gun beam responsiveness (read-only: locked to 1.0 in RWA)"

#define help_cg_gunX \
"first-person weapon forward/back offset"

#define help_cg_gunY \
"first-person weapon left/right offset"

#define help_cg_gunZ \
"first-person weapon up/down offset"

#define help_cg_brassTime \
"duration in milliseconds that ejected shell casings stay on the floor\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disable ejected shells"

#define help_cg_bob \
"overall view bobbing scale while moving\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= No view bobbing\n" \
"Default is " S_COLOR_VAL "0.25" S_COLOR_HELP "."

#define help_cg_kickScale \
"screen recoil/kick intensity when taking damage\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= No damage kick\n" \
"Default is " S_COLOR_VAL "0.25" S_COLOR_HELP "."

#define help_cg_screenDamageAlpha \
"opacity of the red screen flash when taking damage (0-255)\n" \
"Default is " S_COLOR_VAL "200" S_COLOR_HELP "; set to " S_COLOR_VAL "0 " S_COLOR_HELP "to disable."

#define help_cg_screenDamageAlphaTeam \
"opacity of the screen flash when taking friendly fire (0-255)\n" \
"Default is " S_COLOR_VAL "200" S_COLOR_HELP "; set to " S_COLOR_VAL "0 " S_COLOR_HELP "to disable."

// --- HUD, Crosshair & Chat ---

#define help_cg_draw2D \
"toggles the entire 2D HUD overlay\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hide HUD\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Show HUD"

#define help_cg_drawStatus \
"toggles the bottom health, armor, and ammo status bar"

#define help_cg_drawTimer \
"displays the match clock on the HUD\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hidden\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Visible"

#define help_cg_drawFPS \
"displays the framerate counter (FPS) in the top-right corner\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hidden\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Visible"

#define help_cg_drawSpeed \
"displays your horizontal movement speed in units per second (UPS)\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hidden\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Visible"

#define help_cg_drawSnapshot \
"displays network snapshot debug counters on the HUD"

#define help_cg_draw3dIcons \
"renders 3D rotating HUD icons instead of 2D icons"

#define help_cg_drawIcons \
"toggles HUD status icons"

#define help_cg_drawAmmoWarning \
"displays Low Ammo and Out of Ammo warnings on the HUD"

#define help_cg_drawWeaponSelect \
"shows the weapon bar when switching weapons"

#define help_cg_drawCrosshair \
"selects the crosshair style (0 hides the crosshair)\n" \
"Default is " S_COLOR_VAL "4" S_COLOR_HELP "."

#define help_cg_drawCrosshairNames \
"shows the targeted player's name under the crosshair\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_cg_crosshairColor \
"crosshair color index (1-9, when " S_COLOR_CVAR "cg_crosshairHealth " S_COLOR_HELP "is 0)\n" \
"Default is " S_COLOR_VAL "7 " S_COLOR_HELP "(white)."

#define help_cg_crosshairSize \
"crosshair size in virtual 640x480 pixels\n" \
"Default is " S_COLOR_VAL "24" S_COLOR_HELP "."

#define help_cg_crosshairHealth \
"tints the crosshair color based on your current health\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Use " S_COLOR_CVAR "cg_crosshairColor" S_COLOR_HELP "\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Color by health"

#define help_cg_crosshairX \
"horizontal crosshair offset in virtual pixels"

#define help_cg_crosshairY \
"vertical crosshair offset in virtual pixels"

#define help_cg_drawRewards \
"displays award medals (Impressive, Excellent, Humiliation, etc.) on the HUD"

#define help_cg_drawRewardsRowSize \
"number of award medals shown side by side (1-9)\n" \
"Default is " S_COLOR_VAL "1" S_COLOR_HELP "."

#define help_cg_wstatsTime \
"seconds the end-of-match weapon stats panel stays visible\n" \
"Default is " S_COLOR_VAL "15" S_COLOR_HELP ". Set to " S_COLOR_VAL "0 " S_COLOR_HELP "to keep it up until Tab is pressed."

#define help_cg_lagometer \
"displays the network lagometer graph on the HUD\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hidden\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Visible"

#define help_cg_drawTeamOverlay \
"controls the teammate status overlay in team modes\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Off\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Top right (default)\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Bottom right"

#define help_cg_drawHudscore \
"displays a compact mini scoreboard with short names above the score boxes\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Off\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= On"

#define help_cg_drawCenterPrint \
"controls center-screen announcements and notices\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hide center prints\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Show center prints"

#define help_cg_chatTime \
"milliseconds that HUD chat lines remain visible\n" \
"Default is " S_COLOR_VAL "3000" S_COLOR_HELP "."

#define help_cg_chatHeight \
"maximum number of HUD chat lines shown on screen\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Off (chat appears in console only)\n" \
"Default is " S_COLOR_VAL "8" S_COLOR_HELP "."

#define help_cg_chatPosition \
"screen corner for HUD chat lines\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Bottom left\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Top left"

#define help_cg_teamChatTime \
"milliseconds that team chat lines remain visible on the HUD"

#define help_cg_teamChatHeight \
"maximum number of team chat lines shown on the HUD"

#define help_cg_teamChatsOnly \
"filters HUD chat to show team messages only"

#define help_cg_scorePlums \
"shows floating score numbers above fragged players and captures"

// --- Player, Models, Audio & Effects ---

#define help_cg_autoHop \
"hold-jump auto-hopping preference (if allowed by server " S_COLOR_CVAR "pmove_AutoHop" S_COLOR_HELP ")\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Must release and press jump for each hop\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Holding jump keeps hopping automatically"

#define help_shortName \
"short player name (up to 5 characters) used in compact HUD elements\n" \
"Leave empty to use the first 5 characters of " S_COLOR_CVAR "name" S_COLOR_HELP "."

#define help_clan \
"clan tag (up to 5 characters) displayed next to your name on the scoreboard\n" \
"Letters, digits and symbols are kept; color codes are kept and not counted."

#define help_cg_hitBeep \
"hit confirmation sound mode when damaging enemies\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Single uniform hit beep\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Damage-pitched hit beeps (4 tiers by damage)"

#define help_cg_killBeep \
"sound played when you frag an enemy\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Ding\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Cha-ching\n" \
S_COLOR_VAL "    3 " S_COLOR_HELP "= Gong\n" \
S_COLOR_VAL "    4 " S_COLOR_HELP "= Rimshot"

#define help_s_ambient \
"toggles map ambient speaker sounds (jump pads stay audible)\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Mute map ambient speakers\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Play ambient speakers"

#define help_cg_enemyModel \
"forces all enemies to render using the specified player model/skin\n" \
"Example: " S_COLOR_VAL "keel/pm " S_COLOR_HELP "(leave empty to use each player's chosen model)."

#define help_cg_enemyColors \
"overrides enemy brightskin colors (head, torso, legs color codes)\n" \
"Example: " S_COLOR_VAL "2222 " S_COLOR_HELP "for bright green (leave empty for default team/model colors)."

#define help_cg_teamModel \
"forces teammates to render using the specified player model/skin\n" \
"Leave empty to use each teammate's chosen model."

#define help_cg_teamColors \
"overrides teammate brightskin colors (head, torso, legs color codes)\n" \
"Leave empty for default team colors."

#define help_cg_deadBodyDarken \
"darkens dead player bodies to distinguish them from live players\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Normal brightness\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Darken corpses"

#define help_cg_simpleItems \
"replaces 3D map item pickups with flat 2D sprites for visibility and speed\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= 3D item models\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= 2D simple item sprites"

#define help_cg_marks \
"renders bullet, scorch, and blast marks on walls and floors"

#define help_cg_gibs \
"renders gibs when players are gibbed"

#define help_cg_shadows \
"player shadow style\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Off\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Simple blob shadow\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Stencil shadow\n" \
S_COLOR_VAL "    3 " S_COLOR_HELP "= Projected shadow"

#define help_cg_noTaunt \
"disables player taunt voice lines when set to 1"

#define help_cg_noProjectileTrail \
"disables smoke and particle trails on rockets and grenades when set to 1"

#define help_cg_autoAction \
"automatic demo recording and end-of-match screenshot bitmask\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Off\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Record a demo for every match\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Take an end-of-match scoreboard screenshot\n" \
S_COLOR_VAL "    3 " S_COLOR_HELP "= Both demo and screenshot"

#define help_cg_followKiller \
"automatically switches spectator camera to your killer\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Off\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Follow killer"

#define help_cg_deferPlayers \
"defers loading new player models until you respawn or view the scoreboard"

#define help_cg_predictItems \
"enables client-side prediction of item pickups"

#define help_cg_predictTeleport \
"predicts teleportation locally for teleporters with a single destination"

#define help_cg_delag \
"client-side unlagged hitscan compensation (read-only: enabled in RWA)"

#define help_cg_projectileNudge \
"time nudge (in ms) applied to enemy projectiles to compensate for ping\n" \
"Default is " S_COLOR_VAL "0" S_COLOR_HELP "."

#define help_cg_smoothClients \
"smooths other players' movement between snapshots"

#define help_cg_thirdPerson \
"toggles third-person camera view (cheat-protected on live servers)"

// --- CGame Console Commands ---

#define help_gt \
"prints the current gametype/mode name and ruleset"

#define help_scores \
"displays the match scoreboard while held (" S_COLOR_CMD "+scores" S_COLOR_HELP " / " S_COLOR_CMD "-scores" S_COLOR_HELP ")"

#define help_wstats \
"displays the weapon accuracy and match stats panel while held (" S_COLOR_CMD "+wstats" S_COLOR_HELP " / " S_COLOR_CMD "-wstats" S_COLOR_HELP ")"

#define help_zoom \
"zooms the camera to " S_COLOR_CVAR "cg_zoomfov " S_COLOR_HELP "while held (" S_COLOR_CMD "+zoom" S_COLOR_HELP " / " S_COLOR_CMD "-zoom" S_COLOR_HELP ")"

#define help_weapnext \
"switches to the next available weapon"

#define help_weapprev \
"switches to the previous available weapon"

#define help_weapon \
"selects a weapon by slot number\n" \
"Usage: " S_COLOR_CMD "weapon " S_COLOR_VAL "<1-13>"

#define help_lastweapon \
"switches back to your previously equipped weapon"

#define help_viewpos \
"prints your current world coordinates (x y z) and view yaw angle"

#define help_sizeup \
"increases the 3D viewport size (" S_COLOR_CVAR "cg_viewsize" S_COLOR_HELP ")"

#define help_sizedown \
"decreases the 3D viewport size (" S_COLOR_CVAR "cg_viewsize" S_COLOR_HELP ")"

#define help_tell_target \
"sends a private chat message to the player under your crosshair"

#define help_tell_attacker \
"sends a private chat message to the player who last damaged you"

#define help_loaddefered \
"loads any deferred player models immediately"

#endif // CG_HELP_H
