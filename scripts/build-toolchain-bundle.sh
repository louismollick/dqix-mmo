#!/bin/bash
# Builds the toolchain bundle: everything a player's browser needs to build the
# game from their ROM, and nothing from the ROM itself, so it can be hosted.
#
#   clang.wasm             Clang 22 for WASI, at -Os (scripts/build-clang-wasi.sh,
#                          attached to this repo's release CLANG_RELEASE; needs `gh` signed in)
#   lld.wasm               LLD 22 for WASI (pinned, from cppstudio-io/wasm-clang-runtime)
#   pyodide/               Python in the browser, runs the recompiler unmodified (pinned)
#   dqix.js                the engine's Emscripten JS glue (it doesn't depend on the ROM)
#   fonts/                 HD text's fonts (engine/fonts: SIL Open Font Licence, licences
#                          included) and labels.bin (hashes of the game's labels, no graphics)
#   sdk.zip                cc1.txt     the clang -cc1 line emcc uses for generated C
#                          link.rsp    the wasm-ld line emcc uses, plus link/: the
#                                      prelinked runtime and Emscripten's system libs
#                          sysroot/    the headers the generated C includes
#                          recomp/     the recompiler (Python), its config, and
#                                      args.json: its flags (web-env.sh)
#
# Output: build/toolchain/<version>/ with build/toolchain/version naming it.
# The version is a hash of the contents, so it can be cached forever.
# objects-version, in it, is a hash of what compiles the game's objects only
# (apps/web/src/game/objects-version.ts).
#
#   scripts/setup-toolchain.sh             # once
#   scripts/build-toolchain-bundle.sh
set -euo pipefail
# shellcheck source=web-env.sh
source "$(dirname "$0")/web-env.sh"
OUT_ROOT="$ROOT/build/toolchain"
DL="$ROOT/build/toolchain-downloads"
TMP="$ROOT/build/toolchain-tmp"
STAGE="$TMP/stage"
# build/toolchain is emptied, not removed: the dev server watches build/toolchain/version (outside
# its root), and on Linux a watcher started while that folder is gone never sees the file again
rm -rf "$TMP"
mkdir -p "$OUT_ROOT"
find "$OUT_ROOT" -mindepth 1 -delete
mkdir -p "$DL" "$TMP/glue" "$STAGE/pyodide" "$STAGE/sdk/link" "$STAGE/sdk/sysroot" "$STAGE/sdk/recomp"

# fetch <url> <sha256> <file in $DL>: downloads once, always checks the hash
fetch() {
  if [ ! -f "$DL/$3" ]; then
    curl -fsSL --retry 3 -o "$DL/$3.part" "$1"
    mv "$DL/$3.part" "$DL/$3"
  fi
  if ! echo "$2  $DL/$3" | shasum -a 256 -c --quiet -; then
    rm -f "$DL/$3"
    echo "bad download: $1" >&2
    exit 1
  fi
}

echo "== Downloading clang, lld and Pyodide"
WCR=https://github.com/cppstudio-io/wasm-clang-runtime/releases/download/v0.1.0
fetch $WCR/lld22 4d88d4faa2bbe22dfb099bf28d8c5884fb3e90462acca4057dbb96746ce99ac4 lld22.wasm
# Ours (scripts/build-clang-wasi.sh), from this private repo's release, so through gh
CLANG_RELEASE=clang-wasi-22.1.8-os
CLANG_SHA256=7f0861dc3aaf9e73b49a76a1126f34842a25aefbf45ba543ba638730c97bdb01
if [ ! -f "$DL/$CLANG_RELEASE.wasm" ]; then
  gh release download "$CLANG_RELEASE" -R louismollick/dqix-mmo -p clang.wasm -O "$DL/$CLANG_RELEASE.wasm.part" --clobber
  mv "$DL/$CLANG_RELEASE.wasm.part" "$DL/$CLANG_RELEASE.wasm"
fi
echo "$CLANG_SHA256  $DL/$CLANG_RELEASE.wasm" | shasum -a 256 -c --quiet - || { rm -f "$DL/$CLANG_RELEASE.wasm"; echo "bad clang.wasm" >&2; exit 1; }
fetch https://registry.npmjs.org/pyodide/-/pyodide-314.0.8.tgz \
  9a52704e0ae5b07aaacb8e4fed9f1658e8024694a078695ea45ac79dee4cefcb pyodide-314.0.8.tgz
cp "$DL/$CLANG_RELEASE.wasm" "$STAGE/clang.wasm"
cp "$DL/lld22.wasm" "$STAGE/lld.wasm"
tar -xzf "$DL/pyodide-314.0.8.tgz" -C "$STAGE/pyodide" --strip-components 1 \
  package/pyodide.mjs package/pyodide.asm.mjs package/pyodide.asm.wasm package/python_stdlib.zip package/pyodide-lock.json

echo "== Adding HD text's fonts"
mkdir -p "$STAGE/fonts"
cp "$ROOT/engine/fonts/"{main.ttf,small.ttf,jp.ttf,labels.bin,LICENSE-merriweather.txt,LICENSE-nunito.txt,LICENSE-zenmarugothic.txt,README.txt} "$STAGE/fonts/"

echo "== Compiling the runtime"
cd "$ROOT/engine"
# Into a fresh directory: everything in it is linked, so nothing stale (or
# from a game build) may be there.
O="$TMP/obj"
make -f build.mk -j"$NPROC" "${WEB_MAKE[@]}" OBJ="$O" runtime-objs
LD="$EMSDK/upstream/bin/wasm-ld"
# web_export.o stays a plain object: emcc only finds its EM_ASYNC_JS hook there
"$LD" -r --strip-debug -o "$STAGE/sdk/link/runtime.o" $(ls $O/rt/*.o | grep -v '/web_export.o$') $O/slirp/*/*.o
"$LD" -r --strip-debug -o "$STAGE/sdk/link/web_export.o" $O/rt/web_export.o

echo "== Linking the JS glue and capturing the link line"
# Without the generated code the runtime has undefined symbols. Ignoring them
# leaves the glue as a full link makes it (it depends on the runtime's imports
# and exports) except for one constant: the end of read-only data, below which
# UTF8ToString may cache. The runtime's own end is a lower bound of the game's, so it is safe.
# shellcheck disable=SC2086
emcc -o "$TMP/glue/dqix.js" "$STAGE/sdk/link/runtime.o" "$STAGE/sdk/link/web_export.o" -lm $WEB_LDFLAGS \
  -Wl,--unresolved-symbols=ignore-all -Wl,--reproduce="$TMP/repro.tar"
cp "$TMP/glue/dqix.js" "$STAGE/dqix.js"
tar -xf "$TMP/repro.tar" -C "$TMP"
find "$TMP/repro" -name '*.a' -exec cp {} "$STAGE/sdk/link/" \;
cp "$(find "$TMP/repro" -name '*js_symbols.so' | head -1)" "$STAGE/sdk/link/js_symbols.so"
# The browser's wasm-ld line: emcc's, minus its inputs and paths. LLD 22 doesn't
# define __rodata_start/end (LLD 24 does) and the glue doesn't use them.
{
  echo "-o /out/dqix.wasm"
  echo "/sdk/link/js_symbols.so"
  grep -v -e '\.o$' -e '^-o ' -e 'js_symbols' -e '^-L ' -e 'unresolved-symbols' "$TMP/repro/response.txt" |
    sed -e 's/^--extra-features= /--extra-features=/' -e 's/^--export __rodata_/--export-if-defined __rodata_/'
  echo "-L /sdk/link"
} > "$STAGE/sdk/link.rsp"

echo "== Capturing the compile line and the headers generated C includes"
printf '#include "cpu.h"\n#include "dispatch.h"\n' > "$TMP/gen.c"
# NO_COLOR makes host clang add -fno-color-diagnostics, which the browser's clang rejects.
# shellcheck disable=SC2086
"$PY" - "$STAGE/sdk" "$TMP/gen.c" \
  "$(env -u NO_COLOR emcc -### $WEB_CFLAGS $WEB_PORTABLE -Iruntime -c "$TMP/gen.c" -o "$TMP/gen.o" 2>&1 | tail -1)" \
  "$(emcc -M $WEB_CFLAGS $WEB_PORTABLE -Iruntime -c "$TMP/gen.c")" <<'EOF'
import os, shlex, shutil, sys
sdk, src, cc1, deps = sys.argv[1:]
args = shlex.split(cc1)[1:]          # drop the clang binary
res, sysroot = args[args.index("-resource-dir") + 1], args[args.index("-isysroot") + 1]
out, skip = [], 0
for i, a in enumerate(args):
    if skip: skip -= 1; continue
    if a in ("-main-file-name", "-target-linker-version", "-o", "-I", "-x"): skip = 1; continue
    if a.startswith(("-fdebug-compilation-dir=", "-fcoverage-compilation-dir=", "-debugger-tuning=")) or a == src: continue
    out.append(a.replace(res, "/sysroot/res").replace(sysroot, "/sysroot"))
open(os.path.join(sdk, "cc1.txt"), "w").write(" ".join(out + ["-I", "/sysroot/runtime"]) + "\n")
for h in deps.replace("\\\n", " ").split(":", 1)[1].split():
    if h == src: continue
    if h.startswith(res): rel = "res" + h[len(res):]
    elif h.startswith(sysroot): rel = h[len(sysroot) + 1:]
    elif h.startswith("runtime/"): rel = h
    else: sys.exit(f"unexpected header {h}")
    os.makedirs(os.path.dirname(os.path.join(sdk, "sysroot", rel)), exist_ok=True)
    shutil.copy(h, os.path.join(sdk, "sysroot", rel))
EOF

echo "== Adding the recompiler"
mkdir -p "$STAGE/sdk/recomp/recomp" "$STAGE/sdk/recomp/tools" "$STAGE/sdk/recomp/config"
cp recomp/build.py recomp/arm7.py recomp/insn.py "$STAGE/sdk/recomp/recomp/"
cp tools/extract_rom.py "$STAGE/sdk/recomp/tools/"
cp hle.txt hle7.txt interpret.txt patches.txt tags.txt wrap.txt "$STAGE/sdk/recomp/"
# Only the tracked config files (symbols and relocs), whatever else is in the directory
git ls-files -z config/usa | while IFS= read -r -d '' f; do
  mkdir -p "$STAGE/sdk/recomp/$(dirname "$f")"
  cp "$f" "$STAGE/sdk/recomp/$f"
done
"$PY" -c 'import json, sys; a = sys.argv[1:]; i = a.index("--"); print(json.dumps({"arm9": a[:i], "arm7": a[i + 1:]}))' \
  "${RECOMP_ARM9_ARGS[@]}" -- "${RECOMP_ARM7_ARGS[@]}" > "$STAGE/sdk/recomp/args.json"

echo "== Packing"
cd "$STAGE"
# The big compressible files are kept brotli'd (quality 11: smaller than the
# CDN's on-the-fly compression), as <file>.br: the Worker and the
# dev server serve them as <file> with Content-Encoding: br.
# Quality 11 takes minutes, so the last build's are kept in $DL/br, named by the
# hash of what they compress: a file unchanged since (clang, lld, Pyodide; the
# deploy's cache keeps $DL) isn't compressed again.
bun -e 'const z = require("node:zlib"), fs = require("node:fs"), { createHash } = require("node:crypto");
  const [cache, ...files] = process.argv.slice(1);
  fs.mkdirSync(cache, { recursive: true });
  const used = new Set();
  for (const f of files) {
    const bytes = fs.readFileSync(f);
    const kept = `${cache}/${createHash("sha256").update(bytes).digest("hex")}.br`;
    if (!fs.existsSync(kept)) {
      const br = z.brotliCompressSync(bytes, { params: {
        [z.constants.BROTLI_PARAM_QUALITY]: 11, [z.constants.BROTLI_PARAM_LGWIN]: 24 } });
      fs.writeFileSync(`${kept}.tmp`, br);
      fs.renameSync(`${kept}.tmp`, kept);
    }
    fs.copyFileSync(kept, `${f}.br`);
    fs.rmSync(f);
    used.add(kept.slice(cache.length + 1));
  }
  for (const k of fs.readdirSync(cache)) if (!used.has(k)) fs.rmSync(`${cache}/${k}`);' \
  "$DL/br" clang.wasm lld.wasm pyodide/pyodide.asm.wasm pyodide/pyodide.asm.mjs dqix.js
# the engine source it was built from: the dev server refuses a bundle older than the source (apps/web/vite.config.ts)
(cd "$ROOT" && bun -e 'import { engineVersion } from "./apps/shadow/src/engine-version"; console.log(engineVersion("engine"))') > engine-version
# what the game's objects are compiled with: a browser that kept them relinks them when only this changes (game/build.ts)
bun -e 'import { objectsVersion } from "'"$ROOT"'/apps/web/src/game/objects-version"; console.log(objectsVersion("."))' > objects-version
VERSION=$(find . -type f | LC_ALL=C sort | xargs shasum -a 256 | shasum -a 256 | cut -c1-16)
(cd sdk && rm -f ../sdk.zip && zip -qrX9 ../sdk.zip .) && rm -rf sdk
mkdir -p "$OUT_ROOT"
mv "$STAGE" "$OUT_ROOT/$VERSION"
echo "$VERSION" > "$OUT_ROOT/version"
rm -rf "$TMP"
du -sh "$OUT_ROOT/$VERSION"
echo "== Done: build/toolchain/$VERSION"
