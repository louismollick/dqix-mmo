/**
 * Builds the game from the operator's ROM on this machine, as each player's
 * browser does from theirs: the image carries the engine's source only, never
 * anything from the game (docs/adr/0006-server-shadow.md). Built once per
 * engine version into `${data}/builds/<version>`, again when the ROM changes
 * (a stamp). Several shadows can share `data` (the operator's slots, README
 * "Hosting the shadow"), each running its own engine's build; the deploy
 * script deletes the builds no running slot uses. Without slots (`prune`),
 * the older ones go here.
 *
 * The shadow's build: direct RAM access in the generated code
 * (RECOMP_FAST_MEM, runtime/cpu.h), no TLS (the relay isn't used), headless;
 * and the game as a library next to it (dqixcore.so), which a Visit's other
 * consoles run from (engine/runtime/session.c, one copy each).
 */
import { existsSync, mkdirSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from "node:fs";
import { cpus } from "node:os";
import { join, resolve } from "node:path";
import { engineVersion } from "./engine-version";

export interface Built {
  /** The engine binary. */
  bin: string;
  /** The game's code taken out of the ROM (its second argument). */
  extract: string;
}

function run(cmd: string[], cwd: string, log: (line: string) => void): void {
  log(`$ ${cmd.join(" ")}`);
  const r = Bun.spawnSync(cmd, { cwd, stdout: "pipe", stderr: "pipe" });
  if (r.exitCode !== 0)
    throw new Error(
      `${cmd[0]} failed (${r.exitCode}):\n${r.stdout.toString()}${r.stderr.toString().slice(-4000)}`,
    );
}

/**
 * @param engine the engine's source (the repo's engine/)
 * @param version the engine's version (engine-version.ts): a new one builds again
 */
export function buildGame(opts: {
  rom: string;
  engine: string;
  data: string;
  version: string;
  /** Delete the builds of other engine versions (no slots: nothing else runs them). */
  prune?: boolean;
  python?: string;
  log?: (line: string) => void;
}): Built {
  const log = opts.log ?? ((l) => console.log(l));
  const builds = join(opts.data, "builds");
  const out = join(builds, opts.version);
  if (opts.prune && existsSync(builds))
    for (const v of readdirSync(builds))
      if (v !== opts.version) rmSync(join(builds, v), { recursive: true, force: true });
  const built: Built = { bin: join(out, "dqix"), extract: join(out, "extract") };
  const rom = statSync(opts.rom);
  const stamp = `${rom.size} ${rom.mtimeMs} ${opts.version} ${process.arch}`;
  const stampFile = join(out, "stamp");
  if (existsSync(built.bin) && existsSync(stampFile) && readFileSync(stampFile, "utf8") === stamp)
    return built;

  rmSync(out, { recursive: true, force: true }); // nothing left from an older build (its generated C)
  mkdirSync(out, { recursive: true });
  const py = opts.python ?? "python3";
  const t0 = performance.now();
  log("building the game from the ROM (once; a few minutes)");
  run([py, "tools/extract_rom.py", opts.rom, built.extract], opts.engine, log);
  // biome-ignore format: one recompiler run, as scripts/visit-test.ts's
  run([py, "recomp/build.py", "--extract", built.extract, "--out", join(out, "recomp"), "--config", "config/usa/arm9",
    "--hle", "hle.txt", "--interpret", "interpret.txt", "--patch", "patches.txt", "--tags", "tags.txt", "--wrap", "wrap.txt"],
    opts.engine, log);
  run(
    [py, "recomp/arm7.py", "--extract", built.extract, "--out", join(out, "recomp7"), "--hle", "hle7.txt"],
    opts.engine,
    log,
  );
  // (Linux: a library's objects must be position-independent, and the program shares them)
  const pic = process.platform === "linux" ? ["PIC=-fPIC"] : [];
  // biome-ignore format: make's variables
  run(["make", "-f", "build.mk", `-j${Math.max(1, cpus().length)}`, "TLS=0", "CFLAGS=-O1 -g0 -w -DRECOMP_FAST_MEM", ...pic,
    `GEN=${join(out, "recomp")}`, `GEN7=${join(out, "recomp7")}`, `OBJ=${join(out, "obj")}`, `OUT=${built.bin}`,
    `CORE=${join(out, "dqixcore.so")}`, built.bin, "core"], opts.engine, log);
  writeFileSync(stampFile, stamp);
  log(`built in ${Math.round((performance.now() - t0) / 1000)} s`);
  return built;
}

// `bun src/build.ts <rom> <data>`: builds this checkout's engine into `data` (pruning the other
// versions) and prints the build's Built (JSON). e2e/run.ts does, for its stacks' shadows.
if (import.meta.main) {
  const [rom, data] = process.argv.slice(2);
  if (!rom || !data) throw new Error("usage: bun src/build.ts <rom> <data>");
  const engine = resolve(import.meta.dir, "../../../engine");
  const version = engineVersion(engine);
  const log = (line: string) => console.error(line);
  // (absolute: the build's tools run in engine/)
  const built = buildGame({ rom: resolve(rom), engine, data: resolve(data), version, prune: true, log });
  console.log(JSON.stringify(built));
}
