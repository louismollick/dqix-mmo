import assert from "node:assert/strict";
import { Hero, slotSize } from "../../src/hero.ts";
import { giveItem, itemCount, takeItem } from "../../src/items.ts";
import { field } from "./items.ts";
import { member, party } from "./reference.ts";

const { p, c, items, table } = field();
const g = c.game as typeof c.game & {
  AddItemToBagThenHeldItems_0207cf30(ctx: number, id: number, count: number, overflow: number): number;
  RemoveItemFromBagsOrHeldItems_02086d88(party: number, id: number): number;
};
const context = 0x810000;
c.view.setUint32(context + 0x2c, table, true);
function card() {
  const bytes = p.writeQuickSave(c.memory);
  assert(bytes);
  return bytes;
}
const before = Hero.read(card().subarray(slotSize));
for (const id of before.order) {
  const at = member(c, id) + 0x454;
  c.memory.fill(255, at, at + 16);
}
const start = card(),
  baseline = c.memory.slice(0x02000000, 0x02400000);
let cases = 0;
for (const item of items.values()) {
  if (item.category !== 8) continue;
  c.memory.set(baseline, 0x02000000);
  const h = Hero.read(start.subarray(slotSize));
  function check() {
    const expected = start.slice();
    expected.set(h.seal(), slotSize);
    assert.equal(Buffer.compare(card(), expected), 0);
  }
  const add = 98 - itemCount(h, item);
  if (add > 0) {
    g.AddItemToBagThenHeldItems_0207cf30(context, item.id, add, 0);
    giveItem(h, item, add);
  }
  const held = Array.from(h.order).filter((_, i) => !h.party(i).npcKind);
  const cap = 99 + 8 * held.length;
  const events = giveItem(h, item, 40, "bag", true);
  g.AddItemToBagThenHeldItems_0207cf30(context, item.id, 40, 1);
  assert.equal(itemCount(h, item, true), cap);
  assert.deepEqual(events, [
    { kind: "received", item: item.id, recipient: "bag", count: 1 },
    ...held.map((recipient) => ({ kind: "received", recipient, item: item.id, count: 8 })),
  ]);
  check();
  assert.deepEqual(giveItem(h, item, 1, "bag", true), [{ kind: "refused", reason: "full" }]);
  assert.deepEqual(takeItem(h, item, cap + 1, true), [{ kind: "refused", reason: "missing" }]);
  for (let i = 0; i < cap; i++) assert.equal(g.RemoveItemFromBagsOrHeldItems_02086d88(party, item.id), 1);
  assert.deepEqual(takeItem(h, item, cap, true), [
    { kind: "lost", item: item.id, recipient: "bag", count: 99 },
    ...held.map((recipient) => ({ kind: "lost", recipient, item: item.id, count: 8 })),
  ]);
  check();
  cases++;
}
console.log({ cases });
