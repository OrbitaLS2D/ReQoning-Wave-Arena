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

#ifdef EXTERN_G_CVAR
	#define G_CVAR( vmCvar, cvarName, defaultString, cvarFlags, modificationCount, trackChange, teamShader ) extern vmCvar_t vmCvar;
#endif

#ifdef DECLARE_G_CVAR
	#define G_CVAR( vmCvar, cvarName, defaultString, cvarFlags, modificationCount, trackChange, teamShader ) vmCvar_t vmCvar;
#endif

#ifdef G_CVAR_LIST
	#define G_CVAR( vmCvar, cvarName, defaultString, cvarFlags, modificationCount, trackChange, teamShader ) { & vmCvar, cvarName, defaultString, cvarFlags, modificationCount, trackChange, teamShader },
#endif

// don't override the cheat state set by the system
G_CVAR( g_cheats, "sv_cheats", "", 0, 0, qfalse, qfalse )

//G_CVAR( g_restarted, "g_restarted", "0", CVAR_ROM, 0, qfalse, qfalse )
G_CVAR( g_mapname, "mapname", "", CVAR_SERVERINFO | CVAR_ROM, 0, qfalse, qfalse )
/* RWA: default 40 to match 0.3.1 net defaults (was 30) */
G_CVAR( sv_fps, "sv_fps", "40", CVAR_ARCHIVE | CVAR_SERVERINFO, 0, qfalse, qfalse )	// RWA: serverinfo so the client knows the server frame (projectile nudge)

// latched vars
G_CVAR( g_gametype, "g_gametype", "0", CVAR_SERVERINFO | CVAR_USERINFO | CVAR_LATCH, 0, qfalse, qfalse )
// RWA: mode system (plan step 1). g_mode is the running mode, set by the game
// on every map load / map_restart. g_modePending holds the mode picked with
// "mode <name>", callvote mode or map <name> <mode>; its presets apply on the
// next map change or map_restart, then it is cleared.
G_CVAR( g_mode, "g_mode", "", CVAR_SERVERINFO, 0, qfalse, qfalse )
G_CVAR( g_modePending, "g_modePending", "", 0, 0, qfalse, qfalse )
// RWA: score-limit vote state across map changes: seen adminFrag adminCap adminRound voteBits restoreBits
G_CVAR( g_limitState, "rwa_limitState", "", 0, 0, qfalse, qfalse )
// RWA: item ruleset for the pickup modes: "vq3" (Quake 3 Arena spawn flags:
// keep "notta" entities, drop "notq3a") or "ta" (Team Arena spawn flags: drop
// "notta"). Latched: a change applies on the next map load or map_restart.
// Fixed modes (ctf = vq3; rctf, 1fctf = ta) and the predefined modes ignore it.
G_CVAR( g_ruleset, "g_ruleset", "vq3", CVAR_SERVERINFO | CVAR_LATCH | CVAR_ARCHIVE, 0, qfalse, qfalse )	// RWA
// RWA: modes players may vote for; space separated names, "*" = every
// available mode. Unavailable modes in the list are ignored.
// RWA: Infected hidden for now (dropped; to be rethought). Old default:
// G_CVAR( g_serverAvailModes, "server_availableModes", "1v1 2v2 mt ta ca rwa ffa iffa infected tdm itdm ctf rctf 1fctf ictf ft ift rft", 0, 0, qfalse, qfalse )
G_CVAR( g_serverAvailModes, "server_availableModes", "1v1 2v2 mt ta ca rwa ffa iffa tdm itdm ctf rctf 1fctf ictf ft ift rft rfa", 0, 0, qfalse, qfalse )
G_CVAR( g_mtGames, "g_mtGames", "4", CVAR_LATCH | CVAR_ARCHIVE, 0, qfalse, qfalse )	// RWA: Multitourney (mt) parallel duel arenas (1..6)	// RWA: CS_AVAILMODES, not serverinfo
// RWA: allowed /callvote types; space- or comma-separated names, "*" = every type.
// Default is every current /callvote type; "*" still means every type.
// Not serverinfo (sent as CS_AVAILVOTES).
G_CVAR( g_serverAvailableVotes, "server_availableVotes",
	"map_restart map nextmap kick clientkick spectate mode timelimit fraglimit capturelimit roundlimit ruleset", 0, 0, qfalse, qfalse )	// RWA

G_CVAR( g_maxclients, "sv_maxclients", "8", CVAR_SERVERINFO | CVAR_LATCH | CVAR_ARCHIVE, 0, qfalse, qfalse ) // allow this many total, including spectators
G_CVAR( g_maxGameClients, "g_maxGameClients", "0", CVAR_SERVERINFO | CVAR_LATCH | CVAR_ARCHIVE, 0, qfalse, qfalse ) // allow this many active

// change anytime vars
// RWA: dmflags is retired (step 2): still registered so old configs load,
// but the game no longer reads it (the engine still lists it in serverinfo,
// as stock Q3 does). Rules are hard-coded per mode (bg_modeTable). A non-zero
// value prints a warning on map load.
G_CVAR( g_dmflags, "dmflags", "0", 0, 0, qfalse, qfalse )
G_CVAR( g_fraglimit, "fraglimit", "20", CVAR_SERVERINFO | CVAR_ARCHIVE | CVAR_NORESTART, 0, qtrue, qfalse )
G_CVAR( g_timelimit, "timelimit", "0", CVAR_SERVERINFO | CVAR_ARCHIVE | CVAR_NORESTART, 0, qtrue, qfalse )
G_CVAR( g_capturelimit, "capturelimit", "8", CVAR_SERVERINFO | CVAR_ARCHIVE | CVAR_NORESTART, 0, qtrue, qfalse )
G_CVAR( g_roundlimit, "roundlimit", "10", CVAR_SERVERINFO | CVAR_ARCHIVE | CVAR_NORESTART, 0, qtrue, qfalse )	// RWA: rounds to win (round-based modes)
G_CVAR( g_roundtimelimit, "roundtimelimit", "180", CVAR_SERVERINFO | CVAR_ARCHIVE | CVAR_NORESTART, 0, qtrue, qfalse )	// RWA: seconds per round (round-based modes)

G_CVAR( g_synchronousClients, "g_synchronousClients", "0", CVAR_SYSTEMINFO, 0, qfalse, qfalse )

// RWA: rules per mode (damage, spawn loadout, pickups, instagib, FOV, footsteps,
// /kill) are hard-coded in bg_modeTable and have no cvars.
// RWA: /kill is a server setting, not a mode rule. Default 0 (blocked).
// Not latched: an admin can flip it mid-match. Archived so it survives a restart.
G_CVAR( g_allowKill, "g_allowKill", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )

// RWA: 0/1 for FFA and tourney only. Default 0: humans start as
// spectators. Bots always join. Single player always auto-joins a human.
// No longer a bitmask.
G_CVAR( g_autoJoin, "g_autoJoin", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )
// RWA: 0/1 for team modes. When 1, humans join the smaller team
// (PickTeam(-1)); when 0 they start as spectators. Default 0.
G_CVAR( g_teamAutoJoin, "g_teamAutoJoin", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )
// RWA: default 1. When on, AllowTeamSwitch blocks joining a team that
// is already 2 or more players ahead.
G_CVAR( g_teamForceBalance, "g_teamForceBalance", "1", CVAR_ARCHIVE, 0, qfalse, qfalse )

// RWA: 10 second countdown after enough humans are ready (Quake Live); was 20
G_CVAR( g_warmup, "g_warmup", "10", CVAR_ARCHIVE, 0, qtrue, qfalse )	// RWA: was "20"
// RWA: QL ready-up (/ready, /readyup). The share of playing humans that must
// be ready before the warmup countdown starts (1 = everyone). QL name, kept as is.
// Ready-up is always on (g_doWarmup and the dowarmup vote are gone).
G_CVAR( sv_warmupReadyPercentage, "sv_warmupReadyPercentage", "0.51", CVAR_ARCHIVE, 0, qfalse, qfalse )	// RWA
// RWA: team modes: players needed on each team before warmup can advance
// (was g_teamSizeMinimum; QL g_teamSizeMin). Values below 1 count as 1.
G_CVAR( g_minTeamPlayers, "g_minTeamPlayers", "1", CVAR_ARCHIVE, 0, qfalse, qfalse )	// RWA
// RWA: team modes: most players a team may have, 0 = no limit
// (was g_teamSizeMaximum; QL teamsize). Players who cannot join stay spectators.
G_CVAR( g_maxTeamPlayers, "g_maxTeamPlayers", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )	// RWA
// RWA: FFA-type modes (g_gametype GT_FFA, including iffa): playing players
// needed before warmup can advance. Default 2 matches stock Q3. Values below 1
// count as 1. Not used in tourney (always 2) or teams. Single player uses this too.
G_CVAR( g_minPlayers, "g_minPlayers", "2", CVAR_ARCHIVE, 0, qfalse, qfalse )	// RWA
// RWA: FFA-type modes: most playing players, 0 = no limit. A player or bot who
// cannot join stays a spectator ("The game is full."). People already playing
// are not moved. Not used in tourney (always 2 + queue) or teams.
// sv_maxclients is still the engine connection cap; stock g_maxGameClients is unchanged.
G_CVAR( g_maxPlayers, "g_maxPlayers", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )	// RWA
G_CVAR( g_log, "g_log", "games.log", CVAR_ARCHIVE, 0, qfalse, qfalse )
G_CVAR( g_logSync, "g_logSync", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )

G_CVAR( g_password, "g_password", "", CVAR_USERINFO, 0, qfalse, qfalse )

G_CVAR( g_banIPs, "g_banIPs", "", CVAR_ARCHIVE, 0, qfalse, qfalse )
G_CVAR( g_filterBan, "g_filterBan", "1", CVAR_ARCHIVE, 0, qfalse, qfalse )

G_CVAR( g_needpass, "g_needpass", "0", CVAR_SERVERINFO | CVAR_ROM, 0, qfalse, qfalse )

G_CVAR( g_dedicated, "dedicated", "0", 0, 0, qfalse, qfalse )

G_CVAR( g_forcerespawn, "g_forcerespawn", "20", 0, 0, qtrue, qfalse )
G_CVAR( g_inactivity, "g_inactivity", "0", 0, 0, qtrue, qfalse )
G_CVAR( g_debugMove, "g_debugMove", "0", 0, 0, qfalse, qfalse )
G_CVAR( g_debugDamage, "g_debugDamage", "0", 0, 0, qfalse, qfalse )
G_CVAR( g_debugAlloc, "g_debugAlloc", "0", 0, 0, qfalse, qfalse )
G_CVAR( g_motd, "g_motd", "", 0, 0, qfalse, qfalse )
G_CVAR( g_blood, "com_blood", "1", 0, 0, qfalse, qfalse )

G_CVAR( g_podiumDist, "g_podiumDist", "80", 0, 0, qfalse, qfalse )
G_CVAR( g_podiumDrop, "g_podiumDrop", "70", 0, 0, qfalse, qfalse )

G_CVAR( g_allowVote, "g_allowVote", "1", CVAR_ARCHIVE, 0, qfalse, qfalse )
G_CVAR( g_listEntity, "g_listEntity", "0", 0, 0, qfalse, qfalse )

// RWA: default 1 (was 0). Needs the Quake3e SVF_SELF_PORTAL2 engine extension, which this engine has.
G_CVAR( g_predictPVS, "g_predictPVS", "1", CVAR_ARCHIVE, 0, qfalse, qfalse )
// RWA: kept as a changeable cvar (stock default 1, archived)
G_CVAR( g_smoothClients, "g_smoothClients", "1", CVAR_ARCHIVE, 0, qfalse, qfalse )

#ifdef MISSIONPACK

G_CVAR( g_redteam, "g_redteam", "",	/* RWA: was Stroggs; "" = Red */ CVAR_SERVERINFO | CVAR_USERINFO, 0, qtrue, qtrue )
G_CVAR( g_blueteam, "g_blueteam", "",	/* RWA: was Pagans; "" = Blue */ CVAR_SERVERINFO | CVAR_USERINFO, 0, qtrue, qtrue )
G_CVAR( g_singlePlayer, "ui_singlePlayerActive", "", 0, 0, qfalse, qfalse )

#endif
G_CVAR( pmove_fixed, "pmove_fixed", "0", CVAR_SYSTEMINFO, 0, qfalse, qfalse )
G_CVAR( pmove_msec, "pmove_msec", "8", CVAR_SYSTEMINFO, 0, qfalse, qfalse )
G_CVAR( pmove_float, "pmove_float", "1", CVAR_SYSTEMINFO, 0, qfalse, qfalse )	// RWA: frame-rate independent physics (Ratmod/OpenArena)
G_CVAR( pmove_AutoHop, "pmove_AutoHop", "1", CVAR_SYSTEMINFO, 0, qfalse, qfalse )	// RWA: QL; 0 forces hold-to-hop off for everyone (TODO 24)
// RWA: g_noSelfDamage is retired (step 2): self damage is a mode rule. Still
// registered so old configs load; a non-zero value prints a warning.
G_CVAR( g_noSelfDamage, "g_noSelfDamage", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )

G_CVAR( g_tossWeapon, "g_tossWeapon", "1", CVAR_ARCHIVE, 0, qtrue, qtrue )

// RWA: server_rotation is 0/1 (was g_rotation, which used to name a rotation
// file). 0 = at match end pick a random mode from server_availableModes and a
// map that fits it; 1 = play server_mapPoolFile in order. Read at match end, so
// a change applies to the next map.
G_CVAR( g_serverRotation, "server_rotation", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )
// RWA: the single map pool, QL-style "map|mode" lines (replaces the per-mode
// <mode>pool.txt files and sv_mapPoolDir). The default ships in rwapak1-scripts.pk3.
G_CVAR( server_mapPoolFile, "server_mapPoolFile", "mappool.txt", CVAR_ARCHIVE, 0, qfalse, qfalse )
// RWA: projectiles go through teleporters (Ratmod g_teleMissiles), 0/1
G_CVAR( server_teleportMissiles, "server_teleportMissiles", "1", CVAR_ARCHIVE, 0, qfalse, qfalse )
// RWA: end-of-match map vote on/off (0/1)
G_CVAR( g_mapVote, "g_mapVote", "1", CVAR_ARCHIVE, 0, qfalse, qfalse )
// RWA: QL g_allowSpecVote, default 0: spectators may call and cast mid-game
// votes only when non-zero. End-of-match map votes always allow spectators.
G_CVAR( g_allowSpecVote, "g_allowSpecVote", "0", CVAR_ARCHIVE, 0, qfalse, qfalse )

#undef G_CVAR
