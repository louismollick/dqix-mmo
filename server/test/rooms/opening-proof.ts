import { expect, spyOn } from "bun:test";
import * as battle from "@dqix/world/battle/battle";
import { addPlayTime } from "@dqix/world/clock";
import { tickSpots } from "@dqix/world/field/gather";
import { draw } from "@dqix/world/field/loot";
import * as scenes from "@dqix/world/field/scene";
import * as trips from "@dqix/world/field/trip";
import * as fights from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import type { startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { next, type probe } from "../../../world/test/battle/probe.ts";
import type { RoomRules } from "../../src/next/store.ts";

export type Inputs = {
  init: Omit<Parameters<typeof startGame>[2], "id"> & {
    choice: Parameters<typeof startGame>[1];
    stamp: number;
    ticks: number;
    mac: number;
  };
  cycles: number;
  pauses: [number, number, number][];
  ambient: string[][];
  camera: string[][];
  tail: string[];
};
type Draw = [string | number, string];
export type Observed = {
  draws: Draw[];
  rolls: number[];
  external: Draw[];
  public: string;
  loot: number;
  battle: string;
  scenes: [number, number][];
  messages: [number, number][];
  negative: [number, number][];
};

const advanceLoot = (seed: number) => (Math.imul(seed, 0x41c64e6d) + 0x3039) >>> 0;
const publicSeed = (t: trips.Trip) => ((BigInt(t.field.hi) << 32n) | BigInt(t.field.lo)).toString(16);

// Only the equal run gets external time and draws. The original measurements
// separate disk, presentation and player pauses from script updates. Charge
// the same interval on a replay, regardless of how long the field took.
export function observeOpening(loaded: RoomRules, p: ReturnType<typeof probe>, input?: Inputs) {
  const { startFight } = fights,
    { resolve } = battle,
    { changeArea } = scenes,
    { quickSave } = trips;
  const { field } = loaded,
    { advance } = field;
  const draws: Draw[] = [],
    ambientDraws: Draw[] = [],
    cameraDraws: Draw[] = [];
  const scripts: [number, number][] = [];
  const transfers: [number, number, number][] = [];
  let started = 0,
    tick = 0,
    battleEnd = "",
    publicEnd = "",
    lootEnd = 0;
  function pause(h: Hero, t: trips.Trip, to: number) {
    if (!input) return;
    const interval = required(input.pauses.find(([from, dest]) => from === t.place.id && dest === to));
    transfers.push(interval);
    const seconds = interval[2];
    addPlayTime(h, seconds);
    for (let i = 0; i < seconds * 30; i++) tickSpots(h, t.clock, t.random, 1000 / 30, 0);
  }
  function ambient(seed: number, i: number) {
    if (!input) return seed;
    const random = { seed };
    for (const caller of required(input.ambient[i])) {
      draw(random);
      ambientDraws.push([random.seed, caller]);
    }
    return random.seed;
  }
  function camera(seed: string, callers: string[]) {
    for (const caller of callers) {
      seed = next(seed);
      cameraDraws.push([seed, caller]);
    }
    return seed;
  }
  const hooks = [
    spyOn(field, "advance").mockImplementation((r, at, emit) => {
      const s = required(r.seats[0]),
        scene = s.trip?.scene,
        state = s.showing?.state;
      const elapsed = () => Hero.read(s.slot).playTime * 30 + (s.frames ?? 0);
      if (scene?.type === "event" && !state) started = elapsed();
      const checkpoint = transfers.length;
      advance.call(field, r, at, emit);
      if (scene?.type === "event" && state && !state.frames.length) {
        // Read both clocks from the seat. A cold replay may repeat part of
        // the scene, and a load can share the last update of a chapter.
        const duration = elapsed() - started - 30 * (transfers[checkpoint]?.[2] ?? 0);
        expect(duration, "script duration on the field clock").toBe(state.tick);
        scripts.push([scene.id, duration]);
      }
    }),
    ...(input
      ? [
          spyOn(scenes, "changeArea").mockImplementation((h, d, area, t, ...args) => {
            pause(h, t, area.id);
            return changeArea(h, d, area, t, ...args);
          }),
          spyOn(trips, "quickSave").mockImplementation((card, h, trip, ...args) => {
            const t = structuredClone(trip);
            pause(h, t, 0);
            return quickSave(card, h, t, ...args);
          }),
        ]
      : []),
    spyOn(fights, "startFight").mockImplementation((seats, caller, c, cycles, prompt) => {
      expect(cycles, "battle timestamp from the accepted frame").toBe(BigInt(tick) * 33514n);
      const t = required(caller.trip ?? undefined);
      publicEnd = publicSeed(t);
      const external = input ? BigInt(input.cycles) : cycles;
      lootEnd = ambient(t.random.seed, 0);
      if (input) t.random.seed = lootEnd;
      const f = startFight(seats, caller, c, external, prompt);
      battleEnd = ((external >> 6n) + 1n).toString(16);
      expect(f.battle.encounter.seeds).toEqual({ public: publicEnd, battle: battleEnd, field: lootEnd });
      lootEnd = ambient(lootEnd, 1);
      if (input) f.battle.encounter.seeds.field = lootEnd;
      return f;
    }),
    spyOn(battle, "resolve").mockImplementation((rules, b) => {
      expect(b.round.battleSeed).toBe(battleEnd);
      expect(b.round.publicSeed).toBe(publicEnd);
      expect(b.encounter.seeds.field).toBe(lootEnd);
      const result = resolve(rules, b);
      const observed = resolve({ ...rules, code: p.code }, b, p.attach);
      expect(result.round.battleSeed).toBe(observed.round.battleSeed);
      expect(result.round.publicSeed).toBe(observed.round.publicSeed);
      for (const [seed, caller] of p.draws) {
        battleEnd = next(battleEnd);
        expect(seed, caller).toBe(battleEnd);
        draws.push([seed, caller]);
      }
      expect(result.round.battleSeed).toBe(battleEnd);
      expect(result.round.publicSeed).toBe(publicEnd);
      if (input) {
        const turn = b.round.turns;
        result.round.battleSeed = battleEnd = camera(battleEnd, required(input.camera[turn]));
        result.encounter.seeds.field = lootEnd = ambient(lootEnd, turn + 2);
      }
      return result;
    }),
  ];
  return {
    at(time: number) {
      tick = time;
    },
    settle(b: battle.Battle, rewards: ReturnType<typeof fights.previewRewards>["result"]) {
      expect(b.round.battleSeed).toBe(battleEnd);
      expect(b.round.publicSeed).toBe(publicEnd);
      expect(b.encounter.seeds.field).toBe(lootEnd);
      for (const roll of rewards.rolls) {
        lootEnd = advanceLoot(lootEnd);
        expect(roll).toBe(lootEnd);
      }
      expect(rewards.seed).toBe(lootEnd);
      expect(rewards.publicSeed).toBe(publicEnd);
      if (input) battleEnd = camera(battleEnd, input.tail);
    },
    landed(t: trips.Trip) {
      for (const local of t.people) {
        lootEnd = advanceLoot(lootEnd);
        if (local.type !== 2 && local.type !== 5) lootEnd = advanceLoot(lootEnd);
      }
      expect(t.random.seed, "loot after settlement").toBe(lootEnd);
      expect(publicSeed(t), "field after settlement").toBe(publicEnd);
    },
    finish(expected: Observed) {
      expect(scripts, "script duration").toEqual(expected.scenes);
      if (!input) return;
      expect(transfers).toEqual(input.pauses);
      expect(Bun.deepEquals(draws, expected.draws), "rule draws and callers").toBeTrue();
      expect([...ambientDraws, ...cameraDraws], "external draws").toEqual(expected.external);
      expect(battleEnd).toBe(expected.battle);
      expect(lootEnd).toBe(expected.loot);
      expect(publicEnd).toBe(expected.public);
    },
    restore() {
      for (const hook of hooks) hook.mockRestore();
    },
  };
}
