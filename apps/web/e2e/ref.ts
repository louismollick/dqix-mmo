/**
 * Another commit's checkout, for a stack of its code beside this one's
 * (run.ts --ref): build/ref, a git worktree of that commit, kept between runs
 * so its node_modules, toolchain bundle and shadow's game stay built. One per
 * checkout, one run at a time (a lock), moved to the commit each run asks for.
 */
import { execFileSync } from "node:child_process";
import {
  cpSync,
  existsSync,
  mkdirSync,
  openSync,
  readFileSync,
  rmSync,
  symlinkSync,
  writeFileSync,
} from "node:fs";
import { dirname, join } from "node:path";
import { holder, lock } from "./lock";

const read = (f: string) => (existsSync(f) ? readFileSync(f, "utf8").trim() : "");

/** The engine-version (apps/shadow/src/engine-version.ts) of `root`'s engine/, by `root`'s own code. */
export const engineOf = (root: string) =>
  execFileSync(
    "bun",
    [
      "-e",
      'import { engineVersion } from "./apps/shadow/src/engine-version"; console.log(engineVersion("engine"))',
    ],
    { cwd: root },
  )
    .toString()
    .trim();

/** The engine-version the toolchain bundle in `root`'s build/toolchain was built from ("" if none). */
export const bundleEngine = (root: string) => {
  const bundle = join(root, "build/toolchain");
  return read(join(bundle, read(join(bundle, "version")), "engine-version"));
};

/**
 * `rev`'s checkout in `root`/build/ref, ready for a stack: held by this
 * process until it exits. Fetches origin first for an origin/ rev. Its
 * toolchain bundle is copied from any checkout of this clone (git worktree
 * list) that has one of the same engine-version, else built there (a few
 * minutes, logged to build/ref-toolchain.log).
 */
export async function refCheckout(root: string, rev: string): Promise<{ root: string; commit: string }> {
  const git = (...a: string[]) => execFileSync("git", a, { cwd: root }).toString().trim();
  const branch = rev.match(/^origin\/(.+)$/)?.[1];
  if (branch)
    try {
      git("fetch", "-q", "origin", branch);
    } catch {
      console.log(`(git fetch origin ${branch} failed: using ${rev} as it was)`);
    }
  const sha = git("rev-parse", "--verify", `${rev}^{commit}`);
  const dir = join(root, "build/ref");
  mkdirSync(dirname(dir), { recursive: true });
  for (let said = false; !lock(`${dir}.lock`); said = true) {
    if (!said)
      console.log(`waiting for another run's ref checkout (${dir}.lock: pid ${holder(`${dir}.lock`)})`);
    await new Promise((r) => setTimeout(r, 2000));
  }

  if (existsSync(join(dir, ".git")))
    execFileSync("git", ["checkout", "-q", "--detach", "-f", sha], { cwd: dir });
  else {
    rmSync(dir, { recursive: true, force: true });
    git("worktree", "prune");
    git("worktree", "add", "-q", "--detach", "-f", dir, sha);
  }
  // emsdk and Python, as every checkout: the main checkout's (scripts/setup-toolchain.sh)
  const tools = join(dirname(git("rev-parse", "--path-format=absolute", "--git-common-dir")), ".tools");
  if (!existsSync(join(dir, ".tools")) && existsSync(tools)) symlinkSync(tools, join(dir, ".tools"));
  execFileSync("bun", ["install"], { cwd: dir, stdio: ["ignore", "ignore", "inherit"] });

  const want = engineOf(dir);
  if (bundleEngine(dir) !== want) {
    const others = git("worktree", "list", "--porcelain")
      .split("\n")
      .filter((l) => l.startsWith("worktree "))
      .map((l) => l.slice(9))
      .filter((w) => w !== dir);
    const from = others.find((w) => bundleEngine(w) === want);
    const out = join(dir, "build/toolchain");
    if (from) {
      const version = read(join(from, "build/toolchain/version"));
      console.log(`ref ${rev}: the toolchain bundle from ${from} (same engine)`);
      rmSync(out, { recursive: true, force: true });
      cpSync(join(from, "build/toolchain", version), join(out, version), { recursive: true });
      writeFileSync(join(out, "version"), `${version}\n`);
    } else {
      const log = join(root, "build/ref-toolchain.log");
      console.log(`ref ${rev}: building its toolchain bundle (a few minutes; ${log})`);
      const fd = openSync(log, "w");
      execFileSync("scripts/build-toolchain-bundle.sh", { cwd: dir, stdio: ["ignore", fd, fd] });
    }
  }
  return { root: dir, commit: git("rev-parse", "--short", sha) };
}
