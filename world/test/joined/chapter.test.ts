import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { readProgram } from "@dqix/rom/program";
import { Rom, view } from "@dqix/rom/rom";
import { rules } from "../../src/battle/tables.ts";
import { readFacilities } from "../../src/facilities.ts";
import { triggers } from "../../src/story.ts";
import { probe } from "../battle/probe.ts";
import { type Chapter, playChapter } from "./chapter.ts";

const { DQIX_JOINED_TRIAL: staged, DQIX_STORY_TRIAL: story, DQIX_ROM: path } = process.env;
test.skipIf(!staged || !story || !path)("both chapter battles, level thresholds, return and arrival", () => {
  if (!staged || !story || !path) throw Error("Missing chapter inputs");
  const dir = join(staged, "../joined-chapter-2");
  const bytes = read(path);
  const rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = rules(
    rom,
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  const run: Chapter = JSON.parse(read(join(dir, "chapter.inputs.json"), "utf8"));
  const data = (name: string) => view(read(join(story, `${name}.bin`)));
  const actual = playChapter(
    rom,
    lib,
    p,
    {
      facilities: readFacilities(readProgram(rom)),
      rows: triggers(data("boss")),
      events: data("boss-list"),
      quests: data("orders"),
      controls: JSON.parse(read(join(story, "controls.json"), "utf8")),
      talk: () => {
        throw Error("Unexpected dialogue");
      },
    },
    run,
  );
  const expected: typeof actual = JSON.parse(read(join(dir, "chapter.observed.json"), "utf8"));
  for (const key of Object.keys(actual) as (keyof typeof actual)[])
    expect(Bun.deepEquals(actual[key], expected[key]), key).toBe(true);
});
