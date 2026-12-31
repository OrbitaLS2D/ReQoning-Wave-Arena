# docs/

Player guide: [ReQoning Wave Arena wiki](https://github.com/OrbitaLS2D/ReQoning-Wave-Arena/wiki)

| Path | What it is |
|---|---|
| [`players.md`](players.md) | Player models, skins, and bots |
| [`voice-script.txt`](voice-script.txt) | Recorded announcer voice lines and recording script |
| [`BUILD.md`](BUILD.md) | Linux and 64-bit Windows builds |
| [`CREDITS.txt`](CREDITS.txt) | Credits and license pointers |
| [`third-party/`](third-party/) | Library and font licenses |
| [`commands.txt`](commands.txt) | Player and admin console commands |
| [`cvars/client.txt`](cvars/client.txt) | Client settings |
| [`cvars/engine.txt`](cvars/engine.txt) | Engine settings |
| [`cvars/server.txt`](cvars/server.txt) | Server settings, modes and map rotation |
| [`mappools/`](mappools/) | Example map pools for each playable mode |
| [`rwaserver.cfg.example.txt`](rwaserver.cfg.example.txt) | Annotated dedicated server settings |
| [`filter.txt`](filter.txt) | Userinfo filter syntax |
| [`folders.md`](folders.md) | Install folders, search order and config |
| [`Threewave-Level-Requirements.pdf`](Threewave-Level-Requirements.pdf) | ThreeWave level requirements v1.2 (Casey, 2001), for reference |

`make pak` packs the credits, GPL and bundled library and font licenses into `baserwa/rwapak1-scripts.pk3` under `docs/`. `rwapak5-q3compat.pk3` also contains `README-q3compat.txt`. Other docs stay in this repository; `make install` copies no loose docs.
