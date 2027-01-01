import { expect } from "bun:test";
import { period } from "@dqix/world/clock";
import { lootFlag } from "@dqix/world/field/loot";
import type { Hero } from "@dqix/world/hero";
import { giveItem, itemCount, removeStack } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { refreshStats } from "@dqix/world/stats";
import type { World } from "../../src/next/load.ts";
import type { ReturnBoundary } from "./sea.ts";

type Trip = NonNullable<Seat["trip"]>;

export function returnLedger(world: World, expected: Hero, route: ReturnBoundary) {
  const stock = route.stock.slice();
  const item = (id: number) => required(world.room.items.get(id));
  function credit(id: number) {
    expect(giveItem(expected, item(id), 1)).toEqual([
      { kind: "received", item: id, count: 1, recipient: "bag" },
    ]);
  }
  function debit(id: number) {
    expect(required(stock.shift()).slice(1)).toEqual([id, -1]);
    expect(removeStack(expected, item(id), 1)).toBe(1);
  }
  expect(expected.quest(122)).toEqual({ stage: 0, cancelled: false, unlocked: true });
  expect(expected.flags.has(1943)).toBeTrue();
  expect(itemCount(expected, item(22164))).toBe(0);
  expect(itemCount(expected, item(22169))).toBe(3);
  const hits = [0, 0, 0, 0];
  const elapsed: number[] = [];
  let time = period(expected, world.places.cycle);
  let picked = 0,
    mask = 0;
  let blue: number | undefined;
  return {
    get gathering() {
      return picked > 0;
    },
    gather(h: Hero) {
      const [at, id, n] = required(stock.shift());
      expect([id, n]).toEqual([22073, 1]);
      expect(at).toBeGreaterThanOrEqual(route.firstPickup);
      expect(at).toBeLessThanOrEqual(route.lastPickup);
      expect(itemCount(expected, item(id))).toBe(picked);
      picked++;
      mask = (required(h.spots[56]) >>> 17) & 255;
      expect(mask).toBeGreaterThan(0);
      credit(id);
    },
    chest(flag: number, movie: number) {
      expect(required(stock.shift()).slice(1)).toEqual([movie, 1]);
      // The movie lists both lids together. Only the red one has fixed
      // contents. Use the blue roll stored on entry, before opening it.
      credit(flag === 2156 ? required(blue) : movie);
    },
    story(at: number, id: number, delta: number) {
      expect(itemCount(expected, item(id))).toBe(Number(delta < 0));
      if (delta > 0) {
        expect(stock.shift()).toEqual([at, id, 1]);
        credit(id);
      } else debit(id);
      expect(itemCount(expected, item(id))).toBe(Number(delta > 0));
    },
    agility(id: number) {
      debit(id);
      const m = expected.party(expected.order.indexOf(0));
      const bonuses = new DataView(m.seedBonuses.buffer, m.seedBonuses.byteOffset + 12 * m.vocation);
      bonuses.setUint32(0, bonuses.getUint32(0, true) + (2 << 10), true);
      refreshStats(m, world.battle.hero);
    },
    escape: debit,
    observe(h: Hero, trip: Trip, map: number) {
      expect(h.ship.atSea).toBeFalse();
      expect(h.seaSteps).toBe(expected.seaSteps);
      if (mask) {
        const after = (required(h.spots[56]) >>> 17) & 255;
        const removed = mask ^ after;
        expect(after & mask).toBe(after);
        expect(removed).toBeGreaterThan(0);
        expect(removed & (removed - 1)).toBe(0);
        mask = 0;
      }
      if (map === 8201 && blue === undefined) {
        const { loot } = required(trip.loot.find((c) => c.kind === "blue" && lootFlag(c) === 2156));
        expect(loot.type).toBe(2);
        blue = loot.value;
      }
      const now = period(h, world.places.cycle);
      if (time !== now && (now === "morning" || now === "night")) expected.flags.set(0x1140);
      time = now;
      // The marsh charges each member separately. A counter reset on
      // the damaging surface costs one HP, independent of formation.
      const counters = required(trip.steps.hazards[1]).counters;
      for (const [i, id] of expected.order.entries()) {
        const next = required(counters[id]).elapsed;
        if (next === 0 && (elapsed[id] ?? 0) >= 20) {
          expect(map).toBe(20022);
          const pose = i ? required(trip.companions[i - 1]).pose : trip.leader;
          expect(((pose.surface?.[0] ?? 0) >>> 16) & 31).toBe(1);
          const m = expected.party(i);
          expect(m.stat("hp")).toBeGreaterThan(1);
          m.setStat("hp", m.stat("hp") - 1);
          hits[i] = required(hits[i]) + 1;
        }
        elapsed[id] = next;
      }
    },
    finish() {
      expect(stock).toHaveLength(0);
      expect(picked).toBe(3);
      expect(hits).toEqual([5, 5, 5, 5]);
      expect(itemCount(expected, item(22164))).toBe(0);
      expect(itemCount(expected, item(22169))).toBe(3);
    },
  };
}
