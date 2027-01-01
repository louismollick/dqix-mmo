import { normalize, type Point, Q, sub } from "@dqix/rom/contact";
import { advance, type Pose, resolve, type Terrain } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";
import { type FieldRandom, next } from "../random.ts";
import { fieldFollowers } from "./follow.ts";
import { type Feature, reduce, rotate } from "./map.ts";
import type { Area, Places, Trip, Walk } from "./trip.ts";

export function voyage(hero: Hero) {
  const { point } = hero.ship;
  const yaw = reduce(hero.ship.yaw);
  const pose: Pose = { ...point, yaw, target: yaw, speed: 0, moving: false };
  return {
    previous: point,
    distance: 0,
    pushes: 0,
    pose,
  };
}
type Voyage = ReturnType<typeof voyage>;

// Unlike the walking party, the bow follows the actual turn, not the
// requested heading. Wrapping must not count as sailing across the map.
export function steer(hero: Hero, ship: Voyage, yaw: number | null, ticks: number) {
  const pose = advance(ship.pose, 0x106, 10 * ticks, 0xc9 * ticks, ticks, "facing");
  pose.moving = yaw !== null;
  if (yaw !== null) pose.target = reduce(yaw);
  const wrap = wrapChart(pose);
  if (wrap) ship.previous = { x: pose.x, y: pose.y, z: pose.z };
  ship.pose = pose;
  hero.sailTo(pose, pose.target);
  return wrap;
}

// The ship counts a step only after three units, but subtracts one unit
// per step. The fractional distance belongs to the running ship, while
// the number of steps to the next encounter belongs to the save card.
export function sailed(hero: Hero, ship: Voyage) {
  const { x, y, z } = sub(ship.pose, ship.previous);
  ship.distance += Math.round(Math.sqrt(x * x + y * y + z * z));
  const steps = Math.trunc(ship.distance / (3 * Q));
  if (steps) {
    hero.seaSteps -= steps;
    ship.distance -= steps * Q;
  }
  ship.previous = { x: ship.pose.x, y: ship.pose.y, z: ship.pose.z };
}

export function approachShore(
  ship: Voyage,
  moving: boolean,
  ticks: number,
  wall?: { normal: Point; surface: number },
) {
  if (!moving || !wall || !(wall.surface & (31 << 21))) {
    ship.pushes = 0;
    return null;
  }
  const facing = rotate({ x: 0, y: 0, z: Q }, ship.pose.yaw);
  const a = normalize(facing.x, 0, facing.z),
    b = normalize(wall.normal.x, 0, wall.normal.z);
  const dot = Math.round((a.x * b.x + a.z * b.z) / Q);
  ship.pushes = dot < -0xc00 ? ship.pushes + ticks : 0;
  if (ship.pushes < 40) return null;
  const bits = wall.surface;
  const kind = (bits >>> 26) & 31;
  const map = 20000 + (bits & 31) * 100 + ((bits >>> 5) & 31) * 10 + ((bits >>> 10) & 31);
  return kind === 1 ? 0x76c : map;
}

// The countdown resets before surprise and formation rolls. Even a surface
// without a matching table starts the original fallback encounter.
export function shipContact(hero: Hero, field: FieldRandom, surface: number) {
  if (!hero.flags.has(0x2b) || hero.seaSteps > 0) return null;
  hero.seaSteps = 30 + Math.min(70, Math.trunc(Math.fround(next(field) * 71)));
  const group = (surface & 31) * 100 + ((surface >>> 5) & 31) * 10 + ((surface >>> 10) & 31);
  return { kind: "seaContact" as const, group };
}

// The Hero and the save record get the position before collision. Only the ship
// gets pushed back, and the encounter countdown uses its corrected position.
export function sail(hero: Hero, trip: Trip, geom: Terrain, input: Walk, ticks: number) {
  const { yaw } = input;
  const ship = trip.ship;
  if (!ship) throw Error("Missing ship");
  if (yaw !== null && (!Number.isInteger(yaw) || yaw < 0 || yaw > 25736))
    throw RangeError("Invalid ship direction");
  trip.tick++;
  steer(hero, ship, yaw, ticks);
  const pose = ship.pose;
  for (const member of [trip.leader, ...fieldFollowers(trip).map((c) => c.pose)])
    Object.assign(member, { x: pose.x, y: pose.y, z: pose.z });
  const hit = resolve(geom, pose, [], null, pose.yaw, undefined);
  let wall: { normal: Point; surface: number } | undefined;
  if (hit) {
    if (hit.wallNormal) {
      // There is one unrotated ocean mesh. The contact keeps the triangle's
      // normal by reference, distinct even on two faces with the same slope.
      const surface = geom.blocks[0]?.query(pose.x, pose.z).find((t) => t.n === hit.wallNormal)?.surface;
      if (surface) wall = { normal: hit.wallNormal, surface: surface[0] };
    }
    Object.assign(pose, { x: hit.x, y: hit.y, z: hit.z });
    if (hit.surface) pose.surface = hit.surface;
  }
  sailed(hero, ship);
  const map = approachShore(ship, yaw !== null, ticks, wall);
  trip.pending =
    input.examine && hero.flags.has(0x2b)
      ? { kind: "cabin" }
      : map !== null
        ? { kind: "shore", map }
        : shipContact(hero, trip.field, pose.surface?.[1] ?? 0);
  return trip.pending ? [trip.pending] : [];
}

export function nearestLanding(
  features: Feature[],
  origin: { x: number; z: number },
  ship: Point,
  kind: 10 | 11,
) {
  const p = { x: ship.x * 6 - origin.x, y: ship.y * 6, z: ship.z * 6 - origin.z };
  let best = 0x0ffff000,
    nearest = best;
  let chosen: Feature | undefined, fallback: Feature | undefined;
  for (let i = features.length - 1; i >= 0; i--) {
    const f = features[i];
    if (f?.kind !== kind) continue;
    const { x, y, z } = sub(f.center, p);
    const distance = Math.round(Math.sqrt(x * x + y * y + z * z));
    if (distance >= best) continue;
    if (distance <= (f.data.type === "mooring" ? f.data.distance : 0)) {
      chosen = f;
      best = distance;
    } else if (distance < nearest) {
      fallback = f;
      nearest = distance;
    }
  }
  return chosen ?? fallback;
}

export function disembark(hero: Hero, data: Places, room: Area) {
  const ship = hero.ship;
  const origin = data.list.origins.get(room.id);
  if (!origin) throw Error("Unknown coastline");
  const port =
    room.id === 0x76c
      ? { type: "mooring" as const, id: 0, point: data.port, yaw: 0x570, landing: null }
      : nearestLanding(room.layout.features, origin, ship.point, 10)?.data;
  if (port?.type !== "mooring") throw Error("Missing mooring");
  const point = port.landing?.point ?? ship.point;
  hero.moveShip({ map: room.id, feature: port.id, ...point });
  hero.atSea = false;
  return { point: port.point, yaw: port.yaw, entry: -1 };
}

export function wrapChart(pose: Point) {
  let wrap = 0;
  if (pose.x >= 0x90000) {
    pose.x -= 0x120000;
    wrap |= 1;
  } else if (pose.x < -0x90000) {
    pose.x += 0x120000;
    wrap |= 2;
  }
  if (pose.z >= 0x70000) {
    pose.z -= 0xe0000;
    wrap |= 4;
  } else if (pose.z < -0x70000) {
    pose.z += 0xe0000;
    wrap |= 8;
  }
  return wrap;
}
