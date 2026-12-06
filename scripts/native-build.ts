/**
 * Builds the native headless engine from the ROM in an engine/ folder (this
 * checkout's, or another commit's: engine/tests/same/run.sh): extracts and
 * recompiles the game when the ROM or the recompiler's inputs changed, then
 * make (incremental; from scratch when a runtime header or build.mk changed). Writes <engine>/build/{extract,recomp,recomp7,native}
 * (gitignored: it is the game's code).
 *
 *   buildNative(engine, rom, ["build/native/dqix", "core"])
 *
 * DQIX_PY picks the Python (default the repo's .tools/venv, else python3),
 * DQIX_JOBS make's jobs (default 6).
 */
import { spawnSync } from "node:child_process";
import { createHash } from "node:crypto";
import { existsSync, mkdirSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from "node:fs";
import { dirname, join, resolve } from "node:path";

const ROOT = resolve(dirname(new URL(import.meta.url).pathname), "..");
const VENV = join(ROOT, ".tools", "venv", "bin", "python");
const PY = process.env.DQIX_PY ?? (existsSync(VENV) ? VENV : "python3");
const JOBS = process.env.DQIX_JOBS ?? "6";

/** Builds `targets` of engine/build.mk in `engine` (build/native/dqix: the binary; core: build/native/dqixcore.so). */
export function buildNative(engine: string, rom: string, targets: string[]) {
  const stamp = join(engine, "build", "native", "recomp.stamp");
  const inputs = [
    "recomp/build.py",
    "recomp/arm7.py",
    "recomp/insn.py",
    "hle.txt",
    "hle7.txt",
    "interpret.txt",
    "patches.txt",
    "tags.txt",
    "wrap.txt",
  ];
  // (and the recompiler's config, every file of it)
  const config = readdirSync(join(engine, "config"), { recursive: true }).map((f) =>
    join("config", String(f)),
  );
  const newest = Math.max(
    statSync(rom).mtimeMs,
    ...[...inputs, ...config].map((f) => statSync(join(engine, f)).mtimeMs),
  );
  const want = `${rom}\n${newest}`;
  const run = (cmd: string, args: string[]) => {
    const r = spawnSync(cmd, args, { cwd: engine, encoding: "utf8" });
    if (r.status !== 0) throw new Error(`${cmd} ${args.join(" ")} failed:\n${r.stdout}${r.stderr}`);
  };
  mkdirSync(join(engine, "build", "native"), { recursive: true });
  if (!existsSync(stamp) || readFileSync(stamp, "utf8") !== want) {
    console.log(`== extracting and recompiling the game (${engine})`);
    run(PY, ["tools/extract_rom.py", rom, "build/extract"]);
    run(PY, [
      "recomp/build.py",
      "--extract",
      "build/extract",
      "--out",
      "build/recomp",
      "--config",
      "config/usa/arm9",
      "--hle",
      "hle.txt",
      "--interpret",
      "interpret.txt",
      "--patch",
      "patches.txt",
      "--tags",
      "tags.txt",
      "--wrap",
      "wrap.txt",
    ]);
    run(PY, ["recomp/arm7.py", "--extract", "build/extract", "--out", "build/recomp7", "--hle", "hle7.txt"]);
    writeFileSync(stamp, want);
  }
  // Make doesn't see every header an object depends on (build.mk): when one
  // changes, every object is built again (as scripts/build-engine-web.sh does)
  const headers = createHash("sha1");
  for (const f of readdirSync(join(engine, "runtime")).sort())
    if (f.endsWith(".h")) headers.update(f).update(readFileSync(join(engine, "runtime", f)));
  headers.update(readFileSync(join(engine, "build.mk")));
  const sources = headers.digest("hex");
  const built = join(engine, "build", "native", "headers.stamp");
  if (!existsSync(built) || readFileSync(built, "utf8") !== sources)
    rmSync(join(engine, "build", "obj-native"), { recursive: true, force: true });
  run("make", [
    "-f",
    "build.mk",
    `-j${JOBS}`,
    "GEN=build/recomp",
    "GEN7=build/recomp7",
    "OBJ=build/obj-native",
    "OUT=build/native/dqix",
    "CORE=build/native/dqixcore.so",
    // (Linux links dqixcore.so from the same objects: they must be position-independent, as apps/shadow's build)
    ...(process.platform === "linux" ? ["PIC=-fPIC"] : []),
    ...targets,
  ]);
  writeFileSync(built, sources);
}
