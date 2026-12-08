/**
 * How the page makes the game's objects from the ROM, beyond the toolchain
 * bundle's files: the recompiler's runs (recomp-worker.ts) and clang's two
 * runs per generated C file (build.ts, run by tool-worker.ts). vite.config.ts keys
 * the objects a browser keeps on objectsRecipe(), the bundle's
 * objects-version and the two workers' code. So an edit to the rest of the
 * build code that leaves these commands as they are (a comment, the progress
 * bar, the order of the compiles) relinks a returning player's game (0.6 s),
 * and one that changes them builds it again.
 */
import type { ToolJob } from "./tool-pool";
import type { Files } from "./tool-worker";

/** The recompiler's flags (the bundle's recomp/args.json, from web-env.sh). */
export interface RecompArgs {
  arm9: string[];
  arm7: string[];
}

export type RecompStepName = "extract" | "build" | "arm7";

/**
 * The recompiler's runs, each `python <argv>` in /recomp with the ROM at
 * /rom/rom.nds: the same steps as scripts/build-engine-web.sh. `out`: the
 * directory whose files are the step's output.
 */
export function recompRuns(args: RecompArgs): { step: RecompStepName; out: string; argv: string[] }[] {
  const io = (out: string) => ["--extract", "/b/extract", "--out", out];
  return [
    { step: "extract", out: "/b/extract", argv: ["tools/extract_rom.py", "/rom/rom.nds", "/b/extract"] },
    { step: "build", out: "/b/recomp", argv: ["recomp/build.py", ...io("/b/recomp"), ...args.arm9] },
    { step: "arm7", out: "/b/recomp7", argv: ["recomp/arm7.py", ...io("/b/recomp7"), ...args.arm7] },
  ];
}

/** The bundle's cc1.txt (the clang -cc1 line emcc uses for generated C), as arguments. */
export const parseCc1 = (cc1: Uint8Array): string[] => new TextDecoder().decode(cc1).trim().split(/\s+/);

/**
 * clang's job for one generated C file (`path`, relative to the recompiler's
 * output, with that step's `headers` by the same paths). Two runs: optimized
 * at -O1 to bitcode, then -O0's code generation, 23% less compiling than
 * -O1's for the same game speed (the browser optimizes the wasm itself) and
 * the same frames; the wasm is 22% bigger.
 */
export function compileJob(cc1: string[], path: string, src: Uint8Array, headers: Files): ToolJob {
  const toBitcode = cc1.map((a) => (a === "-emit-obj" ? "-emit-llvm-bc" : a));
  const gen: Files = {};
  for (const [p, b] of Object.entries(headers)) gen[`/gen/${p}`] = b;
  return {
    runs: [
      [...toBitcode, "-I", "/gen", "-o", "/out/x.bc", "-x", "c", `/gen/${path}`],
      [...cc1.map((a) => (a === "-O1" ? "-O0" : a)), "-o", "/out/x.o", "-x", "ir", "/out/x.bc"],
    ],
    files: { ...gen, [`/gen/${path}`]: src },
    output: "/out/x.o",
  };
}

/**
 * Every command that makes the objects, for this bundle's cc1.txt and
 * recomp/args.json: the recompiler's runs, and clang's job for a sample file
 * (only its path and its headers' paths differ between files: their
 * contents come from the ROM and the recompiler, keyed by objects-version).
 */
export function objectsRecipe(cc1: Uint8Array, recompArgs: RecompArgs): string {
  const job = compileJob(parseCc1(cc1), "f.c", new Uint8Array(), { "f.h": new Uint8Array() });
  return recipeOf(recompRuns(recompArgs), job);
}

/** The commands as text, files by path (their contents left out). */
export function recipeOf(recomp: ReturnType<typeof recompRuns>, job: ToolJob): string {
  return JSON.stringify({
    recomp,
    clang: { runs: job.runs, files: Object.keys(job.files).sort(), output: job.output },
  });
}
