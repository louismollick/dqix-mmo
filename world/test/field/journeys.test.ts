import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { Point } from "@dqix/rom/contact";
import { buttonYaw, step as stride } from "@dqix/rom/walk";
import { addPlayTime } from "../../src/clock.ts";
import { triggerArea } from "../../src/field/areas.ts";
import { placeLeader } from "../../src/field/collision.ts";
import { doorPrompt } from "../../src/field/doors.ts";
import { beginFight, leaveFight } from "../../src/field/fight.ts";
import type { Person } from "../../src/field/idle.ts";
import { reduce } from "../../src/field/map.ts";
import { appear } from "../../src/field/monsters.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { changeArea, enterScene, fieldStory, sceneStep, walkTrigger } from "../../src/field/scene.ts";
import {
  advanceTime,
  area,
  arrive,
  boundary,
  ground,
  quickSave,
  readPlaces,
  resumeField,
  type Trip,
} from "../../src/field/trip.ts";
import { Hero } from "../../src/hero.ts";
import { commands, required } from "../../src/records.ts";
import { importCard } from "../../src/save.ts";
import { facing } from "../../src/stage.ts";
import { counterStory, program } from "../kit/reference.ts";
import { restore } from "../restore.ts";

type Input = {
  start: string;
  seed: number;
  keys: number[];
  actors?: (Omit<Person, "waypoint"> & { placement?: Point; bounds?: number[] })[];
  monster?: Pick<Parameters<typeof appear>[0], "point" | "monster" | "group" | "yaw">;
};
type Observation = {
  poses: number[][];
  events: [number, number][];
  checks: [number, string][];
  cards: [number, string][];
  ladder: boolean;
};
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
const timing = (seed = 15) => ({
  random: { seed },
  field: { hi: 68, lo: 73 },
  clock: { index: 0, seconds: 5 },
  tick: 0,
  cooldown: 0,
  repel: null,
});

// Native queue ids, including the last update before a task is unlinked.
function taskId(trip: Trip, previous: number): number {
  switch (trip.pending?.kind) {
    case undefined:
      return 0;
    case "opening":
      return 33;
    case "summon":
      return trip.pending.delay ? 33 : 69;
    case "battle":
    case "contact":
      return 10;
    case "talk":
      return 5;
    case "breaking":
      return 21;
    case "reading":
      return 30;
    case "release":
      return previous;
    default:
      throw Error("Unexpected field task");
  }
}

function driver() {
  const p = program(),
    data = readPlaces(p.rom, p.modules),
    base = counterStory(p, "M03D0");
  function start(input: Input) {
    const card = Uint8Array.from(Buffer.from(input.start, "base64"));
    const hero = importCard(card).hero;
    const room = area(data, hero.map);
    // Patrol snapshots begin in a running room. The original loader already
    // resolved heights before the recorded approach was staged.
    const pos = required(hero.position ?? undefined);
    const trip = input.actors
      ? arrive(hero, data, room, timing(), { point: pos, yaw: pos.facing, entry: 0 })
      : resumeField(hero, data, room, timing(input.seed));
    for (const { placement, bounds, ...actor } of input.actors ?? []) {
      const local = trip.people.find((x) => x.npc === actor.npc);
      if (!local) continue;
      Object.assign(local.actor, structuredClone(actor));
      if (placement) local.placement.point = { ...placement };
      if (bounds) required(local.placement.trigger[0]).splice(0, 4, ...bounds);
    }
    if (input.actors) trip.random.seed = input.seed;
    if (input.monster)
      trip.monsters.push({
        ...appear({ ...structuredClone(input.monster), scale: 4096, node: 0 }),
        slot: 0,
        wall: null,
        state: 4,
      });
    return { hero, room, card, trip, story: fieldStory(data, room, base) };
  }
  function step(s: ReturnType<typeof start>, b: number, i: number) {
    const { hero, room, trip, story } = s;
    const input = { yaw: b & 240 ? reduce(buttonYaw(b)) : null, examine: !!(b & 1) };
    fieldStep(
      hero,
      data,
      room,
      trip,
      ground(hero, data, room, trip),
      input,
      { ticks: 2, ms: 33, trueMs: 33, stamp: i * 17500 },
      new Set(),
      { story, now },
    );
    switch (trip.pending?.kind) {
      case "door":
      case "container":
      case "book":
        sceneStep(hero, data, room, trip, story, { type: "interact" }, now);
    }
  }
  function play(input: Input, reload: boolean) {
    const s = start(input),
      gold = s.hero.gold;
    const poses: number[][] = [],
      events: [number, number][] = [],
      checks: [number, string][] = [],
      cards = new Map<number, Uint8Array>();
    let previous = 0;
    for (const [i, b] of input.keys.entries()) {
      const { hero, trip } = s;
      if ((i + 1) % 30 === 0) addPlayTime(hero, 1);
      advanceTime(hero, data, trip, 2, 33, true, 0);
      step(s, b, i);
      const { x, y, z, yaw } = trip.leader;
      poses.push([x, y, z, yaw]);
      const code = taskId(trip, previous);
      if (previous !== code) events.push([i, code]);
      previous = code;
      const controlled = boundary(trip, "solo").controlled;
      const check = [!!code, controlled, hero.gold !== gold, !!trip.broken.length, !!trip.doors.opened.length]
        .map(Number)
        .join("");
      if (check !== checks.at(-1)?.[1]) checks.push([i, check]);
      const result = quickSave(s.card, hero, trip, "solo");
      if (result.kind === "saved") cards.set(i, result.card);
      if (!controlled) expect(result.kind).not.toBe("saved");
      if (reload) {
        s.hero = Hero.read(hero.seal());
        s.trip = restore(trip);
      }
    }
    return { poses, events, checks, cards, ladder: !!s.trip.ladder.active };
  }
  return { start, step, play, data, main: required(p.modules.find((m) => m.name === "main")) };
}

const staged = process.env.DQIX_JOINED_TRIAL;
if (!staged || !process.env.DQIX_ROM || !process.env.DQIX_STORY_TRIAL) test.skip("field journeys", () => {});
else {
  const read = <T>(name: string): T =>
    JSON.parse(readFileSync(join(staged, "../joined-journeys-1", `${name}.json`), "utf8"));
  const inputs = read<Input[]>("trips.inputs"),
    observed = read<Observation[]>("trips.observed");
  const names = [
    "outdoor turn",
    "passing residents",
    "paired door",
    "pot",
    "moving shelf",
    "moving chest",
    "walking talk",
    "running door",
    "monster beside chest",
    "sign atop ladder",
    "person beside exit",
    "shelf and save",
    "moving pot",
  ];
  const { start, step, play, data, main } = driver();
  expect(inputs.length).toBe(names.length);
  expect(observed.length).toBe(names.length);
  for (const [index, name] of names.entries())
    test(`${name} against the original field queue and quick saves`, () => {
      const input = required(inputs[index]),
        expected = required(observed[index]);
      for (const reload of [false, true]) {
        const { cards, ...actual } = play(input, reload);
        const { cards: checkpoints, ...reference } = expected;
        expect(actual).toEqual(reference);
        for (const [i, card] of checkpoints)
          expect(Buffer.compare(required(cards.get(i)), Buffer.from(card, "base64"))).toBe(0);
      }
    });
  const turns = (part: string) =>
    readFileSync(join(staged, "../joined-turns-1", `turns.${part}.json`), "utf8");
  const routes: (Input & { after: number[] })[] = JSON.parse(turns("inputs"));
  const references: (Pick<Observation, "poses" | "events" | "cards"> & {
    checks: boolean[];
    coldPoses: [number[], boolean][];
  })[] = JSON.parse(turns("observed"));
  for (const [index, name] of ["door", "pot", "shelf"].entries())
    test(`turn with A after a ${name} and cold reload`, () => {
      const input = required(routes[index]),
        expected = required(references[index]);
      const s = start(input),
        bit = 0x777;
      const { x, y, z } = s.trip.leader;
      s.trip.areas = [
        triggerArea({
          type: "triggerArea",
          id: 40,
          angle: 0,
          bounds: [x + 4096, y + 4096, z + 4096, x - 4096, y - 4096, z - 4096],
        }),
      ];
      s.hero.flags.set(bit, false);
      s.story.rows.unshift({
        row: 1,
        min: 0,
        max: 999999,
        map: s.hero.map,
        kind: 2,
        ...commands([(7 << 16) | 40, (100 << 16) | bit]),
      });
      const events: [number, number][] = [];
      let previous = 0;
      const pose = (t: Trip) => [t.leader.x, t.leader.y, t.leader.z, t.leader.yaw];
      let last: Uint8Array | undefined;
      for (const [i, b] of input.keys.entries()) {
        if ((i + 1) % 30 === 0) addPlayTime(s.hero, 1);
        advanceTime(s.hero, data, s.trip, 2, 33, true, 0);
        step(s, b, i);
        const code = taskId(s.trip, previous);
        if (previous !== code) events.push([i, code]);
        previous = code;
        expect(pose(s.trip)).toEqual(required(expected.poses[i]));
        expect(s.hero.flags.has(bit)).toBe(required(expected.checks[i]));
        const save = quickSave(s.card, s.hero, s.trip, "solo");
        const target = expected.cards.find(([n]) => i === n);
        expect(save.kind === "saved").toBe(!!target);
        if (save.kind === "saved") {
          last = save.card;
          expect(Buffer.compare(last, Buffer.from(required(target)[1], "base64"))).toBe(0);
        }
        s.trip = restore(s.trip);
        s.hero = Hero.read(s.hero.seal());
      }
      expect(events).toEqual(expected.events);
      const cold = start({ start: Buffer.from(required(last)).toString("base64"), keys: [], seed: 15 });
      for (const [i, b] of input.after.entries()) {
        step(cold, b, i);
        expect([pose(cold.trip), !!cold.trip.pending]).toEqual(required(expected.coldPoses[i]));
        cold.trip = restore(cold.trip);
      }
    });
  for (const index of [2, 3])
    test(`${required(names[index])} stays used after loading the original final save`, () => {
      const [, card] = required(required(observed[index]).cards.at(-1));
      const s = start({ start: card, keys: [], seed: 15 });
      expect(index === 2 ? s.trip.doors.opened.length : s.trip.broken.length).toBeGreaterThan(0);
      fieldStep(
        s.hero,
        data,
        s.room,
        s.trip,
        ground(s.hero, data, s.room, s.trip),
        { yaw: null, examine: true },
        { ticks: 2, ms: 33, trueMs: 33, stamp: 17500 },
        new Set(),
        { story: s.story, now },
      );
      expect(s.trip.pending?.kind).not.toBe(index === 2 ? "door" : "container");
    });
  test("hiding a nested placement removes only its collision under the shared map root", () => {
    const { hero, story } = start(required(inputs[2]));
    const room = area(data, 2100);
    const hide = { row: 1, min: 0, max: 999999, map: room.id, kind: 20, ...commands([149 << 16, 5 << 16]) };
    const travel = { type: "travel" as const, map: room.id, entry: 0, mode: 0 };
    const before = ground(hero, data, room, arrive(hero, data, room, timing()));
    const { trip } = enterScene(hero, data, room, timing(), { ...story, rows: [hide] }, travel, now);
    expect(ground(hero, data, room, restore(trip)).blocks).toHaveLength(before.blocks.length - 1);
    expect(trip.doors.opened).toHaveLength(0);
  });
  for (const side of [-1, 1])
    test(`a double door under a shared map root opens from side ${side} and stays passable`, () => {
      const { hero, card, story: base } = start(required(inputs[2]));
      hero.map = 2100;
      const room = area(data, hero.map);
      const door = required(room.layout.features.find((f) => f.data.type === "door" && !f.data.destination));
      const point = { ...door.center, z: door.center.z + side * door.size.z };
      const buttons = side > 0 ? 64 : 128;
      const trip = arrive(hero, data, room, timing(), { point, yaw: reduce(buttonYaw(buttons)), entry: 0 });
      const s = { hero, card, room, trip, story: fieldStory(data, room, base) };
      const closed = ground(hero, data, room, trip);
      Object.assign(trip.leader, required(placeLeader(closed, point, trip.leader.yaw)));
      let blocked = trip.leader;
      for (let i = 0; i < 32; i++) blocked = stride(blocked, buttons, closed, []);
      expect(side * (blocked.z - door.center.z)).toBeGreaterThan(0);

      for (let i = 0; i < 32 && !trip.doors.opened.length; i++) step(s, buttons, i);
      expect(trip.doors.opened).toHaveLength(2);
      expect(ground(hero, data, room, trip).blocks).toHaveLength(closed.blocks.length - 2);
      const save = quickSave(card, hero, trip, "solo");
      if (save.kind !== "saved") throw Error("Door could not be saved");
      const cold = importCard(save.card).hero;
      for (const resumed of [
        { ...s, trip: restore(trip) },
        { ...s, hero: cold, trip: resumeField(cold, data, room, timing()) },
      ]) {
        for (let i = 0; i < 32; i++) step(resumed, buttons, i);
        expect(side * (resumed.trip.leader.z - door.center.z)).toBeLessThan(-door.half.z);
      }
    });
  test("a locked double door replaces the queued talk before selecting text", () => {
    const { hero, story: base } = start(required(inputs[2]));
    hero.map = 9000;
    hero.story = { ...hero.story, chapter: 6, step: 4, subStep: 1 };
    hero.flags.set(52, false);
    const room = area(data, hero.map),
      story = fieldStory(data, room, base),
      door = required(room.layout.features.find((f) => f.data.type === "door"));
    const trip = arrive(hero, data, room, timing(), {
      point: door.center,
      yaw: reduce(door.facing + 12868),
      entry: 0,
    });
    trip.doors.pushes = 3;
    const { targets, open } = doorPrompt(room.layout, trip.doors, trip.leader, trip.leader.yaw);
    expect(open).toBe(true);
    expect(targets).toHaveLength(2);
    trip.pending = { kind: "door", targets };
    const saved = restore(trip);
    const result = sceneStep(hero, data, room, saved, story, { type: "interact" }, now);
    expect(result.events.map((e) => e.kind)).toEqual(["lockedDoor", "lockedDoor"]);
    expect(result.effects.filter((e) => e.type === "message")).toHaveLength(2);
    expect(restore(saved).scene.type).toBe("dialogue");
    expect(saved.doors.opened).toHaveLength(0);
    expect(saved.doors.pushes).toBe(0);
    expect(hero.flags.has(52)).toBe(false);
  });
  for (const path of ["arrival", "area", "battle", "service"])
    test(`turn toward the speaker on ${path} dialogue`, () => {
      const input = required(inputs[6]);
      const s = start(input);
      for (const [i, b] of input.keys.entries()) step(s, b, i);
      const { hero, room, story, trip } = s;
      if (trip.pending?.kind !== "talk") throw Error("No speaker");
      const { npc, key } = trip.pending;
      trip.pending = null;
      const kind = path === "arrival" ? 3 : path === "area" ? 2 : 15;
      story.rows = [
        { row: 1, min: 0, max: 999999, map: hero.map, kind, ...commands([(118 << 16) | npc, key << 16]) },
      ];
      const { x, y, z } = trip.leader;
      trip.leader.target = trip.leader.yaw = 123;
      hero.setPosition({ x, y, z, facing: 123 });
      if (path === "arrival") {
        trip.scene = { type: "travel", map: hero.map, entry: 0, mode: 0, position: [x, y, z], facing: 123 };
        changeArea(hero, data, room, trip, story, now);
      } else {
        const actor = required(trip.people.find((person) => person.npc === npc)).actor;
        actor.point = { x: x - 4096, y, z: z + 4096 };
        if (path === "area") walkTrigger(hero, data, room, trip, story, now, { kind: "enter", area: 12 });
        if (path === "battle") {
          trip.scene = { type: "battle", script: 1 };
          sceneStep(
            hero,
            data,
            room,
            trip,
            story,
            { type: "battleResult", result: { outcome: "victory", script: 1, turns: 1, lead: 1 } },
            now,
          );
        }
        if (path === "service") {
          trip.scene = { type: "service", name: "onlineShop", args: [], farewell: { npc, key } };
          sceneStep(hero, data, room, trip, story, { type: "return", service: "onlineShop" }, now);
        }
      }
      const saved = restore(trip);
      expect(saved.scene.type).toBe("dialogue");
      const point = required(saved.people.find((person) => person.npc === npc)).actor.point;
      const yaw = facing(point.x - x, point.z - z);
      expect(yaw).not.toBe(123);
      expect([saved.leader.yaw, saved.leader.target, Hero.read(hero.seal()).position?.facing]).toEqual([
        yaw,
        yaw,
        yaw,
      ]);
    });
  test("a message can leave the speaker facing away", () => {
    const input = required(inputs[6]);
    const s = start(input);
    for (const [i, b] of input.keys.entries()) step(s, b, i);
    const { hero, room, story, trip } = s;
    if (trip.pending?.kind !== "talk") throw Error("No speaker");
    const { npc, key } = trip.pending;
    trip.pending = null;
    const { x, y, z } = trip.leader;
    const actor = required(trip.people.find((person) => person.npc === npc)).actor;
    actor.point = { x: x - 4096, y, z: z + 4096 };
    actor.yaw = 0;
    trip.scene = { type: "service", name: "onlineShop", args: [], farewell: { npc, key } };
    const speak = () => {
      const state = restore(trip);
      const result = sceneStep(
        Hero.read(hero.seal()),
        data,
        room,
        state,
        story,
        { type: "return", service: "onlineShop" },
        now,
      );
      const message = result.effects.find((e) => e.type === "message");
      if (message?.type !== "message") throw Error("No message");
      const start = message.offset;
      return { start, yaw: required(state.people.find((person) => person.npc === npc)).actor.yaw };
    };
    const { start: offset, yaw } = speak();
    expect(yaw).toBe(facing(4096, -4096) & ~255);
    const file = story.talk(npc, hero.story.chapter);
    const bytes = new Uint8Array(file.buffer, file.byteOffset, file.byteLength).slice();
    const prefix = 0x20f0934 - main.base;
    bytes.set(main.bytes.subarray(prefix, prefix + 8), offset);
    story.talk = () => new DataView(bytes.buffer);
    expect(speak().yaw).toBe(0);
  });
  test("post-battle protection prevents an immediate repeat contact", () => {
    const input = required(inputs[8]),
      s = start(input);
    s.trip.pending = { kind: "battle", slot: null };
    leaveFight(s.trip, "4400000049", {
      kind: "cleared",
      seed: input.seed,
      elapsedTicks: 0,
      geom: ground(s.hero, data, s.room, s.trip),
    });
    s.trip = restore(s.trip);
    step(s, required(input.keys[0]), 0);
    expect(s.trip.pending?.kind).toBe("opening");
  });
  test("a chest ambush keeps control until battle settlement", () => {
    const input = read<Input>("ambush.inputs");
    const s = start(input);
    const held: boolean[] = [],
      tasks: [number, number][] = [];
    let previous = 0;
    for (const [i, b] of input.keys.entries()) {
      step(s, b, i);
      expect(quickSave(s.card, s.hero, s.trip, "solo").kind).not.toBe("saved");
      held.push(!boundary(s.trip, "solo").controlled);
      const code = taskId(s.trip, previous);
      if (previous !== code) tasks.push([i, code]);
      previous = code;
      s.trip = restore(s.trip);
      s.hero = Hero.read(s.hero.seal());
    }
    // The recording stops when the field monster's entrance animation finishes.
    const { hit, seeds } = beginFight(s.hero, data, s.trip, 1n);
    tasks.push([input.keys.length - 1, taskId(s.trip, previous)]);
    const expected = read<{ held: boolean[]; tasks: [number, number][]; nativeId: number; group: number }>(
      "ambush.observed",
    );
    expect({ held, tasks, nativeId: hit.lead, group: hit.origin }).toEqual(expected);
    s.trip = restore(s.trip);
    expect(quickSave(s.card, s.hero, s.trip, "solo").kind).not.toBe("saved");
    leaveFight(s.trip, seeds.public, {
      kind: "cleared",
      seed: seeds.field,
      elapsedTicks: 0,
      geom: ground(s.hero, data, s.room, s.trip),
    });
    expect(boundary(s.trip, "solo").controlled).toBe(true);
  });
}
