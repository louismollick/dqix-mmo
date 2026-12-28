import { normalize, type Point, Q, sub } from "@dqix/rom/contact";
import type { Hero } from "../hero.ts";
import { rotate } from "./map.ts";

export function voyage(hero: Hero) {
  const { point, yaw } = hero.ship;
  return {
    previous: point,
    distance: 0,
    pushes: 0,
    pose: { ...point, yaw, target: yaw, speed: 0, moving: false },
  };
}
type Voyage = ReturnType<typeof voyage>;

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
