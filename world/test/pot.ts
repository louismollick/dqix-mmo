import assert from "node:assert/strict";
import {
  acceptRecipe,
  chooseBatch,
  mixRecipe,
  type Pot,
  type readRecipes,
  recipeOffer,
} from "../src/alchemy.ts";
import { addPlayTime } from "../src/clock.ts";
import type { Items } from "../src/items.ts";
import { required } from "../src/records.ts";
import type { StoryData } from "../src/story.ts";
import { type CounterInput, type CounterObservation, compareCounter } from "./counter.ts";
import { atCounter } from "./kit/reference.ts";

export function checkPot(
  story: StoryData,
  items: Items,
  recipes: ReturnType<typeof readRecipes>,
  input: CounterInput & { random: Pot["random"]; stamp: number },
  observed: CounterObservation,
) {
  const { choice } = input;
  const rare = choice === "offer" || choice === "save";
  const recipe = required(
    [...recipes.values()].filter((r) => r.base <= 0).sort((a, b) => a.typeOrder - b.typeOrder)[rare ? 16 : 0],
  );
  compareCounter(
    story,
    100,
    choice === "decline" ? null : "alchemy",
    input,
    observed,
    (hero, pause, card) => {
      let offer = required(recipeOffer(hero, items, recipe) ?? undefined);
      [hero, offer] = pause(hero, offer);
      const details = { messages: offer.messages, selected: 0, batches: offer.count, updates: 0, made: 0 };
      if (!offer.limit) return { hero, details };
      details.selected = offer.recipe;
      const answer = acceptRecipe(offer, choice !== "cancel");
      details.messages.push(...answer.messages);
      let batch = answer.batch;
      if (answer.quantity) {
        let quantity = answer.quantity;
        [hero, quantity] = pause(hero, quantity);
        const count = choice === "quantityCancel" ? null : choice === "two" ? 2 : quantity.limit;
        const result = chooseBatch(quantity, count);
        details.messages.push(...result.messages);
        batch = result.batch;
      }
      if (!batch) return { hero, details };
      details.batches = batch.count;
      let pot: Pot = { pending: null, random: { ...input.random } },
        saved = card;
      function step(action: Parameters<typeof mixRecipe>[4]) {
        const { events, messages } = mixRecipe(hero, items, recipes, pot, action);
        details.messages.push(...messages);
        for (const e of events) {
          assert(e.kind !== "refused");
          if (e.kind === "saved") saved = e.card;
          if (e.kind === "made") details.made = e.recipe;
          if (e.kind === "reveal") {
            assert.equal(e.count, details.batches);
            assert.equal(e.item, required(recipes.get(details.made)).result);
          }
        }
      }
      step({ kind: "recipe", ...batch });
      while (pot.pending) {
        [hero, pot] = pause(hero, pot);
        if (pot.pending?.phase === "confirm") {
          if (choice === "offer") step({ kind: "cancel" });
          else {
            assert(input.stamp > 0);
            addPlayTime(hero, input.stamp);
            step({ kind: "confirm", card, boundary: atCounter(hero, "alchemy") });
          }
        } else {
          assert(++details.updates < 100);
          step({ kind: "tick" });
        }
      }
      return { hero, saved, details };
    },
    choice !== "decline",
  );
}
