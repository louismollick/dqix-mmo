import { expect, test } from "bun:test";
import { terrain } from "@dqix/rom/walk";
import { snap } from "../../src/field/collision.ts";
import { area, readPlaces } from "../../src/field/trip.ts";
import { required } from "../../src/records.ts";
import { advanceClips } from "../../src/scene-actors.ts";
import { float, integer } from "../../src/script.ts";
import { advanceActors, stage, stageCommand } from "../../src/stage.ts";
import { field } from "../kit/items.ts";
import { state } from "../kit/reference.ts";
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
      stageCommand(s, { id: 203, args: [integer(0)] });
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
