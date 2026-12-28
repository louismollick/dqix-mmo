// The private judge owns Unicorn, the symbol mappings and the ARM fixtures.
// Require its negative control and a complete set of observed calls.
import assert from "node:assert/strict";
import { join } from "node:path";

const judge = process.env.DQIX_JUDGE ?? "";
if (!judge) throw Error("Set DQIX_JUDGE to the private original-judge directory");
function run(part: string, expected: string, count: number) {
  const result = Bun.spawnSync(["sh", join(judge, "rerun"), part], { cwd: judge, timeout: 300000 });
  assert.equal(result.exitCode, 0, result.stderr.toString());
  const rows = result.stdout.toString().trim().split("\n").filter(Boolean);
  assert.equal(rows.length, count, part);
  for (const line of rows) {
    const fields = line.split(" ");
    assert.equal(fields[4], expected, part);
    if (expected === "ok") assert.equal(Number(fields[5]), 0);
    else assert(Number(fields[5]) > 0);
  }
  console.log(part, rows.length, expected);
}
run("negative", "diff", 1);
run("turn", "ok", 23);
