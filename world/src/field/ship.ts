import { normalize, type Point, Q, sub } from "@dqix/rom/contact";
import { advance, type Pose } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";
import { type FieldRandom, next } from "../random.ts";
import { reduce, rotate } from "./map.ts";

export function voyage(hero: Hero) {
  const { point, yaw } = hero.ship;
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
