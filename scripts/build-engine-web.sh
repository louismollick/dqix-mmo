#!/bin/bash
# Debug build of the browser engine from YOUR ROM with the native emsdk, into
# engine/build/web/ (gitignored: it is the game's code). Players build the
# same thing in their browser; this one is for debugging the engine natively
# (same flags, see web-env.sh), e.g. to compare it with the in-browser build.
#
#   scripts/setup-toolchain.sh             # once
#   scripts/build-engine-web.sh path/to/rom.nds
set -euo pipefail
ROM=$(cd "$(dirname "${1:?usage: scripts/build-engine-web.sh path/to/rom.nds}")" && pwd)/$(basename "$1")
# shellcheck source=web-env.sh
source "$(dirname "$0")/web-env.sh"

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
make -f build.mk -j"$NPROC" "${WEB_MAKE[@]}" GEN=build/recomp GEN7=build/recomp7 OUT=build/web/dqix.js LDFLAGS="$WEB_LDFLAGS"
echo "== Done: engine/build/web/dqix.js, dqix.wasm (and the extract in engine/build/extract)"
