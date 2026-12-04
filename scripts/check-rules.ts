/**
 * The repo's rules that a type can't express, checked by `bun run check`.
 * Each rule is one function returning its failures; every failure says what
 * to do instead. AGENTS.md's rule table points here.
 *
 *   bun scripts/check-rules.ts            check
 *   bun scripts/check-rules.ts --update   rewrite the baseline (after pulling upstream: its own new lines)
 */
import { readdirSync, readFileSync, writeFileSync } from "node:fs";
import { join } from "node:path";

const ROOT = join(import.meta.dirname, "..");
const BASELINE = join(ROOT, "scripts/check-rules-baseline.json");

/** Existing lines a rule tolerates, per file: a count that may only go down. */
type Baseline = Record<string, Record<string, number>>;
type Failure = string;

const read = (path: string) => readFileSync(join(ROOT, path), "utf8");
const lines = (path: string) => read(path).split("\n");
const files = (dir: string, ext: string) =>
  readdirSync(join(ROOT, dir))
    .filter((f) => f.endsWith(ext))
    .map((f) => `${dir}/${f}`)
    .sort();

/**
 * Engine C files declare what other files define in headers, not with `extern`
 * where they use it: a type that changes then fails to compile instead of
 * linking wrong, and agents copy one header include instead of a guess.
 * Upstream's own files do it (engine/ is upstream's): those lines are the baseline.
 */
function externs(): Map<string, number[]> {
  const found = new Map<string, number[]>();
  for (const file of files("engine/runtime", ".c")) {
    const at: number[] = [];
    lines(file).forEach((l, i) => {
      const code = l.replace(/\/\*.*?\*\/|\/\/.*$/g, "");
      if (/\bextern\b/.test(code) && !/extern\s+"C"/.test(code)) at.push(i + 1);
    });
    if (at.length) found.set(file, at);
  }
  return found;
}

const RULES: Record<string, { find: () => Map<string, number[]>; fix: string }> = {
  externs: {
    find: externs,
    fix: "declare it in the header of the file that defines it and include that (upstream's undeclared globals: engine/runtime/upstream_globals.h)",
  },
};

const baseline: Baseline = JSON.parse(read("scripts/check-rules-baseline.json"));
if (process.argv.includes("--update")) {
  const next: Baseline = {};
  for (const [name, rule] of Object.entries(RULES))
    next[name] = Object.fromEntries([...rule.find()].map(([f, at]) => [f, at.length]));
  writeFileSync(BASELINE, `${JSON.stringify(next, null, 2)}\n`);
  console.log(`wrote ${BASELINE}`);
  process.exit(0);
}

const failures: Failure[] = [];
for (const [name, rule] of Object.entries(RULES)) {
  const allowed = baseline[name] ?? {};
  const found = rule.find();
  for (const [file, at] of found) {
    const ok = allowed[file] ?? 0;
    if (at.length > ok)
      failures.push(`${file}: ${at.length} ${name} (lines ${at.join(", ")}), ${ok} allowed: ${rule.fix}`);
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
