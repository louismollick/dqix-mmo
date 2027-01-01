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
  bosses: Victory[];
  movieLevels: VictoryBoundary["levels"];
  movieSkillPoints: [number, number[]][];
  movieSkillBits: VictoryBoundary["skills"];
  fixedPickups: (WalkingRoute["reference"]["fixedPickups"][number] & { frame: number; opened: number })[];
  moviePayments: [number, number, number][];
  movieStock: [number, number, number][];
  boundary: Boundary & {
    firstPickup: number;
    lastPickup: number;
    receive22164: number;
    remove22164: number;
    progress74: number;
    after28e6: number;
    goldOn2100: number;
    receive13009: number;
    quest50: number;
    returnFromTwelve: number;
    quest26: number;
    bossMenuReady: number;
    bossScene: number;
    bossResume: number;
    bossStart: number;
    bossReward: number;
    bossEnd: number;
    receive13608: number;
    nextLibraryCard: number;
  };
  movieScenes: [number, number, number, number][];
  movieQuests: AbbeyChanges["movieQuests"];
  movieFieldBattles: HuntWin[];
};

function checkScenes(phases: WalkingRoute["phases"], scenes: Movie["movieScenes"]) {
  const transfers = (maps: number[]) => maps.filter((map, i) => map !== maps[i - 1]);
  expect(transfers(phases.map(([map]) => map))).toEqual(transfers(scenes.map(([, map]) => map)));
  expect(phases.filter(([, kind]) => kind === "event").map(([map, , id]) => [map, id])).toEqual(
    scenes.filter(([, , id]) => id).map(([, map, id]) => [map, id]),
  );
}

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
  checkScenes(phases, scenes);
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

export type ReturnBoundary = Pick<Movie["boundary"], "firstPickup" | "lastPickup"> & {
  stock: Movie["movieStock"];
  saves: [number, Point | null][];
};

// The final story write precedes field control. The library card is later,
// after the party has started walking again.
export function throughReturn(
  ref: Movie,
  phases: WalkingRoute["phases"],
  saves: ReturnBoundary["saves"],
): WalkingRoute["reference"] {
  const { clear2788: start, firstPickup, lastPickup, receive22164, remove22164, progress74 } = ref.boundary;
  const end = required(ref.movieScenes.find(([frame]) => frame > progress74))[0];
  expect(end).toBe(743685);
  const included = ([at]: [number, ...unknown[]]) => at > start && at <= end;
  expect(phases[0]?.[4]).toBe(start);
  expect(phases.at(-1)?.[4]).toBe(progress74);
  checkScenes(
    phases,
    ref.movieScenes.filter(([at]) => at >= start && at <= end),
  );
  for (const rows of [
    ref.movieColdRecordChanges,
    ref.movieEquipment,
    ref.movieTrades,
    ref.moviePayments,
    ref.movieQuests,
  ])
    expect(rows.filter(included)).toHaveLength(0);
  for (const rows of [ref.bosses, ref.movieFieldBattles])
    expect(rows.filter((b) => b.start > start && b.start <= end)).toHaveLength(0);
  const transitions = ref.transitions.filter(included),
    effects = ref.effects.filter(included);
  expect(transitions).toHaveLength(8);
  expect(effects).toHaveLength(23);
  const stock = ref.movieStock.filter(included);
  expect(stock).toHaveLength(9);
  const fixedPickups = ref.fixedPickups.filter((p) => p.frame > start && p.opened <= end);
  expect(fixedPickups).toHaveLength(2);
  const blue = required(fixedPickups[0]);
  expect(blue.flag).toBe(2156);
  expect(ref.movieHeld.filter(included)).toEqual([[blue.frame, 0, 6, -1, required(blue.item ?? undefined)]]);
  const storyItems = ref.storyItems.filter(included);
  expect(storyItems).toEqual([
    [receive22164, 8208, 22164, 1, null],
    [remove22164, 5602, 22164, -1, null],
  ]);
  const checkpoints = ref.checkpoints.filter((c) => c.frame >= start && c.frame <= end);
  for (const c of checkpoints) {
    expect(c.index).toBe(0);
    expect(c.available).toEqual(required(checkpoints[0]).available);
    expect(c.available).not.toContain(122);
  }
  expect(saves).toHaveLength(38);
  return {
    boundary: { firstPickup, lastPickup, stock, saves },
    checkpoints,
    transitions,
    effects,
    storyItems,
    fixedPickups,
    movieFieldBattles: [],
    movieColdRecordChanges: [],
    movieEquipment: [],
    movieHeld: [],
    movieTrades: [],
    bosses: [],
  };
}

export type FourBoundary = {
  saves: ReturnBoundary["saves"];
  payment: Movie["moviePayments"][number];
  reward: Movie["movieStock"][number];
  quest: Movie["movieQuests"][number];
};

// The last field save follows the switch back to record zero. The first
// sale on the next visit to town belongs to a different record.
export function throughFour(
  ref: Movie,
  phases: WalkingRoute["phases"],
  saves: FourBoundary["saves"],
): WalkingRoute["reference"] {
  const { after28e6, goldOn2100, receive13009, quest50, returnFromTwelve } = ref.boundary;
  const start = required(ref.movieScenes.find(([at]) => at > ref.boundary.progress74))[0];
  const end = 764234;
  const included = ([at]: [number, ...unknown[]]) => at > start && at <= end;
  expect(phases[0]?.[4]).toBe(after28e6);
  expect(phases.at(-1)?.[4]).toBe(returnFromTwelve);
  checkScenes(
    phases,
    ref.movieScenes.filter(([at]) => at >= start && at <= end),
  );
  for (const rows of [
    ref.movieColdRecordChanges,
    ref.movieEquipment,
    ref.movieHeld,
    ref.movieTrades,
    ref.storyItems,
  ])
    expect(rows.filter(included)).toHaveLength(0);
  for (const rows of [ref.bosses, ref.movieFieldBattles])
    expect(rows.filter((b) => b.start > start && b.start <= end)).toHaveLength(0);
  expect(ref.fixedPickups.filter((p) => p.frame > start && p.frame <= end)).toHaveLength(0);
  const payments = ref.moviePayments.filter(included);
  const rewards = ref.movieStock.filter(included);
  const quests = ref.movieQuests.filter(included);
  expect(payments).toEqual([[goldOn2100, 2100, -2000]]);
  expect(rewards).toEqual([[receive13009, 13009, 1]]);
  expect(quests).toHaveLength(1);
  const quest = required(quests[0]);
  expect(quest[0]).toBe(quest50);
  const transitions = ref.transitions.filter(included);
  const effects = ref.effects.filter(included);
  expect(transitions).toHaveLength(7);
  expect(effects).toHaveLength(16);
  expect(saves).toHaveLength(19);
  return {
    boundary: { saves, payment: required(payments[0]), reward: required(rewards[0]), quest },
    checkpoints: ref.checkpoints.filter((c) => c.frame > start && c.frame <= end),
    transitions,
    effects,
    storyItems: [],
    fixedPickups: [],
    movieFieldBattles: [],
    movieColdRecordChanges: [],
    movieEquipment: [],
    movieHeld: [],
    movieTrades: [],
    bosses: [],
  };
}

export type ThreeBoundary = Pick<FourBoundary, "saves" | "quest"> & { bossMenuReady: number };

export function throughThree(
  ref: Movie,
  phases: WalkingRoute["phases"],
  saves: ThreeBoundary["saves"],
): WalkingRoute["reference"] {
  const { returnFromTwelve: start, quest26, bossMenuReady, bossScene } = ref.boundary;
  const end = 792429;
  const included = ([at]: [number, ...unknown[]]) => at > start && at <= end;
  expect(phases[0]?.[4]).toBe(start);
  expect(phases.at(-1)?.[4]).toBe(bossMenuReady);
  expect(bossScene).toBe(end + 2);
  // The movie starts the successor on the old map and resumes it on
  // arrival. The public commit already has the destination scene.
  const scenes = [
    required(ref.movieScenes.findLast(([at]) => at <= start)),
    ...ref.movieScenes.filter(included),
  ];
  const transfer = scenes.findIndex(([, map, id]) => map === 201 && id === 0x2c38);
  expect(transfer).toBeGreaterThan(0);
  expect(scenes[transfer + 3]?.slice(1)).toEqual([205, 0x2c38, 0]);
  scenes.splice(transfer, 1);
  // These parties visit the inn after shopping. The movie stays in town.
  const inn = phases.filter(([map]) => map === 211);
  expect(inn.map(([, kind]) => kind)).toEqual(["field", "service", "service", "service", "service", "field"]);
  checkScenes(
    phases.filter(([map]) => map !== 211),
    scenes,
  );
  for (const rows of [ref.movieColdRecordChanges, ref.movieHeld, ref.moviePayments])
    expect(rows.filter(included)).toHaveLength(0);
  for (const rows of [ref.bosses, ref.movieFieldBattles])
    expect(rows.filter((b) => b.start > start && b.start <= end)).toHaveLength(0);
  const quests = ref.movieQuests.filter(included);
  expect(quests).toHaveLength(1);
  const quest = required(quests[0]);
  expect(quest[0]).toBe(quest26);
  const transitions = ref.transitions.filter(included);
  const effects = ref.effects.filter(included);
  const movieTrades = ref.movieTrades.filter(included);
  const movieEquipment = ref.movieEquipment.filter(included);
  const fixedPickups = ref.fixedPickups.filter((p) => p.frame > start && p.opened <= end);
  expect(transitions).toHaveLength(7);
  expect(effects).toHaveLength(20);
  expect(movieTrades).toHaveLength(6);
  expect(movieEquipment).toHaveLength(9);
  expect(fixedPickups).toHaveLength(2);
  // The first chest is also listed as a story item. Count it once.
  const first = required(fixedPickups[0]);
  expect(ref.storyItems.filter(included)).toEqual([
    [first.frame, first.map, required(first.item ?? undefined), 1, null],
  ]);
  expect(saves).toHaveLength(39);
  return {
    boundary: { saves, quest, bossMenuReady },
    checkpoints: ref.checkpoints.filter((c) => c.frame >= start && c.frame <= end),
    transitions,
    effects,
    movieTrades,
    movieEquipment,
    fixedPickups,
    storyItems: [],
    movieFieldBattles: [],
    movieColdRecordChanges: [],
    movieHeld: [],
    bosses: [],
  };
}

type Victory = {
  start: number;
  end: number;
  frame: number;
  map: number;
  gold: number;
  xp: number[];
  drops: { frame: number; item: number; count: number }[];
  bestiary: [number, number][];
  movieBestiary: [number, number, number][];
};
export type VictoryBoundary = Pick<ThreeBoundary, "saves"> & {
  victory: Victory;
  levels: [number, number, number, number][];
  skills: [number, number, number[]][];
  allocations: number[];
  seventh?: { pot: number; progress93: number; payment: Movie["moviePayments"][number] };
  previousItems: number;
  recovery?: { progress77: number; sixthItem: number; refill: AbbeyChanges["movieVitals"] };
};

// The movie briefly clears and resumes the same scene before combat.
// The room keeps it open, then settles the entire reward on confirmation.
export function throughVictory(
  ref: Movie,
  phases: WalkingRoute["phases"],
  saves: VictoryBoundary["saves"],
): WalkingRoute["reference"] {
  const {
    bossMenuReady: start,
    bossResume,
    bossStart,
    bossReward,
    bossEnd,
    receive13608,
    nextLibraryCard,
  } = ref.boundary;
  const included = ([at]: [number, ...unknown[]]) => at > start;
  checkScenes(
    phases,
    ref.movieScenes.filter((row) => included(row) && row[0] !== bossResume),
  );
  expect(phases[0]?.[4]).toBe(start);
  expect(phases.at(-1)?.[4]).toBe(nextLibraryCard);
  expect(saves).toHaveLength(8);
  expect(ref.bosses).toHaveLength(1);
  const victory = required(ref.bosses[0]);
  expect([victory.start, victory.frame, victory.end]).toEqual([bossStart, bossReward, bossEnd]);
  for (const rows of [
    ref.movieColdRecordChanges,
    ref.movieHeld,
    ref.moviePayments,
    ref.movieEquipment,
    ref.movieQuests,
    ref.movieTrades,
  ])
    expect(rows.filter(included)).toHaveLength(0);
  const effects = ref.effects.filter(included);
  const transitions = ref.transitions.filter(included);
  const storyItems = ref.storyItems.filter(included);
  expect(effects).toHaveLength(8);
  expect(transitions).toHaveLength(2);
  expect(storyItems).toHaveLength(1);
  const [delivery, , gift, count] = required(storyItems[0]);
  const stock = ref.movieStock.filter(included);
  const [frame, item, quantity] = required(stock[2]);
  const drop = required(victory.drops[0]);
  expect(stock).toEqual([
    [drop.frame, drop.item, drop.count],
    [delivery, gift, count],
    [receive13608, item, 1],
  ]);
  // This pickup runs an event. Its flag precedes delivery by three frames.
  const [at, map, [flag]] = required(effects.at(-3));
  const [received, place, [discovery]] = required(effects.at(-2));
  expect([at + 3, received, place, quantity]).toEqual([frame, frame, map, 1]);
  const levels = ref.movieLevels.filter(included);
  const skills = ref.movieSkillBits.filter(included);
  expect(levels).toHaveLength(3);
  expect(skills).toHaveLength(1);
  const points = ref.movieSkillPoints.filter(included);
  expect(points).toHaveLength(2 * levels.length);
  for (const [i, [at, id]] of levels.entries()) {
    const gains = [0, 3, 2, 1].map((m) => (m === id ? 4 : 0));
    expect(points[2 * i]).toEqual([at, gains]);
    expect(points[2 * i + 1]?.[1]).toEqual([0, 0, 0, 0]);
  }
  return {
    boundary: { saves, victory, levels, skills, allocations: levels.map(([, id]) => id), previousItems: 3 },
    checkpoints: ref.checkpoints.filter((c) => c.frame >= start),
    transitions,
    effects,
    storyItems,
    fixedPickups: [{ map, flag: required(flag), gold: 0, item, discovery: required(discovery) }],
    movieTrades: [],
    movieEquipment: [],
    movieFieldBattles: [],
    movieColdRecordChanges: [],
    movieHeld: [],
    bosses: [],
  };
}

// The return to record two starts a new recording interval. The opening
// row is the previous card, not another transition.
export function throughTwo(
  ref: Omit<Movie, "boundary"> & {
    boundary: Pick<Boundary, "entryControl" | "returnTen"> & {
      resume6f54: number;
      start1700: number;
      reward1700: number;
      end1700: number;
      fifthItem: number;
    };
  },
  phases: WalkingRoute["phases"],
  saves: VictoryBoundary["saves"],
): WalkingRoute["reference"] {
  const { entryControl, returnTen, resume6f54, start1700, reward1700, end1700, fifthItem } = ref.boundary;
  const included = ([at]: [number, ...unknown[]]) => at <= returnTen;
  checkScenes(
    phases,
    ref.movieScenes.filter((r) => included(r) && r[0] !== resume6f54),
  );
  expect(phases[0]?.[4]).toBe(entryControl);
  expect(phases.at(-1)?.[4]).toBe(returnTen);
  expect(saves).toHaveLength(10);
  const victory = required(ref.bosses[0]);
  expect([victory.start, victory.frame, victory.end]).toEqual([start1700, reward1700, end1700]);
  for (const rows of [
    ref.movieColdRecordChanges,
    ref.movieHeld,
    ref.moviePayments,
    ref.movieQuests,
    ref.movieSkillBits,
  ])
    expect(rows.filter(included)).toHaveLength(0);
  expect(ref.movieSkillPoints.filter(included)).toEqual([[entryControl, [0, 0, 0, 0]]]);
  const transitions = ref.transitions.filter(([at]) => at > entryControl && at <= returnTen);
  const effects = ref.effects.filter(included);
  const storyItems = ref.storyItems.filter(included);
  const fixedPickups = ref.fixedPickups.filter((p) => p.frame <= returnTen);
  const movieTrades = ref.movieTrades.filter(included);
  const levels = ref.movieLevels.filter(included);
  expect(transitions).toHaveLength(5);
  expect(effects).toHaveLength(18);
  expect(storyItems).toHaveLength(1);
  expect(fixedPickups).toHaveLength(2);
  expect(movieTrades).toHaveLength(1);
  expect(levels).toHaveLength(1);
  const [delivery, , gift, count] = required(storyItems[0]);
  expect([delivery, count]).toEqual([fifthItem, 1]);
  const [, delivered, , item, quantity] = required(movieTrades[0]);
  const drop = required(victory.drops[0]);
  const stock: Movie["movieStock"] = [
    ...fixedPickups.map((p): [number, number, number] => [p.frame, required(p.item ?? undefined), 1]),
    [delivered, item, quantity],
    [drop.frame, drop.item, drop.count],
    [delivery, gift, count],
  ];
  for (const row of stock) expect(ref.movieStock).toContainEqual(row);
  // The movie passes an old accessory to another member. None of the
  // creation parties ever owned that piece.
  const movieEquipment = ref.movieEquipment.filter(included);
  expect(movieEquipment).toHaveLength(6);
  const [, , , old] = required(movieEquipment[0]);
  expect(movieEquipment.splice(2, 1)[0]?.[4]).toBe(old);
  return {
    boundary: { saves, victory, levels, skills: [], allocations: [], previousItems: 4 },
    checkpoints: ref.checkpoints.filter((c) => c.frame <= returnTen),
    transitions,
    effects,
    storyItems,
    fixedPickups,
    movieTrades,
    movieEquipment,
    movieFieldBattles: [],
    movieColdRecordChanges: [],
    movieHeld: [],
    bosses: [],
  };
}

// The parties rest before the fight. The recording visits the same
// inn only after the sixth item, outside this interval.
export function throughSixth(
  ref: Omit<Movie, "boundary"> & {
    boundary: Pick<Boundary, "returnTen"> & {
      resume701c: number;
      start2000: number;
      reward2000: number;
      end2000: number;
      resume7078: number;
      progress77: number;
      sixthItem: number;
      progress78: number;
    };
    movieVitals: AbbeyChanges["movieVitals"];
  },
  phases: WalkingRoute["phases"],
  saves: VictoryBoundary["saves"],
): WalkingRoute["reference"] {
  const {
    returnTen: start,
    resume701c,
    start2000,
    reward2000,
    end2000,
    resume7078,
    progress77,
    sixthItem,
    progress78: end,
  } = ref.boundary;
  const included = ([at]: [number, ...unknown[]]) => at > start && at <= end;
  expect(phases[0]?.[4]).toBe(start);
  expect(phases.at(-1)?.[4]).toBe(end);
  expect(saves).toHaveLength(10);
  const inn = phases.filter(([map, , , , at]) => map === 2002 && at < start2000);
  expect(inn.map(([, kind]) => kind)).toEqual(["field", "service", "service", "service", "service", "field"]);
  checkScenes(
    phases.filter((p) => !inn.includes(p)),
    [
      required(ref.movieScenes.findLast(([at]) => at <= start)),
      ...ref.movieScenes.filter((r) => included(r) && r[0] !== resume701c),
    ],
  );
  const victory = required(ref.bosses[1]);
  expect([victory.start, victory.frame, victory.end]).toEqual([start2000, reward2000, end2000]);
  for (const rows of [
    ref.movieColdRecordChanges,
    ref.moviePayments,
    ref.movieQuests,
    ref.movieSkillBits,
    ref.movieSkillPoints,
  ])
    expect(rows.filter(included)).toHaveLength(0);
  expect(ref.fixedPickups.filter((p) => p.frame > start && p.frame <= end)).toHaveLength(0);
  const transitions = ref.transitions.filter(included);
  const effects = ref.effects.filter(included);
  const storyItems = ref.storyItems.filter(included);
  const movieTrades = ref.movieTrades.filter(included);
  const movieEquipment = ref.movieEquipment.filter(included);
  const levels = ref.movieLevels.filter(included);
  const refill = ref.movieVitals.filter(([at]) => at >= resume7078 && at < progress77);
  expect(transitions).toHaveLength(4);
  expect(effects).toHaveLength(11);
  expect(storyItems).toHaveLength(1);
  expect(movieTrades).toHaveLength(2);
  expect(movieEquipment).toHaveLength(1);
  expect(levels).toHaveLength(1);
  expect(refill).toHaveLength(4);
  const [delivery, , gift, count] = required(storyItems[0]);
  expect([delivery, count]).toEqual([sixthItem, 1]);
  const drop = required(victory.drops[0]);
  // The movie consumes a held item and shifts the next stack up.
  // These parties have their own supplies and use none in battle.
  const held = ref.movieHeld.filter(included);
  expect(held).toHaveLength(2);
  const [use, member, , spent, next] = required(held[0]);
  expect(use).toBeGreaterThan(start2000);
  expect(use).toBeLessThan(reward2000);
  expect(held[1]).toEqual([use, member, 7, next, -1]);
  expect(ref.movieStock.filter(included)).toEqual([
    ...movieTrades.map(([, at, , item, quantity]): [number, number, number] => [at, item, quantity]),
    [use, spent, -1],
    [drop.frame, drop.item, drop.count],
    [delivery, gift, count],
  ]);
  return {
    boundary: {
      saves,
      victory,
      levels,
      skills: [],
      allocations: [],
      previousItems: 5,
      recovery: { progress77, sixthItem, refill },
    },
    checkpoints: ref.checkpoints.filter((c) => c.frame >= start && c.frame <= end),
    transitions,
    effects,
    storyItems,
    movieTrades,
    movieEquipment,
    fixedPickups: [],
    movieFieldBattles: [],
    movieColdRecordChanges: [],
    movieHeld: [],
    bosses: [],
  };
}

// The pot rolls on entry. The movie gets a held item and later changes
// equipment in battle. These parties open an empty pot and keep their gear.
export function throughSeventh(
  ref: Omit<Movie, "boundary"> & {
    boundary: {
      progress89: number;
      receive22000: number;
      resume745f: number;
      start8303: number;
      reward8303: number;
      end8303: number;
      progress93: number;
      advanceOn2103: number;
      seventhItem: number;
    };
  },
  phases: WalkingRoute["phases"],
  saves: VictoryBoundary["saves"],
): WalkingRoute["reference"] {
  const {
    progress89,
    receive22000,
    resume745f,
    start8303,
    reward8303,
    end8303,
    progress93,
    advanceOn2103,
    seventhItem: end,
  } = ref.boundary;
  const [start] = required(ref.effects.find(([at]) => at > progress89));
  const included = ([at]: [number, ...unknown[]]) => at > start && at <= end;
  expect(phases[0]?.[4]).toBe(start);
  expect(phases.at(-1)?.[4]).toBe(end);
  expect(saves).toHaveLength(6);
  checkScenes(phases, [
    required(ref.movieScenes.findLast(([at]) => at <= start)),
    ...ref.movieScenes.filter((r) => included(r) && r[0] !== resume745f),
  ]);
  const victory = required(ref.bosses[2]);
  expect([victory.start, victory.frame, victory.end]).toEqual([start8303, reward8303, end8303]);
  for (const rows of [ref.movieColdRecordChanges, ref.movieQuests, ref.movieSkillBits, ref.movieTrades])
    expect(rows.filter(included)).toHaveLength(0);
  expect(ref.fixedPickups.filter((p) => p.frame > start && p.frame <= end)).toHaveLength(0);
  const transitions = ref.transitions.filter(included);
  const effects = ref.effects.filter(included);
  const storyItems = ref.storyItems.filter(included);
  const levels = ref.movieLevels.filter(included);
  expect(transitions).toHaveLength(4);
  expect(effects).toHaveLength(9);
  expect(storyItems).toHaveLength(1);
  expect(levels).toHaveLength(3);
  const points = ref.movieSkillPoints.filter(included);
  expect(points).toHaveLength(2);
  const [gain, spent] = points;
  const [at, member] = required(levels[1]);
  expect(gain).toEqual([at, [0, 0, 0, 4]]);
  expect(member).toBe(1);
  expect(spent?.[1]).toEqual([0, 0, 0, 0]);
  const [opened, place, flags] = required(effects[0]);
  expect([opened, place, flags.length]).toEqual([receive22000 + 2, 8302, 1]);
  const pot = required(flags[0]);
  const drop = required(victory.drops[0]);
  const held = ref.movieHeld.filter(included);
  const found = required(held[0])[4];
  expect(held).toEqual([
    [receive22000, 0, 7, -1, found],
    [drop.frame, 3, 4, -1, drop.item],
  ]);
  const gear = ref.movieEquipment.filter(included);
  expect(gear).toHaveLength(1);
  const [swap, , , old] = required(gear[0]);
  expect(swap).toBeGreaterThan(start8303);
  expect(swap).toBeLessThan(reward8303);
  const [delivery, map, gift, count] = required(storyItems[0]);
  expect([delivery, map, count]).toEqual([end, 2103, 1]);
  expect(ref.movieStock.filter(included)).toEqual([
    [receive22000, found, 1],
    [swap - 1, old, 1],
    [swap, old, -1],
    [drop.frame, drop.item, drop.count],
    [end, gift, 1],
  ]);
  const payments = ref.moviePayments.filter(included);
  expect(payments).toHaveLength(1);
  const payment = required(payments[0]);
  expect([payment[0], payment[1]]).toEqual([advanceOn2103, map]);
  expect(payment[2]).toBeLessThan(0);
  expect(advanceOn2103).toBeLessThan(end);
  const checkpoints = ref.checkpoints.filter((c) => c.frame >= start && c.frame <= end);
  for (const point of checkpoints) {
    expect(point.index).toBe(4);
    expect(point.available).not.toContain(59);
  }
  return {
    boundary: {
      saves,
      victory,
      levels,
      skills: [],
      allocations: [member],
      previousItems: 6,
      seventh: { pot, progress93, payment },
    },
    checkpoints,
    transitions,
    effects,
    storyItems,
    movieTrades: [],
    movieEquipment: [],
    fixedPickups: [],
    movieFieldBattles: [],
    movieColdRecordChanges: [],
    movieHeld: [],
    bosses: [],
  };
}

export type CrossingBoundary = {
  saves: ReturnBoundary["saves"];
  lodging: Movie["moviePayments"][number];
};

// A single stay until night reaches the roof encounter. The movie
// records the shop payment before the equipment changes hands.
export function throughCrossing(
  ref: Omit<Movie, "boundary"> & {
    boundary: { progress78: number; inn: number; selectTwelve: number; progress89: number };
  },
  phases: WalkingRoute["phases"],
  saves: CrossingBoundary["saves"],
): WalkingRoute["reference"] {
  const { progress78: start, inn, selectTwelve, progress89 } = ref.boundary;
  const [end, destination] = required(ref.effects.find(([at]) => at > progress89));
  expect(destination).toBe(8301);
  const included = ([at]: [number, ...unknown[]]) => at > start && at <= end;
  expect(phases[0]?.[4]).toBe(start);
  expect(phases.at(-1)?.[4]).toBe(end);
  expect(saves).toHaveLength(10);
  checkScenes(phases, ref.movieScenes.filter(included));
  for (const rows of [ref.movieColdRecordChanges, ref.movieHeld, ref.storyItems, ref.movieQuests])
    expect(rows.filter(included)).toHaveLength(0);
  for (const rows of [ref.bosses, ref.movieFieldBattles])
    expect(rows.filter((b) => b.start > start && b.start <= end)).toHaveLength(0);
  const payments = ref.moviePayments.filter(included);
  expect(payments).toHaveLength(1);
  const lodging = required(payments[0]);
  expect(lodging[0]).toBe(inn);
  const transitions = ref.transitions.filter(included);
  const effects = ref.effects.filter(included);
  expect(transitions).toHaveLength(4);
  expect(effects).toHaveLength(8);
  const [at, map, set, clear, writes, , index] = required(effects[0]);
  expect([at, map, set, clear, writes, index]).toEqual([selectTwelve, 2100, [], [], [], 4]);
  const movieTrades = ref.movieTrades.filter(included);
  const movieEquipment = ref.movieEquipment.filter(included);
  const fixedPickups = ref.fixedPickups.filter((p) => p.frame > start && p.opened <= end);
  expect(movieTrades).toHaveLength(1);
  expect(movieEquipment).toHaveLength(1);
  expect(fixedPickups).toHaveLength(1);
  const [paid, delivered, , item, count] = required(movieTrades[0]);
  const chest = required(fixedPickups[0]);
  expect(paid).toBeLessThan(delivered);
  expect(movieEquipment[0]?.[0]).toBe(delivered);
  expect(ref.movieStock.filter(included)).toEqual([
    [delivered, item, count],
    [chest.frame, required(chest.item ?? undefined), 1],
  ]);
  return {
    boundary: { saves, lodging },
    checkpoints: ref.checkpoints.filter((c) => c.frame >= start && c.frame <= end),
    transitions,
    effects,
    movieTrades,
    movieEquipment,
    fixedPickups,
    storyItems: [],
    movieFieldBattles: [],
    movieColdRecordChanges: [],
    movieHeld: [],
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
