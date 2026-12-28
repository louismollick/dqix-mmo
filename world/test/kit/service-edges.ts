import assert from "node:assert/strict";
import { SHOP, shopDay, stock } from "../../../server/src/shop.ts";
import { alchemy, learnRecipe, matchRecipe, type Pot, readRecipes, recipeState } from "../../src/alchemy.ts";
import { day, readDay } from "../../src/clock.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { addStack, itemCount, restrictions } from "../../src/items.ts";
import { church, rest } from "../../src/services.ts";
import {
  buy,
  buyOnline,
  capacity,
  onlineStock,
  readShops,
  restock,
  sale,
  sell,
  wearChoice,
} from "../../src/shop.ts";
import { readHeroRules } from "../../src/stats.ts";
import { rows } from "../../src/tables.ts";
import { field } from "./items.ts";

const { p, c, items } = field();
const catalog = [...items.values()],
  shops = readShops(p.rom, items),
  rules = readHeroRules(p.rom, items);
const now = Date.UTC(2026, 1, 7, 9),
  player = new Uint8Array(16);
const sales = [
  catalog
    .filter((i) => i.category === 8)
    .slice(0, 6)
    .map((i): [number, number, number] => [i.id, 3, 150]),
];
const card = p.writeQuickSave(c.memory);
assert(card);
const start = card.subarray(slotSize);
const customer = Hero.read(start);
assert(stock(c.view, SHOP, sales, shopDay(now), player));
assert.equal(restock(customer, sales, now, player).length, 1);
const saved = p.writeQuickSave(c.memory);
assert(saved);
assert.equal(Buffer.compare(saved.subarray(slotSize), customer.seal()), 0);
assert.equal(onlineStock(customer).length, 6);
for (const { item } of onlineStock(customer)) {
  const a = { item, count: 1, recipient: "bag" } as const;
  customer.gold = 149;
  assert.deepEqual(buyOnline(customer, items, now, a), [{ kind: "refused", reason: "gold" }]);
  customer.gold++;
  assert.equal(buyOnline(customer, items, now, a)[0]?.kind, "stock");
  assert.equal(customer.gold, 0);
}
let offers = 0,
  returns = 0;
for (const { op, args, arg } of rows(p.rom.file("data/bin/menu/shopdata1.bin"))) {
  if (op !== 103) continue;
  const shop = shops.get(arg(0));
  assert(shop);
  assert.equal(shop.script, arg(1) - 1);
  assert.equal(shop.kind, arg(21));
  assert.equal(shop.percent, arg(20));
  assert.deepEqual(
    [...shop.stock.keys()],
    args.slice(2, 20).filter((id) => id > 0),
  );
  for (const { item, price } of shop.stock.values()) {
    const h = Hero.read(start);
    const id = item.id;
    const a = { item: id, count: 1, recipient: "bag" } as const;
    for (const count of [0, -1, 0.5, Infinity])
      assert.deepEqual(buy(h, shop, { ...a, count }), [{ kind: "refused", reason: "choice" }]);
    h.gold = price + 1;
    assert.deepEqual(buy(h, shop, { ...a, recipient: 12 }), [
      { kind: "refused", reason: item.gear ? "choice" : "member" },
    ]);
    assert.deepEqual(buy(h, shop, { ...a, equip: [12] }), [
      { kind: "refused", reason: item.gear ? "member" : "choice" },
    ]);
    addStack(h, item, 98 - itemCount(h, item));
    h.held(0).fill(1);
    assert.equal(capacity(h, item), 1);
    assert.deepEqual(buy(h, shop, { ...a, count: 2 }), [{ kind: "refused", reason: "full" }]);
    assert.deepEqual(buy(h, shop, a)[0], { kind: "paid", gold: 1 });
    assert.equal(itemCount(h, item), 99);
    assert.deepEqual(buy(h, shop, a), [{ kind: "refused", reason: "full" }]);
    const quote = sale(item);
    if (quote?.price) {
      const order = {
        kind: "sell" as const,
        from: { item: id, member: item.gear ? ("wardrobe" as const) : ("bag" as const) },
        count: 1,
      };
      h.gold = 10000000 - quote.price;
      const before = h.seal();
      assert.deepEqual(sell(h, shop, order), [{ kind: "refused", reason: "limit" }]);
      assert.equal(Buffer.compare(h.seal(), before), 0);
      h.gold--;
      assert.deepEqual(sell(h, shop, order)[0], { kind: "credited", gold: 9999999 });
      assert.equal(itemCount(h, item), 98);
      returns++;
    }
    offers++;
  }
}
const first = shops.values().next().value;
assert(first);
for (const item of catalog) {
  const flag = (item.flags >>> 12) & 3;
  const quote = sale(item);
  assert.deepEqual(
    quote,
    item.category <= 8 && [1, 2].includes(flag) ? { price: item.sale, warning: flag === 2 } : null,
  );
  if (!quote)
    assert.deepEqual(
      sell(customer, first, { kind: "sell", from: { member: "bag", item: item.id }, count: 1 }),
      [{ kind: "refused", reason: "protected" }],
    );
}
const hero = Hero.read(start),
  m = hero.party(0);
const cursed = catalog.filter((i) => i.gear && i.flags & (1 << 18));
assert(cursed.length > 0);
for (const item of cursed) {
  assert(item.gear);
  const slot = item.gear.slot;
  m.equipment[slot] = item.id;
  m.status.set(2);
  hero.gold = 9999999;
  const events = church(hero, rules, { kind: "uncurse", member: 0 });
  assert.equal(m.equipment[slot], -1);
  assert(events.some((e) => e.kind === "removed" && e.item === item.id));
}
const accessory = catalog.find((i) => i.category === 7 && !restrictions(m, 0, i) && i.id !== 0x4680);
assert(accessory);
m.equipment[9] = 0x4680;
for (const item of catalog) {
  if (!item.gear || item.category === 7) continue;
  const b = item.gear.data.getUint32(4, true);
  m.equipment.fill(-1);
  m.equipment[9] = 0x4680;
  m.equipment[item.gear.slot] = item.id;
  assert.equal(wearChoice(hero, items, accessory, 0).award, !(b & (1 << 29)) && !(b & (1 << (27 + m.sex))));
}
const cycle = readDay(p.rom, p.modules);
day(hero, cycle, { kind: "setTime", time: "night" });
assert.deepEqual(rest(hero, cycle, 1, { kind: "rest", until: "night" }), [
  { kind: "refused", reason: "choice" },
]);
hero.gold = 0;
assert.deepEqual(rest(hero, cycle, 1, { kind: "rest", until: "day" }), [{ kind: "refused", reason: "gold" }]);
const recipes = readRecipes(p.rom);
let cancelled = 0;
for (const r of recipes.values()) {
  const h = Hero.read(start),
    pot: Pot = { random: { hi: 0, lo: 1 }, pending: null };
  const trial = { kind: "recipe" as const, recipe: r.id, count: 1 };
  for (const n of [0, 10])
    assert.equal(
      matchRecipe(
        recipes,
        r.ingredients.map((part, i) => (i ? part : { ...part, count: n })),
      ),
      null,
    );
  if (r.base > 0) {
    assert.deepEqual(alchemy(h, items, recipes, pot, trial), [{ kind: "refused", reason: "choice" }]);
    continue;
  }
  h.alchemy.fill(0);
  assert.deepEqual(alchemy(h, items, recipes, pot, trial), [{ kind: "refused", reason: "unknown" }]);
  learnRecipe(h, r);
  assert.deepEqual(recipeState(h, r.id), { known: true, made: false });
  assert.deepEqual(learnRecipe(h, r), []);
  assert.deepEqual(alchemy(h, items, recipes, pot, { ...trial, count: 10 }), [
    { kind: "refused", reason: "choice" },
  ]);
  if (r.variant > 0) {
    for (const part of r.ingredients) {
      const item = items.get(part.item);
      assert(item);
      addStack(h, item, part.count);
    }
    const before = h.seal();
    assert.equal(alchemy(h, items, recipes, pot, trial)[0]?.kind, "draw");
    assert.deepEqual(alchemy(h, items, recipes, pot, { kind: "cancel" }), [{ kind: "cancelled" }]);
    assert.equal(Buffer.compare(before, h.seal()), 0);
    assert.equal(pot.pending, null);
    cancelled++;
  }
}
console.log({ offers, returns, cursed: cursed.length, cancelled });

// A repeated component with a zero quantity must not disappear into
// a valid hand-built combination. Hands also count as an input source.
for (const r of recipes.values()) {
  const part = r.ingredients.find((i) => items.get(i.item)?.category === 8 && i.count === 1);
  if (!part || r.variant > 0 || r.base > 0) continue;
  if (r.ingredients.length < 3)
    assert.equal(matchRecipe(recipes, [...r.ingredients, { item: part.item, count: 0 }]), null);
  const h = Hero.read(start);
  h.bag.ids.fill(-1);
  h.bag.counts.fill(0);
  h.held(0).fill(-1);
  h.held(0)[0] = part.item;
  for (const i of r.ingredients) {
    if (i.item === part.item) continue;
    const item = items.get(i.item);
    assert(item);
    addStack(h, item, i.count);
  }
  const pot: Pot = { random: { hi: 0, lo: 0 }, pending: null };
  assert.deepEqual(alchemy(h, items, recipes, pot, { kind: "manual", ingredients: r.ingredients }), [
    { kind: "mix", ticks: 13 },
  ]);
  for (let i = 0; i < 12; i++) assert.deepEqual(alchemy(h, items, recipes, pot, { kind: "tick" }), []);
  const result = alchemy(h, items, recipes, pot, { kind: "tick" });
  assert(result.some((e) => e.kind === "lost" && e.item === part.item && e.recipient === 0));
}
for (const shop of shops.values()) {
  for (const { item, price } of shop.stock.values()) {
    if (!item.gear) continue;
    const h = Hero.read(start);
    if (wearChoice(h, items, item, 0).refusal) continue;
    h.gold = price;
    const events = buy(h, shop, { item: item.id, count: 1, recipient: "bag", equip: [0] });
    assert.equal(events.length, 2);
    assert.equal(events[0]?.kind, "paid");
    assert.equal(h.party(0).equipment[item.gear.slot], item.id);
  }
}
