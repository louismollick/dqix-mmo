import { expect, test } from "bun:test";
import { unfold } from "@dqix/rom/unfold";
import { reduce, zone } from "../../src/field/map.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { changeArea, sceneStep, walkTrigger } from "../../src/field/scene.ts";
import { area, arrive, ground, readPlaces } from "../../src/field/trip.ts";
import { usePlace } from "../../src/field/use.ts";
import { readField } from "../../src/field.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { addStack } from "../../src/items.ts";
import { readHeroRules } from "../../src/stats.ts";
import { field } from "../kit/items.ts";
import { counterStory, flags, state } from "../kit/reference.ts";
import { restore } from "../restore.ts";
import { ctx, live, object, raw, reference } from "./terrain.ts";

const disabled = !process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE || !process.env.DQIX_STORY_TRIAL;
function setup() {
  const { p, c } = field(),
    { view: v, memory: m } = c;
  const g = c.game as typeof c.game & {
    g_keyManager: WebAssembly.Global;
    UpdateStarflightStopMenuTask_ov017_021a86d0(task: number, queue: number): void;
    SetFlag_0206df6c(flags: number, base: number, id: number, value: number): void;
    func_020ad59c(at: number): void;
    func_020adfa8(at: number): void;
    func_020100bc(state: number): number;
    SetFacingInstantly_02033874(at: number, yaw: number): void;
    UpdateStarflight_020ad61c(at: number): void;
    UpdateStarflightGroundAttributes_ov017_02193dc4(at: number): number;
    CanDisembark_0204bedc(at: number): number;
    GetFieldZoneId_0204bef4(at: number): number;
    _ZNK9GameState12GetTickCountEv(state: number): number;
    func_0201b868(zone: number, id: number): number;
    func_0201b78c(zone: number, point: number): number;
    RunMapListScript_0201c724(id: number, out: number, script: number, length: number): void;
  };
  const places = readPlaces(p.rom, p.modules),
    sky = area(places, 10100);
  const story = { ...counterStory(p, "M03D0"), rows: [] },
    now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
  const w = (p: number) => v.getInt32(p, true),
    put = (p: number, n: number) => v.setInt32(p, n, true);
  const initial = () => ({
    random: { seed: 15 },
    field: { hi: 68, lo: 73 },
    clock: { index: 1, seconds: 37 },
    tick: 23,
    cooldown: 1,
    repel: null,
  });
  const card = p.writeQuickSave(m);
  if (!card) throw Error("Missing card");
  return {
    hero: Hero.read(card.subarray(slotSize)),
    initial,
    p,
    c,
    g,
    w,
    put,
    m,
    v,
    places,
    sky,
    story,
    now,
  };
}

test.skipIf(disabled)("flight, chart wrapping and ground attributes from original held input", () => {
  const { hero, initial, p, c, g, w, put, m, v, places, sky, story, now } = setup();
  v.setUint16(g.g_keyManager.value, 64, true);
  const ref = reference(c, p.rom);
  ref.load(sky.name, sky.id, 0);
  const at = object,
    camera = g.func_020100bc(state),
    ticks = g._ZNK9GameState12GetTickCountEv(state);
  g.func_020ad59c(at);
  const point = { x: 0x8ff00, y: 0, z: 0x6ff00 },
    yaw = 3217;
  put(at + 68, point.x);
  put(at + 72, point.y);
  put(at + 76, point.z);
  g.SetFacingInstantly_02033874(at, yaw);
  g.func_020adfa8(at);
  v.setInt16(at + 0xb0, 0xc9, true);
  m[at + 0xe0] = 0;
  m[at + 0x19c] = 1;
  put(at, w(at) | 0x80);
  let trip = arrive(hero, places, sky, initial(), { point, yaw, entry: 0 });
  const geom = ground(hero, places, sky, trip);
  let possible = 0,
    wraps = 0;
  for (let i = 0; i < 2048; i++) {
    const heading = reduce(Math.trunc(i / 170) * 4853 + 1211);
    put(camera + 0x70, reduce(heading - w(0x20e9118)));
    g.UpdateStarflight_020ad61c(at);
    g.UpdateStarflightGroundAttributes_ov017_02193dc4(at);
    fieldStep(
      hero,
      places,
      sky,
      trip,
      geom,
      { yaw: heading, examine: true },
      { ticks, ms: 33, trueMs: 33, stamp: i * 33 },
      new Set(),
    );
    const { x, y, z, yaw, speed, surface } = trip.leader;
    expect([x, y, z, yaw, speed], String(i)).toEqual([
      w(at + 68),
      w(at + 72),
      w(at + 76),
      w(at + 84),
      v.getInt16(at + 178, true),
    ]);
    expect(surface ?? [0, 0], String(i)).toEqual([w(at + 0x114) >>> 0, w(at + 0x118) >>> 0]);
    const map = g.CanDisembark_0204bedc(at + 0x114) ? g.GetFieldZoneId_0204bef4(at + 0x114) : null;
    expect(trip.pending).toEqual({ kind: "flight", choice: "land", map });
    if (map) possible++;
    if (w(at + 0x130)) wraps++;
    if (i % 53 === 0) trip = restore(trip);
    sceneStep(hero, places, sky, trip, story, { type: "flightReply", accept: false }, now);
    expect(trip.pending?.kind === "flight" && trip.pending.choice).toBe("return");
    sceneStep(hero, places, sky, trip, story, { type: "flightReply", accept: false }, now);
  }
  expect(possible).toBeGreaterThan(0);
  expect(wraps).toBeGreaterThan(0);
});

test.skipIf(disabled)("boarding permission and landing point on every flight map", () => {
  const { hero, initial, p, c, g, w, put, m, v, places, sky, story, now } = setup();
  const ref = reference(c, p.rom);
  const list = unfold(p.rom.file("data/map/maplist9.bin"))[0]?.()[0];
  if (!list) throw Error("Missing map script");
  const field = readField(p.rom, readHeroRules(p.rom, places.items));
  const item = places.items.get(0x56f0);
  if (!item) throw Error("Missing boarding item");
  const choice = { kind: "nativeItem", from: { member: "bag", item: item.id } } as const;
  let total = 0;
  const trial = arrive(hero, places, sky, initial());
  expect(usePlace(hero, field, places, trial, choice, 0)[0]?.kind).toBe("refused");
  addStack(hero, item, 1);
  for (const [name, id] of places.list.authored) {
    trial.place.id = id;
    trial.pending = null;
    const allowed = g.func_0201b868(live, id);
    expect(usePlace(hero, field, places, trial, choice, 0)[0]?.kind).toEqual(allowed ? "travel" : "refused");
    const landings = zone(p.rom, places.list, name).features.filter((f) => f.kind === 11);
    if (!landings.length) continue;
    const room = area(places, id);
    ref.load(name, id, 0);
    put(live + 0x6c + 0x3c + 11 * 4, w(ctx + 0x3c + 11 * 4));
    m.set(list, raw);
    g.RunMapListScript_0201c724(id, live + 12, raw, list.length);
    for (const f of landings) {
      hero.map = id;
      let trip = arrive(hero, places, room, initial(), { point: f.center, yaw: 0, entry: 0 });
      usePlace(hero, field, places, trip, choice, 0);
      trip = restore(trip);
      changeArea(hero, places, sky, trip, story, now);
      expect(hero.flying).toBeTrue();
      const x = Math.round((f.center.x + w(live + 0x44)) / 6),
        z = Math.round((f.center.z + w(live + 0x48)) / 6);
      expect([trip.leader.x, trip.leader.z]).toEqual([x, z]);
      put(object, x);
      put(object + 4, 0xa000);
      put(object + 8, z);
      trip.leader.y = 0xa000;
      const nearest = g.func_0201b78c(live, object);
      const point = { x: w(nearest + 8), y: w(nearest + 12), z: w(nearest + 16) };
      const yaw = reduce(v.getInt16(nearest + 32, true));
      const count = hero.departures;
      trip.pending = { kind: "flight", choice: "land", map: id };
      sceneStep(hero, places, sky, trip, story, { type: "flightReply", accept: true }, now);
      trip = restore(trip);
      changeArea(hero, places, room, trip, story, now);
      expect([trip.leader.x, trip.leader.y, trip.leader.z, trip.leader.yaw]).toEqual([
        point.x,
        ref.height(point),
        point.z,
        yaw,
      ]);
      expect([hero.flying, hero.trainStop, hero.departures]).toEqual([false, 0, Math.min(255, count + 1)]);
      total++;
    }
  }
  expect(total).toBe(360);
});

test.skipIf(disabled)("station choice resumes both event scripts or exits at the current platform", () => {
  const { hero, initial, g, w, put, m, v, places, story, now } = setup();
  const car = area(places, 0x1901);
  const task = object,
    resources = w(state),
    queue = w(resources + 0x36fc),
    event = w(resources + 0x3734),
    entry = state + 0x3f8;
  const u = (p: number) => v.getUint16(p, true);
  for (const id of [4, 5, 6, 7, 8, 9, 10, 21]) {
    hero.flags.set(id);
    g.SetFlag_0206df6c(flags, flags + 0x8c, id, 1);
  }
  for (const [chapter, step, mode] of [
    [7, 5, 0],
    [10, 8, 0],
    [17, 1, 1],
  ] as const) {
    put(state + 0x5cb0, chapter);
    put(state + 0x5cb4, step);
    put(state + 0x5cb8, 1);
    hero.story = { chapter, step, subStep: 1, progress: 0 };
    for (let from = 0; from <= 5; from++)
      for (let stop = 1; stop <= 5; stop++) {
        m.fill(0, task, task + 0x300);
        put(queue, 0);
        put(queue + 4, 0);
        put(task + 8, 99);
        put(task + 12, from);
        put(task + 16, stop);
        put(task + 20, mode);
        g.UpdateStarflightStopMenuTask_ov017_021a86d0(task, queue);
        hero.setTrainStop(from, false);
        let trip = arrive(hero, places, car, initial());
        trip.scene = { type: "service", name: "starflight", args: [mode, stop] };
        trip = restore(trip);
        expect(() =>
          sceneStep(hero, places, car, trip, story, { type: "station", stop: (stop % 5) + 1 }, now),
        ).toThrow();
        const result = sceneStep(hero, places, car, trip, story, { type: "station", stop }, now);
        expect(hero.trainStop).toBe(u(live + 0x27b4));
        if (from === stop)
          expect(result.scene).toEqual({
            type: "travel",
            map: u(entry),
            entry: 0,
            mode: 0,
            position: [w(entry + 16), w(entry + 20), w(entry + 24)],
            facing: u(entry + 28),
          });
        else {
          const second = u(event + 0x11c);
          expect(result.scene).toEqual({
            type: "event",
            id: u(event + 8),
            ...(second ? { nextEvent: second } : {}),
          });
        }
      }
  }
});

test.skipIf(disabled)("boarding and station scripts keep their offered choices across a restore", () => {
  const { hero, initial, places, story, now } = setup();
  const platform = area(places, 0x4e27),
    car = area(places, 0x1901);
  hero.map = platform.id;
  const trip = arrive(hero, places, platform, initial());
  const trigger = (map: number, code: number, extra: number[]) => ({
    ...story,
    rows: [
      { row: 1, min: 0, max: 999999, map, kind: 2, conditions: [], actions: [{ code, value: 0, extra }] },
    ],
  });
  walkTrigger(hero, places, platform, trip, trigger(platform.id, 185, []), now, { kind: "enter", area: 1 });
  sceneStep(hero, places, platform, trip, story, { type: "interact" }, now);
  changeArea(hero, places, car, trip, story, now);
  expect(hero.trainStop).toBe(2);
  walkTrigger(hero, places, car, trip, trigger(car.id, 215, [0x20004, 0]), now, { kind: "enter", area: 1 });
  expect(trip.scene).toEqual({ type: "service", name: "starflight", args: [0, 2, 4, 0, 0] });
  expect(() =>
    sceneStep(hero, places, car, restore(trip), story, { type: "station", stop: 3 }, now),
  ).toThrow();
  const ride = restore(trip);
  const leaving = sceneStep(hero, places, car, ride, story, { type: "station", stop: 4 }, now).scene;
  if (leaving.type !== "event" || !leaving.nextEvent) throw Error("Missing arrival event");
  const arriving = sceneStep(
    hero,
    places,
    car,
    restore(ride),
    story,
    { type: "finish", event: leaving.id },
    now,
  );
  expect(arriving.scene).toEqual({ type: "event", id: leaving.nextEvent });
});
