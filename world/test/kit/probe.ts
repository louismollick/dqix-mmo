// Non-shop controls exercise the recorder with both RNG implementations.
// Run on disposable state with the same exports as the comparison build.
import assert from "node:assert/strict";
import { Console } from "../../../server/src/console.ts";
import { probe, record } from "./reference.ts";

const source = probe(/RaiseTensionStage_|InitNPC_/);
const c = new Console(source.p, { bootTime: 0 });
const game = c.game as typeof c.game & {
  RaiseTensionStage_0208767c(stats: number, random: number): number;
  InitNPC_020404c0(npc: number): void;
  _Z10SeedRandomP6Randomy(random: number, seed: bigint): void;
};
const at = 0x800000,
  random = at + 0x1000;
game._Z10SeedRandomP6Randomy(random, 1n);
c.memory[at + 0x24] = 3;
const t = record(source, c, () => {
  game.RaiseTensionStage_0208767c(at, random);
  game.InitNPC_020404c0(at);
});
assert.equal(t.draws.length, 2);
assert.deepEqual(
  t.draws.map((d) => d.caller),
  ["RaiseTensionStage_0208767c", "InitNPC_020404c0"],
);
assert.equal(t.draws[0]?.generator, random);
assert.equal(t.draws[0]?.value, c.view.getUint32(random + 4, true));
assert.equal(((t.draws[1]?.value ?? -1) % 2000) + 2000, c.view.getInt32(at + 4, true));
assert(t.inputs.has(at + 0x24) && t.writes.has(at + 4) && t.writes.has(random));
assert(t.coverage.hit > 0 && t.coverage.hit <= t.coverage.possible);
console.log("Recorded two random draws with callers and results", t.coverage);
