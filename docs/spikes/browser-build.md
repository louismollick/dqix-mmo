# Spike: ROM -> playable .wasm inside a browser tab

**Verdict: it works, and it's fast.** In headless Chrome 156 on this 12-core Apple Silicon Mac, the whole pipeline runs in the tab: drop in the ROM, and about 22 s later the game boots. All 3600 per-frame CRCs match the native build. Nothing is installed and no server does any compiling. The toolchain download is about 23 MB (brotli).

Machine load was heavy: other agents were building at the same time, with a load average of 10-32 on 12 cores. The times below are therefore pessimistic for this machine.

## Pipeline that worked

1. **Recompiler (Python): Pyodide 0.314 (Python 3.14), unmodified.**
   - It runs `tools/extract_rom.py`, `recomp/build.py` and `recomp/arm7.py` in a module worker, on Pyodide's in-memory FS.
   - The output is byte-identical to native CPython (all 69 .c/.h files plus the extract dir, checked with `diff -r` in Node).
   - A TypeScript port is not worth it. Pyodide is only about 2x slower than native, and that is 8 s out of 22.
2. **Compile: Clang 22.1.8 compiled to WASI**, the `clang22` binary from https://github.com/cppstudio-io/wasm-clang-runtime v0.1.0.
   - The shim is `@bjorn3/browser_wasi_shim`, with one fix: its file write reallocates the whole buffer on every write, which ran out of memory. I patched it to grow geometrically, about 20 lines in `web/tool-worker.js`.
   - There are N workers, one instance per job, largest file first. The compiled `WebAssembly.Module` is shared with every worker by `postMessage`.
   - I call `clang -cc1` directly, with the exact flags emcc 7.0.1 passes (`bundle/cc1.txt`, target `wasm32-unknown-emscripten`, `-O1`).
   - The sysroot is tiny: the generated C includes only 9 libc headers plus `cpu.h` and `dispatch.h`.
3. **Link: LLD 22 compiled to WASI** (`lld22`, same release), one call: `wasm-ld @link.rsp <69 game objects> runtime.o web_export.o`.
   - `link.rsp` is the exact wasm-ld command line emcc uses (captured with `-Wl,--reproduce`), with one change: `__rodata_start/__rodata_end` become `--export-if-defined`. LLD 22 doesn't define them, and the glue doesn't use them.
   - The runtime (runtime + slirp, already built by emcc 7.0.1 / LLVM 24 with the JSPI flags from the previous spike) is prelinked natively with `wasm-ld -r --strip-debug` into `runtime.o`. The one exception is `web_export.o`, which must stay a separate object so emcc can find its EM_ASYNC_JS hook when generating the glue.
   - The emscripten system libs (`libc.a`, etc.) and the `js_symbols.so` stub ship as they are. LLD 22 reads the LLVM 24 objects fine.
4. **JS glue: generated once, natively, and reused.** Link with `emcc -O1` and only wasm-ld runs: no Binaryen, no wasm-opt, no JSPI pass. JSPI is handled by `WebAssembly.Suspending` and `WebAssembly.promising` in the glue.
   - The glue depends only on the runtime's imports and exports, not on the ROM, so `bundle/dqix.js` (209 KB) is shipped as a static file.
   - Skipping wasm-opt `-O2` costs nothing measurable: 514-690 fps, versus about 500 fps for the previous spike's `-O2` build (noisy machine).
5. **Boot:** blob URL for the .wasm, `Module.locateFile`, and the ROM plus extract written into MEMFS in `preRun`. This is the same page logic as spike-wasm's JSPI page.

## Numbers (headless Chrome 156, cold, toolchain served from localhost)

| workers    | ROM picked -> recompiled | -> all compiled | -> linked | -> first frame | browser peak RSS        |
| ---------- | ------------------------ | --------------- | --------- | -------------- | ----------------------- |
| 12 (run 1) | 8.7 s                    | 22.4 s          | 22.6 s    | **22.7 s**     | 3.07 GB (baseline 0.91) |
| 12 (run 2) | 8.0 s                    | 21.4 s          | 21.6 s    | **21.7 s**     | 3.12 GB                 |
| 4          | 8.1 s                    | 35.7 s          | 35.9 s    | **36.0 s**     | 2.71 GB                 |
| 2          | 8.4 s                    | 58.9 s          | 59.1 s    | **59.1 s**     | 2.68 GB                 |

- **Pyodide steps:** load 0.95 s, extract 0.6 s, build.py 4.6 s, arm7.py 2.1 s. Native CPython takes 0.25 / 2.4 / 1.05 s.
- **Compile:** 69 files, 63 MB of C.
  - Total clang CPU is 101 s with 2 workers and 159 s with 12. The 12-worker figure is inflated by efficiency cores, SMT-like contention and the other agents' load.
  - WASI clang is about 3.8x slower than native clang on the same file: `main_00.c` takes 4.4 s versus 1.17 s.
  - Each clang instance peaks at 213 MB of wasm memory.
- **Link:** LLD takes 0.18 s and 220 MB. Output: `dqix.wasm`, 19.1 MB.
- **Memory:** the peak (about 2.1-2.2 GB above an idle headless Chrome) barely depends on the worker count.
  - Most of it is the 256 MB ROM copied several times (main thread, the worker message, Pyodide's heap, the game's MEMFS), plus Pyodide's heap of about 850 MB. It reaches 2.6 GB within 2 s of picking the ROM, before any compiling.
  - The clang workers add only about 0.3-0.5 GB.
- **Download (brotli -q 11), about 23 MB in total; 132 MB uncompressed:**
  - clang22: 9.9 MB (36.0 MB raw)
  - lld22: 5.7 MB (19.1 MB raw)
  - Pyodide (asm.wasm, stdlib zip, mjs, lock): 5.5 MB
  - runtime bundle: 1.4 MB. `runtime.o` is 51 MB raw but 0.3 MB brotli, because it is mostly zeroed data; the libs, headers and glue make up the rest.
  - recompiler Python plus `config/usa`: 0.5 MB
  - page, workers and WASI shim: 14 KB
- **Correctness:**
  - 3600-frame run (boot, logos, the Mobiclip movie, START at frame 3000, title menu): **all 3600 per-frame CRCs are identical** to native (`spike-wasm/runs/nat-b1/crc.txt`), from a binary built entirely in the tab.
  - The 600-frame runs with 12, 4 and 2 workers also match.
  - `runs/chrome-1/end.png` shows the title screen.
  - The previous spike's DQIX_DUMP frame dumps were not repeated. The CRCs cover every frame, which is stronger.

## What's needed for production

- **Caching:** store the linked .wasm, and ideally the 69 .o files (21 MB), in OPFS or IndexedDB, keyed by ROM hash, toolchain version and runtime version.
  - Later visits then boot instantly.
  - A runtime-only update needs just a re-link (0.2 s), as long as `cpu.h`, `dispatch.h` and the recompiler are unchanged; otherwise a full rebuild (about 20-60 s).
  - Cache the toolchain with a service worker.
- **Memory diet:**
  - Hand the ROM around as one transferred buffer instead of copies.
  - Free Pyodide (terminate its worker) before the game boots; that is already done.
  - Feed the game's FS from the same buffer.
  - Should bring the peak down by roughly 1 GB, which matters on 8 GB laptops.
- **Overlap:** clang could start on each .c as build.py writes it, instead of after all three scripts finish (about 8 s serial today). If the recompiler is ever ported to TS, that saves about 6 s more; not needed.
- **Toolchain pinning:** the in-browser compiler (LLVM 22) differs from the emsdk one that built the runtime and that native testing uses (LLVM 24).
  - The CRCs match, but for long-term safety either test the browser build path in CI, or build your own clang and lld for WASI from emsdk's LLVM revision.
  - That build is about a day of work and about an hour of build time; cppstudio's `docs/build-notes.md` is the recipe.
  - Also strip the WASI binaries: drop unused LLVM targets from clang, if any remain.
- **Browser support:**
  - JSPI (for the game) needs Chrome/Edge 137+ or Firefox 153+.
  - clang22 uses exnref exception handling; the `-noeh` variants exist for older engines.
  - Safari is untested and is the likely gap, because of JSPI.
- **Toolchain licensing:** LLVM (Apache-2.0 with LLVM exception), Pyodide (MPL-2.0) and the WASI shim (MIT/Apache) can be hosted. The runtime bundle is GPL, so publish its source with it. Only the ROM-derived intermediates (C, .o, .wasm) must stay on the player's machine, and they do: everything happens in the tab.
- **Build UX:** a progress bar (per-file compile completion is already available) and an error path when the ROM is not USA or EUR (`region.py` must also run in Pyodide for EUR; untested).
- **Glue regeneration:** the glue and `link.rsp` come from one native emcc link, so they must be regenerated in the release pipeline whenever runtime exports, imports or link flags change. `scripts/make-runtime-bundle.sh` does this.

## Recommendation

Do the in-tab build: Pyodide (unmodified recompiler), then Clang 22 WASI in `hardwareConcurrency` workers, then LLD 22 against a prebuilt runtime bundle, then the static emcc glue.

- **Timing:** ROM to playing takes about 20-60 s on a desktop (22 s with 12 cores, 36 s with 4, 59 s with 2), for about 23 MB of one-time download and about 2-3 GB of peak memory that can be trimmed. After the first build it is cached and instant.
- **Direct wasm emission is not needed.** Writing a recompiler backend that emits wasm directly (ARM to wasm, no C compiler) is not justified at these numbers. It would mean reimplementing the codegen in `build.py`/`insn.py`, register allocation and the dispatch tables in wasm, plus linking against the C runtime's memory layout. I'd estimate 4-8 weeks, plus a long tail of bit-exactness bugs, to save about 15 MB of download and 15-40 s of one-time build.

## Files (all in `spike-browser-build/`; ROM-derived outputs stay local)

- `web/index.html`: the orchestrator page (file picker; `?frames=N` runs headless and records CRCs; `?workers=N`).
- `web/py-worker.js`: the Pyodide recompiler worker.
- `web/tool-worker.js`: the WASI runner for clang and lld, including the shim fix.
- `web/serve.mjs`: the localhost static server.
- `scripts/make-runtime-bundle.sh`: builds `bundle/` natively (prelinked runtime, libs, headers, `link.rsp`, `cc1.txt`, glue).
- `scripts/drive.mjs`: the Playwright driver. It measures browser RSS and compares CRCs.
- `scripts/pyo-recomp.mjs`: the Pyodide recompiler run in Node, with diff.
- `scripts/run-node.cjs`: runs any build in Node with the same glue.
- `scripts/wasi-node.mjs`: runs the WASI tools under `node:wasi`.
- `dl/wcr/`: the downloaded clang22 and lld22 (untrusted; used only as wasm modules).
- `pyo/`: the Pyodide npm package.
- `emcache/`: a copy of the emsdk cache, used after the first link. My first native emcc link ran against spike-wasm's own cache, and emcc added a few `js_output/*.js` entries there. They are harmless; nothing else in spike-wasm was touched.
- `runs/`: CRCs, RSS timelines and screenshots.
- `native/`, `pyo-out/`, `t/`: ROM-derived scratch (C, objects); keep local.
