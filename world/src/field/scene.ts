import { step } from "@dqix/rom/walk";
import { period } from "../clock.ts";
import type { Hero } from "../hero.ts";
import { required } from "../records.ts";
import { type Action, act, type Calendar, type Scene, type StoryData } from "../story.ts";
import { reduce } from "./map.ts";
import { type Area, arrive, ground, type Places, phases, type Trip } from "./trip.ts";

export type SceneAction =
  | Exclude<Action, { type: "talk" | "arrive" | "fieldTrigger" }>
  | { type: "interact" }
  | { type: "closeBook" };

function context(hero: Hero, data: Places, room: number, entry: number, story: StoryData) {
  const { night, morning, day, evening } = data.cycle;
  return {
    ...story,
    dayThresholds: Float32Array.of(night, morning, day, evening),
    field: {
      ...story.field,
      timeOfDay: phases[period(hero, data.cycle)],
      zoneEntry: entry,
      zoneType: data.list.types.get(room) ?? 0,
      party: "solo" as const,
      partySize: hero.order.length,
    },
  };
}

function applyScene(hero: Hero, trip: Trip, result: ReturnType<typeof act>) {
  trip.scene = result.scene;
  trip.place.time = hero.dayTimer;
  if (result.scene.type === "battle") trip.steps.protectedMap = null;
  for (const e of result.effects) {
    if (e.type === "visible" || e.type === "zoneObject") {
      const group = e.type === "visible" ? (e.group ?? 0) : 0;
      trip.visibility[group] ??= {};
      trip.visibility[group][e.id] = e.on;
    }
    if (e.type === "time" && e.running !== undefined) trip.clockRunning = e.running;
  }
}

// Run arrival triggers before selecting residents and building the collision mesh.
export function enterScene(
  hero: Hero,
  data: Places,
  room: Area,
  state: Parameters<typeof arrive>[3],
  story: StoryData,
  travel: Extract<Scene, { type: "travel" }>,
  now: Calendar,
  start?: Parameters<typeof arrive>[4],
) {
  if (travel.map !== room.id) throw Error("Wrong destination");
  const destination = travel.position;
  const point = destination
    ? { x: required(destination[0]), y: required(destination[1]), z: required(destination[2]) }
    : room.layout.start.point;
  const landing = start ?? { point, yaw: travel.facing ?? room.layout.start.yaw, entry: travel.entry };
  const result = act(
    hero,
    context(hero, data, room.id, travel.entry, story),
    travel,
    {
      type: "arrive",
      map: room.id,
      position: { ...landing.point, facing: landing.yaw },
    },
    now,
  );
  const trip = arrive(hero, data, room, state, landing);
  applyScene(hero, trip, result);
  return { ...result, trip };
}

// The saved prompt owns the target and the counter's dialogue key. No target id
// or position comes from the button that confirms it.
export function sceneStep(
  hero: Hero,
  data: Places,
  trip: Trip,
  story: StoryData,
  input: SceneAction,
  now: Calendar,
) {
  const { scene, pending, leader } = trip;
  const script = context(hero, data, trip.place.id, trip.place.entry, story);
  const { field } = script;
  if (scene.type === "field" && input.type === "interact" && pending?.kind === "book") {
    const { id, facing } = pending;
    leader.yaw = leader.target = reduce(facing);
    if (hero.quick) hero.setPosition({ ...leader, facing: leader.yaw });
    const page = data.books.page(hero, trip.place.map, trip.place.id, id);
    trip.pending = { kind: "reading", id, page };
    return { scene, effects: [], trace: [], events: [trip.pending] };
  }
  if (input.type === "closeBook") {
    if (scene.type !== "field" || pending?.kind !== "reading") throw Error("No open book");
    const events = data.books.close(hero, trip.place.map, trip.place.id, pending.id);
    field.selection = pending.id;
    trip.pending = null;
    const result = act(hero, script, scene, { type: "fieldTrigger", kind: 24 }, now);
    applyScene(hero, trip, result);
    return { ...result, events };
  }
  let action: Action;
  if (input.type === "interact") {
    if (scene.type !== "field" || pending?.kind !== "talk") throw Error("No held conversation");
    const local = trip.people.find((p) => p.npc === pending.npc);
    if (!local) throw Error("Missing speaker");
    const { x, y, z } = local.actor.point;
    field.npcPosition = [x, y, z];
    field.message = pending.key;
    action = { type: "talk", npc: pending.npc };
    if (hero.quick) hero.setPosition({ ...leader, facing: leader.yaw });
  } else {
    if (pending) throw Error("Resolve the field prompt first");
    action = input;
  }
  const result = act(hero, script, scene, action, now);
  if (action.type === "talk") {
    if (hero.position) leader.yaw = leader.target = hero.position.facing;
    trip.pending = null;
  }
  applyScene(hero, trip, result);
  return { ...result, events: [] };
}

// The final scripted position can be above the ground. Resolve one neutral
// stride before giving the controller back, without firing new prompts.
export function landScene(hero: Hero, data: Places, room: Area, trip: Trip) {
  const pos = required(hero.position ?? undefined);
  trip.leader = step(
    { ...pos, yaw: pos.facing, target: pos.facing, speed: 0, moving: false },
    0,
    ground(hero, data, room, trip),
    [],
  );
  hero.setPosition({ ...trip.leader, facing: trip.leader.yaw });
}
