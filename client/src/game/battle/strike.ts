import { cellPosition } from "@dqix/rom/battle-placement";
import { add, angle, div, mul, normalize, type Point, scale, sub } from "@dqix/rom/contact";
import { view } from "@dqix/rom/rom";
import type { Clip, Kit } from "./assets.ts";
import type { Instruction } from "./bact.ts";
import { quantize } from "./lineup.ts";
import type { BattlePlayback, Fighter } from "./player.ts";
import type { trackingCamera } from "./tracking.ts";
import type { battleWalk, WalkingFrame } from "./walk.ts";

const end = (clip: Clip) => (view(clip.bytes).getUint16(4, true) - 1) * 4096;
const advance = (clip: Clip, step: number) =>
  mul(Math.trunc(clip.speed * 4096), Math.trunc((step * 4096) / 17));
const length = (p: Point) => Math.round(Math.hypot(p.x, p.y, p.z));
const fraction = (n: number) => Math.trunc(4096 * (Number.isInteger(n) ? n / 1000 : n));

// Resolve just the opening movement of a basic strike. An action can choose
// different clips for near and far targets, even with the same weapon.
function swing(program: Instruction[], gap: number, doubleStrike = false) {
  const effects = new Map<number, string>();
  let animation: string | undefined,
    approach: { start: number; end: number; gap: number } | undefined,
    effect: string | undefined,
    range: string | undefined;
  let delay = 6; // Wait for the newly framed target before running the script.
  let label: number | undefined;
  for (const {
    op,
    args: [a, b, c],
  } of program) {
    if (label !== undefined) {
      if (op === 10 && a === label) label = undefined;
      continue;
    }
    if (op === 9 && typeof a === "number") {
      const limit = Number(c) * 4096;
      if (
        !b ||
        (b === 23 && doubleStrike) ||
        (b === 1 && gap < limit) ||
        (b === 2 && gap > limit) ||
        (b === 3 && gap <= limit) ||
        (b === 4 && gap >= limit)
      )
        label = a;
    }
    if (op === 19) delay++;
    if (op === 20 && typeof a === "number" && typeof b === "string") effects.set(a, b);
    if (op === 3 && a === 7 && typeof b === "string") animation = b;
    if (op === 5)
      approach = { start: fraction(Number(a)), end: fraction(Number(b)), gap: Math.trunc(Number(c) * 4096) };
    if (op === 21 && typeof a === "number") {
      effect = effects.get(a);
      range = typeof c === "string" ? c : undefined;
    }
    if (op === 26 || op === 61) break;
  }
  const shoot = program.find((c) => c.op === 25);
  const wait = program.find((c) => c.op === 26 && c.args[0] === 7);
  const result = program.find((c) => c.op === 66);
  const offset = program.find((c) => c.op === 118 && c.args[0] === 1);
  const projectile =
    shoot && wait && result && program.some((c) => c.op === 58)
      ? {
          speed: Math.trunc(Number(shoot.args[1]) * 4096),
          progress: Math.trunc(Number(wait.args[1] ?? 1) * 4096),
          shot: effects.get(100 + Number(shoot.args[0])),
          impact: effects.get(Number(result.args[0])),
          // Position commands use whole effect units (0.16 world units each).
          offset: Math.trunc(Number(offset?.args[1] ?? 0) * 0x28f),
          threshold: Math.trunc(Number(offset?.args[2] ?? 0)),
        }
      : undefined;
  return { animation, approach, effect, range, delay, projectile };
}

// The same endpoint becomes the actor's position for subsequent actions.
export function lunge(
  actor: Point,
  enemy: Point,
  radii: number,
  program: Instruction[],
  doubleStrike?: boolean,
) {
  const delta = sub(enemy, actor);
  const gap = length(delta) - radii;
  const script = swing(program, gap, doubleStrike);
  const aim = normalize(delta.x, delta.y, delta.z);
  const goal = script.approach ? add(actor, scale(aim, gap - script.approach.gap)) : actor;
  return { script, aim, goal };
}

// The original recomputes distance and fixed-point speed from what remains
// each update. Linear interpolation from the start drifts during the lunge.
function approach(point: Point, goal: Point, remaining: number, step: number) {
  if (remaining <= step) return goal;
  const delta = sub(goal, point);
  const distance = length(delta);
  if (!distance) return goal;
  const amount = mul(distance, Math.trunc(Math.fround(step / remaining) * 4096));
  return add(point, scale(delta, div(amount, distance)));
}

// Successive markers appear every other update and fade independently.
function trail(actor: Point, enemy: Point, aim: Point, width: number, updates: number) {
  const markers: { x: number; z: number; alpha: number }[] = [];
  if (updates < 0 || updates >= 33 || length(sub(enemy, actor)) < width) return markers;
  const start = add(actor, scale(aim, width >> 1));
  const distance = length(sub(enemy, start));
  const count = 1 + Math.floor(div(distance, 0xc00) / 4096);
  const stride = scale(aim, count > 10 ? div(distance, 0xa000) : 0xc00);
  for (let i = 0; i < Math.min(10, count); i++) {
    const age = updates - i * 2;
    if (age < 0 || age >= 15) continue;
    const { x, z } = add(start, scale(stride, i * 4096));
    markers.push({ x: x / 4096, z: z / 4096, alpha: 29 - age * 2 });
  }
  return markers;
}

export function effectTime(kit: Kit, updates: number, step: number, range?: string) {
  const clip = (range ? kit.clips.get(range) : undefined) ?? kit.clips.values().next().value;
  if (!clip || updates < 0) return;
  const time = (clip.start ?? 0) * 4096 + updates * advance(clip, step);
  if (time < (clip.end === undefined ? end(clip) : clip.end * 4096)) return time;
}

export function clipDuration(kit: Kit, animation: string, step: number, progress = 1) {
  const clip = kit.clips.get(animation);
  if (!clip) return;
  const rate = advance(clip, step);
  if (rate > 0) return Math.ceil((end(clip) * progress) / rate);
}

export function strikePose(
  kit: Kit,
  animation: string,
  updates: number,
  step: number,
  loop = false,
): { animation: string; time: number; standWeight?: number } | undefined {
  const clip = kit.clips.get(animation);
  if (!clip) return;
  const rate = advance(clip, step);
  const last = end(clip);
  const time = updates * rate;
  if (animation === "death") return { animation, time: Math.min(last, time) };
  if (loop) return { animation, time: last ? time % last : 0 };
  if (time <= last || !rate) return { animation, time };
  const blend = updates - Math.ceil(last / rate);
  if (blend * step < 200)
    return { animation, time: last, standWeight: Math.trunc((blend * step * 4096) / 200) };
  return strikePose(kit, "stand", Math.max(0, blend - Math.ceil(200 / step) - 1), step, true);
}

// Running begins and ends with a crossfade. The previous step sets the
// clock rate for the next update, even after the actor starts braking.
export function walkPose(kit: Kit, path: WalkingFrame[], updates: number, step: number, standTime: number) {
  const run = kit.clips.get("run"),
    stand = kit.clips.get("stand");
  if (!run || !stand) return;
  const blend = Math.ceil(200 / step);
  const stop = path.findIndex((frame) => !frame.running);
  if (updates < blend)
    return {
      animation: "stand",
      time: standTime,
      runWeight: Math.trunc((updates * step * 4096) / 200),
    };
  const braking = stop < 0 ? path.length : stop;
  const held = updates - braking;
  const running = held < blend;
  const clip = running ? run : stand;
  const first = (running ? 0 : braking) + blend + 2;
  const last = running ? Math.min(braking, updates) : updates;
  let time = 0,
    speed = path.at(-1)?.rate ?? 4096,
    recovery = 500;
  for (let i = Math.min(first, path.length); i <= last; i++) {
    if (i >= path.length) {
      recovery -= step;
      speed = recovery > 0 ? speed + step * div(4096 - speed, recovery * 4096) : 4096;
    } else speed = path[i - 1]?.rate ?? 4096;
    if (i >= first) time += mul(advance(clip, step), speed);
  }
  return {
    animation: running ? "run" : "stand",
    time: time % Math.max(1, end(clip)),
    ...(running && held > 0 && { standWeight: Math.trunc((held * step * 4096) / 200) }),
  };
}

export function strike(
  state: BattlePlayback,
  tick: number,
  source: Fighter,
  target: Fighter,
  kit: Kit,
  program: Instruction[],
  sizes: Map<number, { height: number; width: number; shadow: number }>,
  camera: ReturnType<typeof trackingCamera>,
  walk: ReturnType<typeof battleWalk>,
) {
  const { motion, clock } = state;
  if (!motion?.cells || !motion.shot || !clock?.step || tick <= motion.tick) return;
  const { step } = clock;
  const size = (a: Fighter) => (a.slot < 4 ? { width: 4096, height: 0x1800 } : sizes.get(a.monster));
  const actorSize = size(source),
    enemySize = size(target);
  const positions = new Map<number, Point>();
  const origin = motion.cells.find((c) => c.id === source.id);
  if (!origin) return;
  const path = walk(origin, step, source.slot < 4 ? 0x3244 : 0);
  for (const { id, cell, reserved } of motion.cells)
    positions.set(
      id,
      cellPosition(
        id === source.id ? (path?.length ? (origin.destination ?? cell) : (reserved ?? cell)) : cell,
      ),
    );
  const actor = positions.get(source.id),
    enemy = positions.get(target.id);
  if (!actor || !enemy || !actorSize || !enemySize) return;
  const { script, aim, goal } = lunge(
    actor,
    enemy,
    (actorSize.width >> 1) + (enemySize.width >> 1),
    program,
    source.doubleStrike,
  );
  const wait = path?.length ? path.length + 1 : 6;
  const delay = script.projectile
    ? motion.cast === undefined
      ? Infinity
      : (motion.cast - motion.tick) / 2
    : wait + script.delay - 6;
  if (!script.animation) return;
  const clip = kit.clips.get(script.animation);
  if (!clip) return;
  const follow = camera(
    { slot: source.slot, height: actorSize.height },
    { slot: target.slot, height: enemySize.height },
    motion.shot,
  );
  const updates = Math.floor((tick - motion.tick - 1) / 2);
  // Releasing the action restores full lighting and hands movement back
  // to the actor. Its stance holds for that update. Other actors keep moving.
  const { fade, impact } = state;
  const released =
    source.slot < 4 &&
    impact &&
    fade &&
    fade.tick > impact.tick &&
    fade.to === 4096 &&
    fade.duration === 1000 &&
    tick > fade.tick;
  // At round end the tracking camera freezes. The actors wait for the
  // next message before advancing their clips again.
  const release = state.release;
  const paused = release
    ? Math.max(0, Math.ceil((Math.min(tick, release.resume ?? tick) - release.tick) / 2))
    : 0;
  const held = released ? Math.min(Math.ceil((tick - fade.tick) / 2), Math.ceil(200 / step) + 1) : 0;
  const age = updates - delay - (paused || held);
  const projectile = script.projectile;
  const flight = projectile
    ? age - Math.ceil(mul(end(clip), projectile.progress) / advance(clip, step)) - 1
    : 0;
  const bolt =
    projectile && flight >= 0 && (!impact || tick <= impact.tick)
      ? add(
          { ...actor, y: actor.y + (actorSize.height >> 1) },
          scale(scale(aim, projectile.speed), (flight + 1) * 8192),
        )
      : undefined;
  const cameraUpdates = release ? Math.min(updates, (release.tick - motion.tick) >> 1) : updates;
  const move = script.approach;
  // Only the configured part of a clip times the approach. The joint
  // animation itself can continue past that interval.
  const span = clip.end === undefined ? end(clip) : (clip.end - (clip.start ?? 0)) * 4096;
  const duration = Math.trunc(
    Math.fround(Math.fround(16.666) * div(span, Math.trunc(clip.speed * 4096))) / 4096,
  );
  const start = move ? Math.max(1, Math.ceil(mul(duration, move.start) / step)) : 0;
  let remaining = move ? Math.trunc((duration * (move.end - move.start)) / 4096) : 0;
  let point = path?.length ? cellPosition(origin.cell) : actor;
  for (let i = 0; i <= cameraUpdates; i++) {
    // The camera is sampled before a walking step, after a scripted lunge.
    const walking = path?.[i];
    if (walking) {
      follow.follow(point, enemy);
      point = walking.point;
      continue;
    }
    if (i >= delay + start && remaining > 0) {
      point = approach(point, goal, remaining, step);
      remaining -= step;
    }
    follow.follow(point, enemy);
  }
  positions.set(source.id, point);
  const facing = (fighter: Fighter, from: Point, to: Point) => {
    const yaw = angle(to.x - from.x, to.z - from.z);
    const start = fighter.heading ?? (fighter.slot < 4 ? 0x3244 : 0);
    const turn = yaw - start;
    const delta = turn < -0x3244 ? turn + 0x6488 : turn > 0x3244 ? turn - 0x6488 : turn;
    const limit =
      (path?.length || fighter.heading !== undefined) && fighter === target
        ? Math.max(0, updates - (path?.length ?? 5) + 1) * 0x324
        : fighter === source
          ? (updates + 1) * (projectile && source.slot >= 192 ? 0x192 : 0x324)
          : Math.max(0, updates - 4) * 0x648;
    const heading =
      state.staging && fighter.heading === undefined ? yaw : start + Math.max(-limit, Math.min(limit, delta));
    return heading < 0 ? heading + 0x6488 : heading % 0x6488;
  };
  let amplitude = 0,
    signs = 0;
  if (state.impact?.amount && tick > state.impact.tick) {
    // A monster script can continue with another hit. Stop at the
    // ordinary result before selecting its shake.
    const extra = program.findIndex((c) => c.op === 93 && c.args[0] === 5);
    const command = (extra < 0 ? program : program.slice(0, extra)).findLast((c) => c.op === 80);
    const age = Math.floor((tick - state.impact.tick - 1) / 2);
    let remaining = Number(command?.args[1] ?? 0);
    amplitude = Math.trunc(Number(command?.args[0] ?? 0) * 4096);
    for (let i = 0; i <= age && amplitude > 0; i++) {
      remaining -= 33;
      amplitude = remaining > 0 ? amplitude - Math.trunc((33 * amplitude) / remaining) : 0;
    }
    signs = motion.shot.shake >>> (age * 2);
  }
  const normal = normalize(point.x - enemy.x, 0, point.z - enemy.z);
  // The result attaches one update later. Its distance along the
  // target-to-caster axis uses the monster's shadow scale.
  const sizeScale = sizes.get(target.monster)?.shadow;
  const burst =
    projectile && sizeScale !== undefined
      ? add(enemy, scale(normal, mul(projectile.offset, Math.max(0, sizeScale - projectile.threshold))))
      : enemy;
  const contact = add(enemy, scale(normal, enemySize.width >> 1));
  contact.y += target.slot < 4 ? mul(enemySize.height, 0x999) : (actorSize.height + enemySize.height) >> 2;
  const heading = (fighter: Fighter) =>
    fighter === source
      ? path?.[updates]
        ? path[updates].yaw
        : facing(fighter, actor, enemy)
      : fighter === target
        ? facing(fighter, enemy, actor)
        : (fighter.heading ?? (fighter.slot < 4 ? 0x3244 : 0));
  return {
    contact,
    projectile: projectile && { ...projectile, flight, bolt, burst },
    trail: trail(actor, enemy, aim, actorSize.width, updates - wait),
    camera: follow.matrix(amplitude, signs),
    positions,
    path,
    updates,
    age,
    effect: script.effect,
    range: script.range,
    heading,
    facing: (fighter: Fighter) => quantize(heading(fighter)),
    animation: script.animation,
  };
}
