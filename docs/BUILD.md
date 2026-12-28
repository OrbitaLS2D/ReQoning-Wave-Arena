# Building ReQoning Wave Arena

All paths are relative to the repository root. Builds are for 64-bit Linux and 64-bit Windows; there is no macOS build.

The build produces the `reqwa` client, the `reqwa.ded` dedicated server, the QVMs (`qagame.qvm`, `cgame.qvm`, `ui.qvm`) and six `rwapak*.pk3` files. See [`folders.md`](folders.md) for the pak contents. The client loads the OpenGL or Vulkan renderer at runtime; OpenGL is the default (`cl_renderer opengl`).

## Linux (root Makefile)

Install dependencies (Ubuntu example):

```sh
sudo apt install make gcc libcurl4-openssl-dev mesa-common-dev
sudo apt install libxxf86dga-dev libxrandr-dev libxxf86vm-dev libasound-dev
sudo apt install libsdl2-dev
```

| Command | What it does |
|---|---|
| `make` | Build engine, QVMs and six paks; install to `~/RWA` (`PREFIX=~/RWA`) |
| `make engine` | Build client, dedicated server and both renderers |
| `make gamecode` | Build QVMs in `gamecode/build/linux-qvm`, including `q3lcc` / `q3asm` |
| `make pak` | Build the six `build/rwapak*.pk3` files from `assets/`, `q3compat/`, built QVMs, credits and licenses |
| `make menus` | Repack `rwapak6-vm.pk3` with existing QVMs, repack `rwapak1-scripts.pk3` if its sources changed, and install the paks |
| `make compat` | Build `build/rwapak5-q3compat.pk3` from `q3compat/` and copy it to `PREFIX/baserwa/` |
| `make ded` | Build only `reqwa.ded.x64`, the QVMs and the six paks, then install `reqwa.ded.x64`, the paks, and `rwaserver.cfg` (if missing) to `PREFIX`. Does not build the client or renderers, and does not need the client development libraries (libcurl, SDL2, X11, Mesa) |
| `make install` | Copy binaries, six paks and `play.sh` to `PREFIX`; copy `assets/rwaserver.cfg` to `PREFIX/baserwa/rwaserver.cfg` if absent |
| `make servercfg-header` | Generate `engine/code/qcommon/rwa_servercfg.h` from `assets/rwaserver.cfg`; `make engine` updates it when needed, `make servercfg-check` verifies it |

Engine binaries in `engine/build/release-linux-x86_64/`:

    reqwa.x64
    reqwa.ded.x64
    reqwa_opengl_x86_64.so
    reqwa_vulkan_x86_64.so

Install elsewhere with `make PREFIX=/path/to/RWA`.

## Windows / MinGW

Windows dependencies are bundled in `engine/code`. Cross-compile on Linux with `gcc-mingw-w64-x86-64`, `binutils-mingw-w64-x86-64` and `libz-mingw-w64-dev` (Debian/Ubuntu), or build natively:

    make -C engine PLATFORM=mingw32 ARCH=x86_64

Output: `engine/build/release-mingw32-x86_64/` (`reqwa.x64.exe`, `reqwa.ded.x64.exe`, `reqwa_opengl_x86_64.dll`, `reqwa_vulkan_x86_64.dll`). Only 64-bit Windows is supported.

SDL 2.0.10, zlib and libcurl are linked into the Windows client; the renderers are separate DLLs. The dedicated server does not use SDL, curl or zlib. Linux loads the system libcurl at runtime (`USE_CURL_DLOPEN=1`).

The root `Makefile` installs on Linux only. Copy Windows binaries and the six paks into the game folder by hand, following [`folders.md`](folders.md). The paks built on Linux also work on Windows. `assets/rwaserver.cfg` goes loose into `baserwa/`; if absent, the dedicated server writes it on first start.

## Windows / MSYS2

From `MSYS2 MSYS`:

    pacman -Syu
    pacman -S make mingw-w64-x86_64-gcc mingw-w64-x86_64-zlib

Then from `MSYS2 MINGW64`, run `make -C engine` and copy the binaries from `engine/build/release-mingw32-x86_64/`. There is no Visual Studio / MSVC project.

## Vendored Windows libcurl

| Path | Contents |
|---|---|
| `engine/code/libcurl/windows/mingw/lib64/libcurl.a` | Static libcurl 8.23.0 for 64-bit MinGW |
| `engine/code/libcurl/windows/include/curl/` | Matching public headers |
| `engine/code/libcurl/conf8230.sh` | Build script; `conf840.sh` and `conf751.sh` are older versions |

Built from [curl.se](https://curl.se/download.html) with Schannel, for HTTP and HTTPS. To rebuild from a curl 8.23.0 source tree with MinGW-w64 and MinGW zlib:

    PREFIX64=/tmp/q3e-lib64 sh /path/to/engine/code/libcurl/conf8230.sh

Copy `PREFIX64/lib/libcurl.a` and `PREFIX64/include/curl/*` to the paths above.

## Makefile options

Set these with `make -C engine ...` or in `engine/Makefile.local`.

| Option | Default | What it does |
|---|---|---|
| `BUILD_CLIENT` | `1` | Build the client |
| `BUILD_SERVER` | `1` | Build the dedicated server |
| `USE_SDL` | `1` | Use SDL2 for video, audio and input |
| `USE_VULKAN` | `1` | Build the Vulkan renderer |
| `USE_OPENGL` | `1` | Build the OpenGL renderer |
| `USE_RENDERER_DLOPEN` | `1` | Build separate renderer libraries; `0` links a single renderer into the client (not used by RWA) |
| `RENDERER_DEFAULT` | `opengl` | Default `cl_renderer`: `opengl` or `vulkan` |
| `USE_SYSTEM_JPEG` | `0` | Use the system JPEG library instead of the bundled one |
