import assert from "node:assert/strict";
import { type Sales, shopDay, stock } from "../../../server/src/shop.ts";
import { buyOnline, onlineMenu, onlineStock, restock } from "../../src/shop.ts";
import { readHeroRules } from "../../src/stats.ts";
import { field } from "./items.ts";

const { h, items, p } = field();
const rules = readHeroRules(p.rom, items);
const catalog = Array.from(items.values()).filter((i) => i.category <= 8);
const sales: Sales = Array.from({ length: 52 }, (_, i) =>
  catalog.slice(10 * i, 10 * i + 37).map(({ id }, j) => [id, 1 + (j % 5), j % 2 ? 50000 : 49999]),
);
let resets = 0,
  trades = 0;
for (const player of [Uint8Array.of(1, 2), new Uint8Array(16)]) {
  const v = h.onlineShop;
  const ref = new DataView(v.buffer.slice(v.byteOffset, v.byteOffset + v.byteLength));
  const match = () =>
    assert.equal(
      Buffer.compare(new Uint8Array(v.buffer, v.byteOffset, v.byteLength), new Uint8Array(ref.buffer)),
      0,
    );
  for (let i = 0; i < 370; i++) {
    const now = Date.UTC(2024, 11, 30 + i, 8);
    for (const time of [now - 1, now, now, now - 1]) {
      const changed = stock(ref, 0, sales, shopDay(time), player);
      const events = restock(h, sales, time, player);
      assert.equal(events.length, +changed);
      if (changed) resets++;
      match();
    }
    const offer = onlineStock(h)[0];
    assert(offer);
    const a = { item: offer.item, count: offer.count, recipient: "bag" } as const;
    h.gold = offer.price * a.count;
    const before = h.seal();
    for (const [time, count, reason] of [
      [now + 86400000, a.count, "closed"],
      [now, a.count + 1, "choice"],
    ] as const) {
      assert.deepEqual(buyOnline(h, rules, onlineMenu(h, time), { ...a, count }), [
        { kind: "refused", reason },
      ]);
      assert.equal(Buffer.compare(h.seal(), before), 0);
    }
    const result = buyOnline(h, rules, onlineMenu(h, now), a);
    assert.deepEqual(result[0], {
      kind: "stock",
      item: a.item,
      remaining: 0,
      message: offer.price * a.count >= 50000 ? 0x2366 : 0x2364,
    });
    assert.equal(h.gold, 0);
    ref.setUint32(8, ref.getUint32(8, true) & ~127, true);
    assert.deepEqual(buyOnline(h, rules, onlineMenu(h, now), a), [{ kind: "refused", reason: "choice" }]);
    assert.deepEqual(restock(h, sales, now, player), []);
    match();
    trades++;
  }
}
console.log({ resets, trades });
