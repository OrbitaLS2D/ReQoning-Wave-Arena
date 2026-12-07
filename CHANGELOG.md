# Changelog

## 1.0.0 beta — 2026-12-06

Engine and gamecode both report **RWA 1.0.0 beta**. Network protocol is still 75, so 1.0.0 beta connects to 0.3.4a, 0.3.4, and 0.3.3b.

### Rotation and map pool
- `g_rotation` is 0 or 1 (it used to name a rotation script file; that format is gone). 0 picks a random allowed mode and a fitting map (an admin-set `nextmap` / `vstr` chain still wins). 1 plays `sv_mapPoolFile` (default `mappool.txt`) in order, one `map|mode` line per map. A callvote map or mode, or a console `map` command, is a one-map detour; afterwards the rotation resumes after the last pool map played. `rotate [line]` (console / rcon) and `callvote nextmap [line]` step through the pool or jump to a line. `callvote nextmap` is allowed only when `g_rotation` is 1 and the pool has usable lines (it replaces the stock `vstr nextmap` vote); otherwise it is refused. An empty, missing, or unusable pool warns and acts as 0.
- The per-mode `<mode>pool.txt` files and `sv_mapPoolDir` are gone. A default `mappool.txt` (baseq3 FFA / TDM / CTF maps, no 1v1 lines) ships in `rwapak1-scripts.pk3`. Example pools for every available mode are in `docs/mappools/`. The 1fctf example lists the Team Arena maps tagged `oneflag` and notes that the Team Arena paks are required; stock `q3ctf*` maps do not fit 1fctf.
- A dedicated server started with no `+map` loads a short bootstrap map, then the game rotation picks the first real map. Every map change still goes through `G_QueueMapCommand`.

### End-of-match vote
- `g_mapVote` (default 1) offers up to three maps at intermission, never the map just played: with a usable pool, the next pool map in its pool mode plus two random installed maps that are not in the pool and fit the current mode; with no pool, three random fitting maps. Duel votes use only the pool's 1v1 lines; with none, the stock loser kick and `map_restart` run. A winning pool card advances the rotation; a winning random card is a one-map detour.
- The vote is a q3_ui menu of clickable levelshots (`ui_eom_mapvote.c`).

### Dedicated server config
- `baserwa/server.cfg` holds the admin-changeable settings, in sections. The dedicated server runs it after `rwaconfig_server.cfg` and before `autoexec.cfg`, so its values win. If the file is missing, the server writes the default again (the same text is embedded from `assets/server.cfg` via `engine/code/qcommon/rwa_servercfg.h`). It is never packed. A commented copy with every default is `docs/server.cfg.example.txt`. `make install` copies `assets/server.cfg` to `PREFIX/baserwa/` unless one is already there.
- `make` now builds six `rwapak*.pk3` files (`rwapak1-scripts` through `rwapak6-vm`) with `pack-pk3.py`. Install layout, search order, and the map pool file are documented in `docs/folders.md`.

### Cvar lockdown
- Tuning cvars were removed (speed, gravity, knockback, quad, weapon damage and splash, item respawns, grapple numbers, obelisk and cube values, `removeammo` / `removeitem` / `removepowerup`, `g_1FRespawn`, `g_loadCustomEnts`, and the rest listed in `docs/cvars/server.txt`). Their values are constants in `gamecode/code/game/g_tuning.h`, or mode-table fields. An old config that still sets one gets an ignored-cvar note on map load.
- `g_unlagged` was removed; Unlagged is always on. Players can still turn their own compensation off with `cg_delag`.
- `g_predictPVS` defaults to 1. It uses the Quake3e `SVF_SELF_PORTAL2` engine extension, which this engine has.
- `g_railJump` is a mode-table field: on for the instagib modes (`iffa`, `ictf`, `ift`) only. `g_grapple` is a mode-table field and is off in every mode for now.
- `g_smoothClients` stays a changeable cvar (default 1, archived).
- cgame shotgun pellets now use the shared pellet constants. They used to read values the server never sent, so the client drew zero pellets.

### Map fit
- One fit rule is used everywhere (pool, rotation, ballot, votes): frag modes (ffa, iffa, tdm, 1v1) run on any installed map, including one with no arena file; flag modes (ctf, ictf, 1fctf) need the arena type tag (`ctf`, or `oneflag` / a Team Arena flag layout for 1fctf). Stock `q3ctf*` maps are two-flag only and do not fit 1fctf.

### Scoreboard and connecting screen
- The in-match scoreboard was rewritten (`cg_scoreboard.c`) to a per-mode column layout in the 640×480 virtual screen, with compact rows when needed. Notify lines are hidden while the board is up (`con_hideNotify`).
- The connecting-screen map title shrinks or wraps so a long worldspawn message fits on the levelshot. The screen also shows the running mode title.
- Deaths are kept across a team change on the same map.

### Config and default binds
- After `rwaconfig.cfg` is exec'd (it starts with `unbindall`), new binds added to a later `default.cfg` are applied only on keys that are still unbound (`Key_ApplyUnboundDefaults`, gated by `rwa_configVersion`). Custom binds are left alone.

### Build and Windows
- 32-bit Windows is rejected by the engine Makefile (`PLATFORM=mingw32 ARCH=x86` errors out). The 64-bit MinGW client now links vendored libcurl 8.23.0 (was 8.4.0) with schannel (`-lbcrypt -lsecur32 -ladvapi32`). The 32-bit MinGW and leftover Visual Studio libcurl binaries were removed.
- Two libvorbis sources zero a local buffer first so gcc 14 `-Wmaybe-uninitialized` stays quiet (values are unchanged).
- Unused missionpackplus grenade-explosion frames under `assets/models/weaphits/glboom/` were removed. The shader uses the stock id paths, which load from the player's own paks.

### Modes
- XPCTF is not in the current plan (see `TODO.md` Ideas). The unavailable `xpctf` row remains in the mode table.


## 0.3.4a — 2026-11-29

Engine and gamecode both report **RWA 0.3.4a**. The 64-bit Windows client now has SDL and zlib built in, so it does not need `SDL264.dll` or `zlib1.dll`. Network protocol is still 75, so 0.3.4a connects to 0.3.4 and 0.3.3b. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot). The Windows exe was cross-compiled and not run as a game.

### Windows
- 64-bit MinGW client links a static SDL 2.0.10 (`engine/code/libsdl/windows/mingw/lib64/libSDL264.a`, built from the official SDL 2.0.10 source) and static zlib (`-l:libz.a`). `SDL264.dll` is no longer copied next to the exe. Controller, window, and sound still use SDL. The OpenGL and Vulkan renderers stay separate DLLs that the client loads at run time. The dedicated server does not use SDL, curl, or zlib.
- The old `SDL264.dll` and `libSDL264.dll.a` stay in the tree. The 32-bit MinGW path still links and copies `SDL2.dll`. Linux still uses the system `libSDL2`.
- A 64-bit MSYS2 or MinGW link needs the vendored `libSDL264.a` and a MinGW static zlib. `docs/BUILD.md` lists the packages.

## 0.3.4 — 2026-11-29

Engine and gamecode both report **RWA 0.3.4**. Unused engine and gamecode removed. The team orders menu is now defined by game type. The Urban Terror server-browser filter is gone. Network protocol is still 75, so 0.3.4 connects to 0.3.3b. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot).

### Unused code
Removed code that was not compiled, not reachable, or not used:

- Global rankings: engine `sv_rankings.c`, game `g_rankings.c` / `g_rankings.h`.
- Unread `com_protocolCompat` flag. A `-compat` suffix on `protocol` is still stripped and ignored, so `+set protocol 75-compat` still becomes 75.
- Unused `Com_MD5Buf`. `cl_guid` still hashes `rwakey` with `Com_MD5File`.
- Unused MASM files `engine/code/asm/common_x64.asm` and `snd_mix_x64.asm`. The `.s` mixer files and `qasm.h` stay.
- Never-compiled `engine/code/unix/linux_joystick.c`. SDL joystick support is unchanged.
- Windows MIDI input (`USE_MIDI` in `win_input.c`).
- Unused Mumble stub and the dead VoIP capture ifdefs (`USE_VOIP` was never defined). Sound playback is unchanged. `svc_voipSpeex` / `svc_voipOpus` still just return. Those enum values stay.
- Leading `q3a:/` strip on the connect address. Trailing-slash trim stays.
- Server `USE_BANS` (`banUser`, `banClient`, the ban file) and the leftover authorize-server `ipAuthorize` handler. `sv_filter` / `filtercmd` stay as the ban system.
- PunkBuster: browser filter, unused item/message strings, `serverInfo_t.punkbuster`, the info-key parse, and unused `SORT_PUNKBUSTER` (both `ui_public.h` copies). Sort keys 0–4 are unchanged. UI syscall `trap_SetPbClStatus` stays at `-88`; the engine still returns 0.
- Remaining CD key leftovers after 0.3.3b: `CL_CDDialog` / `cls.cddialog`, the gamecode `trap_GetCDKey` / `trap_SetCDKey` / `trap_VerifyCDKey` C wrappers, `CDKEY_LEN` / `CDCHKSUM_LEN`, and the UI `UI_HASUNIQUECDKEY` case (an unknown UI command still returns `-1`). Syscall numbers and the engine no-ops stay. `ERR_NEED_CD` is never raised; if it arrived it would be handled like `ERR_DROP`. `UIMENU_NEED_CD` / `UIMENU_BAD_CD_KEY` still open the main menu.
- Unreachable q3_ui files: old System Setup `ui_options.c` (Setup still opens Options through `ui_preferences.c`), `ui_spreset.c`, and `ui_teamorders.c`. The `ui_teamOrders` command, the Controls bind, ESC TEAM ORDERS, and DynamicMenu Team Orders open the team orders menu (still the UI Enhanced dynamic menu).
- Unused `modulus.c` (a standalone helper, never built into the game) and `cg_particles.c`. The `TMOD_*` defines stay. Live particle code stays in `cg_marks.c`.
- `cgame.def`, `game.def`, and `ui.def`.
- Stale `gamecode/build/win32-qvm/` (Windows copies of the QVM tools, `compile.bat`, and incomplete q3asm lists). QVMs still build with `make gamecode` via `gamecode/build/linux-qvm`. Windows still uses the pk3 from Linux `make pak`. MinGW / MSYS2 still builds the Windows engine and renderer DLLs, not QVMs. `docs/BUILD.md` no longer mentions `compile.bat`.
- Unused UI copy of the connect-screen hostname draw helper in `ui_atoms.c`. Cgame still draws the loading-screen hostname.

### Menus
- Team orders: the Controls bind label is now `team orders` (the command is still `ui_teamorders`). The team orders command list is defined by `g_gametype`. Team Deathmatch has the general orders only. CTF adds Capture Flag, Defend Base, Escort the Carrier, and Retrieve Our Flag. One Flag CTF adds Capture Flag, Defend Base, and Escort the Carrier. Overload adds Attack Enemy Base and Defend Base. Harvester adds Harvest and Defend Base. My task? shows in CTF, One Flag CTF, Overload, and Harvester. Retrieve Our Flag is team chat `%s return the flag`. Escort the Carrier is the Mission Pack voice order: `vsay_team followflagcarrier` for Everyone, `vtell <client> followflagcarrier` for a named bot. Other orders stay team chat (`%s get the flag`, `%s defend the base`, `%s attack the enemy base`, `%s harvest`, `What is my job`). The Team Arena scripted menu and HUD team-order picker stay removed.
- Server browser no longer drops servers whose `game` key is `q3ut4` (Urban Terror). Protocol 75 already lists only RWA servers.

### Comments
- The `TMOD_*` comment in `bg_public.h` no longer names the deleted `modulus.c`.
- The particle section in `cg_marks.c` no longer names the deleted `cg_particles.c`.

## 0.3.3b — 2026-11-29

Engine and gamecode both report **RWA 0.3.3b**. Own network protocol (75), random `rwakey` for `cl_guid`, `~/RWA` home folder on Linux, Visual Studio projects removed. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot).

### Protocol 75
- Network protocol is 75 (was 68, with 71 as the checksum protocol). Client and server speak only 75. Protocol 68 connects are rejected. The UDP spoofing checksum is always used on live connections. The client no longer falls back to 68, and the server browser lists only protocol 75 servers. Older RWA, Quake 3, and ioquake3 / Quake3e builds cannot connect to an RWA 0.3.3b server, and RWA 0.3.3b cannot connect to theirs.
- New recordings are `.dm_75`. Playback of `.dm_66`, `.dm_67`, `.dm_68`, and `.dm_71` is kept.
- Dedicated servers still heartbeat `QuakeArena-1`, so they keep listing on the existing Quake 3 masters, under the protocol 75 query (`getservers 75`). `sv_master1-3` hosts and the IPv6 `getserversExt` game name `ReQoningWaveArena` are unchanged.

### cl_guid / home folder
- Client writes a 2048-byte random `rwakey` in the home folder on first launch (`~/RWA/rwakey` on Linux, the install folder on Windows) and hashes it into `cl_guid`. Random bytes come from the OS (`/dev/urandom` / `CryptGenRandom`). `cl_guid` comes only from `rwakey`.
- The engine no longer reads or writes `q3key`, and the CD key code path is removed (no `cl_cdkey`, no CD key validation, no authorize-server request). The UI CD key syscalls stay at the same numbers: get returns an empty string, set is ignored, verify always passes.
- Makefile and CMake client builds define `USE_MD5` and `USE_Q3KEY` so that path is compiled in.
- Linux default home folder is `~/RWA` (was `~/.q3a`). Windows default remains the install folder. An existing `~/.q3a` config and the old `cl_guid` do not carry over; RWA starts with a fresh config and a new `rwakey` in `~/RWA`.

### Build
- Removed the Visual Studio project files (`engine/code/win32/msvc2005/`, `engine/code/win32/msvc2017/`, `gamecode/build/win32-msvc/`) and the MSVC section of `docs/BUILD.md`. Windows builds with the MinGW / MSYS2 engine Makefile. `gamecode/build/win32-qvm/` is kept.
- `./reqwa.x64 --version` / `-v` (and the dedicated binary) print `Linux RWA 0.3.3b Full Executable` / `Linux RWA 0.3.3b Dedicated Server` plus the build date. That text is not shown on a normal launch. Windows has no matching `--version` print.

### Menus
- Internet server browser no longer shows "Visit www.quake3world.com - News, Community, Events, Files" in the status bar. That bar is blank, same as the other server lists.

## 0.3.3a — 2026-11-29

Engine and gamecode both report **RWA 0.3.3a**. Docs and assets cleanup. Menu cursor is unchanged from 0.3.3. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot).

### Docs and assets
- One `assets/` folder. The missionpackplus files that lived in `gamecode/assets` moved into it. `make pak` copies only `assets/`.
- New root `docs/`: `CREDITS.txt`, `BUILD.md` (Linux, MinGW, MSYS2, MSVC; no macOS or OpenGL2), cvar notes (`docs/cvars/`), the `sv_filter` format (`filter.txt`), and the Threewave level-requirements PDF. The PDF, build guide, and cvar notes stay in the repo only.
- `make pak` also packs `docs/CREDITS.txt`, the GPL `COPYING.txt`, `id-readme.txt`, and the libogg, libvorbis, and libjpeg license texts under `docs/` / `docs/third-party/`. `make install` copies `CREDITS.txt` next to the game.
- Removed the upstream Quake3e and missionpackplus READMEs, the rest of `engine/docs`, the Quake3e GitHub workflow, `gamecode/MAPS.md`, the 195 `example-maps` `.ent` files, both old id SDK license copies, the Visual Studio `.user` files, and the unused edawn `gamecode/build/linux/Makefile`.
- GPL `COPYING.txt` and `id-readme.txt` stay in `engine/`. Library licenses stay in `engine/code/`. `docs/cvars/server.txt` notes that its gametype list is the old Missionpack+ 0–4 set. `docs/filter.txt` notes the server loads `filter.txt` from the game folder, not this repo copy.

### Menus
- Removed the unused UI Enhanced 1.2 `.tga` art (50 files) and the unused `ui/assets/3_cursor3.tga` plus its `rwa_menu.shader` stanza. The 36 themed controls in `assets/menu/uie_art/` stay. `uie_creditdisc` was removed from `uie_icons.shader` with `disc.tga`.
- Corner UIE logo removed from the main, map, map-select, and player-model menus. No replacement mark.
- UIE credit line removed from the main menu. Id Software line kept (and the DEMO line in the demo branch). Credits screen, README, `CREDITS.txt`, and INSTALL still credit UI Enhanced 1.0 by Ian Jefferies / HypoThermia.
- Menu cursor remains the 0.3.3 original arrow (`menu/art/3_cursor2`).

## 0.3.3 — 2026-11-29

Engine and gamecode both report **RWA 0.3.3**. Renderer purge, menu theme, connect/loading screens, controller, default binds, and id pak join check. Not yet tested in a running game (client still needs id `pak0`–`pak8` to boot).

### Renderer / platforms
- Removed the ioquake3 OpenGL2 renderer (`engine/code/renderer2`), its Makefile targets (`USE_OPENGL2`, `reqwa_opengl2_*`, GLSL stringify) and its MSVC projects.
- Removed the macOS build: Darwin section of the engine Makefile, `libsdl/macosx`, `make-macosx-*.sh`, the `.icns`, and Mac-only `MACOS_X` / `__APPLE__` branches in RWA engine code. Bundled third-party code (libsdl headers, libcurl, libjpeg, libogg, libvorbis, Vulkan headers) is unchanged.
- The client still DLOPENs `reqwa_opengl_*` and `reqwa_vulkan_*`. OpenGL is the default `cl_renderer`. Setup → Graphics offers OpenGL / Vulkan.
- If Vulkan fails to start, the client unloads it, restarts on the classic OpenGL 1.1 renderer, and saves `cl_renderer` `opengl`.
- Added `r_mode 25` 2560x1440. Existing mode numbers are unchanged.
- Video menu uses the real modes, including desktop and custom, instead of forcing 640x480.

### Fonts
- FreeType TrueType rasterizer removed from `tr_font.c`. The stub still loads pre-rendered `fonts/fontImage_<n>.dat` if present. `r_saveFontData` is removed. No runtime TTF.
- Console stays on `gfx/2d/bigchars`.

### Menu theme
- Original RWA steel/cyan/white art: buttons, frames, tabs, medals, cursor, `unknownmap`, `rwa_loadback`.
- User menuback `ui/assets/rwa_menuback.jpg` on the main and error menus only (not connect/load).
- Thin frame rails at any resolution. Menu text colors are white / cyan.
- Prop fonts are outlined Michroma in 2048 atlases; UV math is still `/ 256`.
- UIE 1.0 `q3_ui` is kept. UIE `.tga` art is still in the repo; the themed `.png` files are used through `rwa_menu.shader`. RWA is not shipped as UI Enhanced.
- Sliders are still sliders. Setup, Main, and in-game ESC layouts are not moved to a left column.

### Connecting / loading
- Connecting (UI): centered CONNECTING TO + IP. The 320x240 frame always shows `menu/art/rwa_connectshot`. This screen stays up through downloads; download progress draws inside the frame.
- Loading (cgame): two-column QL-style layout with levelshot, SERVER HOST = `sv_hostname` with `^` colors (shrinks from 1.0 to 0.75 to fit, then a white "..."), and GAME DETAILS.
- Background is `rwa_loadback`, not the menuback.
- The global MOTD bar still reads `motd` from `updateInfoString`; it is empty because `CL_RequestMotd` is `#if 0`.

### Controller
- Called Controller, not Joystick. SDL game controller is on by default and can be toggled live. Analog look. `in_joystickRaw` for wheels / flight sticks.
- Pad defaults are in `default.cfg`. In menus A = enter, B / Start = back, d-pad = arrows.
- Deadzone is still a slider, named Stick Deadzone.

### default.cfg
- WASD keyboard layout (stock id layout minus arrow keys) plus pad binds.
- An existing `rwaconfig.cfg` starts with `unbindall`, so this does not rewrite an existing user's binds.

### sv_pure / id paks
- If the server references Quake III or Team Arena paks the client does not have with the same checksum, the client refuses to join and says which paks are missing and which have a checksum mismatch.
- id / `idassets` paks are never autodownloaded or served.
- Extra Team Arena paks on the client do not block a join. Booting still does not require Team Arena.

## 0.3.2 — 2026-11-29

Engine and gamecode both report **RWA 0.3.2**. Menus, HUD, and CD key. Not yet tested in a running game (client still needs id `pak0.pk3` to boot).

### Menus
- Menus are id `q3_ui` plus **UI Enhanced 1.0** (Ian Jefferies / HypoThermia). Art is `assets/menu/uie_art/` and `assets/scripts/uie_icons.shader`, taken from the UIE 1.2 release. The 1.2 `ui.qvm`, `.arena` files, and levelshots are not used. RWA is not UI Enhanced.
- Main menu: Single Player, Skirmish, Multiplayer, Setup, Demos, Cinematics, Exit. No Mods button, no Team Arena button. Menus never set `fs_game` to missionpack.
- Credit is on the main menu, the credits screen, README, and INSTALL.
- Skirmish has seven modes: FFA, Tournament, TDM, CTF, One Flag CTF, Overload, Harvester.
- Default skirmish start still writes `sv_pure 1` and `pmove_fixed 1` (UIE defaults).
- Network menu only sets `rate`. It does not set `cl_maxpackets` or `cl_packetdup`. Highest preset is 25000.

### Team Arena UI removed
- Deleted `gamecode/code/ui/` (scripted TA UI) and every `assets/ui/*.menu`, including `hud.menu` / `min_hud.menu`. Also removed `gamecode/assets` `newhud.cfg`, `oghud.cfg`, `oghud2.cfg`, and `ui/mpp*`.
- `rwapak0.pk3` no longer contains `.menu` files. Menus live in `vm/ui.qvm`.
- Moved `ui_public.h` to `gamecode/code/q3_ui/` (menu VM interface).
- Moved `menudef.h` to `gamecode/code/game/` (voice-chat enums still used by game and cgame).
- Deleted unused q3_ui files that the UIE build does not compile: `ui_cdkey.c`, `ui_mods.c`, old `ui_startserver.c`, `ui_saveconfig.c`, `ui_login.c`, `ui_rankings.c`, `ui_rankstatus.c`, `ui_signup.c`, `ui_specifyleague.c`.
- qagame and cgame still build with `-DMISSIONPACK` (unlagged, TA weapons, GTs 5–7).

### HUD
- In-game HUD is the stock Quake 3 status bar and scoreboard. `cg_newdraw.c`, `cg_hudFiles`, and `loadhud` are gone.
- Still drawn: Harvester skulls, One Flag CTF flag status, prox mine countdown, Missionpack gametype names, vote sounds, voice chat, scoreboard team-task icons, and the persistent powerup (rune) icon.
- Removed with the TA HUD: talking-head voice popup, `nextTeamMember` / `prevTeamMember` / `nextOrder`, `scoresUp` / `scoresDown`, HUD chat ticker.
- Scoreboard team-task icons still load `ui/assets/statusbar/*.tga` from the Team Arena pak if you have it.

### CD key
- CD key check is removed. No CD key menu, no Setup entry, no main-menu verify. `UIMENU_NEED_CD` / `UIMENU_BAD_CD_KEY` open the main menu. `UI_HASUNIQUECDKEY` returns false.
- Engine `UI_VERIFY_CDKEY` always succeeds. Client does not send a key to id's authorize server.
- Did not enable engine `STANDALONE` (that also changes server pmove/sync cvars). Syscall numbers are unchanged. `q3key` is still read and written; `cl_guid` is unchanged. id pak loading is unchanged.

### Unlagged / net / memory (already in this tree)
- First-person lightning always aims at the current view. `cg_trueLightning` is removed.
- Client hitscan prediction always runs when the server has unlagged (`cgs.g_unlagged`). `cg_delag` is removed.
- Dedicated `com_hunkMegs` default is 256, same as the client. `rate`, `snaps`, `com_maxfps`, `cl_maxpackets`, and zone cvars are not locked.
- Gamecode `sv_fps` default is 40, matching 0.3.1 net defaults.

## 0.3.1
- Modern video/audio/net defaults (desktop res, trilinear, 44 kHz, 125 fps, fov 100).
- User settings saved as `rwaconfig.cfg` (not `q3config.cfg`) so Steam leftover configs cannot override RWA.
- `default.cfg` is still the factory file in `rwapak0.pk3`.
- Dedicated server uses `rwaconfig_server.cfg`.

0.3.1 — 2026-09-14

- Out-of-box defaults for 2026: desktop resolution, picmip 0, trilinear, anisotropy 16, VBO, 32-bit color/textures.
- Memory: com_hunkMegs 256 (client) / 128 (dedicated), com_soundMegs 32, com_zoneMegs 12.
- Net: rate 25000, snaps 40, cl_maxpackets 125, sv_fps 40.
- cg_fov 100, s_khz 44, vsync off, com_maxfps 125.
- `default.cfg` in rwapak0 overrides id/TA 1999 defaults.

## 0.3.0 — 2026-09-14

- Play stock Quake III 1.32 demos (`/demo four`). Accepts `baseq3-1` and `missionpack-1` game versions.
- Engine and gamecode both report **RWA 0.3.0**.

## 0.2.2 — 2026-09-14

- Game pak is `baserwa/rwapak0.pk3` only. `pak3a.pk3` and `rwapak1.pk3` are not built.

## 0.2.1 — 2026-09-14

- `/cv capturelimit` works (missing comma had glued it to warmup).
- `ovld`, `harv`, and `oneflag` are accepted gametype names.
- `1fctf` is not parsed as duel. 1FCTF needs a white flag (TA mpteam*/mpterra*/mpq3ctf*, or arena oneflag).
- Removed unused home-gametype helpers. Map-only votes keep the current mode.


## 0.2.0 — 2026-09-14

First tracked release. Engine and gamecode both report **RWA 0.2.0**.

### What it is
- Standalone arena shooter on Quake3e + Missionpack+ gamecode.
- Does not launch baseq3 or Team Arena as a mod.
- Needs your own `idassets/baseq3/pak0–8`. Team Arena pak is optional.
- Extra maps go in `~/RWA/maps/`.

### Build
- One `make` builds the engine, VMs, `rwapak0.pk3`, and installs to `~/RWA`.
- Binaries: `reqwa.x64` / `reqwa.ded.x64`.
- Folder layout: `baserwa/`, `idassets/baseq3/`, `idassets/missionpack/`, `maps/`.

### Net / hits
- Unlagged the original way (server rewind + client delag).
- Bounding-box draw is cheat-protected.

### Maps / gametypes
- FFA, duel, TDM, and single-player can run on any map (including CTF maps).
- CTF, 1FCTF, overload, and harvester need the map’s arena type.
- Names work as well as numbers: `ffa`, `duel`/`1v1`, `tdm`, `ctf`, `1fctf`, `ovld`, `harv`.

### Votes (`/cv` and `callvote`)
- `/cv` is the short form of `callvote`.
- Empty `/cv` lists commands.
- Empty `/cv map` lists maps in groups (FFA / CTF / 1FCTF / OVLD / HARV).
- Empty `/cv gametype` (also `gt`, `g_gametype`) lists modes.
- `warmup` and `g_warmup` both work.
- `/cv map q3dm6` or `/cv map q3ctf1 ctf` — refuses a bad combo in red.
- `texturegrab` and `test_bigbox` stay off the vote list. Admin `/map` can still load them.

### Console
- Colored cvar prints.
- `g_gametype` shows the number and the name.

### Menu
- Team Arena style UI, RWA main menu (no Mods button).
- Branding: OrbitaL Software, based on Quake III Arena / Team Arena.
