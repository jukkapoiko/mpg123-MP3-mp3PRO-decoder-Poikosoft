#!/usr/bin/env bash
# Native mp3PRO is always included. Build with the standard Autotools setup.
set -euo pipefail
root=$(cd "$(dirname "$0")" && pwd)
mode=${1:-1}
[[ "$mode" == 1 ]] || { echo 'Native mp3PRO is always included; use: build-mp3pro-static.sh [1] [output-directory]' >&2; exit 2; }
out=$(mkdir -p "${2:-$root/build-mp3pro-1}"; cd "${2:-$root/build-mp3pro-1}" && pwd)
mkdir -p "$out/core"
cd "$out/core"
shared=--enable-shared
[[ ${MP3PRO_STATIC_ONLY:-0} == 1 ]] && shared=--disable-shared
CFLAGS="${CFLAGS:--O2} -fPIC" "$root/configure" --disable-components --enable-libmpg123 "$shared" --enable-static --with-cpu=generic
make -j"${JOBS:-6}" src/libmpg123/libmpg123.la
cp src/libmpg123/.libs/libmpg123.a "$out/libmpg123.a"
if [[ $shared == --enable-shared ]]; then
    cp -L src/libmpg123/.libs/libmpg123.so "$out/libmpg123.so"
fi
echo "Built native mp3PRO library in $out"
