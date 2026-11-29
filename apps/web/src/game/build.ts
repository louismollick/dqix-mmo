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
 * visit builds (about 20-60 s, depending on cores).
 */
import { unzipSync, zipSync } from "fflate";
import { SMALL_DEVICE } from "../display";
import { SUPPORTED_ROM } from "../rom";
import { readFile, removeBuildsExcept, writeFile } from "../storage";
import type { RecompIn, RecompOut, RecompStep } from "./recomp-worker";
import type { Files, ToolIn, ToolOut } from "./tool-worker";

/** The game built from the player's ROM: the engine (JS glue + wasm) and the code taken out of the ROM. */
export interface GameBuild {
  glueUrl: string;
  wasm: Uint8Array<ArrayBuffer>;
  extract: ReadonlyMap<string, Uint8Array>;
  /** HD text's fonts (the toolchain bundle's fonts/), by file name; empty if they didn't download. */
  fonts: ReadonlyMap<string, Uint8Array>;
}

/** What a build is doing, and how much of it is done (0 to 1). */
export interface BuildProgress {
  text: string;
  done: number;
}

/** The toolchain bundle this site was built with (vite.config.ts). */
const VERSION = import.meta.env.VITE_TOOLCHAIN_VERSION;
const BASE = `/toolchain/${VERSION}`;
// rom.ts only accepts the ROM with this hash, so it names the player's ROM.
const BUILD = `${SUPPORTED_ROM.sha1}-${VERSION}`;

/**
 * The game for the player's ROM: from OPFS when this toolchain already built
 * it, otherwise built now (reporting progress) and stored.
 */
export async function loadGame(rom: Blob, onProgress: (p: BuildProgress) => void): Promise<GameBuild> {
  if (import.meta.env.DEV && new URLSearchParams(location.search).has("prebuilt")) return prebuilt();
  if (!VERSION) throw new Error("No toolchain bundle. Run scripts/build-toolchain-bundle.sh.");
  const [wasm, zip] = await Promise.all([
    readFile(`builds/${BUILD}/dqix.wasm`),
    readFile(`builds/${BUILD}/extract.zip`),
  ]);
  const fonts = loadFonts();
  if (wasm && zip)
    return {
      glueUrl: `${BASE}/dqix.js`,
      wasm,
      extract: new Map(Object.entries(unzipSync(zip))),
      fonts: await fonts,
    };

  const game = { ...(await build(rom, onProgress)), fonts: await fonts };
  onProgress({ text: "Saving it for next time", done: 1 });
  await removeBuildsExcept(BUILD);
  await writeFile(
    `builds/${BUILD}/extract.zip`,
    zipSync(Object.fromEntries(game.extract), { level: 0 }).slice(),
  );
  await writeFile(`builds/${BUILD}/dqix.wasm`, game.wasm); // last: its presence means the build is complete
  return game;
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
    return new Uint8Array(await r.arrayBuffer());
  };
  const [wasm, zip, fonts] = await Promise.all([get("dqix.wasm"), get("extract.zip"), loadFonts()]);
  return { glueUrl: "/@dev-engine/dqix.js", wasm, extract: new Map(Object.entries(unzipSync(zip))), fonts };
}

/** Phones and tablets have far less memory: build one file at a time there (see build). */
const LOW_MEMORY = SMALL_DEVICE;

// How far into the recompile each step ends (Pyodide timings on a desktop).
const RECOMP_DONE: Record<RecompStep, number> = { load: 0.12, extract: 0.19, build: 0.75, arm7: 1 };

/** HD text's fonts, from the bundle (the browser caches them). Without them the game's own letters are smoothed. */
async function loadFonts(): Promise<Map<string, Uint8Array>> {
  const names = ["main.ttf", "small.ttf", "labels.bin"];
  const got = await Promise.all(
    names.map((n) =>
      fetch(`${BASE}/fonts/${n}`)
        .then((r) => (r.ok ? r.arrayBuffer() : null))
        .catch(() => null),
    ),
  );
  return new Map(names.flatMap((n, i) => (got[i] ? [[n, new Uint8Array(got[i])] as const] : [])));
}

async function build(rom: Blob, onProgress: (p: BuildProgress) => void): Promise<Omit<GameBuild, "fonts">> {
  const clang = WebAssembly.compileStreaming(fetch(`${BASE}/clang.wasm`));
  const lld = WebAssembly.compileStreaming(fetch(`${BASE}/lld.wasm`));
  const sdkRes = await fetch(`${BASE}/sdk.zip`);
  if (!sdkRes.ok) throw new Error(`Couldn't download the toolchain (${sdkRes.status}).`);
  const sdk = unzipSync(new Uint8Array(await sdkRes.arrayBuffer()));
  const under = (prefix: string, mount: string): Files =>
    Object.fromEntries(
      Object.entries(sdk)
        .filter(([p]) => p.startsWith(prefix) && !p.endsWith("/"))
        .map(([p, b]) => [mount + p.slice(prefix.length), b]),
    );
  const cc1 = new TextDecoder().decode(sdk["cc1.txt"]).trim().split(/\s+/);

  let recomp = 0;
  let compiled = 0;
  let toCompile = 0;
  let clangReady = false;
  const report = () => {
    const text =
      recomp < 1
        ? "Recompiling the game's code from your ROM"
        : !clangReady
          ? "Downloading the compiler"
          : `Compiling the game (${compiled} of ${toCompile} files)`;
    onProgress({ text, done: 0.3 * recomp + 0.67 * (toCompile ? compiled / toCompile : 0) });
  };
  report();

  // Phones can't hold Pyodide (~600 MB) and a compiler per core (~210 MB each)
  // at once: there, compile only once the recompiler is gone, one file at a time.
  let recompiled = () => {};
  const recompGone = new Promise<void>((r) => (recompiled = r));
  const clangPool = (LOW_MEMORY ? recompGone : Promise.resolve())
    .then(() => clang)
    .then((m) => {
      clangReady = true;
      const workers = LOW_MEMORY ? 1 : Math.min(navigator.hardwareConcurrency || 4, 16);
      return toolPool(m, under("sysroot/", "/sysroot/"), workers);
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
      toCompile++;
      const job = {
        args: [...cc1, "-I", "/gen", "-o", "/out/x.o", "-x", "c", `/gen/${p}`],
        files: { ...headers, [`/gen/${p}`]: src },
        output: "/out/x.o",
      };
      objects.push(
        clangPool
          .then((pool) => pool.run(job, src.length))
          .then((o): [string, Uint8Array] => {
            compiled++;
            report();
            return [name, o];
          }),
      );
    }
  };

  const extract = new Map<string, Uint8Array>();
  const py = new Worker(new URL("./recomp-worker.ts", import.meta.url), { type: "module" });
  await new Promise<void>((resolve, reject) => {
    py.onerror = (e) => reject(new Error(`Recompiler: ${e.message}`));
    py.onmessage = ({ data }: MessageEvent<RecompOut>) => {
      if (data.t === "error") return reject(new Error(`Recompiler: ${data.message}`));
      recomp = RECOMP_DONE[data.step];
      if (data.step === "extract") for (const [p, b] of Object.entries(data.files)) extract.set(p, b);
      if (data.step === "build") compileAll("recomp", data.files);
      if (data.step === "arm7") compileAll("recomp7", data.files);
      report();
      if (data.step === "arm7") resolve();
    };
    py.postMessage({ rom, recomp: under("recomp/", ""), indexURL: `${BASE}/pyodide/` } satisfies RecompIn);
  }).finally(() => {
    py.terminate(); // frees Pyodide's memory before compiling (on phones) and before the game starts
    recompiled();
  });

  const objs = await Promise.all(objects).finally(() => clangPool.then((p) => p.close()));
  onProgress({ text: "Linking", done: 0.97 });
  const linker = toolPool(await lld, {}, 1);
  const files: Files = {
    ...under("link/", "/sdk/link/"),
    "/sdk/link.rsp": sdk["link.rsp"] ?? new Uint8Array(),
  };
  const inputs = objs.map(([name, o]) => {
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
  const wasm = await linker.run({ args, files, output: "/out/dqix.wasm" }, 0).finally(() => linker.close());
  return { glueUrl: `${BASE}/dqix.js`, wasm, extract };
}

/**
 * `size` workers running one WASI tool (tool-worker.ts). Queued runs go
 * biggest first, so the longest compiles don't end up last.
 */
function toolPool(module: WebAssembly.Module, shared: Files, size: number) {
  type Queued = { job: Omit<Extract<ToolIn, { t: "run" }>, "t">; size: number; done: (out: ToolOut) => void };
  const queue: Queued[] = [];
  const idle: Worker[] = [];
  const all: Worker[] = [];
  for (let i = 0; i < size; i++) {
    const w = new Worker(new URL("./tool-worker.ts", import.meta.url), { type: "module" });
    w.postMessage({ t: "init", module, shared } satisfies ToolIn);
    idle.push(w);
    all.push(w);
  }
  const pump = () => {
    queue.sort((a, b) => b.size - a.size);
    for (;;) {
      const worker = idle.at(-1);
      const item = queue[0];
      if (!worker || !item) return;
      idle.pop();
      queue.shift();
      worker.onmessage = ({ data }: MessageEvent<ToolOut>) => {
        idle.push(worker);
        item.done(data);
        pump();
      };
      worker.onerror = (e) => item.done({ ok: false, error: e.message });
      worker.postMessage({ t: "run", ...item.job } satisfies ToolIn);
    }
  };
  return {
    run(job: Queued["job"], size: number): Promise<Uint8Array<ArrayBuffer>> {
      return new Promise((resolve, reject) => {
        queue.push({
          job,
          size,
          done: (out) =>
            out.ok ? resolve(out.output) : reject(new Error(`${job.args.at(-1)}: ${out.error}`)),
        });
        pump();
      });
    },
    close: () => {
      for (const w of all) w.terminate();
    },
  };
}
