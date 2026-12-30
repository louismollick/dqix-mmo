import { expect, spyOn, test } from "bun:test";
import { join } from "node:path";
import * as events from "@dqix/world/event";
import * as field from "@dqix/world/field/fight";
import { draw } from "@dqix/world/field/loot";
import { Hero } from "@dqix/world/hero";
import { next } from "@dqix/world/random";
import { required } from "@dqix/world/records";
import * as room from "@dqix/world/room";
import * as story from "@dqix/world/story";
import * as session from "../../src/next/session.ts";
import { mutations } from "./opening-mutants.ts";
import type { Inputs, Observed } from "./opening-proof.ts";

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
  check("redistributed loading time", /transfer frames/, (input) => {
    required(input.pauses[6])[2]++;
    required(input.pauses[7])[2]--;
    return undefined;
  });
  for (const delta of [1, 30])
    check(delta === 1 ? "fractional walking drift" : "offsetting walking seconds", /transfer frames/, () =>
      spyOn(room, "step").mockImplementation((r, actions, ...rest) => {
        const result = step(r, actions, ...rest);
        const s = required(result.room.seats[0]),
          at = s.trip?.tick;
        if (!actions.length && (at === 10 || at === 800)) {
          const sign = at === 10 ? 1 : -1;
          if (delta === 1) s.frames = (s.frames ?? 0) + sign;
          else {
            const h = Hero.read(s.slot);
            h.playTime += sign;
            s.slot = h.seal();
          }
        }
        return result;
      }),
    );
  // Bypass the caller spy to check the final state independently.
  const lateDraw = draw;
  for (const generator of ["loot", "public"])
    check(
      `a late ${generator} draw`,
      generator === "loot" ? /field generator through save/ : /public generator at save/,
      () =>
        spyOn(room, "step").mockImplementation((r, actions, ...rest) => {
          const result = step(r, actions, ...rest);
          if (actions.some((a) => a.kind === "menu" && a.action.kind === "closeMenu")) {
            const t = required(result.room.seats[0]?.trip ?? undefined);
            if (generator === "loot") lateDraw(t.random);
            else next(t.field);
          }
          return result;
        }),
    );
  for (const name of ["pose", "control", "map", "dialogue key", "return map"])
    check(
      `a corrupt public ${name}`,
      name === "dialogue key"
        ? /dialogue identity/
        : name === "return map"
          ? /live return map/
          : /public navigation/,
      () => {
        let menu = false;
        return spyOn(session, "snapshot").mockImplementation((...args) => {
          const v = snapshot(...args),
            seat = required(v.seats[0]);
          if (name === "pose") delete seat.z;
          if (name === "map") seat.map = Number.NaN;
          if (name === "control") delete v.controlled;
          if (name === "dialogue key" && v.prompt?.kind === "dialogue") v.prompt.key++;
          if (name === "return map" && menu && !v.menu) seat.map++;
          if (v.menu) menu = true;
          return v;
        });
      },
    );
  check("a constant battle timestamp", /battle timestamp/, () =>
    spyOn(room, "step").mockImplementation((r, actions, _, ...args) => step(r, actions, 1, ...args)),
  );
}

export function mutationTests(observed: Observed) {
  const before = required(observed.after.at(-3))[0];
  for (const [i, mutation] of mutations.entries()) {
    test(`opening rejects ${mutation.name}`, () => {
      const scheduler = "scheduler" in mutation;
      const result = Bun.spawnSync(
        [
          process.execPath,
          "test",
          "--preload",
          join(import.meta.dir, "opening-mutants.ts"),
          join(import.meta.dir, scheduler ? "opening.test.ts" : "opening-route.test.ts"),
          "-t",
          scheduler ? "held script page" : "equal opening, watch",
        ],
        {
          env: { ...process.env, DQIX_OPENING_MUTATION: String(i), DQIX_LAST_PAIR: String(before) },
          timeout: 45000,
        },
      );
      expect(result.exitCode).toBe(1);
      expect(result.stderr.toString()).toContain(`error: ${mutation.caught}`);
    }, 60000);
  }
}
