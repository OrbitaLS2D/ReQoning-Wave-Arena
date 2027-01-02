/*
===========================================================================
ReQoning Wave Arena - bg_help.h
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
// Editable server game (qagame) help text for RWA cvars and commands.
// Format: first line is the short description; remaining lines are full help.

#ifndef BG_HELP_H
#define BG_HELP_H

// --- Game Modes, Rulesets & Limits ---

#define help_g_gametype \
"active gametype index (prefer " S_COLOR_CVAR "g_mode " S_COLOR_HELP "or " S_COLOR_CMD "mode " S_COLOR_HELP "in RWA)\n" \
"Latched; takes effect on map load."

#define help_g_mode \
"active RWA game mode name\n" \
"Examples: " S_COLOR_VAL "ffa, 1v1, 2v2, mt, tdm, ctf, rctf, 1fctf, ca, ft, ift, rft, rfa, ta, rwa" S_COLOR_HELP "\n" \
"Use " S_COLOR_CMD "mode " S_COLOR_HELP "or " S_COLOR_CMD "callvote mode <name> " S_COLOR_HELP "to switch modes."

#define help_g_ruleset \
"retired in RWA (ignored; map entities are fixed per mode)"

#define help_server_availableModes \
"space-separated list of modes allowed for voting and mode switching"

#define help_g_mtGames \
"number of parallel duel arenas in Multitourney (" S_COLOR_VAL "mt" S_COLOR_HELP ") mode (1-6)\n" \
"Default is " S_COLOR_VAL "4" S_COLOR_HELP ". Latched; applies on next map load."

#define help_server_availableVotes \
"space-separated list of vote types enabled for " S_COLOR_CMD "callvote"

#define help_g_maxGameClients \
"maximum number of active playing clients (0 = unlimited up to " S_COLOR_CVAR "sv_maxclients" S_COLOR_HELP ")\n" \
"Extra connected players stay as spectators."

#define help_fraglimit \
"score/frag limit to win a match (0 = no frag limit)"

#define help_timelimit \
"match time limit in minutes (0 = no time limit)"

#define help_capturelimit \
"flag captures required to win a CTF match (0 = no capture limit)"

#define help_roundlimit \
"rounds required to win in round-based modes (CA, Freeze Tag, etc.)\n" \
"Default is " S_COLOR_VAL "10" S_COLOR_HELP "."

#define help_roundtimelimit \
"maximum duration of a single round in seconds (round-based modes)\n" \
"Default is " S_COLOR_VAL "180" S_COLOR_HELP "."

#define help_dmflags \
"retired in RWA (ignored; gameplay rules are set by the active mode)"

#define help_g_noSelfDamage \
"retired in RWA (ignored; self-damage is controlled by the active mode)"

// --- Match Flow, Teams & Warmup ---

#define help_g_warmup \
"warmup countdown duration in seconds once players are ready\n" \
"Default is " S_COLOR_VAL "10" S_COLOR_HELP "; set to " S_COLOR_VAL "0 " S_COLOR_HELP "to skip warmup." \
"\nLocked/dev-only: 10. Only devmap or developer 1 can change it."

#define help_sv_warmupReadyPercentage \
"fraction of playing humans who must " S_COLOR_CMD "ready " S_COLOR_HELP "to start the warmup countdown\n" \
"Default is " S_COLOR_VAL "0.51 " S_COLOR_HELP "(simple majority)."

#define help_g_minPlayers \
"minimum players required to start a non-team match (default: " S_COLOR_VAL "2" S_COLOR_HELP ")"

#define help_g_maxPlayers \
"maximum active players allowed in non-team modes (0 = unlimited)"

#define help_g_minTeamPlayers \
"minimum players per team required to start a team match (default: " S_COLOR_VAL "1" S_COLOR_HELP ")"

#define help_g_maxTeamPlayers \
"maximum players per team in team modes (0 = unlimited)"

#define help_g_autoJoin \
"automatically places connecting players into FFA/Duel instead of spectators\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Join as spectator\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Auto-join active game"

#define help_g_teamAutoJoin \
"automatically assigns connecting players to a team in team modes\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Join as spectator\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Auto-join a team"

#define help_g_teamForceBalance \
"prevents players from joining the team that already has more players\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Unbalanced teams allowed\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enforce team balance"

#define help_g_allowKill \
"controls whether players may use the " S_COLOR_CMD "kill " S_COLOR_HELP "suicide command\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled (default in RWA)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Allowed"

#define help_g_tossWeapon \
"drops your active weapon when fragged\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_g_forcerespawn \
"seconds before a dead player is forced to respawn (0 = disabled)" \
"\nLocked/dev-only: 20. Only devmap or developer 1 can change it."

#define help_g_inactivity \
"seconds of inactivity before a player is kicked (0 = disabled)"

#define help_g_redteam \
"custom display name for the Red team (empty uses Red)"

#define help_g_blueteam \
"custom display name for the Blue team (empty uses Blue)"

// --- Physics, Movement & Network ---

#define help_pmove_fixed \
"runs player movement physics at a fixed " S_COLOR_CVAR "pmove_msec " S_COLOR_HELP "timestep\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled (use " S_COLOR_CVAR "pmove_float 1" S_COLOR_HELP ")\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Fixed integer timestep" \
"\nLocked/dev-only: 0. Only devmap or developer 1 can change it."

#define help_pmove_msec \
"timestep in milliseconds used when " S_COLOR_CVAR "pmove_fixed " S_COLOR_HELP "is 1 (default: " S_COLOR_VAL "8" S_COLOR_HELP ")" \
"\nLocked/dev-only: 8. Only devmap or developer 1 can change it."

#define help_pmove_float \
"framerate-independent floating-point player movement physics\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Classic integer rounding\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Smooth framerate-independent physics (default)" \
"\nLocked/dev-only: 1. Only devmap or developer 1 can change it."

#define help_pmove_AutoHop \
"server-side toggle allowing players to hold jump to auto-hop (" S_COLOR_CVAR "cg_autoHop" S_COLOR_HELP ")\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Force auto-hop off for all players\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Allow client " S_COLOR_CVAR "cg_autoHop"

#define help_g_predictPVS \
"enables server PVS prediction for smoother player visibility around corners"

#define help_g_smoothClients \
"allows client-side extrapolation/smoothing of player movement"

#define help_server_teleportMissiles \
"allows rockets, grenades, and plasma projectiles to travel through teleporters\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Projectiles stop at teleporters\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Projectiles pass through teleporters" \
"\nLocked/dev-only: 1. Only devmap or developer 1 can change it."

// --- Voting, Rotation, Logging & Admin ---

#define help_g_allowVote \
"enables mid-match player voting via " S_COLOR_CMD "callvote" S_COLOR_HELP " / " S_COLOR_CMD "cv\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_g_allowSpecVote \
"allows spectators to call and cast mid-game votes\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Players only (default)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Spectators may also vote"

#define help_g_mapVote \
"enables the end-of-match map vote screen during intermission\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_server_rotation \
"enables automatic map rotation from " S_COLOR_CVAR "server_mapPoolFile\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_server_mapPoolFile \
"map pool file containing QL-style " S_COLOR_VAL "map|mode " S_COLOR_HELP "lines\n" \
"Default is " S_COLOR_VAL "mappool.txt" S_COLOR_HELP ". Used by rotation, end-of-match voting, and dedicated autostart."

#define help_g_motd \
"message of the day displayed to players when connecting"

#define help_g_password \
"server join password (leave empty for an open server)"

#define help_g_needpass \
"read-only flag indicating whether the server requires a password"

// RWA: g_banIPs / g_filterBan retired (replaced by banlist.txt)

#define help_g_log \
"filename for server match logs (default: " S_COLOR_VAL "games.log" S_COLOR_HELP "; empty disables)"

#define help_g_logSync \
"flushes " S_COLOR_CVAR "g_log " S_COLOR_HELP "after every line when set to 1"

// --- Player & Server Game Commands ---

#define help_callvote \
"calls a server vote (alias: " S_COLOR_CMD "cv" S_COLOR_HELP ")\n" \
"Usage: " S_COLOR_CMD "callvote " S_COLOR_VAL "<vote> [args]" S_COLOR_HELP "\n" \
"Examples: " S_COLOR_CMD "cv " S_COLOR_VAL "mode ca" S_COLOR_HELP ", " S_COLOR_CMD "cv " S_COLOR_VAL "map oa_dm3" S_COLOR_HELP ", " S_COLOR_CMD "cv " S_COLOR_VAL "map_restart"

#define help_vote \
"casts a vote on an active callvote or intermission map vote\n" \
"Usage: " S_COLOR_CMD "vote " S_COLOR_VAL "<yes|no|1-N>"

#define help_mapvote \
"casts a vote during the end-of-match map vote screen\n" \
"Usage: " S_COLOR_CMD "mapvote " S_COLOR_VAL "<1-N>"

#define help_callteamvote \
"calls a team-only vote (e.g. " S_COLOR_VAL "leader" S_COLOR_HELP ")"

#define help_teamvote \
"casts a vote on an active team vote (" S_COLOR_VAL "yes " S_COLOR_HELP "or " S_COLOR_VAL "no" S_COLOR_HELP ")"

#define help_ready \
"marks you ready during warmup to start the match (alias: " S_COLOR_CMD "readyup" S_COLOR_HELP ")"

#define help_notready \
"clears your ready status during warmup"

#define help_cmd_wstats \
"requests weapon accuracy and match stats from the server"

#define help_lock \
"locks your team so other players cannot join it"

#define help_unlock \
"unlocks your team so players can join again"

#define help_team \
"joins a team or switches to spectator\n" \
"Usage: " S_COLOR_CMD "team " S_COLOR_VAL "<red|blue|free|spectator|s>"

#define help_follow \
"spectates a specific player by name or client number\n" \
"Usage: " S_COLOR_CMD "follow " S_COLOR_VAL "<player|clientnum>"

#define help_follownext \
"cycles the spectator camera to the next player"

#define help_followprev \
"cycles the spectator camera to the previous player"

#define help_arena \
"lists or switches arenas in Multitourney (" S_COLOR_VAL "mt" S_COLOR_HELP ") mode (alias: " S_COLOR_CMD "game" S_COLOR_HELP ")\n" \
"Usage: " S_COLOR_CMD "arena " S_COLOR_VAL "[1-6]"

#define help_kill \
"suicides your player (only works when " S_COLOR_CVAR "g_allowKill " S_COLOR_HELP "is 1)"

#define help_say \
"sends a chat message to all players\n" \
"Usage: " S_COLOR_CMD "say " S_COLOR_VAL "<message>"

#define help_say_team \
"sends a chat message to your teammates only\n" \
"Usage: " S_COLOR_CMD "say_team " S_COLOR_VAL "<message>"

#define help_tell \
"sends a private chat message to one player\n" \
"Usage: " S_COLOR_CMD "tell " S_COLOR_VAL "<clientnum> <message>"

#define help_give \
"cheat command: gives health, armor, weapons, ammo, or powerups\n" \
"Usage: " S_COLOR_CMD "give " S_COLOR_VAL "<all|weapons|ammo|health|armor|itemname>"

#define help_loaded \
"cheat command: gives all weapons with full ammo"

#define help_god \
"cheat command: toggles invulnerability"

#define help_notarget \
"cheat command: toggles invisibility to bots and AI"

#define help_noclip \
"cheat command: toggles flying through walls"

#define help_where \
"prints your current map coordinates"

#define help_setviewpos \
"cheat command: teleports you to coordinates " S_COLOR_VAL "<x> <y> <z> <yaw>"

#define help_mode \
"server command: prints or changes the active RWA game mode\n" \
"Usage: " S_COLOR_CMD "mode " S_COLOR_VAL "[modename] [mapname]"

#define help_abort \
"server command: aborts the running match and returns to warmup"

#define help_readyall \
"server command: forces all playing humans ready during warmup"

#define help_rotate \
"server command: advances to the next map/mode in the map pool rotation"

#define help_mappool_reload \
"server command: reloads and prints entries from " S_COLOR_CVAR "server_mapPoolFile"

#define help_bot_skill \
"default bot skill level for bot_minplayers and arena bots (0-5)\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Random (1-4, never Nightmare)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= I Can Win\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Bring It On\n" \
S_COLOR_VAL "    3 " S_COLOR_HELP "= Hurt Me Plenty (default)\n" \
S_COLOR_VAL "    4 " S_COLOR_HELP "= Hardcore\n" \
S_COLOR_VAL "    5 " S_COLOR_HELP "= Nightmare"

#define help_addbot \
"server command: adds an AI bot to the match\n" \
"Usage: " S_COLOR_CMD "addbot " S_COLOR_VAL "<botname> [skill 1-5] [team] [delay] [altname]"

#define help_botlist \
"server command: lists all available bot characters"

#define help_forceteam \
"server command: moves a player to a specific team or spectator\n" \
"Usage: " S_COLOR_CMD "forceteam " S_COLOR_VAL "<player|clientnum> <red|blue|free|spectator>"

#define help_entitylist \
"server command: dumps all active game entities for debugging"

// RWA: addip / removeip / listip retired (replaced by ban / unban / banlist)

#define help_players \
"lists connected players: client number, team (f, r, b, s) and name"


// RWA: game cvar and command help tables. Registered by the game module, and
// also by cgame so clients connected to a dedicated server see this help.
// UI help stays separate (ui_help.h).
typedef struct {
	const char *name;
	const char *help;
} rwaHelpEntry_t;


// --- RWA Admin ! Commands ---

#define help_admin_help \
"lists ! admin commands available at your level or shows full usage\n" \
"Usage: " S_COLOR_CMD "!help " S_COLOR_VAL "[command]" S_COLOR_HELP "\n" \
"Permission levels:\n" \
"  L0: !help !myperm !players !checkban !mappool\n" \
"  L1: protected player (cannot be vote-kicked by L0)\n" \
"  L2: !lock !unlock !mute !unmute !red !blue !spectate !free !switch !shuffle\n" \
"  L3: !kick !yes !no !allready !abort !map !teamsize !slap !slay\n" \
"  L4: !ban !unban !banlist !alias !setperm !getperm (+ IDs in !players)\n" \
"  L5: !rcon !addbot !removebot\n" \
"  Owner: !moveid (and full immunity)"

#define help_admin_myperm "shows your server permission level (L0)"
#define help_admin_players "lists connected players; L4+ see client numbers, levels, and IDs (L0)"
#define help_admin_checkban "checks active ban/kick status for yourself or an ID/IP (L0)"
#define help_admin_mappool "lists usable maps in the server map pool (L0)"
#define help_admin_lock "locks red, blue, or all teams (L2)\nUsage: " S_COLOR_CMD "!lock " S_COLOR_VAL "<red|blue|all>"
#define help_admin_unlock "unlocks red, blue, or all teams (L2)\nUsage: " S_COLOR_CMD "!unlock " S_COLOR_VAL "<red|blue|all>"
#define help_admin_mute "mutes a player's chat (L2)\nUsage: " S_COLOR_CMD "!mute " S_COLOR_VAL "<player|clientnum>"
#define help_admin_unmute "unmutes a player's chat (L2)\nUsage: " S_COLOR_CMD "!unmute " S_COLOR_VAL "<player|clientnum>"
#define help_admin_red "moves a player to the red team (L2)\nUsage: " S_COLOR_CMD "!red " S_COLOR_VAL "<player|clientnum>"
#define help_admin_blue "moves a player to the blue team (L2)\nUsage: " S_COLOR_CMD "!blue " S_COLOR_VAL "<player|clientnum>"
#define help_admin_spectate "moves a player to spectators (L2)\nUsage: " S_COLOR_CMD "!spectate " S_COLOR_VAL "<player|clientnum>"
#define help_admin_free "moves a player to free/playing (L2)\nUsage: " S_COLOR_CMD "!free " S_COLOR_VAL "<player|clientnum>"
#define help_admin_switch "swaps teams of two players (L2)\nUsage: " S_COLOR_CMD "!switch " S_COLOR_VAL "<playerA> <playerB>"
#define help_admin_shuffle "shuffles teams evenly during warmup (L2)"
#define help_admin_kick "kicks a player until map end or up to 1h (L3)\nUsage: " S_COLOR_CMD "!kick " S_COLOR_VAL "<player|clientnum> [time] [reason]"
#define help_admin_yes "force-passes the active vote (L3)"
#define help_admin_no "cancels the active vote (L3)"
#define help_admin_allready "readies up all playing humans in warmup (L3)"
#define help_admin_abort "aborts the running match back to warmup (L3)"
#define help_admin_map "changes map and optional mode, suggesting close matches on typo (L3)\nUsage: " S_COLOR_CMD "!map " S_COLOR_VAL "<mapname> [mode]"
#define help_admin_teamsize "sets max players per team, 0 = unlimited (L3)\nUsage: " S_COLOR_CMD "!teamsize " S_COLOR_VAL "<0-16>"
#define help_admin_slap "slaps a player with knockback and damage (L3)\nUsage: " S_COLOR_CMD "!slap " S_COLOR_VAL "<player|clientnum> [damage]"
#define help_admin_slay "slays a player immediately (L3)\nUsage: " S_COLOR_CMD "!slay " S_COLOR_VAL "<player|clientnum>"
#define help_admin_ban "bans a player by ID and optional IP (L4)\nUsage: " S_COLOR_CMD "!ban " S_COLOR_VAL "<player|clientnum|id> <time|perm> [-noip] [reason]"
#define help_admin_unban "removes a ban or kick entry from banlist.txt (L4)\nUsage: " S_COLOR_CMD "!unban " S_COLOR_VAL "<id|ip|#index>"
#define help_admin_banlist "lists active bans and kicks in banlist.txt (L4)"
#define help_admin_alias "shows a player's known aliases (L4)\nUsage: " S_COLOR_CMD "!alias " S_COLOR_VAL "<player|clientnum|id>"
#define help_admin_setperm "sets a player's permission level 0-5 (L4; cannot grant >= own level)\nUsage: " S_COLOR_CMD "!setperm " S_COLOR_VAL "<clientnum|id> <0-5>"
#define help_admin_getperm "shows a player's permission level (L4)\nUsage: " S_COLOR_CMD "!getperm " S_COLOR_VAL "<clientnum|id>"
#define help_admin_rcon "executes a server console command (L5)\nUsage: " S_COLOR_CMD "!rcon " S_COLOR_VAL "<command>"
#define help_admin_addbot "adds a bot to the server (L5)\nUsage: " S_COLOR_CMD "!addbot " S_COLOR_VAL "<botname> [skill] [team]"
#define help_admin_removebot "removes a bot or all bots (L5)\nUsage: " S_COLOR_CMD "!removebot " S_COLOR_VAL "<botname|clientnum|all>"
#define help_admin_moveid "transfers level, aliases, and active bans from an old ID to a connected client (Owner)\nUsage: " S_COLOR_CMD "!moveid " S_COLOR_VAL "<old_id> <clientnum>"

static const rwaHelpEntry_t rwaGameCvarHelp[] = {
			{ "g_gametype", help_g_gametype },
			{ "g_mode", help_g_mode },
			{ "g_ruleset", help_g_ruleset },
			{ "server_availableModes", help_server_availableModes },
			{ "g_mtGames", help_g_mtGames },
			{ "server_availableVotes", help_server_availableVotes },
			{ "g_maxGameClients", help_g_maxGameClients },
			{ "fraglimit", help_fraglimit },
			{ "timelimit", help_timelimit },
			{ "capturelimit", help_capturelimit },
			{ "roundlimit", help_roundlimit },
			{ "roundtimelimit", help_roundtimelimit },
			{ "dmflags", help_dmflags },
			{ "g_noSelfDamage", help_g_noSelfDamage },
			{ "g_warmup", help_g_warmup },
			{ "sv_warmupReadyPercentage", help_sv_warmupReadyPercentage },
			{ "g_minPlayers", help_g_minPlayers },
			{ "g_maxPlayers", help_g_maxPlayers },
			{ "g_minTeamPlayers", help_g_minTeamPlayers },
			{ "g_maxTeamPlayers", help_g_maxTeamPlayers },
			{ "g_autoJoin", help_g_autoJoin },
			{ "g_teamAutoJoin", help_g_teamAutoJoin },
			{ "g_teamForceBalance", help_g_teamForceBalance },
			{ "g_allowKill", help_g_allowKill },
			{ "g_tossWeapon", help_g_tossWeapon },
			{ "g_forcerespawn", help_g_forcerespawn },
			{ "g_inactivity", help_g_inactivity },
			{ "g_redteam", help_g_redteam },
			{ "g_blueteam", help_g_blueteam },
			{ "pmove_fixed", help_pmove_fixed },
			{ "pmove_msec", help_pmove_msec },
			{ "pmove_float", help_pmove_float },
			{ "pmove_AutoHop", help_pmove_AutoHop },
			{ "g_predictPVS", help_g_predictPVS },
			{ "g_smoothClients", help_g_smoothClients },
			{ "server_teleportMissiles", help_server_teleportMissiles },
			{ "g_allowVote", help_g_allowVote },
			{ "g_allowSpecVote", help_g_allowSpecVote },
			{ "g_mapVote", help_g_mapVote },
			{ "server_rotation", help_server_rotation },
			{ "server_mapPoolFile", help_server_mapPoolFile },
			{ "g_motd", help_g_motd },
			{ "g_password", help_g_password },
			{ "g_needpass", help_g_needpass },
			// RWA: g_banIPs / g_filterBan retired
			{ "g_log", help_g_log },
			{ "g_logSync", help_g_logSync },
			{ "bot_skill", help_bot_skill }
		};

static const rwaHelpEntry_t rwaGameCmdHelp[] = {
			{ "callvote", help_callvote },
			{ "cv", help_callvote },
			{ "vote", help_vote },
			{ "mapvote", help_mapvote },
			{ "callteamvote", help_callteamvote },
			{ "teamvote", help_teamvote },
			{ "ready", help_ready },
			{ "readyup", help_ready },
			{ "notready", help_notready },
			{ "wstats", help_cmd_wstats },
			{ "lock", help_lock },
			{ "unlock", help_unlock },
			{ "team", help_team },
			{ "follow", help_follow },
			{ "follownext", help_follownext },
			{ "followprev", help_followprev },
			{ "arena", help_arena },
			{ "game", help_arena },
			{ "kill", help_kill },
			{ "say", help_say },
			{ "say_team", help_say_team },
			{ "tell", help_tell },
			{ "give", help_give },
			{ "loaded", help_loaded },
			{ "god", help_god },
			{ "notarget", help_notarget },
			{ "noclip", help_noclip },
			{ "where", help_where },
			{ "players", help_players },
			{ "setviewpos", help_setviewpos },
			{ "mode", help_mode },
			{ "abort", help_abort },
			{ "readyall", help_readyall },
			{ "rotate", help_rotate },
			{ "mappool_reload", help_mappool_reload },
			{ "addbot", help_addbot },
			{ "botlist", help_botlist },
			{ "forceteam", help_forceteam },
			{ "entitylist", help_entitylist },
			{ "!help", help_admin_help },
			{ "!myperm", help_admin_myperm },
			{ "!players", help_admin_players },
			{ "!checkban", help_admin_checkban },
			{ "!mappool", help_admin_mappool },
			{ "!lock", help_admin_lock },
			{ "!unlock", help_admin_unlock },
			{ "!mute", help_admin_mute },
			{ "!unmute", help_admin_unmute },
			{ "!red", help_admin_red },
			{ "!blue", help_admin_blue },
			{ "!spectate", help_admin_spectate },
			{ "!free", help_admin_free },
			{ "!switch", help_admin_switch },
			{ "!shuffle", help_admin_shuffle },
			{ "!kick", help_admin_kick },
			{ "!yes", help_admin_yes },
			{ "!no", help_admin_no },
			{ "!allready", help_admin_allready },
			{ "!abort", help_admin_abort },
			{ "!map", help_admin_map },
			{ "!teamsize", help_admin_teamsize },
			{ "!slap", help_admin_slap },
			{ "!slay", help_admin_slay },
			{ "!ban", help_admin_ban },
			{ "!unban", help_admin_unban },
			{ "!banlist", help_admin_banlist },
			{ "!alias", help_admin_alias },
			{ "!setperm", help_admin_setperm },
			{ "!getperm", help_admin_getperm },
			{ "!rcon", help_admin_rcon },
			{ "!addbot", help_admin_addbot },
			{ "!removebot", help_admin_removebot },
			{ "!moveid", help_admin_moveid }
		};

#endif // BG_HELP_H

