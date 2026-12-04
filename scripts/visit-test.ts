/**
 * The native Visit harness: N consoles on this PC, headless and uncapped
 * (DQIX_SESSION=local:N), the Visit bot in each, from test saves made from
 * one base save. Test engine changes with this; the browser e2es
 * (apps/web/e2e) only check the app's wiring.
 *
 *   engine/tests/visit/run.sh <rom.nds> <n> [scenario] [options]
 *
 *   scenario     what everyone does once all have arrived: a comma list of
 *                walk, menu, battle, end (run one after the other), or steps
 *                in DQIX_VISIT_TEST's syntax (engine/runtime/visit_test.c)
 *   --base FILE  the save every console's is made from (default $DQIX_TEST_SAVE);
 *                scripts/make-test-save.ts puts it in the Quester's Rest 1F,
 *                party of 1, a name and player ID per console
 *   --saves A,B  use these saves as they are instead
 *   --twice      run it again from the same start and compare every
 *                fingerprint (what lockstep needs: the same on every PC)
 *   --ref FILE   compare the fingerprints with an earlier run's hashes.txt
 *   --out DIR    where runs go (default engine/build/visit/<n>-<scenario>)
 *   --frames N   give up after N frames (default 30000)
 *   --wide S     every console culls at wide side S, as a Visit in the app
 *                does (DQIX_WIDE_CULL; default 43, 16:9; 0: the DS's own view)
 *   --after N    keep running N frames once everyone is done, standing
 *                still (fingerprints to compare with e2e/visit.ts --native)
 *   --shadow     then the server's copy of the same Visit (DQIX_SESSION=shadow:N,
 *                DQIX_SHADOW, as apps/shadow runs it): every console's words as
 *                the first run took them (DQIX_INLOG), fed on stdin; passes when
 *                every fingerprint and every save it ends with is the first run's
 *   --botlog     the bots' and scenario's lines as they come
 *   --no-build   don't rebuild the engine first
 *
 * Passes when every console's bot is done (all Guests arrived, each console
 * sees the whole party), the scenario ran on every console at the same
 * anchor frame, with `end` everyone is home and saved (each save sealed and
 * with more play time than before; with end@K only the consoles it names, the
 * others finish their scenario), and with --twice or --ref every
 * fingerprint (main RAM, every 120 frames, every console) agrees.
 *
 * Builds engine/build/native/{dqix,dqixcore.so} from the ROM (make -j6;
 * gitignored, it is the game's code). Prints wall-clock timings.
 */
import { spawn, spawnSync } from "node:child_process";
import { existsSync, mkdirSync, readdirSync, readFileSync, rmSync, statSync, writeFileSync } from "node:fs";
import { dirname, join, resolve } from "node:path";
import { createInterface } from "node:readline";
import { parseArgs } from "node:util";
import { sealed } from "../packages/protocol/src/save";
import { playerSave } from "./make-test-save";

const ROOT = resolve(dirname(new URL(import.meta.url).pathname), "..");
const ENGINE = join(ROOT, "engine");
const BUILD = join(ENGINE, "build");
const BIN = join(BUILD, "native", "dqix");
const VENV = join(ROOT, ".tools", "venv", "bin", "python");
const PY = process.env.DQIX_PY ?? (existsSync(VENV) ? VENV : "python3");
const JOBS = process.env.DQIX_JOBS ?? "6";

/** Scenario pieces: steps relative to their own start, and how long they take. */
const PRESETS: Record<string, { steps: string; length: number }> = {
  walk: { steps: "0:DOWN:30;40:LEFT:30;80:UP:30;120:RIGHT:30", length: 200 },
  menu: { steps: "0:X:6;60:DOWN:6;90:DOWN:6;120:B:6;160:B:6", length: 240 },
  // The Host to a field (Western Stornway), a battle there, fights it (one
  // blow at level 91), and back to the Quester's Rest 1F; each warp ends on
  // a priest's line, closed with A.
  battle: {
    steps: [
      "0:warp=20002@0",
      ...[150, 210, 270, 330].map((f) => `${f}:A:6@0`),
      "420:battle@0",
      ...Array.from({ length: 25 }, (_, i) => 520 + 40 * i).flatMap((f) => [
        `${f}:UP:4@0`,
        `${f + 10}:DOWN:4@0`,
        `${f + 20}:A:6@0`,
      ]),
      "1600:warp=50101@0",
      ...[1750, 1810, 1870, 1930].map((f) => `${f}:A:6@0`),
    ].join(";"),
    length: 2100,
  },
  end: { steps: "30:end", length: 31 },
};

/** A scenario name list ("walk,end") as DQIX_VISIT_TEST steps; anything with a ':' is steps already. */
export function scenarioSteps(s: string): string {
  if (s.includes(":")) return s;
  let at = 0;
  const out: string[] = [];
  for (const name of s.split(",")) {
    const p = PRESETS[name];
    if (!p) throw new Error(`scenario ${name}: ${Object.keys(PRESETS).join(", ")}, or steps`);
    for (const step of p.steps.split(";")) {
      const [after, ...rest] = step.split(":");
      out.push([Number(after) + at, ...rest].join(":"));
    }
    at += p.length;
  }
  return out.join(";");
}

type Run = {
  wallMs: number;
  /** Console k's bot is done (everyone arrived), as [frame, wall ms]. */
  arrived: ([number, number] | undefined)[];
  scenario: ([number, number] | undefined)[];
  home: ([number, number] | undefined)[];
  /** Console k's battles starting and ending ("in battle f123", "over f456"). */
  battles: string[][];
  anchor: number | null;
  hashes: Map<string, string>;
  /** --shadow: console k's words, by frame, as it took them (DQIX_INLOG). */
  words: number[][];
  problems: string[];
  log: string;
};

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    base: { type: "string" },
    saves: { type: "string" },
    twice: { type: "boolean", default: false },
    ref: { type: "string" },
    out: { type: "string" },
    frames: { type: "string", default: "30000" },
    after: { type: "string", default: "0" },
    wide: { type: "string", default: "43" },
    botlog: { type: "boolean", default: false },
    "no-build": { type: "boolean", default: false },
    shadow: { type: "boolean", default: false },
  },
});
const [romArg, nArg, scenarioArg] = positionals;
if (!romArg || !nArg) throw new Error("usage: engine/tests/visit/run.sh <rom.nds> <n> [scenario] [options]");
const rom = resolve(romArg);
const n = Number(nArg);
if (!(n >= 2 && n <= 4)) throw new Error("n: 2 to 4 consoles");
const steps = scenarioArg ? scenarioSteps(scenarioArg) : "";
const ending = /:end\b/.test(steps);
/**
 * The consoles that go home: every one with `end`, or only those it names
 * (end@2: that Guest leaves, the rest play on; the Host only with everyone).
 */
const leavers = new Set<number>(
  [...steps.matchAll(/:end(?::\d+)?(?:@(\d+))?/g)].flatMap((m) =>
    m[1] ? [...m[1]].map(Number) : Array.from({ length: n }, (_, k) => k),
  ),
);
const out = resolve(
  opt.out ?? join(BUILD, "visit", `${n}-${scenarioArg?.replace(/[^a-z0-9,]/gi, "_") ?? "arrive"}`),
);

const t = (ms: number) => `${(ms / 1000).toFixed(1)} s`;

/** Extract and recompile when the ROM or the recompiler's inputs changed, then make (incremental). */
function build() {
  const t0 = performance.now();
  const stamp = join(BUILD, "native", "recomp.stamp");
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
  const config = readdirSync(join(ENGINE, "config"), { recursive: true }).map((f) =>
    join("config", String(f)),
  );
  const newest = Math.max(
    statSync(rom).mtimeMs,
    ...[...inputs, ...config].map((f) => statSync(join(ENGINE, f)).mtimeMs),
  );
  const want = `${rom}\n${newest}`;
  const run = (cmd: string, args: string[]) => {
    const r = spawnSync(cmd, args, { cwd: ENGINE, encoding: "utf8" });
    if (r.status !== 0) throw new Error(`${cmd} ${args.join(" ")} failed:\n${r.stdout}${r.stderr}`);
  };
  mkdirSync(join(BUILD, "native"), { recursive: true });
  if (!existsSync(stamp) || readFileSync(stamp, "utf8") !== want) {
    console.log("== extracting and recompiling the game");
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
  run("make", [
    "-f",
    "build.mk",
    `-j${JOBS}`,
    "GEN=build/recomp",
    "GEN7=build/recomp7",
    "OBJ=build/obj-native",
    "OUT=build/native/dqix",
    "CORE=build/native/dqixcore.so",
    "build/native/dqix",
    "core",
  ]);
  console.log(`build: ${t(performance.now() - t0)}`);
}

/** One local:N run in `dir`; `anchor` replays an earlier run's scenario start. */
function runOnce(dir: string, saves: Uint8Array[], anchor: number | null): Promise<Run> {
  rmSync(dir, { recursive: true, force: true });
  mkdirSync(join(dir, "session"), { recursive: true });
  mkdirSync(join(dir, "dump")); // DQIX_DUMP=dump,1 DQIX_DUMP_AT=... writes frames here
  for (const [k, s] of saves.entries()) writeFileSync(join(dir, k ? `start${k}.sav` : "game.sav"), s);
  const control = join(dir, "anchor.txt");
  const env: Record<string, string> = {
    ...(process.env as Record<string, string>),
    DQIX_RTC: "1760000000",
    DQIX_NO_SETTINGS: "1",
    DQIX_SESSION: `local:${n}`,
    DQIX_VISIT_BOT: "1",
    DQIX_BOTLOG: process.env.DQIX_BOTLOG ?? "1", // (2: every decision)
    DQIX_HASHLOG: "1",
    DQIX_HIDDEN_THREADS: "1", // a thread per console, as the browser has a Worker each
    DQIX_WIDE_CULL: opt.wide, // what every console counts as in view: the room's wideSide in the app
    ...(opt.shadow && { DQIX_INLOG: "1" }),
  };
  for (let k = 1; k < n; k++) env[`DQIX_SAVE_${k}`] = join(dir, `start${k}.sav`);
  if (steps) {
    env.DQIX_VISIT_TEST = steps;
    if (anchor !== null) env.DQIX_VISIT_TEST_AT = String(anchor);
    else env.DQIX_TEST_CONTROL = control;
  }
  const r: Run = {
    wallMs: 0,
    arrived: [],
    scenario: [],
    home: [],
    battles: [],
    anchor,
    hashes: new Map(),
    words: Array.from({ length: n }, () => []),
    problems: [],
    log: join(dir, "err.log"),
  };
  const lines: string[] = [];
  const t0 = performance.now();
  const p = spawn(BIN, [rom, join(BUILD, "extract"), opt.frames, "1", "game.sav"], {
    cwd: dir,
    env,
    stdio: ["ignore", "ignore", "pipe"],
  });
  const all = (xs: unknown[]) => xs.filter(Boolean).length === n;
  let maxFrame = 0;
  const stepsDone = () =>
    !steps ||
    Array.from({ length: n }, (_, k) => (leavers.has(k) ? r.home[k] : r.scenario[k])).every(Boolean);
  let doneAt: number | null = null; // the frame everything was done
  const finished = () => {
    if (doneAt === null && all(r.arrived) && stepsDone()) doneAt = maxFrame;
    return doneAt !== null && maxFrame >= doneAt + Number(opt.after);
  };
  return new Promise((done) => {
    createInterface({ input: p.stderr }).on("line", (line) => {
      const w = /^in (\d) (\d+) ([0-9a-f]+)$/.exec(line);
      if (w) {
        const words = r.words[Number(w[1])];
        if (words) words[Number(w[2])] = Number.parseInt(w[3] as string, 16);
        return;
      }
      lines.push(line);
      const ms = performance.now() - t0;
      let m = /^hash (\d) (\d+) ([0-9a-f]+)$/.exec(line);
      if (m) {
        r.hashes.set(`${m[1]} ${m[2]}`, m[3] as string);
        maxFrame = Math.max(maxFrame, Number(m[2]));
        if (finished()) p.kill();
        return;
      }
      m = /^(bot|test|battle) c(\d) f(\d+): (.*)$/.exec(line);
      if (!m) return;
      const [, who, ks, fs, what = ""] = m;
      const k = Number(ks);
      const f = Number(fs);
      maxFrame = Math.max(maxFrame, f);
      if (opt.botlog) console.log(`  ${t(ms)} ${line}`);
      if (who === "bot" && what.startsWith("done:")) r.arrived[k] = [f, ms];
      if (who === "bot" && what === "home and saved" && !r.home[k]) r.home[k] = [f, ms];
      if (who === "test" && (what === "scenario done" || (what === "end" && leavers.has(k))))
        r.scenario[k] = [f, ms];
      if (who === "test" && /too late|not done yet|bad step/.test(what)) r.problems.push(line);
      if (who === "battle" && (what === "in battle" || what === "over")) {
        r.battles[k] ??= [];
        r.battles[k].push(`${what} f${f}`);
      }
      // Everyone is here: the scenario starts a fixed time after the last arrival, the same frame for all
      // and the same every run (arrival frames are deterministic; a console already past it reports "too late").
      if (steps && r.anchor === null && all(r.arrived)) {
        r.anchor = Math.max(...r.arrived.map((a) => a?.[0] ?? 0)) + 600;
        writeFileSync(control, String(r.anchor));
      }
      if (finished()) p.kill();
    });
    p.on("exit", () => {
      r.wallMs = performance.now() - t0;
      writeFileSync(r.log, `${lines.join("\n")}\n`);
      writeFileSync(join(dir, "hashes.txt"), [...r.hashes].map(([key, h]) => `hash ${key} ${h}\n`).join(""));
      if (!finished()) r.problems.push(`stopped before the end (frame limit ${opt.frames}?)`);
      done(r);
    });
  });
}

/** Play time in seconds of a save's first slot, or null if it isn't sealed. */
function playTime(s: Uint8Array): number | null {
  if (s.length < 0x8000 || !sealed(s, 0)) return null;
  const v = new DataView(s.buffer, s.byteOffset, s.byteLength);
  return v.getUint16(16024, true) * 3600 + v.getUint8(16026) * 60 + v.getUint8(16027);
}

function compare(a: Map<string, string>, b: Map<string, string>, what: string, problems: string[]) {
  let same = 0;
  const differ: string[] = [];
  for (const [key, h] of a) {
    const o = b.get(key);
    if (o === undefined) continue;
    if (o === h) same++;
    else differ.push(key);
  }
  console.log(`fingerprints vs ${what}: ${same} the same, ${differ.length} different`);
  if (differ.length)
    problems.push(`fingerprints differ from ${what} (console frame): ${differ.slice(0, 5).join(", ")}`);
  if (!same && !differ.length) problems.push(`no fingerprints in common with ${what}`);
}

/**
 * --shadow: the server's copy of run `r` (apps/shadow/src/visit.ts): every
 * console in one process, no picture or sound, from the same saves, every
 * console's words from stdin as the Visit room would relay them (a few
 * frames of each console at a time). Its fingerprints and its end saves.
 */
function replayShadow(
  dir: string,
  saves: Uint8Array[],
  r: Run,
): Promise<{ hashes: Map<string, string>; wallMs: number }> {
  rmSync(dir, { recursive: true, force: true });
  mkdirSync(join(dir, "session"), { recursive: true });
  for (const [k, s] of saves.entries()) writeFileSync(join(dir, k ? `start${k}.sav` : "game.sav"), s);
  const env: Record<string, string> = {
    PATH: process.env.PATH ?? "",
    DQIX_RTC: "1760000000",
    DQIX_NO_SETTINGS: "1",
    DQIX_SESSION: `shadow:${n}`,
    DQIX_SHADOW: "1",
    DQIX_DELAY: "2", // local:N's
    DQIX_VISIT_BOT: "1",
    DQIX_HASHLOG: "1",
    DQIX_WIDE_CULL: opt.wide,
    ...(steps && { DQIX_VISIT_TEST: steps, DQIX_VISIT_TEST_AT: String(r.anchor ?? 0) }),
  };
  for (let k = 1; k < n; k++) env[`DQIX_SAVE_${k}`] = join(dir, `start${k}.sav`);
  const hashes = new Map<string, string>();
  const t0 = performance.now();
  const p = spawn(BIN, [rom, join(BUILD, "extract"), "0", "1", "game.sav"], {
    cwd: dir,
    env,
    stdio: ["pipe", "ignore", "pipe"],
  });
  createInterface({ input: p.stderr }).on("line", (line) => {
    const m = /^hash (\d) (\d+) ([0-9a-f]+)$/.exec(line);
    if (m) hashes.set(`${m[1]} ${m[2]}`, m[3] as string);
  });
  // a record: u8 console, u32 first frame, u16 count, the words (session.c relay_thread)
  const CHUNK = 60;
  const longest = Math.max(...r.words.map((w) => w.length));
  for (let f = 0; f < longest; f += CHUNK)
    for (const [k, words] of r.words.entries()) {
      const v = Array.from(words.slice(f, f + CHUNK), (x) => x ?? 0);
      if (!v.length) continue;
      const b = Buffer.alloc(7 + 4 * v.length);
      b.writeUInt8(k, 0);
      b.writeUInt32LE(f, 1);
      b.writeUInt16LE(v.length, 5);
      for (const [i, x] of v.entries()) b.writeUInt32LE(x, 7 + 4 * i);
      p.stdin.write(b);
    }
  p.stdin.end(); // every console switched off after its last word: the process ends once all are
  return new Promise((done) => p.on("exit", () => done({ hashes, wallMs: performance.now() - t0 })));
}

if (!opt["no-build"]) build();
const saves: Uint8Array[] = opt.saves
  ? opt.saves.split(",").map((f) => readFileSync(f))
  : (() => {
      const base = opt.base ?? process.env.DQIX_TEST_SAVE;
      if (!base) throw new Error("--base FILE (or DQIX_TEST_SAVE): the save every console's is made from");
      const b = readFileSync(base);
      return Array.from({ length: n }, (_, k) => playerSave(b, k, { place: "qr", party: 1 }));
    })();
if (saves.length !== n) throw new Error(`${saves.length} saves for ${n} consoles`);

console.log(`== ${n} consoles, wide side ${opt.wide}${steps ? `, scenario ${steps}` : ""} (${out})`);
const first = await runOnce(join(out, "run1"), saves, null);
const problems = [...first.problems];
const report = (r: Run, name: string) => {
  console.log(`${name}: ${t(r.wallMs)} wall${r.anchor !== null ? `, anchor f${r.anchor}` : ""}`);
  for (const [what, xs] of [
    ["arrived", r.arrived],
    ["scenario done", r.scenario],
    ["home and saved", r.home],
  ] as const)
    for (const [k, a] of xs.entries()) if (a) console.log(`  console ${k} ${what}: f${a[0]} at ${t(a[1])}`);
};
report(first, "run 1");
for (let k = 0; k < n; k++) if (!first.arrived[k]) problems.push(`console ${k} never arrived`);
for (const [k, b] of first.battles.entries()) if (b) console.log(`  console ${k} battles: ${b.join(", ")}`);
if (/:battle@/.test(steps)) {
  // every console the scenario started a battle on had one, from start to end
  for (const k of new Set(
    [...steps.matchAll(/:battle@(\d+)/g)].flatMap((m) => [...(m[1] ?? "")].map(Number)),
  )) {
    const b = first.battles[k] ?? [];
    if (!b.some((x) => x.startsWith("in battle")) || !b.at(-1)?.startsWith("over"))
      problems.push(`console ${k}: no battle from start to end (${b.join(", ") || "none"})`);
  }
}
if (ending) {
  for (const k of leavers) {
    const file = join(out, "run1", k ? `session/console${k + 1}.sav` : "game.sav");
    const before = playTime(saves[k] as Uint8Array);
    const after = existsSync(file) ? playTime(readFileSync(file)) : null;
    console.log(`  console ${k} save: play time ${before} s -> ${after ?? "not sealed"} s`);
    if (after === null || before === null || after <= before)
      problems.push(`console ${k}'s save wasn't written`);
  }
}
if (opt.ref) {
  const ref = new Map(
    readFileSync(opt.ref, "utf8")
      .split("\n")
      .filter(Boolean)
      .map((l) => {
        const [, k, f, h] = l.split(" ");
        return [`${k} ${f}`, h as string] as const;
      }),
  );
  compare(first.hashes, ref, opt.ref, problems);
}
if (opt.twice) {
  const second = await runOnce(join(out, "run2"), saves, first.anchor);
  report(second, "run 2");
  problems.push(...second.problems);
  compare(first.hashes, second.hashes, "run 2", problems);
}
if (opt.shadow) {
  const shadow = await replayShadow(join(out, "shadow"), saves, first);
  console.log(`the server's copy: ${t(shadow.wallMs)} wall, ${shadow.hashes.size} fingerprints`);
  compare(first.hashes, shadow.hashes, "the server's copy", problems);
  if (shadow.hashes.size < first.hashes.size * 0.9)
    problems.push(
      `the server's copy stopped early (${shadow.hashes.size} of ${first.hashes.size} fingerprints)`,
    );
  if (ending)
    for (let k = 0; k < n; k++) {
      const file = (d: string) => join(out, d, k ? `session/console${k + 1}.sav` : "game.sav");
      const same =
        existsSync(file("shadow")) && readFileSync(file("shadow")).equals(readFileSync(file("run1")));
      console.log(`  console ${k}: the server's copy's save is ${same ? "the same" : "DIFFERENT"}`);
      if (!same) problems.push(`console ${k}'s save from the server's copy differs`);
    }
}
console.log(`logs: ${first.log}, fingerprints: ${join(out, "run1", "hashes.txt")}`);
for (const p of problems) console.log(`FAIL ${p}`);
console.log(problems.length ? "FAILED" : "ALL OK");
process.exit(problems.length ? 1 : 0);
