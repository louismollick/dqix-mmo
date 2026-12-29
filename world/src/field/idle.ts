import { add, atan2, div, type Point, Q, scale, sub } from "@dqix/rom/contact";
import { draw, type LootRandom } from "./loot.ts";
import { reduce, rotate } from "./map.ts";
import type { Placement, roster } from "./people.ts";

type Local = ReturnType<typeof roster>[number];
export type Person = {
  npc: number;
  point: Point;
  yaw: number;
  facing: number;
  target: Point | null;
  wait: number;
  idle: number;
  waypoint: number;
  flags: number;
};
const pause = (r: LootRandom) => 2000 + (draw(r) % 2000);
const model = (local: Local) => local.type === 2 || local.type === 5;
export function personYaw(local: Local, angle: number) {
  return model(local) ? angle : angle & ~255;
}
export function person(local: Local, r: LootRandom): Person {
  const p = local.placement,
    wait = pause(r),
    yaw = personYaw(local, p.yaw);
  // The sprite's initial animation offset consumes the next draw.
  if (!model(local)) draw(r);
  return {
    npc: p.npc,
    point: { ...p.point },
    yaw,
    facing: yaw,
    target: null,
    wait: p.flags & 8 ? 0 : wait,
    idle: 0,
    waypoint: p.path.length - 1,
    flags: p.flags,
  };
}
const length = (d: Point) => Math.round(Math.hypot(d.x, d.y, d.z));
function destination(a: Person, p: Placement, r: LootRandom) {
  if (p.path.length) {
    const current = p.path[a.waypoint];
    if (!current) throw Error("No NPC waypoint");
    if (length(sub(current, a.point))) return current;
    const skip = p.movement === 9 ? draw(r) % (p.path.length - 1) : 0;
    a.waypoint = (a.waypoint + 1 + skip) % p.path.length;
    return p.path[a.waypoint];
  }
  const [right, near, left, far] = p.bounds;
  if (right === undefined || near === undefined || left === undefined || far === undefined)
    throw Error("Missing NPC bounds");
  const line = p.movement === 8,
    dir = rotate({ x: 0, y: 0, z: Q }, p.direction);
  const u = Math.abs(dir.x),
    v = Math.abs(dir.z) * (p.direction < 0x191e || (p.direction > 0x323d && p.direction < 0x4b5c) ? 1 : -1);
  const choices: Point[] = [];
  const { x, y, z } = a.point;
  if (x < right) choices.push({ x: line ? u : Q, y: 0, z: line ? v : 0 });
  if (z < near) choices.push({ x: line ? u : 0, y: 0, z: line ? v : Q });
  if (x > left) choices.push({ x: line ? -u : -Q, y: 0, z: line ? -v : 0 });
  if (z > far) choices.push({ x: line ? -u : 0, y: 0, z: line ? -v : -Q });
  const offset = choices[draw(r) % choices.length];
  if (!offset) return;
  return add({ x: Math.max(left, Math.min(x, right)), y, z: Math.max(far, Math.min(z, near)) }, offset);
}

export function idle(a: Person, local: Local, r: LootRandom, ms: number, ticks: number, paused = false) {
  if (a.flags & 0x8000) return;
  const p = local.placement;
  if (a.target) {
    const delta = sub(a.target, a.point),
      d = length(delta);
    if (p.speed < d) a.point = add(a.point, scale(delta, div(p.speed, d)));
    else {
      a.point = { ...a.target };
      a.target = null;
    }
  }
  let change = a.facing - a.yaw;
  if (change > 12868) change -= 25736;
  if (change < -12868) change += 25736;
  const turn = model(local) ? 819 : 804 * ticks;
  a.yaw = reduce(
    change && Math.abs(change) < turn ? a.facing : a.yaw + Math.max(-turn, Math.min(turn, change)),
  );
  a.idle = a.target ? 0 : a.idle + ms;
  if (!paused && !(a.flags & 0x20001) && p.movement && !a.target && a.idle > a.wait) {
    const target = destination(a, p, r);
    if (target) {
      const delta = sub(target, a.point),
        d = length(delta);
      if (d) {
        a.target = { ...target };
        if (!(a.flags & 4)) {
          const facing = scale(delta, div(Q, d));
          const yaw = atan2(facing.x, facing.z);
          a.facing = model(local) ? reduce(yaw) : yaw & ~255;
        }
      }
    }
    a.wait = a.flags & 8 ? 0 : pause(r);
  }
  a.flags &= ~0x20000;
}
