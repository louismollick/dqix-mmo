import { expect, test } from "bun:test";
import { applyStage, foldStage, stageChange } from "@dqix/wire/stage";
import { updateEvent } from "../src/event.ts";
import { Hero, Member, slotSize } from "../src/hero.ts";
import { poses } from "../src/scene-actors.ts";
import { discarded, float, instruction, integer, type Machine, numberOf, type Value } from "../src/script.ts";
import { call, script } from "./kit/script.ts";
import { restore } from "./restore.ts";

function run(op: number, values: ReturnType<typeof integer>[], x = 0, y = 0) {
  const file = new DataView(new Int32Array([0, 0, 12, op, x, y]).buffer);
  const frame = { pc: 0, locals: [integer(0)], stack: values };
  const state: Machine = { frames: [frame], globals: [] };
  const result = instruction(file, state);
  return { result, pc: frame.pc, stack: frame.stack };
}
test("script arithmetic preserves integer overflow and binary32 precision", () => {
  expect(run(8, [integer(0x70000001), integer(0x70000001)]).stack).toEqual([integer(-536870911)]);
  expect(run(9, [integer(-5), integer(2)]).stack).toEqual([integer(-2)]);
  expect(run(9, [integer(-5), float(2)]).stack).toEqual([float(-2.5)]);
  expect(run(10, [integer(-5), integer(2)]).stack).toEqual([integer(-1)]);
  expect(run(6, [integer(16777217), float(-16777216)]).stack).toEqual([float(0)]);
  expect(run(11, [float(0)]).stack).toEqual([float(-0)]);
  expect(numberOf(float(-0))).toBe(-0);
  expect(run(25, [integer(8), integer(2)]).stack).toEqual([integer(10)]);
  expect(run(26, [integer(0)]).stack).toEqual([integer(1)]);
  expect(run(29, [float(0)]).stack).toEqual([float(0)]);
  expect(run(30, [float(0)]).stack).toEqual([float(1)]);
});
test("only integer zero is false and a taken branch can leave its result on the stack", () => {
  expect(run(18, [float(0)], 60, 1)).toEqual({ pc: 60, stack: [integer(1)], result: undefined });
  expect(run(17, [integer(0)], 48, 1)).toEqual({ pc: 48, stack: [integer(0)], result: undefined });
  expect(run(17, [float(0)], 48, 1).pc).toBe(12);
  expect(run(14, [float(2), integer(3)], 42).stack).toEqual([integer(1)]);
  expect(() => run(26, [float(0)])).toThrow("Expected integer");
});

import { advanceActors, stage, stageCommand } from "../src/stage.ts";

test("the next queued move starts when the preceding move lands", () => {
  let state = { ...stage(), frames: [], globals: [] };
  stageCommand(state, { id: 566, args: [integer(0), integer(0)] });
  for (const x of [4, 8])
    stageCommand(state, { id: 207, args: [integer(0), float(x), float(0), float(0), integer(2)] });
  for (const x of [0, 2, 4, 6, 8]) {
    advanceActors(state);
    state = JSON.parse(JSON.stringify(state));
    expect(state.actors[0]?.position[0]).toBe(x * 4096);
  }
  expect(state.actors[0]?.queues.position).toHaveLength(0);
});

test("actor paths and animation delays survive a restored queue", () => {
  let state = { ...stage(), frames: [], globals: [] };
  const command = (id: number, ...args: Value[]) => stageCommand(state, { id, args: [integer(0), ...args] });
  command(566, integer(0));
  command(214);
  command(215, integer(10));
  for (const x of [0, 5, 10]) command(216, float(x), float(0), float(0));
  command(217);
  command(218, integer(3));
  command(222);
  const positions: number[] = [];
  for (let i = 0; i < 16; i++) {
    advanceActors(state);
    state = JSON.parse(JSON.stringify(state));
    const a = state.actors[0];
    if (!a) throw Error("Lost actor");
    positions.push(a.position[0] ?? -1);
    expect(a.animations.length).toBe(i < 3 ? 2 : 0);
  }
  expect(positions[0]).toBe(0);
  expect(positions.at(-1)).toBe(40960);
  expect(positions).toEqual(positions.slice().sort((a, b) => a - b));
  expect(positions[4]).toBeGreaterThan(0);
  expect(positions[4]).toBeLessThan(40960);
});

import { cue } from "../src/cue.ts";

test("scene cues retain values and participants across later slot changes", () => {
  const file = new DataView(new ArrayBuffer(32));
  file.setInt32(8, 16, true);
  file.setUint8(20, 65);
  const state = { ...stage(), frames: [], globals: [integer(9)] };
  state.slots[2] = { kind: 2, object: 4, npc: 6 };
  const result = cue(file, state, {
    id: 210,
    args: [integer(2), { tag: 2, bits: 4 }, float(0.5), { tag: 3, bits: -1 }],
  });
  state.slots[2].npc = 7;
  state.globals[0] = integer(10);
  expect(result).toEqual({
    command: 210,
    participants: [{ slot: 2, kind: 2, object: 4, npc: 6 }],
    args: [2, "A", 0.5, 9],
  });
  expect(() => stageCommand(state, { id: 9999, args: [] })).toThrow("Unsupported event command 9999");
});

test("stage getters write only the requested components and preserve slot types", () => {
  const x = { tag: 3, bits: 0 },
    y = { tag: 3, bits: -1 };
  const frame = { pc: 0, locals: [integer(0)], stack: [x, float(2)] };
  const s = { ...stage(), frames: [frame], globals: [float(3)] };
  const send = (id: number, ...args: Value[]) => stageCommand(s, { id, args: [integer(0), ...args] });
  send(566, integer(0));
  send(206, float(1), float(-1), float(0));
  send(543, x);
  expect(frame.locals).toEqual([integer(0)]);
  advanceActors(s);
  send(543, x);
  expect(frame.locals).toEqual([integer(float(1).bits)]);
  expect(s.globals).toEqual([float(3)]);
  send(543, float(0), y);
  expect(frame.locals).toEqual([integer(float(1).bits)]);
  expect(s.globals).toEqual([float(-1)]);
  instruction(new DataView(new Int32Array([0, 0, 12, 5, 0, 0]).buffer), s);
  expect(frame.locals).toEqual([float(2)]);
});

test("an omitted native parameter can read a previously popped operand after a wait", () => {
  const code = new DataView(
    new Int32Array([0, 0, 12, 21, 3, 0, 23, 0, 0, 3, 1, 1, 3, 1, 2, 21, 2, 0]).buffer,
  );
  const s: Machine = {
    globals: [],
    frames: [{ pc: 0, locals: [], stack: [integer(1), integer(2), integer(13)] }],
  };
  instruction(code, s);
  expect(instruction(code, s)).toBe("wait");
  const restored = JSON.parse(JSON.stringify(s));
  instruction(code, restored);
  instruction(code, restored);
  expect(instruction(code, restored)).toEqual({ id: 1, args: [integer(2)] });
  expect(discarded(restored, 2)).toBe(13);
});

test("setup keeps the cast separate from object slots and omits absent party members", () => {
  const s = { ...stage(), frames: [], globals: [] };
  const send = (id: number, ...args: number[]) =>
    stageCommand(s, { id, args: args.map(integer) }, Uint8Array.of(0, 3));
  send(566, 11, 12);
  send(566, 12, 13);
  expect(s.cast[12]?.object).toBe(3);
  expect(s.cast[13]).toBeUndefined();
  send(202, 12, -1, 1);
  send(203, 12);
  send(205, 12, 12);
  expect(s.actors[12]?.object).toBe(160);
  send(566, 2, 1234, 3);
  expect(s.models[160]).toBe(1234);
  expect(s.cast[12]?.object).toBe(3);
});

test("removing a setup resident uses its field ID and leaves the other actors bound", () => {
  const { file, state } = script(call(573, 3, 1, 7), call(573, 3, 1, 7), call(573, 3, 1, 8));
  for (const [kind, npc, slot] of [
    [5, 42, 7],
    [4, 17, 8],
    [5, 7, 9],
  ] as const)
    stageCommand(state, { id: 566, args: [kind, npc, slot].map(integer) });
  const resumed = restore(state);
  expect(updateEvent(file, resumed, "tick").effects).toContainEqual({ type: "removeNpc", id: 42 });
  expect(resumed.actors[7]).toBeUndefined();
  expect(updateEvent(file, resumed, "tick").effects).toEqual([{ type: "wait", ticks: 1 }]);
  expect(updateEvent(file, resumed, "tick").effects).toContainEqual({ type: "removeNpc", id: 17 });
  expect(resumed.actors[8]).toBeUndefined();
  expect(resumed.actors[9]).toEqual(state.actors[9]);
});

test("a setup sprite attaches the current model across a reload and detaches without moving either actor", () => {
  let s = { ...stage(), frames: [], globals: [] };
  const send = (id: number, ...args: number[]) => stageCommand(s, { id, args: args.map(integer) });
  send(566, 3, 10, 7);
  send(566, 2, 20, 8);
  send(566, 2, 21, 8);
  send(206, 7, 1, 2, 3);
  advanceActors(s);
  const before = restore(s.actors);
  expect(send(239, 7, 8)?.type).toBe("presentation");
  s = restore(s);
  expect(s.actors[7]?.attached).toBe(161);
  expect(send(239, 7, 9)).toBeUndefined();
  expect(s.actors[7]?.attached).toBe(161);
  expect(send(240, 7)?.type).toBe("presentation");
  expect(s.actors).toEqual(before);
});

test("an explicit object slot supplies the attachment even when another model uses that motion track", () => {
  const s = { ...stage(), frames: [], globals: [] };
  const send = (id: number, ...args: number[]) => stageCommand(s, { id, args: args.map(integer) });
  send(202, 1, 5, 2);
  send(205, 1, 1);
  send(566, 2, 20, 3);
  send(202, 3, -4, 1);
  send(239, 1, 3);
  expect(s.actors[1]?.attached).toBe(163);
  expect(send(239, 6, 3)).toBeUndefined();
  expect(send(240, 6)).toBeUndefined();
  expect(s.unbound?.[6]).toBeUndefined();
  expect(() => send(239, 1)).toThrow("Missing script operand");
});

test("a sprite turns to face its target in the integer part of a floating duration", () => {
  const s = { ...stage(), frames: [], globals: [] };
  const send = (id: number, ...args: number[]) => stageCommand(s, { id, args: args.map(integer) });
  send(202, 1, 0, 2);
  send(205, 1, 1);
  send(566, 0, 2);
  send(206, 2, 1, 0, 0);
  advanceActors(s);
  stageCommand(s, { id: 221, args: [integer(1), integer(2), float(2.75)] });
  advanceActors(s);
  advanceActors(s);
  expect(s.actors[1]?.queues.rotation).toHaveLength(1);
  advanceActors(s);
  expect(s.actors[1]?.rotation[1]).toBe(6434);
  expect(s.actors[1]?.queues.rotation).toHaveLength(0);
});

test("explicit sprites follow their bindings through release, reuse and track changes", () => {
  const { state } = script();
  const file = new DataView(new ArrayBuffer(48));
  file.setInt32(8, 24, true);
  new Uint8Array(file.buffer, 24).set(new TextEncoder().encode("one.spr\0two.spr\0"));
  const send = (id: number, ...args: number[]) => stageCommand(state, { id, args: args.map(integer) });
  const bind = (slot: number, kind: number) => {
    send(202, slot, 0, kind);
    send(205, slot, slot);
  };
  bind(1, 2);
  send(521, 0, -1);
  send(566, 5, 0, 2);
  bind(3, 2);
  send(205, 4, 3);
  send(202, 5, -4, 1);
  send(239, 3, 5);
  send(239, 4, 5);
  send(202, 6, 0, 6);
  send(239, 6, 5);
  const loaded = foldStage(undefined, 0, [], poses(file, restore(state), undefined, 0));
  const resumed = applyStage(undefined, restore(loaded));
  expect(resumed?.actors?.[1]?.sprite).toBeUndefined();
  expect(resumed?.actors?.[2]?.sprite).toBeUndefined();
  expect(resumed?.actors?.[3]).toMatchObject({ sprite: "one.spr", attached: 163 });
  expect(resumed?.actors?.[4]?.sprite).toBe("one.spr");
  expect(poses(file, state, resumed?.actors, 1)).toEqual([]);

  send(522, 0);
  send(521, 8, -1);
  send(205, 6, 6);
  bind(3, 2);
  const replaced = foldStage(loaded, 1, [], poses(file, state, loaded.actors, 1));
  const next = applyStage(resumed, restore(stageChange(replaced, loaded)));
  expect(next?.actors).toEqual(replaced.actors);
  expect(next?.actors?.[3]?.sprite).toBe("two.spr");
  expect(next?.actors?.[3]?.attached).toBeUndefined();
  expect(next?.actors?.[4]?.sprite).toBeUndefined();
  expect(next?.actors?.[4]?.attached).toBeUndefined();
  expect(next?.actors?.[6]?.sprite).toBeUndefined();
  expect(next?.actors?.[6]?.attached).toBeUndefined();
  expect(resumed?.actors?.[3]?.sprite).toBe("one.spr");

  send(205, 4, 3);
  send(239, 4, 5);
  send(205, 4, 1);
  const rebound = foldStage(replaced, 2, [], poses(file, state, replaced.actors, 2));
  expect(rebound.actors?.[4]?.sprite).toBeUndefined();
  expect(rebound.actors?.[4]?.attached).toBeUndefined();
  send(205, 4, 3);
  send(573, 1);
  expect(poses(file, state, rebound.actors, 3)).toContainEqual([4, { sprite: "two.spr" }]);
  send(573, 3);
  const removed = foldStage(rebound, 3, [], poses(file, state, rebound.actors, 3));
  expect(removed.actors?.[3]).toBeUndefined();
  expect(removed.actors?.[4]?.sprite).toBeUndefined();
  expect(state.sprites).toEqual({});
});

test("sprite resources stay in their own slots and attachment changes survive stage deltas", () => {
  const { file, state } = script();
  const send = (id: number, ...args: number[]) => stageCommand(state, { id, args: args.map(integer) });
  send(566, 3, 10, 7);
  send(566, 3, 11, 6);
  send(566, 2, 20, 8);
  send(202, 8, -4, 1);
  send(239, 7, 8);
  const loaded = foldStage(
    undefined,
    0,
    [
      { command: 566, args: [3, "one.spr", 7], participants: [] },
      { command: 566, args: [3, "two.spr", 6], participants: [] },
    ],
    poses(file, state, undefined, 0),
  );
  const resumed = applyStage(undefined, restore(loaded));
  expect(resumed?.actors?.[7]).toMatchObject({ sprite: "one.spr", attached: 163 });
  expect(resumed?.actors?.[6]?.sprite).toBe("two.spr");
  expect(resumed?.models).toBeUndefined();
  expect(poses(file, state, resumed?.actors, 1)).toEqual([]);
  send(240, 7);
  const detached = foldStage(loaded, 1, [], poses(file, state, loaded.actors, 1));
  const next = applyStage(resumed, restore(stageChange(detached, loaded)));
  expect(next?.actors?.[7]?.attached).toBeUndefined();
  expect(next?.actors?.[7]?.sprite).toBe("one.spr");
  expect(loaded.actors?.[7]?.attached).toBe(163);
});

test("a missing event line doesn't open a window or replace the current one", () => {
  const { file, state } = script(...[1, 2, 1].map((id) => call(400, 3, 1, id)));
  const tick = () =>
    updateEvent(file, state, "tick", undefined, undefined, undefined, { messages: new Set([2]) });
  tick();
  expect(state.message).toBeNull();
  tick();
  expect(state.message).toBe(2);
  tick();
  expect(state.message).toBe(2);
});

test("a restored script continues the random sequence after a wait", () => {
  // Roll 0..99 into local zero and yield.
  const roll = call(7, 3, 1, 0, 3, 1, 99, 2, 0, 1);
  const { file, state } = script(roll, roll);
  state.seed = "17";
  updateEvent(file, state, "tick");
  expect(state.frames[0]?.locals).toEqual([integer(19)]);
  const saved = restore(state);
  expect(updateEvent(file, saved, "tick")).toEqual(updateEvent(file, state, "tick"));
  expect(saved).toEqual(state);
  expect(saved.frames[0]?.locals).toEqual([integer(2)]);
});

test("command 837 retains the death flag for object zero from setup across a change and reload", () => {
  const members = [1, 0].map((id) => ({
    id,
    member: new Member(new Uint8Array(572)),
    held: new Int16Array(8),
  }));
  const hero = Hero.create(new Uint8Array(slotSize), [], members);
  for (const dead of [true, false]) {
    hero.party(0).status.set(0, !dead);
    hero.party(1).status.set(0, dead);
    const { file, state } = script([23, 0, 0], call(837, 2, 0, 1));
    updateEvent(file, state, "tick", hero);
    hero.party(1).status.set(0, !dead);
    const saved = restore(state);
    updateEvent(file, saved, "tick", hero);
    expect(saved.frames[0]?.locals).toEqual([integer(Number(dead))]);
  }
});

test("staff roll keeps elapsed timer ticks through waits and writes whole milliseconds", () => {
  const { file, state } = script(call(811), call(838, 2, 0, 1), call(812));
  updateEvent(file, state, "tick");
  const restored = JSON.parse(JSON.stringify(state)) as typeof state;
  expect(() => updateEvent(file, restored, "tick")).toThrow("elapsed timer ticks");
  updateEvent(file, restored, "tick", undefined, 1234567);
  expect(restored.frames[0]?.locals).toEqual([integer(2357)]);
  updateEvent(file, restored, "tick", undefined, 1);
  expect(restored.staffRollTicks).toBeUndefined();
});

test("unbound track commands stay off stage and survive a reload until a reset", () => {
  let s = { ...stage(), frames: [], globals: [] };
  const send = (id: number, ...args: number[]) => stageCommand(s, { id, args: args.map(integer) });
  expect(send(206, 23, 1, 2, 3)).toBeUndefined();
  expect(send(210, 23, 10, 1)).toBeUndefined();
  expect(send(211, 23, 2, 2, 2)).toBeUndefined();
  s = JSON.parse(JSON.stringify(s));
  advanceActors(s);
  expect(s.actors).toEqual({});
  expect(s.unbound?.[23]?.position).toEqual([0, 0, 0]);
  expect(s.unbound?.[23]?.scale).toEqual([4096, 4096, 4096]);
  expect(s.unbound?.[23]?.animations).toHaveLength(1);
  send(203, 23);
  expect(s.unbound?.[23]).toBeUndefined();
  send(202, 5, 11, 2);
  send(206, 23, 4, 5, 6);
  send(205, 23, 5);
  advanceActors(s);
  expect(s.actors[23]?.position).toEqual([4 * 4096, 5 * 4096, 6 * 4096]);
  expect(s.actors[23]?.animations).toEqual([]);
  expect(s.unbound?.[23]).toBeUndefined();
  for (const index of [-1, 24]) {
    expect(() => send(210, index, 1)).toThrow("Invalid actor index");
    expect(send(206, index, 1, 2, 3)).toBeUndefined();
    expect(s.unbound?.[index]).toBeUndefined();
  }
});
