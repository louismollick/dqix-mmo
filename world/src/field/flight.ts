import { div, floorContact, Q } from "@dqix/rom/contact";
import { advance, signed, type Terrain } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";
import { reduce } from "./map.ts";
import { nearestLanding, wrapChart } from "./ship.ts";
import type { Area, Places, Trip, Walk } from "./trip.ts";

export function takeOff(data: Places, trip: Trip) {
  const id = trip.place.id;
  const origin = data.list.origins.get(id);
  if (!origin) return null;
  const outside = id >= 20000 && id <= 29999;
  if (!outside && !data.exteriors.has(id)) return null;
  const x = outside ? div(trip.leader.x + origin.x, 6 * Q) : origin.x;
  const z = outside ? div(trip.leader.z + origin.z, 6 * Q) : origin.z;
  return { map: 10100, point: { x, y: 0, z }, yaw: 12868 };
}

// The engine moves first. A new heading is applied instantly, up to one
// steering increment per update. The train moves even without input.
export function fly(trip: Trip, geom: Terrain, input: Walk, ticks: number) {
  const { yaw } = input;
  if (yaw !== null && (!Number.isInteger(yaw) || yaw < 0 || yaw > 25736)) throw RangeError("Invalid heading");
  trip.tick++;
  const pose = advance(trip.leader, 0x1eb, 0, 0, ticks);
  pose.y = 10 * Q;
  pose.speed = 0x1eb;
  pose.moving = true;
  if (yaw !== null) {
    const delta = signed(yaw - pose.yaw);
    pose.target = pose.yaw = reduce(pose.yaw + Math.max(-0xcc, Math.min(0xcc, delta)));
  }
  wrapChart(pose);
  // Probe half a unit above to forty units below the locomotive. floorContact
  // normally stops ten units below the probe, so shift its origin down thirty.
  const block = geom.blocks[0];
  if (block) {
    const local = { x: pose.x - block.x, y: pose.y - block.y - 30 * Q, z: pose.z - block.z };
    const floor = floorContact(block.query(local.x, local.z), local, 0, 0, 30 * Q + Q / 2);
    if (floor?.surface) pose.surface = floor.surface;
  }
  trip.leader = pose;
  if (!input.examine && !input.carriage) return [];
  const bits = pose.surface?.[0] ?? 0;
  const map =
    bits & (31 << 21) ? 20000 + (bits & 31) * 100 + ((bits >>> 5) & 31) * 10 + ((bits >>> 10) & 31) : null;
  trip.pending = { kind: "flight", choice: input.examine ? "land" : "carriage", map };
  return [trip.pending];
}

export function flightReply(hero: Hero, trip: Trip, accept: boolean) {
  const prompt = trip.pending;
  if (trip.place.id !== 10100 || trip.scene.type !== "field" || prompt?.kind !== "flight")
    throw Error("No flight prompt");
  trip.pending = null;
  if (prompt.choice === "land" && (!accept || prompt.map === null)) {
    trip.pending = { ...prompt, choice: "return", ...(accept && { blocked: true as const }) };
    return;
  }
  if (!accept) return;
  if (prompt.choice === "carriage") {
    trip.scene = {
      type: "travel",
      map: 0x1901,
      entry: -1,
      mode: 0,
      position: [0x3800, 0x999, -0x3800],
      facing: 0x25c2,
    };
    return;
  }
  const stop = prompt.choice === "return" ? 3 : 0;
  hero.setTrainStop(stop, false);
  hero.departures = Math.min(255, hero.departures + 1);
  if (stop === 3) trip.scene = { type: "event", id: 0x7346 };
  else if (prompt.map !== null) trip.scene = { type: "travel", map: prompt.map, entry: -1, mode: 0 };
}

export function touchDown(data: Places, room: Area, trip: Trip) {
  const origin = data.list.origins.get(room.id);
  if (!origin) throw Error("Missing landing area");
  const feature = nearestLanding(room.layout.features, origin, trip.leader, 11);
  if (!feature) throw Error("Missing landing point");
  return { point: feature.center, yaw: feature.facing, entry: -1 };
}

// A station already occupied by the train is an ordinary map transfer.
// Travelling between stops queues the departure and arrival scripts in order.
export function station(hero: Hero, trip: Trip, stop: number) {
  const scene = trip.scene;
  if (scene.type !== "service" || scene.name !== "starflight") throw Error("No station menu");
  const [mode, ...options] = scene.args;
  if (
    !Number.isInteger(stop) ||
    stop < 1 ||
    stop > 5 ||
    !(options.length ? options : [1, 2, 3, 4]).includes(stop)
  )
    throw RangeError("Unavailable stop");
  const from = hero.trainStop;
  if (from === stop) {
    const exit = (map: number, x: number, y: number, z: number, facing = 0) => ({
      type: "travel" as const,
      map,
      entry: 0,
      mode: 0,
      position: [x, y, z],
      facing,
    });
    switch (stop) {
      case 1:
        trip.scene = exit(0x1198, -0xd000, 0x4333, -0xd000);
        break;
      case 2:
        trip.scene = exit(0x4e27, -0x2b000, 0x14cc, -0x22000);
        break;
      case 3:
        trip.scene = exit(0x10cd, 0, -0x6ccc, 0, 0x3244);
        break;
      case 4:
        trip.scene = exit(0x4e42, 0x4000, 0x14cc, 0x41000);
        break;
      case 5:
        trip.scene = exit(0x1130, 0, -0x5ccc, 0x1000, 0x3244);
        break;
    }
  } else {
    const first = [0, 0x7342, stop === 4 ? 0x733c : 0x734b, 0x7345, stop === 2 ? 0x733f : 0x734c, 0x7348][
      from
    ];
    let second = [0, 0x7343, 0x733d, 0x7346, 0x7340, 0x7349][stop];
    const { chapter, step, subStep } = hero.story;
    if (
      chapter === 10 &&
      step === 8 &&
      subStep === 1 &&
      !mode &&
      stop === 1 &&
      [4, 5, 6, 7, 8, 9, 10].every((i) => hero.flags.has(i))
    )
      second = 0x7080;
    if (chapter === 17 && step === 1 && subStep === 1 && mode === 1 && stop === 3 && hero.flags.has(21))
      second = 0x721a;
    if (!second) throw Error("Unknown station");
    trip.scene = first ? { type: "event", id: first, nextEvent: second } : { type: "event", id: second };
  }
  hero.setTrainStop(stop, false);
}
