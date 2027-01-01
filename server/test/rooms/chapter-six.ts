import { expect } from "bun:test";
import type { Command } from "@dqix/wire/battle";
import type { MenuAction } from "@dqix/wire/menu";
import type { Battle } from "@dqix/world/battle/battle";
import { period } from "@dqix/world/clock";
import { monster, setMonster } from "@dqix/world/collection";
import { prepareUse, restoreAmount } from "@dqix/world/field";
import type { previewRewards } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { giveItem, itemCount, removeHeld, removeStack } from "@dqix/world/items";
import { gainExperience } from "@dqix/world/progression";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { refreshStats } from "@dqix/world/stats";
import type { Scene } from "@dqix/world/story";
import type { World } from "../../src/next/load.ts";
import {
  type AbbeyChanges,
  abbeyChanges,
  type Cave,
  type Hunt,
  type HuntWin,
  type Remedy,
  type Training,
} from "./abbey.ts";
import type { FifthReference, FourthReference, Spells } from "./chapter-four.ts";
import { gearLedger, portLedger, type SeventhRoute } from "./chapter-seven.ts";
import type { partyCommand, Walk } from "./chapter-three.ts";
import { returnLedger } from "./return.ts";
import {
  type CrossingBoundary,
  checkSeaRecords,
  type FourBoundary,
  type ReturnBoundary,
  type SeaBoundary,
  seaAward,
  type ThreeBoundary,
  type VictoryBoundary,
} from "./sea.ts";

import { victoryLedger } from "./victory.ts";

type SixthReference = FifthReference &
  Pick<FourthReference, "storyItems" | "fixedPickups" | "bosses"> & {
    movieColdRecordChanges: [number, [number, number][]][];
    movieEquipment: [number, number, number, number, number][];
    movieFieldBattles: { map: number }[];
    movieHeld: [number, number, number, number, number][];
    movieTrades: [number, number, number, number, number, number][];
    boundary: { towerControl: number; fieldControl: number; nextLibraryCard: number };
  };
type Phase = [map: number, kind: Scene["type"], target: number, controlled: boolean, frame: number];
export type ColdBoot = {
  clearGesture?: boolean;
  coldOffer?: boolean;
  writes: [number, number][];
  snap: boolean | "wall" | "return";
};
type Strategy = { wait: number; healBelow: number; attackMp: number; barrier: boolean };
export type SixthRoute = {
  inputs: {
    strategies: Record<number, Strategy>;
    moves: (
      | Walk
      | "wait"
      | "save"
      | "heal"
      | "water"
      | "evac"
      | "boss"
      | { assign: [number, number][] }
      | { gesture: number }
      | { zoom: number }
    )[];
    zoom: number;
    water: number;
  };
  phases: Phase[];
  reference: SixthReference;
};
type AbbeyBoundary = {
  progress61: number;
  progress62: number;
  progress64: number;
  selectSix: number;
  abbeyEvent: number;
  abbeySceneEnd: number;
  abbeyCard: number;
  accept27: number;
  accept25: number;
  returnNine: number;
  selectSeven: number;
  complete27: number;
  backToNine: number;
  delivery: number;
  progress65: number;
  returnSeven: number;
  complete25: number;
  finalSelection: number;
  bossRoom: number;
  bossReady: number;
  bossStart: number;
  afterBossControl: number;
  inn: number;
  chest: number;
  thirdItem: number;
  awardControl: number;
  sceneEnd: number;
  quest45: number;
  nextLibraryCard: number;
};
export type LandingInputs = {
  antidote: number;
  targets: Record<number, number[]>;
  moves: (Walk | "stay" | "land" | "save" | "close" | { escapeItem: number } | { zoom: number })[];
};
export type LandingPositions = Record<"sea" | "land", Pick<Hero, "map" | "position" | "ship">>;
type Landing = LandingPositions & {
  payment: [number, number, number];
  refill: AbbeyChanges["movieVitals"];
  quest: AbbeyChanges["movieQuests"][number];
  escapeItem: number;
  opened: number;
};

export type WalkingRoute = {
  moves: (
    | Walk
    | "save"
    | "evac"
    | "gather"
    | "approach"
    | { agility: number }
    | { escapeItem: number }
    | "land"
    | "leave"
    | "close"
    | { member: number; job: number }
    | { zoom: number; atControl?: boolean }
    | { buy: number; count: number; recipient?: number }
    | { sell: { member: "bag" | "wardrobe"; item: number }; count: number }
    | { prepare: (Extract<MenuAction, { kind: "equip" }> | Remedy)[] }
    | { gesture: number }
    | "stay"
    | "night"
  )[];
  phases: Phase[];
  reference: Omit<SixthReference, "boundary"> & {
    changes?: AbbeyChanges;
    landing?: Landing;
    boundary:
      | CrossingBoundary
      | FourBoundary
      | ThreeBoundary
      | VictoryBoundary
      | ReturnBoundary
      | SeaBoundary
      | AbbeyBoundary
      | { arrivalControl: number; chapterEightSelection: number; nextLibraryCard: number }
      | { arrivalEnd: number; firstCard: number; nextLibraryCard: number }
      | { townLibraryCard: number; chapterNineSelection: number; nextLibraryCard: number };
  };
};

// Follow the second recording through both hand-ins, the cave and the first landing.
export function throughAbbey(
  ref: Omit<SixthReference, "boundary" | "bosses" | "fixedPickups" | "movieFieldBattles"> &
    Omit<AbbeyChanges, "hunt" | "training" | "wins" | "cave" | "boss"> & {
      boundary: AbbeyBoundary;
      movieScenes: [number, number, number, number][];
      fixedPickups: (FourthReference["fixedPickups"][number] & { frame: number; opened: number })[];
      movieStock: [number, number, number][];
      moviePayments: [number, number, number][];
      movieFieldBattles: HuntWin[];
      bosses: AbbeyChanges["boss"][];
    },
  phases: Phase[],
  hunt: Hunt,
  training: Training,
  cave: Cave,
  positions: LandingPositions,
): WalkingRoute["reference"] {
  const {
    returnNine,
    selectSeven,
    complete27,
    complete25,
    finalSelection,
    afterBossControl,
    nextLibraryCard: end,
  } = ref.boundary;
  const included = ([frame]: [number, ...unknown[]]) => frame <= end;
  const crossing = ([frame]: [number, ...unknown[]]) => frame > afterBossControl && frame <= end;
  const changes = {
    hunt,
    training,
    cave,
    boss: required(ref.bosses[0]),
    wins: ref.movieFieldBattles.filter((b) => b.start > returnNine && b.end <= end),
    movieVocations: ref.movieVocations.filter(included),
    // The movie sometimes writes a capped gauge before the refill.
    // Compare the final gauges of each visit, by member ID.
    movieVitals: [
      ...ref.movieVitals.filter(
        ([frame]) =>
          frame > ref.boundary.abbeySceneEnd &&
          (frame <= returnNine || (frame > selectSeven && frame <= complete27)),
      ),
      ...ref.movieVocations
        .filter(([at]) => at > complete25 && at < finalSelection)
        .map(([at, id], i, all) => {
          const next = all[i + 1]?.[0] ?? finalSelection;
          return required(ref.movieVitals.findLast(([f, m]) => m === id && f >= at && f < next));
        }),
    ],
    movieQuests: ref.movieQuests.filter(([at]) => at <= afterBossControl),
  };
  expect(changes.wins.filter((w) => w.end <= complete27)).toHaveLength(3);
  expect(changes.wins.filter((w) => w.end <= complete25)).toHaveLength(8);
  expect(changes.wins).toHaveLength(12);
  const firstSlime = required(changes.wins[3]);
  expect(
    ref.movieEquipment
      .filter(([at]) => at >= firstSlime.start && at < firstSlime.end)
      .map(([, ...row]) => row),
  ).toEqual([[3, 7, -1, training.weapon]]);
  for (const rows of [changes.movieVocations, changes.movieVitals, changes.movieQuests])
    expect(rows.filter(([at]) => at <= returnNine)).toHaveLength(4);
  for (const rows of [changes.movieVocations, changes.movieVitals]) {
    expect(rows.filter(([at]) => at <= complete25)).toHaveLength(8);
    expect(rows).toHaveLength(16);
  }
  expect(changes.movieQuests.filter(([at]) => at <= complete27)).toHaveLength(9);
  expect(changes.movieQuests).toHaveLength(14);
  const transfers = phases.filter(([, , , , at]) => at >= ref.boundary.abbeySceneEnd).map(([map]) => map);
  expect(transfers.filter((map, i) => map !== transfers[i - 1])).toEqual(
    ref.movieScenes
      .filter(([at]) => at >= ref.boundary.abbeySceneEnd && at <= end)
      .map(([, map]) => map)
      .filter((map, i, all) => map !== all[i - 1]),
  );
  for (const [frame] of [...changes.movieVocations, ...changes.movieQuests])
    expect(frame).toBeGreaterThan(ref.boundary.abbeySceneEnd);
  expect(ref.fixedPickups.some(({ frame }) => frame <= afterBossControl)).toBeFalse();
  const fixedPickups = ref.fixedPickups.filter(({ frame }) => frame <= end);
  expect(fixedPickups).toHaveLength(1);
  expect(fixedPickups[0]?.frame).toBe(ref.boundary.chest);
  const payments = ref.moviePayments.filter(crossing);
  const refill = ref.movieVitals.filter(crossing);
  const quests = ref.movieQuests.filter(crossing);
  const stock = ref.movieStock.filter(crossing);
  expect(payments).toHaveLength(1);
  expect(refill).toHaveLength(4);
  expect(quests).toHaveLength(1);
  expect(quests[0]?.[0]).toBe(ref.boundary.quest45);
  expect(stock).toHaveLength(2);
  const [, escapeItem, delta] = required(stock[0]);
  expect(delta).toBe(-1);
  const storyItems = ref.storyItems.filter(included);
  expect(storyItems.filter(crossing)).toHaveLength(1);
  const [at, , gift, count] = required(storyItems.at(-1));
  expect(stock[1]).toEqual([at, gift, count]);
  expect(at).toBe(ref.boundary.thirdItem);
  expect(ref.movieFieldBattles.some(({ start }) => start <= returnNine)).toBeFalse();
  expect(ref.bosses).toHaveLength(1);
  expect(changes.boss.start).toBe(ref.boundary.bossStart);
  expect(changes.boss.end).toBeLessThan(afterBossControl);
  // The movie clears and resumes the same pre-battle script. The room
  // holds it continuously until the fight, then opens the victory event.
  const events = ref.movieScenes
    .filter(([at, , id]) => at <= afterBossControl && id)
    .map(([, map, id]) => [map, id]);
  expect(events.splice(-2, 1)[0]).toEqual(events.at(-2));
  // The departure scene spans both maps, with a brief gap in the movie.
  events.push(...ref.movieScenes.filter((row) => crossing(row) && row[2]).map(([, map, id]) => [map, id]));
  expect(phases.filter(([, kind]) => kind === "event").map(([map, , id]) => [map, id])).toEqual(events);
  return {
    changes,
    landing: {
      ...positions,
      opened: required(fixedPickups[0]).opened,
      payment: required(payments[0]),
      refill,
      quest: required(quests[0]),
      escapeItem,
    },
    boundary: ref.boundary,
    checkpoints: ref.checkpoints.filter(({ frame }) => frame <= end),
    transitions: ref.transitions.filter(included),
    effects: ref.effects.filter(included),
    bosses: [],
    fixedPickups,
    movieFieldBattles: [],
    movieColdRecordChanges: ref.movieColdRecordChanges.filter(included),
    movieEquipment: ref.movieEquipment.filter(included),
    movieHeld: ref.movieHeld.filter(included),
    movieTrades: ref.movieTrades.filter(included),
    storyItems,
  };
}

type Award = ReturnType<typeof previewRewards>["result"]["participants"][number];

// The priest covers the most injured ally. Reserve some of the Hero's MP
// for a second heal when the supply of held herbs runs out.
export function towerCommand(
  panel: Parameters<typeof partyCommand>[0],
  member: number,
  enemy: number,
  { spell, herb }: Parameters<typeof partyCommand>[4],
  turn: number,
  { strong, weak, weaken, barrier }: Spells,
  strategy: Strategy,
): Command {
  const members = panel.panels.members;
  const own = required(members.find((m) => m.id === member)),
    options = required(panel.prompt?.members.find((m) => m.id === member));
  const can = (id: number) => options.spells.some((s) => s.id === id && !s.disabled);
  const hurt = members.filter((m) => m.hp > 0 && m.hp <= m.hpMax - 18).sort((a, b) => a.hp - b.hp);
  const cast = (id: number, target = enemy): Command => ({ kind: "spell", id, member, target });
  const item = options.items.find((i) => i.id === herb && !i.disabled);
  const low = hurt[0];
  if (member === 2 && low && options.coup && !options.coup.disabled) return { kind: "coup", member };
  if (member === 2 && low && can(spell)) return cast(spell, low.id);
  if (member === 0) {
    const who = hurt[members.find((m) => m.id === 2)?.hp ? 1 : 0];
    if (who && who.hp <= strategy.healBelow) {
      if (item) return { kind: "item", member, slot: item.slot, id: herb, target: who.id };
      if (can(spell)) return cast(spell, who.id);
    }
    if (own.mp >= strategy.attackMp && can(strong)) return cast(strong);
  }
  if (member === 1) {
    if (strategy.barrier && turn === 0 && can(barrier)) return { kind: "spell", member, id: barrier };
    if (turn === 1 && can(weaken)) return cast(weaken);
    if (can(strong)) return cast(strong);
    if (can(weak)) return cast(weak);
  }
  if (member === 3 && options.coup && !options.coup.disabled) return { kind: "coup", member, target: enemy };
  return { kind: "attack", member, target: enemy };
}

function saveFrames(
  ref: SixthReference | SeventhRoute["reference"] | WalkingRoute["reference"],
  landing: Landing | undefined,
) {
  const b = ref.boundary;
  if ("saves" in b) return b.saves.map(([at]) => at);
  if ("clear2788" in b)
    return [694928, b.returnTen, b.returnTen, b.waterEnd, 700312, 701825, 701825, 707050, b.clear2788];
  if ("abbeySceneEnd" in b)
    return [
      b.progress61,
      b.progress62,
      537198,
      b.progress64,
      b.selectSix,
      b.abbeyEvent,
      b.abbeySceneEnd,
      b.abbeyCard,
      b.abbeyCard,
      b.accept27,
      b.accept27,
      b.accept25,
      b.accept25,
      b.returnNine,
      b.returnNine,
      b.returnNine,
      b.returnNine,
      b.returnNine,
      b.selectSeven,
      b.selectSeven,
      580225,
      580225,
      b.complete27,
      b.complete27,
      b.backToNine,
      591229,
      594652,
      598933,
      598933,
      b.delivery,
      b.delivery,
      602795,
      602795,
      604918,
      b.progress65,
      b.progress65,
      609241,
      609241,
      609241,
      609241,
      609241,
      b.returnSeven,
      b.returnSeven,
      b.complete25,
      ...Array<number>(4).fill(b.complete25),
      ...Array<number>(12).fill(b.finalSelection),
      b.bossRoom,
      b.bossRoom,
      b.bossReady,
      b.bossReady,
      b.bossReady,
      b.afterBossControl,
      ...Array<number>(3).fill(b.afterBossControl),
      ...Array<number>(4).fill(b.inn),
      ...Array<number>(4).fill(required(landing).opened),
      ...Array<number>(4).fill(b.awardControl),
      b.sceneEnd,
      b.sceneEnd,
      b.nextLibraryCard,
    ];
  if ("firstCard" in b) return [b.arrivalEnd, b.firstCard, b.nextLibraryCard];
  if ("townLibraryCard" in b) return [b.townLibraryCard, b.nextLibraryCard];
  if ("chapterEightSelection" in b) return [492931, b.arrivalControl, 497948, b.nextLibraryCard];
  if ("preBattleCard" in b) return [441953, 449546, 454951, b.preBattleCard, b.nextLibraryCard];
  return [
    required(ref.movieColdRecordChanges[0])[0],
    410362,
    b.towerControl,
    b.fieldControl,
    b.nextLibraryCard,
  ];
}

// Carry the actual party, purchases and battle rolls through each chapter.
// Only story effects and the common pickups follow the original recording.
export function partyJourney(
  world: World,
  entry: Hero,
  { reference: ref, phases }: SixthRoute | SeventhRoute | WalkingRoute,
  herb: number,
) {
  const expected = Hero.read(entry.seal());
  const first = required(ref.checkpoints[0]);
  const boundary = ref.boundary;
  // The town transfer selects the existing record and offers the quest
  // in one commit. Compare cumulative effects at the public scene boundary.
  const voyage = "chapterEightSelection" in boundary;
  const detour = "firstCard" in boundary;
  for (const id of voyage ? [38] : detour ? [28, 40] : []) {
    expect(entry.questStage(id)).toBe(0);
    expect(entry.acceptedQuests.has(id)).toBeFalse();
  }
  const returning = "saves" in boundary ? boundary : undefined;
  const home = "stock" in boundary ? returnLedger(world, expected, boundary) : undefined;
  const four = "reward" in boundary ? boundary : undefined;
  const three = returning && "bossMenuReady" in returning ? returning : undefined;
  const win = "victory" in boundary ? victoryLedger(world, expected, boundary) : undefined;
  const recovery = "victory" in boundary ? boundary.recovery : undefined;
  const seventh = "victory" in boundary ? boundary.seventh : undefined;
  const lodging = "lodging" in boundary ? boundary.lodging : undefined;
  const gear =
    three || lodging || (win && ref.movieEquipment.length) ? gearLedger(world, expected, ref) : undefined;
  if (lodging) {
    const [, id, slot, previous] = required(ref.movieEquipment[0]);
    expect(entry.party(entry.order.indexOf(id)).equipment[slot]).toBe(previous);
  }
  const sea = "clear2788" in boundary ? boundary : undefined;
  const abbey = "abbeySceneEnd" in boundary;
  const changes = "changes" in ref && ref.changes ? abbeyChanges(world, expected, ref.changes) : undefined;
  const landing = "landing" in ref ? ref.landing : undefined;
  const peaceful = !!returning || abbey || voyage || "townLibraryCard" in boundary;
  expect(ref.bosses).toHaveLength(peaceful || detour || sea ? 0 : 1);
  // The tower route skips the recording's optional shopping.
  const trades = "towerControl" in boundary ? [] : ref.movieTrades.slice();
  // Port gear can be owned already. On later visits compare discovery
  // flags with the recorded deliveries.
  const effects = ref.effects.filter(
    ([frame]) => detour || three || recovery || lodging || !ref.movieTrades.some(([, at]) => at === frame),
  );
  const escapes: number[] = [];
  let inBattle = false;
  const transitions = ref.transitions.slice();
  if (abbey) {
    expect(transitions.filter(([at]) => at <= boundary.abbeySceneEnd)).toHaveLength(9);
    expect(effects.filter(([at]) => at <= boundary.abbeySceneEnd)).toHaveLength(16);
    expect(transitions.filter(([at]) => at <= boundary.returnNine)).toHaveLength(10);
    expect(effects.filter(([at]) => at <= boundary.returnNine)).toHaveLength(19);
    expect(transitions.filter(([at]) => at <= boundary.complete27)).toHaveLength(11);
    expect(effects.filter(([at]) => at <= boundary.complete27)).toHaveLength(21);
    expect(transitions.filter(([at]) => at <= boundary.complete25)).toHaveLength(14);
    expect(effects.filter(([at]) => at <= boundary.complete25)).toHaveLength(30);
    expect(transitions.filter(([at]) => at <= boundary.afterBossControl)).toHaveLength(17);
    expect(effects.filter(([at]) => at <= boundary.afterBossControl)).toHaveLength(38);
    expect(transitions).toHaveLength(19);
    expect(effects).toHaveLength(44);
    // The movie discovers a cave drop that all three parties already own.
    const discovery = effects.findIndex(([at]) => at === 618074);
    expect(discovery).toBeGreaterThanOrEqual(0);
    const [, place, set, clear, writes] = required(effects.splice(discovery, 1)[0]);
    expect([place, set, clear, writes]).toEqual([7904, [4212], [], []]);
    expect(entry.flags.has(4212)).toBeTrue();
    const available = Array.from({ length: 204 }, (_, id) => id).filter((id) => entry.questStage(id) === 1);
    expect(available).toEqual(first.available);
  }
  const pickups = ref.fixedPickups.slice();
  let nearest: number | null | undefined;
  const gifts = ref.storyItems.slice();
  const port = "preBattleCard" in boundary ? portLedger(world, expected, ref) : undefined;
  const positions = sea?.positions.slice();
  let seaSteps = entry.seaSteps;
  let rested = false;
  if (sea) expect(seaSteps).toBe(3);
  const saves = saveFrames(ref, landing);

  let index = 0,
    wins = 0;
  const herbs: number[] = [];
  let point = first;
  let prior = "";
  const poison: number[] = [];
  const floor: number[] = [];
  // Compare all 204 packed stage, cancellation and unlock nibbles on every commit.
  const quests = (slot: Uint8Array) => slot.subarray(0x300c, 0x3072);
  let stages = quests(entry.seal());
  const item = (id: number) => required(world.room.items.get(id));
  function receive(id: number, count: number, recipient: number | "bag") {
    expect(giveItem(expected, item(id), count, recipient)).toEqual([
      { kind: "received", item: id, count, recipient },
    ]);
  }
  function advance(map: number, frame: number, tick = 0) {
    const next = required(ref.checkpoints.find((c) => c.frame === frame));
    if ((!index && !returning) || !Bun.deepEquals(point.story, next.story)) {
      const [at, place, event, ...story] = required(transitions.shift());
      if (abbey || sea || returning) {
        const previous = phases[index - 1];
        expect(previous?.[1] === "event" ? previous[2] : 0).toBe(event);
      }
      expect([map, ...next.story], `story at ${at}`).toEqual([place, ...story]);
    }
    // Selection keeps every record byte and the old progress. Only the
    // subsequent event advances the selected record and lowers progress.
    const records = abbey || sea || returning ? expected.storyRecords.slice() : undefined;
    if (
      abbey &&
      point.frame !== frame &&
      (frame === boundary.progress65 || frame === boundary.afterBossControl)
    )
      changes?.progress();
    if (landing && abbey && frame === boundary.inn && frame !== point.frame) {
      const [at, place, price] = landing.payment;
      expect([frame, map]).toEqual([at, place]);
      expected.gold -= price;
      for (const [when, id, hp, mp] of landing.refill) {
        expect(when).toBe(frame);
        const m = expected.party(expected.order.indexOf(id));
        expect([m.stat("maxHp"), m.stat("maxMp")]).toEqual([hp, mp]);
        m.setStat("hp", hp);
        m.setStat("mp", mp);
      }
    }
    if (
      (sea && frame !== point.frame && frame === sea.progress70) ||
      ((three || win || lodging) && point.story[3] !== next.story[3])
    ) {
      if (sea) expect(wins).toBe(1);
      // Advancing progress clears only the chapter statistics.
      expected.records.fill(0, 0xa4, 0xcc);
    }
    // Extra quests were unlocked at creation. The movie has no unlock
    // for 122, so only these parties gain its offer on entering town.
    if (home && map === 5600 && point.map === 2007) {
      expect(expected.questStage(122)).toBe(0);
      expected.setQuestStage(122, 1);
    }
    // Delivery and payment arrive together on entry to the event.
    if (four && point.frame < four.reward[0] && frame >= four.reward[0]) {
      const [paid, place, cost] = four.payment;
      const [received, id, count] = four.reward;
      expect(map).toBe(place);
      expect(paid).toBeLessThan(received);
      expect(itemCount(expected, item(id))).toBe(0);
      expected.gold -= cost;
      receive(id, count, "bag");
      expect(itemCount(expected, item(id))).toBe(1);
    }
    if (seventh && point.frame < seventh.payment[0] && frame >= seventh.payment[0]) {
      expect(map).toBe(seventh.payment[1]);
      expected.gold -= seventh.payment[2];
    }
    point = next;
    expected.storyRecords.fill(0);
    for (const [offset, value] of point.record) expected.storyRecords[offset] = value;
    for (const [offset, value] of point.otherRecords) expected.storyRecords[28 + offset] = value;
    for (const id of point.available) if (!first.available.includes(id)) expected.setQuestStage(id, 1);
    if (landing && abbey && frame === boundary.nextLibraryCard) {
      // The room makes the new quest available on the same tick as the arrival flag.
      expect(point.available).toContain(45);
      for (const [offset, value] of landing.quest[1]) {
        expect(stages[offset]).not.toBe(value);
        expect(quests(expected.seal())[offset]).toBe(value);
        stages[offset] = value;
      }
    }
    const offer = three ?? four ?? sea;
    if (offer && frame === offer.quest[0]) {
      const id = three ? 26 : four ? 50 : 49;
      expect(entry.questStage(id)).toBe(0);
      expect(point.available).toEqual([...first.available, id].sort((a, b) => a - b));
      for (const [offset, value] of offer.quest[1]) stages[offset] = value;
      expect(quests(expected.seal())).toEqual(stages);
    }
    if (changes) changes.advance(frame, stages, tick);
    else if (!sea) stages = quests(expected.seal());
    // Receive the gift before applying its discovery bit. An item first
    // discovered here must also increment this party's collection count.
    while (!home && !win && gifts.length && required(gifts[0])[0] <= frame) {
      const [, place, id, count, flag] = required(gifts.shift());
      expect(map).toBe(place);
      const previous = abbey && frame >= boundary.thirdItem ? 2 : port ? 1 : 0;
      expect(itemCount(expected, item(id))).toBe(previous);
      receive(id, count, "bag");
      if (previous) expect(itemCount(expected, item(id))).toBe(previous + 1);
      else expect(expected.flags.has(required(flag ?? undefined))).toBeTrue();
    }
    const pickup = pickups[0];
    if (pickup && point.set.includes(pickup.flag)) {
      expect(map).toBe(pickup.map);
      expected.gold += pickup.gold;
      if (home) home.chest(pickup.flag, required(pickup.item ?? undefined));
      else if (pickup.item !== null) receive(pickup.item, 1, port || three || win || lodging ? "bag" : 0);
      if (pickup.discovery !== null) expect(expected.flags.has(pickup.discovery)).toBeTrue();
      pickups.shift();
    }
    while (effects.length && required(effects[0])[0] <= frame) {
      const [at, place, set, clear, writes, bag, selected] = required(effects.shift());
      if (records) {
        // The arrival commit can include a flag from the approach map
        // and another from before the recording selected the new record.
        if (sea || four || three || win) {
          const effect = required(ref.checkpoints.find((c) => c.frame === at));
          expect([effect.map, effect.index]).toEqual([place, selected]);
          expect([map, phases[index - 1]?.[0]]).toContain(place);
        } else expect([map, point.index]).toEqual([place, selected]);
        for (const [offset, value] of writes) records[offset] = value;
        // Progress and delivery share one commit but the movie checks
        // the important bag between them. Apply each at its own row.
        if (home && gifts[0]?.[0] === at) {
          const [, where, id, count] = required(gifts.shift());
          expect(where).toBe(map);
          home.story(at, id, count);
        }
        if (win && gifts[0]?.[0] === at) {
          const [, where, id, count] = required(gifts.shift());
          expect(where).toBe(place);
          expect(itemCount(expected, item(id))).toBe(win.previousItems);
          receive(id, count, "bag");
          expect(itemCount(expected, item(id))).toBe(win.previousItems + 1);
        }
        const { ids, counts } = expected.importantBag;
        expect(Array.from(ids, (id, i) => [id, counts[i]]).filter(([, count]) => count)).toEqual(bag);
      }
      for (const id of set) {
        // The boss drop and its discovery settle together before 24ea.
        if (detour || abbey || sea) expect(expected.flags.has(id)).toBe(abbey && id === 4157);
        expected.flags.set(id);
      }
      for (const id of clear) {
        if (sea || three || lodging) expect(expected.flags.has(id)).toBeTrue();
        expected.flags.set(id, false);
      }
    }
    if (records) expect(expected.storyRecords).toEqual(records);
  }

  function check(h: Hero, slot: Uint8Array) {
    expect(Object.values(h.story)).toEqual(point.story);
    expect(h.storyIndex).toBe(point.index);
    expect(h.storyRecords, `records at ${point.frame}`).toEqual(expected.storyRecords);
    expect(h.storyCounters).toEqual(entry.storyCounters);
    expect(h.flags.bytes, `flags at ${point.frame}`).toEqual(expected.flags.bytes);
    expect(h.acceptedQuests.bytes).toEqual(expected.acceptedQuests.bytes);
    expect(h.questRecords).toEqual(expected.questRecords);
    expect(h.questState).toEqual(expected.questState);
    if (seventh) expect(h.questStage(59)).toBe(0);
    changes?.check(h);
    if (returning || sea) checkSeaRecords(h, expected);
    if (three || four) {
      expect(h.seaSteps).toBe(entry.seaSteps);
      expect(h.questStage(three ? 26 : 50)).toBe(Number(point.frame >= required(three ?? four).quest[0]));
    }
    if (sea) {
      expect(h.seaSteps).toBe(seaSteps);
      expect(h.questStage(49)).toBe(Number(point.frame >= sea.quest49));
    }
    expect(quests(slot)).toEqual(stages);
    expect(h.tricks).toEqual(expected.tricks);
    expect(h.order).toEqual(entry.order);
    expect(h.followerKind).toBe(0);
    expect(h.standbyCount).toBe(0);
    expect(h.gold).toBe(expected.gold);
    expect(h.wardrobeCount).toBe(expected.wardrobeCount);
    expect(h.itemCount, `count at ${point.frame}`).toBe(expected.itemCount);
    expect(h.importantBag).toEqual(expected.importantBag);
    expect(h.bag).toEqual(expected.bag);
    expect(h.equipmentBag).toEqual(expected.equipmentBag);
    expect(h.monsters).toEqual(expected.monsters);
    for (const i of entry.order.keys()) {
      expect(h.held(i)).toEqual(expected.held(i));
      // Includes all vitals, status, XP, levels, learned spells and equipment.
      expect(h.party(i).record, `party record ${i} at ${point.frame}`).toEqual(expected.party(i).record);
    }
  }
  return {
    port,
    home,
    returning,
    win,
    recovery,
    lodging,
    three,
    gear,
    gesture() {
      if (!three) return;
      // The gesture counts once when the first clip starts. Only the
      // chapter count resets on the next change of progress.
      const bytes = Buffer.from(
        expected.records.buffer,
        expected.records.byteOffset,
        expected.records.length,
      );
      bytes.writeUInt32LE(bytes.readUInt32LE(0x64) + (1 << 12), 0x64);
      bytes.writeUInt32LE(bytes.readUInt32LE(0xb8) + 1, 0xb8);
    },
    sell(map: number, id: number, count: number) {
      const [paid, removed, place, goods, quantity, delta] = required(trades.shift());
      expect([map, id, -count, paid]).toEqual([place, goods, quantity, removed]);
      expect(removeStack(expected, item(id), count)).toBe(count);
      expected.gold += delta;
    },
    detour,
    changes,
    sea,
    get crossing() {
      return !!returning || !!sea || (abbey && point.frame >= boundary.afterBossControl);
    },
    escapeItem(id: number) {
      if (home) return home.escape(id);
      expect(id).toBe(required(landing).escapeItem);
      expect(itemCount(expected, item(id))).toBe(7);
      expect(removeStack(expected, item(id), 1)).toBe(1);
    },
    buy(map: number, id: number, count: number, price: number, recipient: number | "bag") {
      if ((abbey && point.frame === boundary.complete25) || (win && id === herb)) {
        expect([map, id, price, recipient]).toEqual([win ? first.map : 4202, herb, 8, "bag"]);
        expected.gold -= price * count;
        receive(id, count, "bag");
        return;
      }
      const [, frame, place, goods, quantity, delta] = required(trades.shift());
      expect([map, id, count, -price * count]).toEqual([place, goods, quantity, delta]);
      expected.gold += delta;
      if (!detour) {
        if (abbey) {
          expect(frame).toBe(boundary.delivery);
          expect(expected.flags.has(4155)).toBeFalse();
        }
        expect(recipient).toBe("bag");
        receive(id, count, "bag");
        if (abbey) expect(expected.flags.has(4155)).toBeTrue();
      } else {
        if (recipient === "bag") throw Error("Missing member for delivery");
        // Match the movie's recipient by member ID. This party has its own free slots.
        const delivery = ref.movieHeld.filter(([at]) => at === frame);
        expect(delivery).toHaveLength(count);
        const held = expected.held(expected.order.indexOf(recipient));
        for (const [, member, , , goods] of delivery) {
          expect([member, goods]).toEqual([recipient, id]);
          const slot = held.indexOf(-1);
          expect(slot).toBeGreaterThanOrEqual(0);
          held[slot] = id;
        }
        // The first delivery also discovers the item.
        if (ref.effects.some(([at, , set]) => at === frame && set.length)) expected.itemCount++;
      }
    },
    observe(seat: Seat, controlled: boolean, fighting: boolean, tick = 0) {
      const h = Hero.read(seat.slot),
        trip = required(seat.trip ?? undefined),
        scene = trip.scene;
      const target = scene.type === "event" ? scene.id : scene.type === "dialogue" ? scene.npc : 0;
      const projection = [seat.map, scene.type, target, controlled];
      // Ordinary encounters suspend the field without changing its story scene.
      const key = [
        ...projection,
        abbey && scene.type === "dialogue" && scene.answer === "accept",
        scene.type === "service" ? h.gold : 0,
        this.crossing && !!seat.serviceWait,
        detour ? h.party(0).stat("mp") : 0,
        home?.gathering,
        seventh && h.flags.has(seventh.pot),
        ...ref.fixedPickups.map((p) => h.flags.has(p.flag)),
      ].join();
      // Reopen on both edges even when an extra encounter has no movie row.
      const battleChange = (detour || changes?.hunting === true) && inBattle !== fighting;
      inBattle = fighting;
      const locked =
        this.crossing &&
        (trip.pending?.kind === "opening" ||
          trip.pending?.kind === "release" ||
          trip.pending?.kind === "shore");
      const change =
        key !== prior &&
        (!!sea || !(scene.type === "field" && (fighting || (changes?.hunting && !controlled && !locked))));
      if (sea) {
        expect(h.ship.atSea).toBe(seat.map === sea.water);
        expect(!!trip.ship).toBe(h.ship.atSea);
        if (trip.ship) expect(trip.leader).toMatchObject(h.ship.point);
        if (fighting && change) {
          expect(seaSteps).toBe(1);
          expect(h.seaSteps).toBeGreaterThanOrEqual(30);
          expect(h.seaSteps).toBeLessThanOrEqual(100);
        } else if (trip.ship && !fighting) {
          expect([seaSteps, seaSteps - 1]).toContain(h.seaSteps);
        } else expect(h.seaSteps).toBe(seaSteps);
        seaSteps = h.seaSteps;
      }
      if (this.crossing && landing) {
        expect(fighting).toBeFalse();
        const sailing = seat.map === landing.sea.map;
        expect(h.ship.atSea).toBe(sailing);
        expect(!!trip.ship).toBe(sailing);
        // Collision pushes the ship alone after movement. The leader
        // and save retain the pre-collision point throughout the voyage.
        if (trip.ship) expect(trip.leader).toMatchObject(h.ship.point);
        if (sailing && change && controlled) {
          expect(trip.ship?.pose).toMatchObject(landing.sea.ship.point);
          expect(h.ship).toEqual(landing.sea.ship);
          expect(h.position).toEqual(landing.sea.position);
        }
        if (seat.map === landing.land.map) expect(h.ship).toEqual(landing.land.ship);
      }
      if (peaceful && !changes?.hunting && !win) expect(fighting).toBeFalse();
      if (fighting) expect(controlled).toBeFalse();
      if (change) {
        const [map, kind, id, control, frame] = required(phases[index]);
        expect(projection, `story phase ${index}`).toEqual([map, kind, id, control]);
        if (seventh && trip.pending?.kind === "breaking") {
          const pot = required(trip.loot[trip.pending.index]);
          expect(pot.kind).toBe("pot");
          expect(pot.loot).toEqual({ type: 0, value: 0 });
          expect(h.flags.has(seventh.pot)).toBeFalse();
        }
        if (sea) expect(fighting).toBe(frame === sea.waterStart);
        if (win) expect(fighting).toBe(frame === win.victory.start);
        const stay = seat.serviceWait;
        if ((three || recovery || lodging) && stay && "finished" in stay && stay.finished) {
          expect(rested).toBeFalse();
          rested = true;
          expect(stay.pricePerGuest).toBe(three ? 10 : 6);
          if (lodging) {
            expect([frame, map, stay.pricePerGuest * expected.order.length]).toEqual(lodging);
            expect(stay.until).toBe("night");
          }
          for (const i of expected.order.keys()) {
            const m = expected.party(i);
            expect(m.stat("hp")).toBeGreaterThan(0);
            expected.gold -= stay.pricePerGuest;
            m.setStat("hp", m.stat("maxHp"));
            m.setStat("mp", m.stat("maxMp"));
          }
        }
        if (lodging && rested) expect(period(h, world.places.cycle)).toBe("night");
        // Healing, progress and delivery are separate movie writes
        // inside a single commit when control returns at the inn.
        if (recovery && frame === recovery.sixthItem && frame !== point.frame) {
          expect(wins).toBe(1);
          for (const [i, [, id, hp, mp]] of recovery.refill.entries()) {
            const m = expected.party(i);
            expect([expected.order[i], m.stat("maxHp"), m.stat("maxMp")]).toEqual([id, hp, mp]);
            m.setStat("hp", hp);
            m.setStat("mp", mp);
          }
          advance(map, recovery.progress77);
        }
        if (port && "preBattleCard" in boundary && frame !== point.frame) {
          if (frame === boundary.inn) port.restore("inn");
          // The first return from the beach also cures carried poison.
          if (frame === 449546) port.restore("story");
          // One commit advances progress, grants the gift, heals the
          // party and transfers it. Both transitions belong to the boss map.
          if (point.frame < boundary.recovery && frame >= boundary.recovery) {
            expect(wins).toBe(1);
            const boss = required(ref.bosses[0]);
            advance(boss.map, boundary.progress54);
            advance(boss.map, boundary.chapterNineAdvance);
            port.restore("story");
          }
        }
        // The last scene on the boss map advances progress before the transfer.
        if (seventh && point.frame < seventh.progress93 && frame >= seventh.progress93)
          advance(required(win).victory.map, seventh.progress93);
        advance(map, frame, tick);
        index++;
        prior = key;
      }
      // Poison carries over from the previous chapter. A step at the
      // threshold resets that member's counter and takes one HP, down to one.
      const counters = required(trip.steps.hazards[0]).counters;
      for (const [i, id] of entry.order.entries()) {
        const m = expected.party(i);
        const elapsed = required(counters[id]).elapsed;
        if (m.status.has(1) && (poison[id] ?? 0) >= 80 && elapsed === 0)
          m.setStat("hp", Math.max(1, m.stat("hp") - 1));
        poison[id] = elapsed;
        if (seventh && seat.map === 8302) {
          // Followers reach the damaging surface on different steps.
          const current = required(required(trip.steps.hazards[1]).counters[id]).elapsed;
          if ((floor[id] ?? 0) >= 20 && current === 0) m.setStat("hp", m.stat("hp") - 1);
          floor[id] = current;
        }
      }
      home?.observe(h, trip, seat.map);
      check(h, seat.slot);
      return change || battleChange;
    },
    assign(slot: number, trick: number) {
      expected.tricks[slot] = trick;
    },
    restore(trip: NonNullable<Seat["trip"]>, action: Remedy) {
      const offer = prepareUse(expected, world.actions, action);
      if (typeof offer === "string") throw Error(offer);
      const m = expected.party(expected.order.indexOf(action.target));
      if (this.crossing && !win) {
        expect(offer.a.effect).toBe(7);
        expect(m.status.has(1)).toBeTrue();
        m.status.set(1, false);
      } else if (offer.a.effect === 29) {
        expect(action.target).toBe(3);
        if (offer.a.id === 427) m.remainingSkillPoints += 2;
        else {
          expect(offer.a.id).toBe(421);
          const strength = new DataView(m.seedBonuses.buffer, m.seedBonuses.byteOffset + 12 * m.vocation);
          strength.setUint32(0, strength.getUint32(0, true) + 2, true);
          refreshStats(m, world.battle.hero);
        }
      } else {
        const stat = offer.a.effect === 26 ? "mp" : "hp";
        const gain = restoreAmount(offer.a, offer.caster, { ...trip.field });
        if (win) {
          expect(action.kind === "use" && action.from.item).toBe(herb);
          const uses = required(expected.records[0x55]);
          expect(uses >> 1).toBeLessThan(100);
          expected.records[0x55] = uses + 2;
        }
        m.setStat(stat, Math.min(m.stat(stat) + gain, m.stat(stat === "mp" ? "maxMp" : "maxHp")));
      }
      if (action.kind === "cast") offer.caster.setStat("mp", offer.caster.stat("mp") - offer.cost);
      else if (action.from.member === "bag") expect(removeStack(expected, item(action.from.item), 1)).toBe(1);
      else removeHeld(expected.held(expected.order.indexOf(action.from.member)), action.from.index);
    },
    evacuate(cost: number, member = 0) {
      expect(cost).toBe(3);
      const m = expected.party(expected.order.indexOf(member));
      m.setStat("mp", m.stat("mp") - cost);
    },
    consume(id: number) {
      herbs.push(id);
    },
    escape(b: Battle, map: number) {
      expect(b.result?.outcome).toBe("escaped");
      escapes.push(map);
      // Failed attempts can cost HP and MP. No awards or inventory changes.
      for (const i of entry.order.keys()) {
        const a = required(b.round.actors[i]);
        const m = expected.party(i);
        expect(a.held).toEqual(Array.from(expected.held(i)));
        expect(a.hp).toBeLessThanOrEqual(m.stat("hp"));
        expect(a.mp).toBeLessThanOrEqual(m.stat("mp"));
        m.setStat("hp", a.hp);
        m.setStat("mp", a.mp);
      }
    },
    award(result: Award, map: number, b: Battle) {
      const { round } = b;
      expect(b.result?.outcome).toBe("victory");
      expect(result.payout.gold).toBe(round.gold);
      const boss = changes || sea || win ? undefined : required(ref.bosses[0]);
      if (win) {
        const { victory } = win;
        expect([map, point.frame, ++wins]).toEqual([victory.map, victory.start, 1]);
        expect(round.actors.slice(0, 4).every((a) => a.hp > 0)).toBeTrue();
        seaAward(world, expected, b);
        expect(round.gold).toBe(victory.gold);
        expect(round.defeated.map((d) => [d.listEntry - 1, d.count])).toEqual(victory.bestiary);
      } else if (sea) {
        expect([map, point.frame, ++wins]).toEqual([sea.water, sea.waterStart, 1]);
        expect(result.payout.items).toHaveLength(0);
        expect(round.actors.slice(0, 4).every((a) => a.hp > 0)).toBeTrue();
        seaAward(world, expected, b);
      } else if (changes) {
        const caveBoss = changes.boss;
        if (map === caveBoss.map) {
          expect(++wins).toBe(1);
          expect(result.payout.items.map((d) => d.item)).toEqual(
            caveBoss.drops.flatMap((d) => Array<number>(d.count).fill(d.item)),
          );
        }
        // A random drop can land on a different victory than in the recording.
        // Match its source, slot and recipient before applying the delivery.
        for (const drop of result.payout.items) {
          expect(round.defeated.map((d) => d.monster)).toContain(drop.monster);
          expect([drop.recipient, drop.thief]).toEqual([map === caveBoss.map ? "bag" : 0, null]);
          expect(
            world.battle.drops(drop.monster, b.encounter.overrides).find((d) => d.slot === drop.slot)?.item,
          ).toBe(drop.item);
        }
        const gains = result.events.filter((e) => e.kind === "experience");
        const frame = changes.award(
          map,
          b,
          Array.from(entry.order, (id) => required(gains.find((e) => e.member === id)).xp),
        );
        if (frame !== undefined) advance(map, frame);
      } else if (boss && map === boss.map) {
        expect(++wins).toBe(1);
        expect(round.experience).toBe(boss.baseXp);
        expect(round.gold).toBe(boss.gold);
        expect(result.payout.items).toEqual(
          boss.drops.map(({ item, monster, slot }) => ({
            item,
            monster,
            slot,
            thief: null,
            recipient: "bag",
          })),
        );
        expect(round.defeated.map((d) => [d.listEntry - 1, d.count])).toEqual(boss.bestiary);
      }
      for (const d of round.defeated) {
        const record = monster(expected, d.listEntry);
        record.defeats += d.count;
        for (const drop of result.payout.items)
          if (drop.monster === d.monster && drop.slot) record[drop.slot === 1 ? "first" : "second"]++;
        setMonster(expected, d.listEntry, record);
      }
      expected.gold += round.gold;
      for (const id of herbs.splice(0)) {
        const held = expected.held(expected.order.indexOf(id));
        expect(held.indexOf(herb)).toBeGreaterThanOrEqual(0);
        removeHeld(held, held.indexOf(herb));
      }
      // One local party, no XP gear. Split by level and turns alive, using
      // this battle's totals, not the movie party's levels or award shares.
      const weights = Array.from(entry.order.keys(), (i) => {
        const m = expected.party(i);
        return (
          (required(m.levels[m.vocation]) + world.battle.adjustment(round.experience)) * required(b.alive[i])
        );
      });
      const total = weights.reduce((sum, w) => sum + w, 0);
      const gains = result.events.filter((e) => e.kind === "experience");
      expect(gains).toHaveLength(entry.order.length);
      for (const [i, id] of entry.order.entries()) {
        const a = required(round.actors[i]),
          m = expected.party(i);
        expect(a.held).toEqual(Array.from(expected.held(i)));
        m.setStat("hp", a.hp);
        m.setStat("mp", a.mp);
        m.status.bytes[0] = (required(m.status.bytes[0]) & ~7) | (a.status & 7);
        const xp = Math.ceil(Math.fround(round.experience * Math.fround(required(weights[i]) / total)));
        expect(required(gains.find((e) => e.member === id)).xp).toBe(xp);
        if (win) expect(xp).toBe(required(win.victory.xp[i]));
        gainExperience(expected, world.battle.hero, id, xp);
      }
      win?.confirm(result);
      changes?.confirmSpending();
      expect(result.events.filter((e) => e.kind === "received")).toEqual(
        result.payout.items.map(({ item, recipient }) => ({ kind: "received", item, count: 1, recipient })),
      );
      for (const drop of result.payout.items) receive(drop.item, 1, drop.recipient);
    },
    save(saved: Hero): ColdBoot {
      if (win && saved.map === ref.fixedPickups[0]?.map) {
        // Examine again from the exact room after the pickup. At the
        // same spot the removed resident must also be gone from the card.
        if (!pickups.length) {
          expect(nearest).toBeDefined();
          expect(saved.nearestNpcId).not.toBe(nearest);
        } else nearest = saved.nearestNpcId;
      }
      if (returning) {
        const [, position] = required(returning.saves[returning.saves.length - saves.length]);
        if (position) expect(saved.position).toMatchObject(position);
      }
      expect(point.frame).toBe(required(saves.shift()));
      // The walk between offers and the exit share their preceding story
      // checkpoint. Use the recorded transfer order for those saves.
      expect(saved.map).toBe(
        returning ||
          sea ||
          (abbey &&
            (point.frame === boundary.accept27 || point.frame === boundary.accept25 || changes?.hunting))
          ? required(phases[index - 1])[0]
          : point.map,
      );
      check(saved, saved.seal());
      if (sea) {
        expect(saved.ship.atSea).toBe(saved.map === sea.water);
        if (saved.ship.atSea) expect(saved.position).toMatchObject(saved.ship.point);
        if (saved.map === required(ref.checkpoints.at(-1)).map)
          expect(saved.position).toMatchObject(required(positions?.shift()));
      }
      if (landing && this.crossing) {
        expect(saved.ship.atSea).toBe(saved.map === landing.sea.map);
        if (saved.ship.atSea) expect(saved.position).toMatchObject(saved.ship.point);
        if (saved.map === landing.land.map) {
          expect(saved.position).toEqual(landing.land.position);
          expect(saved.ship).toEqual(landing.land.ship);
          expect(saved.questStage(45)).toBe(1);
        }
      }
      if (abbey && point.frame >= boundary.complete27) changes?.checkJobs(saved);
      if (abbey && changes && point.frame === boundary.returnNine && !changes.hunting) {
        expect(saved.map).toBe(point.map);
        changes.hunting = true;
      }
      const caveReturn = abbey && point.frame >= boundary.complete25;
      const coldChanges = ref.movieColdRecordChanges.find(([frame]) => frame === point.frame);
      return {
        coldOffer: !!seventh && saved.map === 2103,
        clearGesture: !!three && point.frame === 772260,
        writes: coldChanges?.[1] ?? [],
        snap: returning
          ? "return"
          : saved.map === 7902 && !caveReturn && saved.flags.has(213)
            ? "wall"
            : (this.crossing && [1900, 1904, 1905, 1906].includes(saved.map)) ||
              (caveReturn && [4200, 7901, 7902, 7904, 7905, 7906].includes(saved.map)) ||
              ("towerControl" in boundary && point.frame === boundary.nextLibraryCard) ||
              (abbey && point.frame === boundary.accept25 && saved.map !== point.map) ||
              (changes?.hunting === true &&
                (saved.map === 7401 ||
                  (saved.map === 7901 && point.frame === 602795) ||
                  saved.map === 7902 ||
                  (saved.map === 7904 && saved.party(0).levels[1] === 1))),
      };
    },
    finish() {
      gear?.finish();
      if (three || recovery || lodging) {
        expect(rested).toBeTrue();
        if (three) expect(point.frame).toBe(three.bossMenuReady);
        for (const i of expected.order.keys()) {
          const m = expected.party(i);
          expect(m.stat("hp")).toBe(m.stat("maxHp"));
          expect(m.stat("mp")).toBe(m.stat("maxMp"));
        }
      }
      home?.finish();
      port?.finish();
      changes?.finish();
      if (detour) expect(escapes).toContain(required(ref.movieFieldBattles[0]).map);
      expect(herbs).toHaveLength(0);
      expect(index).toBe(phases.length);
      if (positions) expect(positions).toHaveLength(0);
      expect(wins).toBe(changes || sea || win ? 1 : ref.bosses.length);
      for (const pending of [effects, transitions, pickups, gifts, saves, trades])
        expect(pending).toHaveLength(0);
    },
  };
}
