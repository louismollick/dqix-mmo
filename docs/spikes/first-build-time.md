# Spike: a faster first build (ROM dropped -> playable)

**Verdict: a third less time on a desktop (23-24 s -> 15.5-16 s) and 3.3x
less on the phone path (115 s -> 35 s), with less peak memory on desktops.**
All of it on the toolchain side; nothing from the ROM is served. In order of
effect:

1. phones compile with 2 compilers instead of 1, each in a fresh worker per
   file (a finished compile's memory is freed with its worker instead of
   piling up until it's collected): about the same peak memory as before;
2. a clang.wasm built for speed (ours, `scripts/build-clang-wasi.sh`) instead
   of cppstudio's, which is built for size: 1.5x faster compiling, identical
   objects;
3. each file compiled in two runs (optimize at -O1 to bitcode, then -O0's
   code generation): 23% less compiling, same game speed and frames;
4. downloads in the order they're needed (sdk, Pyodide, clang, lld): on a
   slow connection the recompiler starts 13 s sooner;
5. the toolchain stored brotli'd at quality 11 and sent as it is: about 28 MB
   in all instead of 30 (the CDN's on-the-fly brotli), with the 35% bigger clang.

Measured with `apps/web/e2e/build-time.ts` (headless Chrome 158, a fresh
profile, the dev server) on a 12-core Apple Silicon Mac. "Phone" is the app's
phone path in desktop Chrome (an iPhone user agent: Pyodide first, then the
compilers), so it has a Mac's speed per core, not a phone's: real phones are
slower per core; the ratios carry over. No real device was available.

## Where the time went (before)

| phase (desktop, 12 compilers)                 | ends at      |
| --------------------------------------------- | ------------ |
| ROM read, checked (SHA-1), stored in OPFS     | 0.5 s        |
| Pyodide loaded                                | 1.6 s        |
| extract_rom.py                                | 2.1 s        |
| build.py (ARM9 C, all of it at once)          | 6.5 s        |
| arm7.py                                       | 10.1 s       |
| clang: 69 files, 182 s of CPU over 12 workers | 21.7 s       |
| lld, then the game's first frame              | 22.0, +0.2 s |

- Compiling is most of it: 182 s of clang CPU, all cores busy from 6.5 s on.
- clang.wasm (cppstudio's clang22) runs 3.9x slower than native clang on the
  same file (4.5 s vs 1.16 s, steady state in Node 24, not V8's tiering):
  it is built with -Oz and `wasm-opt -Oz`. Built with -O2 (and `wasm-opt -O2`):
  2.97 s, same object code (only the `producers` version string differs).
- Inside clang (native, the biggest file): code generation 49% (instruction
  selection alone 31%), the optimizer 37%, parsing 10%. Parsing the shared
  headers (`funcs.h`, 470 KB) is 7% of all compiling.
- Phones compiled one file at a time after the recompiler (memory): 111-115 s.
- Downloads: about 30 MB (production, compressed by the CDN on the fly):
  clang 13.3 MB, lld 7.6, Pyodide 6.3, sdk 2.8. All started at once, so on a
  slow connection Pyodide (needed first) shared the line with 21 MB it didn't
  need yet: at 25 Mbit/s (dev server, uncompressed) Pyodide was ready at 15.2 s.

## What was tried

| idea                                                        | result                                                                                                                                                                   |
| ----------------------------------------------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------ |
| clang.wasm built -O2 (+ `wasm-opt -O2`)                     | **kept**: 1.5x faster per file (4.5 -> 2.97 s), identical objects. Download 13.5 MB brotli vs 9.9 (raw 60 MB vs 36).                                                     |
| `wasm-opt -O3` on cppstudio's -Oz binary                    | dead end: binaryen can't keep its exnref types without GC types, and the output doesn't load (`--all-features`: Node can't load it).                                     |
| YoWASP's clang 22 (npm)                                     | slower: 9.3 s for the same file (a component-model build with every target).                                                                                             |
| optimize at -O1, code generation at -O0 (two runs per file) | **kept**: 19% less native, 21% less in clang.wasm, 23% less in the browser. Same screen digests over 3600 frames, 293 vs 297 fps; wasm 23.5 MB vs 19.3.                  |
| fast-isel at -O1                                            | 14% less (native), against 19% for the two runs.                                                                                                                         |
| all -O0                                                     | 3.2x faster to compile, but no inlining or registers: not tried for game speed.                                                                                          |
| a precompiled `funcs.h`                                     | nothing (37.2 s vs 35.9 s natively, noise).                                                                                                                              |
| phones: 3, 4, 6 compilers (after the recompiler)            | with cppstudio's clang, reused workers: 1.24 GB (1) -> 1.36 (3) -> 1.53 (4) -> 1.82 (6). With the faster clang, memory piled up (1.7 GB with 2 or 3): see fresh workers. |
| a fresh worker per compile                                  | **kept**: phone path 1.73 -> 1.31 GB with 2 compilers; desktop 3.5 -> 2.5 GB, 5% slower.                                                                                 |
| downloads in order of need                                  | **kept**: Pyodide ready at 7.3 s instead of 15.2 s at 25 Mbit/s.                                                                                                         |
| brotli -q 11, stored and sent as is                         | **kept**: lld 5.7 MB (CDN: 7.6), Pyodide 2.8 (3.5), cppstudio's clang would be 9.9 (13.3); ours is 13.5.                                                                 |
| storing the ROM in OPFS alongside the build, not before     | kept (small: 256 MB written while Pyodide loads).                                                                                                                        |
| start compiling before build.py ends                        | not possible without changing the recompiler: it translates everything in memory first (new entry points turn up while translating).                                     |
| build.py faster                                             | its time is decoding instructions (`insn.py`); a cache might save 25% of it (about 1 s). Not done.                                                                       |

## After

`main` against this change, one after the other, same machine and load
(`e2e/build-time.ts`; game speed: the build booted unpaced, 3600 frames from
power-on through the opening movie to the title, Classic):

| run                                   | before                            | after                         |
| ------------------------------------- | --------------------------------- | ----------------------------- |
| desktop, 12 compilers                 | 24.4 s, 23.1 s                    | **16.0 s, 15.5 s**            |
| desktop: renderer peak                | 2.80-2.86 GB                      | 2.22-2.49 GB                  |
| desktop: recompiled / compiled        | 10.3 s / 23.8 s                   | 9.9 s / 15.5 s                |
| phone path (2 compilers; was 1)       | 114.8 s                           | **35.0 s**                    |
| phone path: renderer peak             | 1.02 GB (1.01-1.24 in other runs) | 1.30 GB (1.31 in others)      |
| phone path, 25 Mbit/s, 60 ms          | 135.4 s (Pyodide at 17.8 s)       | **43.5 s** (Pyodide at 4.7 s) |
| the game: frames per second (unpaced) | 335                               | 330, 335                      |
| the game: first frame after loading   | 116-118 ms                        | 121-129 ms                    |
| the game's wasm                       | 19.3 MB                           | 23.5 MB                       |

- The screen digests differ between the two columns because the bundles'
  runtimes do (`main`'s local bundle predates recent engine commits). With the
  same runtime, the two-run compile gives the same digests as one run
  (`f8e062e7` both), and the two clangs give identical objects for all 69
  files (only the `producers` version string differs).
- The slow-connection rows are on the dev server: before, everything
  uncompressed (about 70 MB); after, brotli'd (about 28 MB).
- Phone path, compilers at once (fresh workers, our clang, two runs per file):
  2: 35 s, 1.31 GB; 3: 27 s, 1.44-1.54 GB. Reused workers: 2 or 3, 1.6-1.7 GB.
- Desktop, fresh workers against reused: about 0.7 s slower (5%), 1 GB less
  peak (2.5 GB vs 3.5 GB with our faster clang).

## Not done

- A phone's own numbers: no device was available. Real phones are slower per
  core than this Mac, so their times are longer; the speedups should hold. The
  phone path's peak went from 1.0-1.2 GB to 1.3 GB in Chrome: if iOS kills the
  tab while compiling, `PHONE_COMPILERS = 1` in `game/build.ts` keeps the other
  gains.
- The recompiler (Pyodide, about 10 s on a desktop) is now most of a
  desktop's wait: compiling can't start before build.py ends (6 s), since it
  translates everything before writing a file. Making build.py emit files as
  it goes, or decode faster, is the next lever there.
- -O3 or LTO for clang.wasm (stopped partway for machine load).
- lld stays cppstudio's (-Oz): linking is 0.3 s.

## Later: why "Recompiling" took longer than "Compiling"

The loading screen said "Recompiling" for 10 s and "Compiling" for 6 s, but
compiling took longer: on a desktop, ARM9's C compiles on every core as soon
as build.py ends (6.1 s), while arm7.py still runs (to 10.3 s, against 12
compilers for the CPU: 2.2 s alone, 4 s then). By the time the screen said
"Compiling", 12 of 69 files were done. build.py itself is 3.2 s of Python
natively (CPython 3.13) and about 4.5 s in Pyodide; it decodes each
instruction once already (cProfile), so it has no cheap fix.

Now arm7.py runs in a second Pyodide alongside build.py (desktops only:
phones can't hold two), and its C compiles on the cores build.py leaves idle.
Three runs each, one after the other, on a busy machine (other work running):

| desktop, 12 compilers (runs 1, 2, 3) | arm7.py after build.py | alongside              |
| ------------------------------------ | ---------------------- | ---------------------- |
| recompiler done                      | 11.8, 10.0, 10.3 s     | **9.2, 6.7, 6.8 s**    |
| total                                | 23.9, 16.5, 17.2 s     | **23.6, 16.1, 16.6 s** |
| renderer peak                        | 1.65, 2.43, 2.23 GB    | 1.98, 2.02, 2.06 GB    |

The same dqix.wasm either way (SHA-256). The phone path is as before (one
Pyodide, both steps): 35.9 s, 1.23 GB.

The bar is one percentage for the whole build (game/progress.ts): each phase
gets the share of its usual time, and the bar moves with time inside a phase
(or with the C compiled, when that's further), so it doesn't sit still while
build.py runs.
