import { expect } from "bun:test";
import type { Command } from "@dqix/wire/battle";
import type { previewRewards } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { giveItem, recordObtained, removeHeld } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import type { orders } from "../../src/next/fight.ts";
import type { World } from "../../src/next/load.ts";

export type Walk =
  | [number, number | "center" | "south"]
  | [1, "talk"]
  | { button: number; until: number; axis: "x" | "z"; stride: number };
export type ChapterInputs = {
  moves: (
    | Walk
    | "guard"
    | "exit"
    | "party"
    | "stay"
    | "close"
    | "herbs"
    | "cure"
    | "evac"
    | "pickup"
    | "check"
    | "save"
  )[];
  seed: number;
  hi: number;
  lo: number;
  mac: number;
  stamp: number;
  ticks: number;
  start: number;
  attack: number;
  evac: number;
};

type Pickup = { map: number; flag: number; gold: number; item: number | null; discovery: number | null };
export type ChapterReference = {
  transitions: [
    frame: number,
    map: number,
    event: number,
    chapter: number,
    step: number,
    subStep: number,
    progress: number,
  ][];
  checkpoints: {
    frame: number;
    story: number[];
    map: number;
    available: number[];
    record: [number, number][];
    set: number[];
    clear: number[];
  }[];
  otherRecords: [number, number][];
  bosses: {
    map: number;
    gold: number;
    baseXp: number;
    drops: { monster: number; item: number; slot: 0 | 1 | 2 }[];
    bestiary: [number, number][];
  }[];
  fixedPickups: Pickup[];
  movieRandomPickup: Pickup;
};

type Award = ReturnType<typeof previewRewards>["result"]["participants"][number];

export function partyCommand(
  panel: ReturnType<typeof orders>,
  member: number,
  enemy: number,
  boss: boolean,
  { spell, herb, attack }: { spell: number; herb: number; attack: number },
): Command {
  const members = panel.panels.members;
  const own = required(members.find((m) => m.id === member));
  const options = required(panel.prompt?.members.find((m) => m.id === member));
  const heal = options.spells.find((s) => s.id === spell && !s.disabled);
  const target = members
    .filter((m) => m.hp > 0 && m.hp < (boss ? Math.min(m.hpMax * 0.9, 31) : m.hpMax * 0.7))
    .sort((a, b) => a.hp - b.hp)[0];
  if (target) {
    if (heal && (member === 2 || own.hp < 23 || !members.some((m) => m.id === 2 && m.hp && m.mp >= 2)))
      return { kind: "spell", id: spell, member, target: target.id };
    const item = options.items.find((i) => i.id === herb && !i.disabled);
    if (!member && item && !heal)
      return { kind: "item", id: herb, slot: item.slot, member, target: target.id };
  }
  if (member === 1 && !boss && (own.hpMax < 29 || own.hp < 23)) return { kind: "defend", member };
  if ((boss || own.mp > 5) && options.spells.some((s) => s.id === attack && !s.disabled))
    return { kind: "spell", id: attack, member, target: enemy };
  return member === 2 ? { kind: "defend", member } : { kind: "attack", target: enemy, member };
}

// Start with the actual chapter two card. Track every transaction separately
// from the live slot, including consumption between fights and missed turns.
export function chapterLedger(world: World, entry: Hero, herb: number, ref: ChapterReference) {
  const expected = Hero.read(entry.seal());
  const waiting = Array.from({ length: entry.standbyCount }, (_, i) => entry.standby(i));
  expect(waiting).toHaveLength(3);
  const items = world.room.items;
  expected.replaceRoster(
    [],
    [
      { id: 0, member: entry.party(0), held: entry.held(0) },
      ...waiting.map((member, i) => ({ id: 3 - i, member, held: new Int16Array(8).fill(-1) })),
    ],
  );
  for (const m of waiting)
    for (const id of m.equipment) {
      const item = items.get(id);
      if (item?.gear) recordObtained(expected, item);
    }
  const bosses = [...ref.bosses];
  const pickups = ref.fixedPickups.filter((p) => p.map === 121);
  // The movie also visits a side room and opens a random chest. All
  // discoveries come from this party's equipment, pickups and actual drops.
  const skipped = new Set([
    ref.movieRandomPickup.flag,
    ...ref.fixedPickups.filter((p) => p.map !== 121).map((p) => p.flag),
  ]);
  // The movie creates recruits, uses another service in town and crosses
  // a day boundary. We call the waiting members and sleep before training.
  for (const flag of [1918, 3064, 0x1140]) skipped.add(flag);
  const checks = [171589, 206914, 216077, 254481, 255678, 260232, 264406];
  // The first row is the movie's starting pose inside the inn. The
  // chapter two card is already outside. Compare every subsequent change.
  const transitions = ref.transitions.slice(1);
  let story = entry.story;
  let victories = 0;
  function receive(id: number, count = 1, recipient: number | "bag" = "bag") {
    expect(giveItem(expected, required(items.get(id)), count, recipient)).toEqual([
      { kind: "received", item: id, count, recipient },
    ]);
  }
  return {
    observe(slot: Uint8Array, map: number) {
      const next = Hero.read(slot).story;
      if (Bun.deepEquals(story, next)) return;
      const [frame, place, , ...progress] = required(transitions.shift());
      expect([map, ...Object.values(next)], `story change at movie frame ${frame}`).toEqual([
        place,
        ...progress,
      ]);
      story = next;
    },
    pickup(map: number) {
      const pickup = required(pickups.shift());
      expect(map).toBe(pickup.map);
      expected.gold += pickup.gold;
      if (pickup.item !== null) receive(pickup.item);
    },
    spend(amount: number) {
      expected.gold -= amount;
    },
    consume() {
      const held = expected.held(0),
        index = held.indexOf(herb);
      expect(index, "remaining healing supplies").toBeGreaterThanOrEqual(0);
      removeHeld(held, index);
    },
    award(result: Award, map: number, baseXp: number) {
      if (ref.bosses.some((b) => b.map === map)) {
        const boss = required(bosses.shift());
        expect(map).toBe(boss.map);
        expect(baseXp).toBe(boss.baseXp);
        expect(result.payout.gold).toBe(boss.gold);
        expect(result.payout.items).toEqual(
          boss.drops.map(({ item, monster, slot }) => ({
            item,
            monster,
            slot,
            thief: null,
            recipient: "bag",
          })),
        );
      }
      victories++;
      expected.gold += result.payout.gold;
      for (const event of result.events) {
        if (event.kind === "experience") {
          const m = expected.party(expected.order.indexOf(event.member));
          m.xp[m.vocation] = required(m.xp[m.vocation]) + event.xp;
        }
        if (event.kind === "received") receive(event.item, event.count, event.recipient);
      }
    },
    finish() {
      expect(transitions).toHaveLength(0);
      expect(checks).toHaveLength(0);
      expect(bosses).toHaveLength(0);
      expect(pickups).toHaveLength(0);
      expect(victories).toBeGreaterThan(ref.bosses.length);
    },
    check(saved: Hero, map: number) {
      const frame = required(checks.shift());
      const c = required(ref.checkpoints.find((c) => c.frame === frame));
      expect(map).toBe(c.map);
      expect(Object.values(saved.story)).toEqual(c.story);
      expect(saved.storyIndex).toBe(0);
      const records = new Uint8Array(140);
      for (const [offset, value] of c.record) records[offset] = value;
      for (const [offset, value] of ref.otherRecords) records[28 + offset] = value;
      expect(saved.storyRecords).toEqual(records);
      expect(saved.storyCounters).toEqual(new Int16Array(6));
      for (const id of entry.questRecords.keys())
        expect(saved.quest(id), `quest ${id} at ${frame}`).toEqual({
          ...entry.quest(id),
          stage: c.available.includes(id) ? 1 : 0,
          cancelled: false,
        });
      expect(saved.acceptedQuests.bytes).toEqual(entry.acceptedQuests.bytes);
      expect(saved.questRecords).toEqual(entry.questRecords);
      expect(saved.questState).toEqual(entry.questState);

      // Cumulative changes are relative to the verified chapter two card.
      // This route visits the second town only after returning to the castle.
      const flags = Hero.read(expected.seal()).flags;
      for (const flag of c.set) {
        if (skipped.has(flag) || (flag >= 0xc77 && flag <= 0x110e)) continue;
        if (frame <= 216077 && [513, 2653, 2722].includes(flag)) continue;
        flags.set(flag);
      }
      for (const flag of c.clear) flags.set(flag, false);
      if (frame <= 206914) {
        flags.set(158);
        flags.set(4505);
      }
      expect(saved.flags.bytes, `flags at ${frame}`).toEqual(flags.bytes);
      for (const boss of ref.bosses) {
        const book = new DataView(saved.monsters.buffer, saved.monsters.byteOffset);
        for (const [index, count] of boss.bestiary)
          expect(book.getUint32(index * 4, true)).toBe(bosses.includes(boss) ? 0 : 0x800 | count);
      }
      expect(saved.order).toEqual(expected.order);
      expect(saved.standbyCount).toBe(0);
      expect(saved.gold, "awards, chests and overnight stays").toBe(expected.gold);
      expect(saved.bag).toEqual(expected.bag);
      expect(saved.equipmentBag).toEqual(expected.equipmentBag);
      expect(saved.importantBag).toEqual(expected.importantBag);
      for (const i of expected.order.keys()) {
        const a = saved.party(i),
          b = expected.party(i);
        expect(a.nameGlyphs).toEqual(b.nameGlyphs);
        expect(a.sex).toBe(b.sex);
        expect(a.npcKind).toBe(b.npcKind);
        expect(a.vocation).toBe(b.vocation);
        expect(a.equipment).toEqual(b.equipment);
        expect(saved.held(i)).toEqual(expected.held(i));
        expect(a.xp, "earned experience by member").toEqual(b.xp);
      }
    },
  };
}
