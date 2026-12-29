import { execFileSync } from "node:child_process";
import { createHash } from "node:crypto";
import { readdirSync, readFileSync, renameSync, writeFileSync } from "node:fs";
import { join, relative } from "node:path";
import { storyFile } from "./inputs.ts";

export const secondMovie = join(process.env.DQIX_CARTRIDGE ?? "", "../second-movie/selected");

type Hashes = Record<string, string>;
type Results = Record<string, string[]>;
type Baseline = { commit: string; inputs: Hashes; results: Results };

function required(key: string) {
  const value = process.env[key];
  if (!value) throw Error(`Missing ${key}`);
  return value;
}

// Paths on the recording machine are irrelevant. Pin every file by its fixture-relative name.
function inputs() {
  const hashes: Hashes = {};
  function add(name: string, file: string) {
    hashes[name] = createHash("sha256").update(readFileSync(file)).digest("hex");
  }
  // A checked replay also compares with the pinned normal build. Deploy always checks the actual binary.
  const normal = join(import.meta.dir, "../../game/build");
  const build = import.meta.main ? (process.env.DQIX_BUILD ?? normal) : normal;
  for (const name of ["game.wasm", "game.json"]) add(name, join(build, name));
  for (const key of ["DQIX_ROM", "DQIX_BASE_SAVE", "DQIX_MOVIE_INPUT"]) add(key, required(key));
  function folder(key: string, filter = /.*/, dir = required(key)) {
    for (const entry of readdirSync(dir, { recursive: true, withFileTypes: true })) {
      if (!entry.isFile() || entry.name.startsWith(".") || !filter.test(entry.name)) continue;
      const path = join(entry.parentPath, entry.name);
      add(join(key, relative(dir, path)), path);
    }
  }
  folder("DQIX_CARTRIDGE");
  folder("second-movie", /.*/, secondMovie);
  folder("DQIX_ORIGINAL_RULES");
  folder("DQIX_MOVIE_SCREENS");
  folder("DQIX_QUESTS");
  folder("DQIX_PARTY_SAVES", /\.sav$/);
  folder("DQIX_STORY_SAVES", /\.sav$/);
  folder("DQIX_HARVEST_DIR", /\.ram\.gz$/);
  return hashes;
}

const keys = (a: object, b: object) => new Set([...Object.keys(a), ...Object.keys(b)]);
const git = (...args: string[]) => execFileSync("git", args, { encoding: "utf8" }).trim();

export function baseline(rebuild: boolean) {
  const file = join(required("DQIX_STORY_SAVES"), "..", storyFile);
  const old: Baseline = JSON.parse(readFileSync(file, "utf8"));
  if (!/^[a-f0-9]{40}$/.test(old.commit)) throw Error("Invalid reference commit");
  git("cat-file", "-e", `${old.commit}^{commit}`);
  const current = inputs();
  if (!rebuild) {
    if (old.results?.lounge?.length !== 1) throw Error("Missing lounge result");
    for (const key of keys(old.inputs, current))
      if (old.inputs[key] !== current[key]) throw Error(`Changed or missing fixture: ${key}`);
    for (const key of Object.keys(current)) {
      if (!key.startsWith("DQIX_STORY_SAVES/")) continue;
      const name = key.slice("DQIX_STORY_SAVES/".length);
      if (!old.results[name]?.length) throw Error(`Missing expected results for ${name}`);
    }
    console.log(`Reference ${old.commit}, ${Object.keys(current).length} inputs`);
    return { expected: old.results };
  }
  if (process.env.DQIX_BUILD || git("status", "--porcelain"))
    throw Error("Rebuild from a clean commit with the normal debug build");
  const commit = git("rev-parse", "HEAD");
  function record(results: Results, reasons: Hashes) {
    let missing = 0;
    const changes: Hashes = {};
    function compare(key: string, from?: string, to?: string) {
      if (from === to) return;
      const change = `${key} ${from ?? "-"} -> ${to ?? "-"}`;
      const value = reasons[change];
      const reason = typeof value === "string" ? value.trim() : "";
      console.log(reason ? `${change} ${reason}` : change);
      if (!reason) missing++;
      else changes[change] = reason;
    }
    for (const key of keys(old.inputs, current)) compare(key, old.inputs[key], current[key]);
    for (const name of keys(old.results, results)) {
      const before = old.results[name] ?? [],
        after = results[name] ?? [];
      for (let i = 0; i < Math.max(before.length, after.length); i++)
        compare(`${name}:${i}`, before[i], after[i]);
    }
    if (missing || Object.keys(changes).length !== Object.keys(reasons).length)
      throw Error(`Supply one reason per change (${missing} missing). Baseline unchanged.`);
    if (git("rev-parse", "HEAD") !== commit || git("status", "--porcelain"))
      throw Error("Checkout changed during replay");
    if (!Bun.deepEquals(current, inputs())) throw Error("Inputs changed during replay");
    const next = { commit, inputs: current, results, changes };
    writeFileSync(`${file}.tmp`, JSON.stringify(next), { mode: 0o600, flag: "wx" });
    renameSync(`${file}.tmp`, file);
    console.log(`Recorded ${commit}`);
  }
  return { record };
}

if (import.meta.main) baseline(false);
