# ReQoning Wave Arena

An homage to **Quake III Arena**, **Team Arena**, **Rocket Arena**, **OSP**, and **Threewave**.

Arena FPS built on [Quake3e](https://github.com/ec-/Quake3e) with Team Arena–derived gamecode.

RWA takes the modes people actually play — item Duel and 2v2, Multitourney, FFA, TDM, Clan Arena, RA3-style Arena, Tourney Arena, Freeze Tag, instagib, CTF, and One Flag CTF — and runs them as one game on the classic map pool if you already own Quake III.

## Play style

This is not a campaign and not a hero shooter.

- Movement and aim decide the fight.
- **Gametype rules are fixed**, taken from the most popular Quake III and Quake Live setups. Same weapons, health, armor, and win conditions on every server. Admins do not get a rules kitchen.
- **Duel** is item control (the old tournament 1v1).
- **ReQoning Arena** is RA3-style 1v1 / 2v2 / 3v3 (starts 1v1, max 3).
- A **queueing system** on every gametype (planned, see [Queueing](#queueing)).
- Default server cap is **8 players** (`sv_maxclients`; the engine maximum is 64). Max team size (`g_maxTeamPlayers`) defaults to no limit. Admin can change both.
- **Fullbright / brightskins** are supported, including in team modes.
- **CTF:** the map specifies the loadout — HMG, nailgun, and chaingun only if the mapper placed them.
- Warmup uses the **same guns as the gametype and map**. No separate warmup arsenal.

If you have Quake III `pak0`–`pak8` (and optional Team Arena data), **any Quake III or converted Quake Live map that uses stock shader paths will load** — workshop maps, LvL World pk3s, the usual duel/CA pool. This game does not launch stock `baseq3` or Team Arena. Those folders are asset libraries only.

## Gametypes

Playable in 1.0.1 beta: `1v1`, `ffa`, `iffa`, `tdm`, `ctf`, `1fctf`, and `ictf` (the default `server_availableModes`). The other modes in this table (`2v2`, `mt`, `ca`, `rwa`, `ta`, `itdm`, `ft`, `ift`, `rft`) are planned and cannot be selected yet.

The mode table in the code is not changed yet (code changes pending): its `fa` row is to be renamed `rft`, its `ra3` row is to be renamed `rwa`, `itdm`, `ta` and `mt` are not in it yet, the `2v2` row still has placeholder values, and team damage is still in the code.

| Mode | How it plays |
|---|---|
| **Duel (`1v1`)**| Popular Q3 / QL duel. **1v1.** 10 min, 125/0, G+MG, items on. Queue; winner stays. |
| **2v2 Duel (`2v2`)**| Planned. CPMA-style 2v2: items on, 2 per team, 100/0, 15 min, 300 s overtime periods. Weapons respawn in 10 s, powerups in 120 s. No dropping weapons or ammo. |
| **Multitourney (`mt`)**| Planned. Several separate 1v1 duels at once on one server (Ratmod Multitournament). |
| **Free For All (`ffa`)**| Popular Q3 / QL FFA. No teams; player cap is the server cap (`sv_maxclients`, default 8) unless `g_maxPlayers` sets one. Items on. 50 frags / time. Map decides extra guns (HMG / nail / chaingun). |
| **Team Deathmatch (`tdm`)**| QL stock TDM. Teams; team size has no limit by default (`g_maxTeamPlayers`). Items on. 15 min / 150 frags. Spawn with gauntlet + MG. |
| **Insta TDM (`itdm`)**| TDM teams with instagib rail + instagib gauntlet, rail jump. No items of any kind. |
| **Capture The Flag (`ctf`)**| Popular Q3 / QL CTF. Team size has no limit by default (`g_maxTeamPlayers`). **The map specifies the loadout** (HMG / nail / chaingun only if placed). **Weapon respawn 5 seconds.** |
| **One Flag CTF (`1fctf`)**| QL stock One Flag CTF. One neutral flag. Team size has no limit by default (`g_maxTeamPlayers`). Items on. 15 min / 8 captures. Spawn with gauntlet + MG. |
| **Insta CTF (`ictf`)**| Instagib rail + instagib gauntlet, rail jump. No items of any kind except the flags. No fall or self damage. 15 min / 5 captures. |
| **Clan Arena (`ca`)**| Default QL CA. Full stack, no items, first to 10. Dead sit until the next round. |
| **Insta FFA (`iffa`)**| Instagib rail + instagib gauntlet, rail jump. Same player cap as FFA. No items of any kind. |
| **ReQoning Arena (`rwa`)**| RA3-style stacked arena. **Starts 1v1, max 3v3.** No items, no self-dmg. Die → spec. Queue; winner(s) stay. |
| **Tourney Arena (`ta`)**| Planned. Round-based 1v1, all weapons, CA health/armor; winner stays, loser specs, next in queue joins. |
| **Freeze Tag (`ft`)**| Popular QL / Q3 FT. **Minimum start 2v2.** First to 8 (pub) / 10 (classic). Thaw ~3s. |
| **Insta Freeze (`ift`)**| Insta FFA rules on teams: instagib rail + instagib gauntlet, rail jump. **Minimum start 2v2.** |
| **ReQoning Freeze (`rft`)** | Team freeze, ufreeze style: instagib rail + instagib gauntlet, rail jump, **very fast offhand grapple hook**. **Minimum start 2v2.** No items of any kind. |

### Voting and map rotation

Players call votes with `/callvote` (`/cv`): `mode <name> [map]`, `map <mapname> [mode]`, `nextmap`, `map_restart`, `kick`, `clientkick`, `timelimit`, `fraglimit`, and `capturelimit`. `server_availableVotes` lets an admin limit which of those types players may call, and `g_allowVote 0` turns call votes off.

The next map comes from `server_rotation`: 0 picks a random allowed mode and a fitting map; 1 plays the `map|mode` lines of `mappool.txt` (`server_mapPoolFile`) in order. With `g_mapVote 1`, players vote on up to three maps at the end of each match. Dedicated servers read `baserwa/rwaserver.cfg` (the only dedicated config; admins edit it, and the server never overwrites an existing copy). Cvar details: [`docs/cvars/server.txt`](docs/cvars/server.txt) (also the map rotation and pool format) and [`docs/rwaserver.cfg.example.txt`](docs/rwaserver.cfg.example.txt).

## Queueing

Planned: every gametype uses the queue. Duel is 1v1. ReQoning Arena maxes at 3v3. Freeze modes need 2v2 to start. Tags: `[n]` in line, `[S]` watching, `[AFK]` skipped. Winner stays in Duel, ReQoning Arena, and Tourney Arena. In 1.0.1 beta only Duel has a waiting line (the stock tournament spectator queue); other modes keep extra players as spectators when `g_maxPlayers` / `g_maxTeamPlayers` is reached.

## What you need

RWA does not ship id Software pak files. Use your own retail, Steam, or other legitimate copy of Quake III Arena.

- **Required: Quake III Arena 1.32 point release.** Copy `pak0.pk3` through `pak8.pk3` into `idassets/baseq3/`. All nine are required and their checksums must match the 1.32 point release; if one is missing or wrong, the game exits. The Quake III demo pak is not supported. Steam keeps them under `steamapps/common/Quake 3 Arena/baseq3/`.
- **Optional: Team Arena.** If you own it, copy its paks (`pak0.pk3` to `pak3.pk3`, whichever you have) into `idassets/missionpack/` (Steam: `steamapps/common/Quake 3 Arena/missionpack/`). The game runs without them; Team Arena maps and assets that live only in those paks will not load until you add them.

## System requirements

From the 1.0.1 beta binaries and source. "Recommended" values are judgment, not coded limits.

| | |
|---|---|
| **OS** | 64-bit Linux or 64-bit Windows. No 32-bit Windows build and no macOS build. |
| **Linux** | x86_64. The client and dedicated binaries need glibc 2.34 or newer (for example Debian 12 or Ubuntu 22.04). The client needs the system SDL 2 library (`libSDL2-2.0.so.0`). Vulkan play needs a Vulkan loader (`libvulkan.so.1`). |
| **Windows** | x86_64, built with MinGW. SDL 2.0.10 and zlib are linked in (no `SDL264.dll` or `zlib1.dll` needed). The renderers are separate DLLs. The executables are marked for Windows 5.2 (XP x64 / Server 2003); in practice a 64-bit Windows with working GPU drivers. The Windows build has not been run as a game for this beta. |
| **CPU** | x86_64 (SSE2 is part of the 64-bit ABI; no other SIMD requirement). |
| **Memory** | Client: 256 MiB hunk (`com_hunkMegs`), 32 MiB sound (`com_soundMegs`), 12 MiB zone. Recommended 1 GiB of RAM or more. Dedicated server: 128 MiB hunk, 12 MiB zone, no sound buffer. Recommended 512 MiB of RAM or more. |
| **Graphics** | OpenGL (default, `cl_renderer opengl`) starts on a core OpenGL 1.1 path; extensions such as vertex buffer objects (`r_vbo`, needs `GL_ARB_vertex_buffer_object` and `GL_ARB_multitexture`) are used when present. Vulkan (optional, `cl_renderer vulkan`) needs Vulkan 1.0 and `VK_KHR_swapchain`; if Vulkan cannot start, the client falls back to OpenGL. The dedicated server has no renderer. |
| **Disk** | RWA itself: about 18 MiB on Linux or 22 MiB on Windows (four paks, about 14.3 MiB, plus binaries). Quake III 1.32 `pak0`–`pak8`: about 482 MiB. Team Arena: about 336 MiB more. |
| **Network** | UDP 27960 by default (IPv4 and IPv6; `net_port` / `net_port6`). Open it inbound on a dedicated server. |
| **Controller** | SDL game controller (Xbox-style button names in the default binds). Off by default; turn it on with `in_joystick 1`. |

## Data / maps

RWA ships its own game folder (`baserwa`) and gamecode. It does **not** ship id Software pak files.

Layout — this is the only supported path:

```
~/RWA/
  baserwa/                  # this game (rwapak1-scripts, rwapak2-media, rwapak3-models, rwapak6-vm)
  idassets/
    baseq3/                 # copy YOUR Quake III pak0.pk3 – pak8.pk3 here
    missionpack/            # copy YOUR Team Arena pak0.pk3 here
  maps/                     # auto-downloaded and user-added map pk3s
```

- Id assets go in `idassets/` only. Do not put them in `baserwa/` or a root `baseq3/`.
- Server maps download into `maps/`. User-added map pk3s go there too.
- `vm/` files inside `idassets` are overridden by `baserwa/rwapak6-vm.pk3`.
- Folder layout, search order, and why `maps/` is separate: [`docs/folders.md`](docs/folders.md).
- **No other mods.** OSP, CPMA, baseq3, missionpack, and anything else as `fs_game` will not load.

Quake III and Team Arena are sold separately. You provide those paks; they are not in this repo.

## Single player

Planned: an intro map teaches movement and a few rounds of shooting. After that, single player walks through **tiers of bots and gametypes** so you get a feel for each type before you go online. Skip the intro if you already know how to strafe.

In 1.0.1 beta the Single Player menu runs the stock Quake III arena ladder (`spmap`, `g_gametype 2`). There is no ready-up: the match starts with a 5 second countdown once the arena bots have joined. A dedicated server runs `g_gametype 2` as Free For All.

## Skill and balance

Planned: skill is recorded and logged, and a balance system is used when teams are filled. Not in 1.0.1 beta.

## Status

1.0.1 beta. Modes, queue, and our own maps are still filling in; see `TODO.md`.

Menus are id `q3_ui` plus UI Enhanced 1.0 (no Mods or Team Arena button) in an original RWA steel/cyan theme. The in-game HUD is the stock Quake 3 HUD. The Team Arena scripted UI (`gamecode/code/ui` and `assets/ui/*.menu`) is removed. There is no CD key check.

The client loads two renderer libraries: classic OpenGL (`reqwa_opengl_*`, the default) and Vulkan (`reqwa_vulkan_*`), picked in Setup → Graphics. If Vulkan cannot start, the client falls back to OpenGL. The ioquake3 OpenGL2 renderer and the macOS build were removed in 0.3.3; RWA builds for Linux, and for 64-bit Windows (`x86_64`) via the Makefile's MinGW path. 32-bit Windows is not supported. The dedicated server `reqwa.ded` has no renderer.

Current version is **1.0.1 beta**. See `CHANGELOG.md` and the open items in [`TODO.md`](TODO.md).

RWA 1.0.1 beta clients and servers speak network protocol 75, the same as 0.3.4a, 0.3.4 and 0.3.3b, so they connect to each other. Older RWA, Quake 3, ioquake3, and Quake3e builds will not connect.

Docs live in [`docs/`](docs/README.md): build instructions ([`BUILD.md`](docs/BUILD.md)), cvar references (`docs/cvars/`), the command list ([`commands.txt`](docs/commands.txt)), the `sv_filter` file format (`filter.txt`), the Threewave level requirements PDF, and [`CREDITS.txt`](docs/CREDITS.txt). They are kept in this repository; an install contains no loose docs. Only the license and credit texts ship, inside `baserwa/rwapak1-scripts.pk3` (see [License](#license)).

## License

Engine and gamecode: GNU GPL v2, same as Quake III source and Quake3e. The GPL text is `COPYING.txt` at the repository root, identical to `engine/COPYING.txt`; id Software's extra notices (zlib, University of California libc replacements, ADPCM) are in `engine/id-readme.txt`.

`CREDITS.txt`, `COPYING.txt`, `id-readme.txt`, and the bundled library licenses (libogg, libvorbis, libjpeg, SDL, libcurl) also ship inside `baserwa/rwapak1-scripts.pk3` under `docs/`.

Original RWA menu art is by OrbitaLS2D. Copyright Pew Pew Productions. It is the themed art in `assets/menu/` (buttons, frames, tabs, medals, cursor, `unknownmap`, `rwa_loadback`, the connecting-screen shot `rwa_connectshot`) and `assets/ui/assets/rwa_menuback.jpg`. The menu prop font atlases (`assets/menu/art/font1_prop*.png`, `font2_prop.png`) are pre-rendered from the Michroma typeface (Vernon Adams, SIL Open Font License 1.1); no font file is shipped. The themed controls in `assets/menu/uie_art/` are part of that original art. Other original assets will be listed here with their licenses when added. Community maps keep whatever license their authors set — we do not claim them.

## Credits

Full list: [`docs/CREDITS.txt`](docs/CREDITS.txt) (also in `baserwa/rwapak1-scripts.pk3` as `docs/CREDITS.txt`).

- id Software — Quake III Arena / Team Arena *source*
- Eugene **ec-** — [Quake3e](https://github.com/ec-/Quake3e), based on [ioquake3](https://github.com/ioquake/ioq3). Vulkan renderer based on [Quake-III-Arena-Kenny-Edition](https://github.com/kennyalive/Quake-III-Arena-Kenny-Edition); classic OpenGL renderer based on idq3 / ioquake3 / cnq3 / openarena.
- **Kr3m** — [missionpackplus](https://github.com/Kr3m/missionpackplus) gamecode, and its assets ("Created and optimized by Kr3m"). missionpackplus was based on [foundation](https://github.com/RemyTek/foundation); special thanks there to Ensiform and wiz @q3retro.
- Menus (`gamecode/code/q3_ui`) derived from id Software's q3_ui and **UI Enhanced 1.0** — Ian Jefferies, HypoThermia, uie@planetquake.com. `assets/scripts/uie_icons.shader` is HypoThermia's, from the UIE 1.2 release. The unused UIE 1.2 `.tga` art was removed; `assets/menu/uie_art/` now holds RWA redraws of those controls. RWA is not UI Enhanced and is not endorsed by its author.
- Bundled libraries: libogg, libvorbis, libjpeg, plus the Windows static SDL 2.0.10 and libcurl 8.23.0 libraries (license texts in `engine/code/` or `docs/third-party/`, and in the pak under `docs/third-party/`).
- Threewave — "ThreeWave level requirements" v1.2 (Casey, threewave 2001), kept in `docs/` for reference.
- Map authors who released pk3s for Q3 / QL

## Disclaimer

This project is not affiliated with, endorsed by, or sponsored by id Software, ZeniMax, Bethesda, Microsoft, or Quake Live.

Quake®, Quake III Arena, and Team Arena are trademarks of id Software LLC. Rocket Arena, OSP, and Threewave are the work of their original authors. RWA is an independent homage built from GPL source.

Quake® is a trademark of id Software LLC.
