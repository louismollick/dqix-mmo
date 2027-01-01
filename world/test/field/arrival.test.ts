import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { rules } from "../../src/battle/tables.ts";
import { calendar, counters } from "../../src/counters.ts";
import { doorPrompt } from "../../src/field/doors.ts";
import { enterScene, sceneStep } from "../../src/field/scene.ts";
import { area, arrive, readPlaces } from "../../src/field/trip.ts";
import { Hero } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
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
