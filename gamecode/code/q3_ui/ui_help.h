/*
===========================================================================
ReQoning Wave Arena - ui_help.h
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
// Editable user interface (q3_ui) help text for RWA menu and browser cvars.
// Format: first line is the short description; remaining lines are full help.

#ifndef UI_HELP_H
#define UI_HELP_H

#define help_ui_browserMaster \
"server browser source filter\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Local LAN\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Internet\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Favorites"

#define help_ui_browserGameType \
"server browser mode/gametype filter index\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= All modes"

#define help_ui_browserSortKey \
"server browser sort column\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Server name\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Map\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Open player slots\n" \
S_COLOR_VAL "    3 " S_COLOR_HELP "= Gametype\n" \
S_COLOR_VAL "    4 " S_COLOR_HELP "= Ping"

#define help_ui_browserShowFull \
"includes full servers in the server browser list\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hide full servers\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Show full servers"

#define help_ui_browserShowEmpty \
"includes empty servers in the server browser list\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hide empty servers\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Show empty servers"

#define help_bot_skill \
"default bot skill level for bot_minplayers and arena bots (0-5)\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Random (1-4, never Nightmare)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= I Can Win\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Bring It On\n" \
S_COLOR_VAL "    3 " S_COLOR_HELP "= Hurt Me Plenty (default)\n" \
S_COLOR_VAL "    4 " S_COLOR_HELP "= Hardcore\n" \
S_COLOR_VAL "    5 " S_COLOR_HELP "= Nightmare"

#define help_g_arenasFile \
"custom arenas definition file path (read-only/init)"

#define help_g_botsFile \
"custom bots definition file path (latched)"

#define help_ui_ffa_fraglimit \
"default frag limit saved for the Start Server FFA menu"

#define help_ui_ffa_timelimit \
"default time limit (minutes) saved for the Start Server FFA menu"

#define help_ui_tourney_fraglimit \
"default frag limit saved for the Start Server Duel/Tourney menu"

#define help_ui_tourney_timelimit \
"default time limit (minutes) saved for the Start Server Duel/Tourney menu"

#define help_ui_team_fraglimit \
"default frag limit saved for the Start Server TDM menu"

#define help_ui_team_timelimit \
"default time limit (minutes) saved for the Start Server TDM menu"

#define help_ui_team_friendly \
"default friendly fire toggle saved for the Start Server TDM menu"

#define help_ui_ctf_capturelimit \
"default capture limit saved for the Start Server CTF menu"

#define help_ui_ctf_timelimit \
"default time limit (minutes) saved for the Start Server CTF menu"

#define help_ui_ctf_friendly \
"default friendly fire toggle saved for the Start Server CTF menu"

#define help_ui_1fctf_capturelimit \
"default capture limit saved for the Start Server 1-Flag CTF menu"

#define help_ui_1fctf_timelimit \
"default time limit (minutes) saved for the Start Server 1-Flag CTF menu"

#define help_ui_1fctf_friendly \
"default friendly fire toggle saved for the Start Server 1-Flag CTF menu"

#define help_ui_favorite_server \
"saved favorite server address slot in the server browser (server1-server16)"

#endif // UI_HELP_H
