/**
 * The repo's rules that a type can't express, checked by `bun run check`.
 * Each rule finds its violations, and each one says what to do instead.
 * AGENTS.md's rule table points here.
 *
 *   bun scripts/check-rules.ts            check
 *   bun scripts/check-rules.ts --update   rewrite the baseline (after pulling upstream: its own new lines)
 */
import { readdirSync, readFileSync, writeFileSync } from "node:fs";
import { join } from "node:path";

const ROOT = join(import.meta.dirname, "..");
const BASELINE = join(ROOT, "scripts/check-rules-baseline.json");

/** Existing violations a rule tolerates, per file: a count that may only go down. */
type Baseline = Record<string, Record<string, number>>;
/** A violation: its line, and what to do instead. */
type Finding = { line: number; fix: string };

const read = (path: string) => readFileSync(join(ROOT, path), "utf8");
/** Files under `dir` (recursively) whose names match `name`. */
const files = (dir: string, name: RegExp): string[] =>
  readdirSync(join(ROOT, dir), { withFileTypes: true })
    .flatMap((e) =>
      e.isDirectory()
        ? e.name === "node_modules"
          ? []
          : files(`${dir}/${e.name}`, name)
        : name.test(e.name)
          ? [`${dir}/${e.name}`]
          : [],
    )
    .sort();
/** A file's lines with its comments blanked (C and TS), so only code counts. */
const code = (path: string) =>
  read(path)
    .replace(/\/\*[\s\S]*?\*\//g, (c) => c.replace(/[^\n]/g, " "))
    .replace(/\/\/.*$/gm, "")
    .split("\n");

/**
 * Engine C files declare what other files define in headers, not with `extern`
 * where they use it: a type that changes then fails to compile instead of
 * linking wrong, and agents copy one header include instead of a guess.
 * Upstream's own files do it (engine/ is upstream's): those are the baseline.
 */
function externs(): Map<string, Finding[]> {
  const found = new Map<string, Finding[]>();
  for (const file of files("engine/runtime", /\.c$/)) {
    const at = code(file).flatMap((l, i) =>
      /\bextern\b/.test(l) && !/extern\s+"C"/.test(l)
        ? [
            {
              line: i + 1,
              fix: "declare it in the header of the file that defines it and include that (upstream's undeclared globals: engine/runtime/upstream_globals.h)",
            },
          ]
        : [],
    );
    if (at.length) found.set(file, at);
  }
  return found;
}

/**
 * The game's main-RAM addresses that several files read are named once:
 * engine/runtime/dqix_ram.h (C) and apps/web/src/game/ram.ts (TS). A copy of
 * the number (absolute, or from the start of main RAM) anywhere else fails.
 * Upstream's own files keep theirs (input.c, transmog.c, cheats.c): the baseline.
 */
const RAM = {
  GAMESTATE: 0x020f33d8,
  FIELD_PTR: 0x020f33e0,
  PLACE: 0x020fb3f0,
  WALK_FLAG: 0x02109da4,
  MSG_WINDOW: 0x0210781c,
  NOT_BATTLE: 0x02116cc5,
};
const RAM_HOMES = ["engine/runtime/dqix_ram.h", "apps/web/src/game/ram.ts"];
function ramAddresses(): Map<string, Finding[]> {
  const found = new Map<string, Finding[]>();
  const scanned = [
    ...files("engine/runtime", /\.[ch]$/),
    ...files("apps", /\.tsx?$/),
    ...files("packages", /\.ts$/),
  ].filter((f) => !RAM_HOMES.includes(f));
  const numbers = Object.entries(RAM).flatMap(([name, a]) => [
    { name, re: new RegExp(`\\b0x0?${a.toString(16)}u?\\b`, "i") },
    { name, re: new RegExp(`\\b0x0?${(a - 0x02000000).toString(16)}u?\\b`, "i") },
  ]);
  for (const file of scanned) {
    const at = code(file).flatMap((l, i) =>
      numbers
        .filter((n) => n.re.test(l))
        .map((n) => ({
          line: i + 1,
          fix: `use ${n.name} from ${file.endsWith(".c") || file.endsWith(".h") ? "engine/runtime/dqix_ram.h" : "apps/web/src/game/ram.ts"} (in page.evaluate: read it through window.__dqix / window.__visit)`,
        })),
    );
    if (at.length) found.set(file, at);
  }
  return found;
}

/**
 * Pages publish their dev handles typed (apps/web/src/dev.ts): a script that
 * casts `window` to its own guess of them reads whatever it guessed, and
 * keeps "working" after the handle changes (e2e/heroes.ts called an engine
 * export for months after it was removed).
 */
function handleCasts(): Map<string, Finding[]> {
  const found = new Map<string, Finding[]>();
  for (const file of [
    ...files("apps/web/e2e", /\.ts$/),
    ...files("apps/web/src", /\.tsx?$/),
    ...files("scripts", /\.ts$/),
  ]) {
    const text = code(file).join("\n");
    const at = [...text.matchAll(/as unknown as\s*\{[^;]{0,400}?\b(__dqix|__visit)\?*:/g)].map((m) => ({
      line: text.slice(0, m.index).split("\n").length,
      fix: `read window.${m[1]} as it is: it's typed in apps/web/src/dev.ts (add what you need there)`,
    }));
    if (at.length) found.set(file, at);
  }
  return found;
}

const RULES: Record<string, () => Map<string, Finding[]>> = { externs, ramAddresses, handleCasts };

const baseline: Baseline = JSON.parse(read("scripts/check-rules-baseline.json"));
if (process.argv.includes("--update")) {
  const next: Baseline = {};
  for (const [name, find] of Object.entries(RULES))
    next[name] = Object.fromEntries([...find()].map(([f, at]) => [f, at.length]));
  writeFileSync(BASELINE, `${JSON.stringify(next, null, 2)}\n`);
  console.log(`wrote ${BASELINE}`);
  process.exit(0);
}

const failures: string[] = [];
for (const [name, find] of Object.entries(RULES)) {
  const allowed = baseline[name] ?? {};
  const found = find();
  for (const [file, at] of found) {
    const ok = allowed[file] ?? 0;
    if (at.length > ok) for (const f of at) failures.push(`${file}:${f.line}: ${name}: ${f.fix}`);
    else if (at.length < ok)
      failures.push(
        `${file}: ${name} down to ${at.length} from ${ok}: lock it in with bun scripts/check-rules.ts --update`,
      );
  }
  for (const file of Object.keys(allowed))
    if (!found.has(file))
      failures.push(`${file}: no ${name} left: lock it in with bun scripts/check-rules.ts --update`);
}
if (failures.length) {
  for (const f of failures) console.error(f);
  process.exit(1);
}
