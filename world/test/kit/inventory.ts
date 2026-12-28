import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { slots } from "@dqix/wire/menu";
import { advanceMenu, readMenu } from "../../../server/src/menu.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { inventory, readSort } from "../../src/inventory.ts";
import { readHeroRules } from "../../src/stats.ts";
import { flags, member, party, program, ready } from "./reference.ts";

const cartridge = process.env.DQIX_CARTRIDGE;
if (!cartridge) throw Error("Set DQIX_CARTRIDGE");
const p = program(),
  rules = readHeroRules(p.rom);
const c = ready(p, readFileSync(join(cartridge, "field/inn/input.sav")));
for (let i = 0; i < 240 && !(c.game.field_menu() & 1); i++) c.frame({ buttons: 0 });
c.frame({ buttons: 0, menu: "open" });
for (let i = 0; i < 120 && !c.fieldMenu?.ready; i++) c.frame({ buttons: 0 });
assert(c.fieldMenu?.ready && readMenu(c));
const g = c.game as typeof c.game & {
  AddEquipmentToBag_0207c378(bag: number, id: number, count: number, category: number): number;
  AddItemToBag_020a095c(bag: number, id: number, count: number): number;
};
const card = () => {
  const save = p.writeQuickSave(c.memory);
  assert(save);
  return save;
};
function check(save: Uint8Array, h: Hero, context: string) {
  const after = card(),
    expected = save.slice();
  expected.set(h.seal(), slotSize);
  if (Buffer.compare(expected, after)) {
    const diff = [];
    for (let i = 0; i < after.length; i++)
      if (expected[i] !== after[i] && diff.length < 12)
        diff.push([(i - slotSize).toString(16), expected[i], after[i]]);
    throw Error(`${context} ${JSON.stringify(diff)}`);
  }
}
const language = c.view.getUint32(g.gInput.value + 28, true),
  sort = readSort(p.rom, language);
const stacks = Array.from(rules.items.values()).filter((i) => i.category === 8);
for (const item of stacks.slice(0, 12)) g.AddItemToBag_020a095c(party, item.id, 2);
for (const item of rules.items.values())
  if (item.gear) assert(g.AddEquipmentToBag_0207c378(party + 0x1d4, item.id, 1, item.category));
// Organise checks the entire batch before moving the first copy.
const nearFull = stacks.find(
  (item, i) => i > 20 && !(item.flags & (1 << 20)) && !readMenu(c)?.bag.some((x) => x.item === item.id),
);
assert(nearFull);
g.AddItemToBag_020a095c(party, nearFull.id, 98);
for (const id of [1, 2]) c.view.setInt16(member(c, id) + 0x454, nearFull.id, true);
const start = card(),
  h = Hero.read(start.subarray(slotSize));
const beforeGear = readMenu(c);
assert(beforeGear);
let restrictions = 0;
for (const group of beforeGear.wardrobe)
  for (const stack of group.stacks)
    for (const choice of stack.choices) {
      if (!choice.refusal) continue;
      assert.deepEqual(
        inventory(h, rules, { kind: "equip", member: choice.member, slot: group.slot, item: stack.item }),
        [{ kind: "refused", reason: choice.refusal }],
      );
      restrictions++;
    }
assert(restrictions > 0);
check(start, h, "refused equipment");
let steps = 0,
  refusals = 0,
  equipped = 0;
function step(action: Parameters<typeof inventory>[2]) {
  const events = inventory(h, rules, action, sort);
  advanceMenu(c, action);
  const first = events[0];
  assert.equal(first?.kind === "refused" ? first.reason : null, c.menuResult, action.kind);
  if (c.menuResult) refusals++;
  if (action.kind === "transfer" && !c.menuResult && action.to !== "bag") {
    const { from, to } = action;
    const moved = [{ kind: "moved", item: from.item, from: from.member, to: to.member, count: 1 }];
    assert.deepEqual(
      events,
      to.item === null
        ? moved
        : [...moved, { kind: "moved", item: to.item, from: to.member, to: from.member, count: 1 }],
    );
  }
  check(start, h, action.kind);
  steps++;
}
step({ kind: "organise", member: "all" });
assert.equal(c.menuResult, "full");
step({
  kind: "transfer",
  from: { member: "bag", item: nearFull.id },
  to: { member: 1, index: 0, item: nearFull.id },
});
step({
  kind: "transfer",
  from: { member: "bag", item: nearFull.id },
  to: { member: 0, index: 0, item: h.held(0)[0] ?? null },
});
for (const by of ["name", "type"] as const) step({ kind: "sortBag", by });
for (const slot of slots) {
  for (const by of ["type", "name", "equippable"] as const) step({ kind: "sortGear", member: 0, slot, by });
  const group = readMenu(c)?.wardrobe.find((s) => s.slot === slot);
  const first = group?.stacks[0],
    second = group?.stacks[1];
  assert(first && second);
  step({ kind: "moveGear", item: first.item, slot, cell: second.cell, to: second.item });
  step({ kind: "moveGear", item: first.item, slot, cell: second.cell, to: second.item });
  step({ kind: "discardGear", slot, item: first.item });
}
step({ kind: "organise", member: 0 });
for (const item of stacks.slice(0, 6)) {
  step({ kind: "transfer", from: { member: "bag", item: item.id }, to: { member: 0, index: 7, item: null } });
  step({ kind: "transfer", from: { member: "bag", item: item.id }, to: "bag" });
}
const held = h.held(0),
  a = held[0],
  b = held[1];
assert(a && b);
step({ kind: "transfer", from: { member: "bag", item: b }, to: { member: 0, index: 0, item: a } });
step({ kind: "transfer", from: { member: "bag", item: a }, to: { member: 0, index: 0, item: b } });
step({ kind: "transfer", from: { member: 0, index: 0, item: a }, to: { member: 0, index: 1, item: b } });
step({ kind: "transfer", from: { member: 0, index: 1, item: a }, to: "bag" });
step({ kind: "discard", from: { member: 0, index: 0, item: b } });
step({ kind: "organise", member: "all" });
step({ kind: "setLineup", member: 0, row: "back" });
step({ kind: "setLineup", member: 0, row: "front" });
for (const slot of slots) {
  const candidate = readMenu(c)
    ?.wardrobe.find((s) => s.slot === slot)
    ?.stacks.find((s) => s.choices[0]?.refusal === null && !s.cursed);
  if (candidate) step({ kind: "equip", member: 0, slot, item: candidate.item });
  step({ kind: "unequip", member: 0, slot });
}
const cold = ready(p, card()),
  expected = start.slice();
expected.set(h.seal(), slotSize);
assert.equal(Buffer.compare(cold.state(), ready(p, expected).state()), 0);

const at = member(c, 0);
c.view.setUint32(at + 0x950, 0, true);
c.view.setUint16(at + 0x16c, 1, true);
const level = p.rom.file("data/prm/level0.bin"),
  file = 0x810000,
  out = 0x812000;
const debug = g as typeof g & {
  ReadLevelEntries_02082490(out: number, file: number, size: number, level: number, xp: number): number;
  SetLevelStats_02083cbc(at: number, row: number, resistance: number): void;
};
c.memory.set(level, file);
debug.ReadLevelEntries_02082490(out, file, level.length, 1, 0);
debug.SetLevelStats_02083cbc(at, out, out + 60);
const dirty = flags + 0x8c + (0x113f >> 3);
c.memory[dirty] = (c.memory[dirty] ?? 0) & 127;
const baseline = c.memory.slice(0x02000000, 0x02400000);
for (const item of rules.items.values())
  if (item.gear) {
    c.memory.set(baseline, 0x02000000);
    g.AddEquipmentToBag_0207c378(party + 0x1d4, item.id, 1, item.category);
    const save = card(),
      hero = Hero.read(save.subarray(slotSize));
    const slot = slots[item.category];
    assert(slot);
    const events = inventory(hero, rules, { kind: "equip", member: 0, slot, item: item.id });
    assert.equal(g.field_equip(0, item.gear.slot, item.category, item.id), 1);
    assert.equal(events.at(-1)?.kind, "equipped");
    check(save, hero, `equip ${slot} #${equipped}`);
    if (item.flags & (1 << 18)) {
      const action = { kind: "unequip" as const, slot, member: 0 };
      assert.deepEqual(inventory(hero, rules, action), [{ kind: "refused", reason: "cursed" }]);
      advanceMenu(c, action);
      assert.equal(c.menuResult, "cursed");
      check(save, hero, "cursed");
    }
    equipped++;
  }
// Removing the accessory that waived sex restrictions returns the now
// incompatible pieces too. The category slots are not in menu order.
const award = rules.items.get(0x4680);
assert(award?.gear);
const accessory = slots[award.category];
assert(accessory);
let forced = 0;
for (const item of rules.items.values()) {
  if (!item.gear || item.category === 7 || item.flags & (1 << 18)) continue;
  const flags = item.gear.data.getUint32(4, true);
  if (flags & (1 << 29)) continue;
  for (const sex of [0, 1]) {
    if (flags & (1 << (27 + sex)) || !(flags & (1 << (28 - sex)))) continue;
    c.memory.set(baseline, 0x02000000);
    c.memory[at + 0x49c] = ((c.memory[at + 0x49c] ?? 0) & 254) | sex;
    g.AddEquipmentToBag_0207c378(party + 0x1d4, award.id, 1, award.category);
    assert.equal(g.field_equip(0, award.gear.slot, award.category, award.id), 1);
    g.AddEquipmentToBag_0207c378(party + 0x1d4, item.id, 1, item.category);
    assert.equal(g.field_equip(0, item.gear.slot, item.category, item.id), 1);
    const save = card(),
      hero = Hero.read(save.subarray(slotSize));
    const events = inventory(hero, rules, { kind: "unequip", member: 0, slot: accessory });
    assert.equal(g.field_equip(0, award.gear.slot, award.category, -1), 1);
    assert(events.some((e) => e.kind === "equipped" && e.previous === item.id));
    check(save, hero, "forced removal");
    forced++;
  }
}
assert(forced > 0);
console.log({ steps, refusals, equipped, restrictions, forced });
