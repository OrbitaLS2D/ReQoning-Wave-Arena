# Game folders

Install layout, what each folder is for, and the order the engine searches
them. A short version is in [`README.md`](../README.md) and
[`INSTALL.txt`](../INSTALL.txt). If this page disagrees with the engine, the
engine is right.

## Install layout

The only supported layout is one game folder. `make` installs it to
`~/RWA` on Linux (`PREFIX=~/RWA`). `play.sh` starts the client with both
`fs_basepath` and `fs_homepath` set to that folder. On Linux, the engine's
default home is also `~/RWA`. On Windows, unless you set the cvars yourself,
home falls back to the install folder (the same place as `fs_basepath`).

Do not flatten these names.

```
~/RWA/                          (or C:\RWA, or any PREFIX)
  reqwa.x64                     Linux client (Windows: reqwa.x64.exe)
  reqwa.ded.x64                 dedicated server
  reqwa_opengl_* / reqwa_vulkan_*
  play.sh                       Linux launcher (sets both paths to this folder)
  baserwa/                      this game's paks, rwaserver.cfg, and your config
  maps/                         auto-downloaded maps and user-added map pk3s
```

`fs_basepath` is the install tree (the folders above). `fs_homepath` is where
the engine writes config, the `rwakey` file, and incoming downloads. With
`play.sh` the two paths are the same directory, which is what the rest of
this page assumes. If you point them at different places, see
[When the two paths differ](#when-the-two-paths-differ).

An install has no loose docs. Only the license and credit files ship, inside
`rwapak1-scripts.pk3` under `docs/`.


## baserwa/

The base game directory (`BASEGAME` is `"baserwa"`). It holds RWA's pk3s
and, next to them on disk, the writable config.

The six paks that ship, in alphabetical order (later names win; see
[Search order](#search-order)):

| Pak | What it holds |
|---|---|
| `rwapak1-scripts.pk3` | `default.cfg` (factory settings; leave this name alone), `mappool.txt` (the default map pool) and the per-mode `mappool_<mode>.txt` pools (used by Practice), `scripts/` (shaders, `arenas.txt`), `botfiles/` when present, and the credit and license texts under `docs/` |
| `rwapak2-media.pk3` | `textures/`, `team_icon/`, `menu/`, `gfx/`, `icons/`, `ui/`, `sound/`, `fonts/` (TrueType menu fonts), `env/`, `sprites/`, `music/`, `misc/` |
| `rwapak3-models.pk3` | `models/` |
| `rwapak4-maps.pk3` | `maps/` (OpenArena maps, `.bsp` and `.aas`) and `levelshots/` (map preview images) |
| `rwapak5-q3compat.pk3` | Clean-room Q3/Q3TA compatibility assets from `q3compat/`: `textures/`, `env/`, `gfx/`, `sprites/`, `models/mapobjects/` skins and MD3s, `scripts/q3compat_*.shader`, and `README-q3compat.txt`. See [`../q3compat-reference/`](../q3compat-reference/README.md) |
| `rwapak6-vm.pk3` | `vm/qagame.qvm`, `vm/cgame.qvm`, `vm/ui.qvm`, built as QVM version 2, which stores the switch jump targets inside each `.qvm`, so no separate `.jts` files are packed. This name sorts last on purpose so our QVMs always win. |

Do not put a `rwaconfig.cfg` or `rwaserver.cfg` inside any pak. If one is
packed, the writable file on disk is never used.

Id paks may also contain a `vm/` directory. Those copies stay on the search
path but are not used, because `rwapak6-vm.pk3` is found first. Do not copy
id `vm/` files into `baserwa/`.


## maps/

Drop extra map pk3s here. A map pk3 is a zip that usually contains
`maps/<name>.bsp` (and often `maps/<name>.aas`, a levelshot, and a
`scripts/<name>.arena` file).

When a server references a pak in its `maps/` folder, a client that may
autodownload saves it as `maps/<name>.pk3` under `fs_homepath`. With
`play.sh`, that is the same `maps/` folder you drop files into.

This is not the same as the `\dlmap` / `cl_mapAutoDownload` HTTP helper,
which writes into the current game directory or into `baserwa/` depending
on `cl_dlDirectory`. Server autodownload of `maps/` paks is the path this
folder is for.


## Why maps/ exists

In stock Quake III, a client stores an autodownloaded pk3 in the current
game folder, next to that game's own paks. Pk3s in a folder are applied in
alphabetical order, and a later name wins. A download named something like
`zzz-something.pk3` could therefore override the game's files — including
`vm/*.qvm`.

RWA keeps extra and auto-downloaded maps in `maps/` and mounts that folder
*before* `baserwa/`. A pk3 in `maps/` can add maps, textures, and
`.arena` tags. It cannot replace RWA's paks: `baserwa/` is searched later,
so `rwapak6-vm.pk3` still supplies the QVMs, `default.cfg` still comes from
`rwapak1-scripts.pk3`, and RWA art still wins clashes.


## Search order

The engine adds folders from lowest priority to highest, then puts every
pk3 ahead of loose files without changing the relative order of the paks.

For a normal `play.sh` launch (no `fs_game` mod), first match wins, from
lowest priority to highest:

1. `maps/` — extra and auto-downloaded map pk3s
2. `baserwa/` — the six RWA paks (this folder wins clashes)

Inside one folder, pk3 names are sorted alphabetically (case insensitive),
so a **later name wins**. In `baserwa/`, `rwapak6-vm.pk3` comes after
`rwapak1-scripts.pk3` and overrides it if both contain the same path.

A later folder's pk3 also beats an earlier folder's pk3, regardless of the
file's name. `maps/zzz-foo.pk3` still loses to `baserwa/rwapak1-scripts.pk3`
for `default.cfg`.

The console command `\path` prints the live search path (highest first).
`\which <file>` lists every pak that contains that file; the first line is
the one the game uses.

RWA does not load other mods as `fs_game`. OSP, CPMA, a raw `baseq3`, and
similar folders are not part of this layout.


## Config (`rwaconfig.cfg` / `rwaserver.cfg`)

Writes go under `fs_homepath` plus the current game directory (`fs_gamedir`,
`baserwa` in the supported layout).

The client saves `baserwa/rwaconfig.cfg`. `default.cfg` is exec'd first (it
starts with `unbindall` and the factory binds). If `rwaconfig.cfg` is missing
(a fresh install, or you deleted it), those factory binds are what you get.
If the file exists, it starts with `unbindall` and then your binds, which are
not overwritten on the next launch.

The dedicated server does not save a config. Its only file is
`baserwa/rwaserver.cfg`, which admins edit as they like. If it is missing,
the server writes the shipped default once and runs it; it never overwrites
an existing file and never dumps archived cvars into it. Anything not set
in the file stays at its default. Commented version (source repository only):
`docs/rwaserver.cfg.example.txt`. It is never inside a pak; `make install`
copies `assets/rwaserver.cfg` there unless one already exists. Leftover
dedicated config files from earlier versions are not exec'd.

On startup the engine execs, in order:

1. `default.cfg` — the factory file from `rwapak1-scripts.pk3`
2. `rwaconfig.cfg` (client) or `rwaserver.cfg` (dedicated), if present
   (the dedicated server writes the default first when the file is missing)
3. `autoexec.cfg` — optional, if you place one where the filesystem can see it
   (usually loose in `baserwa/`)

`+set safe` (safe mode) skips all but the first. Do not pack a `rwaconfig.cfg`.

The client also writes a random `rwakey` file in the home folder itself
(not inside `baserwa/`) on first launch; it is hashed into `cl_guid`.


## Map pool (`mappool.txt`)

One pool file, Quake Live style: one `map|mode` line per map (for example
`q3dm6|ffa`, `q3ctf1|ctf`); `#` or `//` starts a comment. `server_mapPoolFile`
names it (default `mappool.txt`). The default ships at the root of
`rwapak1-scripts.pk3` (source `assets/mappool.txt`, the stock maps of
`rwapak4-maps.pk3`); a
loose `baserwa/mappool.txt` overrides it. A map in `maps/` can be listed the
same way as a stock id map. Lines
whose mode is not allowed, or whose map is missing or does not fit the mode,
are skipped with a printed reason. `mappool_reload` re-reads and lists it.
Example pools: `docs/mappools/`.

`server_rotation 1` plays the lines in order (a map or mode vote is a one-map
detour); `server_rotation 0` picks a random allowed mode and fitting map. A
dedicated server started with no map loads a bootstrap map, and the rotation
picks the first real map. At the end of a match (`g_mapVote 1`) the ballot is
up to three maps from the pool lines, in every mode, never the map just
completed unless the pool holds nothing else. With no usable pool line there
is no vote. The vote is a q3_ui menu of clickable levelshots (reopen with
`/mapvotemenu`). See [`cvars/server.txt`](cvars/server.txt).

The per-mode `<mode>pool.txt` files, `sv_mapPoolDir` and the old
`server_rotation` script file format are gone (see `server_rotation` in [`cvars/server.txt`](cvars/server.txt)).


## When the two paths differ

`maps/` is added only from `fs_basepath`, not from `fs_homepath`. Config
and downloads are written under `fs_homepath`. If those cvars are different
directories, a file dropped or downloaded into `homepath/maps/` is not
mounted; only `basepath/maps/` is. `play.sh` and the Windows "run from the
install folder" layout avoid that by using one folder for both. Prefer
that.


## Related pages

| Page | What it is |
|---|---|
| [`BUILD.md`](BUILD.md) | How the six paks are built |
| [`cvars/server.txt`](cvars/server.txt) | Server cvars, `server_rotation` 0/1 and the map pool format |
| [`rwaserver.cfg.example.txt`](rwaserver.cfg.example.txt) | Every `rwaserver.cfg` cvar with comments and defaults |
| [`mappools/`](mappools/) | Example map pools for every playable mode except infected |
| [`CREDITS.txt`](CREDITS.txt) | Credits and licenses (also in `rwapak1-scripts.pk3` as `docs/CREDITS.txt`) |
