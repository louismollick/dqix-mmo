/**
 * Builds the game from the player's ROM, in this tab: the game's code can't
 * be hosted, so every player compiles their own. With the toolchain bundle
 * (scripts/build-toolchain-bundle.sh, served at /toolchain/<version>/):
 *
 *   1. recomp-worker: Pyodide runs the recompiler on the ROM -> C files
 *   2. a pool of tool-workers runs clang on each C file as it arrives -> objects
 *   3. one tool-worker runs lld: objects + the prebuilt runtime -> dqix.wasm
 *
 * The result is kept in OPFS per ROM and toolchain version, so only the first
 * visit builds (about 16 s on a 12-core desktop, 35 s on the phone path;
 * docs/spikes/first-build-time.md). The objects of step 2 are kept too, per
 * what made them (VITE_OBJECTS_KEY): when a new toolchain only changed what
 * the link reads (the runtime's .c files, most engine changes), the game is
 * linked again from them (step 3 alone) instead of built. While a build runs,
 * each object is kept as it's compiled (PARTIAL), so a build the page lost
 * partway (iOS reloads a tab it stopped in the background) picks up there.
 */
import { unzipSync, zipSync } from "fflate";
import { SMALL_DEVICE } from "../display";
import { SUPPORTED_ROM } from "../rom";
import { readBlob, readFile, removeBuild, removeExcept, removeFile, writeFile } from "../storage";
import { keepAwake } from "../wake";
import { progressBar } from "./progress";
import type { RecompIn, RecompOut } from "./recomp-worker";
import { newSiteLoaded, reloadForNewSite } from "./stale";
import { toolPool } from "./tool-pool";
import type { Files } from "./tool-worker";

/** The game built from the player's ROM: the engine (JS glue + wasm) and the code taken out of the ROM. */
export interface GameBuild {
  glueUrl: string;
  /** The engine's wasm, as a Blob (its stored file): the engine compiles it from there, and the page keeps no copy. */
  wasm: Blob;
  extract: ReadonlyMap<string, Uint8Array>;
  /** HD text's fonts (the toolchain bundle's fonts/), by file name; empty if they didn't download. */
  fonts: ReadonlyMap<string, Uint8Array>;
}

/** What a build is doing, and how much of the whole build is done (0 to 1). */
export interface BuildProgress {
  text: string;
  done: number;
}

/** The toolchain bundle this site was built with (vite.config.ts). */
const VERSION = import.meta.env.VITE_TOOLCHAIN_VERSION;
const BASE = `/toolchain/${VERSION}`;
// rom.ts only accepts the ROM with this hash, so it names the player's ROM. The code
// here that builds it is part of the key: changing how it compiles or links builds again.
const BUILD = `${SUPPORTED_ROM.sha1}-${VERSION}-${import.meta.env.VITE_BUILD_CODE_VERSION}`;
/** The objects a full build compiled, and the code it took out of the ROM: `obj/<name>.o` and `extract/<path>`. */
const OBJECTS_KEY = import.meta.env.VITE_OBJECTS_KEY;
const OBJECTS = `${SUPPORTED_ROM.sha1}-${OBJECTS_KEY}.zip`;
/** builds/<PARTIAL>/<recomp or recomp7>/<file>.o: the objects of a build not done yet (saving it deletes them). */
const PARTIAL = `${BUILD}.partial`;

/** A wasm file, not an empty or cut-off one (iOS has stored files empty without an error). */
const isWasm = (b: Uint8Array) =>
  b.length > 8 && b[0] === 0 && b[1] === 0x61 && b[2] === 0x73 && b[3] === 0x6d;
/** isWasm for a stored file, from its first bytes. */
const isWasmFile = async (f: Blob) => f.size > 8 && isWasm(new Uint8Array(await f.slice(0, 9).arrayBuffer()));

/**
 * The game for the player's ROM: from OPFS when this toolchain already built
 * it (`stored`: storedGame(), started early by the caller), otherwise linked
 * again from the objects an earlier build kept (relink), otherwise built now
 * (reporting progress); then stored.
 */
export async function loadGame(
  rom: Blob,
  onProgress: (p: BuildProgress) => void,
  stored = storedGame(),
): Promise<GameBuild> {
  const game = await stored;
  if (game) {
    newSiteLoaded(); // (this tab has a game: a later deploy may reload it again)
    return game;
  }
  const fonts = loadFonts();
  const made = (await relink(onProgress)) ?? (await build(rom, onProgress));
  newSiteLoaded(); // (only once there's a game: a new site whose worker fails too shows its error, not a loop)
  onProgress({ text: "Saving it for next time", done: 0.99 });
  // Older builds and objects go first (they're big: room for the new ones); a relink already read its objects.
  await removeExcept("builds", BUILD, PARTIAL).catch(warn("removing older builds"));
  await removeExcept("objects", OBJECTS).catch(warn("removing older objects"));
  await writeFile(
    `builds/${BUILD}/extract.zip`,
    zipSync(Object.fromEntries(made.extract), { level: 0 }).slice(),
  );
  await writeFile(`builds/${BUILD}/dqix.wasm`, made.wasm); // last: its presence means the build is complete
  await removeBuild(PARTIAL).catch(warn("removing the build's objects"));
  // The objects for the next relink, written while the game starts (not awaited): not
  // needed to play, so a failure (storage full, another tab) only means a rebuild later.
  const objects = made.objects;
  if (objects && OBJECTS_KEY)
    setTimeout(() => {
      const zip: Record<string, Uint8Array> = {};
      for (const [name, o] of objects) zip[`obj/${name}`] = o;
      for (const [path, b] of made.extract) zip[`extract/${path}`] = b;
      writeFile(`objects/${OBJECTS}`, zipSync(zip, { level: 0 }).slice()).catch(warn("keeping the objects"));
    });
  // The stored file, so neither the page nor the browser keeps a copy in memory (unless it didn't store whole).
  const kept = await readBlob(`builds/${BUILD}/dqix.wasm`);
  const wasm = kept?.size === made.wasm.length ? kept : new Blob([made.wasm]);
  return { glueUrl: made.glueUrl, wasm, extract: made.extract, fonts: await fonts };
}

const warn = (what: string) => (e: unknown) => console.warn(`[build] ${what}:`, e);

/** A game made now: built from the ROM (with the objects it compiled) or linked again from kept ones. */
type Made = Omit<GameBuild, "fonts" | "wasm"> & { wasm: Uint8Array<ArrayBuffer>; objects?: Objects };
/** Compiled objects by name (`recomp/<file>`, `recomp7/<file>`). */
type Objects = [string, Uint8Array][];

/**
 * The game linked from the objects a full build kept, when they were made
 * the way this site makes them (OBJECTS_KEY), with this bundle's runtime:
 * a download of the linker and the sdk, and a link, instead of a build. Null
 * when there are none, or when anything goes wrong (they're deleted then,
 * and the caller builds from the ROM).
 */
async function relink(onProgress: (p: BuildProgress) => void): Promise<Made | null> {
  if (!OBJECTS_KEY) return null;
  const t0 = performance.now();
  let downloaded = false;
  try {
    const kept = await readFile(`objects/${OBJECTS}`);
    if (!kept) return null;
    onProgress({ text: "Updating the game", done: 0.3 });
    const lld = compileTool("lld");
    lld.catch(() => {}); // (awaited below)
    const sdk = await fetchSdk((p) => p === "link.rsp" || p.startsWith("link/"));
    const linker = await lld;
    downloaded = true;
    const objects: Objects = [];
    const extract = new Map<string, Uint8Array>();
    for (const [p, b] of Object.entries(unzipSync(kept))) {
      if (p.startsWith("obj/")) objects.push([p.slice(4), b]);
      else if (p.startsWith("extract/")) extract.set(p.slice(8), b);
    }
    if (!objects.length || !extract.size) throw new Error("the kept objects are incomplete");
    const fetched = (performance.now() - t0) / 1000;
    onProgress({ text: "Updating the game", done: 0.7 });
    const wasm = await link(linker, sdk, objects);
    const s = (t: number) => Math.round(t * 1000) / 1000;
    console.info(
      `[build] ${JSON.stringify({ relink: s((performance.now() - t0) / 1000), fetched: s(fetched) })}`,
    );
    return { glueUrl: `${BASE}/dqix.js`, wasm, extract };
  } catch (e) {
    warn("linking the kept objects failed, building from the ROM")(e);
    // (not for a download that failed, offline: they're still good for the next visit)
    if (downloaded) await removeFile(`objects/${OBJECTS}`).catch(() => {});
    return null;
  }
}

/** One of the bundle's tools, compiled (the browser caches the download). */
const compileTool = (name: "clang" | "lld") => WebAssembly.compileStreaming(fetch(`${BASE}/${name}.wasm`));

/** The bundle's sdk.zip, unpacked: only the files `want` takes (paths in the zip). */
async function fetchSdk(want: (path: string) => boolean = () => true): Promise<Files> {
  const r = await fetch(`${BASE}/sdk.zip`);
  if (!r.ok) throw new Error(`Couldn't download the toolchain (${r.status}).`);
  return unzipSync(new Uint8Array(await r.arrayBuffer()), { filter: (f) => want(f.name) });
}

/** The sdk files under `prefix`, at `mount` instead (directories left out). */
const under = (sdk: Files, prefix: string, mount: string): Files =>
  Object.fromEntries(
    Object.entries(sdk)
      .filter(([p]) => p.startsWith(prefix) && !p.endsWith("/"))
      .map(([p, b]) => [mount + p.slice(prefix.length), b]),
  );

/**
 * Links the game's objects with the bundle's runtime into dqix.wasm: the last
 * step of a build, and all of a relink, so both link the same way.
 */
async function link(lld: WebAssembly.Module, sdk: Files, objects: Objects): Promise<Uint8Array<ArrayBuffer>> {
  const linker = toolPool(lld, {}, 1, () => compileTool("lld"));
  const files: Files = {
    ...under(sdk, "link/", "/sdk/link/"),
    "/sdk/link.rsp": sdk["link.rsp"] ?? new Uint8Array(),
  };
  const inputs = objects.map(([name, o]) => {
    files[`/obj/${name}.o`] = o;
    return `/obj/${name}.o`;
  });
  // the order emcc links them in (build.mk): ARM9 code, ARM7 code, then the runtime
  inputs.sort();
  const args = [
    "-flavor",
    "wasm",
    "@/sdk/link.rsp",
    ...inputs,
    "/sdk/link/runtime.o",
    "/sdk/link/web_export.o",
  ];
  return await linker
    .run({ runs: [args], files, output: "/out/dqix.wasm" }, 0, "Linking")
    .finally(() => linker.close());
}

/**
 * The game this toolchain already built for the player's ROM, read from OPFS
 * (it doesn't need the ROM: there's one, SUPPORTED_ROM), or null when it
 * hasn't built it yet. Throws when this site can't run a game at all.
 */
export async function storedGame(): Promise<GameBuild | null> {
  if (import.meta.env.DEV && new URLSearchParams(location.search).has("prebuilt")) return prebuilt();
  if (!VERSION) throw new Error("No toolchain bundle. Run scripts/build-toolchain-bundle.sh.");
  // (before the game this browser kept: it was built from that older bundle too)
  if (import.meta.env.VITE_ENGINE_STALE) throw new Error(import.meta.env.VITE_ENGINE_STALE);
  const fonts = loadFonts(); // (alongside: never fails, and when there's no build yet it's only fetched again)
  const [wasm, zip] = await Promise.all([
    readBlob(`builds/${BUILD}/dqix.wasm`),
    readFile(`builds/${BUILD}/extract.zip`),
  ]);
  if (!wasm || !zip || !(await isWasmFile(wasm))) return null;
  return {
    glueUrl: `${BASE}/dqix.js`,
    wasm,
    extract: new Map(Object.entries(unzipSync(zip))),
    fonts: await fonts,
  };
}

/**
 * Dev only (e2e scripts, ?prebuilt): the engine scripts/build-engine-web.sh
 * built natively, as the Vite dev server serves it (vite.config.ts
 * devEngine), instead of building it in this tab.
 */
async function prebuilt(): Promise<GameBuild> {
  const get = async (name: string) => {
    const r = await fetch(`/@dev-engine/${name}`);
    if (!r.ok) throw new Error(`No prebuilt engine (${name}): run scripts/build-engine-web.sh rom.nds`);
    return r.blob();
  };
  const [wasm, zip, fonts] = await Promise.all([get("dqix.wasm"), get("extract.zip"), loadFonts()]);
  const extract = new Map(Object.entries(unzipSync(new Uint8Array(await zip.arrayBuffer()))));
  return { glueUrl: "/@dev-engine/dqix.js", wasm, extract, fonts };
}

/** Phones and tablets have far less memory: fewer compilers there, after the recompiler (see build). */
const LOW_MEMORY = SMALL_DEVICE;
/**
 * Compilers at once there. Chrome on the phone path, renderer peak: 1.22 GB
 * with 1 (111 s), 1.31 GB with 2 (35 s), 1.44-1.54 GB with 3 (27 s);
 * docs/spikes/first-build-time.md. After a failed run (Safari 27 on iPhones),
 * the pool goes on with 1 (tool-pool.ts).
 * iPhones and iPads (all WebKit) run one: in Safari 27.2 on an iPhone 13 Pro,
 * clang's code generation run beside another compile ran about 70x slower
 * (the 8 biggest files: 235 s with 2, 34 s with 1; the whole compile 425 s
 * with 2, 133 s with 1), and two side by side each ran at about 60% anyway.
 */
const IOS =
  /iPhone|iPad/.test(navigator.userAgent) ||
  (navigator.maxTouchPoints > 1 && /Macintosh/.test(navigator.userAgent));
const PHONE_COMPILERS = IOS ? 1 : Math.min(2, navigator.hardwareConcurrency || 2);

/** HD text's fonts, from the bundle (the browser caches them). Without them the game's own letters are smoothed. */
async function loadFonts(): Promise<Map<string, Uint8Array>> {
  const names = ["main.ttf", "small.ttf", "labels.bin"];
  const got = await Promise.all(names.map(loadFont));
  return new Map(names.flatMap((n, i) => (got[i] ? [[n, got[i]] as const] : [])));
}

/** One file of the bundle's fonts/ dir (a language file's font too, language.ts), or null when it isn't there. */
export async function loadFont(name: string): Promise<Uint8Array | null> {
  try {
    const r = await fetch(`${BASE}/fonts/${name}`);
    return r.ok ? new Uint8Array(await r.arrayBuffer()) : null;
  } catch {
    return null;
  }
}

async function build(rom: Blob, onProgress: (p: BuildProgress) => void): Promise<Made> {
  // When each phase ended (s), logged as one line at the end (e2e/build-time.ts reads it)
  const t0 = performance.now();
  const timings: Record<string, number> = {};
  const mark = (phase: string) => {
    timings[phase] ??= Math.round(performance.now() - t0) / 1000;
  };
  // The bar's phases, with their usual times on a 12-core desktop (e2e/build-time.ts).
  // Compiling: 8.8 s with 12 compilers, 27 s with 2 (the phone path). Phones also
  // recompile ARM7 after ARM9 (2.2 s more), not alongside.
  const compilers = LOW_MEMORY ? PHONE_COMPILERS : Math.min(navigator.hardwareConcurrency || 4, 16);
  const bar = progressBar([
    { name: "download", secs: 1, download: true }, // the sdk and Pyodide
    { name: "extract", secs: 0.6 },
    { name: "recompile", secs: LOW_MEMORY ? 6.9 : 4.7 },
    { name: "clang", secs: 0, download: true }, // usually here by then; on a slow connection, not yet
    { name: "compile", secs: 5 + 44 / compilers },
    { name: "link", secs: 0.3 },
  ]);
  let ended = false; // done or failed: no more progress over the next page
  let toCompile = 0; // bytes of C
  let reused = 0; // objects an earlier try of this build compiled
  const keeping: Promise<void>[] = []; // their writes, done before linking (a failed link or the saved build deletes them)
  let compiled = 0;
  const report = () => {
    if (ended) return;
    const text = {
      download: "Downloading the recompiler",
      extract: "Recompiling the game's code",
      recompile: "Recompiling the game's code",
      clang: "Downloading the compiler",
      compile: "Compiling the game",
      link: "Linking",
    }[bar.phase];
    // (up to 99%: the last is saving it, after this)
    onProgress({
      text,
      done: 0.99 * bar.at(bar.phase === "compile" && toCompile ? compiled / toCompile : undefined),
    });
  };
  report();
  const ticker = setInterval(report, 250); // the bar moves between steps too
  const awake = keepAwake();
  try {
    // Downloads in the order they're needed, so on a slow connection each comes
    // sooner: the sdk (the recompiler's files), Pyodide, then clang, then lld.
    let pyodideLoaded = () => {};
    const clang = new Promise<void>((r) => (pyodideLoaded = r))
      .then(() => compileTool("clang"))
      .finally(() => mark("clang-ready"));
    const lld = clang.then(() => compileTool("lld")).finally(() => mark("lld-ready"));
    lld.catch(() => {}); // (awaited only at the end: a failure is reported there, not as unhandled)
    const sdk = await fetchSdk();
    const cc1 = new TextDecoder().decode(sdk["cc1.txt"]).trim().split(/\s+/);

    // Phones can't hold Pyodide (~600 MB) and a compiler per core (~210 MB each)
    // at once: there, compile only once the recompiler is gone, PHONE_COMPILERS at a time.
    let recompiled = () => {};
    const recompGone = new Promise<void>((r) => (recompiled = r));
    const clangPool = (LOW_MEMORY ? recompGone : Promise.resolve())
      .then(() => clang)
      .then((m) => {
        return toolPool(m, under(sdk, "sysroot/", "/sysroot/"), compilers, () => compileTool("clang"));
      });
    // Compiles each generated C file of a step (dir: recomp or recomp7) as soon as it is written
    const objects: Promise<[string, Uint8Array]>[] = [];
    const compileAll = (dir: string, files: Files) => {
      const headers = Object.fromEntries(
        Object.entries(files)
          .filter(([p]) => p.endsWith(".h"))
          .map(([p, b]) => [`/gen/${p}`, b]),
      );
      for (const [p, src] of Object.entries(files)) {
        if (!p.endsWith(".c")) continue;
        const name = `${dir}/${p.slice(0, -2)}`;
        toCompile += src.length;
        // Two runs: optimized at -O1 to bitcode, then -O0's code generation, 23% less
        // compiling than -O1's for the same game speed (the browser optimizes the wasm
        // itself) and the same frames; the wasm is 22% bigger.
        const toBitcode = cc1.map((a) => (a === "-emit-obj" ? "-emit-llvm-bc" : a));
        const job = {
          runs: [
            [...toBitcode, "-I", "/gen", "-o", "/out/x.bc", "-x", "c", `/gen/${p}`],
            [...cc1.map((a) => (a === "-O1" ? "-O0" : a)), "-o", "/out/x.o", "-x", "ir", "/out/x.bc"],
          ],
          files: { ...headers, [`/gen/${p}`]: src },
          output: "/out/x.o",
        };
        const kept = `builds/${PARTIAL}/${name}.o` as const;
        // (on phones, read once the recompiler is gone, like the compiles: memory)
        const object = (LOW_MEMORY ? recompGone : Promise.resolve())
          .then(() => readFile(kept))
          .catch(() => null)
          .then(async (o) => {
            if (o && WebAssembly.validate(o)) {
              reused++;
              return o;
            }
            // The dispatch tables (dispatch_table.c, dispatch7_table.c) go last: on an
            // iPhone, every code generation after dispatch_table.c's ran 50x slower for a
            // minute or two (Safari seems to recompile part of clang then), unless it was last.
            const made = await (await clangPool).run(job, p.startsWith("dispatch") ? 0 : src.length);
            // for a later try only: the build goes on without it
            keeping.push(writeFile(kept, made).catch(() => {}));
            return made;
          })
          .then((o): [string, Uint8Array] => {
            compiled += src.length;
            report();
            return [name, o];
          });
        object.catch(() => {}); // (awaited together once the recompiler is done)
        objects.push(object);
      }
    };

    // ARM9's code (build.py, the long one) and ARM7's (arm7.py) in two Pyodides side by
    // side on desktops: arm7.py ran after build.py, alongside the compilers. Phones
    // can't hold two Pyodides: one, both steps in turn.
    const extract = new Map<string, Uint8Array>();
    const workers: Worker[] = [];
    const recompile = (steps: RecompIn["steps"]) =>
      new Promise<void>((resolve, reject) => {
        const py = new Worker(new URL("./recomp-worker.ts", import.meta.url), { type: "module" });
        workers.push(py);
        // (errors in it come as messages: this is its script not loading, a deploy since the tab opened)
        py.onerror = (e) => reloadForNewSite(e) || reject(new Error(`Recompiler: ${e.message}`));
        py.onmessage = ({ data }: MessageEvent<RecompOut>) => {
          if (data.t === "error") return reject(new Error(`Recompiler: ${data.message}`));
          mark(`py-${data.step}`);
          if (data.step === "load") {
            pyodideLoaded();
            bar.enter("extract");
          }
          if (data.step === "extract") bar.enter("recompile");
          // (both extract the same: ARM9's is kept)
          if (data.step === "extract" && steps.includes("build"))
            for (const [p, b] of Object.entries(data.files)) extract.set(p, b);
          if (data.step === "build") compileAll("recomp", data.files);
          if (data.step === "arm7") compileAll("recomp7", data.files);
          report();
          if (data.step === steps.at(-1)) {
            py.terminate(); // frees Pyodide's memory before compiling (on phones) and before the game starts
            resolve();
          }
        };
        py.postMessage({
          rom,
          recomp: under(sdk, "recomp/", ""),
          indexURL: `${BASE}/pyodide/`,
          steps,
        } satisfies RecompIn);
      });
    await Promise.all(
      LOW_MEMORY ? [recompile(["build", "arm7"])] : [recompile(["build"]), recompile(["arm7"])],
    )
      .then(() => {
        bar.enter("clang");
        report();
        clangPool
          .then(() => {
            bar.enter("compile");
            report();
          })
          .catch(() => {}); // (a failure is reported where the objects are awaited)
      })
      .finally(() => {
        for (const w of workers) w.terminate();
        recompiled();
      })
      .catch((e) => {
        clangPool.then((p) => p.close()).catch(() => {});
        throw e;
      });

    const objs = await Promise.all(objects).finally(() => clangPool.then((p) => p.close()));
    mark("compiled");
    await Promise.all(keeping);
    if (reused) console.info(`[build] ${reused} of ${objs.length} files compiled on an earlier try`);
    bar.enter("link");
    report();
    const wasm = await link(await lld, sdk, objs).catch(async (e) => {
      // (a kept object that's wrong after all, say: the next try compiles them all again)
      if (reused) await removeBuild(PARTIAL).catch(() => {});
      throw e;
    });
    mark("linked");
    console.info(`[build] ${JSON.stringify(timings)}`);
    return { glueUrl: `${BASE}/dqix.js`, wasm, extract, objects: objs };
  } finally {
    ended = true;
    clearInterval(ticker);
    awake();
  }
}
