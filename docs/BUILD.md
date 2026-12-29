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
| `make gamecode` | Build QVMs in `gamecode/build/linux-qvm/vm` using the bundled Linux `q3lcc`, `q3cpp`, `q3rcc` and `q3asm` tools |
| `make pak` | Build the six `build/rwapak*.pk3` files from `assets/`, `q3compat/`, built QVMs, credits and licenses |
| `make menus` | Repack `rwapak6-vm.pk3` with existing QVMs, repack `rwapak1-scripts.pk3` if its sources changed, and install the paks |
| `make compat` | Build `build/rwapak5-q3compat.pk3` from `q3compat/` and copy it to `PREFIX/baserwa/` |
| `make ded` | Build only `reqwa.ded.x64`, the QVMs and the six paks, then install `reqwa.ded.x64`, the paks, and `rwaserver.cfg` and `runserver.sh` (each only if missing) to `PREFIX`. Does not build the client or renderers, and does not need the client development libraries (libcurl, SDL2, X11, Mesa) |
| `make install` | Copy binaries, six paks and `play.sh` to `PREFIX`; copy `assets/rwaserver.cfg` to `PREFIX/baserwa/rwaserver.cfg` and the top-level `runserver.sh` to `PREFIX/runserver.sh`, each only if absent |
| `make install-runserver` | Copy the top-level `runserver.sh` to `PREFIX/runserver.sh` with mode 755, only if absent |
| `make servercfg-header` | Generate `engine/code/qcommon/rwa_servercfg.h` from `assets/rwaserver.cfg`; `make engine` updates it when needed, `make servercfg-check` verifies it |

Engine binaries in `engine/build/release-linux-x86_64/`:

    reqwa.x64
    reqwa.ded.x64
    reqwa_opengl_x86_64.so
    reqwa_vulkan_x86_64.so

Install elsewhere with `make PREFIX=/path/to/RWA`.

Release archives will include `runserver.sh` starting with the next release after 1.14 beta. See [INSTALL.txt](../INSTALL.txt) for the dedicated server launcher.

## Windows / MinGW

Windows dependencies are bundled in `engine/code`. Cross-compile on Linux with `gcc-mingw-w64-x86-64`, `binutils-mingw-w64-x86-64` and `libz-mingw-w64-dev` (Debian/Ubuntu), or build natively:

    make -C engine PLATFORM=mingw32 ARCH=x86_64

Output: `engine/build/release-mingw32-x86_64/` (`reqwa.x64.exe`, `reqwa.ded.x64.exe`, `reqwa_opengl_x86_64.dll`, `reqwa_vulkan_x86_64.dll`). Only 64-bit Windows is supported.

SDL 2.0.10, zlib and libcurl are linked into the Windows client; the renderers are separate DLLs. The dedicated server does not use SDL, curl or zlib. Linux loads the system libcurl at runtime (`USE_CURL_DLOPEN=1`).

Then run `make pak` on Linux to build the six paks. The root `Makefile` installs on Linux only. Copy Windows binaries and the six paks into the game folder by hand, following [`folders.md`](folders.md). The paks built on Linux also work on Windows. `assets/rwaserver.cfg` goes loose into `baserwa/`; if absent, the dedicated server writes it on first start.

## Windows / MSYS2

On a Windows computer, build the engine with MSYS2 and build the QVMs and paks with [Windows Subsystem for Linux (WSL)](https://learn.microsoft.com/en-us/windows/wsl/install). The QVM compilers in `gamecode/build/linux-qvm/tools/` (`q3lcc`, `q3cpp`, `q3rcc` and `q3asm`) are prebuilt 64-bit Linux binaries that need glibc 2.34 or newer. Their source is not included, and `make gamecode` uses them as they are. They do not run in MSYS2 MSYS or MSYS2 MINGW64.

### 1. Build the engine in MSYS2

From `MSYS2 MSYS`:

    pacman -Syu
    pacman -S git make mingw-w64-x86_64-gcc mingw-w64-x86_64-zlib

If the update asks you to close and reopen the terminal, do so before installing the other packages.

Then from `MSYS2 MINGW64`:

```sh
cd ~
git clone https://github.com/OrbitaLS2D/ReQoning-Wave-Arena.git
cd ReQoning-Wave-Arena
make -C engine -j$(nproc)
```

The engine binaries are written to `engine/build/release-mingw32-x86_64/`: `reqwa.x64.exe`, `reqwa.ded.x64.exe`, `reqwa_opengl_x86_64.dll` and `reqwa_vulkan_x86_64.dll`. There is no Visual Studio / MSVC project.

### 2. Build the QVMs and paks in WSL

Install WSL from an administrator PowerShell window if it is not installed yet, then restart Windows if prompted:

```powershell
wsl --install -d Ubuntu
```

Open Ubuntu and clone a separate copy of the same revision into your Linux home directory:

```sh
sudo apt update
sudo apt install git make python3
cd ~
git clone https://github.com/OrbitaLS2D/ReQoning-Wave-Arena.git
cd ReQoning-Wave-Arena
make gamecode
make pak
```

Use the Linux home directory, not a Windows drive under `/mnt/c`. Windows filesystems are normally case-insensitive, and `q3compat/models/mapobjects/` contains folders whose names differ only by capitalization. If you changed the source in the MSYS2 checkout, apply the same changes to the WSL checkout before building the paks.

- `make gamecode` writes `qagame.qvm`, `cgame.qvm` and `ui.qvm` to `gamecode/build/linux-qvm/vm/`. The directory is named `linux-qvm`, but the QVMs work on both Linux and Windows.
- `make pak` runs `make gamecode` first, so it can also be run by itself. It writes the six `rwapak1-scripts.pk3`, `rwapak2-media.pk3`, `rwapak3-models.pk3`, `rwapak4-maps.pk3`, `rwapak5-q3compat.pk3` and `rwapak6-vm.pk3` files to `build/`. `rwapak6-vm.pk3` contains the three QVMs.
- `pack-pk3.py` uses only the Python standard library. No separate `zip` program is needed. The other commands are standard shell utilities (`sh`, `coreutils` and `findutils`).

### 3. Copy the files into the Windows game folder

The root `Makefile` installs on Linux only. Do not run plain `make`, `make install`, `make ded`, `make menus` or `make compat` for this Windows build: those targets install files or build the Linux engine. `PREFIX` does not change this.

In MSYS2 MINGW64, from the MSYS2 checkout:

```sh
mkdir -p /c/RWA/baserwa
cp engine/build/release-mingw32-x86_64/reqwa.x64.exe \
   engine/build/release-mingw32-x86_64/reqwa.ded.x64.exe \
   engine/build/release-mingw32-x86_64/reqwa_opengl_x86_64.dll \
   engine/build/release-mingw32-x86_64/reqwa_vulkan_x86_64.dll \
   /c/RWA/
```

In WSL Ubuntu, from the WSL checkout:

```sh
mkdir -p /mnt/c/RWA/baserwa
cp build/rwapak1-scripts.pk3 build/rwapak2-media.pk3 build/rwapak3-models.pk3 \
   build/rwapak4-maps.pk3 build/rwapak5-q3compat.pk3 build/rwapak6-vm.pk3 \
   /mnt/c/RWA/baserwa/
if [ ! -f /mnt/c/RWA/baserwa/rwaserver.cfg ]; then
  cp assets/rwaserver.cfg /mnt/c/RWA/baserwa/rwaserver.cfg
fi
```

The server config is a loose file in `baserwa/`; keep an existing copy if you have edited it. The QVMs do not need to be copied separately. Start the game with `C:\RWA\reqwa.x64.exe`.

Alternatively, build everything in the single WSL checkout: install the MinGW packages listed under [Windows / MinGW](#windows--mingw), run `make -C engine PLATFORM=mingw32 ARCH=x86_64` and `make pak`, then copy the binaries and paks from that checkout to the Windows game folder.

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
