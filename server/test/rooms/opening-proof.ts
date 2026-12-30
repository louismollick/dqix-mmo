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
import type { Seat } from "@dqix/world/room";
import { next, type probe } from "../../../world/test/battle/probe.ts";
import type { RoomRules } from "../../src/next/store.ts";
import { advanceLoot, observeField, type Rendering } from "./opening-field.ts";

export type Inputs = {
  init: Omit<Parameters<typeof startGame>[2], "id"> & {
    choice: Parameters<typeof startGame>[1];
    stamp: number;
    ticks: number;
    mac: number;
  };
  replies: Record<string, number>;
  dialogue: number[][];
  menu: number;
  sprites: Record<number, string[]>;
  render: Rendering[];
  cycles: number;
  pauses: [number, number, number][];
  ambient: string[][];
  camera: string[][];
  tail: string[];
};
type Draw = [string | number, string];
export type Observed = {
  transfers: [number, number, number, number][];
  patrols: [number, number, number][];
  positions: Record<number, [number, number, number]>;
  dialogue: [number, number, number, number][];
  after: Draw[];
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
  const transfers: Observed["transfers"] = [];
  const patrol = observeField(input);
  let current: Seat,
    started = 0,
    waiting = 0,
    replay = false,
    tick = 0,
    battleEnd = "",
    publicEnd = "",
    lootEnd = 0;
  // Each interval is measured only on the original. From its hardware time
  // subtract its control updates, script dispatches and blocked input polls.
  // Never subtract a duration measured on the server under test.
  function pause(h: Hero, t: trips.Trip, to: number) {
    if (!input) return;
    const [from, dest, extra] = required(input.pauses[transfers.length]);
    expect([t.place.id, to], "map transfer").toEqual([from, dest]);
    const frames = (current.frames ?? 0) + extra;
    addPlayTime(h, Math.floor(frames / 30));
    if (to) current.frames = frames % 30;
    for (let i = 0; i < extra; i++) tickSpots(h, t.clock, t.random, 1000 / 30, 0);
    transfers.push([t.place.id, to, t.tick, h.playTime * 30 + (frames % 30)]);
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
  let skipping = false;
  const hooks = [
    ...patrol.hooks,
    spyOn(field, "advance").mockImplementation((r, at, opened) => {
      const s = required(r.seats[0]),
        t = required(s.trip ?? undefined),
        scene = t.scene,
        state = s.showing?.state;
      current = s;
      const elapsed = () => Hero.read(s.slot).playTime * 30 + (s.frames ?? 0);
      if (scene.type === "event" && !state && !replay) {
        started = elapsed();
        waiting = 0;
        // A map redirect has no script dispatch on the departing map.
        if (input?.render[transfers.length]?.event === scene.id) {
          patrol.setup(t, scene.id);
        }
      }
      const checkpoint = transfers.length;
      const before = state?.tick;
      if (input && scene.type === "event" && s.showing?.dismiss && state?.message != null && skipping) {
        // Skip still renders the original's text. Hold the same blocked
        // task for the measured glyph polls before automatic dismissal.
        const polls = input.replies[`${scene.id}/${state.message}`] ?? 0;
        delete s.showing.dismiss;
        for (let i = 0; i < polls; i++) advance.call(field, r, at, opened);
        s.showing.dismiss = true;
        waiting += polls;
      }
      advance.call(field, r, at, opened);
      if (replay) return;
      const changed = transfers[checkpoint];
      if (changed) {
        expect([s.map, t.tick, elapsed()], "live transfer clock").toEqual(changed.slice(1));
      }
      if (scene.type === "event" && state && before === state.tick) waiting++;
      if (scene.type === "event" && state && !state.frames.length) {
        const extra = transfers[checkpoint] ? required(input?.pauses[checkpoint])[2] : 0;
        const duration = elapsed() - started - extra - waiting;
        expect(duration, "script duration on the field clock").toBe(state.tick);
        scripts.push([scene.id, duration]);
        if (!transfers[checkpoint]) patrol.restore(t);
      }
    }),
    spyOn(scenes, "changeArea").mockImplementation((h, d, area, t, ...args) => {
      patrol.fade(t);
      pause(h, t, area.id);
      const result = changeArea(h, d, area, t, ...args);
      patrol.load(t);
      return result;
    }),
    spyOn(trips, "quickSave").mockImplementation((card, h, trip, ...args) => {
      const t = structuredClone(trip);
      pause(h, t, 0);
      const result = quickSave(card, h, t, ...args);
      patrol.check(t.random);
      expect(publicSeed(t), "public generator at save").toBe(publicEnd);
      return result;
    }),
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
    replay<T>(read: () => T) {
      replay = true;
      patrol.replay(true);
      try {
        return read();
      } finally {
        replay = false;
        patrol.replay(false);
      }
    },
    skip(value: boolean) {
      skipping = value;
    },
    timing: input,
    save(seat: Seat) {
      current = seat;
    },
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
      patrol.landed(lootEnd);
    },
    finish(expected: Observed, t: trips.Trip) {
      patrol.check(t.random);
      expect(publicSeed(t), "live public generator").toBe(publicEnd);
      expect(scripts, "script duration").toEqual(expected.scenes);
      if (!input) return;
      expect(transfers, "transfer frames and walking updates").toEqual(expected.transfers);
      patrol.finish(expected);
      expect(Bun.deepEquals(draws, expected.draws), "rule draws and callers").toBeTrue();
      expect([...ambientDraws, ...cameraDraws], "external draws").toEqual(expected.external);
      expect(battleEnd).toBe(expected.battle);

      expect(publicEnd).toBe(expected.public);
    },
    restore() {
      for (const hook of hooks) hook.mockRestore();
    },
  };
}
