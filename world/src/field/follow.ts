import { angle, type Point } from "@dqix/rom/contact";
import { advance, land, type Pose, type Terrain } from "@dqix/rom/walk";
import { reduce } from "./map.ts";

type Footprint = Pick<Point, "x" | "z">;
const distance = (a: Footprint, b: Footprint) => Math.round(Math.hypot(a.x - b.x, a.z - b.z));
export function companion(pose: Pose) {
  return { pose: { ...pose }, limit: 393, newest: 0, next: 0, trail: [] as Footprint[] };
}
export type Companion = ReturnType<typeof companion>;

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
  member.pose = advance(before, member.limit, 204, 3216);
  follow(member, ahead, deadPair, false, !!before.fall);
  member.pose = land(before, member.pose, ground, [], false);
}
