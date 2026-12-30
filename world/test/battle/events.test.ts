import { expect, test } from "bun:test";
import { actions } from "../../src/battle/events.ts";
import { required } from "../../src/battle/types.ts";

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

test("action, actor and target keep their own ordered lists, including extra and counter effects", () => {
  const mem = Buffer.alloc(0x8e98);
  const a = 0x821c,
    actor = 0x20,
    target = 0xec0;
  mem.writeUInt32LE(1, 0x8e24);
  mem.writeUInt16LE(17, a);
  mem.writeInt16LE(-1, a + 6);
  mem[a + 8] = mem[a + 9] = 1;
  mem[a + 11] = 9;
  mem.writeUInt32LE(actor, a + 16);
  mem.writeUInt32LE(target, a + 20);
  mem.writeUInt16LE(3, actor + 32);
  mem.writeInt16LE(-2, actor + 28);
  mem.writeUInt16LE(194, target + 14);
  const effects = [actor + 16, actor + 20, target, target + 4, target + 8].map((at, i) => {
    const r = 0x21e0 + 36 * i;
    mem.writeUInt32LE(r, at);
    mem.writeUInt32LE(31 + i, r + 4);
    mem.writeUInt32LE(127 + i, r + 28);
    mem.writeUInt16LE(11, r + 16);
    mem.writeUInt16LE(21, r + 18);
    mem.writeUInt16LE(22, r + 20);
    return [
      {
        effect: 31 + i,
        flags: 0,
        hp: 0,
        mp: 11,
        maxHp: 21,
        maxMp: 22,
        status: 0,
        state: 127 + i,
        amount: 0,
        messages: [],
      },
    ];
  });
  const a0 = actions(mem, 0)[0];
  expect(a0).toMatchObject({ action: 17, item: -1, flags: 9 });
  expect(a0?.actors).toEqual([
    { id: 3, mp: 0, drained: -2, results: required(effects[0]), extra: required(effects[1]) },
  ]);
  expect(a0?.targets).toEqual([
    {
      id: 194,
      recipient: 194,
      results: required(effects[2]),
      extra: required(effects[3]),
      counter: required(effects[4]),
    },
  ]);
});

test("cover and a second redirect keep the original target and the final recipient", () => {
  const mem = Buffer.alloc(0x8e98);
  const a = 0x821c,
    target = 0xec0;
  mem.writeUInt32LE(1, 0x8e24);
  mem[a + 9] = 1;
  mem.writeUInt32LE(target, a + 20);
  mem.writeUInt16LE(1, target + 14);
  mem.writeUInt16LE(2, target + 16);
  mem.writeUInt16LE(193, target + 18);
  for (const [count, recipient] of [
    [0, 1],
    [1, 1],
    [2, 2],
    [3, 193],
    [4, 193],
  ] as const) {
    mem[target + 23] = count;
    expect(actions(mem, 0)[0]?.targets[0]).toMatchObject({ id: 1, recipient });
  }
});
