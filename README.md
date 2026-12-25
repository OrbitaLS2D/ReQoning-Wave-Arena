# ReQoning Wave Arena

An homage to **Quake III Arena**, **Team Arena**, **Rocket Arena**, **OSP**, and **Threewave**.

Arena FPS built on [Quake3e](https://github.com/ec-/Quake3e) with Team Arena–derived gamecode.

RWA runs the modes people actually play — item Duel, 2v2, FFA, TDM, CTF, One Flag CTF, and instagib FFA, TDM and CTF — and more (see [Gametypes](#gametypes)), as one game on the classic map pool if you already own Quake III.

## Play style

This is not a campaign and not a hero shooter.

- Movement and aim decide the fight.
- **Gametype rules are fixed per mode**, taken from the most popular Quake III and Quake Live setups. Same weapons, health, and armor for a mode on every server. The item ruleset (`g_ruleset`, Quake 3 Arena or Team Arena items) can be set by the server or voted in `1v1`, `2v2`, `mt`, `ffa`, `tdm` and `ft`, and the match limits (timelimit, fraglimit, capturelimit, roundlimit) can be changed by vote.
- **Duel** is item control (the old tournament 1v1).
- Default server cap is **8 players** (`sv_maxclients`; the engine maximum is 64). Max team size (`g_maxTeamPlayers`) defaults to no limit. Admin can change both.
- **Fullbright / bright skins:** `cg_enemyModel fb` (fullbright) or `pm` (bright colors) for enemy skins; `cg_teamModel pm` for teammates.
- **CTF:** Quake 3 Arena items only. Team Arena guns (nailgun, chaingun) and runes do not spawn, even if the map has them.
- Warmup uses the **same guns as the gametype and map**. No separate warmup arsenal.

If you have Quake III `pak0`–`pak8` (and optional Team Arena data), **any Quake III or converted Quake Live map that uses stock shader paths will load** — workshop maps, LvL World pk3s, the usual duel pool. This game does not launch stock `baseq3` or Team Arena. Those folders are asset libraries only.

## Gametypes

Playable modes (default `server_availableModes`): `1v1`, `2v2`, `mt`, `ta`, `ca`, `rwa`, `ffa`, `iffa`, `tdm`, `itdm`, `ctf`, `rctf`, `1fctf`, `ictf`, `ft`, `ift`, `rft`, and `rfa`. The rules of each mode are hard-coded in the mode table (`bg_modeTable` in the game code); the full table is in [`docs/cvars/server.txt`](docs/cvars/server.txt). Planned row (`xpctf`) is marked not available and cannot be selected or voted yet. `infected` is hidden for now: it is not in the default `server_availableModes`, not in the Practice, Start Server or Create Server lists, and skipped in the server browser's Mode filter.

| Mode | How it plays |
|---|---|
| **Duel (`1v1`)**| 1v1. 10 min, no frag limit. 125 health, no armor, gauntlet + machinegun, items on. Stock tournament waiting line; the winner stays. |
| **ReQ1v1 (`mt`)**| Multitourney: multiple simultaneous isolated 1v1 duels on one map (`g_mtGames`, default 4, max 6). Same rules as Duel; W/L re-pairing after match end; spectators switch arenas with `\game <0..N-1>` or queue with `\team q`. |
| **2v2 Duel (`2v2`)**| CPMA 2v2: two players per team. 15 min, no frag limit; a score tied at the timelimit adds 5 minute overtime periods. 100 health, no armor, gauntlet + machinegun (50 bullets), items on. Weapons respawn in 10 seconds; dead players drop nothing. |
| **Free For All (`ffa`)**| No teams; player cap is the server cap (`sv_maxclients`, default 8) unless `g_maxPlayers` sets one. Items on. 15 min / 50 frags. Gauntlet + machinegun at spawn. With the default `g_ruleset vq3` the map's Team Arena guns (nailgun, chaingun) do not spawn; `g_ruleset ta` lets them spawn if the map has them. |
| **Insta FFA (`iffa`)**| Railgun + gauntlet only, one hit kills, rail jump. No items of any kind. No fall or self damage. 15 min / 50 frags. Same player cap as FFA. |
| **Team Deathmatch (`tdm`)**| Teams; team size has no limit by default (`g_maxTeamPlayers`). Items on. 15 min / 150 frags. Gauntlet + machinegun at spawn. |
| **Insta TDM (`itdm`)**| Teams, railgun + gauntlet only, one hit kills, rail jump. No items of any kind. No fall or self damage. 15 min / 150 frags. |
| **Capture The Flag (`ctf`)**| Team size has no limit by default (`g_maxTeamPlayers`). Items on, with Quake 3 Arena items only; Team Arena guns (nailgun, chaingun) and runes do not spawn. 15 min / 8 captures. Weapons respawn in 5 seconds. |
| **One Flag CTF (`1fctf`)**| One neutral flag. Team size has no limit by default (`g_maxTeamPlayers`). Items on. 15 min / 8 captures. Gauntlet + machinegun at spawn. |
| **Insta CTF (`ictf`)**| Railgun + gauntlet only, one hit kills, rail jump. No items of any kind except the flags. No fall or self damage. 15 min / 5 captures. |
| **ReQoning CTF (`rctf`)**| Team Arena CTF. Team size has no limit by default (`g_maxTeamPlayers`). Items on, including the map's Team Arena weapons and runes. 15 min / 8 captures. Gauntlet + machinegun at spawn. |
| **Tourney Arena (`ta`)**| Round-based 1v1 in duels of 10 rounds (180 seconds per round). 200 health / 100 armor, gauntlet through plasmagun plus the chaingun (no BFG), rocket launcher in hand, no items. No fall or self damage. Winner stays; the loser goes to the back of the line. |
| **Clan Arena (`ca`)**| Round-based team mode, 10 rounds (180 seconds per round). 200 health / 100 armor, gauntlet through plasmagun plus the chaingun (no BFG), rocket launcher in hand, no items. No fall or self damage. |
| **ReQoning Arena (`rwa`)**| Round-based team mode, 10 rounds (180 seconds per round), at most 3 players per team. 200 health / 200 armor, gauntlet through plasmagun plus the chaingun (no BFG), rocket launcher in hand, no items. No fall or self damage. |
| **Freeze Tag (`ft`)**| Round-based team mode, 10 rounds (180 seconds per round). Killed players freeze instead of dying; a teammate thaws them by standing close for 2 seconds, and a frozen player thaws by himself after 120 seconds. 15 min. 125 health, gauntlet + machinegun + shotgun at spawn, items on. |
| **Instagib Freeze Tag (`ift`)**| Freeze Tag with instagib: railgun + gauntlet, one hit freezes, rail jump. No items of any kind. No fall or self damage. Thaw takes 1 second. 15 min, 10 rounds (180 seconds per round). |
| **ReQoning Freeze (`rft`)**| Instagib Freeze Tag with the fast off-hand grapple (+button5). Thaw takes 1 second. 15 min, 10 rounds (180 seconds per round). |
| **Freeze Arena (`rfa`)**| Clan Arena with freezing: round-based team mode, 10 rounds (180 seconds per round). 200 health / 200 armor, gauntlet through plasmagun plus the chaingun (no BFG), rocket launcher in hand, no items. No fall or self damage. Thaw takes 2 seconds. |

Every mode uses ready-up before the match starts (`g_warmup`, `sv_warmupReadyPercentage`).

### Voting and map rotation

Players call votes with `/callvote` (`/cv`): `mode <name> [map]`, `map <mapname> [mode]`, `nextmap`, `map_restart`, `kick`, `clientkick`, `timelimit`, `fraglimit`, `capturelimit`, `roundlimit`, and `ruleset` (`vq3` or `ta`, warmup only, in `1v1`, `2v2`, `mt`, `ffa`, `tdm` and `ft`). `abort` (back to warmup, match only) can be voted only when the server adds it to `server_availableVotes`. `server_availableVotes` lets an admin limit which of those types players may call, and `g_allowVote 0` turns call votes off.

The next map comes from `server_rotation`: 0 picks a random allowed mode and a fitting map; 1 plays the `map|mode` lines of `mappool.txt` (`server_mapPoolFile`) in order. With `g_mapVote 1`, players vote on up to three maps at the end of each match. Dedicated servers read `baserwa/rwaserver.cfg` (the only dedicated config; admins edit it, and the server never overwrites an existing copy). Cvar details: [`docs/cvars/server.txt`](docs/cvars/server.txt) (also the map rotation and pool format) and [`docs/rwaserver.cfg.example.txt`](docs/rwaserver.cfg.example.txt).

## Queueing

Every gametype has a line to play: a player who cannot join because the game or team is full (for example when `g_maxPlayers` / `g_maxTeamPlayers` is reached) is put in line and joins when there is room. Humans go before bots, then by time waited. In Duel the winner stays and the loser goes to the back of the line. The scoreboard's spectator strip tags each spectator: `[n]` place in line, `[S]` only watching.

## What you need

RWA ships its own game data, including the clean-room Q3/Q3TA compatibility pack (`rwapak5-q3compat.pk3`).

## System requirements

From the 1.11 beta binaries and source. "Recommended" values are judgment, not coded limits.

| | |
|---|---|
| **OS** | 64-bit Linux or 64-bit Windows. No 32-bit Windows build and no macOS build. |
| **Linux** | x86_64. The client and dedicated binaries need glibc 2.34 or newer (for example Debian 12 or Ubuntu 22.04). The client needs the system SDL 2 library (`libSDL2-2.0.so.0`). Vulkan play needs a Vulkan loader (`libvulkan.so.1`). |
| **Windows** | x86_64, built with MinGW. SDL 2.0.10 and zlib are linked in (no `SDL264.dll` or `zlib1.dll` needed). The renderers are separate DLLs. The executables are marked for Windows 5.2 (XP x64 / Server 2003); in practice a 64-bit Windows with working GPU drivers. The Windows build has not been run as a game for this release. |
| **CPU** | x86_64 (SSE2 is part of the 64-bit ABI; no other SIMD requirement). |
| **Memory** | Client: 256 MiB hunk (`com_hunkMegs`), 32 MiB sound (`com_soundMegs`), 12 MiB zone. Recommended 1 GiB of RAM or more. Dedicated server: 128 MiB hunk, 12 MiB zone, no sound buffer. Recommended 512 MiB of RAM or more. |
| **Graphics** | OpenGL (default, `cl_renderer opengl`) starts on a core OpenGL 1.1 path; extensions such as vertex buffer objects (`r_vbo`, needs `GL_ARB_vertex_buffer_object` and `GL_ARB_multitexture`) are used when present. Vulkan (optional, `cl_renderer vulkan`) needs Vulkan 1.0 and `VK_KHR_swapchain`; if Vulkan cannot start, the client falls back to OpenGL. The dedicated server has no renderer. |
| **Disk** | RWA itself: about 385 MiB on Linux or 389 MiB on Windows (six paks, about 382 MiB / 401 MB, plus binaries). Quake III 1.32 `pak0`–`pak8`: about 482 MiB. Team Arena: about 336 MiB more. |
| **Network** | UDP 27960 by default (IPv4 and IPv6; `net_port` / `net_port6`). Open it inbound on a dedicated server. |
| **Controller** | SDL game controller (Xbox-style button names in the default binds). Off by default; turn it on with `in_joystick 1`. |

## Data / maps

RWA ships its own game folder (`baserwa`) and gamecode. It does **not** ship id Software pak files.

Layout — this is the only supported path:

```
~/RWA/
  baserwa/                  # this game (rwapak1-scripts, rwapak2-media, rwapak3-models, rwapak4-maps, rwapak5-q3compat, rwapak6-vm)
  maps/                     # auto-downloaded and user-added map pk3s
```

- Server maps download into `maps/`. User-added map pk3s go there too.
- Folder layout, search order, and why `maps/` is separate: [`docs/folders.md`](docs/folders.md).
- **No other mods.** OSP, CPMA, baseq3, missionpack, and anything else as `fs_game` will not load.

Quake III and Team Arena are sold separately. You provide those paks; they are not in this repo.

## Practice and single player

The main menu has Practice instead of Single Player: pick a mode (Free For All, Instagib FFA, Duel, 2v2 Duel, Tourney Arena, Team Deathmatch, Instagib TDM, Clan Arena, ReQoning Arena, Capture the Flag, ReQoning CTF, One Flag CTF, Instagib CTF, Freeze Tag, Insta Freeze Tag, ReQoning Freeze, Freeze Arena), a bot skill (1 to 5 or Random) and Fight to play it offline against bots on maps picked at random from the chosen mode's map pool (`mappool_<mode>.txt`). The Single Player menu entry is removed, and so is its leftover menu code. The stock arena ladder still runs with `spmap` (`g_gametype 2`): there is no ready-up, the match starts with a 5 second countdown once the arena bots have joined. A dedicated server runs `g_gametype 2` as Free For All.

## Status

1.12 beta. Open items are in `TODO.md`.

Menus are id `q3_ui` plus UI Enhanced 1.0 (no Mods or Team Arena button) in an original RWA steel/cyan theme. The in-game HUD is based on the stock Quake 3 HUD, with changes such as a flat 2D status bar, a team overlay, team markers and chat boxes. The Team Arena scripted UI (`gamecode/code/ui` and `assets/ui/*.menu`) is removed. There is no CD key check.

The client loads two renderer libraries: classic OpenGL (`reqwa_opengl_*`, the default) and Vulkan (`reqwa_vulkan_*`), picked in Setup → System. If Vulkan cannot start, the client falls back to OpenGL. The ioquake3 OpenGL2 renderer and the macOS build were removed in 0.3.3; RWA builds for Linux, and for 64-bit Windows (`x86_64`) via the Makefile's MinGW path. 32-bit Windows is not supported. The dedicated server `reqwa.ded` has no renderer.

Current version is **1.12 beta**. See `CHANGELOG.md` and the open items in [`TODO.md`](TODO.md).

RWA 1.12 beta clients and servers speak network protocol 75, the same as 1.11 beta, 1.03 beta, 1.01, 1.0.1 beta, 1.0.0 beta, 0.3.4a, 0.3.4 and 0.3.3b, so they connect to each other. Older RWA, Quake 3, ioquake3, and Quake3e builds will not connect.

Docs live in [`docs/`](docs/README.md): build instructions ([`BUILD.md`](docs/BUILD.md)), cvar references (`docs/cvars/`: client, server and engine), the command list ([`commands.txt`](docs/commands.txt)), the `sv_filter` file format (`filter.txt`), the Threewave level requirements PDF, and [`CREDITS.txt`](docs/CREDITS.txt). They are kept in this repository; an install contains no loose docs. Only the license and credit texts ship, inside `baserwa/rwapak1-scripts.pk3` (see [License](#license)).

## License

Engine and gamecode: GNU GPL v2, same as Quake III source and Quake3e. The GPL text is `COPYING.txt` at the repository root, identical to `engine/COPYING.txt`; id Software's extra notices (zlib, University of California libc replacements, ADPCM) are in `engine/id-readme.txt`.

`CREDITS.txt`, `COPYING.txt`, `id-readme.txt`, and the bundled library and font licenses (libogg, libvorbis, libjpeg, SDL, libcurl, Michroma, JetBrains Mono, stb) also ship inside `baserwa/rwapak1-scripts.pk3` under `docs/`.

Original RWA menu art is by OrbitaLS2D. Copyright Pew Pew Productions. It is the themed art in `assets/menu/` (buttons, frames, tabs, `medal_victory`, cursor, `unknownmap`, `rwa_loadback`, the connecting-screen shot `rwa_connectshot`) and `assets/ui/assets/rwa_menuback.jpg`. The menu prop font atlases (`assets/menu/art/font1_prop*.png`, `font2_prop.png`) are pre-rendered from the Michroma typeface (Vernon Adams, SIL Open Font License 1.1). The TrueType fonts `assets/fonts/michroma.ttf` (Michroma) and `assets/fonts/jetbrainsmono_extrabold.ttf` (JetBrains Mono ExtraBold), both SIL Open Font License 1.1, ship in `rwapak2-media.pk3` and are rasterized at runtime. The themed controls in `assets/menu/uie_art/` are part of that original art. Community maps keep whatever license their authors set — we do not claim them.

## Credits

Full list: [`docs/CREDITS.txt`](docs/CREDITS.txt) (also in `baserwa/rwapak1-scripts.pk3` as `docs/CREDITS.txt`).

- id Software — Quake III Arena / Team Arena *source*
- Eugene **ec-** — [Quake3e](https://github.com/ec-/Quake3e), based on [ioquake3](https://github.com/ioquake/ioq3). Vulkan renderer based on [Quake-III-Arena-Kenny-Edition](https://github.com/kennyalive/Quake-III-Arena-Kenny-Edition); classic OpenGL renderer based on idq3 / ioquake3 / cnq3 / openarena.
- **Kr3m** — [missionpackplus](https://github.com/Kr3m/missionpackplus) gamecode, and its assets ("Created and optimized by Kr3m"). missionpackplus was based on [foundation](https://github.com/RemyTek/foundation); special thanks there to Ensiform and wiz @q3retro.
- Menus (`gamecode/code/q3_ui`) derived from id Software's q3_ui and **UI Enhanced 1.0** — Ian Jefferies, HypoThermia, uie@planetquake.com. `assets/scripts/uie_icons.shader` is HypoThermia's, from the UIE 1.2 release. The unused UIE 1.2 `.tga` art was removed; `assets/menu/uie_art/` now holds RWA redraws of those controls. RWA is not UI Enhanced and is not endorsed by its author.
- **Rodent Control** and contributors — [Ratmod](https://github.com/rdntcntrl/ratoa_gamecode) (GPL v2): extra awards and medals, Unlagged additions, missiles through teleporters, `pmove_float`.
- [OpenArena](https://openarena.ws) (GPL v2): a layer of the hit beeps, plus textures, skyboxes, sprites, effects, map object and weapon models, sounds, shaders, maps, levelshots, music, the map list, and ten player models (Assassin, Beret, Grism, Liz, Major, Neko, Penguin, Sergei, Skelebot, Smarine). Includes OpenArena replacements for id Quake 3 paths while keeping RWA and Ratmod assets untouched. Details are in `docs/CREDITS.txt`.
- Hit and kill beeps: Pew Pew Productions; rimshot by Vein_Adams (Freesound, CC0).
- Voices (announcer, awards, powerups, runes): Pew Pew Productions. Flight loop: BennettFilmTeacher (Freesound, CC0).
- The Xonotic and Warfork replacement sound effects from 1.03, including the flag taken, captured and returned sounds (`sound/teamplay/flag*`), were changed back to the original OpenArena sounds.
- Q3/Q3TA compatibility pack (`rwapak5-q3compat.pk3`): clean-room textures, skyboxes, effects, sprites, mapobject skins, shaders, and MD3 models by Pew Pew Productions (GPL v2 or later / CC0), some built on texture bases from ambientCG (CC0), Poly Haven (CC0), Xonotic PhillipK (GPL v2 or later), and Warfork free textures (CC0). Sources and checks: [`q3compat-reference/`](q3compat-reference/README.md).
- Bundled libraries: libogg, libvorbis, libjpeg, plus the Windows static SDL 2.0.10 and libcurl 8.23.0 libraries (license texts in `engine/code/` or `docs/third-party/`, and in the pak under `docs/third-party/`).
- **Ted Vessenes** — BrainWorks (Quake III Arena bot AI mod): design inspiration for RWA's bot AI only. RWA's bots are a clean-room GPL v2 design; no BrainWorks code is used.
- Threewave — "ThreeWave level requirements" v1.2 (Casey, threewave 2001), kept in `docs/` for reference.
- Map authors who released pk3s for Q3 / QL

## Disclaimer

This project is not affiliated with, endorsed by, or sponsored by id Software, ZeniMax, Bethesda, Microsoft, or Quake Live.

Quake®, Quake III Arena, and Team Arena are trademarks of id Software LLC. Rocket Arena, OSP, and Threewave are the work of their original authors. RWA is an independent homage built from GPL source.

Quake® is a trademark of id Software LLC.
