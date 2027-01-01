import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { rules } from "../../src/battle/tables.ts";
import { calendar, counters } from "../../src/counters.ts";
import { doorPrompt } from "../../src/field/doors.ts";
import { changeArea, enterScene, sceneStep } from "../../src/field/scene.ts";
import { area, arrive, quickSave, readPlaces, resumeField } from "../../src/field/trip.ts";
import { Hero } from "../../src/hero.ts";
import { enterMap } from "../../src/progress.ts";
import { type Command, records, required } from "../../src/records.ts";
import { alone } from "../../src/room.ts";
import { importCard } from "../../src/save.ts";
import { act } from "../../src/story.ts";
import { counterStory, program } from "../kit/reference.ts";
import { restore } from "../restore.ts";

const save = process.env.DQIX_BASE_SAVE;
if (!save || !process.env.DQIX_ROM || !process.env.DQIX_STORY_TRIAL)
  test.skip("chapter four field triggers", () => {});
else {
  const p = program(),
    data = readPlaces(p.rom, p.modules);
  const lib = rules(
    p.rom,
    new WebAssembly.Module(readFileSync(new URL("../../build/rules.wasm", import.meta.url))),
    JSON.parse(readFileSync(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  const desks = counters(data, lib, counterStory(p, "M03D0"));
  const base = readFileSync(save);
  const now = calendar(0);
  function setup(map: number, step: number, subStep: number, progress: number) {
    const { hero } = importCard(base);
    hero.quick = true;
    hero.story = { chapter: 4, step, subStep, progress };
    const room = area(data, map);
    const group = { size: hero.order.length, visiting: false };
    const story = desks.script(room, { home: null, trip: null }, group);
    const state = {
      random: { seed: 15 },
      field: { hi: 68, lo: 73 },
      clock: { index: 1, seconds: 37 },
      tick: 23,
      cooldown: 1,
      repel: null,
    };
    const enter = (h: Hero) =>
      enterScene(h, data, room, state, story, { type: "travel", map, entry: 0, mode: 0 }, now).trip;
    return { hero, room, group, story, state, enter };
  }

  test("an event enters its map before changing the selected story and restarting there", () => {
    const { hero, room, group, state } = setup(5102, 7, 3, 38);
    const id = 25500;
    hero.flags.set(1496, false);
    hero.map = room.id;
    hero.storyRecords.fill(0x5a, 3, 28);
    const before = hero.storyRecords.slice();
    const trip = arrive(hero, data, room, state);
    trip.scene = { type: "event", id };
    const seat = required(alone("a", hero.seal(), trip).seats[0]);
    const destination = area(data, 4510);
    const story = desks.script(destination, seat, group, trip);
    desks.progress(seat, hero, trip, room, 33, group);
    expect(trip.scene).toMatchObject({ type: "travel", map: destination.id, event: id });
    expect(hero.storyRecords).toEqual(before);
    changeArea(hero, data, destination, trip, story, now);
    expect(trip.scene).toMatchObject({ type: "event", id });
    expect(hero.storyRecords).toEqual(before);

    desks.progress(seat, hero, trip, destination, 66, group);
    expect(trip.scene).toMatchObject({ type: "travel", map: destination.id, event: id });
    expect(seat.showing).toBeUndefined();
    const expected = { chapter: 5, step: 1, subStep: 3, progress: 38 };
    expect(hero.story).toEqual(expected);
    before.set([expected.chapter, expected.step]);
    expect(hero.storyRecords).toEqual(before);
    const resumed = Hero.read(hero.seal());
    const next = restore(trip);
    changeArea(resumed, data, destination, next, desks.script(destination, seat, group, next), now);
    desks.progress(seat, resumed, next, destination, 99, group);
    expect(next.scene).toMatchObject({ type: "event", id });
    expect(seat.showing).toBeDefined();
    expect(resumed.story).toEqual(expected);
    expect(resumed.storyRecords).toEqual(before);
  });

  test("a station departure keeps its queued event through transfer and starts it once", () => {
    const { hero, room, group, state, story } = setup(6401, 8, 1, 93);
    hero.map = room.id;
    hero.story = { ...hero.story, chapter: 10 };
    for (let flag = 4; flag <= 10; flag++) hero.flags.set(flag);
    hero.setTrainStop(2, false);
    const trip = arrive(hero, data, room, state);
    trip.scene = { type: "service", name: "starflight", args: [0, 1, 2] };
    const departure = sceneStep(hero, data, room, trip, story, { type: "station", stop: 1 }, now).scene;
    if (departure.type !== "event" || !departure.nextEvent) throw Error("Missing queued event");
    const seat = required(alone("a", hero.seal(), trip).seats[0]);
    desks.progress(seat, hero, trip, room, 33, group);
    const next = restore(trip);
    const travel = next.scene;
    if (travel.type !== "travel") throw Error("Missing departure transfer");
    const destination = area(data, travel.map);
    changeArea(hero, data, destination, next, desks.script(destination, seat, group, next), now);
    expect(next.scene).toMatchObject(departure);
    for (let frame = 2; frame <= 600; frame++) {
      desks.progress(seat, hero, next, destination, frame * 33, group);
      if (!seat.showing) break;
    }
    expect(next.scene).toEqual({ type: "event", id: departure.nextEvent });
  });

  test("the helm checks the guest before redirecting the host from the realm", () => {
    const { hero, room, story, state } = setup(5900, 4, 2, 68);
    hero.map = room.id;
    hero.sailTo({ x: 12345, y: 0, z: -98765 }, 4321);
    const ship = hero.ship;
    const before = hero.seal();
    function depart(party: "host" | "guest", realm: number, code = 164) {
      const h = Hero.read(before);
      h.realm = realm;
      const trip = arrive(h, data, room, restore(state));
      trip.scene = { type: "event", id: 1 };
      const actions = [{ code, value: 0, extra: [] }];
      const row = { row: 1, map: room.id, min: 0, max: 99999, kind: 11, conditions: [], actions };
      const script = { ...story, rows: [row], field: { ...story.field, party, partySize: 2 } };
      sceneStep(h, data, room, trip, script, { type: "finish", event: 1 }, now);
      expect(h.ship).toEqual(ship);
      expect(trip.scene).toMatchObject({ type: "field" });
      return { h, trip, script };
    }
    const { h, trip, script } = depart("guest", 5);
    expect(h.realm).toBe(5);
    expect(trip.pending).toEqual({ kind: "guestHelm" });
    sceneStep(h, data, room, trip, script, { type: "reply", choice: "continue" }, now);
    expect(trip.pending).toBeNull();

    const redirect = depart("host", 5);
    expect(redirect.h.realm).toBe(7);
    expect(redirect.trip.pending).toMatchObject({ kind: "travel", arrival: { map: 0x10d0 } });
    const sail = depart("host", 4);
    expect(sail.h.realm).toBe(4);
    expect(sail.trip.pending).toMatchObject({
      kind: "travel",
      arrival: { map: 10000, point: ship.point, yaw: ship.yaw },
    });
    // The other vehicle queues the same task in a different mode.
    expect(depart("host", 4, 221).trip.pending).toBeNull();
  });

  test("an entry trigger lands at its listed return point after a reopen", () => {
    const { hero, room, story, group, enter } = setup(2000, 8, 1, 77);
    hero.map = 2002;
    hero.story = { ...hero.story, chapter: 10 };
    hero.flags.set(15, false);
    const id = 0x7079;
    const trip = restore(enter(hero));
    expect(trip.scene).toMatchObject({ type: "event", id });
    const seat = required(alone("a", hero.seal(), trip).seats[0]);
    for (let frame = 1; frame <= 600 && trip.scene.type === "event"; frame++) {
      desks.progress(seat, hero, trip, room, frame * 33, group);
      if (seat.showing?.page)
        desks.respond(seat, room, { kind: "reply", choice: "continue" }, frame * 33, group);
    }
    expect(trip.scene.type).toBe("field");
    const list = required(story.eventList?.(id));
    const args = required(Array.from(records(list)).find((r) => r.op === 102 && r.args[5] === id)).args;
    const values = new Float32Array(Int32Array.from(args.slice(12, 16)).buffer);
    const fixed = (i: number) => Math.trunc(required(values[i]) * 4096);
    const [x, y, z, facing] = [fixed(0), fixed(1), fixed(2), fixed(3)] as const;
    expect(trip.leader).toMatchObject({ x, y, z, yaw: facing, target: facing });
    expect(Hero.read(hero.seal()).position).toEqual({ x, y, z, facing });
  });

  test("the first voyage places the party on the ship before control and an immediate quick save", () => {
    const { hero, room, group, state } = setup(1900, 4, 2, 68);
    hero.story = { ...hero.story, chapter: 9 };
    hero.map = room.id;
    hero.atSea = false;
    const ship = { ...hero.ship, atSea: true };
    const trip = arrive(hero, data, room, state);
    trip.scene = { type: "event", id: 0x7017 };
    const seat = required(alone("a", hero.seal(), trip).seats[0]);
    desks.progress(seat, hero, trip, room, 33, group);
    const sea = area(data, 10000);
    changeArea(hero, data, sea, trip, desks.script(sea, seat, group, trip), now);
    expect(trip.scene).toMatchObject({ type: "event", id: 0x7017 });
    expect(hero.ship).toEqual(ship);
    expect(hero.position).toMatchObject(ship.point);
    for (const member of trip.companions) expect(member.pose).toMatchObject(ship.point);
    for (let frame = 2; frame <= 600 && trip.scene.type === "event"; frame++) {
      desks.progress(seat, hero, trip, sea, frame * 33, group);
      if (seat.showing?.page)
        desks.respond(seat, sea, { kind: "reply", choice: "continue" }, frame * 33, group);
    }
    expect(trip.scene).toMatchObject({ type: "field" });
    expect(trip.leader).toMatchObject(ship.point);
    const save = quickSave(base, hero, restore(trip), "solo");
    if (save.kind !== "saved") throw Error(save.reason);
    const saved = required(importCard(save.card).quick ?? undefined);
    expect(saved.position).toMatchObject(ship.point);
    expect(saved.ship).toEqual(ship);
    const cold = resumeField(saved, data, sea, state);
    expect(cold.leader).toMatchObject(ship.point);
    expect(cold.ship?.pose).toMatchObject(ship.point);
  });

  test("the passenger liner and guests leave the player's ship moored", () => {
    const { hero, room, story, state } = setup(10000, 4, 2, 68);
    hero.atSea = false;
    const before = hero.ship;
    const travel = { type: "travel" as const, map: room.id, entry: 0, mode: 0 };
    enterScene(hero, data, room, state, story, { ...travel, event: 0x25f1 }, now);
    expect(hero.ship).toEqual(before);
    enterScene(hero, data, room, state, { ...story, field: { party: "guest" } }, travel, now);
    expect(hero.ship).toEqual(before);
  });

  function storyActions() {
    const { hero, room, story } = setup(4507, 7, 1, 38);
    hero.map = room.id;
    function finish(actions: Command[]) {
      const row = { row: 1, map: room.id, min: 0, max: 99999, kind: 11, conditions: [], actions };
      act(hero, { ...story, rows: [row] }, { type: "event", id: 1 }, { type: "finish", event: 1 }, now);
    }
    return { hero, finish };
  }

  test("story recovery resolves once at event finish before travel, including after a reload", () => {
    const { hero, room, story, state } = setup(4507, 7, 1, 38);
    hero.map = room.id;
    hero.setRoster(1, Uint8Array.of(3, 0, 2, 1));
    hero.standby(0).setStat("hp", 9);
    hero.standby(0).setStat("maxHp", 30);
    for (const [i, id] of hero.order.entries()) {
      const m = hero.party(i);
      m.setStat("hp", id === 1 ? 0 : 11);
      m.setStat("mp", 4);
      m.setStat("maxHp", 15 + id);
      m.setStat("maxMp", 7 + id);
      m.status.bytes[0] = id === 1 ? 7 : 6;
    }
    const trip = arrive(hero, data, room, state);
    trip.scene = { type: "event", id: 1 };
    const tail = required(trip.companions[0]);
    tail.trail.push({ x: 1, z: 2 }, { x: 3, z: 4 });
    tail.newest = 1;
    const before = hero.seal();
    function finish(value: number, cureAndAmount: number, target: number) {
      const h = Hero.read(before);
      const actions = [
        { code: 213, value, extra: [cureAndAmount, target] },
        { code: 121, value: 1, extra: [] },
      ];
      const row = { row: 1, map: room.id, min: 0, max: 99999, kind: 11, conditions: [], actions };
      const saved = restore(trip);
      sceneStep(h, data, room, saved, { ...story, rows: [row] }, { type: "finish", event: 1 }, now);
      expect(saved.scene.type).toBe("travel");
      expect(saved.companions[0]).toMatchObject({ newest: 0, next: 0, trail: [] });
      expect(h.order).toEqual(hero.order);
      expect(h.standby(0).record).toEqual(hero.standby(0).record);
      const resumed = Hero.read(h.seal());
      return Array.from(resumed.order, (id, i) => {
        const m = resumed.party(i);
        return [id, m.stat("hp"), m.stat("mp"), m.status.bytes[0]];
      });
    }
    expect(finish(0, 5, 0)).toEqual([
      [3, 16, 9, 4],
      [0, 15, 7, 4],
      [2, 16, 9, 4],
      [1, 6, 8, 4],
    ]);
    expect(finish(1, 999, 0)).toEqual([
      [3, 18, 10, 4],
      [0, 15, 7, 4],
      [2, 17, 9, 4],
      [1, 0, 4, 7],
    ]);
    expect(finish(0, 0x10002, 1)).toEqual([
      [3, 13, 6, 6],
      [0, 11, 4, 6],
      [2, 11, 4, 6],
      [1, 0, 4, 7],
    ]);
  });

  test("a repeated story action keeps flags until the selected step or chapter changes", () => {
    const { hero, finish } = storyActions();
    hero.storyRecords.fill(0x5a, 3, 28);
    hero.story = { ...hero.story, chapter: 5, step: 1 };
    const before = hero.storyRecords.slice();
    const run = (...extra: number[]) => finish([{ code: 132, value: 0, extra }]);
    run(5, 1, 1);
    expect(hero.storyRecords).toEqual(before);
    run(5, 2, 1);
    before[1] = 2;
    before.fill(0, 16, 28);
    expect(hero.storyRecords).toEqual(before);
    run(6, 1, 1);
    before.set([6, 1, 1]);
    before.fill(0, 3, 7);
    before.fill(0, 8, 16);
    expect(hero.storyRecords).toEqual(before);
  });

  test("each zone selects its own record after parallel story advances", () => {
    const { hero, finish } = storyActions();
    hero.storyRecords.fill(1, 28);
    const maps = [hero.map, 4200, 1700, 200, 2100];
    finish([{ code: 148, value: 0, extra: [6, 2, 3] }]);
    finish(maps.slice(0, 4).map((_, value) => ({ code: 214, value, extra: [10 - value, 2, 3] })));
    const before = hero.storyRecords.slice();
    expect(hero.storyIndex).toBe(0);
    expect(hero.story.chapter).toBe(10);
    for (const [index, map] of maps.entries()) {
      enterMap(hero, map);
      expect(hero.storyIndex).toBe(index);
      expect(hero.story).toEqual({ chapter: 10 - index, step: 2, subStep: 3, progress: 38 });
      expect(hero.storyRecords).toEqual(before);
    }
  });

  test("the first visit lands after a reload and skips the introduction on return", () => {
    const { hero, room, group, enter } = setup(1300, 1, 1, 27);
    const intro = required(data.introductions.get(room.id));
    hero.flags.set(3051, false);
    const trip = enter(hero);
    expect(trip.scene).toMatchObject({ type: "event", id: 0xffff });
    const seat = required(alone("a", hero.seal(), trip).seats[0]);
    desks.progress(seat, hero, trip, room, 33, group);
    expect(hero.flags.has(3051)).toBeFalse();
    seat.showing = restore(required(seat.showing));
    const resumed = Hero.read(hero.seal());
    seat.trip = restore(trip);
    for (let frame = 2; frame <= 600 && seat.trip.scene.type === "event"; frame++)
      desks.progress(seat, resumed, seat.trip, room, frame * 33, group);
    expect(seat.trip.scene.type).toBe("field");
    expect(seat.trip.leader).toMatchObject({ ...intro.point, yaw: intro.facing });
    const saved = Hero.read(resumed.seal());
    expect(saved.position).toEqual({ ...intro.point, facing: intro.facing });
    expect(saved.flags.has(3051)).toBeTrue();
    const repeat = enter(saved);
    expect(repeat.scene.type).toBe("field");
    expect(repeat.leader).toMatchObject(room.layout.start.point);
  });

  test("a zone trigger takes precedence and consumes the introduction", () => {
    const { hero, enter } = setup(1300, 7, 1, 37);
    hero.flags.set(3051, false);
    hero.stepFlags.set(9, false);
    expect(enter(hero).scene).toMatchObject({ type: "event", id: 4190 });
    expect(hero.flags.has(3051)).toBeTrue();
  });

  test("a door opened by its own trigger transfers on the first interaction", () => {
    const { hero, room, state, story } = setup(7400, 3, 1, 31);
    hero.map = room.id;
    hero.flags.set(98);
    const door = required(
      room.layout.features.find((f) => f.data.type === "door" && f.data.destination?.map === 7401),
    );
    const trip = arrive(hero, data, room, state, {
      point: door.center,
      yaw: room.layout.start.yaw,
      entry: 0,
    });
    const { targets } = doorPrompt(room.layout, trip.doors, trip.leader, null);
    trip.pending = { kind: "door", targets };
    const result = sceneStep(hero, data, room, trip, story, { type: "interact" }, now);
    expect(result.effects).toContainEqual(expect.objectContaining({ type: "door", operation: "open" }));
    expect(result.events.map((e) => e.kind)).toEqual(["openDoor", "travel"]);
    expect(trip.doors.opened).toHaveLength(1);
    expect(restore(trip).pending).toMatchObject({ kind: "travel", arrival: { map: 7401 } });
  });

  for (const choice of ["no", "yes"] as const)
    test(`the switch ends on its question and applies ${choice} immediately`, () => {
      const { hero, room, story } = setup(7402, 3, 2, 31);
      hero.map = room.id;
      for (const flag of [91, 901, 902]) hero.flags.set(flag, false);
      const first = act(hero, story, { type: "field" }, { type: "talk", npc: 107 }, now);
      const { scene } = act(hero, story, first.scene, { type: "reply", choice: "continue" }, now);
      expect(scene).toMatchObject({ type: "dialogue", cursor: { prompt: "yesNo" } });
      expect(hero.flags.has(901)).toBeFalse();
      const result = act(hero, story, restore(scene), { type: "reply", choice }, now);
      expect(result.scene.type).toBe("field");
      expect(hero.flags.has(901)).toBe(choice === "yes");
      expect(hero.flags.has(902)).toBeFalse();
      expect(hero.flags.has(91)).toBeFalse();
    });
}
