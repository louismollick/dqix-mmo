import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { inside } from "../../src/field/areas.ts";
import { doorPrompt } from "../../src/field/doors.ts";
import { reduce, zone } from "../../src/field/map.ts";
import { fieldStep } from "../../src/field/roam.ts";
import { sceneStep, walkTrigger } from "../../src/field/scene.ts";
import { area, arrive, boundary, ground, readPlaces } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { commands, required } from "../../src/records.ts";
import { counterStory, flags, program, ready } from "../kit/reference.ts";
import { restore } from "../restore.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM || !process.env.DQIX_STORY_TRIAL)(
  "door and area actions against the original trigger parser, matcher and execution",
  () => {
    const p = program(),
      c = ready(p, readFileSync(required(save))),
      data = readPlaces(p.rom, p.modules);
    const h = Hero.read(required(p.writeQuickSave(c.memory) ?? undefined).subarray(slotSize));
    const g = c.game as typeof c.game & {
      _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
      ParseConditionsAndActions_0205ec70(
        heap: number,
        count: number,
        params: number,
        conditions: number,
        actions: number,
      ): void;
      GetZone3D_02012fe4(): number;
      RunTrigger_020649b0(manager: number, kind: number, result: number): number;
      IsPointInRotatedBoundingBox_020321e0(
        point: number,
        box: number,
        angle: number,
        center: number,
        radius: number,
      ): number;
    };
    const heap = 0x800000,
      params = heap + 0x100,
      row = heap + 0x200,
      result = heap + 0x300,
      door = heap + 0x400,
      point = heap + 0x500;
    const v = c.view,
      word = (a: number) => v.getUint32(a, true),
      set = (a: number, n: number) => v.setUint32(a, n, true);
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x50000, 0x50000);
    const story = counterStory(p, "M03D0"),
      now = { year: 2010, month: 3, day: 4, hour: 12, minute: 45 };
    const state = () => ({
      random: { seed: 15 },
      field: { hi: 68, lo: 73 },
      clock: { index: 1, seconds: 37 },
      tick: 23,
      cooldown: 1,
      repel: null,
    });
    // Give both interpreters the same input words. Isolate the condition and action
    // from unrelated chapter, party, animation and dialogue requirements.
    function install(kind: number, words: number[], floats: number[] = []) {
      c.memory.fill(0, row, row + 24);
      c.memory.fill(0, result, result + 0x38);
      set(flags + 0x47c, row);
      v.setUint8(row + 6, kind);
      const raw = words.map((n, i) => {
        set(params + i * 8, floats.includes(i) ? 2 : 1);
        if (floats.includes(i)) v.setFloat32(params + i * 8 + 4, n, true);
        else set(params + i * 8 + 4, n);
        return v.getInt32(params + i * 8 + 4, true);
      });
      g.ParseConditionsAndActions_0205ec70(heap, words.length, params, row + 8, row + 12);
      story.rows = [{ row: 1, min: 0, max: 999999, map: h.map, kind, ...commands(raw) }];
    }
    const op = (code: number, value = 0) => (code << 16) | value;
    // Restoring a Trip must not change the network or size predicates.
    for (const party of ["host", "guest"] as const) {
      const room = area(data, h.map);
      const trip = arrive(h, data, room, state());
      for (const t of [trip, restore(trip)]) {
        const input = Hero.read(h.seal());
        for (const mode of [0, 1, 2, 3]) {
          const bit = 0x775;
          input.flags.set(bit, false);
          install(2, [op(23, mode), op(15, 4), op(100, bit)]);
          walkTrigger(input, data, room, t, { ...story, field: { party, partySize: 4 } }, now, {
            kind: "enter",
            area: 11,
          });
          expect(input.flags.has(bit)).toBe(mode === 1 || mode === (party === "host" ? 2 : 3));
        }
      }
    }
    set(g.GetZone3D_02012fe4() + 0x6c + 0x44, door);
    const base = h.map;
    let checks = 0,
      locked = 0;
    for (const [name, map] of data.list.authored) {
      const layout = zone(p.rom, data.list, name);
      if (!layout.features.some((f) => f.data.type === "door")) continue;
      h.map = map;
      const room = area(data, map);

      for (const f of room.layout.features) {
        if (f.data.type !== "door") continue;
        const yaw = reduce(f.facing + 12868);
        const t = arrive(h, data, room, state(), { point: f.center, yaw, entry: 2 });
        t.pending = { kind: "door", targets: doorPrompt(room.layout, t.doors, t.leader, null).targets };
        if (
          t.pending?.kind !== "door" ||
          t.pending.targets.length !== 1 ||
          room.layout.features[t.pending.targets[0] ?? -1] !== f
        )
          continue;
        const { group, entry } = f.data;
        const degrees = Math.round((f.facing * 180) / (4096 * Math.PI));
        for (const angle of [degrees, degrees + 1]) {
          install(17, [op(29, group), entry, angle, op(108, group), entry, degrees]);
          v.setUint16(result + 0x1c, group, true);
          v.setUint16(result + 0x1e, entry, true);
          v.setInt16(result + 0x28, f.facing, true);
          c.memory.fill(0, door, door + 116);
          v.setUint8(door + 0x2c, group);
          v.setUint8(door + 0x2d, entry);
          v.setInt16(door + 0x20, f.facing, true);
          const match = g.RunTrigger_020649b0(flags, 17, result);
          const trip = restore(t);
          const step = sceneStep(h, data, room, trip, story, { type: "interact" }, now);
          const blocked = !!(v.getUint16(door + 0x2e, true) & 64);
          expect(step.trace.some(([k]) => k === "match")).toBe(!!match);
          expect(step.events[0]?.kind).toBe(blocked ? "lockedDoor" : "openDoor");
          if (blocked) {
            expect(trip.pending).toBeNull();
            expect(trip.doors.opened).toHaveLength(0);
            expect(doorPrompt(room.layout, trip.doors, trip.leader, null).targets).toEqual(t.pending.targets);
            locked++;
          }
          checks++;
        }
      }
    }
    expect(checks).toBeGreaterThan(400);
    expect(locked).toBeGreaterThan(200);
    h.map = base;
    const room = area(data, h.map),
      trip = arrive(h, data, room, state());
    for (const angle of [0, 45, 90, -30, 180]) {
      const id = angle + 40;
      install(2, [op(7, 11), op(143, id), 3, 4, 8, -2, -1, -5, angle], [2, 3, 4, 5, 6, 7]);
      set(flags + 0x494, 0);
      set(result + 4, 11);
      expect(g.RunTrigger_020649b0(flags, 2, result)).toBeTruthy();
      const original = word(flags + 0x494);
      expect(original).toBeGreaterThan(0);
      walkTrigger(h, data, room, trip, story, now, { kind: "enter", area: 11 });
      const box = restore(required(trip.areas.at(-1)));
      expect(box.angle).toBe(v.getInt16(original + 2, true));
      expect(box.limit).toBe(word(original + 16));
      for (let x = -7; x <= 7; x++)
        for (let z = -7; z <= 9; z++) {
          const sample = { x: x * 4096, y: 4096, z: z * 4096 };
          set(point, sample.x);
          set(point + 4, sample.y);
          set(point + 8, sample.z);
          expect(inside(box, sample)).toBe(
            !!g.IsPointInRotatedBoundingBox_020321e0(
              point,
              original + 20,
              v.getInt16(original + 2, true),
              original + 4,
              word(original + 16),
            ),
          );
        }
    }
    const geom = ground(h, data, room, trip);
    const bit = 0x777;
    for (const [x, kind] of [
      [0, 2],
      [60, 5],
    ] as const) {
      install(kind, [op(7, 40), op(kind === 2 ? 100 : 101, bit)]);
      set(result + 4, 40);
      expect(g.RunTrigger_020649b0(flags, kind, result)).toBeTruthy();
      Object.assign(trip.leader, { x: x * 4096, y: 4096, z: 0 });
      fieldStep(
        h,
        data,
        room,
        trip,
        geom,
        { yaw: null },
        { ms: 33, trueMs: 33, ticks: 2, stamp: 7000 },
        new Set(),
        { story, now },
      );
      expect(h.flags.has(bit)).toBe(!!(v.getUint8(flags + 0x8c + (bit >> 3)) & (1 << (bit & 7))));
    }

    // Crossing directly from one area to the next runs leave before
    // enter, before handing control to an event or destination.
    const queued = arrive(h, data, room, state());
    queued.areas = [required(trip.areas[0])];
    queued.currentArea = 12;
    Object.assign(queued.leader, { x: 0, y: 4096, z: 0 });
    install(5, [op(7, 12), op(119, 17)]);
    const leave = required(story.rows[0]);
    install(2, [op(7, 40), op(100, bit)]);
    story.rows.unshift(leave);
    h.flags.set(bit, false);
    const tick = (t: typeof queued) =>
      fieldStep(
        h,
        data,
        room,
        t,
        geom,
        { yaw: null },
        { ms: 33, trueMs: 33, ticks: 2, stamp: 7000 },
        new Set(),
        { story, now },
      );
    tick(queued);
    expect(queued.scene).toEqual({ type: "event", id: 17 });
    expect(h.flags.has(bit)).toBeTrue();
    const resumed = restore(queued);
    sceneStep(h, data, room, resumed, story, { type: "finish", event: 17 }, now);
    expect(boundary(resumed, "solo").controlled).toBeTrue();
    h.flags.set(bit, false);
    tick(resumed);
    expect(h.flags.has(bit)).toBeFalse();

    resumed.currentArea = 12;
    Object.assign(resumed.leader, { x: 0, y: 4096, z: 0 });
    const enter = required(story.rows[1]);
    install(5, [op(7, 12), op(133, base), 0]);
    story.rows.push(enter);
    tick(resumed);
    expect(h.flags.has(bit)).toBeTrue();
    expect(restore(resumed).scene.type).toBe("travel");
  },
);
