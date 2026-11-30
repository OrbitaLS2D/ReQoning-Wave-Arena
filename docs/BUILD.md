# Building ReQoning Wave Arena

All paths are relative to the repository root.

## What gets built

- `reqwa` client. It loads its renderer at runtime (DLOPEN) from one of two libraries:
  - `reqwa_opengl_*` (`.so` / `.dll`): classic OpenGL 1.1 renderer. **This is the default** (`cl_renderer opengl`).
  - `reqwa_vulkan_*`: Vulkan renderer, chosen in Setup → Graphics. If Vulkan fails to start, the client falls back to OpenGL 1.1 and saves `cl_renderer opengl`.
- `reqwa.ded` dedicated server. Separate binary, no renderer.
- QVMs (`qagame.qvm`, `cgame.qvm`, `ui.qvm`) and `rwapak0.pk3` (assets, QVMs, and the credit/license texts under `docs/`).

There is no macOS build. The ioquake3 OpenGL2 renderer was removed in 0.3.3.

## Linux (root Makefile)

Install the build dependencies (Ubuntu example):

* `sudo apt install make gcc libcurl4-openssl-dev mesa-common-dev`
* `sudo apt install libxxf86dga-dev libxrandr-dev libxxf86vm-dev libasound-dev`
* `sudo apt install libsdl2-dev`

The root `Makefile` notes that the project is built inside a `q3dev` distrobox; any Linux box with the packages above should work the same way.

From the repository root:

| Command | What it does |
|---|---|
| `make` | engine + QVMs + `rwapak0.pk3`, then installs to `~/RWA` (`PREFIX=~/RWA`) |
| `make engine` | client, dedicated server, and both renderer libraries |
| `make gamecode` | QVMs only (`gamecode/build/linux-qvm`, builds its own `q3lcc` / `q3asm`) |
| `make pak` | `build/rwapak0.pk3` from `assets/`, the built QVMs, and the credit/license texts |
| `make menus` | repack `rwapak0.pk3` with the already-built QVMs and install it |
| `make install` | copy binaries, `rwapak0.pk3`, `play.sh`, `README.txt`, and `CREDITS.txt` to `PREFIX` |

Engine binaries land in `engine/build/release-linux-x86_64/`:

    reqwa.x64
    reqwa.ded.x64
    reqwa_opengl_x86_64.so
    reqwa_vulkan_x86_64.so

Install somewhere else with `make PREFIX=/path/to/RWA`. See `INSTALL.txt` for the game folder layout and the id paks you must supply.

## Windows / MinGW

All build dependencies (libraries, headers) are bundled in `engine/code`.

Cross-compile or build natively with the engine Makefile:

`make -C engine PLATFORM=mingw32 ARCH=x86_64` (or `ARCH=x86`)

Binaries land in `engine/build/release-mingw32-x86_64/` (`reqwa.x64.exe`, `reqwa.ded.x64.exe`, `reqwa_opengl_x86_64.dll`, `reqwa_vulkan_x86_64.dll`). The 64-bit client links SDL 2.0.10 and zlib into the exe from the vendored static `engine/code/libsdl/windows/mingw/lib64/libSDL264.a` and the MinGW `libz.a`, so it does not copy `SDL264.dll` or `zlib1.dll`. The renderer DLLs stay separate. The dedicated server does not use SDL, curl, or zlib.

A 64-bit cross-compile on Linux needs a MinGW-w64 toolchain and a MinGW zlib (`gcc-mingw-w64-x86-64`, `binutils-mingw-w64-x86-64`, `libz-mingw-w64-dev` on Debian/Ubuntu). The 32-bit `ARCH=x86` path still links `SDL2.dll` and copies it next to the exe.

The root `Makefile` install step is Linux-only; copy these into the game folder by hand (layout in `INSTALL.txt`).

## Windows / MSYS2

Install the build dependencies from `MSYS2 MSYS`:

* `pacman -Syu`
* `pacman -S make mingw-w64-x86_64-gcc mingw-w64-i686-gcc mingw-w64-x86_64-zlib mingw-w64-i686-zlib`

Then, from `MSYS2 MINGW64` (or `MINGW32` for 32-bit), run `make -C engine` and copy the binaries from `engine/build/release-<platform>-<arch>/` into the game folder by hand.

QVMs are platform-independent bytecode, so the `rwapak0.pk3` built on Linux (`make pak`) is the same one Windows uses.

There is no Visual Studio / MSVC project. The 64-bit MinGW cross-compile (`PLATFORM=mingw32 ARCH=x86_64`) was run on Linux for 0.3.4a. MSYS2 and the 32-bit path were not tested. The Windows exe was not run as a game.

## Makefile options

Options for the engine Makefile (`make -C engine ...`, or put them in `engine/Makefile.local`). RWA ships with `USE_RENDERER_DLOPEN=1` and `RENDERER_DEFAULT=opengl`.

`BUILD_CLIENT=1` - build the client executable, enabled by default

`BUILD_SERVER=1` - build the dedicated server executable, enabled by default

`USE_SDL=1` - use the SDL2 backend for video, audio, and input, enabled by default

`USE_VULKAN=1` - build the Vulkan renderer library, enabled by default

`USE_OPENGL=1` - build the OpenGL renderer library, enabled by default

`USE_RENDERER_DLOPEN=1` - build every enabled renderer as a separate library and load the one named by `\cl_renderer` at runtime. Enabled by default and how RWA ships. (The Makefile still has the `0` setting that links a single renderer into the client; RWA does not use it.)

`RENDERER_DEFAULT=opengl` - default value of `\cl_renderer`; valid options are `opengl` and `vulkan`

`USE_SYSTEM_JPEG=0` - use the system JPEG library instead of the bundled one, disabled by default
