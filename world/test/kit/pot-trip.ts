import assert from "node:assert/strict";
import { BUTTONS } from "../../../server/src/console.ts";
import { learnRecipe, readRecipes } from "../../src/alchemy.ts";
import { addStack, itemCount, readItems, takeItem } from "../../src/items.ts";
import { required } from "../../src/records.ts";
import { counter } from "../counter.ts";
import { checkPot } from "../pot.ts";

const { p, visit, story } = counter(
  50101,
  100,
  "R01Q0",
  /^UpdateKrakPotMenu_|^UpdateKrakPotRecipeAlchemise_|^RecordAlchemyRecipeMade_|^TypeKrakPotMessage_|^WriteSaveData_/,
);
const items = readItems(p.rom, p.modules),
  recipes = readRecipes(p.rom);
const byType = [...recipes.values()].filter((r) => r.base <= 0).sort((a, b) => a.typeOrder - b.typeOrder);
let ticks = 0;
for (const choice of [
  "multi",
  "two",
  "quantityCancel",
  "make",
  "missing",
  "cancel",
  "decline",
  "offer",
  "save",
] as const) {
  const rare = choice === "offer" || choice === "save";
  // First entry on page one or two of the type-sorted list.
  const recipe = required(byType[rare ? 16 : 0]);
  const { c, run, snapshot, elapsed } = visit((h) => {
    if (rare) learnRecipe(h, recipe);
    if (rare || choice === "missing" || choice === "multi" || choice === "two" || choice === "quantityCancel")
      for (const i of recipe.ingredients) {
        const item = required(items.get(i.item));
        takeItem(h, item, itemCount(h, item, true), true);
        if (choice !== "missing") addStack(h, item, i.count * (rare ? 1 : 4));
      }
  });
  let selected = 0,
    batches = 0,
    updates = 0,
    made = 0,
    stamp = -1;
  const messages: number[] = [];
  const { memory: m, view: v } = c;
  const rng = (c.game as typeof c.game & { _Z11GetBTRandomv(): number })._Z11GetBTRandomv();
  const random = { lo: v.getUint32(rng, true), hi: v.getUint32(rng + 4, true) };
  const until = {
    multi: 540,
    two: 540,
    quantityCancel: 450,
    make: 450,
    missing: 330,
    cancel: 320,
    decline: 60,
    offer: 1350,
    save: 1640,
  }[choice];
  ticks += run(
    (t) => {
      if ((choice === "multi" || choice === "two") && t >= 440 && t < 467)
        return t >= 450 && t < 454 ? (choice === "two" ? BUTTONS.up : BUTTONS.left) : 0;
      if (rare && t >= 269 && t < 317)
        return t >= 313 ? BUTTONS.left : (t >= 285 && t < 289) || (t >= 299 && t < 303) ? BUTTONS.right : 0;
      return t % 15 === 0 ? (t >= until ? BUTTONS.b : BUTTONS.a) : 0;
    },
    (name, a, b, n) => {
      if (
        name.startsWith("UpdateKrakPotMenu_") &&
        m[a + 0x38f] === 10 &&
        [2, 9].includes(required(m[a + 0x390]))
      ) {
        selected = v.getInt16(v.getUint32(a + 0x34, true), true);
        batches = required(m[a + 0x387]);
      }
      if (name.startsWith("UpdateKrakPotRecipeAlchemise_")) batches = required(m[a + 0x387]);
      if (name.startsWith("TypeKrakPotMessage_") && m[a + 0x392] === 0) {
        const id = v.getInt16(a + 0x37e, true);
        if (messages.at(-1) !== id) messages.push(id);
      }
      if (
        name.startsWith("UpdateKrakPotRecipeAlchemise_") &&
        [150, 100, 101, 102, 15, 16, 17].includes(required(m[a + 0x390]))
      )
        updates++;
      if (name.startsWith("RecordAlchemyRecipeMade_")) made = b;
      if (name.startsWith("WriteSaveData_")) {
        assert.equal(n, 8);
        stamp = elapsed();
      }
    },
  );
  const { input, observed } = snapshot();
  checkPot(
    story,
    items,
    recipes,
    { ...input, choice, random, stamp },
    { ...observed, details: { messages, selected, batches, made, updates } },
  );
}
console.log({ ticks });
