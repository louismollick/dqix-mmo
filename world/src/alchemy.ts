import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Hero } from "./hero.ts";
import {
  giveItem,
  type Item,
  type ItemEvent,
  type Items,
  itemCount,
  recordObtained,
  takeItem,
} from "./items.ts";
import { type FieldRandom, next } from "./random.ts";
import { canSave, exportCard, type SaveState } from "./save.ts";
import { rows } from "./tables.ts";

type Ingredient = { item: number; count: number };
const stats = [
  null,
  "strength",
  "agility",
  "resilience",
  "deftness",
  "charm",
  "magicalMending",
  "magicalMight",
  "maxHp",
  "maxMp",
] as const;
export function readRecipes(rom: Rom) {
  const data = unfold(rom.file("data/bin/recipe.gp2"))[0]?.()[0];
  if (!data) throw Error("Missing recipe table");
  const recipes = new Map<number, Recipe>();
  for (const { op, arg } of rows(data)) {
    if (op !== 103) continue;
    const ingredients: Ingredient[] = [];
    for (const at of [2, 4, 6]) if (arg(at) > 0) ingredients.push({ item: arg(at), count: arg(at + 1) });
    const stat = stats[arg(8)];
    if (stat === undefined) throw Error("Invalid recipe stat");
    recipes.set(arg(0), {
      id: arg(0),
      result: arg(1),
      ingredients,
      stat,
      min: arg(9),
      max: arg(10),
      low: arg(11),
      high: arg(12),
      category: arg(14),
      subcategory: arg(15),
      variant: arg(16),
      base: arg(17),
      typeOrder: arg(18),
      nameOrder: arg(19),
    });
  }
  return recipes;
}
export type Recipe = {
  id: number;
  result: number;
  ingredients: Ingredient[];
  stat: (typeof stats)[number];
  min: number;
  max: number;
  low: number;
  high: number;
  category: number;
  subcategory: number;
  variant: number;
  base: number;
  typeOrder: number;
  nameOrder: number;
};
type Recipes = ReadonlyMap<number, Recipe>;

export function recipeChance(h: Hero, r: Recipe) {
  if (!r.stat) return 100;
  const stat = h.party(h.order.indexOf(0)).stat(r.stat);
  const slope = Math.fround((r.max - r.min) / (r.high - r.low));
  const percent = Math.trunc(Math.fround((stat - r.low) * slope)) + r.min;
  return Math.min(r.max, Math.max(r.min, percent));
}
function entries(h: Hero) {
  return new Uint16Array(h.alchemy.buffer, h.alchemy.byteOffset + 4, 471);
}
export function recipeState(h: Hero, id: number) {
  const packed = entries(h).find((n) => n >>> 2 === id) ?? 0;
  return { known: !!(packed & 1), made: !!(packed & 2) };
}
function mark(h: Hero, id: number, made: boolean) {
  const values = entries(h),
    at = values.findIndex((n) => !(n >>> 2) || n >>> 2 === id);
  if (at < 0) throw Error("Full recipe table");
  const before = values[at] ?? 0;
  values[at] = (id << 2) | 1 | (before & 2) | (made ? 2 : 0);
  return !(before & 2) && made;
}
export function learnRecipe(h: Hero, recipe: Recipe) {
  if (recipeState(h, recipe.id).known) return [];
  mark(h, recipe.id, false);
  return [{ kind: "learnedRecipe" as const, recipe: recipe.id }];
}

function made(h: Hero, recipes: Recipes, recipe: Recipe) {
  const first = mark(h, recipe.id, true);
  const records = view(h.records.subarray(0x3c)),
    alchemy = view(h.alchemy);
  let count = records.getUint32(16, true) >>> 23;
  if (first) count = Math.min(500, count + 1);
  if (recipe.base > 0) {
    mark(h, recipe.base, false);
    // A miracle makes the base known, but never counts as making it.
    // The original recounts only non-variant entries at this point.
    count = 0;
    for (const n of entries(h)) if (n & 2 && (recipes.get(n >>> 2)?.base ?? 0) < 0) count++;
  }
  records.setUint32(16, (records.getUint32(16, true) & 0x7fffff) | (count << 23), true);
  alchemy.setUint32(0, Math.min(99999, alchemy.getUint32(0, true) + 1), true);
  records.setUint16(0x82, Math.min(65535, records.getUint16(0x82, true) + 1), true);
  return first;
}

// 0215fd60 merges repeats before 02071da4 compares exact multiples in
// table order. Variants share a base's ingredients and follow it in the file.
export function matchRecipe(recipes: Recipes, ingredients: readonly Ingredient[]) {
  if (!ingredients.length || ingredients.length > 3) return null;
  const supplied = new Map<number, number>();
  for (const { item, count } of ingredients) {
    if (!Number.isInteger(count) || count < 1 || count > 9) return null;
    supplied.set(item, (supplied.get(item) ?? 0) + count);
  }
  for (const r of recipes.values()) {
    if (r.ingredients.length !== supplied.size) continue;
    let batches = 0;
    for (const { item, count } of r.ingredients) {
      const n = (supplied.get(item) ?? 0) / count;
      if (!Number.isInteger(n) || !n || (batches && n !== batches)) {
        batches = 0;
        break;
      }
      batches = n;
    }
    if (batches) return { recipe: r.id, count: batches };
  }
  return null;
}
type Batch = { recipe: number; count: number };
type Start = ({ kind: "recipe" } & Batch) | { kind: "manual"; ingredients: readonly Ingredient[] };
export type Pot = {
  random: FieldRandom;
  pending: null | (Batch & { result: number; phase: "confirm" | "mix" | "reveal"; ticks: number });
};
type Action =
  | Start
  | { kind: "tick" }
  | { kind: "cancel" }
  | { kind: "confirm"; card: Uint8Array; boundary: SaveState };
type Event =
  | ItemEvent
  | { kind: "refused"; reason: "unknown" | "busy" | "recipe" | "idle" }
  | { kind: "draw"; caller: "manual" | "recipe"; value: number; chance: number }
  | { kind: "confirm"; chance: number }
  | { kind: "cancelled" }
  | { kind: "mix"; ticks: number }
  | { kind: "made"; recipe: number; count: number; first: boolean }
  | { kind: "overflow"; item: number; count: number }
  | { kind: "reveal"; item: number; count: number }
  | ReturnType<typeof exportCard>;

function available(h: Hero, items: Items, r: Recipe, count: number) {
  return r.ingredients.every((i) => {
    const ingredient = items.get(i.item);
    return ingredient && itemCount(h, ingredient, true) >= count * i.count;
  });
}
// Selecting a known recipe does not roll or consume anything until
// the player accepts the ingredients and chooses the batch size.
export function recipeOffer(h: Hero, items: Items, r: Recipe) {
  if (r.base > 0 || !recipeState(h, r.id).known) return null;
  let limit = 0;
  while (limit < 9 && available(h, items, r, limit + 1)) limit++;
  return { recipe: r.id, limit, count: limit ? 1 : 0, messages: limit ? [3] : [2, 1, 0] };
}
type RecipeOffer = NonNullable<ReturnType<typeof recipeOffer>>;
export function acceptRecipe(offer: RecipeOffer, yes: boolean) {
  if (!offer.limit) throw Error("No ingredients");
  if (!yes) return { messages: [0], quantity: null, batch: null };
  if (offer.limit > 1)
    return { messages: [6], quantity: { recipe: offer.recipe, limit: offer.limit }, batch: null };
  return { messages: [8], quantity: null, batch: { recipe: offer.recipe, count: offer.count } };
}

export function chooseBatch(quantity: Pick<RecipeOffer, "recipe" | "limit">, count: number | null) {
  if (count === null) return { messages: [0], batch: null };
  if (!Number.isInteger(count) || count < 1 || count > quantity.limit) throw Error("Invalid batch size");
  return { messages: [7], batch: { recipe: quantity.recipe, count } };
}

// The recipe counter owns the dialogue around the same mix and save
// operations used by manual alchemy.
export function mixRecipe(
  h: Hero,
  items: Items,
  recipes: Recipes,
  pot: Pot,
  action: Exclude<Action, { kind: "manual" }>,
) {
  const pending = pot.pending;
  const events = alchemy(h, items, recipes, pot, action);
  const messages: number[] = [];
  const sex = h.party(h.order.indexOf(0)).sex;
  for (const event of events) {
    if (event.kind === "draw") messages.push(...alchemyWarning(event.chance, sex));
    if (event.kind === "cancelled") messages.push(25, 1, 0);
    if (event.kind === "saved") messages.push(54, 55, 26);
    if (event.kind === "reveal") {
      messages.push(12, 56);
      if (pending?.phase === "reveal")
        messages.push(...(pending.result === pending.recipe ? [31, 32] : [27 + sex, 29 + sex]));
      messages.push(1, 0);
    }
  }
  return { messages, events };
}

function alchemyWarning(chance: number, sex: number) {
  const odds = chance === 100 ? 22 + sex : chance >= 10 ? 18 : chance >= 3 ? 17 : 16;
  return [13, 14 + sex, odds, ...(chance === 100 ? [24] : [19, 20, 21])];
}
function deliver(h: Hero, item: Item, count: number, events: Event[]) {
  function give(n: number, recipient: number | "bag") {
    for (const e of giveItem(h, item, n, recipient)) {
      if (e.kind !== "received") continue;
      count -= e.count;
      events.push(e);
    }
  }
  // AddItem_0207d300 fills hands before the bag for portable supplies.
  if (item.category === 8 && !(item.flags & (1 << 25))) {
    for (const [i, id] of h.order.entries()) {
      if (!count || h.party(i).npcKind) continue;
      const free = h.held(i).filter((n) => n <= 0).length;
      if (free) give(Math.min(count, free), id);
    }
  }
  if (count) give(count, "bag");
  // A capped stack still reports a successful insertion.
  if (count && itemCount(h, item)) recordObtained(h, item);
  if (count) events.push({ kind: "overflow", item: item.id, count });
}
function finish(h: Hero, items: Items, recipes: Recipes, r: Recipe, result: Recipe, count: number): Event[] {
  const item = items.get(result.result);
  if (!item) throw Error("Missing recipe result");
  if (!available(h, items, r, count)) return [{ kind: "refused", reason: "missing" }];
  const first = made(h, recipes, result);
  const events: Event[] = [{ kind: "made", recipe: result.id, count, first }];
  // The result is awarded before any component is removed, even at 99.
  deliver(h, item, count, events);
  for (let i = 0; i < count; i++)
    for (const ingredient of r.ingredients) {
      const part = items.get(ingredient.item);
      if (!part) throw Error("Missing ingredient");
      for (let j = 0; j < ingredient.count; j++) events.push(...takeItem(h, part, 1, true));
    }
  return events;
}

// From a confirmed mixture, the overlay waits ten ticks, starts two
// animation stages on successive ticks, then shows the result. A miracle
// rolls before the extra prompt and commits before the mandatory save.
export function alchemy(h: Hero, items: Items, recipes: Recipes, pot: Pot, a: Action): Event[] {
  const pending = pot.pending;
  if (a.kind === "manual" || a.kind === "recipe") {
    if (pending) return [{ kind: "refused", reason: "busy" }];
    const batch = a.kind === "manual" ? matchRecipe(recipes, a.ingredients) : a;
    if (!batch) return [{ kind: "refused", reason: "recipe" }];
    const { recipe, count } = batch,
      r = recipes.get(recipe);
    if (!r || r.base > 0 || !Number.isInteger(count) || count < 1 || (a.kind === "recipe" && count > 9))
      return [{ kind: "refused", reason: "choice" }];
    if (a.kind === "recipe" && !recipeState(h, r.id).known) return [{ kind: "refused", reason: "unknown" }];
    if (!available(h, items, r, count)) return [{ kind: "refused", reason: "missing" }];
    if (r.variant > 0) {
      const variant = recipes.get(r.variant);
      if (!variant) throw Error("Missing variant");
      const chance = recipeChance(h, variant),
        value = Math.min(9999, Math.trunc(Math.fround(next(pot.random) * 10000)));
      pot.pending = {
        recipe,
        count,
        result: value < chance * 100 ? variant.id : r.id,
        phase: "confirm",
        ticks: 0,
      };
      return [
        { kind: "draw", caller: a.kind, value, chance },
        { kind: "confirm", chance },
      ];
    }
    pot.pending = { recipe, count, result: r.id, phase: "mix", ticks: 13 };
    return [{ kind: "mix", ticks: 13 }];
  }
  if (!pending) return [{ kind: "refused", reason: "idle" }];
  const { recipe, count, phase } = pending,
    r = recipes.get(recipe),
    result = recipes.get(pending.result);
  if (!r || !result) throw Error("Invalid pending recipe");
  if (phase === "confirm") {
    if (a.kind === "tick") return [];
    if (a.kind === "cancel") {
      pot.pending = null;
      return [{ kind: "cancelled" }];
    }
    if (a.card.length !== 65536) return [{ kind: "refused", reason: "choice" }];
    if (!canSave(h, a.boundary, "alchemy")) return [{ kind: "refused", reason: "busy" }];
    const events = finish(h, items, recipes, r, result, count);
    if (events[0]?.kind === "refused") {
      pot.pending = null;
      return events;
    }
    const saved = exportCard(a.card, h, a.boundary, { kind: "alchemy" });
    pot.pending = { ...pending, phase: "reveal", ticks: 13 };
    return [...events, saved, { kind: "mix", ticks: 13 }];
  }
  if (a.kind !== "tick") return [{ kind: "refused", reason: "busy" }];
  if (--pending.ticks) return [];
  pot.pending = null;
  const events = phase === "mix" ? finish(h, items, recipes, r, result, count) : [];
  if (events[0]?.kind !== "refused") events.push({ kind: "reveal", item: result.result, count });
  return events;
}
