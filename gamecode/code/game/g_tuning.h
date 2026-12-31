/*
===========================================================================
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions
Copyright (C) 1999-2005 Id Software, Inc.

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
along with ReQoning Wave Arena source code; if not, write to the Free Software
Foundation, Inc., 51 Franklin St, Fifth Floor, Boston, MA  02110-1301  USA
===========================================================================
*/

// RWA: tunable gameplay numbers. These used to be server cvars (g_speed,
// g_gravity, the respawn times, the weapon damage cvars, ...). They are
// hard-coded now so every RWA server plays the same; change them here and
// rebuild the QVMs. Values are the stock Quake III / Team Arena defaults the
// cvars had. Per-mode differences (rail jump, grapple) are mode-table fields
// in bg_misc.c, not constants here.
// Shared by game and cgame (cgame needs the shotgun pattern), so keep it
// constants only.
#ifndef G_TUNING_H
#define G_TUNING_H

// RWA: movement / physics (was g_speed, g_gravity, g_knockback)
#define RWA_SPEED					320		// RWA: player run speed
#define RWA_GRAVITY					800		// RWA: world gravity
#define RWA_KNOCKBACK				1000	// RWA: knockback scale
#define RWA_QUAD_FACTOR				3		// RWA: quad damage multiplier (was g_quadfactor)

// RWA: item respawn times in seconds (was g_<item>Respawn / g_<item>TeamRespawn)
#define RWA_RESPAWN_WEAPON			5		// RWA: weapons, FFA and duel
#define RWA_RESPAWN_WEAPON_TEAM		5		// RWA: weapons, team modes
#define RWA_RESPAWN_AMMO			5		// RWA: ammo, FFA and duel
#define RWA_RESPAWN_AMMO_TEAM		5		// RWA: ammo, team modes
#define RWA_RESPAWN_ARMOR			25		// RWA: armor, FFA and duel
#define RWA_RESPAWN_ARMOR_TEAM		25		// RWA: armor, team modes
#define RWA_RESPAWN_HEALTH			35		// RWA: health, FFA and duel
#define RWA_RESPAWN_HEALTH_TEAM		35		// RWA: health, team modes
#define RWA_RESPAWN_MEGA			35		// RWA: megahealth, FFA and duel
#define RWA_RESPAWN_MEGA_TEAM		35		// RWA: megahealth, team modes
#define RWA_RESPAWN_POWERUP			120		// RWA: powerups, FFA and duel
#define RWA_RESPAWN_POWERUP_TEAM	120		// RWA: powerups, team modes
#define RWA_RESPAWN_HOLDABLE		60		// RWA: holdables, FFA and duel
#define RWA_RESPAWN_HOLDABLE_TEAM	60		// RWA: holdables, team modes

// RWA: off-hand grapple numbers (on/off is the mode-table "grapple" field)
#define RWA_GRAPPLE_DELAY_MS		400		// RWA: refire delay after a release (sent in CS_GAMEFX)
#define RWA_GRAPPLE_HOLD_SEC		0		// RWA: auto-release after this many seconds; 0 = never
#define RWA_GRAPPLE_SPEED			800		// RWA: hook projectile speed
#define RWA_GRAPPLE_PULL			800		// RWA: pull speed (sent in CS_GAMEFX for prediction)
#define RWA_GRAPPLE_DAMAGE			0		// RWA: hook hit damage
#define RWA_GRAPPLE_FAST_DELAY_MS	100		// RWA: rft fast off-hand hook refire delay
#define RWA_GRAPPLE_FAST_SPEED		2400	// RWA: rft fast off-hand hook projectile speed
#define RWA_GRAPPLE_FAST_PULL		1600	// RWA: rft fast off-hand hook pull speed

// RWA: Freeze Tag tuning (ft, ift, rft)
#define RWA_FREEZE_THAW_RADIUS		96.0f	// RWA: QL g_freezeThawRadius (96 units)
#define RWA_FREEZE_THAW_POINTS		2		// RWA: QL score bonus for thawing a teammate

// RWA: rail jump radius damage (on/off is the mode-table "railJump" field)
#define RWA_RAILJUMP_DAMAGE			100

// RWA: misc (were g_1FRespawn, g_loadCustomEnts, g_proxMineTimeout)
#define RWA_1F_RESPAWN				0		// RWA: 1: One Flag capper teleports back to a spawn after a cap
#define RWA_LOAD_CUSTOM_ENTS		0		// RWA: 1: also spawn entities from maps/<mapname>.add
#define RWA_PROXMINE_TIMEOUT_MS		20000	// RWA: proximity mine lifetime

// RWA: Overload / Harvester leftovers (the modes are gone from RWA; the
// entities still exist in the stock gametype code)
#define RWA_OBELISK_HEALTH			2500	// RWA: obelisk health
#define RWA_OBELISK_REGEN_PERIOD	1		// RWA: seconds between regen ticks
#define RWA_OBELISK_REGEN_AMOUNT	15		// RWA: health per regen tick
#define RWA_OBELISK_RESPAWN_DELAY	10		// RWA: seconds (sent in CS_GAMEFX)
#define RWA_CUBE_TIMEOUT			30		// RWA: harvester skull lifetime in seconds

// RWA: map item filters, same bitmasks the removeammo / removeitem /
// removepowerup cvars had (see docs/cvars/server.txt history). 0 = keep all.
#define RWA_REMOVE_AMMO				0
#define RWA_REMOVE_ITEM				0
#define RWA_REMOVE_POWERUP			0

// RWA: weapon numbers (were g_damage* / g_splash* / g_velocityRL / g_sgPellets*)
#define RWA_DAMAGE_G				50		// RWA: gauntlet
#define RWA_DAMAGE_MG				7		// RWA: machinegun
#define RWA_DAMAGE_TEAM_MG			5		// RWA: machinegun in team modes
#define RWA_DAMAGE_SG				5		// RWA: shotgun, per pellet (QL value; was 10)
#define RWA_SG_PELLETS				20		// RWA: shotgun pellet count, 1 center + the three rings below (QL count; was 11)
#define RWA_SG_PELLET_SPREAD		800		// RWA: shotgun spread, outer ring radius in DEFAULT_SHOTGUN_SPREAD units (was 700, random square)
// RWA: fixed shotgun pattern, the same every shot (BG_ShotgunPelletOffset).
// Ring radius is a fraction of RWA_SG_PELLET_SPREAD; pellets in a ring are
// evenly spaced from the start angle, and the start angles are staggered so
// the rings do not line up. Counts must add up to RWA_SG_PELLETS - 1.
#define RWA_SG_RING1_COUNT			4		// RWA: inner ring pellets
#define RWA_SG_RING1_FRACTION		0.33f	// RWA: inner ring radius / spread
#define RWA_SG_RING1_START			5.0f	// RWA: inner ring first pellet angle, degrees
#define RWA_SG_RING2_COUNT			6		// RWA: middle ring pellets
#define RWA_SG_RING2_FRACTION		0.66f	// RWA: middle ring radius / spread
#define RWA_SG_RING2_START			10.0f	// RWA: middle ring first pellet angle, degrees
#define RWA_SG_RING3_COUNT			9		// RWA: outer ring pellets
#define RWA_SG_RING3_FRACTION		1.0f	// RWA: outer ring radius / spread
#define RWA_SG_RING3_START			0.0f	// RWA: outer ring first pellet angle, degrees
#define RWA_DAMAGE_GL				100		// RWA: grenade direct
#define RWA_SPLASH_DAMAGE_GL		100		// RWA: grenade splash
#define RWA_SPLASH_RADIUS_GL		150		// RWA: grenade splash radius
#define RWA_DAMAGE_RL				100		// RWA: rocket direct
#define RWA_SPLASH_DAMAGE_RL		84		// RWA: rocket splash (QL g_splashdamage_rl 84; was 100)
#define RWA_SPLASH_RADIUS_RL		120		// RWA: rocket splash radius
#define RWA_VELOCITY_RL				900		// RWA: rocket speed
#define RWA_DAMAGE_LG				8		// RWA: lightning per hit
#define RWA_DAMAGE_RG				100		// RWA: railgun
#define RWA_DAMAGE_PG				20		// RWA: plasma direct
#define RWA_SPLASH_DAMAGE_PG		15		// RWA: plasma splash
#define RWA_SPLASH_RADIUS_PG		20		// RWA: plasma splash radius
#define RWA_DAMAGE_BFG				100		// RWA: BFG direct
#define RWA_SPLASH_DAMAGE_BFG		100		// RWA: BFG splash
#define RWA_SPLASH_RADIUS_BFG		120		// RWA: BFG splash radius
#define RWA_DAMAGE_NG				20		// RWA: nailgun
#define RWA_DAMAGE_PL				100		// RWA: prox mine
#define RWA_SPLASH_RADIUS_PL		150		// RWA: prox mine splash radius
#define RWA_DAMAGE_CG				7		// RWA: chaingun

#endif
