# Game folders

This page describes the RWA install layout, what each folder is for, and the
order the engine searches them. It is written from the engine's filesystem
code (`engine/code/qcommon/files.c`, especially `FS_Startup` around line 5018,
and the `FS_*` id-asset helpers) so it can be copied into the GitHub wiki and,
later, into the in-game help system.

The short version is also in the root [`README.md`](../README.md) and
[`INSTALL.txt`](../INSTALL.txt). If this page and a cvar or code comment
disagree, the running engine wins — and this page should be corrected.

Items marked **planned** are not implemented yet.


## Install layout

The only supported layout is a single game folder. `make` installs it to
`~/RWA` on Linux (`PREFIX=~/RWA`). `play.sh` starts the client with both
`fs_basepath` and `fs_homepath` set to that folder. On Linux, the engine's
default home is also `~/RWA` (`$HOME/RWA` from `Sys_DefaultHomePath` in
`engine/code/unix/unix_shared.c`). On Windows, unless you set the cvars
yourself, home falls back to the install folder (the same place as
`fs_basepath`).

Do not flatten these names. They matter.

```
~/RWA/                          (or C:\RWA, or any PREFIX)
  reqwa.x64                     Linux client (Windows: reqwa.x64.exe)
  reqwa.ded.x64                 dedicated server
  reqwa_opengl_* / reqwa_vulkan_*
  play.sh                       Linux launcher (sets both paths to this folder)
  baserwa/                      this game's paks, rwaserver.cfg, and your config
  idassets/
    baseq3/                     YOUR Quake III Arena pak0.pk3 – pak8.pk3
    missionpack/                optional: YOUR Team Arena pak0.pk3 – pak3.pk3
  maps/                         auto-downloaded maps and user-added map pk3s
```

`fs_basepath` is the install tree (the folders above). `fs_homepath` is where
the engine writes config, the `rwakey` file, and incoming downloads. With
`play.sh` the two paths are the same directory, which is what the rest of
this page assumes. If you point them at different places, see
[When the two paths differ](#when-the-two-paths-differ).

An install has no loose README or other docs. The only texts that ship are
the license and credit files inside `rwapak1-scripts.pk3` (under `docs/`);
everything else stays in the source repository.


## baserwa/

This is the base game directory (`BASEGAME` is `"baserwa"` in
`engine/code/qcommon/q_shared.h`). It holds RWA's own pk3s and, on disk next
to them, the writable config.

The four paks that ship, in alphabetical order (later names win; see
[Search order](#search-order)):

| Pak | What it holds |
|---|---|
| `rwapak1-scripts.pk3` | `default.cfg` (factory settings; leave this name alone), `mappool.txt` (the default map pool), `scripts/` (shaders and, later, arenas), `botfiles/` when present, and the credit and license texts under `docs/` |
| `rwapak2-media.pk3` | `textures/`, `team_icon/`, `menu/`, `gfx/`, `icons/`, `ui/`, `sound/` |
| `rwapak3-models.pk3` | `models/` |
| `rwapak6-vm.pk3` | `vm/qagame.qvm`, `vm/cgame.qvm`, `vm/ui.qvm` (and `.jts` jump tables when the build ships them). This name sorts last on purpose so our QVMs always win. |

`rwapak4-maps.pk3` (official maps) and `rwapak5-ta.pk3` (our own or freely licensed Team Arena-style content; never id Team Arena files) are planned and are not built or installed yet. Their notes stay in the source repository (`docs/rwapak4-maps.txt`, `docs/rwapak5-ta.txt`).

Do not put a `rwaconfig.cfg` or `rwaserver.cfg` inside any pak. If one is
packed, the writable file on disk is never used (`files.c` still carries
that warning).

Id paks may also contain a `vm/` directory. Those copies stay on the search
path but are not used, because `rwapak6-vm.pk3` is found first. Do not copy
id `vm/` files into `baserwa/`.


## idassets/

This game does not ship id art. You must own Quake III Arena and copy its
1.32 point-release paks into `idassets/baseq3/`:

`pak0.pk3` … `pak8.pk3`

Team Arena is optional. If you own it, copy `pak0.pk3` … `pak3.pk3` into
`idassets/missionpack/`. The game still runs without that folder. TA maps
then work.

These directories are mounted by name in `FS_Startup`:

```
FS_AddGameDirectory( fs_basepath->string, "idassets/baseq3" );
FS_AddGameDirectory( fs_basepath->string, "idassets/missionpack" );
FS_AddGameDirectory( fs_basepath->string, "maps" );
```

Nothing under `idassets/` is ever autodownloaded or served.
`FS_NeverDownloadPak` treats any path under `idassets/`, plus stock
`baseq3/pak0`–`pak8` and `missionpack/pak0`–`pak3` names, as forbidden
(`FS_IsIdAssetsPath`, `FS_IsQ3IdPak`, `FS_IsTeamArenaPak`). The client
refuses them again before a download starts. Copy them from your own
install only.

Do not copy `q3config.cfg` from Quake 3 into `idassets/`. Paks only. RWA
writes `rwaconfig.cfg` (see [Config](#config-rwaconfigcfg)).


## maps/

Drop extra map pk3s here. A map pk3 is a zip that usually contains
`maps/<name>.bsp` (and often `maps/<name>.aas`, a levelshot, and a
`scripts/<name>.arena` file).

When a server references a pak that lives in its `maps/` folder, a client
that is allowed to autodownload saves it as `maps/<name>.pk3` under
`fs_homepath` (the local name on the download list is `maps/<name>.pk3`;
the write goes through `FS_SV_FOpenFileWrite`). With `play.sh`, that is the
same `maps/` folder you drop files into.

This is not the same as the `\dlmap` / `cl_mapAutoDownload` HTTP helper,
which writes into the current game directory or into `baserwa/` depending
on `cl_dlDirectory`. Server autodownload of `maps/` paks is the path this
folder is for.

Official maps, once added, will ship in `baserwa/rwapak4-maps.pk3` (not built yet), not in
this folder.


## Why maps/ exists

In stock Quake III, a client stores an autodownloaded pk3 in the current
game folder, next to that game's own paks. Pk3s in a folder are applied in
alphabetical order, and a later name wins. A download named something like
`zzz-something.pk3` could therefore override the game's files — including
`vm/*.qvm`.

RWA keeps extra and auto-downloaded maps in `maps/` and mounts that folder
*before* `baserwa/` (the comment in `FS_Startup` is "id assets + downloaded
maps first (low priority)"). A pk3 in `maps/` can add maps, textures, and
`.arena` tags. It cannot replace RWA's paks: `baserwa/` is searched later,
so `rwapak6-vm.pk3` still supplies the QVMs, `default.cfg` still comes from
`rwapak1-scripts.pk3`, and our art still wins clashes.

That is why user and downloaded maps belong in `maps/`, and why official
maps will ship in `rwapak4-maps.pk3` inside `baserwa/`.


## Search order

`FS_AddGameDirectory` prepends each folder it adds. `FS_Startup` therefore
adds folders from lowest priority to highest. After that,
`FS_ReorderSearchPaths` puts every pk3 ahead of loose files, but it does
not change the relative order of the paks themselves.

For a normal `play.sh` launch (no `fs_game` mod), first match wins, from
lowest priority to highest:

1. `idassets/baseq3/` — your Quake III paks
2. `idassets/missionpack/` — your Team Arena paks, if present
3. `maps/` — extra and auto-downloaded map pk3s
4. `baserwa/` — the four RWA paks (this folder wins clashes)

Inside a single folder, pk3 names are sorted alphabetically (case
insensitive, `FS_SortFileList` / `FS_PathCmp`) and then prepended, so a
**later name wins**. In `baserwa/`, `rwapak6-vm.pk3` is after
`rwapak1-scripts.pk3` and overrides it if both ever contained the same
path.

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
which is `baserwa` in the supported layout).

The client saves `baserwa/rwaconfig.cfg` (`Q3CONFIG_CFG` in
`engine/code/qcommon/qcommon.h`). `Com_WriteConfiguration` writes that file;
`FS_FOpenFileWrite` builds the path. `default.cfg` is exec'd first (it starts
with `unbindall` and the factory binds). If `rwaconfig.cfg` is missing
(a fresh install, or you deleted it), those factory binds are what you get.
If the file exists, it starts with `unbindall` and then your binds, and those
are not overwritten on the next launch.

The dedicated server does not save a config. Its only file is
`baserwa/rwaserver.cfg`, which admins edit as they like. If it is missing,
the server writes the shipped default once and runs it; it never overwrites
an existing file and never dumps archived cvars into it. Anything not set
in the file stays at its default. Commented version (source repository only):
`docs/rwaserver.cfg.example.txt`. It is never inside a pak; `make install`
copies `assets/rwaserver.cfg` there unless one already exists. Leftover
dedicated config files from earlier versions are not exec'd.

On startup the engine execs, in order (`Com_ExecuteCfg` in
`engine/code/qcommon/common.c`):

1. `default.cfg` — the factory file from `rwapak1-scripts.pk3`
2. `rwaconfig.cfg` (client) or `rwaserver.cfg` (dedicated), if present
   (the dedicated server writes the default first when the file is missing)
3. `autoexec.cfg` — optional, if you place one where the filesystem can see it
   (usually loose in `baserwa/`)

`+set safe` (safe mode) skips all but the first. The factory file is not a
replacement for your saved client config; do not pack a `rwaconfig.cfg`.

The client also writes a random `rwakey` file in the home folder itself
(not inside `baserwa/`) on first launch; it is hashed into `cl_guid`.


## Map pool (`mappool.txt`)

One pool file, Quake Live style: one `map|mode` line per map (for example
`q3dm6|ffa`, `q3ctf1|ctf`); `#` or `//` starts a comment. `server_mapPoolFile`
names it (default `mappool.txt`). The default ships at the root of
`rwapak1-scripts.pk3` (source `assets/mappool.txt`, baseq3 maps only); a
loose `baserwa/mappool.txt` overrides it. A map in `maps/` can be listed the
same way as a stock id map or an official map in `rwapak4-maps.pk3`. Lines
whose mode is not allowed, or whose map is missing or does not fit the mode,
are skipped with a printed reason. `mappool_reload` re-reads and lists it.
Example pools for every mode: `docs/mappools/`.

`server_rotation 1` plays the lines in order (a map or mode vote is a one-map
detour); `server_rotation 0` picks a random allowed mode and fitting map. A
dedicated server started with no map loads a bootstrap map and lets that
rotation pick the first real map. At the end of a match (`g_mapVote 1`)
the ballot is the next pool map plus two random fitting maps that are not
in the pool (three random fitting maps without a pool; duel: only the
pool's 1v1 lines), never the map just completed. The vote is a q3_ui menu
of clickable levelshots (`ui_eom_mapvote.c`; reopen with `/mapvotemenu`).
See [`cvars/server.txt`](cvars/server.txt).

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
| [`BUILD.md`](BUILD.md) | How the four paks are built |
| [`cvars/server.txt`](cvars/server.txt) | Server cvars, `server_rotation` 0/1 and the map pool format |
| [`rwaserver.cfg.example.txt`](rwaserver.cfg.example.txt) | Every `rwaserver.cfg` cvar with comments and defaults |
| [`mappools/`](mappools/) | Example map pools, one per mode |
| [`CREDITS.txt`](CREDITS.txt) | Credits and licenses (also in `rwapak1-scripts.pk3` as `docs/CREDITS.txt`) |
