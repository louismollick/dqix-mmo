import { angle, type Point, Q } from "@dqix/rom/contact";
import { advance, land, type Pose, type Terrain } from "@dqix/rom/walk";
import type { Climbing } from "./ladder.ts";
import { reduce } from "./map.ts";

type Footprint = Pick<Point, "x" | "z">;
const distance = (a: Footprint, b: Footprint) => Math.round(Math.hypot(a.x - b.x, a.z - b.z));
export function companion(pose: Pose) {
  return { pose: { ...pose }, limit: 393, fade: 0, alpha: 31, newest: 0, next: 0, trail: [] as Footprint[] };
}
export type Companion = ReturnType<typeof companion>;

// The separate field object keeps its own facing across transfers (02037d88).
export function follower(leader: Pose, yaw = 0) {
  const { x, y, z } = leader;
  return companion({ x, y, z, yaw, target: yaw, moving: false, speed: 0 });
}

export function fieldFollowers(trip: { companions: Companion[]; follower: Companion | null }) {
  return trip.follower ? [...trip.companions, trip.follower] : trip.companions;
}

// Each party member follows the one immediately ahead, recording a new
// footprint only when far enough away. The next stride uses this target.
export function follow(member: Companion, ahead: Pose, deadPair: boolean, busy = false, falling = false) {
  const { pose, trail } = member;
  if (!trail.length) {
    if (!ahead.moving) {
      pose.moving = false;
      return;
    }
    trail.push({ x: ahead.x, z: ahead.z });
  }
  const last = trail[member.newest];
  if (!last) throw Error("Missing newest footprint");
  const remaining = () => (member.newest - member.next + 16) % 16;
  const spacing = deadPair && remaining() <= 2 ? 3686 : 2048;
  if (distance(ahead, last) > spacing) {
    member.newest = (member.newest + 1) % 16;
    trail[member.newest] = { x: ahead.x, z: ahead.z };
  }
  const left = remaining();
  member.limit = left > 2 ? 589 : left <= 1 ? 157 : 393;
  pose.moving = !falling && (left > 0 || (!busy && distance(ahead, pose) > spacing + 2867));
  if (!pose.moving && !falling) return;
  const target = trail[member.next];
  if (!target) throw Error("Missing next footprint");
  if (falling) pose.target = pose.yaw = ahead.yaw;
  else pose.target = reduce(angle(target.x - pose.x, target.z - pose.z));
  if (distance(target, pose) <= 2048 && left) member.next = (member.next + 1) % 16;
}

export function walkCompanion(member: Companion, ahead: Pose, ground: Terrain, deadPair: boolean) {
  const before = member.pose;
  // 02037d88 waits for this member's own speed before the 100 ms fade.
  // Truncating each 33/34 ms update advances the inherited alpha by ten.
  if (member.alpha < 31 && (member.alpha || before.speed > 0)) member.alpha = Math.min(31, member.alpha + 10);
  member.pose = advance(before, member.limit, 204, 3216);
  follow(member, ahead, deadPair, false, !!before.fall);
  member.pose = land(before, member.pose, ground, [], false);
}

// All followers target the leader directly while fading, then start a
// new trail together at the landing, even if they had not caught up.
export function followClimb(
  member: Companion,
  leader: Pose,
  phase: Climbing["step"]["phase"],
  ticks: number,
) {
  const { pose } = member;
  if (phase === "travel") return;
  if (phase === "mount" || phase === "climb") {
    pose.target = reduce(angle(leader.x - pose.x, leader.z - pose.z));
    pose.moving = distance(pose, leader) >= Q;
    if (pose.moving) member.limit = 393;
    member.alpha = 31 - member.fade;
    member.fade = Math.min(31, member.fade + Math.trunc(1.5 * ticks));
    return;
  }
  member.fade = member.newest = member.next = member.trail.length = 0;
  member.alpha = 31;
  pose.x = leader.x;
  pose.y = leader.y;
  pose.z = leader.z;
  pose.moving = false;
}

export function approachLadder(
  member: Companion,
  leader: Pose,
  phase: Climbing["step"]["phase"],
  ticks: number,
  geom: Terrain,
) {
  const before = member.pose;
  member.pose = advance(before, member.limit, 204, 1608 * ticks);
  followClimb(member, leader, phase, ticks);
  if (phase === "mount" || phase === "climb") member.pose = land(before, member.pose, geom, [], false);
}
