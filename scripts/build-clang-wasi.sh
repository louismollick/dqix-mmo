#!/bin/bash
# Builds the clang.wasm players' browsers compile the game with: Clang 22.1.8
# for WASI, at -Os, then wasm-opt -O2. At -O2 it compiled the generated C 10%
# faster in Chrome, but Safari 27.2 on iPhones runs that build wrong: clang's
# output is invalid or it traps (compiles the build runs again), or the whole
# tab crashes (a segfault in JIT code). On an iPhone 13 Pro, 5 of 7 first builds
# crashed at -O2 (the live site's among them); at -Os none of 10 did, and none
# ran a compile again (e2e/bench.ts --device iphone --builds). WebKit's open
# 27.2 wasm regressions (bug 332294) are miscompiles of hot code; -O2's
# inlining likely gives them more of it.
# cppstudio-io/wasm-clang-runtime's clang22, which we used before, is built for
# size (-Oz) and compiles the generated C 1.5x slower. Tried: `wasm-opt -O3` on cppstudio's -Oz build (the
# output won't load: binaryen drops its exnref types without GC types);
# YoWASP's clang 22 (2x slower: a component-model build with every target).
#
# Their recipe otherwise (docs/build-notes.md there): WebAssembly target only,
# no threads, setjmp/longjmp over wasm exceptions (exnref), and their WASI
# signal shim (patches/). Takes about 10 minutes on a 12-core Mac.
#
# The result is pinned in the toolchain bundle by its hash and attached to
# this repo's release CLANG_RELEASE (build-toolchain-bundle.sh): to change it,
# run this, upload the new build/clang-wasi/clang.wasm under a new release
# (`gh release create <tag> build/clang-wasi/clang.wasm`), then update
# CLANG_RELEASE and CLANG_SHA256 there.
#
# Needs cmake, ninja and scripts/setup-toolchain.sh (wasm-opt). JOBS=n: parallel jobs.
set -euo pipefail
ROOT=$(cd "$(dirname "$0")/.." && pwd)
W="$ROOT/build/clang-wasi"
DL="$ROOT/build/toolchain-downloads"
JOBS=${JOBS:-$(sysctl -n hw.ncpu 2>/dev/null || nproc)}
mkdir -p "$W" "$DL"

# fetch <url> <sha256> <file in $DL>: downloads once, always checks the hash
fetch() {
  [ -f "$DL/$3" ] || { curl -fsSL --retry 3 -o "$DL/$3.part" "$1" && mv "$DL/$3.part" "$DL/$3"; }
  echo "$2  $DL/$3" | shasum -a 256 -c --quiet - || { rm -f "$DL/$3"; echo "bad download: $1" >&2; exit 1; }
}

case "$(uname -s)-$(uname -m)" in
  Darwin-arm64) SDK=wasi-sdk-33.0-arm64-macos SDK_SHA=85c997a2665ead91673b5bb88b7d0df3fc8900df3bfa244f720d478187bbdc78 ;;
  Linux-x86_64) SDK=wasi-sdk-33.0-x86_64-linux SDK_SHA=0ba8b5bfaeb2adf3f29bab5841d76cf5318ab8e1642ea195f88baba1abd47bce ;;
  *) echo "no wasi-sdk for $(uname -s)-$(uname -m)" >&2; exit 1 ;;
esac
fetch "https://github.com/WebAssembly/wasi-sdk/releases/download/wasi-sdk-33/$SDK.tar.gz" $SDK_SHA $SDK.tar.gz
fetch https://github.com/llvm/llvm-project/releases/download/llvmorg-22.1.8/llvm-project-22.1.8.src.tar.xz \
  922f1817a0df7b1489272d18134ee0087a8b068828f87ac63b9861b1a9965888 llvm-project-22.1.8.src.tar.xz
fetch https://codeload.github.com/cppstudio-io/wasm-clang-runtime/tar.gz/refs/tags/v0.1.0 \
  5eef24f836146c0e7414ddb9df5e356d978323ce56d8eeb85753d71065f3882a wasm-clang-runtime-0.1.0.tar.gz

cd "$W"
[ -d "$SDK" ] || tar -xzf "$DL/$SDK.tar.gz"
[ -d llvm-project-22.1.8.src ] || tar -xJf "$DL/llvm-project-22.1.8.src.tar.xz"
[ -d wasm-clang-runtime-0.1.0 ] || tar -xzf "$DL/wasm-clang-runtime-0.1.0.tar.gz"
WASI="$W/$SDK"
SRC="$W/llvm-project-22.1.8.src"
P="$W/wasm-clang-runtime-0.1.0/patches"

echo "== tblgen for this machine"
cmake -G Ninja -S "$SRC/llvm" -B native -DCMAKE_BUILD_TYPE=Release -DLLVM_TARGETS_TO_BUILD=WebAssembly \
  -DLLVM_ENABLE_PROJECTS=clang -DLLVM_INCLUDE_{TESTS,EXAMPLES,BENCHMARKS,UTILS}=OFF >/dev/null
ninja -C native -j"$JOBS" llvm-tblgen clang-tblgen

echo "== clang for WASI"
SHIM="$W/wasi_signal_compat.o"
"$WASI/bin/clang" --target=wasm32-wasip1 -D_WASI_EMULATED_SIGNAL -D_WASI_EMULATED_PROCESS_CLOCKS \
  -D_WASI_EMULATED_MMAN -I "$P/include" -c "$P/wasi_signal_compat.c" -o "$SHIM"
FLAGS="-DBIG_ENDIAN=4321 -DLITTLE_ENDIAN=1234 -DBYTE_ORDER=1234 -D_WASI_EMULATED_SIGNAL \
  -D_WASI_EMULATED_PROCESS_CLOCKS -D_WASI_EMULATED_MMAN -DCLANG_BUILD_STATIC -mllvm -wasm-enable-sjlj \
  -mllvm -wasm-use-legacy-eh=false -I$P/include -include $P/wasi_signal_compat.h"
cmake -G Ninja -S "$SRC/llvm" -B wasi \
  -DCMAKE_TOOLCHAIN_FILE="$WASI/share/cmake/wasi-sdk.cmake" -DWASI_SDK_PREFIX="$WASI" -DUNIX=1 \
  -DCMAKE_BUILD_TYPE=Release -DCMAKE_C_FLAGS="$FLAGS" -DCMAKE_CXX_FLAGS="$FLAGS" \
  -DCMAKE_C_FLAGS_RELEASE="-Os -DNDEBUG" -DCMAKE_CXX_FLAGS_RELEASE="-Os -DNDEBUG" \
  -DCMAKE_EXE_LINKER_FLAGS="$SHIM -lsetjmp -lwasi-emulated-signal -lwasi-emulated-getpid -lwasi-emulated-mman -lwasi-emulated-process-clocks -z stack-size=67108864" \
  -DLLVM_TABLEGEN="$W/native/bin/llvm-tblgen" -DCLANG_TABLEGEN="$W/native/bin/clang-tblgen" \
  -DLLVM_TARGETS_TO_BUILD=WebAssembly -DLLVM_ENABLE_PROJECTS=clang -DLLVM_DEFAULT_TARGET_TRIPLE=wasm32-wasip1 \
  -DLLVM_ENABLE_THREADS=OFF -DLLVM_BUILD_TOOLS=OFF -DLLVM_BUILD_STATIC=ON -DCMAKE_SKIP_RPATH=ON \
  -DLLVM_INCLUDE_{UTILS,EXAMPLES,TESTS,BENCHMARKS}=OFF \
  -DLLVM_ENABLE_{BINDINGS,BACKTRACES,UNWIND_TABLES,CRASH_OVERRIDES,TERMINFO,LIBXML2,LIBEDIT,LIBPFM,PIC,ZLIB,ZSTD}=OFF \
  -DCLANG_ENABLE_ARCMT=OFF -DCLANG_ENABLE_STATIC_ANALYZER=OFF -DCLANG_BUILD_TOOLS=OFF >/dev/null
ninja -C wasi -j"$JOBS" clang
"$WASI/bin/llvm-strip" -o clang-stripped.wasm wasi/bin/clang-22
"$ROOT/.tools/emsdk/upstream/bin/wasm-opt" -O2 clang-stripped.wasm -o clang.wasm
shasum -a 256 clang.wasm
echo "== Done: build/clang-wasi/clang.wasm"
