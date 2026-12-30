import { framingDelay, lunge, lungeStep, resultWait, trackedPair } from "@dqix/rom/battle-motion";
import { canSidestep, cellPosition } from "@dqix/rom/battle-placement";
import { sidestep } from "@dqix/rom/battle-walk";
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
export function walkPose(
  kit: Kit,
  path: WalkingFrame[],
  updates: number,
  step: number,
  standTime: number,
  runThrough = false,
) {
  const run = kit.clips.get("run"),
    stand = kit.clips.get("stand");
  if (!run || !stand) return;
  const blend = Math.ceil(200 / step);
  // A returning monster keeps the run clip through the braking steps.
  const stop = runThrough ? path.length - 1 : path.findIndex((frame) => !frame.running);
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
  delays: DataView,
  kitFor: (actor: Fighter) => Kit,
) {
  const { motion, clock } = state;
  if (!motion?.cells || !motion.shot || !clock?.step || tick <= motion.tick) return;
  const { step } = clock;
  const size = (a: Fighter) =>
    a.slot < 4 ? { width: 4096, height: "look" in a.rig ? 0x1800 : 0x1000 } : sizes.get(a.monster);
  const actorSize = size(source),
    enemySize = size(target);
  const positions = new Map<number, Point>();
  const origin = motion.cells.find((c) => c.id === source.id);
  if (!origin) return;
  const path = walk(origin, step, source.slot < 4 ? 0x3244 : 0);
  const routes = new Map<number, WalkingFrame[]>();
  if (path) routes.set(source.id, path);
  for (const { id, cell, reserved } of motion.cells)
    positions.set(id, cellPosition(id === source.id ? (origin.destination ?? reserved ?? cell) : cell));
  const actor = positions.get(source.id),
    enemy = positions.get(target.id);
  if (!actor || !enemy || !actorSize || !enemySize) return;
  const pathMotion = lunge(
    actor,
    enemy,
    (actorSize.width >> 1) + (enemySize.width >> 1),
    program,
    source.doubleStrike,
  );
  const { script, aim } = pathMotion;
  const { start, choice, side } = motion.shot;
  const wait =
    motion.lead !== undefined
      ? motion.lead / 2
      : path?.length
        ? path.length + 1
        : framingDelay(
            side === undefined ? start?.focus : undefined,
            trackedPair(actor, enemy, actorSize.height, enemySize.height, choice).wanted,
          );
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
  const span = clip.end === undefined ? end(clip) : (clip.end - (clip.start ?? 0)) * 4096;
  const advancePoint = lungeStep(pathMotion, span, clip.speed, step);
  let point = path?.length ? cellPosition(origin.cell) : actor;
  if (start) follow.follow(point, enemy);
  for (let i = 0; i <= cameraUpdates; i++) {
    // The camera is sampled before a walking step, after a scripted lunge.
    const walking = path?.[i];
    if (walking) {
      follow.follow(point, enemy);
      point = walking.point;
      continue;
    }
    point = advancePoint(point, i - delay);
    follow.follow(point, enemy);
  }
  positions.set(source.id, point);
  const returning = motion.shot.returning;
  for (const cell of motion.cells) {
    if (!cell.path || cell === origin) continue;
    const fighter = state.actors.find((a) => a.id === cell.id);
    if (!fighter) continue;
    const heading = fighter.heading ?? (fighter.slot < 4 ? 0x3244 : 0);
    const startPoint = returning?.id === cell.id ? returning.point : undefined;
    const route = walk(cell, step, heading, startPoint, 0x324);
    const frame = route?.[updates] ?? route?.at(-1);
    if (route && frame) {
      routes.set(cell.id, route);
      positions.set(cell.id, frame.point);
    }
  }
  const sidesteps = new Map<number, ReturnType<typeof strikePose>>();
  const waiting = new Map<number, number>();
  for (const cell of motion.cells) {
    const aimId = motion.shot.aims?.[cell.id];
    if (
      aimId === undefined ||
      cell.destination === undefined ||
      cell.path ||
      cell === origin ||
      cell.id === target.id
    )
      continue;
    const aimPoint = positions.get(aimId);
    const fighter = state.actors.find((a) => a.id === cell.id);
    const here = positions.get(cell.id);
    if (!aimPoint || !fighter || !here) continue;
    const route = routes.get(aimId);
    const focus = (i: number) => route?.[i]?.point ?? aimPoint;
    let from = here,
      to = focus(0);
    if (
      fighter.slot < 4 &&
      canSidestep(
        origin.destination ?? origin.cell,
        motion.cells.find((c) => c.id === target.id)?.cell ?? origin.cell,
        cell.cell,
        4096,
        actorSize.width,
      )
    ) {
      const idleKit = kitFor(fighter);
      const sidestepClip = idleKit.clips.get("sidestep");
      if (sidestepClip) {
        const stop =
          impact && impact.kind === "hit"
            ? (impact.tick - motion.tick + resultWait(impact.amount, impact.alive === false ? 2 : 1)) / 2
            : Infinity;
        const move = sidestep(
          cell,
          aimId,
          { frames: end(sidestepClip) / 4096, speed: sidestepClip.speed },
          delays,
          step,
          focus,
          Math.min(stop, updates),
        );
        positions.set(cell.id, move.point);
        from = move.from;
        to = move.facing;
        sidesteps.set(
          cell.id,
          move.moving && updates < stop
            ? strikePose(idleKit, "sidestep", move.age, step)
            : strikePose(idleKit, "stand", Math.max(0, move.age - Math.ceil(200 / step) - 1), step, true),
        );
      }
    }
    const yaw = angle(to.x - from.x, to.z - from.z);
    const base = fighter.heading ?? (fighter.slot < 4 ? 0x3244 : 0);
    const delta = ((yaw - base + 0x96cc) % 0x6488) - 0x3244;
    waiting.set(cell.id, base + Math.max(-updates * 0x648, Math.min(updates * 0x648, delta)));
  }
  const facing = (fighter: Fighter, from: Point, to: Point) => {
    const yaw = angle(to.x - from.x, to.z - from.z);
    const start = fighter.heading ?? (fighter.slot < 4 ? 0x3244 : 0);
    const turn = yaw - start;
    const delta = turn < -0x3244 ? turn + 0x6488 : turn > 0x3244 ? turn - 0x6488 : turn;
    const limit =
      motion.shot?.start && !path?.length && !projectile
        ? (fighter === source ? updates + 1 : Math.max(0, updates - wait + 2)) * 0x648
        : (path?.length || fighter.heading !== undefined) && fighter === target
          ? Math.max(0, updates - (path?.length ?? 5) + 1) * 0x324
          : fighter === source
            ? (updates + 1) * (projectile && source.slot >= 192 ? 0x192 : 0x324)
            : Math.max(0, updates - 4) * 0x648;
    const heading =
      state.staging && !state.idle?.uninterrupted && fighter.heading === undefined
        ? yaw
        : start + Math.max(-limit, Math.min(limit, delta));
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
  const heading = (fighter: Fighter) => {
    const route = routes.get(fighter.id);
    if (fighter === source) return route?.[updates]?.yaw ?? facing(fighter, actor, enemy);
    if (fighter === target) return facing(fighter, enemy, actor);
    return (
      route?.[updates]?.yaw ??
      route?.at(-1)?.yaw ??
      waiting.get(fighter.id) ??
      fighter.heading ??
      (fighter.slot < 4 ? 0x3244 : 0)
    );
  };
  return {
    contact,
    projectile: projectile && { ...projectile, flight, bolt, burst },
    trail: trail(actor, enemy, aim, actorSize.width, updates - wait),
    camera: follow.matrix(amplitude, signs),
    snapshot: follow.snapshot,
    positions,
    routes,
    sidesteps,
    updates,
    age,
    effect: script.effect,
    range: script.range,
    heading,
    facing: (fighter: Fighter) => quantize(heading(fighter)),
    animation: script.animation,
  };
}
