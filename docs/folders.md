# Game folders

Player guide: [Getting Started](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki/Getting-Started)

## Install layout

One game folder. `make` installs to `~/RWA` on Linux (`PREFIX=~/RWA`). `play.sh` and `runserver.sh` set both `fs_basepath` and `fs_homepath` to their own folder. Default home: `~/RWA` on Linux; the install folder on Windows. Do not flatten these folders.

```
~/RWA/                          (or C:\RWA, or any PREFIX)
  reqwa.x64                     Linux client (Windows: reqwa.x64.exe)
  reqwa.ded.x64                 dedicated server (Windows: reqwa.ded.x64.exe)
  reqwa_opengl_* / reqwa_vulkan_*
  play.sh                       Linux launcher
  runserver.sh                  Linux dedicated server launcher (included in the Linux release archive)
  baserwa/                      game paks and config
  maps/                         added and auto-downloaded map pk3s
```

`fs_basepath` is the install folder. `fs_homepath` receives config, downloads, and the `rwakey` / `rwakey.bak` Ed25519 player identity key files (stored in the homepath root, outside `baserwa/`).

## baserwa/

Base game directory (`BASEGAME`).

| Pak | Contents |
|---|---|
| `rwapak1-scripts.pk3` | `default.cfg`, `mappool.txt`, per-mode `mappool_<mode>.txt` pools, `scripts/`, `botfiles/` when present, credits and licenses under `docs/` |
| `rwapak2-media.pk3` | Textures, menus, graphics, icons, UI, sounds, music, fonts and effects |
| `rwapak3-models.pk3` | `models/` |
| `rwapak4-maps.pk3` | Maps (`.bsp`, `.aas`) and `levelshots/` |
| `rwapak5-q3compat.pk3` | Clean-room Q3/Q3TA compatibility assets from `q3compat/`; see [`q3compat-reference/`](../q3compat-reference/README.md) |
| `rwapak6-vm.pk3` | `vm/qagame.qvm`, `vm/cgame.qvm`, `vm/ui.qvm` (QVM version 2, no separate `.jts` files) |

Game images in `assets/` and `q3compat/` are PNG, stored under the same base names and capitalization as the TGA or JPG files they replace. Shaders, skins, models, and the bitmap font config (`gfx/2d/bigchars.cfg`) name the `.png` files. When a shader, model, or map asks for an image and the file with the named extension is missing, or the image name has no extension, the engine looks for the same base name in this order: PNG, TGA, JPG, JPEG, PCX, BMP. TGA and JPG are still read, so third-party maps and mods that ship those formats keep working. The player model menus list `icon_*` images as PNG, TGA, or JPG, and in-game player icons look for PNG before TGA. `screenshot levelshot` saves `levelshots/<map>.png`, and the server browser, map select, and custom map screens ask for `levelshots/<map>.png`. Standalone JPG images that have not been converted yet stay JPG until the later JPG decision.

Do not pack `rwaconfig.cfg` or `rwaserver.cfg` into a pak; a packed copy prevents use of the writable file on disk.

## maps/

Added and server-downloaded map pk3s, usually containing `maps/<name>.bsp`. Server downloads are saved under `fs_homepath/maps/`. The separate `\dlmap` / `cl_mapAutoDownload` HTTP helper saves to the current game directory or `baserwa/`, depending on `cl_dlDirectory`.

## Search order

Lowest priority to highest:

1. `maps/` — extra and auto-downloaded maps
2. `baserwa/` — RWA game files

Within a folder, pk3s are sorted alphabetically, ignoring case; later names win. A later folder's pk3 beats an earlier folder's pk3. Pk3s take priority over loose files. Keeping maps separate prevents downloaded maps from overriding RWA's game modules, defaults or art.

`\path` prints the search path, highest priority first. `\which <file>` lists every pak containing a file, with the one used first.

RWA loads only its own game data. Other mods cannot be loaded with `fs_game`, and original Quake III and Team Arena paks and folders are ignored.

## Config

Startup order:

1. `default.cfg` — factory settings and binds from `rwapak1-scripts.pk3`
2. `rwaconfig.cfg` (client) or `rwaserver.cfg` (dedicated server), if present
3. `autoexec.cfg` — optional, usually loose in `baserwa/`

After these files, the engine applies `+set` options from the command line, including those passed by `runserver.sh`, so those options override the config files.

`+safe` runs only `default.cfg`. Config is written under `fs_homepath/baserwa/`.

The client saves its settings and binds to `rwaconfig.cfg`. Without that file, the factory binds apply.

The dedicated server never saves or overwrites an existing `rwaserver.cfg`. If missing, it writes the shipped default once. Unset values use their defaults. Annotated reference: [`rwaserver.cfg.example.txt`](rwaserver.cfg.example.txt). Config files from earlier server versions are not run.

## Map pool

`mappool.txt` contains one `map|mode` line per map:

```
oa_dm1|ffa
ctf_compromise|ctf
```

- `#` or `//` starts a comment.
- `server_mapPoolFile` names the file (default `mappool.txt`). A loose `baserwa/mappool.txt` overrides the default in `rwapak1-scripts.pk3`.
- Lines with a disallowed mode, or a missing or unsuitable map, are skipped with a reason. `mappool_reload` re-reads and lists the pool.
- `server_rotation 1` plays the lines in order; a map or mode vote changes only the next map. `server_rotation 0` picks a random allowed mode and fitting map.
- A dedicated server started without a map loads a bootstrap map, then the rotation picks the first map.
- `g_mapVote 1` offers up to three maps from the pool at the end of a match, excluding the map just played unless it is the only one. No usable pool line means no vote. `/mapvotemenu` opens the vote menu, which stays open until the vote ends.

Examples: [`mappools/`](mappools/). Details: [`cvars/server.txt`](cvars/server.txt).

## When the two paths differ

`maps/` is mounted only from `fs_basepath`, but config and downloads are written to `fs_homepath`. If the two differ, maps dropped or downloaded into `homepath/maps/` are not loaded. Use the same folder for both, as `play.sh` and a normal Windows launch do.

## Related pages

[`BUILD.md`](BUILD.md) · [`players.md`](players.md) · [`cvars/server.txt`](cvars/server.txt) · [`rwaserver.cfg.example.txt`](rwaserver.cfg.example.txt) · [`mappools/`](mappools/) · [`CREDITS.txt`](CREDITS.txt)
