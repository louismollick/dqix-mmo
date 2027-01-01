import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Hero, slotSize } from "../../src/hero.ts";
import { readItems } from "../../src/items.ts";
import { buyAtCounter, capacity, readShops, sale, sell, wearChoice } from "../../src/shop.ts";
import { readHeroRules } from "../../src/stats.ts";
import { party, play, program, ready } from "./reference.ts";

const folder = process.env.DQIX_CARTRIDGE;
if (!folder) throw Error("Set DQIX_CARTRIDGE");
const path = join(folder, "field/shop"),
  save = readFileSync(join(path, "input.sav"));
const p = program(),
  c = ready(p, save),
  g = c.game as typeof c.game & {
    _Z17LockResourceMutexv(): void;
    GetShopItemPrice_ov003_02175898(shop: number, entry: number): number;
    func_ov003_02175924(shop: number): number;
    func_ov003_02175cb0(shop: number, overflow: number): number;
  };
const controls = readFileSync(join(path, "controls"), "utf8")
  .trim()
  .split("\n")
  .map((line) => ({ buttons: Number(line.split(" ")[0]) & 4095 }));
play(c, controls, () => !!g.shop_root());
const root = g.shop_root();
assert(root);
const items = readItems(p.rom, p.modules),
  shops = readShops(p.rom, readHeroRules(p.rom, items));
assert.equal(shops.size, 37);
const base = c.state();
function card() {
  g._Z17LockResourceMutexv();
  assert.equal(g.write_portable(), 1);
  return c.save.slice();
}
const initial = card();
let visits = 0,
  purchases = 0,
  sales = 0,
  worn = 0,
  refusals = 0;
function verify(h: Hero) {
  const expected = initial.slice();
  expected.set(h.seal(), slotSize);
  const actual = card();
  const at = actual.findIndex((v, i) => i > slotSize + 135 && expected[i] !== v);
  assert.equal(
    Buffer.compare(actual, expected),
    0,
    `card at ${(at - slotSize).toString(16)} ${expected[at]} != ${actual[at]}`,
  );
}
for (const shop of shops.values()) {
  visits++;
  for (const { item, price } of shop.stock.values()) {
    c.restore(base);
    c.view.setInt16(root + 0x1034, shop.id, true);
    const id = item.id,
      entry = g.shop_item(id);
    assert(entry);
    c.view.setUint16(root + 0x86c, shop.percent, true);
    assert.equal(g.GetShopItemPrice_ov003_02175898(root, entry), price);
    c.view.setUint16(root + 0x86c, 100, true);
    const h = Hero.read(initial.subarray(slotSize));
    assert.equal(g.shop_capacity(entry), capacity(h, item));
    const actor = h.order[0];
    assert(actor !== undefined);
    const choice = wearChoice(h, items, item, actor);
    if (item.gear) {
      assert.equal(choice.award, !!g.shop_award(actor, entry));
      assert.equal(choice.refusal === "vocation", !!(g.field_restrictions(actor, id) & 1023));
    }
    const equip = item.gear && !choice.refusal && shop.percent === 100 ? [actor, actor] : [];
    const action = { item: id, count: 3, recipient: "bag", equip } as const;
    for (const gold of [0, price * action.count - 1]) {
      if (gold < 0 || !price) continue;
      h.gold = gold;
      const before = h.seal();
      assert.deepEqual(buyAtCounter(h, shop, action), [{ kind: "refused", reason: "gold" }]);
      assert.equal(Buffer.compare(h.seal(), before), 0);
      refusals++;
    }
    h.gold = price * action.count;
    c.view.setUint32(party + 0xf6c, h.gold, true);
    const events = buyAtCounter(h, shop, action);
    assert.deepEqual(events[0], { kind: "paid", gold: 0 });
    if (shop.percent === 100) {
      assert.equal(g.shop_buy(id, 3, -1, equip.length ? (actor + 1) * 17 : 0), 1);
    } else {
      // The host adapter only opens ordinary shops. Use the same overlay
      // payment and bag delivery directly for alternate price rows.
      c.view.setUint16(root + 0x86c, shop.percent, true);
      c.view.setInt16(root + 0x103a, id, true);
      c.view.setUint8(root + 0x103c, 3);
      assert.equal(g.func_ov003_02175924(root), 1);
      g.func_ov003_02175cb0(root, 1);
      c.view.setUint16(root + 0x86c, 100, true);
    }
    purchases++;
    if (equip.length) worn++;
    const quote = sale(item);
    if (quote) {
      const purchased = c.state();
      verify(h);
      c.restore(purchased);
      const result = sell(h, shop, {
        kind: "sell",
        from: { item: id, member: item.gear ? "wardrobe" : "bag" },
        count: 1,
      });
      assert.equal(result[0]?.kind, "credited");
      g.shop_sell(id, 1, -1, 0);
      sales++;
    }
    verify(h);
  }
}
console.log({ visits, purchases, sales, worn, refusals });
