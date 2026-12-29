import assert from "node:assert/strict";
import { required } from "../src/records.ts";
import type { HeroRules } from "../src/stats.ts";
import type { StoryData } from "../src/story.ts";
import {
  abbeyOffer,
  advanceAbbey,
  chooseVocation,
  confirmAbbey,
  type readAbbey,
  vocations,
} from "../src/vocations.ts";
import { type CounterInput, type CounterObservation, compareCounter } from "./counter.ts";

export function checkAbbey(
  story: StoryData,
  rules: HeroRules,
  data: ReturnType<typeof readAbbey>,
  input: CounterInput,
  observed: CounterObservation,
) {
  const { choice } = input;
  compareCounter(story, 17, "abbey", input, observed, (hero, pause) => {
    const member = required(hero.order[0]),
      job = required(vocations(hero, data)[0]);
    const rev = choice === "revMember" || choice === "revocate" || choice === "decline" || choice === "low";
    let offer = abbeyOffer(
      hero,
      data,
      choice === "refuse" || choice === "leave"
        ? null
        : choice === "member" || choice === "revMember"
          ? { kind: "cancelMember", service: rev ? "revocate" : "change" }
          : rev
            ? { kind: "revocate", member }
            : { kind: "change", member, job },
    );
    [hero, offer] = pause(hero, offer);
    const messages = offer.messages,
      jingles: number[] = [],
      waits: number[] = [];
    let applied = -1,
      selected = -1,
      updates = 0,
      tail = 0;
    let retry = offer.retry;
    if (offer.selection) {
      const confirm = confirmAbbey(offer.selection, choice !== "cancel" && choice !== "decline");
      messages.push(...confirm.messages);
      retry = confirm.retry;
      let wait = confirm.wait;
      if (wait) jingles.push(wait.jingle);
      const quests = hero.questState.slice();
      while (wait) {
        assert(updates + tail + waits.length < 500);
        [hero, wait] = pause(hero, wait);
        if (rev) updates++;
        else if (applied < 0) waits.push(2);
        else tail++;
        const next = advanceAbbey(hero, rules, data, wait);
        for (const event of next.events) {
          if (event.kind === "changed" || event.kind === "revoked") {
            assert.equal(applied, -1);
            applied = event.member;
            if (event.kind === "changed") selected = event.job;
          }
        }
        if (next.wait) {
          assert.deepEqual(hero.questState, quests);
          assert.equal(next.messages.length, 0);
        }
        messages.push(...next.messages);
        wait = next.wait;
      }
    }
    if (retry) {
      [hero, retry] = pause(hero, retry);
      messages.push(...chooseVocation(hero, data, retry, null).messages);
    }
    return { hero, details: { messages, jingles, waits, applied, selected, updates, tail } };
  });
}
