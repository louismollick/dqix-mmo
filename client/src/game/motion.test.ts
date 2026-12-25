import { expect, test } from "bun:test";
import { motion } from "./motion.ts";

for (const hz of [60, 120, 144, 240])
  test(`a ${hz} Hz pen tracks the game tick and sends edges immediately`, () => {
    const sent: number[] = [];
    const m = motion((buttons, point) => sent.push(point ? point.x + buttons * 10000 : -1));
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
