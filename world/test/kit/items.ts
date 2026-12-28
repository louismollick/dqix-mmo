import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { slots } from "../../../server/src/menu.ts";
import { resumeSlot } from "../../../server/src/save.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { giveItem, itemCount, itemFile, readItems, restrictions, takeItem } from "../../src/items.ts";
import { flags, member, party, program, ready, state } from "./reference.ts";
import { checkBags, decode } from "./saves.ts";

export function field() {
  const cartridge = process.env.DQIX_CARTRIDGE;
  if (!cartridge) throw Error("Set DQIX_CARTRIDGE");
  const save = readFileSync(join(cartridge, "field/shop/input.sav"));
  const offset = resumeSlot(save);
  assert.notEqual(offset, null);
  const slot = save.subarray(offset ?? 0, (offset ?? 0) + slotSize);
  const p = program(),
    c = ready(p, save),
    h = Hero.read(slot);
  decode(c, h, slot);
  const items = readItems(p.rom, p.modules);
  const table = 0x0402000c;
  c.game.field_item_flags(1);
  assert.equal(items.size, c.view.getUint16(table, true));
  return { h, p, c, items, table };
}
if (import.meta.main) {
  const { h, c, p, items, table } = field();
  const g = c.game as typeof c.game & {
    FindItemData_020dedd0(table: number, id: number): number;
    GetItemBuyPrice_020de194(row: number): number;
    AddItemToEquipmentBag_0207d134(ctx: number, id: number, count: number): number;
    AddItemToImportantBag_0207d200(ctx: number, id: number, count: number): number;
    AddItemToBagThenHeldItems_0207cf30(ctx: number, id: number, count: number, overflow: number): number;
    RemoveItemFromBagsOrHeldItems_02086d88(party: number, id: number): number;
  };
  const context = 0x810000;
  c.view.setUint32(context + 0x2c, table, true);
  const id = h.order[0];
  assert(id !== undefined);
  const at = member(c, id),
    m = h.party(0);
  let eligibility = 0,
    additions = 0,
    removals = 0;
  const same = (base: number, values: ArrayBufferView) => {
    const bytes = new Uint8Array(values.buffer, values.byteOffset, values.byteLength);
    assert.equal(Buffer.compare(c.memory.subarray(base, base + bytes.length), bytes), 0, base.toString(16));
  };
  // Loading fixes the two offsets in each row to live pointers and
  // overrides two display indices. Compare all bytes including the
  // unused name pointer slots and the equipment records they precede.
  const source = itemFile(p.rom);
  const loaded = c.view.getUint32(table + 12, true);
  const names = c.view.getUint32(table + 16, true);
  const main = p.modules.find((m) => m.name === "main");
  assert(main);
  const overrides = new Int16Array(main.bytes.buffer, main.bytes.byteOffset + 0x020ee794 - main.base, 2);
  const expected = new Uint8Array(source.buffer, source.byteOffset + 12, source.byteLength - 12).slice();
  const packed = new DataView(expected.buffer);
  for (let i = 0; i < items.size; i++) {
    const at = i * 32;
    const equipment = packed.getInt32(at, true),
      name = packed.getInt32(at + 4, true);
    packed.setUint32(at, equipment === -1 ? 0 : loaded + (items.size + equipment) * 32, true);
    packed.setUint32(at + 4, !names || name === -1 ? 0 : names + name, true);
    const id = packed.getInt16(at + 24, true);
    assert(items.has(id));
    if (overrides.includes(id)) packed.setInt16(at + 22, 0xfc, true);
  }
  same(loaded, expected);
  const inventory = () => {
    checkBags(c, h);
    same(flags + 0x8c, h.flags.bytes);
    same(state + 0x7504, h.records);
    for (const [i, id] of h.order.entries()) same(member(c, id) + 0x454, h.held(i));
  };
  // Loading clears this flag, independently of any inventory action.
  h.flags.set(3, false);
  inventory();
  for (const item of items.values()) {
    const row = g.FindItemData_020dedd0(table, item.id);
    assert(row);
    assert.equal(g.field_item_flags(item.id) >>> 0, item.flags);
    assert.equal(g.GetItemBuyPrice_020de194(row), item.price);
    assert.equal(c.view.getUint16(row + 26, true), item.sale);
    assert.equal((c.view.getUint32(row + 12, true) >>> 12) & 2047, item.obtained);
    if (item.gear) assert.equal(Object.values(slots)[item.category], item.gear.slot);
    if (item.category > 9) continue;
    const before = itemCount(h, item);
    for (const count of [1, 1, 98]) {
      const result = giveItem(h, item, count);
      if (item.category < 8) g.AddItemToEquipmentBag_0207d134(context, item.id, count);
      else if (item.category === 9) g.AddItemToImportantBag_0207d200(context, item.id, count);
      else g.AddItemToBagThenHeldItems_0207cf30(context, item.id, count, 0);
      if (count === 1 && before < 98) assert.equal(result[0]?.kind, "received");
      inventory();
      additions++;
    }
    while (itemCount(h, item) > before) {
      assert.equal(g.RemoveItemFromBagsOrHeldItems_02086d88(party, item.id), 1);
      const event = takeItem(h, item, 1, true);
      assert.equal(event[0]?.kind, "lost");
      removals++;
    }
    inventory();
  }
  // Emptying a stack in the middle must clear the old tail too.
  const movable = [...items.values()].filter((i) => i.category === 8 && !itemCount(h, i)).slice(0, 4);
  for (const item of movable) {
    giveItem(h, item, 1);
    g.AddItemToBagThenHeldItems_0207cf30(context, item.id, 1, 0);
    inventory();
  }
  for (const item of movable) {
    takeItem(h, item, 1);
    assert.equal(g.RemoveItemFromBagsOrHeldItems_02086d88(party, item.id), 1);
    inventory();
  }
  for (let job = 0; job <= 12; job++)
    for (const sex of [0, 1])
      for (const mode of [0, 1, 2, 3]) {
        m.vocation = job;
        m.sex = sex;
        assert.equal(m.sex, sex);
        m.revocations[job] = mode;
        m.skills.bytes.fill(mode === 1 ? 255 : 0);
        m.equipment[9] = mode === 2 ? 0x4680 : -1;
        c.view.setUint32(at + 0x950, job, true);
        c.memory.set(m.skills.bytes, at + 0x8ec);
        c.memory.set(m.appearance, at + 0x488);
        c.memory.set(m.revocations, at + 0x186);
        for (const item of items.values()) {
          assert.equal(
            restrictions(m, id, item),
            g.field_restrictions(id, item.id) & 0x3ff,
            `job ${job}, sex ${sex}, case ${mode}, category ${item.category}`,
          );
          eligibility++;
        }
      }
  console.log({ rows: items.size, eligibility, additions, removals });
}
