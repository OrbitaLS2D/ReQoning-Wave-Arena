# docs/

| Path | What it is |
|---|---|
| [`BUILD.md`](BUILD.md) | Build RWA on Linux, and 64-bit Windows via MinGW / MSYS2 |
| [`CREDITS.txt`](CREDITS.txt) | Full credits and license pointers |
| [`third-party/`](third-party/) | Official license texts for the bundled Windows SDL 2.0.10 and libcurl 8.23.0 libraries and for the Michroma and JetBrains Mono fonts (OFL) and stb (also packed under `docs/third-party/` in `rwapak1-scripts.pk3`) |
| [`commands.txt`](commands.txt) | Every console command a player or admin can use (engine, cgame, ui, game), grouped by use |
| [`cvars/client.txt`](cvars/client.txt) | Client cvars and commands |
| [`cvars/engine.txt`](cvars/engine.txt) | Engine cvars: video and window, renderers (OpenGL and Vulkan), sound, input, network, server engine, bots, file system |
| [`cvars/server.txt`](cvars/server.txt) | Server cvars and commands, the mode table, map rotation and the map pool format |
| [`mappools/`](mappools/) | Example `mappool.txt` pools for every playable mode except infected |
| [`rwaserver.cfg.example.txt`](rwaserver.cfg.example.txt) | Every `rwaserver.cfg` cvar with comments and defaults |
| [`filter.txt`](filter.txt) | Format of the `sv_filter` userinfo filter file |
| [`folders.md`](folders.md) | Install folder layout, search order, maps/, and config |
| [`Threewave-Level-Requirements.pdf`](Threewave-Level-Requirements.pdf) | ThreeWave level requirements v1.2 (Casey, 2001), kept for reference |

`make pak` packs `CREDITS.txt`, the GPL (`COPYING.txt` at the repository root, identical to `engine/COPYING.txt`; the pak copy comes from `engine/COPYING.txt`), `engine/id-readme.txt`, and the bundled library and font licenses (libogg, libvorbis, libjpeg, SDL 2.0.10, libcurl 8.23.0, Michroma, JetBrains Mono, stb) into `baserwa/rwapak1-scripts.pk3` under `docs/`. Those are the only docs in that pak. `rwapak5-q3compat.pk3` also contains `README-q3compat.txt`. In the source tree, `docs/third-party/` holds the SDL, libcurl, Michroma, JetBrains Mono and stb license texts; the ogg, vorbis and jpeg texts are copied from `engine/code/` at pack time. Everything else here, including the cvar docs, example config and pools, stays in the repository: it is not in any pak, and `make install` copies no loose docs.
