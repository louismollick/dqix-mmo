/**
 * Does this checkout play the same game as another commit (main)? For engine
 * changes that should change nothing the player sees (speed-ups): the same
 * main RAM and the same picture, frame by frame, natively and headless (no
 * browser, ports or GPU, so several can run at once).
 *
 *   engine/tests/same/run.sh <rom.nds> <field.sav> [--ref REF] [--frames N]
 *
 *   field.sav    a save standing in the Western Stornway field (never in git):
 *                bun scripts/make-test-save.ts base.sav field.sav --place stornway-field
 *   --ref REF    the commit to compare with (default origin/main, fetched
 *                first); it must have DQIX_OUTHASH (engine/runtime/outhash.c)
 *   --frames N   how long each game runs (default 7200)
 *
 * Builds the working tree (engine/build/native/dqix, as the Visit tests) and
 * REF (its engine/ from git, in engine/build/same/<sha>: kept for the next
 * run, one REF at a time), then plays the same script from the save with the
 * pinned clock in both, in three modes: Classic (the software renderer, 3D
 * included), Enhanced's 2D (DQIX_COMP_GL=1, the 3D not drawn), and that with
 * HD text (DQIX_TX=1). Each frame's output hash (engine/runtime/outhash.c:
 * the screens, the composited 2D and every buffer the GPU renderer reads to
 * draw it, the 3D it is handed) and, every 120 frames, main RAM's must agree, over the whole run
 * (a run that stops early fails). Prints the first frame that differs per
 * mode, or ALL OK, and how long the builds and runs took.
 *
 * The game boots as the site boots a solo game (protocol boot.ts: its wide
 * culling side, DQVC's built-in Wi-Fi) with e2e's pinned clock. The script
 * (INPUT): bench's (apps/web/e2e/bench.ts) into the field, the X menu,
 * walking right and left, up into a monster, a battle fought and won, then
 * walking again.
 *
 * Fails too when REF's game never fights in the field (the save isn't
 * --place stornway-field, or the script no longer meets its monster), with
 * --frames 6000 or more.
 *
 * Limits: the 3D is drawn in software (Classic) and handed to a GPU renderer
 * as polygons (Enhanced: hashed, not drawn), so what the GPU renderer does
 * with them (its shaders, decoding textures for it, gpu3d_decode_texture;
 * HD glyphs, txg_render), the browser's build (emscripten, web_*.c, its
 * recompiler arguments) and the page aren't covered: the browser checks
 * are. Both games are built with this tree's scripts/native-build.ts. Music
 * and transmog are off, as in replays. Main RAM only, every 120 frames: a
 * difference gone within 120 frames that never shows in the picture passes.
 * It hashes the compositor's internal buffers, so a change that reshapes
 * them on purpose (same final picture) fails here: compare DQIX_CRC (the
 * final screens) then. One run at a time per checkout (it shares
 * engine/build with the Visit tests and the pre-push hook). Opt-in, not run
 * by the pre-push hook.
 */
import { spawn, spawnSync } from "node:child_process";
import {
  closeSync,
  copyFileSync,
  existsSync,
  mkdirSync,
  openSync,
  readdirSync,
  readFileSync,
  renameSync,
  rmSync,
} from "node:fs";
import { dirname, join, resolve } from "node:path";
import { parseArgs } from "node:util";
import { bootEnv } from "../packages/protocol/src/boot";
import { SHADOW_WIDE_CULL } from "../packages/protocol/src/shadow";
import { PLACES } from "./make-test-save";
import { buildNative } from "./native-build";

const ROOT = resolve(dirname(new URL(import.meta.url).pathname), "..");
const ENGINE = join(ROOT, "engine");
const SAME = join(ENGINE, "build", "same");

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    ref: { type: "string", default: "origin/main" },
    frames: { type: "string", default: "7200" },
  },
});
const [romArg, saveArg] = positionals;
if (!romArg || !saveArg)
  throw new Error("usage: engine/tests/same/run.sh <rom.nds> <field.sav> [--ref REF] [--frames N]");
const rom = resolve(romArg);
const save = resolve(saveArg);
const frames = Number(opt.frames);
if (!Number.isInteger(frames) || frames < 240) throw new Error("--frames: a whole number, at least 240");

/** A solo game's boot (web net/shadow.ts soloBoot, shadowEnv) with e2e's pinned clock and DQVC week (tests/shadow). */
const BOOT_ENV = {
  ...bootEnv({ rtc: 1760000000, utcOffset: 0, wideCull: SHADOW_WIDE_CULL, dqvcWeek: 854, language: 1 }),
  DQIX_ONLINE: "builtin",
};
/** e2e's presses into the field (apps/web/e2e/player.ts: importing it needs a stack). */
const BOOT = "600:A:5;800:A:5;1000:A:5;1200:A:5;1400:A:5;1600:A:5;1800:A:5;2000:B:5;2200:B:5";
/**
 * bench.ts's script (with its DQIX_BOOTSKIP=1, the boot unpaced: its battle
 * comes then): into the field, the X menu, right and left, up into a monster
 * (the battle at about frame 5300), Fight until it's won, then
 * down and left in the field.
 */
const FIGHT = Array.from({ length: 9 }, (_, i) => `${5500 + 60 * i}:A:6`);
const INPUT = [
  BOOT,
  "3100:X:5;3900:B:5",
  "4000:RIGHT:60@120*6;4060:LEFT:60@120*6",
  "4800:UP:400",
  ...FIGHT,
  "6200:DOWN:400;6700:LEFT:400",
].join(";");

const MODES: Record<string, (engine: string) => Record<string, string>> = {
  classic: () => ({}),
  enhanced: () => ({ DQIX_COMP_GL: "1", DQIX_NO3D: "1" }),
  "hd-text": (engine) => ({
    DQIX_COMP_GL: "1",
    DQIX_NO3D: "1",
    DQIX_TX: "1",
    DQIX_TXFONTS: join(engine, "fonts"),
  }),
};

const t = (ms: number) => `${(ms / 1000).toFixed(1)} s`;
const git = (...a: string[]) => {
  const r = spawnSync("git", a, { cwd: ROOT, encoding: "utf8" });
  if (r.status !== 0) throw new Error(`git ${a.join(" ")}: ${r.stderr}`);
  return r.stdout.trim();
};

/** REF's engine/ from git, in engine/build/same/<sha>/engine (one REF kept: the others are removed). */
function refEngine(sha: string): string {
  const dir = join(SAME, sha);
  if (!existsSync(join(dir, "engine"))) {
    mkdirSync(SAME, { recursive: true });
    for (const d of readdirSync(SAME))
      if (/^[0-9a-f]{40}(\.tmp)?$/.test(d)) rmSync(join(SAME, d), { recursive: true });
    const tmp = `${dir}.tmp`;
    mkdirSync(tmp);
    const r = spawnSync("sh", ["-c", `git archive ${sha} engine | tar -x -C "${tmp}"`], {
      cwd: ROOT,
      encoding: "utf8",
    });
    if (r.status !== 0) throw new Error(`git archive ${sha}: ${r.stderr}`);
    renameSync(tmp, dir);
  }
  if (!existsSync(join(dir, "engine", "runtime", "outhash.c")))
    throw new Error(
      `${opt.ref} (${sha.slice(0, 7)}) has no DQIX_OUTHASH (engine/runtime/outhash.c): compare with a later commit`,
    );
  // (the hashes only compare when both make them alike)
  for (const f of ["outhash.c"])
    if (
      readFileSync(join(dir, "engine", "runtime", f), "utf8") !==
      readFileSync(join(ENGINE, "runtime", f), "utf8")
    )
      console.log(
        `note: engine/runtime/${f} differs from REF's: if every frame differs, the hashes are made differently`,
      );
  return join(dir, "engine");
}

/** A line of DQIX_OUTHASH (engine/runtime/outhash.c); every 120th frame also RAM, the map and whether in a battle. */
type Frame = { frame: number; out: string; ram?: string; map?: number; battle?: boolean };
const parse = (line: string): Frame => {
  const [f, out, ram, map, battle] = line.split(" ");
  return {
    frame: Number(f),
    out: out ?? "",
    ...(ram !== undefined && { ram, map: Number(map), battle: battle === "1" }),
  };
};

/** One game in `dir`: its DQIX_OUTHASH lines, in order. */
function play(
  engine: string,
  dir: string,
  env: Record<string, string>,
): Promise<{ frames: Frame[]; error: string | undefined }> {
  rmSync(dir, { recursive: true, force: true });
  mkdirSync(dir, { recursive: true });
  copyFileSync(save, join(dir, "a.sav"));
  // (nothing of the caller's DQIX_ settings: both games get the same)
  const base = Object.fromEntries(Object.entries(process.env).filter(([k]) => !k.startsWith("DQIX_")));
  const bin = join(engine, "build", "native", "dqix");
  const log = openSync(join(dir, "err.txt"), "w");
  const p = spawn(bin, [rom, join(engine, "build", "extract"), String(frames), "1", "a.sav"], {
    cwd: dir,
    env: {
      ...base,
      ...BOOT_ENV,
      DQIX_BOOTSKIP: "1",
      DQIX_NO_SETTINGS: "1",
      DQIX_INPUT: INPUT,
      DQIX_OUTHASH: "out.txt",
      ...env,
    },
    stdio: ["ignore", "ignore", log],
  });
  closeSync(log); // (the game has its own)
  return new Promise((done) =>
    p.on("exit", (code, signal) => {
      const file = join(dir, "out.txt");
      const text = existsSync(file) ? readFileSync(file, "utf8") : "";
      done({
        frames: text.split("\n").filter(Boolean).map(parse),
        error: code === 0 ? undefined : `${bin} exited ${signal ?? code} (${join(dir, "err.txt")})`,
      });
    }),
  );
}

/** What differs between REF's game and the tree's: the first frame of each kind, or nothing. */
function compare(ref: Frame[], tree: Frame[]): string[] {
  const problems: string[] = [];
  for (const [name, lines] of [
    ["REF", ref],
    ["the tree", tree],
  ] as const) {
    // One line a frame, in order from 0, with RAM on every 120th and only there
    const bad = lines.findIndex(
      (l, i) => l.frame !== i || !/^[0-9a-f]{16}$/.test(l.out) || (l.ram !== undefined) !== (i % 120 === 0),
    );
    if (bad >= 0 || lines.length !== frames)
      problems.push(
        `${name}'s game: ${bad >= 0 ? `line ${bad + 1} isn't frame ${bad}'s` : `${lines.length} frames`}: want one line a frame, 0 to ${frames - 1}`,
      );
  }
  const n = Math.min(ref.length, tree.length);
  const first = (differ: (a: Frame, b: Frame) => boolean) => {
    for (let i = 0; i < n; i++) if (differ(ref[i] as Frame, tree[i] as Frame)) return i;
    return undefined;
  };
  const out = first((a, b) => a.out !== b.out);
  if (out !== undefined) problems.push(`the picture differs from frame ${out}`);
  const ram = first((a, b) => a.ram !== b.ram);
  if (ram !== undefined) problems.push(`main RAM differs at frame ${ram} (fingerprints every 120 frames)`);
  // (the script played out: else both could agree on a game that never reached the field). A
  // battle counts once the Hero stood in the field: while the game boots and a map loads, the
  // battle flag reads 1 too (dqix_ram.h NOT_BATTLE).
  const field = PLACES["stornway-field"];
  const stood = ref.findIndex((l) => l.map === field && l.battle === false);
  if (frames >= 6000 && !(stood >= 0 && ref.slice(stood).some((l) => l.battle && l.map === field)))
    problems.push(
      `REF's game never fought in the Western Stornway field (map ${PLACES["stornway-field"]}): is the save made with --place stornway-field?`,
    );
  return problems;
}

if (opt.ref === "origin/main") {
  const f = spawnSync("git", ["fetch", "-q", "origin", "main"], { cwd: ROOT, encoding: "utf8" });
  if (f.status !== 0)
    console.log(`(git fetch origin main failed: comparing with origin/main as it was)\n${f.stderr}`);
}
const sha = git("rev-parse", "--verify", `${opt.ref}^{commit}`);
const dirty = git("status", "--porcelain", "--", "engine").length > 0;
console.log(
  `REF ${opt.ref} (${sha.slice(0, 7)}) vs the tree (${git("rev-parse", "--short", "HEAD")}${dirty ? " + changes" : ""}), ${frames} frames`,
);
let t0 = performance.now();
const ref = refEngine(sha);
buildNative(ref, rom, ["build/native/dqix"]);
console.log(`build REF: ${t(performance.now() - t0)}`);
t0 = performance.now();
buildNative(ENGINE, rom, ["build/native/dqix"]);
console.log(`build tree: ${t(performance.now() - t0)}`);

t0 = performance.now();
const results = await Promise.all(
  Object.entries(MODES).map(async ([mode, env]) => {
    const [a, b] = await Promise.all([
      play(ref, join(SAME, "run", `ref-${mode}`), env(ref)),
      play(ENGINE, join(SAME, "run", `tree-${mode}`), env(ENGINE)),
    ]);
    return {
      mode,
      problems: [a.error, b.error].filter((e) => e !== undefined).concat(compare(a.frames, b.frames)),
    };
  }),
);
console.log(`play (${Object.keys(MODES).length} modes x 2, at once): ${t(performance.now() - t0)}`);
for (const { mode, problems } of results)
  console.log(`${problems.length ? "FAIL" : "ok  "} ${mode}${problems.map((p) => `\n     ${p}`).join("")}`);
const ok = results.every((r) => !r.problems.length);
console.log(ok ? "ALL OK" : "DIFFERENT");
process.exit(ok ? 0 : 1);
