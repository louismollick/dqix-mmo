#!/bin/bash
# Developer build of the browser engine from YOUR ROM, into
# apps/web/game-build/ (gitignored, and outside public/ so it never ends up in
# a deploy: it is the game's code). Players get the same, built in their browser.
#
#   scripts/setup-toolchain.sh             # once
#   scripts/build-engine-web.sh path/to/rom.nds
set -euo pipefail
ROM=$(cd "$(dirname "${1:?usage: scripts/build-engine-web.sh path/to/rom.nds}")" && pwd)/$(basename "$1")
ROOT=$(cd "$(dirname "$0")/.." && pwd)
T="$ROOT/.tools"
OUT="$ROOT/apps/web/game-build"
PY="$T/venv/bin/python"
export EMSDK_PYTHON="$PY" EMSDK_QUIET=1
# shellcheck disable=SC1091
source "$T/emsdk/emsdk_env.sh"

cd "$ROOT/engine"
CFG=config/usa
echo "== Extracting the game's code"
"$PY" tools/extract_rom.py "$ROM" build/extract
echo "== Recompiling it to C"
"$PY" recomp/build.py --extract build/extract --config $CFG/arm9 --out build/recomp \
  --hle hle.txt --interpret interpret.txt --patch patches.txt --tags tags.txt --wrap wrap.txt
"$PY" recomp/arm7.py --extract build/extract --out build/recomp7 --hle hle7.txt

echo "== Compiling to WebAssembly"
mkdir -p build/web
# PORTABLE: build.mk's macOS defines hide strcasecmp/select in Emscripten's libc.
# NET_LIBS/SYS_LIBS: no host libraries in the browser.
make -f build.mk -j"$(sysctl -n hw.ncpu 2>/dev/null || nproc)" CC=emcc FRONTEND=none TLS=0 \
  GEN=build/recomp GEN7=build/recomp7 OBJ=build/obj-web OUT=build/web/dqix.js \
  CFLAGS="-O1 -w" PORTABLE="-fsigned-char -ffp-contract=off" NET_LIBS= SYS_LIBS= \
  LDFLAGS="-O2 -sJSPI -sJSPI_EXPORTS=main,coro_jspi_entry -sMODULARIZE -sEXPORT_ES6 -sENVIRONMENT=web \
    -sALLOW_MEMORY_GROWTH -sSTACK_SIZE=4MB -sINVOKE_RUN=0 -sEXIT_RUNTIME=0 -sFORCE_FILESYSTEM \
    -sEXPORTED_FUNCTIONS=_main,_coro_jspi_entry,_dqix_screen,_dqix_frame,_dqix_keys,_dqix_set_touch,_dqix_ram,_dqix_canvass_card,_dqix_canvass_inject,_dqix_in_questers_rest,_dqix_player_id,_malloc,_free \
    -sEXPORTED_RUNTIME_METHODS=FS,ENV,HEAPU8,HEAPU16,HEAPU32,callMain"

mkdir -p "$OUT"
cp build/web/dqix.js build/web/dqix.wasm "$OUT/"
(cd build/extract && rm -f "$OUT/extract.zip" && zip -qr "$OUT/extract.zip" .)
echo "== Done: $OUT"
