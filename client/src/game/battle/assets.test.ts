import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { BattleAssets } from "./assets.ts";

const { DQIX_ROM = "" } = process.env;
test.skipIf(!DQIX_ROM)("a monster's normal attack cannot borrow the next skill's camera", () => {
  const bytes = readFileSync(DQIX_ROM);
  const assets = new BattleAssets(new Rom((at, n) => bytes.subarray(at, at + n)));
  const swing = { op: 3, args: [7, "swing"] };
  const camera = { op: 12, args: [9] };
  const kit = {
    ...assets.coffin(),
    actions: [
      { op: 16, args: [] },
      swing,
      { op: 17, args: [] },
      { op: 1, args: [42] },
      camera,
      { op: 2, args: [] },
    ],
  };
  expect(assets.action(kit, 1)).toEqual([swing]);
  expect(assets.action(kit, 42)).toEqual([camera]);
});
