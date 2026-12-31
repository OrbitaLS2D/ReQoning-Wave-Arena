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
#define RWA_DAMAGE_MG	5	// RWA: machinegun, every mode (QL g_damage_mg)
#define RWA_DAMAGE_TEAM_MG	5	// RWA: machinegun in team modes, same as every mode
#define RWA_DAMAGE_SG				5		// RWA: shotgun, per pellet (QL value; was 10)
#define RWA_SG_PELLETS				20		// RWA: shotgun pellet count, the three rings below, no center pellet (QL)
#define RWA_SG_PELLET_SPREAD		750		// RWA: shotgun spread, outer ring radius in DEFAULT_SHOTGUN_SPREAD units (QL; was 800)
// RWA: fixed shotgun pattern, the same every shot (BG_ShotgunPelletOffset), as QL.
// Ring radii are 250, 500 and 750; pellets in a ring are evenly spaced from the
// start angle. Counts must add up to RWA_SG_PELLETS.
#define RWA_SG_RING1_COUNT			6		// RWA: inner ring pellets
#define RWA_SG_RING1_FRACTION		( 250.0f / 750.0f )	// RWA: inner ring radius / spread
#define RWA_SG_RING1_START			0.0f	// RWA: inner ring first pellet angle, degrees
#define RWA_SG_RING2_COUNT			6		// RWA: middle ring pellets
#define RWA_SG_RING2_FRACTION		( 500.0f / 750.0f )	// RWA: middle ring radius / spread
#define RWA_SG_RING2_START			38.873f	// RWA: middle ring first pellet angle, degrees (QL offset: 30 radians, less full turns)
#define RWA_SG_RING3_COUNT			8		// RWA: outer ring pellets
#define RWA_SG_RING3_FRACTION		1.0f	// RWA: outer ring radius / spread
#define RWA_SG_RING3_START			0.0f	// RWA: outer ring first pellet angle, degrees
#define RWA_DAMAGE_GL				100		// RWA: grenade direct
#define RWA_SPLASH_DAMAGE_GL		100		// RWA: grenade splash
#define RWA_SPLASH_RADIUS_GL		150		// RWA: grenade splash radius
#define RWA_DAMAGE_RL				100		// RWA: rocket direct
#define RWA_SPLASH_DAMAGE_RL		84		// RWA: rocket splash (QL g_splashdamage_rl 84; was 100)
#define RWA_SPLASH_RADIUS_RL		120		// RWA: rocket splash radius
#define RWA_VELOCITY_RL	1000	// RWA: rocket speed (QL g_velocity_rl)
#define RWA_DAMAGE_LG	6	// RWA: lightning per hit (QL g_damage_lg)
#define RWA_DAMAGE_RG	80	// RWA: railgun (QL g_damage_rg)
#define RWA_DAMAGE_PG				20		// RWA: plasma direct
#define RWA_SPLASH_DAMAGE_PG		15		// RWA: plasma splash
#define RWA_SPLASH_RADIUS_PG		20		// RWA: plasma splash radius
#define RWA_DAMAGE_BFG				100		// RWA: BFG direct
#define RWA_SPLASH_DAMAGE_BFG		100		// RWA: BFG splash
#define RWA_SPLASH_RADIUS_BFG	80	// RWA: BFG splash radius (QL g_splashradius_bfg)
#define RWA_DAMAGE_NG	12	// RWA: nailgun, per nail (QL g_damage_ng)
#define RWA_DAMAGE_PL				100		// RWA: prox mine
#define RWA_SPLASH_RADIUS_PL		150		// RWA: prox mine splash radius
#define RWA_DAMAGE_CG	8	// RWA: chaingun (QL g_damage_cg)

#define RWA_VELOCITY_BFG			1800	// RWA: BFG speed (QL g_velocity_bfg)
#define RWA_FIRE_BFG_MS				300		// RWA: BFG fire interval (QL weapon_reload_bfg)
#define RWA_SPREAD_MG				150		// RWA: machinegun spread (QL)
#define RWA_GAUNTLET_RANGE			48.0f	// RWA: gauntlet reach from the eye, standing (QL 5 + 43)
#define RWA_GAUNTLET_RANGE_DUCKED	46.0f	// RWA: gauntlet reach from the eye, ducked (QL 3 + 43)

#define RWA_NAIL_COUNT				10		// RWA: nails per shot (QL g_nailcount)
#define RWA_NAIL_SPREAD				400		// RWA: nail spread (QL g_nailspread)
#define RWA_NAIL_SPEED				1000	// RWA: minimum nail speed (QL g_nailspeed)
#define RWA_NAIL_SPEED_RANDOM		1800	// RWA: added random nail speed: 1000 to 2800 (QL)
#define RWA_NAIL_LIFETIME_MS		4500	// RWA: nail lifetime (QL); RWA nails do not bounce

// RWA: chaingun in ca-type modes acts as QL's Heavy Machinegun, without spin-up
#define RWA_DAMAGE_HMG				8		// RWA: QL g_damage_hmg
#define RWA_FIRE_HMG_MS				75		// RWA: QL weapon_reload_hmg
#define RWA_SPREAD_HMG				350		// RWA: QL HMG_SPREAD

// RWA: chaingun in every other mode, QL's chaingun with spin-up
#define RWA_FIRE_CG_MS				50		// RWA: QL weapon_reload_cg; doubled until fully spun up
#define RWA_SPREAD_CG_MIN			700		// RWA: QL CHAINGUN_SPREAD_MIN, widening to twice this
#define RWA_CG_SPIN_MAX				1000	// RWA: fully spun up

#endif
