# docs/

| Path | What it is |
|---|---|
| [`BUILD.md`](BUILD.md) | How to build RWA (Linux, and 64-bit Windows via MinGW / MSYS2) from the repository root |
| [`CREDITS.txt`](CREDITS.txt) | Full credits and license pointers |
| [`third-party/`](third-party/) | Official license texts for the bundled Windows SDL 2.0.10 and libcurl 8.23.0 libraries (also packed under `docs/third-party/` in `rwapak1-scripts.pk3`) |
| [`commands.txt`](commands.txt) | Every console command a player or admin can use (engine, cgame, ui, game), grouped by use |
| [`cvars/client.txt`](cvars/client.txt) | Client cvars and commands (carried over from the gamecode docs) |
| [`cvars/server.txt`](cvars/server.txt) | Server cvars and commands, map rotation and the map pool format (carried over from the gamecode docs). The mode table lists planned modes; the code changes for them are pending |
| [`mappools/`](mappools/) | Example `mappool.txt` pools for every playable mode |
| [`rwaserver.cfg.example.txt`](rwaserver.cfg.example.txt) | Every `rwaserver.cfg` cvar with comments and defaults |
| [`rwapak4-maps.txt`](rwapak4-maps.txt), [`rwapak5-ta.txt`](rwapak5-ta.txt) | Notes on the planned `rwapak4-maps` and `rwapak5-ta` paks (not built or installed yet) |
| [`filter.txt`](filter.txt) | Format of the `sv_filter` userinfo filter file |
| [`folders.md`](folders.md) | Install folder layout, search order, maps/, and config |
| [`Threewave-Level-Requirements.pdf`](Threewave-Level-Requirements.pdf) | ThreeWave level requirements v1.2 (Casey, 2001), kept for reference |

`CREDITS.txt`, the GPL (`COPYING.txt` at the repository root, identical to `engine/COPYING.txt`; packed from `engine/COPYING.txt`), `engine/id-readme.txt`, and the bundled library licenses (libogg, libvorbis, libjpeg, SDL 2.0.10, libcurl 8.23.0) are also packed into `baserwa/rwapak1-scripts.pk3` under `docs/` by `make pak`. Those license and credit texts are the only docs that ship. `docs/third-party/` holds the SDL and libcurl license texts in the source tree; the ogg, vorbis, and jpeg texts are copied from `engine/code/` at pack time. Everything else here (including the planned pak notes, the cvar docs, the example config and pools) is repository documentation: it is not in any pak, and `make install` copies no loose docs.
