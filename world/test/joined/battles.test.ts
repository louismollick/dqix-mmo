import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { Rom } from "@dqix/rom/rom";
import { rules } from "../../src/battle/tables.ts";
import { probe } from "../battle/probe.ts";
import { battlePlayer, type Run } from "./battles.ts";

const { DQIX_JOINED_TRIAL: staged, DQIX_ROM: path } = process.env;
if (!staged || !path) test.skip("joined battles", () => {});
else {
  const dir = join(staged, "../joined-battles-3");
  const bytes = read(path);
  const rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = rules(
    rom,
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  const runs: Run[] = JSON.parse(read(join(dir, "battles.inputs.json"), "utf8"));
  const play = battlePlayer(rom, lib, p);
  const observed: ReturnType<typeof play>[] = JSON.parse(read(join(dir, "battles.observed.json"), "utf8"));
  if (runs.length !== 5 || observed.length !== runs.length) throw Error("Missing joined battle");
  for (const [i, run] of runs.entries())
    test(`${run.name} from approach to settlement, return and reload`, () => {
      const actual = play(run),
        expected = observed[i];
      if (!expected) throw Error("No observation");
      for (const key of Object.keys(actual) as (keyof typeof actual)[])
        expect(Bun.deepEquals(actual[key], expected[key]), key).toBe(true);
    });
}
