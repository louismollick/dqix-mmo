# Each player's browser builds the game from their ROM

The game's code comes from the ROM, so we can't host it: every player has to
compile their own. That happens in the tab. Pyodide runs the recompiler
unmodified, Clang 22 compiled to WASI compiles the generated C in one worker
per core (2 on phones), and LLD links it against a runtime we prebuild with emsdk.
We build that clang ourselves (scripts/build-clang-wasi.sh): the one we
started with was built for size and compiled 1.5x slower. Ours is at -Os, not
-O2: -O2 was 10% faster in Chrome, but Safari 27.2 on iPhones ran it wrong and
crashed most first builds. The
result goes into OPFS, keyed by ROM and toolchain version.

The toolchain bundle (scripts/build-toolchain-bundle.sh) holds everything
except the ROM, so it can be hosted. It lives in R2, because clang.wasm is too
big for static assets.

Measured on a 12-core Mac: about 16 s from the ROM to the first frame, under
1 s on later visits; the 3600 frame checksums matched the native build.
Compiling ARM9's code can't start before build.py ends (it translates
everything in memory before writing a file), and a precompiled funcs.h saved
nothing.

We chose this over having the recompiler emit wasm directly, with no C
compiler: weeks of work, and new bit-exactness bugs, to save 15-40 s once.

## Consequences

- Changing the runtime, the recompiler or the compile flags makes a new
  toolchain version. The browser also keeps the compiled objects, keyed by
  what makes them (objects-version: everything in the bundle but what only
  the link reads, and the page's build code): when only the runtime's .c
  files changed (most engine changes), it links them again with the new
  runtime (about 0.6 s, e2e/relink.ts, byte-identical to a full build).
  Anything else, and a first visit, builds the game again (20-60 s).
- The browser's compiler is LLVM 22 and emsdk's is LLVM 24. The glue and
  link line come from emsdk, the C compile from LLVM 22. A mismatch would show
  up as a difference from the native debug build (scripts/build-engine-web.sh).
