import { existsSync, readdirSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";

const world = join(import.meta.dir, "..");
const kit = join(world, "test/kit");
const root = process.env.DQIX_FIXTURES ?? join(homedir(), ".local/share/dqix-mmo-next/fixtures");
const env = {
  ...process.env,
  DQIX_DEEP: "1",
  DQIX_GROTTO: process.env.DQIX_GROTTO ?? join(root, "grotto"),
  DQIX_JOINED_TRIAL: process.env.DQIX_JOINED_TRIAL ?? join(root, "joined"),
  DQIX_REVIEW_TRIAL: process.env.DQIX_REVIEW_TRIAL ?? join(root, "joined-review-3"),
  DQIX_CARTRIDGE: process.env.DQIX_CARTRIDGE ?? join(root, "cartridge"),
  DQIX_ORIGINAL_RULES: process.env.DQIX_ORIGINAL_RULES ?? join(root, "original-rules"),
  DQIX_BATTLE_TRIAL: process.env.DQIX_BATTLE_TRIAL ?? join(root, "battle-2"),
  DQIX_STORY_TRIAL: process.env.DQIX_STORY_TRIAL ?? join(root, "story"),
};
for (const path of [
  join(world, "build/rules.wasm"),
  join(world, "build/rules.json"),
  join(process.env.DQIX_BUILD ?? join(world, "../game/build"), "game.wasm"),
  ...["story-saves", "second-movie/saves", "player-saves"].map((dir) => join(root, dir)),
  env.DQIX_CARTRIDGE,
  env.DQIX_ORIGINAL_RULES,
  env.DQIX_BATTLE_TRIAL,
  env.DQIX_STORY_TRIAL,
])
  if (!existsSync(path)) throw Error(`Missing deep check input: ${path}`);
if (!process.env.DQIX_ROM || !existsSync(process.env.DQIX_ROM)) throw Error("Set DQIX_ROM");
if (!process.env.DQIX_JUDGE || !existsSync(join(process.env.DQIX_JUDGE, "rerun")))
  throw Error("Set DQIX_JUDGE to the private original-judge directory");

const helpers = new Set(["compare.ts", "instrument.ts", "reference.ts"]);
const parts = readdirSync(kit)
  .filter((name) => name.endsWith(".ts") && !helpers.has(name))
  .sort();
const results = new Map<string, string>();
async function run(name: string, args: string[]) {
  const child = Bun.spawn([process.execPath, ...args], { env, cwd: world, stdout: "pipe", stderr: "pipe" });
  const [code, out, err] = await Promise.all([child.exited, child.stdout.text(), child.stderr.text()]);
  if (
    code !== 0 ||
    (name === "world" && !/\b0 fail\b/.test(err)) ||
    (name === "world" && /\b[1-9]\d* skip/.test(err))
  ) {
    console.error(name, out, err);
    process.exitCode = 1;
    results.set(name, "FAILED");
    return;
  }
  const counts = name === "world" ? err.match(/\d+ pass/)?.[0] : out.trim().replace(/\s+/g, " ");
  if (!counts) throw Error(`No result from ${name}`);
  results.set(name, counts);
  console.log("Passed", name);
}
// Each comparison owns a fresh console. Keep at most two heavy jobs active,
// and run the two drivers that launch their own subprocesses alone.
for (const name of ["ds.ts", "fault.ts"]) {
  const index = parts.indexOf(name);
  if (index < 0) throw Error(`Missing kit driver: ${name}`);
  parts.splice(index, 1);
  await run(name, [join(kit, name)]);
}
async function worker() {
  for (let part = parts.shift(); part; part = parts.shift()) await run(part, [join(kit, part)]);
}
await Promise.all([
  worker(),
  (async () => {
    await run("world", ["test", "--timeout", "600000", "./test", "../server/test/rooms/restore.test.ts"]);
    await worker();
  })(),
]);
console.log("\nComparison".padEnd(24), "Counts");
for (const [part, counts] of [...results].sort()) console.log(part.padEnd(23), counts);
