import assert from "node:assert/strict";
import { Accounts, openDatabase } from "../../../server/src/accounts.ts";
import { Game } from "../../../server/src/game.ts";
import { readStarters, startingCompanions } from "../../src/starting.ts";
import { readHeroRules } from "../../src/stats.ts";
import { program, state } from "./reference.ts";

const p = program(),
  db = openDatabase(":memory:");
const rules = readHeroRules(p.rom);
let cases = 0;
for (const language of [1, 2, 3, 4, 5] as const) {
  const accounts = new Accounts(db),
    id = accounts.provision().id,
    hero = accounts.create(id)?.id;
  assert(hero);
  const c = (await Game.open(db, p, hero, null, language)).console.copy();

  const g = c.game as typeof c.game & { CreateStartingPattyMembers_0201099c(state: number): void };

  const data = readStarters(p.rom, language, p.modules);
  for (let seed = 0; seed < 128; seed++) {
    c.memory.fill(0, state + 0x3984, state + 0x3984 + 3 * 572);
    c.memory[state + 0x5690] = 0;
    const r = { hi: seed, lo: seed * 31 };
    c.view.setUint32(0x2108ddc, r.lo, true);
    c.view.setUint32(0x2108de0, r.hi, true);
    g.CreateStartingPattyMembers_0201099c(state);
    const roster = startingCompanions(data, rules, r);
    assert.equal(c.memory[state + 0x5690], 3);
    assert.equal(r.lo, c.view.getUint32(0x2108ddc, true));
    assert.equal(r.hi, c.view.getUint32(0x2108de0, true));
    for (const [i, m] of roster.entries()) {
      const at = state + 0x3984 + 572 * i;
      const diff = Array.from(m.record.entries())
        .filter(([n, b]) => b !== c.memory[at + n])
        .map(([n, b]) => [n.toString(16), b, c.memory[at + n]].join("/"));
      assert.equal(diff.length, 0, diff.slice(0, 20).join(" "));
      cases++;
    }
  }
}
db.close();
console.log({ cases });
