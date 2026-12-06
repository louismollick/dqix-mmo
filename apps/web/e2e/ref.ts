/**
 * Another commit's checkout, for a stack of its code beside this one's
 * (run.ts --ref): build/ref, a git worktree of that commit, kept between runs
 * so its node_modules, toolchain bundle and shadow's game stay built. One per
 * checkout, one run at a time (a lock), moved to the commit each run asks for.
 * It is a worktree of the clone (git worktree list shows it): once its
 * checkout is deleted, `git worktree prune` forgets it.
 */
import { execFileSync } from "node:child_process";
import { createHash } from "node:crypto";
import {
  cpSync,
  existsSync,
  lstatSync,
  mkdirSync,
  openSync,
  readdirSync,
  readFileSync,
  realpathSync,
  rmSync,
  statSync,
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
    { cwd: root, env: process.env }, // (as it is now: Bun's default is the one it started with)
  )
    .toString()
    .trim();

/** The engine-version the toolchain bundle in `root`'s build/toolchain was built from ("" if none). */
export const bundleEngine = (root: string) => {
  const bundle = join(root, "build/toolchain");
  return read(join(bundle, read(join(bundle, "version")), "engine-version"));
};

/**
 * What, besides the engine's source (engine-version), makes `root`'s toolchain
 * bundle what it is (scripts/build-toolchain-bundle.sh): a hash of those files.
 */
export function recipe(root: string): string {
  const hash = createHash("sha256");
  const walk = (rel: string) => {
    const path = join(root, rel);
    if (!existsSync(path)) hash.update(`${rel}\0none\0`);
    else if (statSync(path).isDirectory()) {
      for (const name of readdirSync(path).sort()) if (!name.startsWith(".")) walk(join(rel, name)); // (.DS_Store)
    } else hash.update(rel).update("\0").update(readFileSync(path)).update("\0");
  };
  for (const p of [
    "scripts/web-env.sh",
    "scripts/build-toolchain-bundle.sh",
    "apps/web/src/game/objects-version.ts",
    "engine/fonts",
  ])
    walk(p);
  return hash.digest("hex").slice(0, 16);
}

/**
 * Whether `dir` is a checkout of its own: in a folder that isn't, git would
 * act on the checkout around it (this one).
 */
function ownCheckout(dir: string): boolean {
  try {
    const top = execFileSync("git", ["rev-parse", "--show-toplevel"], {
      cwd: dir,
      stdio: ["ignore", "pipe", "ignore"],
    });
    return realpathSync(top.toString().trim()) === realpathSync(dir);
  } catch {
    return false;
  }
}

/**
 * Builds `root`'s own toolchain bundle (scripts/build-toolchain-bundle.sh, its
 * output hidden but errors) when it's older than engine/'s source or its
 * recipe(), and stamps it: run.ts refuses an older one. For the checkout a
 * script runs in (all.ts, pictures.ts); refCheckout makes the ref's.
 */
export function freshBundle(root: string): void {
  const stamp = join(root, "build/toolchain/recipe");
  if (bundleEngine(root) === engineOf(root) && read(stamp) === recipe(root)) return;
  console.log("building the toolchain bundle (older than engine/'s source or its recipe)");
  execFileSync(join(root, "scripts/build-toolchain-bundle.sh"), {
    cwd: root,
    env: process.env,
    stdio: ["ignore", "ignore", "inherit"],
  });
  writeFileSync(stamp, `${recipe(root)}\n`);
}

/**
 * `rev`'s checkout in `root`/build/ref, ready for a stack: held by this
 * process until it exits. Fetches origin first for an origin/ rev. Its
 * toolchain bundle is kept while its engine-version and recipe() stamp are the
 * ref's, else copied from another checkout's build/ref whose are (git worktree
 * list: only those carry the stamp, so a bundle older than its checkout's
 * files is never taken), else built there (a few minutes, logged to
 * build/ref-toolchain.log).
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

  let moved = false;
  if (ownCheckout(dir))
    try {
      execFileSync("git", ["checkout", "-q", "--detach", "-f", sha], { cwd: dir, stdio: "ignore" });
      moved = true;
    } catch {} // (checkout failed, e.g. a stale index.lock from a killed run)
  if (!moved) {
    // (none yet, or broken: -f takes over a registration git still has)
    rmSync(dir, { recursive: true, force: true });
    git("worktree", "add", "-q", "--detach", "-f", dir, sha);
  }
  // emsdk and Python, as every checkout: the main checkout's (scripts/setup-toolchain.sh)
  const tools = join(dirname(git("rev-parse", "--path-format=absolute", "--git-common-dir")), ".tools");
  const link = join(dir, ".tools");
  // (a link, maybe to where it no longer is, is remade; a .tools of its own is left alone)
  if (existsSync(tools) && !lstatSync(link, { throwIfNoEntry: false })?.isDirectory()) {
    rmSync(link, { force: true });
    symlinkSync(tools, link);
  }
  execFileSync("bun", ["install"], { cwd: dir, stdio: ["ignore", "ignore", "inherit"] });

  const want = engineOf(dir);
  const how = recipe(dir);
  /** Written beside the ref's bundle: the recipe it was made by. */
  const stamp = join(dir, "build/toolchain/recipe");
  if (bundleEngine(dir) !== want || read(stamp) !== how) {
    const others = git("worktree", "list", "--porcelain")
      .split("\n")
      .filter((l) => l.startsWith("worktree "))
      .map((l) => l.slice(9))
      .filter((w) => w !== dir);
    const from = others.find(
      (w) => bundleEngine(w) === want && read(join(w, "build/toolchain/recipe")) === how,
    );
    const out = join(dir, "build/toolchain");
    if (from) {
      const version = read(join(from, "build/toolchain/version"));
      console.log(`ref ${rev}: the toolchain bundle from ${from} (same engine and recipe)`);
      rmSync(out, { recursive: true, force: true });
      cpSync(join(from, "build/toolchain", version), join(out, version), { recursive: true });
      writeFileSync(join(out, "version"), `${version}\n`);
    } else {
      const log = join(root, "build/ref-toolchain.log");
      console.log(`ref ${rev}: building its toolchain bundle (a few minutes; ${log})`);
      const fd = openSync(log, "w");
      execFileSync("scripts/build-toolchain-bundle.sh", { cwd: dir, stdio: ["ignore", fd, fd] });
    }
    writeFileSync(stamp, `${how}\n`);
  }
  return { root: dir, commit: git("rev-parse", "--short", sha) };
}
