import { expect } from "bun:test";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import type { Scene } from "@dqix/world/story";
import type { FifthReference } from "./chapter-four.ts";

export type FifthPhases = {
  spell: number;
  learned: number;
  phases: [frame: number, map: number, scene: Scene["type"], event: number, checkpoint: number][];
};

// One room commit can cover several original frames. In particular, the
// split writes all five records before returning the arrival dialogue.
// The next zone selects another record without rewriting any of them.
export function fifthJourney(
  entry: Hero,
  reference: FifthReference,
  { spell, learned, phases }: FifthPhases,
  checkParty: (saved: Hero) => void,
) {
  const expected = Hero.read(entry.seal());
  const spells = expected.party(entry.order.indexOf(0)).spells;
  expect(spells.has(spell)).toBeFalse();
  const [start, , , , initial] = required(phases[0]);
  const effects = reference.effects.filter(([frame]) => frame > start);
  let index = 0;
  let previous = "";
  const first = required(reference.checkpoints.find((c) => c.frame === initial));
  let point = first;

  function checkStory(h: Hero) {
    expect(Object.values(h.story)).toEqual(point.story);
    expect(h.storyIndex, "selected record").toBe(point.index);
    expect(h.storyRecords, `all five records at ${point.frame}`).toEqual(expected.storyRecords);
    expect(h.storyCounters).toEqual(entry.storyCounters);
    expect(h.flags.bytes).toEqual(expected.flags.bytes);
    for (const i of entry.order.keys())
      expect(h.party(i).spells.bytes).toEqual(expected.party(i).spells.bytes);
  }

  function check(h: Hero) {
    checkStory(h);
    expect(h.followerKind).toBe(0);
    for (const i of entry.order.keys()) expect(h.party(i).backRow).toBe(entry.party(i).backRow);
    expect(h.acceptedQuests.bytes).toEqual(entry.acceptedQuests.bytes);
    expect(h.questRecords).toEqual(entry.questRecords);
    expect(h.questState).toEqual(entry.questState);
    for (const id of entry.questRecords.keys()) expect(h.quest(id)).toEqual(entry.quest(id));
    checkParty(h);
  }

  return {
    observe(seat: Seat, controlled: boolean) {
      const current = Hero.read(seat.slot);
      const scene = required(seat.trip?.scene);
      const projection = [seat.map, scene.type, scene.type === "event" ? scene.id : 0];
      const key = projection.join();
      if (scene.type !== "field") expect(controlled).toBeFalse();
      if (key === previous) {
        checkStory(current);
        return false;
      }
      previous = key;
      const [frame, map, kind, event, checkpoint] = required(phases[index++]);
      expect(projection, `phase at ${frame}`).toEqual([map, kind, event]);
      expect(controlled).toBe(kind === "field");
      point = required(reference.checkpoints.find((c) => c.frame === checkpoint));
      expect(point.available).toEqual(first.available);
      while (effects.length && required(effects[0])[0] <= frame) {
        const [, , set, clear] = required(effects.shift());
        for (const id of set) expected.flags.set(id);
        for (const id of clear) expected.flags.set(id, false);
      }
      expected.storyRecords.fill(0);
      for (const [offset, byte] of point.record) expected.storyRecords[offset] = byte;
      for (const [offset, byte] of point.otherRecords) expected.storyRecords[28 + offset] = byte;
      spells.set(spell, frame >= learned);
      check(current);
      return true;
    },
    check(saved: Hero) {
      const [, map, scene] = required(phases[index - 1]);
      expect(scene).toBe("field");
      expect(saved.map).toBe(map);
      check(saved);
    },
    finish() {
      expect(index).toBe(phases.length);
      expect(effects).toHaveLength(0);
    },
  };
}
