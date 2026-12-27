import { expect, test } from "bun:test";
import { motion } from "./motion.ts";

for (const hz of [60, 120, 144, 240])
  test(`a ${hz} Hz pen tracks the game tick and sends edges immediately`, () => {
    const sent: number[] = [];
    const m = motion(
      (buttons, point) => sent.push(point ? point.x + buttons * 10000 : -1),
      () => {
        throw Error("Unexpected heartbeat");
      },
    );
    for (let i = 0; i < 10 * hz; i++) {
      m.input(0, { x: i, y: 0 }, (i * 1000) / hz);
      m.flush((i * 1000) / hz);
    }
    m.flush(10020);
    expect(sent.length).toBeGreaterThanOrEqual(597);
    expect(sent.length).toBeLessThanOrEqual(601);
    expect(sent[0]).toBe(0);
    expect(sent.at(-1)).toBe(10 * hz - 1);
    m.input(1, { x: 2, y: 0 }, 10021);
    m.input(0, undefined, 10022);
    m.input(0, { x: 3, y: 0 }, 10023);
    expect(sent.slice(-3)).toEqual([10002, -1, 3]);
  });

test("renew a stationary stick or pen without repeating a press, stop on release", () => {
  const events: (number | string)[] = [];
  const m = motion(
    (buttons) => events.push(buttons),
    () => events.push("heartbeat"),
  );
  m.input(16, undefined, 0);
  for (let t = 0; t <= 420; t += 10) m.flush(t);
  m.input(0, undefined, 425);
  m.flush(800);
  m.input(0, { x: 1, y: 1 }, 900);
  m.flush(1120);
  expect(events).toEqual([16, "heartbeat", "heartbeat", 0, 0, "heartbeat"]);
});
