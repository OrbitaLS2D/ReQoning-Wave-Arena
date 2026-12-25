# Building ReQoning Wave Arena

All paths are relative to the repository root.

## What gets built

- `reqwa` client. It loads its renderer at runtime (DLOPEN) from one of two libraries:
  - `reqwa_opengl_*` (`.so` / `.dll`): classic OpenGL 1.1 renderer. **This is the default** (`cl_renderer opengl`).
  - `reqwa_vulkan_*`: Vulkan renderer, chosen in Setup → System. If Vulkan fails to start, the client falls back to OpenGL 1.1 and saves `cl_renderer opengl`.
- `reqwa.ded` dedicated server. Separate binary, no renderer.
- QVMs (`qagame.qvm`, `cgame.qvm`, `ui.qvm`) and six `rwapak*.pk3` files: `rwapak1-scripts`, `rwapak2-media`, `rwapak3-models`, `rwapak4-maps`, `rwapak5-q3compat`, and `rwapak6-vm`. Together they hold the assets, default map pool, credit and license texts, OpenArena maps, and QVMs. `rwapak6-vm.pk3` ships the three QVMs as version 2, with the switch jump targets inside each `.qvm` and no separate `.jts` files. License and credit texts are the only docs that ship; README, INSTALL, the cvar docs and the example config stay in the repository.

There is no macOS build. The ioquake3 OpenGL2 renderer was removed in 0.3.3.

## Linux (root Makefile)

Install the build dependencies (Ubuntu example):

* `sudo apt install make gcc libcurl4-openssl-dev mesa-common-dev`
* `sudo apt install libxxf86dga-dev libxrandr-dev libxxf86vm-dev libasound-dev`
* `sudo apt install libsdl2-dev`

The root `Makefile` notes that the project is built inside a `q3dev` distrobox. Any Linux box with the packages above should work.

From the repository root:

| Command | What it does |
|---|---|
| `make` | engine + QVMs + the six paks, then installs to `~/RWA` (`PREFIX=~/RWA`) |
| `make engine` | client, dedicated server, and both renderer libraries |
| `make gamecode` | QVMs only (`gamecode/build/linux-qvm`, builds its own `q3lcc` / `q3asm`) |
| `make pak` | the six shipping `build/rwapak*.pk3` from `assets/`, the built QVMs, and the credit/license texts |
| `make menus` | repack `rwapak6-vm.pk3` with the already-built QVMs (and `rwapak1-scripts.pk3` if `default.cfg` / scripts / `mappool.txt` / packed texts changed) and install the paks |
| `make install` | copy binaries, the six paks, and `play.sh` to `PREFIX`, and `assets/rwaserver.cfg` to `PREFIX/baserwa/rwaserver.cfg` unless one is already there (no loose docs are installed) |
| `make servercfg-header` | regenerate `engine/code/qcommon/rwa_servercfg.h` (the default `rwaserver.cfg` the dedicated server writes when it is missing) from `assets/rwaserver.cfg`; `make engine` does this when `assets/rwaserver.cfg` is newer, `make servercfg-check` only verifies it |

Engine binaries land in `engine/build/release-linux-x86_64/`:

    reqwa.x64
    reqwa.ded.x64
    reqwa_opengl_x86_64.so
    reqwa_vulkan_x86_64.so

Install somewhere else with `make PREFIX=/path/to/RWA`. See [`folders.md`](folders.md) (or `INSTALL.txt`) for the game folder layout.

## Windows / MinGW

All build dependencies (libraries, headers) are bundled in `engine/code`.

Cross-compile or build natively with the engine Makefile:

`make -C engine PLATFORM=mingw32 ARCH=x86_64`

Windows is 64-bit (`x86_64`) only; `PLATFORM=mingw32 ARCH=x86` stops with an error. Binaries land in `engine/build/release-mingw32-x86_64/` (`reqwa.x64.exe`, `reqwa.ded.x64.exe`, `reqwa_opengl_x86_64.dll`, `reqwa_vulkan_x86_64.dll`). The client links SDL 2.0.10 and zlib into the exe from the vendored static `engine/code/libsdl/windows/mingw/lib64/libSDL264.a` and the MinGW `libz.a`, so it does not need `SDL264.dll` or `zlib1.dll`. The renderer DLLs stay separate. The dedicated server does not use SDL, curl, or zlib.

A cross-compile on Linux needs a 64-bit MinGW-w64 toolchain and a MinGW zlib (`gcc-mingw-w64-x86-64`, `binutils-mingw-w64-x86-64`, `libz-mingw-w64-dev` on Debian/Ubuntu).

The root `Makefile` install step is Linux-only; copy these into the game folder by hand (layout in [`folders.md`](folders.md)). `assets/rwaserver.cfg` goes loose into `baserwa/`; if you skip it, the dedicated server writes the same default there on its first start (it never overwrites an existing file).

## Windows / MSYS2

Install the build dependencies from `MSYS2 MSYS`:

* `pacman -Syu`
* `pacman -S make mingw-w64-x86_64-gcc mingw-w64-x86_64-zlib`

Then, from `MSYS2 MINGW64`, run `make -C engine` and copy the binaries from `engine/build/release-mingw32-x86_64/` into the game folder by hand.

QVMs are platform-independent bytecode, so the six paks built on Linux (`make pak`) are the same ones Windows uses. `pack-pk3.py` writes those pk3s (deflate level 9) so the pack step does not need Info-ZIP.

There is no Visual Studio / MSVC project. The 64-bit MinGW cross-compile (`PLATFORM=mingw32 ARCH=x86_64`) was run on Linux for 1.03 beta. MSYS2 was not tested. The Windows exe was not run as a game.



## Vendored Windows libcurl

The Windows / MinGW client links a static libcurl from `engine/code/libcurl/windows/`. Linux does not use this copy: the Linux client loads the system libcurl at run time (`USE_CURL_DLOPEN=1`), so no libcurl binary is tracked for Linux.

| Path | What it is |
|---|---|
| `engine/code/libcurl/windows/mingw/lib64/libcurl.a` | 64-bit MinGW static library (current: curl 8.23.0) |
| `engine/code/libcurl/windows/include/curl/` | Public headers from the same curl release as the library |
| `engine/code/libcurl/conf8230.sh` | Configure/build script for 8.23.0. `conf840.sh` and `conf751.sh` are kept for history. |

These libraries come from the official curl source at [curl.se](https://curl.se/download.html), built as a static Windows library with Schannel (no OpenSSL or other external TLS). Protocols are HTTP and HTTPS only.

To rebuild (from a curl 8.23.0 source tree, with a MinGW-w64 cross toolchain and MinGW zlib):

    PREFIX64=/tmp/q3e-lib64 sh /path/to/engine/code/libcurl/conf8230.sh

Then copy `PREFIX64/lib/libcurl.a` to `engine/code/libcurl/windows/mingw/lib64/libcurl.a`, and `PREFIX64/include/curl/*` over `engine/code/libcurl/windows/include/curl/`. Refresh this Windows copy now and then for curl security fixes.

The engine Makefile already links `-lcrypt32 -lbcrypt -lsecur32 -ladvapi32` plus the MinGW `libz.a` (and `ws2_32` / `iphlpapi` from the common Windows `LDFLAGS`). There is no Visual Studio / MSVC libcurl copy. Windows builds use MinGW (`x86_64`) only.

## Makefile options

Options for the engine Makefile (`make -C engine ...`, or put them in `engine/Makefile.local`). RWA ships with `USE_RENDERER_DLOPEN=1` and `RENDERER_DEFAULT=opengl`.

`BUILD_CLIENT=1` - build the client executable, enabled by default

`BUILD_SERVER=1` - build the dedicated server executable, enabled by default

`USE_SDL=1` - use the SDL2 backend for video, audio, and input, enabled by default

`USE_VULKAN=1` - build the Vulkan renderer library, enabled by default

`USE_OPENGL=1` - build the OpenGL renderer library, enabled by default

`USE_RENDERER_DLOPEN=1` - build every enabled renderer as a separate library and load the one named by `\cl_renderer` at runtime. Enabled by default, and how RWA ships. The Makefile still has `0`, which links a single renderer into the client; RWA does not use it.

`RENDERER_DEFAULT=opengl` - default value of `\cl_renderer`; valid options are `opengl` and `vulkan`

`USE_SYSTEM_JPEG=0` - use the system JPEG library instead of the bundled one, disabled by default
