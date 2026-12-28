import assert from "node:assert/strict";
import { unfold } from "@dqix/rom/unfold";
import {
  alchemy,
  learnRecipe,
  matchRecipe,
  type Pot,
  type Recipe,
  readRecipes,
  recipeChance,
  recipeState,
} from "../../src/alchemy.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { addStack, itemCount } from "../../src/items.ts";
import { rows } from "../../src/tables.ts";
import { field } from "./items.ts";
import { atCounter, member, party, state } from "./reference.ts";

const { c, p, items } = field();
const recipes = readRecipes(p.rom);
assert.equal(recipes.size, 470);
const g = c.game as typeof c.game & {
  UpdateKrakPotAlchemise_ov006_0215cc70(menu: number): void;
  UpdateKrakPotRecipeAlchemise_ov006_0215e69c(menu: number): void;
  LoadAlchemyRecipeList_02071c00(list: number, allocator: number, data: number, size: number): void;
  func_ov006_0215fd60(menu: number, ids: number, counts: number, result: number): number;
  func_ov006_02153f24(book: number, id: number): number;
  RecordAlchemyRecipeMade_ov006_02153cbc(book: number, made: number, base: number, list: number): void;
  GetAlchemyRecipeStates_020ac2d4(scratch: number, ids: number, states: number, count: number): number;
  SetAlchemyRecipeStates_020ac104(scratch: number, states: number, count: number): number;
  func_ov006_0215759c(result: number, recipe: number, count: number): void;
  _Z11GetBTRandomv(): number;
  _Z12SeedRandom32P6Randomjj(r: number, hi: number, lo: number): void;
  _Z13NextRandomMaxP6Randomi(r: number, max: number): number;
  WriteSaveData_020a9eb8(progress: number, scratch: number, options: number, quick: number): number;
  _Z17LockResourceMutexv(): void;
};
const menu = 0x810000,
  list = menu + 0x14c,
  table = 0x820000,
  book = 0x830000,
  states = book + 256,
  file = 0x840000,
  ids = menu + 0x1000,
  counts = ids + 8,
  result = counts + 8;
const v = c.view,
  ram = c.memory;
const script = unfold(p.rom.file("data/bin/recipe.gp2"))[0]?.()[0];
assert(script);
v.setUint32(list + 4, table, true);
v.setUint16(list + 8, 471, true);
ram.set(script, file);
g.LoadAlchemyRecipeList_02071c00(list, 0, file, script.length);
assert.equal(v.getUint16(list + 10, true), recipes.size);
v.setUint32(book, list, true);
v.setUint32(book + 32, states, true);
v.setUint16(book + 36, 471, true);
// Project every packed recipe, including each unused ingredient slot,
// the default filter flags and the null link. The chance selector and
// filter bit are numeric script operands, not fields on a Hero.
const packed = new DataView(new ArrayBuffer(32 * recipes.size));
let index = 0;
for (const { op, arg } of rows(script)) {
  if (op !== 103) continue;
  const r = recipes.get(arg(0));
  assert(r);
  const at = 32 * index++;
  packed.setInt16(at, r.id, true);
  packed.setInt16(at + 2, r.result, true);
  let counts = arg(8) << 12;
  for (let j = 0; j < 3; j++) {
    const ingredient = r.ingredients[j];
    packed.setInt16(at + 4 + 2 * j, ingredient?.item ?? arg(2 + 2 * j), true);
    counts |= (ingredient?.count ?? arg(3 + 2 * j)) << (4 * j);
  }
  packed.setUint16(at + 10, counts, true);
  packed.setUint32(at + 12, r.min | (r.max << 10) | (r.category << 20), true);
  packed.setUint32(at + 16, r.low | (r.high << 10) | (arg(13) << 20) | (r.subcategory << 23), true);
  packed.setInt16(at + 20, r.variant, true);
  packed.setInt16(at + 22, r.base, true);
  packed.setInt16(at + 24, r.typeOrder, true);
  packed.setInt16(at + 26, r.nameOrder, true);
}
assert.equal(index, recipes.size);
const predicted = new Uint8Array(packed.buffer);
assert.equal(
  predicted.findIndex((byte, i) => ram[table + i] !== byte),
  -1,
);
const native = new Map<number, number>();
let matches = 0;
for (let i = 0; i < recipes.size; i++) {
  const at = table + 32 * i,
    id = v.getInt16(at, true);
  native.set(id, at);
  const recipe = recipes.get(id);
  assert(recipe);
  assert.equal(recipe.id, id);
  for (let n = 1; n <= 9; n++) {
    const ingredients: Recipe["ingredients"] = recipe.ingredients
      .toReversed()
      .map((part) => ({ ...part, count: part.count * n }));
    if (ingredients.some((part) => part.count > 9)) break;
    ram.fill(0, ids, result + 1);
    for (const [j, part] of ingredients.entries()) {
      v.setInt16(ids + 2 * j, part.item, true);
      v.setUint8(counts + j, part.count);
    }
    const found = g.func_ov006_0215fd60(menu, ids, counts, result);
    assert(found);
    assert.deepEqual(matchRecipe(recipes, ingredients), {
      recipe: v.getInt16(found, true),
      count: v.getUint8(result),
    });
    matches++;
  }
}
// Both routes enter the same timed state, then run two setup frames
// before the result is applied at the start of step 102.
for (const update of [
  g.UpdateKrakPotAlchemise_ov006_0215cc70,
  g.UpdateKrakPotRecipeAlchemise_ov006_0215e69c,
]) {
  v.setUint32(menu + 16, 0x890000, true);
  v.setUint8(menu + 0x390, 150);
  v.setUint8(menu + 0x42d, 0);
  v.setUint8(menu + 0x42e, 100);
  for (let i = 1; i <= 12; i++) {
    update(menu);
    assert.equal(v.getUint8(menu + 0x390), i < 10 ? 150 : 90 + i);
  }
}
const card = p.writeQuickSave(c.memory);
assert(card);
const start = Hero.read(card.subarray(slotSize));
const hero = member(c, 0);
let chances = 0;
for (const r of recipes.values()) {
  if (!r.stat) continue;
  const old = ram.slice(hero, hero + 12);
  for (let stat = 0; stat <= 999; stat++) {
    start.party(0).setStat(r.stat, stat);
    const word = stat | (stat << 10) | (stat << 20);
    for (let i = 0; i < 12; i += 4) v.setUint32(hero + i, word, true);
    assert.equal(recipeChance(start, r), g.func_ov006_02153f24(book, r.id));
    chances++;
  }
  ram.set(old, hero);
}
const keys = book + 4096;
for (let i = 0; i < recipes.size; i++) v.setInt16(keys + i * 2, v.getInt16(table + i * 32, true), true);
const bags = [...new Map([...items.values()].map((item) => [item.category, item])).values()];
// Source the two closest rolls around each decision from the reference generator.
const rng = g._Z11GetBTRandomv();
const seeds = new Map<number, number>();
function seedFor(target: number) {
  let lo = seeds.get(target);
  if (lo !== undefined) return lo;
  for (lo = 0; lo < 100000; lo++) {
    g._Z12SeedRandom32P6Randomjj(rng, 0, lo);
    const value = g._Z13NextRandomMaxP6Randomi(rng, 10000);
    seeds.set(value, lo);
    if (value === target) return lo;
  }
  throw Error(`No seed for draw ${target}`);
}
const base = c.state();
let mixtures = 0,
  draws = 0,
  miracles = 0;
for (const r of recipes.values()) {
  if (r.base > 0) continue;
  for (const [mode, limit] of [
    ["manual", 0],
    ["recipe", 0],
    ["recipe", 98],
    ["recipe", 99],
  ] as const) {
    c.restore(base);
    const h = Hero.read(card.subarray(slotSize));
    const count = mode === "manual" ? 1 : 2;
    for (const part of r.ingredients) {
      const item = items.get(part.item);
      assert(item);
      assert.equal(addStack(h, item, part.count * count), part.count * count);
    }
    if (limit) {
      // The lifetime and battle-record counts saturate independently.
      const prior = limit === 98 ? 1 : 0;
      v.setUint32(state + 0x7ac0, 99999 - prior, true);
      new DataView(h.alchemy.buffer, h.alchemy.byteOffset).setUint32(0, 99999 - prior, true);
      v.setUint16(state + 0x7540 + 0x82, 65535 - prior, true);
      new DataView(h.records.buffer, h.records.byteOffset).setUint16(0x3c + 0x82, 65535 - prior, true);
      const output = items.get(r.result);
      assert(output);
      addStack(h, output, limit - itemCount(h, output));
    }
    const transfer = (at: number, values: ArrayBufferView) =>
      ram.set(new Uint8Array(values.buffer, values.byteOffset, values.byteLength), at);
    transfer(party + 12, h.bag.ids);
    transfer(party + 0x13c, h.bag.counts);
    for (const item of bags) {
      if (!item.gear) continue;
      const { start, end } = item.gear;
      transfer(
        v.getUint32(party + 0x1d4 + 0xbd0 + item.category * 4, true),
        h.equipmentBag.ids.subarray(start, end),
      );
      transfer(
        v.getUint32(party + 0x1d4 + 0xbf0 + item.category * 4, true),
        h.equipmentBag.counts.subarray(start, end),
      );
    }
    if (mode === "recipe") {
      learnRecipe(h, r);
      v.setInt16(states, r.id, true);
      v.setInt16(states + 2, recipeState(h, r.id).made ? 3 : 2, true);
      g.SetAlchemyRecipeStates_020ac104(0, states, 1);
    }
    ram.fill(0, states, states + 4 * 471);
    g.GetAlchemyRecipeStates_020ac2d4(0, keys, states, recipes.size);
    const chance = r.variant > 0 ? g.func_ov006_02153f24(book, r.variant) : 0;
    const lo = chance && limit ? seedFor(chance * 100 + (limit === 98 ? -1 : 0)) : mode === "manual" ? 0 : 1;
    const pot: Pot = { random: { hi: 0, lo }, pending: null };
    const action =
      mode === "manual" ? { kind: mode, ingredients: r.ingredients } : { kind: mode, recipe: r.id, count };
    const before = h.seal();
    const events = alchemy(h, items, recipes, pot, action);
    assert.equal(Buffer.compare(before, h.seal()), 0);
    assert.deepEqual(alchemy(h, items, recipes, pot, action), [{ kind: "refused", reason: "busy" }]);
    pot.pending = structuredClone(pot.pending);

    let made = r.id;
    if (r.variant > 0) {
      g._Z12SeedRandom32P6Randomjj(rng, 0, lo);
      const value = g._Z13NextRandomMaxP6Randomi(rng, 10000);
      if (limit) assert.equal(value, chance * 100 + (limit === 98 ? -1 : 0));
      assert.deepEqual(events[0], { kind: "draw", caller: mode, value, chance });
      if (Math.floor(value / 100) < chance) {
        made = r.variant;
        miracles++;
      }
      draws++;
    } else assert.deepEqual(events, [{ kind: "mix", ticks: 13 }]);
    const actual = native.get(made),
      source = native.get(r.id);
    assert(actual && source);
    const id = v.getInt16(actual + 2, true);
    g._Z17LockResourceMutexv();
    g.RecordAlchemyRecipeMade_ov006_02153cbc(book, made, made === r.id ? -1 : r.id, list);
    v.setInt16(result + 24, id, true);
    g.func_ov006_0215759c(result, source, count);
    let saved: Uint8Array | undefined;
    const first = !recipeState(h, made).made;
    const award = { kind: "made", recipe: made, count, first };
    if (r.variant > 0) {
      const decision = alchemy(h, items, recipes, pot, {
        kind: "confirm",
        card,
        boundary: atCounter(h, "alchemy"),
      });
      assert.deepEqual(decision[0], award);
      const save = decision.find((e) => e.kind === "saved");
      assert(save);
      saved = save.card;
    }
    for (let i = 0; i < 12; i++) assert.deepEqual(alchemy(h, items, recipes, pot, { kind: "tick" }), []);
    const done = alchemy(h, items, recipes, pot, { kind: "tick" });
    if (!saved) assert.deepEqual(done[0], award);
    assert.deepEqual(done.at(-1), { kind: "reveal", item: id, count });
    assert(recipeState(h, made).made);
    c.save.set(card);
    const progress = 0x870000,
      scratch = 0x880000,
      dest = g.gSaveMemory.value + slotSize;
    v.setUint32(progress + 4, dest, true);
    v.setUint32(0x2108e00, dest, true);
    assert.equal(g.WriteSaveData_020a9eb8(progress, scratch, saved ? 8 : 0, saved ? 0 : 1), 1);
    const expected = card.slice();
    if (saved) {
      for (const at of [16, slotSize + 16])
        expected.set(c.save.subarray(slotSize + 16, slotSize + 0x6ff4), at);
    } else expected.set(c.save.subarray(slotSize), slotSize);
    const predicted = saved ?? card.slice();
    if (!saved) predicted.set(h.seal(), slotSize);
    if (Buffer.compare(predicted, expected)) {
      const diff = [];
      for (let i = slotSize + 136; i < expected.length && diff.length < 12; i++)
        if (predicted[i] !== expected[i]) diff.push([(i - slotSize).toString(16), predicted[i], expected[i]]);
      throw Error(JSON.stringify({ recipe: r.id, mode, limit, made, diff }));
    }
    mixtures++;
  }
}
console.log({ matches, chances, mixtures, draws, miracles });
