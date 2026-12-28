import assert from "node:assert/strict";
import { readdirSync, readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { readCollection } from "../../../server/src/collection.ts";
import {
  award,
  chooseTitle,
  earned,
  monster,
  obtained,
  readAccolades,
  setMonster,
} from "../../src/collection.ts";
import { importCard } from "../../src/save.ts";
import { field } from "./items.ts";
import { state } from "./reference.ts";

const { p, c, h, items } = field();
const table = readAccolades(p.rom);
const g = c.game as typeof c.game & {
  SetDefeatedMonsterListEntries_020abe84(table: number, ids: number, entries: number, count: number): number;
  AwardAccolades_ov023_021ed724(table: number, ids: number, count: number): number;
};
const ids = 0x810000,
  entries = 0x820000;
function equal() {
  for (const [bytes, at] of [
    [h.monsters, 0x75f0],
    [h.records, 0x7504],
  ] as const)
    assert.equal(Buffer.compare(bytes, c.memory.subarray(state + at, state + at + bytes.length)), 0);
}
equal();
let records = 0,
  awards = 0,
  titles = 0,
  imports = 0;
for (let id = 1; id <= 308; id++)
  for (const n of [0, 1, 1023]) {
    const old = c.view.getUint32(state + 0x75f0 + 4 * (id - 1), true);
    const entry = { defeats: n, complete: id % 2 === 0, first: id % 128, second: 127 - (id % 128) };
    c.view.setInt16(ids, id, true);
    c.view.setUint32(
      entries,
      (old & 0xfe000000) | n | (+entry.complete << 10) | (entry.first << 11) | (entry.second << 18),
      true,
    );
    assert(g.SetDefeatedMonsterListEntries_020abe84(0, ids, entries, 1));
    setMonster(h, id, entry);
    assert.deepEqual(monster(h, id), entry);
    equal();
    records++;
  }
assert.equal(table.size, 444);
for (const id of table.keys()) {
  if (earned(h).has(id)) continue;
  assert.equal(chooseTitle(h, table, id).kind, "refused");
  c.view.setInt16(ids, id, true);
  const first = g.AwardAccolades_ov023_021ed724(entries, ids, 1);
  assert.deepEqual(award(h, table, [id, id]), [{ kind: "accolade", id, first: !!first }]);
  equal();
  const bits = id & 255;
  h.profile[3] = bits;
  assert.equal(chooseTitle(h, table, id).kind, "title");
  assert.equal(h.profile[3], (bits | 32) & 191);
  assert.equal(h.title, id);
  awards++;
  titles++;
}
const root = process.env.DQIX_FIXTURES ?? join(homedir(), ".local/share/dqix-mmo-next/fixtures");
for (const dir of ["story-saves", "second-movie/saves", "player-saves"])
  for (const f of readdirSync(join(root, dir))) {
    if (!f.endsWith(".sav")) continue;
    const card = readFileSync(join(root, dir, f)),
      hero = importCard(card).hero;
    const native = readCollection(card);
    assert(native);
    const { wardrobe, inventory } = obtained(hero, items);
    assert.equal(wardrobe.length, native.tallies.wardrobe.have);
    assert.equal(inventory.length, native.tallies.items.have);
    assert.equal(
      Array.from({ length: 307 }, (_, i) => monster(hero, i + 1)).filter((x) => x.defeats).length,
      native.tallies.bestiary.have,
    );
    imports++;
  }
assert.equal(imports, 1250);
console.log({ records, awards, titles, imports });
