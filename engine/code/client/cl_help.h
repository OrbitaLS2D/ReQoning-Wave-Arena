/*
===========================================================================
ReQoning Wave Arena - cl_help.h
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
// Editable engine help text for client, console, input, and sound items.
// Format: first line is the short description; remaining lines are full help.

#ifndef CL_HELP_H
#define CL_HELP_H

#define help_con_drawHelp \
"controls the help panel drawn below the console\n" \
"Bitmask (add values together):\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enable the help panel\n" \
S_COLOR_VAL "    2 " S_COLOR_HELP "= Draw panel even when no help text is available\n" \
S_COLOR_VAL "    4 " S_COLOR_HELP "= Show owning modules\n" \
S_COLOR_VAL "    8 " S_COLOR_HELP "= Show cvar attributes (Archived, Latched, etc.)"

#define help_con_colBG \
"RGBA hex color of the help panel background\n" \
"Format: " S_COLOR_VAL "RRGGBBAA" S_COLOR_HELP " (default: " S_COLOR_VAL "101013F6" S_COLOR_HELP ")."

#define help_con_colBorder \
"RGBA hex color of the help panel border\n" \
"Format: " S_COLOR_VAL "RRGGBBAA" S_COLOR_HELP " (default: " S_COLOR_VAL "4778B2FF" S_COLOR_HELP ")."

#define help_con_colArrow \
"RGBA hex color of console backscroll arrows\n" \
"Format: " S_COLOR_VAL "RRGGBBAA" S_COLOR_HELP " (default: " S_COLOR_VAL "4778B2FF" S_COLOR_HELP ")."

#define help_con_colShadow \
"RGBA hex color of help panel text shadows\n" \
"Format: " S_COLOR_VAL "RRGGBBAA" S_COLOR_HELP " (default: " S_COLOR_VAL "000000FF" S_COLOR_HELP "; set alpha to 00 to disable)."

#define help_con_colText \
"RGB hex color of default console and help panel text\n" \
"Format: " S_COLOR_VAL "RRGGBB" S_COLOR_HELP " (default: " S_COLOR_VAL "E2E2E2" S_COLOR_HELP ")."

#define help_con_colCVar \
"RGB hex color of cvar names in help and searchhelp output\n" \
"Format: " S_COLOR_VAL "RRGGBB" S_COLOR_HELP " (default: " S_COLOR_VAL "4778B2" S_COLOR_HELP ")."

#define help_con_colCmd \
"RGB hex color of command names in help and searchhelp output\n" \
"Format: " S_COLOR_VAL "RRGGBB" S_COLOR_HELP " (default: " S_COLOR_VAL "4FA7BD" S_COLOR_HELP ")."

#define help_con_colValue \
"RGB hex color of values and ranges in help output\n" \
"Format: " S_COLOR_VAL "RRGGBB" S_COLOR_HELP " (default: " S_COLOR_VAL "E5BC39" S_COLOR_HELP ")."

#define help_con_colHelp \
"RGB hex color of help descriptions and body text\n" \
"Format: " S_COLOR_VAL "RRGGBB" S_COLOR_HELP " (default: " S_COLOR_VAL "ABC1C6" S_COLOR_HELP ")."

#define help_con_scale \
"console font scale multiplier\n" \
"Higher values make console text and the help panel larger."

#define help_con_notifytime \
"seconds that chat and notify lines stay visible at the top of the screen\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Hides notify lines"

#define help_con_autoclear \
"clears the console input line when closing the console\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Keep typed text\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Clear typed text on close"

#define help_cl_conColor \
"custom RGBA console background color (0-255 per channel)\n" \
"Format: " S_COLOR_VAL "\"R G B A\"" S_COLOR_HELP " (empty uses the console shader)."

#define help_cl_renderer \
"selects the active graphics renderer backend\n" \
S_COLOR_VAL "    opengl " S_COLOR_HELP "= OpenGL renderer\n" \
S_COLOR_VAL "    vulkan " S_COLOR_HELP "= Vulkan renderer\n" \
"Run " S_COLOR_CMD "vid_restart " S_COLOR_HELP "after changing."

#define help_cl_maxpackets \
"maximum client command packets sent to the server per second\n" \
"Higher values reduce input latency; " S_COLOR_VAL "125 " S_COLOR_HELP "is recommended for online play."

#define help_cl_packetdup \
"number of duplicate command packets sent to reduce packet-loss hiccups\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= No duplication (lowest bandwidth)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Duplicate once (recommended for internet play)"

#define help_snaps \
"requested server snapshots per second\n" \
"Should match or exceed the server's " S_COLOR_CVAR "sv_fps " S_COLOR_HELP "(typically " S_COLOR_VAL "40" S_COLOR_HELP ")."

#define help_rate \
"maximum network bandwidth in bytes per second\n" \
S_COLOR_VAL "    25000 " S_COLOR_HELP "or higher is recommended for broadband connections."

#define help_cl_allowDownload \
"controls automatic downloading of missing maps and assets from servers\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_cl_autoRecordDemo \
"automatically records a demo for every match\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_sensitivity \
"mouse aim sensitivity multiplier\n" \
"Applies to both horizontal and vertical look speed."

#define help_m_pitch \
"vertical mouse look scale\n" \
"Use a negative value (e.g. " S_COLOR_VAL "-0.022" S_COLOR_HELP ") to invert vertical mouse look."

#define help_m_yaw \
"horizontal mouse look scale\n" \
"Default is " S_COLOR_VAL "0.022" S_COLOR_HELP "."

#define help_m_filter \
"smooths mouse movement across two frames\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Raw input (recommended)\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Averaged over two frames"

#define help_in_mouse \
"mouse input mode\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Disabled\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Enabled"

#define help_s_volume \
"master sound effects volume\n" \
"Range: " S_COLOR_VAL "0.0 " S_COLOR_HELP "(muted) to " S_COLOR_VAL "1.0 " S_COLOR_HELP "(full volume)."

#define help_s_musicvolume \
"background music volume\n" \
"Range: " S_COLOR_VAL "0.0 " S_COLOR_HELP "(muted) to " S_COLOR_VAL "1.0 " S_COLOR_HELP "(full volume)."

#define help_s_muteWhenUnfocused \
"mutes game audio when the window loses focus\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Keep playing audio\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Mute while unfocused"

#define help_s_muteWhenMinimized \
"mutes game audio when the window is minimized\n" \
S_COLOR_VAL "    0 " S_COLOR_HELP "= Keep playing audio\n" \
S_COLOR_VAL "    1 " S_COLOR_HELP "= Mute while minimized"

#define help_condump \
"saves the console scrollback buffer to a text file\n" \
"Usage: " S_COLOR_CMD "condump " S_COLOR_VAL "<filename.txt>"

#define help_clear \
"clears all text from the console buffer"

#define help_toggleconsole \
"opens or closes the drop-down console"

#define help_bind \
"binds a key to a console command, or prints its current binding\n" \
"Usage: " S_COLOR_CMD "bind " S_COLOR_VAL "<key> [command]" S_COLOR_HELP "\n" \
"Example: " S_COLOR_CMD "bind " S_COLOR_VAL "f \"+zoom\""

#define help_unbind \
"removes the command bound to a key\n" \
"Usage: " S_COLOR_CMD "unbind " S_COLOR_VAL "<key>"

#define help_unbindall \
"clears all key bindings"

#define help_bindlist \
"lists all currently bound keys and their commands"

#define help_rcon \
"sends a command to the server with the rcon password\n" \
"Usage: " S_COLOR_CMD "rcon " S_COLOR_VAL "<command> [args]" S_COLOR_HELP "\n" \
"Needs " S_COLOR_CVAR "rconPassword" S_COLOR_HELP ". The server runs the command as if typed on its console."

#define help_myid \
"prints your signed RWA player ID (derived from rwakey in your home folder)\n" \
"Works offline with no server connection. Back up " S_COLOR_VAL "rwakey " S_COLOR_HELP "to keep your ID."

#define help_connect \
"connects to a multiplayer server\n" \
"Usage: " S_COLOR_CMD "connect " S_COLOR_VAL "<address[:port]>"

#define help_reconnect \
"reconnects to the last server you joined"

#define help_disconnect \
"disconnects from the current server and returns to the main menu"

#define help_record \
"starts recording a client demo\n" \
"Usage: " S_COLOR_CMD "record " S_COLOR_VAL "[demoname]" S_COLOR_HELP "\n" \
"Use " S_COLOR_CMD "stoprecord " S_COLOR_HELP "to stop recording."

#define help_stoprecord \
"stops recording the active client demo"

#define help_demo \
"plays back a recorded demo file\n" \
"Usage: " S_COLOR_CMD "demo " S_COLOR_VAL "<demoname>"

#define help_screenshot \
"saves a screenshot to the screenshots folder\n" \
"Usage: " S_COLOR_CMD "screenshot " S_COLOR_VAL "[filename]" S_COLOR_HELP "\n" \
"Also available: " S_COLOR_CMD "screenshotJPEG" S_COLOR_HELP ", " S_COLOR_CMD "screenshotPNG" S_COLOR_HELP "."

#define help_vid_restart \
"restarts the video and renderer subsystem to apply latched graphics cvars"

#define help_snd_restart \
"restarts the sound subsystem to apply latched audio cvars"

#endif // CL_HELP_H
