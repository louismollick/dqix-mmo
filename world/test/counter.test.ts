import { test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { readRecipes } from "../src/alchemy.ts";
import { readItems } from "../src/items.ts";
import { required } from "../src/records.ts";
import { readHeroRules } from "../src/stats.ts";
import { readAbbey } from "../src/vocations.ts";
import { checkAbbey } from "./abbey.ts";
import type { CounterInput, CounterObservation } from "./counter.ts";
import { counterStory, program } from "./kit/reference.ts";
import { checkPot } from "./pot.ts";
import { checkPrayer } from "./prayer.ts";

const root = process.env.DQIX_GROTTO;
if (!root || !process.env.DQIX_ROM || !process.env.DQIX_STORY_TRIAL)
  test.skip("recorded counter trips", () => {});
else {
  const dir = join(root, "../joined-counters-2");
  const inputs: Record<string, CounterInput | Parameters<typeof checkPot>[3]> = JSON.parse(
    read(join(dir, "inputs.json"), "utf8"),
  );
  const observed: Record<string, CounterObservation> = JSON.parse(read(join(dir, "observed.json"), "utf8"));
  if (Object.keys(inputs).length !== 21 || Object.keys(observed).length !== 21)
    throw Error("Incomplete counter recordings");
  const p = program(),
    rules = readHeroRules(p.rom),
    abbey = readAbbey(p.rom, p.modules),
    story = counterStory(p, "X02Q0");
  const potStory = counterStory(p, "R01Q0"),
    items = readItems(p.rom, p.modules),
    recipes = readRecipes(p.rom);
  for (const [id, input] of Object.entries(inputs)) {
    const expected = required(observed[id]);
    if (id.startsWith("17-"))
      test(`abbey ${input.choice}`, () => checkAbbey(story, rules, abbey, input, expected));
    else if ("random" in input)
      test(`pot ${input.choice}`, () => checkPot(potStory, items, recipes, input, expected));
    else if (id.startsWith("3-"))
      test(`church ${input.choice}`, () => checkPrayer(story, rules, input, expected));
    else throw Error("Unknown counter");
  }
}
