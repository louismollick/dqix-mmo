import { expect, spyOn, test } from "bun:test";
import * as events from "@dqix/world/event";
import * as field from "@dqix/world/field/fight";
import { draw } from "@dqix/world/field/loot";
import { next } from "@dqix/world/random";
import { required } from "@dqix/world/records";
import * as room from "@dqix/world/room";
import * as story from "@dqix/world/story";
import * as session from "../../src/next/session.ts";
import type { Inputs } from "./opening-proof.ts";

// Plant faults at the same boundaries the driver uses. A refusal or crash
// somewhere else is not evidence that the comparison detected this fault.
export function controls(clean: Inputs, run: (input: Inputs) => void) {
  function check(
    name: string,
    reason: RegExp,
    plant: (input: Inputs) => { mockRestore(): void } | undefined,
  ) {
    test(`opening rejects ${name}`, () => {
      const input = structuredClone(clean);
      const hook = plant(input);
      try {
        expect(() => run(input)).toThrow(reason);
      } finally {
        hook?.mockRestore();
      }
    }, 60000);
  }
  const { updateEvent } = events,
    { answerEventQuestion } = story,
    { snapshot } = session,
    { leaveFight } = field,
    { step } = room;
  check("sixty extra updates", /script duration/, () =>
    spyOn(events, "updateEvent").mockImplementation((file, s, ...args) => {
      if (s.tick < 60) return { tick: s.tick++, pcs: [], calls: [], effects: [], cues: [] };
      return updateEvent(file, s, ...args);
    }),
  );
  check("faster window closing", /script duration/, () =>
    spyOn(events, "updateEvent").mockImplementation((file, s, ...args) => {
      if (s.closing) s.closing = 1;
      return updateEvent(file, s, ...args);
    }),
  );
  check("reversed answers", /message order/, () =>
    spyOn(story, "answerEventQuestion").mockImplementation((h, q, answer, at) =>
      answerEventQuestion(h, q, answer === "yes" ? "no" : answer, at),
    ),
  );
  check("a missing question", /public reply/, () =>
    spyOn(session, "snapshot").mockImplementation((...args) => {
      const v = snapshot(...args);
      if (v.prompt?.kind === "event") delete v.prompt.prompt;
      return v;
    }),
  );
  check("a different ambient caller", /external draws/, (input) => {
    required(input.ambient[0])[0] = "other";
    return undefined;
  });
  check("a dropped final camera draw", /external draws/, (input) => {
    input.tail.pop();
    return undefined;
  });
  for (const generator of ["field", "loot"])
    check(`an extra ${generator} roll`, new RegExp(`${generator} after settlement`), () =>
      spyOn(field, "leaveFight").mockImplementation((t, ...args) => {
        leaveFight(t, ...args);
        if (generator === "field") next(t.field);
        else draw(t.random);
      }),
    );
  check("a constant battle timestamp", /battle timestamp/, () =>
    spyOn(room, "step").mockImplementation((r, actions, _, ...args) => step(r, actions, 1, ...args)),
  );
}
