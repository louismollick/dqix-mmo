# Spike: dqix-enhanced in the browser via WebAssembly

**Verdict: feasible.** The unmodified recompiled game (the generated C plus the runtime) compiles with Emscripten. It boots to the same pixels as native, frame for frame, and runs at about 500 fps uncapped in headless Chrome on the page's main thread, using JSPI coroutines. That is roughly 8x the DS's 60 fps.

The hard problem is distribution, not performance: the .wasm _is_ the game's code (see "Production port").

Machine: Apple Silicon Mac (12 cores), macOS 25.6, Node 24.19, Emscripten 7.0.1, Chrome for Testing 156 (headless, from the Playwright cache). Repo: sackchief/dqix-enhanced at `21dd0a1` (v34), on a local branch `spike-wasm`. Everything built from the ROM is under `spike-wasm/` and nothing was uploaded.

## Numbers

Workload: boot, logos, the opening movie (Mobiclip video decode), then START at frame 3000 to reach the title menu. `DQIX_RTC=1760000000`. Uncapped, headless, 2D software rendering. There is no 3D in this stretch, because scripted input could not get past "Create a new adventure log" (see Limits).

| build                                | 3600 frames | fps                         | vs native | 6800 frames           | peak RSS       | .wasm (brotli)   |
| ------------------------------------ | ----------- | --------------------------- | --------- | --------------------- | -------------- | ---------------- |
| native (clang -O1/-O2)               | 5.3 s       | 680                         | 1.0x      | 9.9 s (689 fps)       | 315 MB         | n/a              |
| wasm + **JSPI** coroutines (Node)    | 7.2 s       | **500**                     | 1.36x     | 13.8 s (492 fps)      | 437 MB         | 16.6 MB (2.4 MB) |
| wasm + Asyncify fibers (Node)        | 10.1 s      | 356                         | 1.9x      | n/a                   | 505 MB         | 35.4 MB (3.9 MB) |
| wasm + pthread-per-coroutine (Node)  | 13.6 s      | 265                         | 2.6x      | 25.6 s (266 fps)      | 1.45 GB*       | 16.6 MB          |
| JSPI in headless Chrome, main thread | n/a         | ~517 (430-800)              |           | 12,939 frames in 25 s | JS heap 283 MB |                  |
| pthreads in headless Chrome (worker) | n/a         | ~255 at menu, ~350 in movie |           |                       |                |                  |

\* The pthread build used a fixed 1.5 GB of memory plus a worker per coroutine, and wasn't tuned.

- **Correctness:** JSPI and pthread builds: all 3600 per-frame CRCs (`DQIX_CRC`) match native, and the dumped frames 500/1500/2500/3500 are byte-identical. Asyncify build: identical for every frame it flushed. The browser canvas at frame 3500 matches native f3500.
- **Paced mode** (`?pace=1`) holds a steady 60.0 fps in Chrome with both browser builds.
- **Coroutine traffic** (native and wasm agree): 952,463 ARM9-to-ARM7 round trips and 113,775 game-thread switches in 3600 frames. At 60 fps that is about **15.9k ARM7 round trips/s** (264 per frame, one per scanline) plus **1.9k thread switches/s**. Only 12 coroutines get created in 6800 frames.
- **Switch cost microbenchmark** (`microbench/coro_bench.c`, main to one coroutine and back):

  | backend                   | one round trip                                                                                       |
  | ------------------------- | ---------------------------------------------------------------------------------------------------- |
  | native macOS ucontext     | 0.74 µs (swapcontext makes a syscall)                                                                |
  | Asyncify                  | 0.22 µs on a trivial stack; grows with stack depth, and every function in the module is instrumented |
  | JSPI                      | 0.29-0.31 µs, independent of stack depth                                                             |
  | pthread semaphore handoff | 4.6 µs                                                                                               |

  At 60 fps the ARM7 round trips cost about 0.5% of a core with JSPI, versus about 7% with pthreads.
- **Build times** (12 cores):
  - Python steps: extract_rom 0.4 s, build.py 4 s, arm7.py 2 s.
  - emcc compile of all objects: about 6 s wall (50 s CPU). The 60 MB of generated C compiles fast at -O1.
  - Link: about 4 s for JSPI/pthread, 13 s for Asyncify (the Binaryen pass; 2.4 GB RAM).
  - Native build: 10 s.
- **Page load:** ready in about 0.3 s from localhost, including the 272 MB preload bundle (ROM plus extracted overlays) from MEMFS.

## Coroutine approaches

1. **Emscripten fibers + Asyncify.** Works and is bit-exact when it runs, but **hangs depending on memory layout**. Adding an unrelated env var (`DQIX_XX=0`) or omitting `DQIX_RTC` gives 5/5 hangs; the plain config gives 0/20. The hang is a resumed fiber spinning forever in `fwrite` inside `backup_flush`, with a corrupt `iov` on its shadow stack.
   - Ruled out: Asyncify buffer size (still hangs with 4 MB), optimization level (-O0/-O1/-O2/-O3), and a runtime out-of-bounds write (ASan on the runtime is clean).
   - Native, JSPI and pthread builds never hang in the same configs, so I attribute it to Asyncify and fibers rather than the runtime, but I couldn't root-cause it in the time box.
   - It is also 2x the code size and the slowest single-threaded option.
   - **Not recommended.**
2. **One pthread per coroutine, semaphore handoff.** Works and is bit-exact, but costs 4.6 µs per switch. It needs SharedArrayBuffer, so COOP/COEP headers, plus `PROXY_TO_PTHREAD` (the game in a worker, the page drawing from shared memory), and a worker per coroutine. Usable fallback.
3. **JSPI (`-sJSPI`), custom coroutines.** Each coroutine is a promising export (`coro_jspi_entry`). A switch resolves the target's promise and awaits its own. Each coroutine also gets its own Emscripten shadow stack, saved and restored around switches, because JSPI only switches the wasm stack.
   - **Fastest, bit-exact, never hung.** It is real stack switching, so no code transform; 16.6 MB wasm.
   - It runs on the page's main thread. The game suspends once per frame (`web_frame_hook`) so the page can draw, take input and pace to `requestAnimationFrame`. No workers and no SharedArrayBuffer are needed.
   - Emscripten's own fibers don't support JSPI, hence the 40 lines of custom code in `coro.h`.
   - **Needs JSPI in the browser:** Chrome/Edge 137+ by default and Firefox 153+ per the Emscripten changelog. I did not test Firefox; Safari support is unknown. Node 24 needs `--experimental-wasm-jspi`.
4. **ARM7 through `interp.c` instead of as a coroutine:** not attempted, because JSPI made ARM7 switching nearly free.

## Every change to the runtime

`dqix-enhanced/runtime`, about 120 lines; full diff in `spike-wasm/runtime-changes.patch`.

- **`coro.h`:** three new WebAssembly backends.
  - `__EMSCRIPTEN__`: Emscripten fibers (needs `-sASYNCIFY`).
  - `CORO_PTHREAD`: thread per coroutine. The semaphores live on the heap because `threads.c` memsets reused `Thread` slots while the old thread may still be parked.
  - `CORO_JSPI`: promise-based JSPI coroutines with per-coroutine shadow stacks.
- **`session.c`:** the remote-co-op "hosted consoles" scheduler uses ucontext directly, and wasm has none. Under `__EMSCRIPTEN__` those calls become `abort()` macros (it also needs `dlopen`, which isn't available in the browser anyway).
- **`hosting.c`:** `rt_exit` calls `emscripten_force_exit` under `__EMSCRIPTEN__`. Suspended coroutines count as "keep the runtime alive", so a plain `exit()` skipped the atexit handlers (the end-of-run report and stdio flush).
- **`frontend_none.c`:** under `CORO_JSPI`, calls `web_frame_hook()` once per frame.
- **`web_export.c` (new):** exports the addresses of `g_screen`, `g_frame` and `g_fe_keys` for the page, plus the JSPI per-frame async hook.
- **`threads.c` / `main.c`:** instrumentation only: a counter of ARM7 round trips, printed in the end-of-run report.
- **Build flag:** I overrode `PORTABLE` to drop `-D_XOPEN_SOURCE=700 -D_DARWIN_C_SOURCE`. `build.mk` adds them whenever `uname` is Darwin, and they hide `strcasecmp` and `select` in Emscripten's libc. No other source changes were needed: libslirp, net, relay, upnp and so on all compiled and linked as they are (`TLS=0`).

Nothing else changed. The generated C was compiled untouched with the repo's flags (`-O1 -w -fsigned-char -ffp-contract=off -DRECOMP_TRACE`).

## Production port estimate

**Blocker for a public product: distribution.** The .wasm is compiled from the generated C, which is the game's code, so it cannot be hosted for players; the project's own rule is "never share build/". Options:

- **(a) Build on the player's machine.** It takes about a minute here, but needs Python and emsdk (about 1 GB), so it is a desktop installer, not a web page.
- **(b) Build in the browser.** Pyodide for the recompiler plus clang compiled to wasm, building 60 MB of C. Untested; I'd guess 5-15+ minutes and several GB of memory, cached in IndexedDB afterwards.
- **(c) Change the recompiler to emit wasm directly** (ARM to wasm in JS/TS at load time, from the user's ROM), skipping clang. This is the cleanest for a web MMO and a substantial project: a new backend for `recomp/`, but the runtime stays C.
- **(d) A server that compiles the uploaded ROM** and returns the binary to that user only. This is a legal question, not a technical one.

**Technical work, with JSPI as the base:**

- **Web frontend** (a `frontend_web.c` replacing `frontend_none.c`):
  - Canvas 2D output (done in the spike).
  - Keyboard, gamepad and touch (pointer events) into `g_fe_keys` / `g_fe_touch`.
  - Audio: `sound_read` into an AudioWorklet ring buffer, then pace to audio or rAF.
  - Settings and saves persisted to IndexedDB (OPFS/IDBFS) instead of `fopen`.
  - Load the ROM from a file picker and cache it.
  - Estimate: 1-2 weeks.
- **Enhanced 3D:** port `gl_render.c` from GL 3.3 to WebGL2 (GLSL ES 3.0). Classic 3D already works in software, at a CPU cost not measured here.
- **Robustness:** recycle JSPI coroutine ids (the spike caps them at 256 creations), handle exit and reset, and stress-test long play sessions and the interpreter paths.
- **Networking:** for the MMO layer, the existing `session.c` (lockstep, TCP) and `wfc.c` / libslirp would need WebSocket or WebRTC transports. The in-process "hosted consoles" (`dlopen`) can't work in a browser; instead, run several instances, which JSPI makes easy (one module per console).
- **Performance headroom:** at about 500 fps uncapped there is roughly 8x headroom over 60 fps on this Mac in 2D scenes. Expect less in 3D-heavy scenes and on slow devices; that needs measuring in gameplay with 3D.
- **Rough total for a playable single-player browser build** (excluding the distribution decision): 3-5 weeks for one experienced developer, plus the WebGL2 port if Enhanced mode is wanted.

## Limits of this spike

- **Not measured: 3D gameplay.** Headless scripted input couldn't get past "Create a new adventure log": the cursor highlights, but neither A nor touch advanced it, and I didn't dig further. A test save could unlock gameplay scenes.
- **Asyncify hang:** root cause not established (see above).
- **Browser coverage:** Firefox and Safari were not tested. Real-device or mobile numbers were not taken.

## Reproduce

All under `spike-wasm/`:

- `env.sh`: emsdk with the uv-installed Python 3.12. emsdk refuses macOS's Python 3.9; nothing was installed system-wide.
- `bench-native.sh`, `bench-wasm.sh`, `link.sh`: the native and Node runs and links.
- `web/index*.html`, `web/serve.mjs` (local COOP/COEP server), `pw/measure.mjs` (headless Chrome fps).
- `runs/`: CRCs, frame dumps and screenshots.
- Builds are in `dqix-enhanced/build/` under `wasm-jspi`, `wasm-web-jspi`, `wasm-pt`, `wasm-web` and `wasm-asyncify`.
