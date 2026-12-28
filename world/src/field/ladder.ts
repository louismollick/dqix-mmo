import { add, atan2, div, mul, normalize, type Point, Q, scale, sub } from "@dqix/rom/contact";
import { readProgram } from "@dqix/rom/program";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { type Pose, STEP, signed } from "@dqix/rom/walk";
import { commands } from "./archive.ts";
import { contains, type Feature, reduce, rotate, type Zone } from "./map.ts";

const unit = (yaw: number) => {
  const d = rotate({ x: 0, y: 0, z: Q }, yaw);
  return normalize(d.x, 0, d.z);
};
const dot = (a: Point, b: Point) => Math.round((a.x * b.x + a.z * b.z) / Q);

// Two aligned strides arm a climb. The third matching approach starts
// it, using the entry feature's axis for both of the exit offsets.
export function ladder(zone: Zone, leader: Pose, input: number | null, state: { pushes: number }) {
  if (!leader.moving) return;
  const facing = unit(leader.target),
    stick = input === null ? { x: 0, y: 0, z: 0 } : rotate({ x: 0, y: 0, z: Q }, input);
  for (let i = zone.features.length - 1; i >= 0; i--) {
    const f = zone.features[i];
    if (f?.data.type !== "ladder" || !contains(f, leader)) continue;
    const dir = unit(f.facing),
      alignment = dot(dir, facing),
      top = !!(f.data.flags & 1);
    if (top ? alignment >= 0 : alignment <= 0) continue;
    if (state.pushes <= 1) {
      state.pushes = Math.abs(alignment) > 3276 || Math.abs(dot(dir, stick)) > 3276 ? state.pushes + 1 : 0;
      continue;
    }
    state.pushes = 0;
    return pair(zone, f, false);
  }
}

function pair(zone: Zone, f: Feature, resume: boolean) {
  if (f.data.type !== "ladder") return;
  const top = !!(f.data.flags & 1),
    dir = unit(f.facing);
  const id = f.data.entry;
  const other = zone.features.findLast((t) => t.data.type === "ladder" && t.data.group === id);
  if (!other) return;
  const low = top ? other : f,
    high = top ? f : other;
  let yaw = low.facing - 12867;
  if (yaw < 0) yaw += 25735;
  return {
    top,
    facing: f.facing,
    bottom: low.center,
    upper: { ...high.center, y: high.center.y - Q },
    down: { ...(resume ? low.center : add(low.center, { x: -dir.x >> 2, y: 0, z: -dir.z >> 2 })), yaw },
    up: { ...add(high.center, dir), yaw: high.facing },
    low: zone.features.indexOf(low),
    high: zone.features.indexOf(high),
  };
}

// Zone entry preserves the requested horizontal coordinates until the next
// climb update. Its bottom landing is centered, with no approach offset.
export function resumeClimb(
  zone: Zone,
  leader: Pose,
  entry: { group: number; ratio: number },
): Climbing | null {
  if (entry.group < 0 || entry.group === 9999) return null;
  const f = zone.features.findLast((t) => t.data.type === "ladder" && t.data.group === entry.group);
  const route = f && pair(zone, f, true);
  if (!route) return null;
  leader.y = route.bottom.y + mul(route.upper.y - route.bottom.y, entry.ratio);
  leader.yaw = leader.target = reduce(route.facing);
  return { route, step: { phase: "climb" } };
}

export type Ladder = NonNullable<ReturnType<typeof ladder>>;
export type ClimbDirection = "up" | "down" | "hold";

// The lateral coordinates use the unbounded height, even on the last
// step where the local top dismount clamps the vertical coordinate.
export function climb(zone: Zone, l: Ladder, height: number, direction: ClimbDirection) {
  const { bottom, upper } = l;
  const y = height + (direction === "up" ? 245 : direction === "down" ? -245 : 0),
    ratio = div(y - bottom.y, upper.y - bottom.y);
  const point = {
    x: bottom.x + mul(upper.x - bottom.x, ratio),
    y,
    z: bottom.z + mul(upper.z - bottom.z, ratio),
  };
  const top = y > upper.y;
  if (!top && y >= bottom.y) return { phase: "climb", point } as const;
  const exit = top ? l.high : l.low;
  const feature = zone.features[exit]?.data;
  if (feature?.type !== "ladder") throw Error("Missing ladder exit");
  if (feature.destination) return { phase: "travel", point, exit } as const;
  if (top) return { phase: "over", point: { ...point, y: upper.y } } as const;
  return { phase: "walk", point, target: l.down } as const;
}

export function approach(l: Ladder, point: Point) {
  const d = sub(l.top ? { ...l.upper, y: l.upper.y + Q } : l.bottom, point);
  const dir = normalize(d.x, d.y, d.z);
  return reduce(atan2(dir.x, dir.z));
}

// At the foot the clip advances twice more *after* sampling progress.
// It may already have stopped even if progress is still short of Q.
export function mount(l: Ladder, from: Point, progress: number, stopped: boolean) {
  const target = l.top ? { ...l.upper, y: l.upper.y - 163 } : { ...l.bottom, y: l.bottom.y + 81 };
  if (stopped) return { phase: "climb", point: target } as const;
  return { phase: "mount", point: add(from, scale(sub(target, from), progress)) } as const;
}

export function climbOver(l: Ladder, from: Point, progress: number, stopped: boolean) {
  const point = { x: from.x, y: from.y + (progress ? mul(l.up.y - from.y, 409) : 0), z: from.z };
  if (stopped) return { phase: "walk", point, target: l.up } as const;
  return { phase: "over", point } as const;
}

export function walkOff(from: Point, target: Point, speed: number) {
  const delta = sub(target, from);
  const distance = Math.round(Math.hypot(delta.x, delta.y, delta.z));
  if (distance < speed) return { done: true, point: { x: target.x, y: target.y, z: target.z } };
  return { done: false, point: add(from, scale(delta, div(speed, distance))) };
}

type Clip = { duration: number; rate: number };
export function ladderClips(rom: Rom, modules = readProgram(rom)) {
  // All Hero models share the ladder timing. Read one field animation
  // package and look up its clips using the names used by the action.
  const parts = unfold(rom.file("data/pack_lv5/chara_pc.gp2"))[65]?.();
  const config = parts?.[4];
  const main = modules.find((m) => m.name === "main");
  if (!parts || !config || !main) throw Error("Missing Hero animation package");
  const clip = (address: number): Clip => {
    const at = address - main.base;
    const name = latin1(main.bytes.subarray(at, main.bytes.indexOf(0, at)));
    // Animation3D takes the rate from BCFG, but the duration from
    // the joint clip. The configured interval can include an extra frame.
    for (const part of parts) {
      if (latin1(part.subarray(0, 4)) !== "BCA0") continue;
      const v = view(part),
        block = v.getUint32(16, true),
        dict = block + 8;
      const entry = dict + v.getUint16(dict + 6, true);
      const key = entry + v.getUint16(entry + 2, true);
      if (latin1(part.subarray(key, part.indexOf(0, key))) !== name) continue;
      const anim = block + v.getUint32(entry + 4, true);
      for (const row of commands(config))
        if (row.op === 102 && row.text(0) === name)
          return { duration: (v.getUint16(anim + 4, true) - 1) * Q, rate: row.fixed(3) };
    }
    throw Error("Missing ladder animation");
  };
  return { mount: clip(0x20efb44), over: clip(0x20efb5a) };
}

// The first update displays the initial pose. A preceding blend, if
// any, consumes whole updates before the clip's own clock starts.
export function clipClock(blend = 0) {
  return { blend, time: -1 };
}
export function advanceClip(clock: ReturnType<typeof clipClock>, clip: Clip, ms: number, fast: boolean) {
  const delta = Math.trunc(Math.fround(ms / 17) * Q);
  const step = () => {
    if (clock.blend > 0) clock.blend = Math.max(0, clock.blend - ms);
    else if (clock.time < 0) clock.time = 0;
    else clock.time = Math.min(clip.duration, clock.time + mul(clip.rate, delta));
  };
  step();
  const progress = div(Math.max(0, clock.time), clip.duration);
  if (fast) {
    step();
    step();
  }
  return { progress, stopped: clock.time === clip.duration };
}

type ClimbStep =
  | { phase: "mount"; from: Point; clock: ReturnType<typeof clipClock> }
  | { phase: "climb" }
  | { phase: "over"; clock: ReturnType<typeof clipClock> }
  | { phase: "travel"; exit: number }
  | { phase: "walk"; target: Point & { yaw: number } };
export type Climbing = { route: Ladder; step: ClimbStep };

export function beginClimb(route: Ladder, leader: Pose, blend = 200): Climbing {
  const { x, y, z } = leader;
  leader.moving = false;
  leader.speed = 0;
  leader.target = approach(route, leader);
  return { route, step: { phase: "mount", from: { x, y, z }, clock: clipClock(blend) } };
}

// One game update while the action owns the leader. A cross-map exit
// holds the feature until the next update can submit the travel request.
export function stepClimb(
  zone: Zone,
  clips: ReturnType<typeof ladderClips>,
  action: Climbing,
  leader: Pose,
  direction: ClimbDirection,
  ms: number,
  ticks: number,
) {
  const { route, step } = action;
  const delta = signed(leader.target - leader.yaw);
  const limit = 804 * ticks;
  leader.yaw = reduce(leader.yaw + Math.max(-limit, Math.min(limit, delta)));
  if (step.phase === "travel") {
    const exit = zone.features[step.exit]?.data;
    if (exit?.type !== "ladder" || !exit.destination) throw Error("Missing ladder destination");
    return {
      kind: "travel",
      arrival: {
        ...exit.destination,
        ladder: { group: exit.flags & 4 ? exit.option : 9999, ratio: exit.flags & 4 ? exit.facing : 0 },
      },
    } as const;
  }
  if (step.phase === "walk") {
    const result = walkOff(leader, step.target, STEP / 2);
    Object.assign(leader, result.point);
    if (result.done) {
      leader.moving = false;
      return { kind: "landed" } as const;
    }
    return;
  }
  if (step.phase === "mount") {
    const sample = advanceClip(step.clock, clips.mount, ms, !route.top);
    const next = mount(route, step.from, sample.progress, sample.stopped);
    Object.assign(leader, next.point);
    leader.target = reduce(route.facing);
    if (next.phase === "climb") action.step = { phase: "climb" };
    return;
  }
  if (step.phase === "climb") leader.target = leader.yaw = reduce(route.facing);
  const sample = step.phase === "over" ? advanceClip(step.clock, clips.over, ms, false) : null;
  const next = sample
    ? climbOver(route, leader, sample.progress, sample.stopped)
    : climb(zone, route, leader.y, direction);
  Object.assign(leader, next.point);
  if (next.phase === "over" && step.phase === "climb") action.step = { phase: "over", clock: clipClock() };
  if (next.phase === "travel") action.step = { phase: "travel", exit: next.exit };
  if (next.phase === "walk") {
    action.step = { phase: "walk", target: next.target };
    leader.target = reduce(next.target.yaw);
    leader.moving = true;
  }
}
