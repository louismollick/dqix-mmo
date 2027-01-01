import assert from "node:assert/strict";
import { alchemy, learnRecipe, matchRecipe, type Pot, readRecipes, recipeChance } from "../../src/alchemy.ts";
import { readDay } from "../../src/clock.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { addStack, itemCount } from "../../src/items.ts";
import { importCard } from "../../src/save.ts";
import { bank, church, inn } from "../../src/services.ts";
import {
  buy,
  buyOnline,
  onlineMenu,
  readShop,
  readShops,
  restock,
  roomPurchase,
  sale,
  sell,
  wearChoice,
} from "../../src/shop.ts";
import { readHeroRules } from "../../src/stats.ts";
import { readAbbey } from "../../src/vocations.ts";
import { field } from "./items.ts";
import { atCounter } from "./reference.ts";

const { p, c, items } = field();
const rules = readHeroRules(p.rom, items);
const cycle = readDay(p.rom, p.modules);
const card = p.writeQuickSave(c.memory);
assert(card);
const start = card.subarray(slotSize);
const h = Hero.read(start);
const shop = readShops(p.rom, rules).values().next().value;
assert(shop);
assert.equal(readShop(p.rom, shop.id).id, shop.id);
assert.throws(() => readShop(p.rom, -1), /Unknown shop/);
let refusals = 0;
function refused(action: () => unknown, reason: string) {
  const before = h.seal();
  assert.deepEqual(action(), [{ kind: "refused", reason }]);
  assert.equal(Buffer.compare(h.seal(), before), 0);
  refusals++;
}
const ordinary = [...items.values()].find((i) => i.category === 8 && sale(i)?.price && !itemCount(h, i));
assert(ordinary);
const item = ordinary.id;
const a = { item, count: 1, recipient: "bag" } as const;
const counter = { id: shop.id, stock: new Map([[item, { price: 1, obtained: ordinary.obtained }]]) };
h.gold = 10;
refused(() => roomPurchase(h, counter, { ...a, equip: [0] }), "choice");
assert.equal(roomPurchase(h, counter, a)[1]?.kind, "received");
assert.equal(itemCount(h, ordinary), 1);
for (const equip of [[], [0]]) refused(() => buy(h, shop, { ...a, item: -1, equip }), "choice");
const order = { kind: "sell", from: { member: 0, index: 0, item }, count: 1 } as const;
h.held(0).set([item, item]);
for (const count of [NaN, 0, 2]) refused(() => sell(h, shop, { ...order, count }), "choice");
for (const from of [
  { member: 1, index: 0, item },
  { member: "wardrobe", item },
] as const)
  refused(() => sell(h, shop, { ...order, from }), "choice");
refused(() => sell(h, shop, { ...order, from: { member: "bag", item: -1 } }), "protected");
assert.equal(sell(h, shop, { ...order, from: { member: "bag", item } })[0]?.kind, "credited");
assert.equal(sell(h, shop, order)[0]?.kind, "credited");
assert.equal(h.held(0)[0], item);
assert.equal(h.held(0)[1], -1);
const cursed = [...items.values()].find((i) => i.gear && i.flags & (1 << 18));
assert(cursed?.gear);
const missingGear = [...items.values()].find((i) => i.gear && sale(i) && !itemCount(h, i));
assert(missingGear);
refused(() => sell(h, shop, { ...order, from: { member: "wardrobe", item: missingGear.id } }), "protected");
const slot = cursed.gear.slot;
const wearable = [...items.values()].find(
  (i) => i.gear?.slot === slot && !wearChoice(h, items, i, 0).refusal,
);
assert(wearable);
h.party(0).equipment[slot] = cursed.id;
assert.equal(wearChoice(h, items, wearable, 0).refusal, "cursed");

const now = Date.UTC(2026, 1, 7, 9),
  player = new Uint8Array(16);
for (const schedule of [[], [[]]]) assert.throws(() => restock(h, schedule, now, player), /Missing sale/);
restock(h, [[...items.values()].slice(0, 6).map((i) => [i.id, 1, 1] as const)], now, player);
refused(() => buyOnline(h, rules, onlineMenu(h, NaN), a), "closed");
for (const id of [-1, item])
  refused(() => buyOnline(h, rules, onlineMenu(h, now), { ...a, item: id }), "choice");
refused(() => bank(h, { kind: "deposit", amount: Infinity }), "choice");
for (const rate of [-1, 0.5]) assert.throws(() => inn(h, cycle, rate), RangeError);
assert.equal(inn(h, cycle, 0x1fffffff).price, 0x1fffffff);
for (const member of [3, 0]) {
  h.party(0).npcKind = member === 0 ? 1 : 0;
  refused(() => church(h, rules, { kind: "purify", member }), "member");
}
h.party(0).npcKind = 0;
h.party(0).status.set(0);
h.party(0).setStat("hp", 1);
h.gold = 9999999;
assert.deepEqual(church(h, rules, { kind: "resurrect", member: 0 })[1], {
  kind: "revived",
  member: 0,
  hp: 1,
});
const data = readAbbey(p.rom, p.modules);
refused(() => church(h, rules, { kind: "abbey", data, action: { kind: "revocate", member: 3 } }), "member");
const boundary = atCounter(h, "church");
const saved = church(h, rules, { kind: "church", map: h.returnMap, card, boundary })[0];
assert(saved?.kind === "saved");
assert.equal(importCard(saved.card).hero.gold, h.gold);

const recipes = readRecipes(p.rom),
  pot: Pot = { random: { hi: 0, lo: 1 }, pending: null };
const r = [...recipes.values()].find(
  (r) => r.base < 0 && r.variant < 0 && r.ingredients.some((i) => i.count > 1) && r.ingredients.length < 3,
);
assert(r);
assert.equal(recipeChance(h, r), 100);
const trial = { kind: "recipe", recipe: r.id, count: 1 } as const;
h.alchemy.fill(0);
h.records.fill(0);
learnRecipe(h, r);
h.held(0).fill(-1);
h.bag.ids.fill(-1);
h.equipmentBag.ids.fill(-1);
refused(() => alchemy(h, items, recipes, pot, { kind: "tick" }), "idle");
refused(() => alchemy(h, items, recipes, pot, { ...trial, recipe: -1 }), "choice");
refused(() => alchemy(h, items, recipes, pot, trial), "missing");
const invalid = { item, count: 0.5 };
for (const ingredients of [[], [invalid], [invalid, invalid, invalid, invalid]])
  refused(() => alchemy(h, items, recipes, pot, { kind: "manual", ingredients }), "recipe");
const split = r.ingredients.flatMap((i) =>
  i.count > 1
    ? [
        { ...i, count: 1 },
        { ...i, count: i.count - 1 },
      ]
    : [i],
);
if (split.length <= 3) assert.deepEqual(matchRecipe(recipes, split), { recipe: r.id, count: 1 });
for (const part of r.ingredients) {
  const ingredient = items.get(part.item);
  assert(ingredient);
  assert.equal(addStack(h, ingredient, part.count * 2), part.count * 2);
}
for (const first of [true, false]) {
  assert.equal(alchemy(h, items, recipes, pot, trial)[0]?.kind, "mix");
  refused(() => alchemy(h, items, recipes, pot, { kind: "cancel" }), "busy");
  for (let i = 0; i < 12; i++) assert.deepEqual(alchemy(h, items, recipes, pot, { kind: "tick" }), []);
  assert.deepEqual(alchemy(h, items, recipes, pot, { kind: "tick" })[0], {
    kind: "made",
    recipe: r.id,
    count: 1,
    first,
  });
}
// Confirming a miracle without a whole card must leave the pot cancellable.
const risky = [...recipes.values()].find((x) => x.variant > 0);
assert(risky);
for (const part of risky.ingredients) {
  const ingredient = items.get(part.item);
  assert(ingredient);
  assert.equal(addStack(h, ingredient, part.count), part.count);
}
const mix = { kind: "manual", ingredients: risky.ingredients } as const;
pot.random = { hi: 0, lo: 0 };
assert.equal(alchemy(h, items, recipes, pot, mix)[0]?.kind, "draw");
refused(
  () =>
    alchemy(h, items, recipes, pot, {
      kind: "confirm",
      boundary: atCounter(h, "alchemy"),
      card: card.subarray(0, slotSize),
    }),
  "choice",
);
refused(
  () => alchemy(h, items, recipes, pot, { kind: "confirm", card, boundary: atCounter(h, "church") }),
  "busy",
);
assert.equal(pot.pending?.phase, "confirm");
const made = alchemy(h, items, recipes, pot, { kind: "confirm", card, boundary: atCounter(h, "alchemy") });
assert.deepEqual(made[0], { kind: "made", recipe: risky.variant, count: 1, first: true });
assert(made.some((e) => e.kind === "saved"));
assert.equal(new DataView(h.records.buffer, h.records.byteOffset).getUint32(0x4c, true) >>> 23, 1);

// Full hands and temporary companions are skipped. Once the entire
// result fits, following party members must receive nothing.
const portable = [...recipes.values()].find((r) => {
  const output = items.get(r.result);
  return r.base < 0 && r.variant < 0 && output?.category === 8 && !(output.flags & (1 << 25));
});
assert(portable);
const active = Array.from({ length: 4 }, (_, id) => ({
  id,
  member: h.party(0),
  held: new Int16Array(8).fill(id === 0 ? item : id === 2 ? 0 : -1),
}));
h.replaceRoster([], active);
h.party(1).npcKind = 1;
for (const part of portable.ingredients) {
  const ingredient = items.get(part.item);
  assert(ingredient);
  assert.equal(addStack(h, ingredient, part.count * 2), part.count * 2);
}
pot.pending = null;
const manual = { kind: "manual", ingredients: portable.ingredients } as const;
for (const interrupt of [false, true]) {
  assert.equal(alchemy(h, items, recipes, pot, manual)[0]?.kind, "mix");
  if (interrupt) {
    h.equipmentBag.ids.fill(-1);
    h.bag.ids.fill(-1);
    for (const i of h.order.keys()) h.held(i).fill(-1);
  }
  for (let i = 0; i < 12; i++) assert.deepEqual(alchemy(h, items, recipes, pot, { kind: "tick" }), []);
  const result = alchemy(h, items, recipes, pot, { kind: "tick" });
  if (interrupt) assert.deepEqual(result, [{ kind: "refused", reason: "missing" }]);
  else {
    assert.deepEqual(result[1], { kind: "received", recipient: 2, item: portable.result, count: 1 });
    assert.equal(h.held(2)[0], portable.result);
    assert.equal(h.held(3)[0], -1);
  }
}
console.log({ refusals });
