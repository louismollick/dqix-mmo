import assert from "node:assert/strict";
import { BUTTONS } from "../../../server/src/console.ts";
import {
  alchemy,
  alchemyWarning,
  learnRecipe,
  type Pot,
  readRecipes,
  recipeOffer,
} from "../../src/alchemy.ts";
import { addPlayTime } from "../../src/clock.ts";
import { addStack, itemCount, readItems, takeItem } from "../../src/items.ts";
import { required } from "../../src/records.ts";
import { counter } from "../counter.ts";
import { atCounter } from "./reference.ts";

const { p, visit } = counter(
  50101,
  100,
  "R01Q0",
  /^UpdateKrakPotMenu_|^UpdateKrakPotRecipeAlchemise_|^RecordAlchemyRecipeMade_|^TypeKrakPotMessage_|^WriteSaveData_/,
);
const items = readItems(p.rom, p.modules),
  recipes = readRecipes(p.rom);
const byType = [...recipes.values()].filter((r) => r.base <= 0).sort((a, b) => a.typeOrder - b.typeOrder);
let ticks = 0;
for (const choice of ["make", "missing", "cancel", "decline", "offer", "save"] as const) {
  const rare = choice === "offer" || choice === "save";
  // First entry on page one or two of the type-sorted list.
  const recipe = required(byType[rare ? 16 : 0]);
  const { c, run, check, elapsed, card } = visit((h) => {
    if (rare) learnRecipe(h, recipe);
    if (rare || choice === "missing")
      for (const i of recipe.ingredients) {
        const item = required(items.get(i.item));
        takeItem(h, item, itemCount(h, item, true), true);
        if (rare) addStack(h, item, i.count);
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
  const until = { make: 450, missing: 330, cancel: 320, decline: 60, offer: 1350, save: 1640 }[choice];
  ticks += run(
    (t) => {
      if (rare && t >= 269 && t < 317)
        return t >= 313 ? BUTTONS.left : (t >= 285 && t < 289) || (t >= 299 && t < 303) ? BUTTONS.right : 0;
      return t % 15 === 0 ? (t >= until ? BUTTONS.b : BUTTONS.a) : 0;
    },
    (name, a, b, n) => {
      if (name.startsWith("UpdateKrakPotMenu_") && m[a + 0x38f] === 10 && m[a + 0x390] === 2) {
        selected = v.getInt16(v.getUint32(a + 0x34, true), true);
        batches = required(m[a + 0x387]);
      }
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
  check(
    choice === "decline" ? null : "alchemy",
    (hero, pause) => {
      let log: Uint8Array = card;
      let pot: Pot = { pending: null, random: { ...random } };
      let offer = required(recipeOffer(hero, items, recipe) ?? undefined);
      [hero, offer] = pause(hero, offer);
      const lines = [offer.message];
      if (choice === "cancel" || choice === "missing") {
        assert.equal(offer.limit === 0, choice === "missing");
        assert.equal(made, 0);
        assert.deepEqual(messages, choice === "missing" ? [...lines, 1, 0] : [...lines, 0]);
        return hero;
      }
      assert.equal(selected, offer.recipe);
      assert.equal(batches, 1);
      lines.push(8);
      const events = alchemy(hero, items, recipes, pot, { kind: "recipe", recipe: offer.recipe, count: 1 });
      const start = events[0];
      assert(start?.kind === "mix" || start?.kind === "draw");
      if (start.kind === "draw") {
        const sex = hero.party(hero.order.indexOf(0)).sex;
        lines.push(...alchemyWarning(start.chance, sex));
        [hero, pot] = pause(hero, pot);
        if (choice === "offer") {
          assert.deepEqual(alchemy(hero, items, recipes, pot, { kind: "cancel" }), [{ kind: "cancelled" }]);
          assert.deepEqual(messages, [...lines, 25, 1, 0]);
          return hero;
        }
        assert(stamp > 0);
        addPlayTime(hero, stamp);
        const accepted = alchemy(hero, items, recipes, pot, {
          kind: "confirm",
          card,
          boundary: atCounter(hero, "alchemy"),
        });
        const saved = accepted.find((e) => e.kind === "saved");
        assert(saved);
        log = saved.card;
        assert.equal(accepted.find((e) => e.kind === "made")?.recipe, made);
        lines.push(54, 55, 26);
      }
      assert.equal(updates, pot.pending?.ticks);
      const result = required(recipes.get(made));
      for (let i = 0; i < updates; i++) {
        [hero, pot] = pause(hero, pot);
        const events = alchemy(hero, items, recipes, pot, { kind: "tick" });
        if (i + 1 < updates) assert.equal(events.length, 0);
        else {
          if (!rare) assert.equal(events.find((e) => e.kind === "made")?.recipe, made);
          assert.deepEqual(events.at(-1), { kind: "reveal", item: result.result, count: 1 });
        }
      }
      assert.equal(pot.pending, null);
      lines.push(12, 56);
      if (rare)
        lines.push(
          ...(result.id === recipe.id ? [31, 32] : [27 + hero.party(0).sex, 29 + hero.party(0).sex]),
        );
      assert.deepEqual(messages, [...lines, 1, 0]);
      return { hero, saved: log };
    },
    choice !== "decline",
  );
}
console.log({ ticks });
