import { expect, test } from "bun:test";
import { Rom } from "@dqix/rom/rom";
import { ArtIndex, ArtReader } from "./art.ts";
import type { Field } from "./facts.ts";
import { applyField, fieldChange } from "./field.ts";
import { foldStage, type SceneCue, type SceneStage } from "./stage.ts";
import { Decoder, Encoder, type Shown } from "./stream.ts";

const initial: Field = {
  tick: 7,
  place: {
    id: 1,
    map: "test",
    minimap: "test",
    sky: true,
    shadowAlpha: 12,
    elapsed: 3,
    time: 10,
    props: [],
    chests: [],
  },
  actors: [
    {
      id: "one",
      x: 4,
      y: 5,
      z: 6,
      height: 7,
      yaw: 8,
      body: { kind: "object", model: 4 },
      activity: { kind: "walk", start: 5.5, speed: 10, reverse: true },
    },
  ],
  leader: "one",
  steering: 5,
  menu: false,
  prompt: { kind: 1, icon: 2, target: "one", start: 4, phase: 0 },
};

test("a field update retains an unchanged outfit and removes expired state", () => {
  const next = structuredClone(initial);
  next.tick++;
  delete next.prompt;
  for (const actor of next.actors) {
    actor.x++;
    delete actor.activity.reverse;
  }
  const packet = fieldChange(next, initial);
  expect(packet).toEqual({
    after: 7,
    changes: {
      tick: 8,
      prompt: null,
      actors: [{ x: 5, activity: { reverse: null } }],
    },
  });
  const plain = JSON.parse(JSON.stringify(packet));
  const result = applyField(plain, initial);
  expect(result).toEqual(next);
  expect(result.actors[0]?.body).toBe(initial.actors[0]?.body);
  expect(initial.actors[0]?.activity.reverse).toBe(true);
  expect(initial.prompt).toBeDefined();
  expect(() => applyField(plain)).toThrow();
  expect(() => applyField(plain, result)).toThrow();
});

test("a clock-only field update retains its baseline and cannot hide other changes", () => {
  const next = { ...initial, tick: 8, place: { ...initial.place, elapsed: 9.5 } };
  const packet = fieldChange(next, initial);
  expect(packet).toEqual([7, 9.5]);
  expect(applyField(packet, initial)).toEqual(next);
  expect(() => applyField(packet)).toThrow();
  expect(() => applyField(packet, next)).toThrow();
  for (const bad of [[7], [7, null], [7, "9"], [7, 9, 10]]) expect(() => applyField(bad, initial)).toThrow();
  for (const changed of [
    { ...next, menu: true },
    { ...next, place: { ...next.place, time: 12 } },
  ])
    expect(applyField(fieldChange(changed, initial), initial)).toEqual(changed);
});

test("a missed step or change of place starts a complete field", () => {
  for (const next of [
    { ...initial, tick: 9 },
    { ...initial, tick: 8, place: { ...initial.place, id: 2 } },
  ]) {
    const packet = fieldChange(next, initial);
    expect(packet).toEqual({ start: next });
    expect(applyField(packet)).toEqual(next);
  }
});

test("a service prompt can switch from a moving actor to a fixed point and back", () => {
  const next = structuredClone(initial);
  next.tick++;
  if (!next.prompt) throw Error("Missing prompt");
  next.prompt.target = { x: -2048, y: 4096, z: 300 };
  const received = applyField(fieldChange(next, initial), initial);
  expect(received).toEqual(next);
  const back = { ...initial, tick: next.tick + 1 };
  expect(applyField(fieldChange(back, received), received)).toEqual(back);
});

test("reject malformed field data before replacing the baseline", () => {
  for (const changes of [
    { place: { matrix: [1] } },
    { place: { time: null } },
    { actors: [{ body: { model: "4" } }] },
    { actors: [{ activity: { kind: "missing" } }] },
    { actors: initial.actors.concat(initial.actors) },
    { actors: [] },
    { leader: "missing" },
    { prompt: { target: "missing" } },
    { prompt: { target: { x: 1, y: 2 } } },
    { place: { focus: { x: 0, y: NaN, z: 0 } } },
    { place: { id: 5 } },
    { steering: Number.NaN },
    { tick: 10 },
  ])
    expect(() => applyField({ after: 7, changes: { tick: 8, ...changes } }, initial)).toThrow();
  expect(() => applyField({ start: initial, drawing: [] })).toThrow();
  expect(() => applyField({ start: { ...initial, place: { ...initial.place, camera: [] } } })).toThrow();
  expect(applyField({ start: initial })).toEqual(initial);
});

test("the field owns its surface across a hold and clears native baselines on return", () => {
  const rom = new Rom(() => new Uint8Array(512)),
    encoder = new Encoder(new ArtIndex(rom)),
    decoder = new Decoder(new ArtReader(rom));
  const shown: Shown = {
    memory: new Uint8Array(0x07000800),
    frame: 1,
    drawingNumber: 4,
    drawing: Uint32Array.of(0x110, 1),
    scene: { screen: "pages", map: "test", place: 1 },
    movie: null,
  };
  shown.memory[0x04000001] = 1;
  const before = decoder.decode(encoder.encode(shown, [], 0));
  const field = {
    facts: initial,
    step: true,
    accepted: 1,
    language: 1,
    locked: false,
    fade: 0,
    hud: true,
    map: true,
  };
  const next: Shown = {
    ...shown,
    frame: 2,
    field,
    scene: { ...shown.scene, screen: "field" },
    drawing: new Uint32Array(),
  };
  expect(() => encoder.encode({ ...next, drawing: shown.drawing }, [], 0)).toThrow("Competing");
  const score = {
    song: { kind: "field" as const, id: 2, tick: 40, from: 6, level: 63, effects: 85 },
    effects: [{ door: 1, travel: true }],
  };
  const emit = (value: typeof score) =>
    new Encoder(new ArtIndex(rom)).encode({ ...next, field: { ...field, score: value } }, [], 1);
  expect(new Decoder(new ArtReader(rom)).decode(emit(score)).field?.score).toEqual(score);
  expect(() =>
    new Decoder(new ArtReader(rom)).decode(emit({ ...score, song: { ...score.song, from: 41 } })),
  ).toThrow("Invalid field frame");
  const packet = encoder.encode(next, [], 1).slice();
  expect(() => decoder.decode(Uint8Array.from([...packet, 1]))).toThrow();
  const start = decoder.decode(packet);
  expect(start.field).toEqual(field);
  expect(start.memory).toHaveLength(0);
  expect(start.drawing).toHaveLength(0);
  expect(decoder.tick(encoder.encode({ ...next, frame: 3, hold: true }, [], 1))).toHaveProperty("hold");
  const resume = encoder.encode({ ...next, frame: 4, field: { ...field, step: false } }, [], 1);
  expect(resume.length).toBeLessThan(packet.length);
  expect(decoder.decode(resume).field?.facts).toBe(start.field?.facts);
  const delta = encoder.encode(
    { ...next, frame: 5, field: { ...field, facts: { ...initial, tick: 8 } } },
    [],
    1,
  );
  expect(() => new Decoder(new ArtReader(rom)).decode(delta)).toThrow();
  expect(decoder.decode(delta).field?.facts.tick).toBe(8);
  const at = { ...initial, tick: 9, place: { ...initial.place, elapsed: 65536 } };
  const clock = encoder.encode({ ...next, frame: 6, field: { ...field, facts: at } }, [], 1).slice();
  expect(clock.length).toBeLessThan(14);
  expect(decoder.decode(clock).field?.facts).toEqual(at);
  expect(() => decoder.decode(clock)).toThrow();
  const panel: Shown = { ...next, frame: 7, field: { ...field, facts: at, overlay: true } };
  shown.memory[0x04000001] = 7;
  shown.memory[0x04001001] = 2;
  const layer = encoder.encode(panel, [], 1).slice();
  const update = decoder.decode(layer);
  expect(update.field?.overlay).toBe(true);
  expect(update.memory.map((m) => m.address)).toEqual([0x04000000]);
  expect(update.memory[0]?.data[1]).toBe(7);
  expect(decoder.decode(encoder.encode({ ...panel, frame: 8 }, [], 1)).memory).toHaveLength(0);
  const closed = { ...next, frame: 9, field: { ...field, facts: at } };
  expect(decoder.decode(encoder.encode(closed, [], 1)).field?.overlay).toBeUndefined();
  expect(decoder.decode(encoder.encode({ ...panel, frame: 10 }, [], 1)).memory).toEqual(update.memory);
  shown.memory[0x04000001] = 1;
  shown.memory[0x04001001] = 0;
  const after = decoder.decode(encoder.encode({ ...shown, frame: 11 }, [], 1));
  expect(after.field).toBeUndefined();
  expect(after.drawing).toEqual(before.drawing);
  expect(after.memory.at(-1)).toEqual(before.memory.at(-1));
});

test("signed poses, contacts and door state persist until a cut", () => {
  const start: Field = {
    ...initial,
    steering: -6434,
    contacts: {
      step: true,
      paused: false,
      accepted: 1,
      pieces: [[1, 0, 0, -12, 50, 6434, 4]],
      pose: { x: -300000, y: 12, z: 123456, yaw: 19302, target: 0, speed: -7, moving: false },
      blockers: [
        { x: -299777, y: 14, z: 123456, radius: 4096 },
        { x: -299800, y: 14, z: 123000, boss: 6144 },
        { x: 12, y: 0, z: 0, pot: true },
        { x: 70, y: 1, z: 0, chest: -1, closed: false },
        { x: 71, y: 2, z: 3, chest: 0, closed: true },
      ],
    },
  };
  const send = (facts: Field, prior?: Field) =>
    applyField(JSON.parse(JSON.stringify(fieldChange(facts, prior))), prior);
  const first = send(start);
  expect(first.contacts).toEqual(start.contacts);
  const moved = structuredClone(start);
  if (!moved.contacts) throw Error("No contacts");
  moved.tick++;
  moved.contacts.blockers = [];
  delete moved.prompt;
  const next = send(moved, first);
  expect(next.contacts?.pieces).toBe(first.contacts?.pieces);
  expect(next.contacts?.blockers).toEqual([]);
  expect(next.prompt).toBeUndefined();
  expect(first.contacts?.blockers.length).toBe(5);
  moved.tick++;
  const door = moved.contacts.pieces[0];
  if (!door) throw Error("No door");
  door[6] |= 1;
  const open = send(moved, next);
  expect(open.contacts?.pieces[0]?.[6]).toBe(5);
  expect(first.contacts?.pieces[0]?.[6]).toBe(4);
  moved.tick++;
  delete moved.contacts;
  expect(send(moved, open).contacts).toBeUndefined();
});

test("ordered scene cues survive clock-only packets, replay gaps, reconnect and exit", () => {
  const rom = new Rom(() => new Uint8Array(512)),
    art = new ArtIndex(rom);
  const encoder = new Encoder(art),
    decoder = new Decoder(new ArtReader(rom));
  const frame = (tick: number, stage?: SceneStage): Shown => ({
    frame: tick + 1,
    memory: new Uint8Array(),
    drawing: new Uint32Array(),
    drawingNumber: 0,
    movie: null,
    scene: { screen: "field", map: "test", place: 1 },
    field: {
      facts: initial,
      fade: 0,
      accepted: 0,
      step: false,
      language: 1,
      hud: true,
      map: true,
      locked: true,
      ...(stage && { stage }),
    },
  });
  const cue = (command: number, ...args: number[]): SceneCue => ({ command, args, participants: [] });
  const first = foldStage(
    undefined,
    0,
    [cue(726, 13), cue(300), cue(303, 1, 2, 3)],
    [
      [
        7,
        {
          kind: 2,
          object: 160,
          npc: null,
          position: [1, 2, 3],
          rotation: [0, 7, 0],
          scale: [1, 1, 1],
          alpha: 30,
          radius: 5,
        },
      ],
    ],
  );
  const second = foldStage(first, 1, [cue(728, 12, 2), cue(728, 23, 2)]);
  const send = (i: number, stage?: SceneStage) => encoder.encode(frame(i, stage), [], 0).slice();
  expect(decoder.decode(send(0, first)).field?.stage).toEqual(first);
  const update = send(1, second);
  const received = decoder.decode(update).field;
  expect(received?.stage?.sound?.loops?.[2]?.id).toBe(23);
  expect(received?.score?.effects).toEqual([
    { group: 13, id: 12, handle: 2 },
    { group: 13, id: 23, handle: 2 },
  ]);
  expect(() => decoder.decode(update)).toThrow("Missing scene update");
  const repeat = send(2, second);
  expect(repeat.length).toBeLessThan(update.length);
  const unchanged = decoder.decode(repeat).field;
  expect(unchanged?.stage).toEqual(second);
  expect(unchanged?.score).toBeUndefined();
  const copy: SceneStage = JSON.parse(JSON.stringify(second));
  expect(copy.camera).toBeDefined();
  expect(copy.actors?.[7]?.position).toEqual([1, 2, 3]);
  const attach = new Encoder(art).encode(frame(2, copy), [], 0);
  expect(new Decoder(new ArtReader(rom)).decode(attach).field?.stage).toEqual(second);
  const third = foldStage(second, 2, [cue(729, 2)]);
  const fourth = foldStage(third, 3, [cue(710, 4)]);
  expect(decoder.decode(send(3, fourth)).field?.stage).toEqual(fourth);
  expect(decoder.decode(send(4)).field?.stage).toBeUndefined();
});
