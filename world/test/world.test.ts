import { expect, test } from "bun:test";
import { Hero, slotSize } from "../src/hero.ts";
import { buy, type Merchant } from "../src/shop.ts";
import { account, compare } from "./kit/compare.ts";

// Synthetic slot, including unused bytes and adjacent packed fields.
function slot() {
  const bytes = new Uint8Array(slotSize);
  bytes[20] = bytes[21] = 1;
  bytes[7572] = 1;
  bytes[7577] = 1;
  bytes[0x300c] = 0xcc;
  bytes[slotSize - 1] = 17;
  const view = new DataView(bytes.buffer);
  for (const [at, start, end] of [
    [16, 20, 36],
    [36, 40, 132],
    [132, 136, 28644],
  ] as const)
    view.setUint32(at, Bun.hash.crc32(bytes.subarray(start, end)), true);
  return bytes;
}

test("a sealed slot owns its bytes and preserves neighboring packed values", () => {
  const input = slot(),
    h = Hero.read(input);
  h.standby(0).setStat("hp", 200);
  h.party(0).setStat("mp", 900);
  h.party(0).setStat("hp", 700);
  h.party(0).equipment[9] = 51;
  h.setQuestStage(1, 2);
  h.setQuestStage(0, 3);
  h.setQuest(2, { stage: 1, cancelled: true, unlocked: false });
  h.storyIndex = 2;
  h.story = { chapter: 4, step: 7, subStep: 1, progress: 10 };
  h.chapterFlags.set(31);
  h.stepFlags.set(5);
  h.flags.set(22);
  h.flags.set(23);
  h.flags.set(22, false);
  h.setPosition({ x: -34, y: 67, z: -23, facing: -50 });
  h.playTime = 250001;
  const out = h.seal(),
    copy = Hero.read(out);
  expect(copy.standby(0).stat("hp")).toBe(200);
  expect(copy.party(0).stat("hp")).toBe(700);
  expect(copy.party(0).stat("mp")).toBe(900);
  expect(copy.party(0).equipment[9]).toBe(51);
  expect(copy.position).toEqual({ x: -34, y: 67, z: -23, facing: -50 });
  expect(copy.playTime).toBe(250001);
  expect(copy.quest(2)).toEqual({ stage: 1, cancelled: true, unlocked: false });
  expect(copy.story).toEqual(h.story);
  expect(copy.storyRecords.slice(56, 59)).toEqual(Uint8Array.of(4, 7, 1));
  expect(copy.chapterFlags.has(31)).toBeTrue();
  expect(copy.stepFlags.has(5)).toBeTrue();
  copy.storyIndex = 0;
  expect(copy.chapterFlags.has(31)).toBeFalse();
  expect(copy.stepFlags.has(5)).toBeFalse();
  expect(() => copy.setRoster(0, Uint8Array.of(1, 1))).toThrow();
  copy.order[0] = 4;
  expect(() => copy.seal()).toThrow();
  expect(out[0x300c]).toBe(0xef);
  expect(out[slotSize - 1]).toBe(17);
  expect(copy.flags.has(22)).toBeFalse();
  expect(copy.flags.has(23)).toBeTrue();
  expect(input).toEqual(slot());
  for (const offset of [20, 41, 300]) {
    const damaged = out.slice();
    damaged[offset] = 99;
    expect(() => Hero.read(damaged)).toThrow("seal");
  }
  expect(() => h.party(1)).toThrow();
  expect(() => h.held(-1)).toThrow();
  expect(() => h.setQuestStage(204, 0)).toThrow();
});

test("ordinary stock, funds and recipient checks are atomic, overflow fills free hands", () => {
  const h = Hero.read(slot());
  const item = { id: 10, category: 8, obtained: 5, flags: 0, model: 0, sale: 1, price: 3 };
  const shop: Merchant = {
    id: 1,
    script: 0,
    kind: 0,
    percent: 100,
    items: new Map([[10, item]]),
    stock: new Map([[10, { price: 3, item, obtained: item.obtained }]]),
  };
  const action = { item: 10, count: 1, recipient: "bag" } as const;
  h.bag.ids.fill(-1);
  h.held(0).fill(-1);
  h.gold = 12;
  const start = h.seal();
  for (const [change, reason] of [
    [{ item: 11 }, "choice"],
    [{ count: 0 }, "choice"],
    [{ recipient: 2 }, "member"],
    [{ count: 5 }, "gold"],
    [{ count: 108 }, "full"],
  ] as const) {
    expect(buy(h, shop, { ...action, ...change })).toEqual([{ kind: "refused", reason }]);
    expect(h.seal()).toEqual(start);
  }
  h.bag.ids[0] = 10;
  h.bag.counts[0] = 98;
  expect(buy(h, shop, { ...action, count: 3 })).toEqual([
    { kind: "paid", gold: 3 },
    { kind: "received", item: 10, count: 1, recipient: "bag" },
    { kind: "received", item: 10, count: 2, recipient: 0 },
  ]);
  expect(h.bag.counts[0]).toBe(99);
  expect(h.held(0)[1]).toBe(10);
  expect(h.itemCount).toBe(1);
  buy(h, shop, action);
  expect(h.gold).toBe(0);
  expect(h.itemCount).toBe(1);
  expect(h.held(0)[2]).toBe(10);

  h.setRoster(1, Uint8Array.of(0, 1));
  h.party(1).npcKind = 1;
  h.held(1)[0] = 10;
  h.gold = 30;
  expect(buy(h, shop, { ...action, count: 5 })).toEqual([{ kind: "refused", reason: "full" }]);
  expect(buy(h, shop, { ...action, recipient: 1 })).toEqual([{ kind: "refused", reason: "member" }]);
  h.itemCount = 500;
  h.flags.set(0xc76 + 5, false);
  expect(buy(h, shop, { ...action, count: 4 })[0]).toEqual({ kind: "paid", gold: 18 });
  expect(h.itemCount).toBe(500);
  expect(h.flags.has(0xc76 + 5)).toBeTrue();
});

test("memory comparison catches missing and extra changes, and rejects stale exceptions", () => {
  const access = { caller: "test", context: undefined };
  const trace = { before: Uint8Array.of(1, 2, 3), writes: new Map([[1, access]]) };
  const after = Uint8Array.of(1, 9, 3);
  const rules = [{ reason: "synthetic scratch", matches: () => true }];
  expect(() => compare(trace, after, () => {}, [])).toThrow("unexplained");
  expect(() =>
    compare(
      trace,
      after,
      (m) => {
        m[1] = 9;
      },
      rules,
    ),
  ).toThrow("unused");
  expect(() =>
    compare(
      trace,
      after,
      (m) => {
        m[1] = 8;
      },
      rules,
    ),
  ).toThrow("mismatch");
  expect(() =>
    compare(
      trace,
      after,
      (m) => {
        m[0] = 8;
      },
      rules,
    ),
  ).toThrow("mismatch");
  expect(compare(trace, after, () => {}, rules).changed).toBe(1);
  expect(() => account(trace.writes, () => true, rules)).toThrow("unused");
  expect(() => account(trace.writes, () => false, [])).toThrow("unexplained");
});
