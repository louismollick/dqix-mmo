# Spike: a Visit in the browser, one Worker per console

**Verdict: it works.** Two and four DS consoles ran a real Visit in headless Chrome, one Web Worker and one wasm instance each, talking through a SharedArrayBuffer "air". Every fingerprint matched the native run, 182 of 182 at N=2 and 432 of 432 at N=4. N=4 runs 2.3x faster than upstream's native scheduler, because each console gets its own core. The open problems are the network layer, the Visit-start bot and memory, not speed or determinism.

Machine: M4 Pro (12 cores, 48 GB), macOS 25.6, Chrome 158 headless (Playwright, channel "chrome"), Emscripten 7.0.1, JSPI build as in ADR 0002. Saves: `saves-party1/qr0..3.sav` (Adenine, Bdenine, Cdenine, Ddenine at the Quester's Rest, Pavo not met yet). Inputs are the native spike's scripts: `host.txt` for console 0, `guest.txt` for console 1 and `guest2.txt` for consoles 2 and 3. `DQIX_RTC=1760000000 DQIX_UTC_OFFSET=0` everywhere.

## Numbers

Uncapped. Wall time covers power-on through the whole Visit start.

| run                                         | frames | wall                                                | avg fps | CPU cores | per console, ms/frame | peak memory               |
| ------------------------------------------- | ------ | --------------------------------------------------- | ------- | --------- | --------------------- | ------------------------- |
| native local:2 (upstream scheduler)         | 11000  | 39.5 s                                              | 278     | 1.96      |                       | 417 MB RSS                |
| **browser N=2**                             | 11000  | 49.5 s (3 runs: 49.5, 50.6, 51.7; one outlier 74.9) | 222     | 2.0       | 4.4                   | 2.26 GB (renderer 1.8 GB) |
| native local:4                              | 13000  | 164 s                                               | 79      | 1.4       |                       | 641 MB                    |
| **browser N=4**                             | 13000  | 71 s                                                | 183     | 3.9       | 5.4                   | 2.9 GB (renderer 2.5 GB)  |
| browser N=4, hidden consoles skip 3D raster | 13000  | 68.5 s                                              | 190     | 3.1       | 5.2 drawn, 3.6 hidden | 2.9 GB                    |

- **Determinism.** I fingerprinted each console's 4 MB main RAM every 120 frames (the session's own `ram_hash`). Every value in every browser run equals the native run, for every console. The draw on/off and no-3D variants match too.
- **Scaling.** Native N=4 is bound by upstream's single thread for all hidden consoles (79 fps). With one Worker each, N=4 costs about 5.4 ms per console per frame, close to N=2's 4.4 ms. The lockstep and the air add little.
- **At 60 fps** (real play) that is 26-32% of a core per console, so a 4-player Visit needs about 1.1-1.3 cores. Uncapped N=4 headroom is 3x over 60 fps on this Mac. A slower laptop at a third of this speed would still hold 60.
- **Memory** is the weak spot. Each console's wasm memory is 370 MB, and 256 MB of that is its own copy of the ROM. The page also holds one shared 256 MB copy for loading. See "What's left".
- Background noise: two other sessions' native runs were each using a full core during these measurements. The 74.9 s N=2 outlier is probably that.

The scripted Visit reaches the same picture as native. At N=2, by frame 10000 Adenine and Bdenine are both in the party bar. At N=4, by frame 12900 three Heroes are in the Host's party. Consoles 2 and 3 run the same script, so one of them is still at Pavo, in native and in the browser alike. That is a script limitation, not a sync problem.

## Q1. The air in a SharedArrayBuffer

`engine/runtime/air.c` keeps its layout (`AirShared`: ticks, rings of wireless frames, input rings, fingerprints). Every access now goes through a few accessors: `ld`/`st` (64-bit), `ld32`/`st32`, `air_get`/`air_put` (bulk copies). Natively these are atomics and memcpy on the shm mapping, so the native code path is unchanged. Under `__EMSCRIPTEN__` they are `EM_JS` imports onto `Module.air`, a SharedArrayBuffer the page hands to every Worker:

- Counters use `Atomics.load/store` on a `BigUint64Array`/`Int32Array`. Frames are copied with `HEAPU8.set`, header first, then only the `len` bytes the frame has.
- `g_air` points at `0xC0000000`, an address outside any wasm memory, and the code only uses it to compute field offsets. A stray direct access traps instead of silently reading the console's own memory.
- Waiting: the first 64 checks spin. After that the console sleeps with `Atomics.wait` on a "bell" word in the SAB's first 64 bytes, with a 5 ms timeout as a safety net. Every store bumps the bell, and calls `Atomics.notify` only when some console is asleep (a waiter count). No wakeup can be lost: a waiter registers before it re-reads the bell. Workers may block, and the JSPI coroutines don't mind because the wait is synchronous inside the current stack.
- A new session mode `DQIX_SESSION=web:k:n` (session.c). Console k of n sets its MAC the way `local:N` does (byte 5 xor 0x40+k), attaches to the page's air, writes its first `delay` empty inputs, and puts its own buttons into its own input ring each frame. The page or the network fills the other rings. No sockets, no lobby, no hidden-console spawning.

Cost: about 2,100 air ticks per frame, each a handful of JS-boundary atomics. It doesn't show up. Per-console time at N=2 (4.4 ms/frame averaged over the run, logos included) is no worse than the native spike's 4 ms/frame times the 1.36x wasm factor.

**Cross-origin isolation.** SharedArrayBuffer needs `crossOriginIsolated`, so every page response carries `Cross-Origin-Opener-Policy: same-origin` and `Cross-Origin-Embedder-Policy: require-corp` (or `credentialless`). For this site that means:

- The Cloudflare Worker and the Vite dev server must send both headers on the HTML (a `_headers` file or the Worker; a Vite `server.headers` entry).
- Every cross-origin subresource must opt in, with CORP or CORS. Clerk's script from its Frontend API domain is the one to check; `credentialless` is the easier COEP if Clerk or fonts don't send CORP. Google Fonts CSS and fonts work with `crossorigin`.
- COOP `same-origin` cuts `window.opener` for popups. OAuth popup sign-in breaks, so use Clerk's redirect flow.
- The site can't be embedded in cross-origin iframes that aren't isolated themselves.

## Q2. Two and four consoles in headless Chrome

The page fetches the ROM once into a SharedArrayBuffer and passes it, plus the 3.3 MB of extracted overlays, each save and each script, to N module Workers. Each Worker runs `dqix.js` (`-sENVIRONMENT=web,worker`) with `DQIX_SESSION=web:k:n` and its own `DQIX_INPUT`. Each Worker's MEMFS ROM file points at the shared buffer, with no copy, until the runtime has read it. Console 0 copies its picture into another SAB each frame, and the page draws that in `requestAnimationFrame`. Numbers are in the table above. Both runs ended with all consoles at the last frame, and the fingerprints are identical to native.

One fix was needed along the way. In the wasm build `rt_exit` never ran the atexit handlers (no `EXIT_RUNTIME`), so a console that stopped never told the air it was gone, and the other consoles waited for it forever. `rt_exit` now calls `air_leave_now()` first. Native has the same wiring through `atexit`.

## Q3. Only the local console is drawn

- **Drawing is free.** Copying console 0's screen to the page and drawing it each frame changed nothing: 49.5 s with and without, and the drawn console's Worker used 48.6 s CPU against 48.2 s for the hidden one. The main thread used under 1 s.
- **"Headless" doesn't make a hidden console cheaper by itself.** Each one still emulates everything, software 3D included, so it costs the same as the local one.
- **Skipping 3D rasterization on the hidden consoles** (`DQIX_NO3D`, geometry still processed) cut their CPU by a third: 70 s to 46 s per console, and the whole run used 26% less CPU. All 432 fingerprints still matched native. Wall time barely moved, because the drawn console still rasterizes and the lockstep runs at its pace. On a weak machine this is the cheapest win: N=4 at 60 fps drops from about 1.3 to about 1.0 core.
- **Caveat on NO3D.** The fingerprint covers main RAM only. If the game ever reads rendered 3D back (display capture into VRAM, then into RAM), a raster-skipping console would drift. That would only show in a scene that captures, so test longer stretches (battles, menus, screen transitions) before shipping it. The session's own fingerprint check would catch a drift within 2 s.

## Q4. What's left for production

| piece                          | what                                                                                                                                                                                                                                                                                                                                                                                                                      | estimate                                    |
| ------------------------------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ------------------------------------------- |
| Network                        | A Visit room on the server (Durable Object, WebSocket). Each PC sends its own console's input per frame (one u32, batched like session.c's `M_INPUT`) and its fingerprints. The page writes remote inputs into the SAB's input rings; that needs the ring offsets exported from C or a tiny C export each Worker calls. Input delay from RTT as in `compute_delay`; compare fingerprints across PCs and stop on mismatch. | 1-1.5 weeks                                 |
| Local input and pacing         | Console 0's Worker reads keys and touch from a small control SAB the page writes, and paces itself to 60 fps (it can't use rAF in a Worker; sleep with `Atomics.wait` on a page-driven tick). The others follow through lockstep.                                                                                                                                                                                         | 2-3 days                                    |
| Save exchange at start         | Each PC sends its save (64 KB) and name through the room. The Host picks `n`, `delay`, RTC base and UTC offset and sends them out. Firmware is derived from the console index (MAC xor), so it never travels. After the Visit, each PC keeps only its own console's save. Saves are player data, not ROM data, and the server only relays them.                                                                           | 2-3 days                                    |
| Start-Visit automation         | The RAM-driven bot from the native spike (title, Continue, Pavo, invite/visit, retry the first failed bridge). It runs inside each console from that console's own RAM, so it's deterministic and needs no inputs over the network. The start can run uncapped behind a loading screen: about 20-40 s at N=2-4 in the browser.                                                                                            | 1-2 weeks (unchanged from the native spike) |
| Shared ROM                     | Read the ROM through `rom_read(dst, off, n)` instead of `g_rom`: `main.c` boot, `card.c` card reads and file table, `music.c` SDAT scan, `transmog_items.c`, `rom_is_eur()`. In the browser that's a copy out of the page's shared ROM. Saves 256 MB per console, about 1 GB at N=4 (2.9 GB to about 1.9 GB).                                                                                                             | 1-2 days                                    |
| Hidden consoles skip 3D raster | Validate NO3D over battles and transitions, then turn it on for hidden consoles.                                                                                                                                                                                                                                                                                                                                          | 1-2 days                                    |
| COOP/COEP                      | Headers in the Worker and Vite, Clerk redirect flow, check third-party resources.                                                                                                                                                                                                                                                                                                                                         | 1 day                                       |

That is about 4-6 weeks for one developer, on top of the single-console browser build and the open distribution question (the .wasm is the game's code; see the wasm spike).

Joining a Visit already in progress is unchanged from the native spike: re-Visit with N+1 consoles rather than snapshotting, since JSPI stacks can't be serialized.

Not verified here: other browsers (Firefox, Safari), real paced 60 fps play with keyboard input, slower machines, and the network part, which hasn't been built.

## Changes

- `engine/runtime/air.c`: accessors around every shared access; SharedArrayBuffer transport and bell waits under `__EMSCRIPTEN__`.
- `engine/runtime/air.h`: comment.
- `engine/runtime/session.c`: `DQIX_SESSION=web:k:n`. `DQIX_HASHLOG=1` prints every console's fingerprint (tests); it also reaches hosted consoles, which needed `Hosted.env` to grow from 12 to 16 entries (an extra entry overflowed into `envbuf` and silently un-hid console 2).
- `engine/runtime/hosting.c`: `rt_exit` tells the air this console left, in wasm.
- `scripts/build-engine-web.sh`: `-sENVIRONMENT=web,worker`.

The test page, worker, COOP/COEP server, Playwright runner and the native reference script are in the spike's scratchpad, not the repo: `web/visit.html`, `web/worker.js`, `web/serve.mjs`, `tools/run.mjs`, `tools/native.sh`.

Toolchain note: the shared `.tools/emsdk` in the main checkout had its Emscripten JS libraries rewritten after its last good build (`src/lib/libcore.js` no longer parses), so this spike used the separate emsdk from the wasm spike. Reinstall `.tools` before the next build there.
