import { expect, test } from "bun:test";
import type { Field } from "./facts.ts";
import { applyField, fieldChange } from "./field.ts";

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
  prompt: { kind: 1, icon: 2, target: "one", start: 4, loaded: 3 },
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
    { place: { id: 5 } },
    { steering: Number.NaN },
    { tick: 10 },
  ])
    expect(() => applyField({ after: 7, changes: { tick: 8, ...changes } }, initial)).toThrow();
  expect(() => applyField({ start: initial, drawing: [] })).toThrow();
  expect(() => applyField({ start: { ...initial, place: { ...initial.place, camera: [] } } })).toThrow();
  expect(applyField({ start: initial })).toEqual(initial);
});
