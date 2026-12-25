import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { rollGrotto, treasureTables } from "@dqix/rom/treasure";
import { treasureLine } from "./treasure.ts";

const { DQIX_ROM = "" } = process.env;
test.skipIf(!DQIX_ROM)("chat renders all three achievements using the local ROM", () => {
  const bytes = readFileSync(DQIX_ROM);
  const tables = treasureTables(new Rom((at, n) => bytes.subarray(at, at + n)));
  const notice = { type: "treasure", name: "Ann" } as const;
  const regular = { kind: "regular", quality: 248 } as const;
  const both = { ...notice, achievement: "both", map: { ...regular, seed: 165 } } as const;
  expect(treasureLine(tables, both)).toBe(
    `Ann discovered and cleared ${rollGrotto(tables, 165, 248).name} Lv 99, a Legendary map!`,
  );
  expect(treasureLine(tables, { ...notice, achievement: "discovery", map: { ...regular, seed: 141 } })).toBe(
    `Ann discovered ${rollGrotto(tables, 141, 248).name} Lv 88, a Rare map!`,
  );
  const map = { kind: "legacy", boss: 13, level: 99 } as const;
  expect(treasureLine(tables, { ...notice, achievement: "clear", map })).toBe(
    `Ann is the first to clear ${tables.legacy[12]} Lv 99, a Legendary map!`,
  );
});
