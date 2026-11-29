# Changelog

## Unreleased

Menus, HUD, and CD key. Built on 0.3.1. Not a version bump; engine still reports **RWA 0.3.1**. Not yet tested in a running game (client still needs id `pak0.pk3` to boot).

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
