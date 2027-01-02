/*
===========================================================================
ReQoning Wave Arena - sv_help.h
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
// Editable engine help text for server cvars and commands.
// Format: first line is the short description; remaining lines are full help.

#ifndef SV_HELP_H
#define SV_HELP_H

#define help_sv_maxclients \
"maximum number of client slots on the server\n" \
"Includes both active players and spectators. Requires a map reload to take effect."

#define help_sv_fps \
"server simulation and snapshot tick rate in Hz\n" \
"Default is " S_COLOR_VAL "20" S_COLOR_HELP " or " S_COLOR_VAL "40" S_COLOR_HELP ". Higher values give smoother network updates."

#define help_sv_pure \
"requires clients to match the server's pk3 checksums\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Unpure (custom local assets allowed)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Pure (recommended for public servers)"

#define help_sv_cheats \
"allows cheat-protected cvars and commands on the server\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled (also set automatically by " S_COLOR_CMD "devmap" S_COLOR_HELP ")"

#define help_sv_hostname \
"server name displayed in the server browser and scoreboard"

#define help_sv_floodProtect \
"rate-limits client chat and commands to prevent spam\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_sv_allowDownload \
"allows clients to download missing pk3 files directly from the server\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_map \
"loads a map and starts a local or dedicated server\n" \
"Usage: " S_COLOR_CMD "map " S_COLOR_VAL "<mapname> [mode|gametype]" S_COLOR_HELP "\n" \
"The mode or gametype is optional. Use " S_COLOR_CMD "devmap " S_COLOR_HELP "to load the map with cheats enabled."

#define help_devmap \
"loads a map with cheats enabled (" S_COLOR_CVAR "sv_cheats 1" S_COLOR_HELP ")\n" \
"Usage: " S_COLOR_CMD "devmap " S_COLOR_VAL "<mapname> [mode|gametype]" S_COLOR_HELP "\n" \
"The mode or gametype is optional. Loads any installed map, even if it is not marked for that mode or gametype."

#define help_map_restart \
"restarts the current map after an optional warmup delay\n" \
"Usage: " S_COLOR_CMD "map_restart " S_COLOR_VAL "[seconds]"

#define help_kick \
"kicks a player from the server by name\n" \
"Usage: " S_COLOR_CMD "kick " S_COLOR_VAL "<player|all|allbots>"

#define help_clientkick \
"kicks a player from the server by client slot number\n" \
"Usage: " S_COLOR_CMD "clientkick " S_COLOR_VAL "<clientnum>"

#define help_status \
"prints current map and connected player slot numbers, scores, pings, and addresses"

#define help_serverinfo \
"prints all CVAR_SERVERINFO cvars advertised by the server"

#define help_systeminfo \
"prints all CVAR_SYSTEMINFO cvars synchronized to clients"

#define help_cp \
"sends a center-print message to all players or one client\n" \
"Usage: " S_COLOR_CMD "cp " S_COLOR_VAL "[clientnum] <text>"

#define help_ban \
"bans a player by client number, player ID, or IP in banlist.txt\n" \
"Usage: " S_COLOR_CMD "ban " S_COLOR_VAL "<clientnum|id|ip> <duration|perm> [-noip] [reason]"

#define help_unban \
"removes a ban or kick entry from banlist.txt\n" \
"Usage: " S_COLOR_CMD "unban " S_COLOR_VAL "<id|ip|#index>"

#define help_banlist \
"lists active bans and kicks stored in banlist.txt"

#define help_killserver \
"shuts down the running server"

#endif // SV_HELP_H
