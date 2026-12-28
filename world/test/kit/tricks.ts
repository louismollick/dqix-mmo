import assert from "node:assert/strict";
import { Hero, slotSize } from "../../src/hero.ts";
import { assignTrick, availableTricks, readTricks } from "../../src/tricks.ts";
import { field } from "./items.ts";
import { flags } from "./reference.ts";

const { p, c } = field(),
  order = readTricks(p.rom, p.modules);
const g = c.game as typeof c.game & {
  GetPartyTrickByListId_0206e3d4(flags: number, i: number): number;
  func_0206e384(flags: number): number;
  SavePartyTrickSlots_ov002_0215aa14(menu: number): void;
};
const start = p.writeQuickSave(c.memory);
assert(start);
const h = Hero.read(start.subarray(slotSize));
const menu = 0x810000;
let written = 0,
  refused = 0;
for (let i = 0; i < 32; i++) assert.equal(order[i], g.GetPartyTrickByListId_0206e3d4(flags, i));
for (let i = 0; i < 16; i++) {
  const bit = 0xc02 + i;
  const before = !!(g.func_0206e384(flags) & (1 << i));
  assert.equal(h.flags.has(bit), before);
  h.flags.set(bit, false);
  assert.equal(assignTrick(h, order, 0, order[i + 17] ?? -1).kind, "refused");
  refused++;
  h.flags.set(bit);
  c.memory.set(h.flags.bytes, flags + 0x8c);
  assert(g.func_0206e384(flags) & (1 << i));
}
const known = availableTricks(h, order);
for (const [i, trick] of order.entries()) {
  if (i > 16 && !(g.func_0206e384(flags) & (1 << (i - 17)))) continue;
  assert(known.includes(trick));
  for (let slot = 0; slot < 7; slot++) {
    c.memory.set(h.tricks, menu + 0x1c7c);
    c.memory[menu + 0x1c7c + slot] = trick;
    g.SavePartyTrickSlots_ov002_0215aa14(menu);
    assert.deepEqual(assignTrick(h, order, slot, trick), { kind: "trick", slot, trick });
    const expected: Uint8Array = start.slice();
    expected.set(h.seal(), slotSize);
    const card = p.writeQuickSave(c.memory);
    assert(card);
    assert.equal(Buffer.compare(card, expected), 0);
    written++;
  }
}
console.log({ written, refused });
