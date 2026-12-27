import { expect, test } from "bun:test";
import { stickButtons } from "@dqix/wire/messages";
import { Controls, parseMessage } from "./input.ts";

test("a stick uses the numbered button queue and coalesces turns without swallowing a tap", () => {
  const controls = new Controls();
  const send = (number: number, angle: number) => {
    const input = parseMessage(
      JSON.stringify({ type: "input", number, buttons: stickButtons(angle), angle }),
    );
    if (input?.type !== "input") throw Error("missing direction");
    return controls.queue(input);
  };
  expect(send(1, 0)).toBeTrue();
  expect(send(2, 1)).toBeTrue();
  expect(send(1, 0)).toBeFalse();
  expect(controls.queue({ type: "input", number: 3, buttons: 0 })).toBeTrue();
  expect(controls.advance().angle).toBe(1);
  expect(controls.number).toBe(2);
  expect(controls.advance().angle).toBe(1);
  expect(controls.advance().angle).toBeUndefined();
  expect(controls.number).toBe(3);
  expect(send(4, 127)).toBeTrue();
  controls.release();
  expect(controls.advance().angle).toBeUndefined();
});

test("reject malformed or contradictory stick samples and keep button-only messages intact", () => {
  const input = { type: "input", number: 1, buttons: 128 } as const;
  const parse = (extra: object) => parseMessage(JSON.stringify({ ...input, ...extra }));
  expect(parse({})).toEqual(input);
  for (const angle of [-1, 128, null, false, "0", 0.1, 32]) expect(parse({ angle })).toBeUndefined();
  expect(parse({ angle: 0, touch: { x: 1, y: 1 } })).toBeUndefined();
  expect(parse({ angle: 0, buttons: 0 })).toBeUndefined();
});
