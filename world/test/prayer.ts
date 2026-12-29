import assert from "node:assert/strict";
import { required } from "../src/records.ts";
import {
  advancePrayer,
  churchFarewell,
  churchFee,
  churchOffer,
  confirmPrayer,
  divination,
} from "../src/services.ts";
import type { HeroRules } from "../src/stats.ts";
import type { StoryData } from "../src/story.ts";
import { type CounterInput, type CounterObservation, compareCounter } from "./counter.ts";

export function checkPrayer(
  story: StoryData,
  rules: HeroRules,
  input: CounterInput,
  observed: CounterObservation,
) {
  const { choice } = input;
  compareCounter(story, 3, "church", input, observed, (hero, pause) => {
    const lines: number[] = [],
      numbers: number[] = [],
      jingles: number[] = [];
    const before = hero.gold;
    let waits = 0;
    if (choice === "divination") {
      const { messages, events } = divination(hero, rules);
      lines.push(...messages);
      for (const e of events) if (e.remaining) numbers.push(e.remaining);
    } else {
      const kind = choice === "resurrect" || choice === "uncurse" ? choice : "purify";
      const index = kind === "resurrect" ? 1 : 0;
      const member = choice === "cancel" ? null : required(hero.order[index]);
      let offer = churchOffer(hero, kind, member);
      [hero, offer] = pause(hero, offer);
      lines.push(...offer.messages);
      if (offer.request) {
        numbers.push(offer.request.fee);
        const confirmation = confirmPrayer(hero, offer.request, choice !== "decline");
        lines.push(...confirmation.messages);
        let wait = confirmation.wait;
        if (wait) jingles.push(wait.jingle);
        while (wait) {
          assert(++waits < 500);
          [hero, wait] = pause(hero, wait);
          assert.equal(before - hero.gold, offer.request.fee);
          assert.equal(churchFee(hero.party(index), kind), offer.request.fee);
          const next = advancePrayer(hero, rules, wait);
          if (next.wait) assert.equal(next.events.length + next.messages.length, 0);
          else assert.equal(churchFee(hero.party(index), kind), null);
          lines.push(...next.messages);
          wait = next.wait;
        }
      }
    }
    lines.push(churchFarewell);
    return { hero, details: { lines, numbers, jingles, paid: before - hero.gold, waits } };
  });
}
