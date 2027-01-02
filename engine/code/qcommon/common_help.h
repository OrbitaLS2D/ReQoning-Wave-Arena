/*
===========================================================================
ReQoning Wave Arena - common_help.h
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
// Editable engine help text for common, cvar, command, filesystem, and network items.
// Format: first line is the short description; remaining lines are full help.

#ifndef COMMON_HELP_H
#define COMMON_HELP_H

#define help_pattern_matching \
"\n" \
"If no argument is passed, the list is unfiltered.\n" \
"If you pass an argument, it is used to filter the list.\n" \
"The star character (*) matches 0, 1, or more characters.\n" \
"\n"

#define help_help_guide \
"^5****************************************************************^7\n" \
"^5*                    RWA Console Help Guide                    *^7\n" \
"^5****************************************************************^7\n" \
"^5* ^7" S_COLOR_CMD "help " S_COLOR_VAL "<cvar|cmd>" S_COLOR_HELP "     - full help, defaults, and range       ^5*^7\n" \
"^5* ^7" S_COLOR_CMD "searchhelp " S_COLOR_VAL "<text>" S_COLOR_HELP "  - search all cvars and commands        ^5*^7\n" \
"^5* ^7" S_COLOR_CMD "cmdlist " S_COLOR_VAL "[filter]" S_COLOR_HELP "   - list console commands                ^5*^7\n" \
"^5* ^7" S_COLOR_CMD "cvarlist " S_COLOR_VAL "[filter]" S_COLOR_HELP "  - list console variables               ^5*^7\n" \
"^5* ^7" S_COLOR_CMD "myid" S_COLOR_HELP "               - print your permanent player ID         ^5*^7\n" \
"^5* ^7" S_COLOR_CMD "!help " S_COLOR_VAL "[cmd]" S_COLOR_HELP "        - list server admin ! commands           ^5*^7\n" \
"^5****************************************************************^7"

#define help_help \
"displays help for a cvar or command (bare /help shows the guide)\n" \
"Usage: " S_COLOR_CMD "help " S_COLOR_VAL "[cvar|command]" S_COLOR_HELP "\n" \
"Alias: " S_COLOR_CMD "man" S_COLOR_HELP "\n" \
help_help_guide

#define help_searchhelp \
"searches all cvars and commands by name, description, or help text\n" \
"Usage: " S_COLOR_CMD "searchhelp " S_COLOR_VAL "<text>" S_COLOR_HELP "\n" \
"Example: " S_COLOR_CMD "searchhelp " S_COLOR_VAL "fps"

#define help_cvarlist \
"lists and filters all cvars\n" \
help_pattern_matching \
"         Argument   Matches\n" \
"Example: r_         cvars starting with 'r_'\n" \
"Example: *light     cvars containing 'light'\n" \
"Example: r_*light   cvars starting with 'r_' AND containing 'light'\n" \
"Flag 'h' indicates full help text is available via " S_COLOR_CMD "help" S_COLOR_HELP "."

#define help_cvar_modified \
"lists all cvars whose values differ from their defaults\n" \
"Usage: " S_COLOR_CMD "cvar_modified " S_COLOR_VAL "[filter]"

#define help_cmdlist \
"lists and filters all commands\n" \
help_pattern_matching \
"         Argument   Matches\n" \
"Example: fs_        commands starting with 'fs_'\n" \
"Example: *list      commands containing 'list'\n" \
"Example: fs_*list   commands starting with 'fs_' AND containing 'list'\n" \
"Flag 'h' indicates full help text is available via " S_COLOR_CMD "help" S_COLOR_HELP "."

#define help_toggle \
"toggles a cvar between boolean or listed values\n" \
"Example: " S_COLOR_CMD "toggle " S_COLOR_CVAR "v" S_COLOR_HELP "\n" \
"         non-" S_COLOR_VAL "0 " S_COLOR_HELP "=> " S_COLOR_VAL "0" S_COLOR_HELP " | " S_COLOR_VAL "0 " S_COLOR_HELP "=> " S_COLOR_VAL "1" S_COLOR_HELP "\n" \
"Example: " S_COLOR_CMD "toggle " S_COLOR_CVAR "v " S_COLOR_VAL "a b c" S_COLOR_HELP "\n" \
"         cycles through " S_COLOR_VAL "a" S_COLOR_HELP " -> " S_COLOR_VAL "b" S_COLOR_HELP " -> " S_COLOR_VAL "c" S_COLOR_HELP " -> " S_COLOR_VAL "a"

#define help_vstr \
"executes the string stored in a cvar as console commands\n" \
"Usage: " S_COLOR_CMD "vstr " S_COLOR_CVAR "<cvar>"

#define help_exec \
"executes commands from a config file\n" \
"Usage: " S_COLOR_CMD "exec " S_COLOR_VAL "<filename.cfg>" S_COLOR_HELP "\n" \
"Use " S_COLOR_CMD "execq " S_COLOR_HELP "to run the config quietly without printing a message."

#define help_writeconfig \
"writes archived cvars and key binds to a config file\n" \
"Usage: " S_COLOR_CMD "writeconfig " S_COLOR_VAL "<filename>"

#define help_set \
"sets the value of a cvar\n" \
"Usage: " S_COLOR_CMD "set " S_COLOR_CVAR "<cvar> " S_COLOR_VAL "<value>" S_COLOR_HELP "\n" \
"Variants: " S_COLOR_CMD "seta " S_COLOR_HELP "(archive), " S_COLOR_CMD "setu " S_COLOR_HELP "(userinfo), " S_COLOR_CMD "sets " S_COLOR_HELP "(serverinfo)."

#define help_reset \
"resets a cvar back to its default value\n" \
"Usage: " S_COLOR_CMD "reset " S_COLOR_CVAR "<cvar>"

#define help_unset \
"removes a user-created cvar\n" \
"Usage: " S_COLOR_CMD "unset " S_COLOR_CVAR "<cvar>"

#define help_cvar_restart \
"resets all non-ROM/non-init cvars to their default values\n" \
"Usage: " S_COLOR_CMD "cvar_restart"

#define help_com_maxfps \
"maximum client framerate cap\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Uncapped\n" \
"Recommended values: " S_COLOR_VAL "125" S_COLOR_HELP " or " S_COLOR_VAL "250 " S_COLOR_HELP "with V-Sync disabled."

#define help_com_yieldCPU \
"yields CPU time between frames to reduce power and heat\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Busy wait (lowest frame jitter, highest CPU usage)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Sleep between frames when idle (recommended)"

#define help_com_logfile \
"console logging to qconsole.log\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled (buffered)\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Enabled and flushed after every write"

#define help_com_hunkMegs \
"memory (in MB) reserved for map, model, and texture hunk data\n" \
"Requires a restart to take effect."

#define help_com_zoneMegs \
"memory (in MB) reserved for dynamic zone allocations\n" \
"Requires a restart to take effect."

#define help_com_soundMegs \
"memory (in MB) reserved for loaded sound effects\n" \
"Requires a restart to take effect."

#define help_developer \
"enables extra developer diagnostic messages\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_timescale \
"scales simulation speed (cheat-protected)\n" \
S_COLOR_VAL "    1.0 " S_COLOR_HELP "= Normal speed\n" \
S_COLOR_VAL "    0.5 " S_COLOR_HELP "= Half speed (slow motion)\n" \
S_COLOR_VAL "    2.0 " S_COLOR_HELP "= Double speed"

#define help_vm_load \
"VM execution mode for game modules\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Native shared library\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Interpreted QVM\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= JIT-compiled QVM"

#define help_fs_game \
"active mod directory name\n" \
"Leave empty for default " S_COLOR_VAL "baserwa" S_COLOR_HELP "."

#define help_net_qport \
"internal network port identifier\n" \
"Allows multiple players behind the same NAT router to connect using one IP address."

#endif // COMMON_HELP_H
