import { expect } from "bun:test";
import type { Hero } from "@dqix/world/hero";
import { addStack } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import { refreshStats } from "@dqix/world/stats";
import type { World } from "../../src/next/load.ts";

export type AbbeyChanges = {
  movieVocations: [frame: number, member: number, from: number, to: number][];
  movieVitals: [frame: number, member: number, hp: number, mp: number][];
  movieQuests: [frame: number, writes: [number, number][]][];
};

export function abbeyChanges(world: World, expected: Hero, ref: AbbeyChanges) {
  const jobs = ref.movieVocations.slice();
  const vitals = ref.movieVitals.slice();
  const quests = ref.movieQuests.slice();
  const counters = (h: Hero) => {
    const view = new DataView(h.records.buffer, h.records.byteOffset);
    return [view.getUint32(0x64, true) >>> 22, view.getUint32(0xc0, true) & 1023];
  };
  const counts = counters(expected);
  return {
    // Match the destination by member ID. These recruits arrive in different
    // jobs from the movie and must remember and return their own outfits.
    change(member: number, job: number) {
      const [, id, , to] = required(jobs.shift());
      expect([member, job]).toEqual([id, to]);
      const m = expected.party(expected.order.indexOf(id));
      expect(m.vocation).not.toBe(job);
      expect([m.levels[job], m.xp[job]]).toEqual([1, 0]);
      const start = (m.vocation - 1) * world.abbey.slots.length;
      for (const [i, slot] of world.abbey.slots.entries()) {
        const piece = required(m.equipment[slot]);
        m.vocationEquipment[start + i] = piece;
        if (piece > 0) expect(addStack(expected, required(world.room.items.get(piece)), 1)).toBe(1);
        m.equipment[slot] = -1;
      }
      // The alternate helmet graphic also clears.
      new DataView(m.appearance.buffer, m.appearance.byteOffset).setInt16(22, -1, true);
      m.vocation = job;
      m.takenVocations.set(job);
      if (id === 0) for (const i of counts.keys()) counts[i] = required(counts[i]) + 1;
    },
    refill(member: number) {
      const [, id, hp, mp] = required(vitals.shift());
      expect(member).toBe(id);
      const m = expected.party(expected.order.indexOf(id));
      refreshStats(m, world.battle.hero);
      expect([m.stat("maxHp"), m.stat("maxMp")]).toEqual([hp, mp]);
      m.setStat("hp", hp);
      m.setStat("mp", mp);
      return mp;
    },
    check(h: Hero) {
      expect(counters(h)).toEqual(counts);
    },
    // The movie packs stages, accepted bits, live slots, then dates.
    // The offer writes only its date, using this account's request clock.
    accept(id: number, tick: number) {
      const [, writes] = required(quests[0]);
      const at = 288 + 4 * id;
      expect(writes.map(([offset]) => offset)).toEqual([at, at + 1, at + 2, at + 3]);
      expect(expected.questStage(id)).toBe(1);
      expect(expected.questRecords[id]).toBe(0);
      const d = new Date(tick);
      expected.questRecords[id] =
        (d.getUTCFullYear() - 2000) |
        ((d.getUTCMonth() + 1) << 7) |
        (d.getUTCDate() << 11) |
        (d.getUTCHours() << 16) |
        (d.getUTCMinutes() << 21);
    },
    advance(frame: number, stages: Uint8Array) {
      if (quests[0]?.[0] !== frame) return;
      const [, writes] = required(quests.shift());
      for (const [offset, value] of writes) {
        if (offset < 102) stages[offset] = value;
        else if (offset < 128) expected.acceptedQuests.bytes[offset - 102] = value;
        else if (offset < 288) expected.questState[offset - 128] = value;
        else expect(expected.questRecords[Math.floor((offset - 288) / 4)]).toBeGreaterThan(0);
      }
    },
    finish() {
      for (const pending of [jobs, vitals, quests]) expect(pending).toHaveLength(0);
    },
  };
}
