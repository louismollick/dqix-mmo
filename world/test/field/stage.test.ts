import { expect, test } from "bun:test";
import { terrain } from "@dqix/rom/walk";
import { updateEvent } from "../../src/event.ts";
import { snap } from "../../src/field/collision.ts";
import { area, readPlaces } from "../../src/field/trip.ts";
import { required } from "../../src/records.ts";
import { advanceClips } from "../../src/scene-actors.ts";
import { float, integer } from "../../src/script.ts";
import { advanceActors, stage, stageCommand } from "../../src/stage.ts";
import { field } from "../kit/items.ts";
import { state } from "../kit/reference.ts";
import { call, script } from "../kit/script.ts";
import { reference } from "./terrain.ts";

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "a scripted walk over the stairs follows the native actor through reloads",
  () => {
    const { p, c } = field();
    const room = area(readPlaces(p.rom, p.modules), 4104);
    const ref = reference(c, p.rom);
    const geom = terrain(p.rom, room.layout.map, ref.load(room.layout.map, room.id, 0));
    const g = c.game as typeof c.game & {
      func_ov001_021592bc(command: number, actor: number): number;
      _ZNK9GameState12GetTickCountEv(state: number): number;
    };
    c.view.setInt32(state + 0x3c4, 2, true);
    expect(g._ZNK9GameState12GetTickCountEv(state)).toBe(2);
    const command = 0x700000,
      actor = command + 256;
    const heights = new Set<number>();
    for (const [from, to] of [
      [18, 1],
      [1, 18],
    ] as const) {
      let s = { ...stage(), frames: [], globals: [] };
      const start = [0, ref.height({ x: 0, y: 0xa000, z: from * 4096 }), from * 4096];
      c.memory.fill(0, command, actor + 256);
      const at = new Int32Array(c.memory.buffer, actor + 0x74, 3);
      at.set(start);
      c.view.setInt32(actor + 0x70, -1, true);
      new Int32Array(c.memory.buffer, command, 6).set([2, 0, 0xa000, to * 4096, 100, 1]);
      stageCommand(s, { id: 566, args: [integer(0), integer(0)] });
      required(s.actors[0]).position = start;
      stageCommand(s, { id: 232, args: [integer(0), float(0), float(to), integer(100)] });
      for (let i = 0; i <= 100; i++) {
        const moving = g.func_ov001_021592bc(command, actor);
        advanceActors(s, (point) => snap(geom, point));
        s = JSON.parse(JSON.stringify(s));
        const a = required(s.actors[0]);
        expect(a.position).toEqual(Array.from(at));
        expect(a.queues.position?.length).toBe(moving);
        heights.add(required(a.position[1]));
      }
    }
    expect(heights.size).toBeGreaterThan(10);
  },
);

test("resuming a page cannot transfer its gesture cursor to a replacement actor", () => {
  const s = { ...stage(), animationLengths: { 1: 5 }, frames: [], globals: [] };
  stageCommand(s, { id: 566, args: [integer(0), integer(0)] });
  stageCommand(s, { id: 210, args: [integer(0), integer(1), integer(1)] });
  advanceActors(s);
  const paused = advanceClips(s, undefined)();
  expect(paused?.[0]?.skip).toBe(1);
  const before = { ...s.actors };
  stageCommand(s, { id: 566, args: [integer(0), integer(0)] });
  stageCommand(s, { id: 210, args: [integer(0), integer(2)] });
  const read = advanceClips(s, paused, before);
  advanceActors(s);
  expect(read()).toBeUndefined();
  expect(s.actors[0]?.started).toBeTrue();
});

test("a missing animation leaves the active loop and its queued wait intact across reload", () => {
  const s = { ...stage(), frames: [], globals: [] };
  stageCommand(s, { id: 566, args: [integer(0), integer(0)] });
  const actor = required(s.actors[0]);
  actor.playing = -2;
  actor.animations.push({ id: 210, args: [integer(0), integer(1), integer(1)], ticks: null });
  stageCommand(s, { id: 224, args: [integer(0), integer(2)] });
  const cursor = advanceClips(s, undefined)();
  expect(cursor?.[0]?.started).toBeFalse();
  expect(advanceClips(s, JSON.parse(JSON.stringify(cursor)))()?.[0]?.skip).toBe(1);
  advanceActors(s);
  expect(actor.playing).toBe(-2);
  expect(actor.started).toBeFalse();
  const restored: typeof s = JSON.parse(JSON.stringify(s));
  advanceActors(restored);
  expect(restored.actors[0]?.animations.map((c) => c.id)).toEqual([224]);
  expect(restored.actors[0]?.playing).toBe(-2);
});

test("an unmeasured one-shot still blocks a queued animation with a timing error", () => {
  const s = { ...stage(), frames: [], globals: [] };
  stageCommand(s, { id: 566, args: [integer(0), integer(0)] });
  stageCommand(s, { id: 210, args: [integer(0), integer(1), integer(1)] });
  stageCommand(s, { id: 224, args: [integer(0), integer(2)] });
  advanceActors(s);
  expect(() => advanceActors(s)).toThrow("Event command 224 requires animation timing");
});

test("224 keeps the one-shot's last frame before starting the queued clip", () => {
  let s = { ...stage(), animationLengths: { 1: 172 }, frames: [], globals: [] };
  stageCommand(s, { id: 566, args: [integer(0), integer(0)] });
  stageCommand(s, { id: 210, args: [integer(0), integer(1), integer(1)] });
  stageCommand(s, { id: 224, args: [integer(0), integer(2)] });
  const starts: number[] = [];
  for (let tick = 5; tick <= 178; tick++) {
    advanceActors(s);
    const actor = required(s.actors[0]);
    if (actor.started) starts.push(tick);
    if (tick === 177) {
      expect(actor.playing).toBe(0);
      expect(actor.animations[0]?.id).toBe(224);
      s = JSON.parse(JSON.stringify(s));
    }
  }
  expect(starts).toEqual([5, 178]);
});

test("the incoming one-shot cannot release 224 while its first frame blends in", () => {
  const s = { ...stage(), animationLengths: { 1: 4 }, frames: [], globals: [] };
  stageCommand(s, { id: 566, args: [integer(0), integer(0)] });
  stageCommand(s, { id: 210, args: [integer(0), integer(1), integer(0x11)] });
  stageCommand(s, { id: 224, args: [integer(0), integer(2)] });
  const starts: number[] = [];
  for (let tick = 0; tick <= 12; tick++) {
    advanceActors(s);
    if (required(s.actors[0]).started) starts.push(tick);
  }
  expect(starts).toEqual([0, 12]);
});

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "a position queued before actor binding stays pending until the native bind resets it",
  () => {
    const { c } = field();
    const g = c.game as typeof c.game & {
      data_ov001_02165880: WebAssembly.Global;
      GetEventActorState_ov001_0215ab20(index: number): number;
      func_ov001_02159d44(track: number, commands: number, count: number): void;
      func_ov001_0215bfd4(args: number): number;
      func_ov001_0215a094(track: number): number;
      UpdateEventActor_ov001_0215a134(track: number): void;
      BindEventActor_ov001_0215ab54(kind: number, object: number, index: number): void;
    };
    const base = Number(g.data_ov001_02165880.value);
    const tracks = 0x700000,
      commands = 0x710000,
      slots = 0x720000,
      args = 0x730000;
    c.view.setUint32(base + 0x1c, tracks, true);
    c.view.setUint32(base + 4, slots, true);
    expect(g.GetEventActorState_ov001_0215ab20(-1)).toBe(0);
    expect(g.GetEventActorState_ov001_0215ab20(23)).toBe(tracks + 23 * 0x588);
    expect(g.GetEventActorState_ov001_0215ab20(24)).toBe(0);
    const at = g.GetEventActorState_ov001_0215ab20(2);
    g.func_ov001_02159d44(at, commands, 28);
    new Int32Array(c.memory.buffer, args, 8).set([0, 2, 0, 1, 0, 2, 0, 3]);
    const s = { ...stage(), frames: [], globals: [] };
    expect(g.func_ov001_0215bfd4(args)).toBe(1);
    expect(stageCommand(s, { id: 206, args: [2, 1, 2, 3].map(integer) })).toBeUndefined();
    g.UpdateEventActor_ov001_0215a134(at);
    advanceActors(s);
    expect(g.func_ov001_0215a094(at)).toBe(0);
    const pending = required(s.unbound?.[2]);
    expect(pending.position).toEqual(Array.from(new Int32Array(c.memory.buffer, at + 0x74, 3)));
    expect(pending.queues.position?.[0]?.target).toEqual(
      Array.from(new Int32Array(c.memory.buffer, commands + 4, 3)),
    );
    expect(s.actors[2]).toBeUndefined();
    g.BindEventActor_ov001_0215ab54(3, 0, 2);
    stageCommand(s, { id: 566, args: [3, 0, 2].map(integer) });
    expect(g.func_ov001_0215a094(at)).toBe(1);
    expect(s.unbound?.[2]).toBeUndefined();
    expect(s.actors[2]?.queues).toEqual({});
  },
);

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "command 807 sets a follow-up event on the destination without changing the entrance",
  () => {
    const { c } = field();
    const g = c.game as typeof c.game & {
      GetZoneEntry_0200fd0c(state: number): number;
      func_ov001_02161f80(args: number, count: number): number;
    };
    const entry = g.GetZoneEntry_0200fd0c(state);
    const args = 0x710000;
    for (const extra of [[123], [], [-1], [0]]) {
      const values = [12, 1, 2, -3, 4, ...extra];
      new Int32Array(c.memory.buffer, args, values.length * 2).set(values.flatMap((v) => [0, v]));
      expect(g.func_ov001_02161f80(args, values.length)).toBe(1);
      const event = c.view.getInt32(entry + 0x20, true);
      expect(event).toBe(extra[0] ?? -1);
      const run = script(call(807, ...values.flatMap((v) => [3, 1, v])));
      updateEvent(run.file, run.state, "tick");
      expect(run.state.destination).toEqual({
        map: c.view.getUint16(entry, true),
        position: Array.from(new Int32Array(c.memory.buffer, entry + 0x10, 3)),
        facing: c.view.getInt16(entry + 0x1c, true),
        entry: c.view.getInt16(entry + 0x1e, true),
        ...(event > 0 && { event }),
      });
    }
  },
);
