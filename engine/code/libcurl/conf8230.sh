#!/bin/sh

# RWA: rebuild the vendored MinGW static libcurl (HTTP/HTTPS, schannel,
# no external TLS deps). Same intent as conf840.sh for curl 8.23.0.
# Dropped flags that 8.23 no longer has: --disable-curldebug, --disable-smb,
# --disable-pthreads, --disable-ntlm-wb, --without-librtmp.
# --disable-ipfs is new in this series; --disable-ftp matches the HTTP/HTTPS-only intent (conf840 left ftp on).
# --without-libpsl/nghttp2/brotli/zstd avoid picking up Linux host libs
# when this is run as a MinGW cross-build.
# 32-bit uses --host=i686-w64-mingw32 (conf840 assumed a 32-bit default CC).
# Prefixes match conf840.sh; override with DESTDIR or by editing PREFIX*.

set -e

OPTIONS="--disable-shared --disable-debug --enable-optimize --enable-symbol-hiding --disable-ares --disable-rt --disable-ech --disable-largefile --disable-ldap --disable-ldaps --disable-rtsp --disable-proxy --disable-dict --disable-telnet --disable-tftp --disable-pop3 --disable-imap --disable-smtp --disable-gopher --disable-mqtt --disable-manual --disable-ntlm --disable-unix-sockets --disable-alt-svc --disable-cookies --disable-socketpair --disable-doh --disable-websockets --disable-file --disable-ipfs --disable-ftp --with-schannel --without-libidn2 --without-libpsl --without-nghttp2 --without-brotli --without-zstd"

PREFIX32=${PREFIX32:-/q3e-lib32}
PREFIX64=${PREFIX64:-/q3e-lib64}

if command -v i686-w64-mingw32-gcc >/dev/null 2>&1; then
	make distclean || true
	./configure --prefix="$PREFIX32" --host=i686-w64-mingw32 ${OPTIONS} --with-zlib=/usr/i686-w64-mingw32
	make -j"${JOBS:-$(nproc 2>/dev/null || echo 4)}" CFLAGS='-O2 -march=i586 -mtune=i686'
	make install
else
	echo "conf8230.sh: i686-w64-mingw32-gcc not found; skip 32-bit libcurl" >&2
fi

make distclean || true
./configure --prefix="$PREFIX64" --host=x86_64-w64-mingw32 ${OPTIONS} --with-zlib=/usr/x86_64-w64-mingw32
make -j"${JOBS:-$(nproc 2>/dev/null || echo 4)}"
make install
