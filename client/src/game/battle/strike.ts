import { cellPosition } from "@dqix/rom/battle-placement";
import { add, angle, div, mul, normalize, type Point, scale, sub } from "@dqix/rom/contact";
import { view } from "@dqix/rom/rom";
import type { Clip, Kit } from "./assets.ts";
import type { Instruction } from "./bact.ts";
import { quantize } from "./lineup.ts";
import type { BattlePlayback, Fighter } from "./player.ts";
import type { trackingCamera } from "./tracking.ts";

const end = (clip: Clip) => (view(clip.bytes).getUint16(4, true) - 1) * 4096;
const advance = (clip: Clip, step: number) =>
  mul(Math.trunc(clip.speed * 4096), Math.trunc((step * 4096) / 17));
const length = (p: Point) => Math.round(Math.hypot(p.x, p.y, p.z));
const fraction = (n: number) => Math.trunc(4096 * (Number.isInteger(n) ? n / 1000 : n));

// Resolve just the opening movement of a basic strike. An action can choose
// different clips for near and far targets, even with the same weapon.
function swing(program: Instruction[], gap: number) {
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
  return { animation, approach, effect, range, delay };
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

export function clipDuration(kit: Kit, animation: string, step: number) {
  const clip = kit.clips.get(animation);
  if (!clip) return;
  const rate = advance(clip, step);
  if (rate > 0) return Math.ceil(end(clip) / rate);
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
  if (loop) return { animation, time: last ? time % last : 0 };
  if (time <= last || !rate) return { animation, time };
  const blend = updates - Math.ceil(last / rate);
  if (blend * step < 200)
    return { animation, time: last, standWeight: Math.trunc((blend * step * 4096) / 200) };
  return strikePose(kit, "stand", Math.max(0, blend - Math.ceil(200 / step) - 1), step, true);
}

export function strike(
  state: BattlePlayback,
  tick: number,
  source: Fighter,
  target: Fighter,
  kit: Kit,
  program: Instruction[],
  sizes: Map<number, { height: number; width: number }>,
  camera: ReturnType<typeof trackingCamera>,
) {
  const { motion, clock } = state;
  if (!motion?.cells || !motion.shot || !clock?.step || tick <= motion.tick) return;
  const { step } = clock;
  const size = (a: Fighter) => (a.slot < 4 ? { width: 4096, height: 0x1800 } : sizes.get(a.monster));
  const actorSize = size(source),
    enemySize = size(target);
  const positions = new Map<number, Point>();
  for (const { id, cell, reserved } of motion.cells)
    positions.set(id, cellPosition(id === source.id ? (reserved ?? cell) : cell));
  const actor = positions.get(source.id),
    enemy = positions.get(target.id);
  if (!actor || !enemy || !actorSize || !enemySize) return;
  const delta = sub(enemy, actor);
  const gap = length(delta) - (actorSize.width >> 1) - (enemySize.width >> 1);
  const script = swing(program, gap);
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
  const age = updates - script.delay - (released ? 1 : 0);
  const aim = normalize(delta.x, delta.y, delta.z);
  const move = script.approach;
  const goal = move ? add(actor, scale(aim, gap - move.gap)) : actor;
  const duration = Math.trunc((Math.fround(16.666) * div(end(clip), Math.trunc(clip.speed * 4096))) / 4096);
  const start = move ? Math.max(1, Math.ceil(mul(duration, move.start) / step)) : 0;
  let remaining = move ? Math.trunc((duration * (move.end - move.start)) / 4096) : 0;
  let point = actor;
  for (let i = 0; i <= updates; i++) {
    if (i >= script.delay + start && remaining > 0) {
      point = approach(point, goal, remaining, step);
      remaining -= step;
    }
    follow.follow(point, enemy);
  }
  positions.set(source.id, point);
  const facing = (fighter: Fighter, from: Point, to: Point) => {
    const yaw = angle(to.x - from.x, to.z - from.z);
    const start = fighter.slot < 4 ? 0x3244 : 0;
    const turn = yaw - start;
    const delta = turn < -0x3244 ? turn + 0x6488 : turn;
    const limit = fighter === source ? (updates + 1) * 0x324 : Math.max(0, updates - 4) * 0x648;
    const heading = state.staging ? yaw : start + Math.max(-limit, Math.min(limit, delta));
    return quantize(heading < 0 ? heading + 0x6488 : heading);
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
  const contact = add(enemy, scale(normal, enemySize.width >> 1));
  contact.y += target.slot < 4 ? mul(enemySize.height, 0x999) : (actorSize.height + enemySize.height) >> 2;
  return {
    contact,
    trail: trail(actor, enemy, aim, actorSize.width, updates - 6),
    camera: follow.matrix(amplitude, signs),
    positions,
    age,
    effect: script.effect,
    range: script.range,
    facing: (fighter: Fighter) =>
      fighter === source
        ? facing(fighter, actor, enemy)
        : fighter === target
          ? facing(fighter, enemy, actor)
          : fighter.slot < 4
            ? Math.PI
            : 0,
    animation: script.animation,
  };
}
