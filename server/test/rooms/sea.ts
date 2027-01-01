import { expect } from "bun:test";
import type { Battle } from "@dqix/world/battle/battle";
import type { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { World } from "../../src/next/load.ts";
import type { AbbeyChanges, HuntWin } from "./abbey.ts";
import type { WalkingRoute } from "./chapter-six.ts";

type Boundary = {
  entryControl: number;
  returnTen: number;
  waterStart: number;
  waterEnd: number;
  quest49: number;
  progress70: number;
  clear2788: number;
};
export type SeaBoundary = Boundary & {
  water: number;
  quest: AbbeyChanges["movieQuests"][number];
  positions: [Point, Point, Point];
};
type Point = Pick<NonNullable<Hero["position"]>, "x" | "y" | "z">;
type Movie = Pick<
  WalkingRoute["reference"],
  | "checkpoints"
  | "effects"
  | "transitions"
  | "movieColdRecordChanges"
  | "movieEquipment"
  | "movieHeld"
  | "movieTrades"
  | "storyItems"
> & {
  bosses: { start: number }[];
  fixedPickups: { frame: number }[];
  moviePayments: [number, number, number][];
  movieStock: [number, number, number][];
  boundary: Boundary;
  movieScenes: [number, number, number, number][];
  movieQuests: AbbeyChanges["movieQuests"];
  movieFieldBattles: HuntWin[];
};

// The two introductions batch the approach, arrival and selection. The
// transfer in the last event keeps the scene open across both maps.
export function throughPort(
  ref: Movie,
  phases: WalkingRoute["phases"],
  positions: SeaBoundary["positions"],
): WalkingRoute["reference"] {
  const { clear2788: end, quest49, waterStart, waterEnd } = ref.boundary;
  const included = ([at]: [number, ...unknown[]]) => at <= end;
  expect(phases[0]?.[4]).toBe(ref.boundary.entryControl);
  expect(phases.at(-1)?.[4]).toBe(end);
  expect(ref.bosses.some((b) => b.start <= end)).toBeFalse();
  expect(ref.fixedPickups.some((p) => p.frame <= end)).toBeFalse();
  const scenes = ref.movieScenes.filter(included);
  const transfers = (maps: number[]) => maps.filter((map, i) => map !== maps[i - 1]);
  expect(transfers(phases.map(([map]) => map))).toEqual(transfers(scenes.map(([, map]) => map)));
  expect(phases.filter(([, kind]) => kind === "event").map(([map, , id]) => [map, id])).toEqual(
    scenes.filter(([, , id]) => id).map(([, map, id]) => [map, id]),
  );
  const fights = ref.movieFieldBattles.filter((f) => f.start <= end);
  expect(fights).toHaveLength(1);
  const { start, end: exit, map: water } = required(fights[0]);
  expect([start, exit]).toEqual([waterStart, waterEnd]);
  const quests = ref.movieQuests.filter(included);
  expect(quests).toHaveLength(1);
  const quest = required(quests[0]);
  expect(quest[0]).toBe(quest49);
  const effects = ref.effects.filter(included),
    transitions = ref.transitions.filter(included);
  expect(effects).toHaveLength(14);
  expect(transitions).toHaveLength(5);
  for (const rows of [
    ref.movieColdRecordChanges,
    ref.movieEquipment,
    ref.movieHeld,
    ref.movieTrades,
    ref.moviePayments,
    ref.movieStock,
    ref.storyItems,
  ])
    expect(rows.filter(included)).toHaveLength(0);
  return {
    boundary: { ...ref.boundary, water, quest, positions },
    checkpoints: ref.checkpoints.filter((c) => c.frame <= end),
    transitions,
    effects,
    movieFieldBattles: fights,
    movieColdRecordChanges: [],
    movieEquipment: [],
    movieHeld: [],
    movieTrades: [],
    storyItems: [],
    fixedPickups: [],
    bosses: [],
  };
}

// An ordinary encounter rolls its own formation. Price the defeated
// monsters from their battle rows, independently of the payout screen.
export function seaAward(world: World, expected: Hero, b: Battle) {
  const { round, encounter } = b;
  let gold = 0,
    xp = 0;
  const { kills } = round;
  expect(kills.every((k) => k.attacker < 4)).toBeTrue();
  expect(kills.length).toBeGreaterThan(0);
  const table = world.battle.battle;
  for (const { monster } of kills) {
    const override = encounter.overrides?.findLast((v) => v.monster === monster);
    let at = 4;
    while (at < table.length && (table.readUInt16LE(at) & 32767) !== monster) at += 132;
    expect(at).toBeLessThan(table.length);
    gold += override?.gold ?? table.readUInt16LE(at + 12);
    xp += override?.xp ?? table.readUInt32LE(at + 8);
  }
  expect([round.gold, round.experience]).toEqual([gold, xp]);
  expect(round.defeated.flatMap((d) => Array<number>(d.count).fill(d.monster)).sort()).toEqual(
    round.kills.map((k) => k.monster).sort(),
  );
  // Career battles, victories and kills, followed by their chapter totals.
  const data = Buffer.from(expected.records.buffer, expected.records.byteOffset + 60);
  for (const [offset, width, count] of [
    [0x3c, 3, 1],
    [8, 3, 1],
    [0x44, 4, kills.length],
    [0x78, 2, 1],
    [0x7a, 2, 1],
    [0x88, 2, kills.length],
  ] as const)
    data.writeUIntLE(data.readUIntLE(offset, width) + count, offset, width);
}

export function checkSeaRecords(actual: Hero, expected: Hero) {
  // Leave the two running clocks out of the comparison.
  for (const [start, end] of [
    [0, 0x3c],
    [0x40, 0xa4],
    [0xa8, 0xec],
  ] as const)
    expect(actual.records.subarray(start, end)).toEqual(expected.records.subarray(start, end));
}
