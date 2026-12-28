import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { fieldActions, fieldUse, readField } from "../../src/field.ts";
import { healAll } from "../../src/healing.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { readHeroRules } from "../../src/stats.ts";
import { member, party, program, ready } from "./reference.ts";

const cartridge = process.env.DQIX_CARTRIDGE;
if (!cartridge) throw Error("Set DQIX_CARTRIDGE");
const p = program(),
  rules = readHeroRules(p.rom),
  field = readField(p.rom, rules);
const c = ready(p, readFileSync(join(cartridge, "field/inn/input.sav")));
for (let i = 0; i < 240 && !(c.game.field_menu() & 1); i++) c.frame({ buttons: 0 });
c.frame({ buttons: 0, menu: "open" });
for (let i = 0; i < 120 && !c.fieldMenu?.ready; i++) c.frame({ buttons: 0 });
assert(c.fieldMenu?.ready);
const g = c.game as typeof c.game & {
  ReadLevelEntries_02082490(out: number, file: number, size: number, level: number, xp: number): number;
  SetLevelStats_02083cbc(at: number, row: number, resistance: number): void;
  AddEquipmentToBag_0207c378(bag: number, id: number, count: number, category: number): number;
  AddItemToBag_020a095c(bag: number, id: number, count: number): number;
};
const card = () => {
  const save = p.writeQuickSave(c.memory);
  assert(save);
  return save;
};
const at = member(c, 0);
const random = () => ({ hi: c.view.getUint32(0x2108de0, true), lo: c.view.getUint32(0x2108ddc, true) });
const ordinary = [...rules.items.values()].filter((item) => item.category === 8);
for (const item of ordinary) g.AddItemToBag_020a095c(party, item.id, 2);
const baseline = c.memory.slice(0x02000000, 0x02400000);
let usable = 0,
  refused = 0,
  steps = 0;
function check(start: Uint8Array, h: Hero, name: string) {
  const actual = card(),
    expected = start.slice();
  expected.set(h.seal(), slotSize);
  if (Buffer.compare(expected, actual)) {
    const diff = [];
    for (let i = 0; i < actual.length; i++)
      if (expected[i] !== actual[i] && diff.length < 15)
        diff.push([(i - slotSize).toString(16), expected[i], actual[i]]);
    throw Error(`${name} ${JSON.stringify(diff)}`);
  }
  steps++;
}
for (const { id: item } of ordinary) {
  const effect = g.field_effect(item),
    a = field.items.get(item);
  if (!effect && a?.effect !== 29) {
    const start = card(),
      h = Hero.read(start.subarray(slotSize));
    assert.deepEqual(
      fieldUse(h, field, random(), { kind: "use", from: { member: "bag", item }, target: 0 }),
      [{ kind: "refused", reason: "native" }],
    );
    check(start, h, "refusal");
    refused++;
    continue;
  }
  assert(a);
  if (effect) assert.equal((effect >>> 5) & 127, a.effect);
  usable++;
  for (const injured of [true, false]) {
    c.memory.set(baseline, 0x02000000);
    c.view.setUint32(at + 0x18, a.effect === 18 ? 1 : injured ? 2 : 0, true);
    c.view.setUint16(at + 0x1c, a.effect === 18 ? 0 : injured ? 1 : c.view.getUint16(at + 0x6c, true), true);
    c.view.setUint16(at + 0x1e, injured ? 0 : c.view.getUint16(at + 0x6e, true), true);
    const start = card(),
      h = Hero.read(start.subarray(slotSize)),
      r = random();
    const events = fieldUse(h, field, r, {
      kind: "use",
      from: { member: "bag", item },
      target: a.party ? "party" : 0,
    });
    const result = g.field_use(4, 0, item, 0);
    const name: string = JSON.stringify({ id: a.id, injured, events, result });
    assert.equal(events[0]?.kind !== "refused", !!result, name);
    assert.deepEqual(r, random(), name);
    check(start, h, name);
  }
}

let lists = 0,
  casts = 0;
for (let job = 0; job <= 12; job++)
  for (const learned of [0, 255]) {
    c.memory.set(baseline, 0x02000000);
    c.view.setUint32(at + 0x950, job, true);
    c.view.setUint16(at + 0x16c + job * 2, 99, true);
    c.memory.fill(learned, at + 0x8ec, at + 0x919);
    const list = g.field_actions(0),
      h = Hero.read(card().subarray(slotSize));
    const native = Array.from({ length: c.view.getUint16(list + 18, true) }, (_, i) =>
      c.view.getUint16(list + 24 + 4 * i, true),
    );
    assert.deepEqual([...fieldActions(h.party(0), field)], native, `job ${job}, learned ${learned}`);
    lists++;
  }
for (const a of field.actions.values()) {
  if (![0x1e, 0x1f, 0x20, 0x21, 0x22, 0x23, 0xa2, 0xa4, 0xd1, 0x310].includes(a.id)) continue;
  for (const injured of [true, false])
    for (const discount of [true, false]) {
      c.memory.set(baseline, 0x02000000);
      c.view.setUint32(at + 0x950, 0, true);
      c.view.setUint16(at + 0x16c, 1, true);
      c.memory.fill(255, at + 0x8ec, at + 0x919);
      if (!discount) c.view.setUint8(at + 0x8ec + 32, 191);
      c.view.setUint32(at + 0x18, injured ? 2 : 0, true);
      c.view.setUint16(at + 0x1c, injured ? 1 : c.view.getUint16(at + 0x6c, true), true);
      c.view.setUint16(at + 0x1e, 255, true);
      const start = card(),
        h = Hero.read(start.subarray(slotSize)),
        r = random();
      const events = fieldUse(h, field, r, {
        kind: "cast",
        member: 0,
        action: a.id,
        target: a.party ? "party" : 0,
      });
      const result = g.field_use(0, 0, a.id, -1);
      const name: string = JSON.stringify({ id: a.id, injured, discount, events, result });
      assert.equal(events[0]?.kind !== "refused", !!result, name);
      assert.deepEqual(r, random(), name);
      check(start, h, name);
      casts++;
    }
}
for (const item of rules.items.values()) {
  if (!item.gear || !(item.flags & (1 << 18))) continue;
  c.memory.set(baseline, 0x02000000);
  c.view.setUint32(at + 0x950, 0, true);
  c.view.setUint16(at + 0x16c, 1, true);
  const level = p.rom.file("data/prm/level0.bin");
  c.memory.set(level, 0x810000);
  g.ReadLevelEntries_02082490(0x812000, 0x810000, level.length, 1, 0);
  g.SetLevelStats_02083cbc(at, 0x812000, 0x812000 + 60);
  c.memory.fill(255, at + 0x8ec, at + 0x919);
  c.view.setUint16(at + 0x1e, 30, true);
  g.AddEquipmentToBag_0207c378(party + 0x1d4, item.id, 1, item.category);
  assert.equal(g.field_equip(0, item.gear.slot, item.category, item.id), 1);
  c.view.setUint32(at + 0x18, 4, true);
  const start = card(),
    h = Hero.read(start.subarray(slotSize)),
    r = random();
  const events = fieldUse(h, field, r, { kind: "cast", member: 0, action: 0xd1, target: 0 });
  assert.equal(events[0]?.kind, "cured");
  assert.equal(g.field_use(0, 0, 0xd1, -1), 1);
  assert.deepEqual(r, random());
  check(start, h, "curse");
  casts++;
}
for (const id of [0x26, 0x27])
  for (let n = 0; n < 100; n++) {
    c.memory.set(baseline, 0x02000000);
    c.view.setUint32(at + 0x950, 0, true);
    c.view.setUint16(at + 0x16c, 1, true);
    c.memory.fill(255, at + 0x910, at + 0x919);
    c.view.setUint16(at + 0x1e, 255, true);
    const other = member(c, 1);
    c.view.setUint32(other + 0x18, n % 2 ? 7 : 1, true);
    c.view.setUint16(other + 0x1c, 0, true);
    c.view.setUint32(0x2108ddc, n, true);
    const start = card(),
      h = Hero.read(start.subarray(slotSize)),
      r = random();
    const events = fieldUse(h, field, r, { kind: "cast", member: 0, action: id, target: 1 });
    const result = g.field_use(0, 1, id, -1);
    const name: string = JSON.stringify({ id, n, events, result });
    assert.equal(events[0]?.kind !== "refused", !!result, name);
    assert.deepEqual(r, random(), name);
    check(start, h, name);
    casts++;
  }
console.log({ usable, refused, steps, lists, casts });
let healed = 0;
for (const job of [2, 5, 6, 9, 10, 11, 12])
  for (const level of [1, 15, 99])
    for (const mp of [0, 2, 7, 90])
      for (const size of [0, 155, 550])
        for (const status of [0, 2]) {
          c.memory.set(baseline, 0x02000000);
          for (let id = 0; id < 4; id++) {
            const who = member(c, id);
            c.view.setUint32(who + 0x950, job, true);
            c.view.setUint16(who + 0x16c + job * 2, level, true);
            c.memory.fill(255, who + 0x910, who + 0x919);
            c.view.setUint32(who + 0x18, status, true);
            if (size) c.view.setUint16(who + 0x6c, size, true);
            c.view.setUint16(who + 0x1c, 1 + id, true);
            c.view.setUint16(who + 0x1e, mp, true);
          }
          const start = card(),
            h = Hero.read(start.subarray(slotSize)),
            r = random();
          const events = healAll(h, field, r);
          const result = g.field_use(0, 0, 0, -2);
          const name: string = JSON.stringify({
            job,
            level,
            mp,
            size,
            status,
            result,
            events: events.slice(0, 4),
          });
          assert.equal(events[0]?.kind !== "refused", result === 1, name);
          assert.deepEqual(r, random(), name);
          check(start, h, name);
          healed++;
        }
console.log({ healed });
