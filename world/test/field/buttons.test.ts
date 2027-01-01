import { expect, test } from "bun:test";
import { readdirSync, readFileSync } from "node:fs";
import { join, resolve } from "node:path";
import { rules } from "../../src/battle/tables.ts";
import { addPlayTime } from "../../src/clock.ts";
import { formation, leaveFight } from "../../src/field/fight.ts";
import type { Person } from "../../src/field/idle.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { fieldStory, sceneStep } from "../../src/field/scene.ts";
import {
  advanceTime,
  area,
  boundary,
  fieldButtons,
  ground,
  quickSave,
  readPlaces,
  resumeField,
  savedRoom,
  type Trip,
} from "../../src/field/trip.ts";
import { generation } from "../../src/grotto/generate.ts";
import { bossStairs, resume } from "../../src/grotto/visit.ts";
import { Hero } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
import { importCard } from "../../src/save.ts";
import { readShops } from "../../src/shop.ts";
import { counterStory, program } from "../kit/reference.ts";
import { deep, restore } from "../restore.ts";
import { buttons } from "./buttons.ts";

type Leg = Pick<Trip, "wings" | "clock" | "areas" | "currentArea" | "node" | "spawnMs"> & {
  after?: {
    seed: number;
    publicSeed: string;
    elapsedTicks: number;
    frames: [buttons: number, yaw: number, ms: number, trueMs: number, ticks: number][];
  };
  random: number;
  actors: Omit<Person, "waypoint">[];
  boss?: [number, number, number, number];
  frames: [
    yaw: number,
    ms: number,
    trueMs: number,
    ticks: number,
    eyeX: number,
    eyeZ: number,
    seconds: number,
  ][];
  boot?: { elapsed: number; prior: [number, number][]; warm: number[] };
};
type Input = { start: string; legs: Leg[] } & ({ keys: number[] } | { seed: number; route: number });
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
const timing = () => ({
  random: { seed: 15 },
  field: { hi: 68, lo: 73 },
  clock: { index: 0, seconds: 60 },
  tick: 0,
  cooldown: 0,
  repel: null,
});
const encode = (card: Uint8Array) => Buffer.from(card).toString("base64");

function prompt(t: Trip) {
  const p = t.prompt;
  if (!p) return [15, 18, -1];
  switch (p.kind) {
    case "talk": {
      const icon = { talk: 2, visit: 2, read: 3, inspect: 4 }[p.icon];
      return [0, icon, icon === 2 ? p.npc : -1];
    }
    case "container": {
      const { kind } = required(t.loot[p.index]);
      return [kind === "pot" || kind === "barrel" ? 5 : 2, 4, -1];
    }
    case "door":
      return [4, 3, -1];
    case "book":
      return [6, 3, -1];
    case "cupboard":
      return [7, 4, -1];
    default:
      throw Error("Unhandled prompt");
  }
}

function roaming(t: Trip) {
  return t.monsters.map((m) => [m.slot, m.monster, m.group, m.point.x, m.point.y, m.point.z, m.yaw, m.state]);
}

function driver() {
  const p = program(),
    data = readPlaces(p.rom, p.modules),
    base = counterStory(p, "M03D0");
  const code = new WebAssembly.Module(readFileSync(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = generation(p.rom, code),
    battle = rules(
      p.rom,
      code,
      JSON.parse(readFileSync(new URL("../../build/rules.json", import.meta.url), "utf8")),
    );
  const shops = readShops(p.rom, battle.hero);
  const owned = new Set<number>();
  function open(hero: Hero) {
    // Only consult the generated map here. A live controller snapshot
    // has already received its placement push.
    const grotto = hero.map >= 40001 && hero.map <= 41505 ? resume(lib, Hero.read(hero.seal())) : null;
    const boss = grotto?.area.kind === "boss" ? grotto.area : null;
    const room = area(data, hero.map, boss?.asset);
    if (boss && grotto && grotto.visit.number > 1) room.layout.exits.push(bossStairs(grotto.visit));
    return { room, boss };
  }
  // Boot a new room from the actual card written by the preceding leg.
  // The gathering clock starts before the first controllable update.
  function boot(card: Uint8Array, input: NonNullable<Leg["boot"]>) {
    const hero = importCard(card).hero,
      { room } = open(hero);
    const trip = resumeField(hero, data, room, timing());
    addPlayTime(hero, input.elapsed);
    for (const [ticks, ms] of input.prior) advanceTime(hero, data, trip, ticks, ms, true, 0);
    const geom = ground(hero, data, room, trip);
    for (const [i, ms] of input.warm.entries())
      fieldStep(
        hero,
        data,
        room,
        trip,
        geom,
        { yaw: null },
        { ms, ticks: 2, trueMs: ms, stamp: i * 17500 },
        owned,
      );
    const saved = quickSave(card, hero, trip, "solo");
    if (saved.kind !== "saved") throw Error("Cannot save after loading");
    return saved.card;
  }
  function walk(card: Uint8Array, input: Leg, keys: number[], reconnect: boolean) {
    let hero = importCard(card).hero;
    const { room, boss } = open(hero),
      story = fieldStory(data, room, base);
    // Begin at a live controller boundary. Restore patrols and the generator
    // after scenery placement, without applying the cold-load pushes twice.
    let t = savedRoom(hero, data, room, timing());
    for (const actor of input.actors) {
      const local = t.people.find((p) => p.npc === actor.npc);
      if (local) Object.assign(local.actor, structuredClone(actor));
    }
    t.areas = structuredClone(input.areas);
    t.currentArea = input.currentArea;
    t.clock = { ...input.clock };
    t.random.seed = input.random;
    t.wings = input.wings;
    t.node = input.node;
    t.spawnMs = input.spawnMs;
    let geom = ground(hero, data, room, t);
    let previous = 0,
      seconds = 0,
      checkpoint = -1,
      final = card,
      detail: number[] | null = null;
    const rows = [];
    for (const [i, [yaw, ms, trueMs, ticks, x, z, elapsed]] of input.frames.entries()) {
      const pad = fieldButtons(required(keys[i]), keys[i - 1] ?? 0, yaw, { eye: { x, z }, leader: t.leader });
      if (elapsed > seconds) addPlayTime(hero, elapsed - seconds);
      seconds = elapsed;
      advanceTime(hero, data, t, ticks, ms, true, 0);
      fieldStep(hero, data, room, t, geom, pad, { ticks, ms, trueMs, stamp: i * 17500 }, owned, {
        story,
        now,
      });
      // The controller hands off the completed stride. Starting dialogue
      // turns to the speaker after the queued task has taken ownership.
      let pose = [t.leader.x, t.leader.y, t.leader.z, t.leader.yaw];
      const door = t.pending?.kind === "door";
      if (door || t.pending?.kind === "book" || t.pending?.kind === "container") {
        sceneStep(hero, data, room, t, story, { type: "interact" }, now);
        if (door) {
          geom = ground(hero, data, room, t);
          if (t.scene.type === "field") pose = [t.leader.x, t.leader.y, t.leader.z, t.leader.yaw];
        }
      }
      const monsters = roaming(t);
      if (boss && !boss.defeated) monsters.push([0, boss.monster, -1, ...required(input.boss), 1]);
      let task = 0,
        menu = 0,
        gesture = -1;
      const pending = t.pending;
      switch (pending?.kind) {
        case undefined:
          break;
        case "breaking":
          task = 21;
          break;
        case "opening":
          task = 33;
          break;
        case "reading":
          task = 30;
          break;
        case "release":
          task = previous;
          break;
        case "gesture":
          gesture = pending.slot;
          detail = [gesture];
          break;
        case "menu":
          menu = pending.menu === "field" ? 1 : 2;
          task = menu === 1 ? 12 : 45;
          detail = pending.menu === "field" ? [pending.cursor, pending.misc, +pending.saved] : [];
          break;
        case "cupboard":
          task = 13;
          break;
        case "talk":
          task = 5;
          detail = [pending.npc, pending.key];
          sceneStep(hero, data, room, t, story, { type: "interact" }, now);
          break;
        case "travel": {
          const a = pending.arrival;
          task = door ? 6 : 3;
          detail = [a.map, a.point.x, a.point.y, a.point.z, a.yaw];
          break;
        }
        case "contact":
          task = 10;
          detail = [pending.slot + 112, formation(hero, data, t, battle, 1234n).surprise];
          break;
        default:
          throw Error("Unhandled task");
      }
      if (t.scene.type === "event") {
        task = 4;
        detail = [t.scene.id];
      }
      if (t.scene.type === "service" && t.scene.counter) {
        detail = [t.scene.counter.npc, t.scene.counter.key];
        if (t.scene.name === "shop") {
          const shop = required(shops.get(required(t.scene.args[0])));
          detail.push(18, shop.id, shop.percent, shop.kind, shop.stock.size, ...shop.stock.keys());
        }
      }
      if (t.scene.type === "dialogue") {
        task = 5;
        detail = [t.scene.npc, t.scene.key];
      }
      const controlled = boundary(t, "solo").controlled;
      rows.push({
        place: t.place.id,
        pose,
        monsters,
        prompt: prompt(t),
        task,
        menu,
        travel: t.scene.type === "travel",
        stance: !!t.gesture,
        gesture,
        controlled,
        area: t.currentArea,
      });
      if (reconnect && (i % 30 === 0 || task !== previous || i === input.frames.length - 1 || gesture >= 0)) {
        hero = Hero.read(hero.seal());
        t = restore(t);
        geom = ground(hero, data, room, t);
      }
      previous = task;
      if (
        gesture >= 0 ||
        (task !== 0 && task !== 21 && task !== 30 && task !== 33) ||
        t.scene.type === "travel"
      )
        break;
      if (controlled) {
        const saved = quickSave(card, hero, t, "solo");
        if (saved.kind === "saved") {
          checkpoint = i;
          final = saved.card;
          if (i >= 299) break;
        }
      }
    }
    const after = [];
    if (input.after) {
      // Combat owns the two generators until teardown. Resume with its
      // output and the reload clock, before the first idle field update.
      if (reconnect) t = restore(t);
      const { publicSeed, seed, elapsedTicks, frames } = input.after;
      leaveFight(t, publicSeed, { kind: "cleared", seed, elapsedTicks, geom });
      const snapshot = () => ({
        pose: [t.leader.x, t.leader.y, t.leader.z, t.leader.yaw],
        mob: roaming(t),
        cooldown: t.cooldown,
        spawn: t.spawnMs,
        seed: t.random.seed,
        public: ((BigInt(t.field.hi) << 32n) | BigInt(t.field.lo)).toString(16),
      });
      after.push(snapshot());
      for (const [i, [key, yaw, ms, trueMs, ticks]] of frames.entries()) {
        if (reconnect && i % 30 === 0) t = restore(t);
        const pad = fieldButtons(key, frames[i - 1]?.[0] ?? 0, yaw);
        advanceTime(hero, data, t, ticks, ms, true, 0);
        fieldStep(hero, data, room, t, geom, pad, { ticks, ms, trueMs, stamp: i * 17500 }, owned, {
          story,
          now,
        });
        after.push(snapshot());
      }
    }
    return { final, rows, detail, checkpoint, after };
  }
  return function run(input: Input, reconnect: boolean) {
    let card: Uint8Array = Buffer.from(input.start, "base64"),
      keys = "keys" in input ? input.keys : buttons(input.seed, input.route);
    return input.legs.map((leg) => {
      if (leg.boot) card = boot(card, leg.boot);
      const reload = leg.boot ? encode(card) : null;
      const { final, ...record } = walk(card, leg, keys, reconnect);
      keys = keys.slice(record.rows.length);
      card = final;
      return { ...record, reload, final: encode(final) };
    });
  };
}
const root = process.env.DQIX_JOINED_TRIAL;
test.skipIf(!root || !process.env.DQIX_ROM)(
  "field buttons, queued actions and cold reloads match the original",
  () => {
    const dir = join(required(root), "../joined-random-3");
    const run = driver();
    const files = readdirSync(dir)
      .filter((name) => name.endsWith(".json"))
      .sort();
    const returns = join(required(root), "../joined-return-1");
    files.push(join(returns, "win.json"), join(returns, "escape.json"));
    const walks = files.filter((name) => name.startsWith("walk-"));
    expect(walks.length).toBeGreaterThanOrEqual(60);
    for (const file of files) {
      // The short regressions always run. The ordinary sample covers
      // every location once, rotating through the recorded seeds.
      const index = walks.indexOf(file);
      if (!deep && index >= 0 && Math.floor(index / 20) !== (index % 20) % (walks.length / 20)) continue;
      const { input, expected }: { input: Input; expected: ReturnType<typeof run> } = JSON.parse(
        readFileSync(resolve(dir, file), "utf8"),
      );
      for (const reconnect of [false, true]) {
        const actual = run(input, reconnect);
        expect(actual.length, file).toBe(expected.length);
        for (const [i, leg] of expected.entries()) {
          const result = required(actual[i]);
          expect(result.rows.length, file).toBe(leg.rows.length);
          for (const [j, row] of leg.rows.entries()) expect(result.rows[j], `${file} step ${j}`).toEqual(row);
          expect(result.after.length, file).toBe(leg.after?.length ?? 0);
          for (const [j, row] of (leg.after ?? []).entries())
            expect(result.after[j], `${file} return ${j}`).toEqual(row);
          expect(result.detail, file).toEqual(leg.detail);
          expect(result.checkpoint, file).toBe(leg.checkpoint);
          expect(result.reload === leg.reload, `${file} reload`).toBeTrue();
          expect(result.final === leg.final, `${file} card`).toBeTrue();
        }
      }
    }
  },
  deep ? 120000 : 5000,
);
