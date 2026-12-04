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
echo "== Extracting the game's code"
"$PY" tools/extract_rom.py "$ROM" build/extract
echo "== Recompiling it to C"
"$PY" recomp/build.py --extract build/extract --out build/recomp "${RECOMP_ARM9_ARGS[@]}"
"$PY" recomp/arm7.py --extract build/extract --out build/recomp7 "${RECOMP_ARM7_ARGS[@]}"

echo "== Compiling to WebAssembly"
mkdir -p build/web
# The engine source it is built from, written once it built: the dev server refuses an
# older one (apps/web/vite.config.ts). Another source: from fresh objects (Make doesn't
# see every header an object depends on).
VERSION=$(cd "$ROOT" && bun -e 'import { engineVersion } from "./apps/shadow/src/engine-version"; console.log(engineVersion("engine"))')
[ "$(cat build/web/engine-version 2>/dev/null)" = "$VERSION" ] || rm -rf build/obj-web build/web/engine-version
make -f build.mk -j"$NPROC" "${WEB_MAKE[@]}" GEN=build/recomp GEN7=build/recomp7 OUT=build/web/dqix.js LDFLAGS="$WEB_LDFLAGS"
echo "$VERSION" > build/web/engine-version
echo "== Done: engine/build/web/dqix.js, dqix.wasm (and the extract in engine/build/extract)"
