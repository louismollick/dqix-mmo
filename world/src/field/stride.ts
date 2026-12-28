import { add, div, type Point, Q, scale, sub } from "@dqix/rom/contact";
import { type Pose, SPEED_CHANGE, STEP } from "@dqix/rom/walk";
import type { Hero } from "../hero.ts";

// Called once per moving field update, outside cutscenes and ladders.
// Each poisoned member starts due immediately and skips 80 strides after a hit.
export function walkingPoison(hero: Hero, countdowns: number[], guest = false) {
  const events = [];
  for (const [i, id] of hero.order.entries()) {
    const member = hero.party(i);
    if (member.status.has(0) || !member.status.has(1)) continue;
    const left = countdowns[id] ?? 0;
    countdowns[id] = left ? left - 1 : 80;
    if (left) continue;
    const hp = member.stat("hp");
    const after = guest ? 1 : Math.max(1, hp - 1);
    if (after !== hp) {
      member.setStat("hp", after);
      events.push({ kind: "poison" as const, member: id, amount: hp - after });
    }
  }
  return events;
}

// A wireless position update sends the high bits of the coordinates.
// Only the receiving player's copy of the other body moves toward that target.
export function visitTarget(p: Point) {
  const fixed = (x: number) => (x >> 7) << 7;
  return { x: fixed(p.x), y: fixed(p.y), z: fixed(p.z) };
}
type Body = Point & { speed: number };
function length({ x, y, z }: Point) {
  return Math.round(Math.hypot(x, y, z));
}
export function approachVisitor(p: Body, target: Point, ticks: number): Body {
  const offset = sub(target, p);
  const distance = length(offset);
  if (!distance || distance > Q) return { ...target, speed: 0 };
  const change = (SPEED_CHANGE / 2) * ticks;
  const speed = p.speed <= distance ? Math.min(STEP / 2, p.speed + change) : Math.max(0, p.speed - change);
  const direction = scale(offset, div(Q, distance));
  return { ...add(p, scale(direction, Math.min(distance, speed * ticks))), speed };
}

// The first contact with each standing party member stops acceleration.
// Remaining in contact doesn't stop the next stride.
export function touchVisitors(leader: Pose, others: readonly (Point | null)[], previous: number) {
  let mask = 0;
  for (const [i, other] of others.entries()) {
    if (other && length(sub(leader, other)) <= Q) mask |= 1 << i;
  }
  if (mask & ~previous) leader.speed = 0;
  return mask;
}
