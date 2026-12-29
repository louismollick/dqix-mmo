import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { selectDefeats } from "../../src/battle/quest-filters.ts";
import { credit, type QuestBattle } from "../../src/battle/quests.ts";
import { required } from "../../src/battle/types.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { restore } from "../restore.ts";

type Check = { n: number; args: number[]; slot: number; before: string };
type Probe = { round: QuestBattle; checks: Check[] };
type Result = { matches: number[]; after: string; value: number };

// Staged defeat records and nonzero counters. The reference calls the
// original selection functions, then the indexed counter writer and reader.
function replay(hero: Hero, { round, checks }: Probe) {
  const prior = selectDefeats(round, [], 12, [0, 2, 1]);
  return checks.map(({ n, args, slot, before }) => {
    hero.questState.set(Buffer.from(before, "hex"));
    const matches = selectDefeats(round, prior, n, args).map((k) => k.monster);
    let value = -1;
    credit(hero, round, (id, call) => {
      call(12, [0, 2, 1]);
      call(n, args);
      call(16, [id, slot]);
      value = required(call(17, [id, slot]) ?? undefined);
    });
    return { matches, after: Buffer.from(hero.questState).toString("hex"), value };
  });
}
const { DQIX_JOINED_TRIAL: joined, DQIX_STORY_TRIAL: story } = process.env;
if (!joined || !story) test.skip("battle quest filter recordings", () => {});
else {
  const dir = join(joined, "../quest-filters-1");
  const inputs: Probe[] = JSON.parse(readFileSync(join(dir, "inputs.json"), "utf8"));
  const observed: Result[][] = JSON.parse(readFileSync(join(dir, "observed.json"), "utf8"));
  test("defeat order and three quest counters match the original through reload", () => {
    const hero = Hero.read(readFileSync(join(story, "nonlethal-input.sav")).subarray(slotSize));
    expect(inputs.length).toBeGreaterThan(0);
    expect(observed.length).toBe(inputs.length);
    for (const [i, input] of inputs.entries()) {
      const expected = required(observed[i]);
      const results = replay(hero, input);
      expect(results.length).toBe(expected.length);
      for (const [j, result] of results.entries()) expect(result).toEqual(required(expected[j]));
      expect(replay(Hero.read(hero.seal()), restore(input))).toEqual(results);
    }
  });
}
