import assert from "node:assert/strict";
import { preview as original } from "../../../server/src/menu-attributes.ts";
import { restrictions } from "../../src/items.ts";
import { derivedStats, levelEntry, preview, readHeroRules } from "../../src/stats.ts";
import { field } from "./items.ts";
import { member } from "./reference.ts";

const { c, p, h, items, table } = field();
const rules = readHeroRules(p.rom, items);
const g = c.game as typeof c.game & {
  ReadLevelEntries_02082490(out: number, data: number, size: number, level: number, xp: number): number;
  SetLevelStats_02083cbc(m: number, row: number, resistance: number): void;
  CalculatePartyMemberStats_02083e28(m: number, out: number): void;
  CopyItemData_020836e4(to: number, from: number): void;
  FindItemData_020dedd0(table: number, id: number): number;
};
const at = member(c, 0),
  m = h.party(h.order.indexOf(0));
const file = 0x810000,
  out = 0x812000;
const attributes = [
  "strength",
  "agility",
  "resilience",
  "deftness",
  "charm",
  "magicalMending",
  "magicalMight",
  "maxHp",
  "maxMp",
] as const;
const packed = (p: number, i: number) =>
  (c.view.getUint32(p + 4 * Math.floor(i / 3), true) >>> (10 * (i % 3))) & 1023;
function wear() {
  for (const [slot, id] of m.equipment.entries()) {
    const entry = at + 0x194 + (slot + (slot >= 2 ? 1 : 0)) * 32;
    if (id > 0) g.CopyItemData_020836e4(entry, g.FindItemData_020dedd0(table, id));
    else c.view.setInt16(entry + 24, -1, true);
  }
}
let levels = 0,
  previews = 0,
  totals = 0;
function check() {
  const stats = derivedStats(m, rules);
  c.view.setUint16(at + 28, m.stat("hp"), true);
  c.view.setUint16(at + 30, m.stat("mp"), true);
  g.CalculatePartyMemberStats_02083e28(at, 0);
  for (const [i, name] of attributes.entries()) if (i < 7) assert.equal(stats[name], packed(at, i), name);
  for (const [i, name] of (["maxHp", "maxMp", "attack", "defense"] as const).entries())
    assert.equal(stats[name], c.view.getUint16(at + 0x6c + 2 * i, true), name);
  assert.equal(stats.hp, c.view.getUint16(at + 28, true));
  assert.equal(stats.mp, c.view.getUint16(at + 30, true));
  assert.equal(stats.style, packed(at + 12, 0));
  totals++;
}
wear();
for (let job = 0; job <= 12; job++) {
  const data = p.rom.file(`data/prm/level${job}.bin`);
  c.memory.set(data, file);
  m.vocation = job;
  c.view.setUint32(at + 0x950, job, true);
  for (let level = 1; level <= 99; level++) {
    const row = levelEntry(rules, job, level);
    const next = level < 99 ? levelEntry(rules, job, level + 1) : null;
    const hit = g.ReadLevelEntries_02082490(out, file, data.length, level, next?.xp ?? row.xp);
    assert.equal(c.view.getUint32(out, true), row.xp);
    assert.equal(c.view.getUint16(out + 4, true) >>> 7, row.points);
    for (const [i, name] of attributes.entries()) assert.equal(row[name], packed(out + 8, i), name);
    if (next && job !== 0) assert.equal(hit, level + 1);
    levels++;
    g.SetLevelStats_02083cbc(at, out, out + 60);
    m.levels[job] = level;
    m.skills.bytes.fill(level % 2 ? 0 : 255);
    c.memory.set(m.skills.bytes, at + 0x8ec);
    check();
  }
}
m.vocation = 0;
c.view.setUint32(at + 0x950, 0, true);

c.memory.set(p.rom.file("data/prm/level0.bin"), file);
g.ReadLevelEntries_02082490(out, file, p.rom.file("data/prm/level0.bin").length, 99, 0);
g.SetLevelStats_02083cbc(at, out, out + 60);
for (const learned of [0, 255]) {
  m.skills.bytes.fill(learned);
  c.memory.set(m.skills.bytes, at + 0x8ec);
  for (const item of items.values())
    if (item.gear) {
      assert.equal(restrictions(m, 0, item), 0);
      for (const equip of [false, true]) {
        assert.deepEqual(preview(m, rules, item, equip), original(c, 0, item.id, equip));
        previews++;
      }
      m.equipment[item.gear.slot] = item.id;
      wear();
      check();
    }
}
console.log({ levels, previews, totals });
