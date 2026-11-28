# The game is built from the ROM inside the player's browser tab

The recompiled game is ROM-derived code, so it can't be hosted. Instead the
site hosts a ROM-independent toolchain (Pyodide running the unmodified
recompiler, clang and lld compiled to WebAssembly, and our runtime prebuilt
with Emscripten), and the player's tab turns their ROM into the game once,
caching the result in OPFS.

Measured (spike, 12-core Mac under load): about 22 s from picking the ROM to
the first frame, 23 MB brotli download, 2.7-3.1 GB peak memory, and frame
checksums identical to the native build.

Rejected: a downloadable native build tool (not "open the website and play"),
building on our server (we'd hold ROM-derived code), and a recompiler that
emits wasm directly (estimated 4-8 weeks plus bit-exactness bugs, to save
~15 MB and 15-40 s once).
