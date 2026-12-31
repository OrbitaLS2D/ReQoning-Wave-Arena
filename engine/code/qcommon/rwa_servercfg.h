/*
===========================================================================
Copyright (C) 2026 OrbitaLS2D / Pew Pew Productions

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
/* RWA: generated from assets/rwaserver.cfg by gen-servercfg-h.py; do not edit. */
#ifndef RWA_SERVERCFG_H
#define RWA_SERVERCFG_H

static const char rwa_defaultServerCfg[] =
	"// ReQoning Wave Arena dedicated server config (baserwa/rwaserver.cfg)\n"
	"// This is the only dedicated config. Edit it as you like. The server writes\n"
	"// this default only if the file is missing; it never overwrites an existing\n"
	"// file and never dumps archived cvars into it. Anything not set here stays\n"
	"// at its default. The client still uses rwaconfig.cfg.\n"
	"// Every cvar is explained in docs/rwaserver.cfg.example.txt (source repository).\n"
	"\n"
	"// ---- Server info ----\n"
	"set sv_hostname \"noname\"\n"
	"set sv_maxclients \"8\"\n"
	"set sv_privateClients \"0\"\n"
	"set sv_privatePassword \"\"\n"
	"set g_password \"\"\n"
	"set g_motd \"\"\n"
	"set sv_keywords \"\"\n"
	"set sv_pure \"1\"\n"
	"set sv_maxclientsPerIP \"3\"\n"
	"set sv_clientTLD \"0\"\n"
	"set sv_reconnectlimit \"3\"\n"
	"set sv_floodProtect \"1\"\n"
	"set g_maxGameClients \"0\"\n"
	"set g_inactivity \"0\"\n"
	"set g_filterBan \"1\"\n"
	"set g_banIPs \"\"\n"
	"set sv_filter \"filter.txt\"\n"
	"\n"
	"// ---- Network ----\n"
	"set net_ip \"0.0.0.0\"\n"
	"set net_port \"27960\"\n"
	"set net_ip6 \"::\"\n"
	"set net_port6 \"27960\"\n"
	"set net_enabled \"1\"\n"
	"set sv_minRate \"0\"\n"
	"set sv_maxRate \"0\"\n"
	"set sv_lanForceRate \"1\"\n"
	"set sv_fps \"40\"\n"
	"set sv_timeout \"200\"\n"
	"set sv_zombietime \"2\"\n"
	"set sv_allowDownload \"1\"\n"
	"set sv_dlRate \"100\"\n"
	"set sv_dlURL \"\"\n"
	"set sv_master4 \"\"\n"
	"set sv_master5 \"\"\n"
	"\n"
	"// ---- Memory ----\n"
	"set com_hunkMegs \"128\"\n"
	"\n"
	"// ---- Modes ----\n"
	"// RWA: Infected hidden for now (dropped; to be rethought). Old default:\n"
	"// set server_availableModes \"1v1 2v2 mt ta ca rwa ffa iffa infected tdm itdm ctf rctf 1fctf ictf ft ift rft\"\n"
	"set server_availableModes \"1v1 2v2 mt ta ca rwa ffa iffa tdm itdm ctf rctf 1fctf ictf ft ift rft rfa\"\n"
	"// RWA: map entities are fixed per mode: rctf and 1fctf use ta; every other mode uses vq3\n"
	"\n"
	"// ---- Rotation and map pool ----\n"
	"set server_rotation \"0\"\n"
	"set server_mapPoolFile \"mappool.txt\"\n"
	"set nextmap \"\"\n"
	"\n"
	"// ---- Voting ----\n"
	"set g_allowVote \"1\"\n"
	"set g_mapVote \"1\"\n"
	"set server_availableVotes \"map_restart map nextmap kick clientkick spectate mode timelimit fraglimit capturelimit roundlimit\"\n"
	"\n"
	"// ---- Teams and joining ----\n"
	"set g_autoJoin \"0\"\n"
	"set g_teamAutoJoin \"0\"\n"
	"set g_teamForceBalance \"1\"\n"
	"set g_redteam \"\"\n"
	"set g_blueteam \"\"\n"
	"set g_minPlayers \"2\"\n"
	"set g_maxPlayers \"0\"\n"
	"set g_minTeamPlayers \"1\"\n"
	"set g_maxTeamPlayers \"0\"\n"
	"\n"
	"// ---- Ready-up ----\n"
	"set sv_warmupReadyPercentage \"0.51\"\n"
	"\n"
	"// ---- Gameplay / limits ----\n"
	"set timelimit \"0\"\n"
	"set fraglimit \"20\"\n"
	"set capturelimit \"8\"\n"
	"// RWA: locked/dev-only at 10; only devmap or developer 1 can change it\n"
	"set g_warmup \"10\"\n"
	"set g_allowKill \"0\"\n"
	"// RWA: locked/dev-only at 20; only devmap or developer 1 can change it\n"
	"set g_forcerespawn \"20\"\n"
	"// RWA: locked/dev-only at 1; only devmap or developer 1 can change it\n"
	"set server_teleportMissiles \"1\"\n"
	"\n"
	"// ---- Bots ----\n"
	"set bot_enable \"1\"\n"
	"set bot_minplayers \"0\"\n"
	"set bot_skill \"3\"\n"
	"set bot_thinktime \"100\"\n"
	"set bot_nochat \"0\"\n"
	"set bot_fastchat \"0\"\n"
	"// RWA: locked/dev-only at 1; only devmap or developer 1 can change it\n"
	"set bot_rocketjump \"1\"\n"
	"set bot_grapple \"0\"\n"
	"set bot_challenge \"0\"\n"
	"set bot_reloadcharacters \"0\"\n"
	"\n"
	"// ---- Logging ----\n"
	"set g_log \"games.log\"\n"
	"set g_logSync \"0\"\n"
	"set logfile \"0\"\n"
	"\n"
	"// ---- Anti-lag (Unlagged is always on) ----\n"
	"set g_predictPVS \"1\"\n"
	"set g_smoothClients \"1\"\n"
	"// RWA: locked/dev-only at 0; only devmap or developer 1 can change it\n"
	"set pmove_fixed \"0\"\n"
	"// RWA: locked/dev-only at 8; only devmap or developer 1 can change it\n"
	"set pmove_msec \"8\"\n"
	"set g_synchronousClients \"0\"\n"
	"\n"
	"// ---- Admin / rcon ----\n"
	"set rconPassword \"\"\n";

#endif
