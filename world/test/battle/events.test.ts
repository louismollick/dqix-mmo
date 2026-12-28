import { expect, test } from "bun:test";
import { actions } from "../../src/battle/events.ts";

test("follow-up effects stop at the copied target count", () => {
  const mem = Buffer.alloc(0x8e98);
  mem.writeUInt32LE(1, 0x8e24);
  const a = 0x821c,
    target = 0xec0;
  mem[a + 9] = 1;
  mem.writeUInt32LE(target, a + 20);
  mem.writeUInt16LE(192, target + 14);
  mem.writeUInt32LE(target + 36, target + 32);
  mem.writeUInt16LE(193, target + 36 + 14);
  expect(actions(mem, 0)[0]?.targets.map((t) => t.id)).toEqual([192]);
  mem[a + 9] = 3;
  expect(() => actions(mem, 0)).toThrow("Incomplete battle action");
});
