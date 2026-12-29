import type { Rom } from "@dqix/rom/rom";
import {
  type Point,
  type Pose,
  SPEED_CHANGE,
  STEP,
  signed,
  step,
  type Terrain,
  terrain,
} from "@dqix/rom/walk";
import { MODEL_CONFIG } from "@dqix/wire/commands";
import { FRAME_MS } from "@dqix/wire/messages";
import type { Update, Walk } from "@dqix/wire/stream";
import type { HeldButtons } from "./dialogue.ts";
import { delta, fieldPicture, position } from "./field.ts";
import { fieldWalk } from "./field-view.ts";

const noRoots = new Map<string, number>();

type Direction = { buttons: number; angle: number | undefined };
type Edge = Direction & { number: number; at: number; tick: number };
const idle: Direction = { buttons: 0, angle: undefined };
type Field = { update: Update; feet: Point; camera: Point };
type Anchor = Field & {
  at: number;
  walk: Walk;
  paused: boolean;
  tick: number;
  hero: number;
  ground: Terrain;
};
function fieldView(update: Update, feet: Point, previous?: Field): Field {
  const camera = previous
    ? update.drawing === previous.update.drawing
      ? previous.camera
      : previous.feet
    : feet;
  return { update, feet, camera };
}

const mix = (a: number, b: number, t: number) => a + (b - a) * t;
const blend = (a: Point, b: Point, t: number) => ({
  x: mix(a.x, b.x, t),
  y: mix(a.y, b.y, t),
  z: mix(a.z, b.z, t),
});
function poseOf({ pose: [x, y, z, yaw, target, speed, moving] }: Walk): Pose {
  return { x, y, z, yaw, target, speed, moving: !!moving };
}
// The pose advances one tick before its drawing.
function strideStart(a: Anchor) {
  return a.walk.pose[7] ? a.feet : a.camera;
}
function movement(buttons: number) {
  buttons &= 242;
  if ((buttons & 48) === 48) buttons &= ~48;
  if ((buttons & 192) === 192) buttons &= ~192;
  return buttons;
}

export class FieldWalk {
  #place?: number;
  #map?: string;
  #misses = 0;
  #matches = 0;
  #anchor: Anchor | undefined;
  #locked = false;
  #previous: Update | undefined;
  #blendAt = 0;
  #pending: Edge[] = [];
  // Base for replay, before any unacknowledged button changes.
  #accepted: Direction = idle;
  #latency = 6;
  #start = 0;
  #settleBy = 0;
  #menuStop: { point: Point; field: Field } | undefined;
  #pressedAt = -Infinity;
  #brake: { at: number; start: Point; rate: number; end?: Point } | undefined;
  #reversedAt = -Infinity;
  #last: { at: number; point: Point; rate: number; easing?: Point } | undefined;
  #pieces: Walk["pieces"] | undefined;
  #ground: Terrain | undefined;
  constructor(
    private readonly rom: Rom,
    private readonly controls: HeldButtons,
  ) {}

  get holding() {
    return !!this.#menuStop;
  }

  // Movement is sampled every other tick, including the first press
  // still in flight when the field resumes.
  #arrival(tick: number) {
    return tick + 2 * Math.max(1, Math.round(this.#latency / 2));
  }

  input(previous: number, now: number, previousAngle?: number) {
    const { number, buttons: raw, angle } = this.controls.sent;
    const buttons = movement(raw);
    const change = buttons ^ movement(previous);
    const a = this.#anchor;
    if (!a || (!change && angle === previousAngle)) return false;
    // A tap can finish before its press has even been sampled. Keep
    // the current pace into the coast instead of jumping to a run.
    const pace = Math.min(0.39, Math.max(0.1, this.#last?.rate ?? 0));
    this.#brake =
      buttons || !(change & 240) ? undefined : { at: now, start: this.#last?.point ?? a.feet, rate: pace };
    if (
      buttons &&
      change & 240 &&
      // Crossing a cursor sector during a gentle turn isn't a reversal.
      (angle === undefined ||
        previousAngle === undefined ||
        Math.cos(((angle - previousAngle) * Math.PI) / 64) <= 0) &&
      (this.#accepted.buttons || this.#pending.length || a.walk.pose[5]) &&
      now - this.#pressedAt > 35
    )
      this.#reversedAt = now;
    if (buttons & 240 && !this.#pending.length && !this.#accepted.buttons && !a.walk.pose[5]) {
      this.#pressedAt = now;
      this.#last ??= { at: now, point: a.feet, rate: 0 };
      this.#reversedAt = -Infinity;
      this.#start = now - this.#arrival(a.tick) * FRAME_MS;
    }
    // When changing directions quickly reserve a sample for the
    // following press. Otherwise use the nearest movement update.
    // A B press may land one movement sample before the estimate.
    // Once planted there is no braking distance to absorb an overshoot.
    const round = buttons & 2 ? -2 : buttons || now - this.#reversedAt > 400 ? 1 : 0;
    const sinceAnchor = (now - this.#start) / FRAME_MS - a.tick;
    const tick = Math.max(
      a.tick + 2,
      (this.#pending.at(-1)?.tick ?? 0) + 2,
      a.tick + 2 * Math.floor((sinceAnchor + round) / 2),
    );
    this.#pending.push({ number, buttons, angle, at: now, tick });
    return true;
  }
  reset() {
    this.#locked = false;
    this.#previous = undefined;
    this.#brake = undefined;
    this.#pressedAt = this.#reversedAt = -Infinity;
    this.#pending = [];
    this.#accepted = idle;
    this.#anchor = undefined;
    this.#last = undefined;
    this.#settleBy = 0;
    this.#menuStop = undefined;
  }
  received({ frame, input, walk, field }: Update, now: number) {
    // Movement receipts arrive before the display queue prepares local models.
    if (field && !field.locked && this.#anchor) {
      walk = fieldWalk(field.facts, noRoots, 0);
      if (walk) {
        walk.pose[7] = Number(field.step);
        walk.pose[8] = field.accepted;
      }
    }
    const a = this.#anchor;
    if (!walk || !a || walk.paused) return;
    const edge = this.#pending.at(-1);
    // Do not wait for playout when the server already knows the release.
    if (
      this.#brake &&
      !this.#brake.end &&
      edge?.buttons === 0 &&
      input === edge.number &&
      a.walk.pieces === walk.pieces
    ) {
      let end = poseOf(walk);
      for (let i = 0; i < 8; i++) end = step(end, 0, a.ground, walk.blockers, walk.camera);
      this.#brake.end = end;
    }
    // Only refuse a press made on this field. Arrival can keep the
    // Hero still for several updates with a direction already held.
    if (a.walk.pose[5] || this.#pressedAt === -Infinity) return;
    if (edge ? edge.number !== input || !edge.buttons : !this.#accepted.buttons) return;
    const [, , , , , speed, moving, phase, accepted] = walk.pose;
    if (moving || speed || frame + phase - 1 < accepted) return;
    this.#accepted = idle;
    this.#pending = [];
    this.#settleBy = now + 50;
  }
  hold(menu: boolean) {
    const field = this.#menuStop?.field ?? this.#anchor;
    const hero = field?.update.scene.hero?.[0];
    if (!field || hero === undefined || !this.#last || (!menu && !this.#menuStop)) return;
    this.#menuStop ??= { point: this.#last.easing ?? this.#last.point, field };
    // Settle under the menu only if the player let go.
    if (!menu || this.controls.directionHeld || !field.update.walk) return;
    const { point } = this.#menuStop;
    const end = poseOf(field.update.walk);
    const distance = Math.hypot(end.x - point.x, end.y - point.y, end.z - point.z);
    if (!distance || distance >= 8192) return;
    const shown = distance < 2 ? end : blend(point, end, 0.25);
    this.#menuStop.point = shown;
    return fieldPicture(field.update, undefined, hero, field.camera, shown, end.yaw, []);
  }
  show(update: Update, now: number, menu = false) {
    const { scene, walk, drawing, frame } = update;
    if (scene.place !== this.#place || scene.map !== this.#map) {
      this.reset();
      this.#matches = this.#misses = 0;
      this.#map = scene.map;
      this.#place = scene.place;
      this.#pieces = undefined;
    }
    const hero = scene.hero?.[0];
    // Keep the last field sample, including the camera behind its drawing.
    const field = this.#menuStop?.field ?? this.#anchor;
    if (
      hero !== undefined &&
      !scene.skip &&
      !update.movie &&
      this.#last &&
      field &&
      (walk ? menu : (menu || this.#menuStop) && field.update.drawing === drawing)
    ) {
      this.#menuStop ??= { point: this.#last.easing ?? this.#last.point, field };
      if (walk) {
        this.#menuStop.field = fieldView(update, position(drawing, hero + 48), field);
        return;
      }
      return this.hold(menu);
    }
    const resume = this.#menuStop?.point;
    if (resume) this.reset();
    if (
      !walk ||
      hero === undefined ||
      scene.skip ||
      !frame ||
      update.movie ||
      drawing[hero] !== MODEL_CONFIG ||
      drawing[hero + 38] !== 0xc19
    ) {
      this.reset();
      this.#locked = true;
      return;
    }
    if (this.#pieces !== walk.pieces) {
      // Doors switch collision meshes mid-stride. Keep the clock and
      // displayed feet so the new path reconciles like any other change.
      this.#pieces = walk.pieces;
      try {
        this.#ground = terrain(this.rom, scene.map, walk.pieces);
      } catch {
        this.reset();
        this.#ground = undefined;
      }
    }
    if (!this.#ground) return;
    const [x, , z, , , speed, moving, phase, accepted] = walk.pose;
    const tick = frame + phase - 1;
    const old = this.#anchor;
    // The target may clear a tick before its last drawing is replaced.
    if (drawing === old?.update.drawing && old.walk.prompt) walk.prompt = old.walk.prompt;
    const feet = position(drawing, hero + 48);
    if (
      !old ||
      Math.abs(signed(old.walk.camera - walk.camera)) > 1024 ||
      Math.hypot(x - old.feet.x, z - old.feet.z) > 8192
    ) {
      const locked = this.#locked;
      this.reset();
      if (resume && Math.hypot(resume.x - feet.x, resume.z - feet.z) < 8192) {
        this.#last = { at: now, point: resume, easing: resume, rate: 0 };
        // Restart acceleration at the displayed feet. The first receipt can
        // still show the stop, a fraction of a stride behind the preview.
        if (this.controls.sent.buttons & 240) this.#pressedAt = now;
      }
      // A ladder can return control mid-stride. Build the lead from
      // the drawn feet instead of applying it all on the first frame.
      if (locked && speed) this.#last = { at: now, point: feet, rate: 0 };
      this.#start = now - (tick + this.#latency) * FRAME_MS;
      // A held direction need not generate another edge after a cut.
      const { number, buttons: raw, angle } = this.controls.sent;
      const buttons = movement(raw);
      if (number <= update.input) this.#accepted = { buttons, angle };
      else this.#pending.push({ number, buttons, angle, at: now, tick: this.#arrival(tick) });
    } else if (
      !walk.paused &&
      !old.walk.paused &&
      old.ground === this.#ground &&
      tick === old.tick + 2 &&
      update.input === old.update.input
    ) {
      // Compare only consecutive movement updates under the same accepted
      // input. A late acknowledgment must never disable prediction.
      const prior = poseOf(old.walk);
      const next = step(
        prior,
        this.#accepted.buttons,
        old.ground,
        old.walk.blockers,
        old.walk.camera,
        this.#accepted.angle,
      );
      const error = Math.hypot(next.x - x, next.y - walk.pose[1], next.z - z);
      // A ledge or an exit deliberately ends replay. After a mismatch
      // keep checking moving samples so a local obstacle can't disable
      // travel for the rest of the map.
      if (!next.stopped) {
        if (error > STEP / 10) {
          this.#matches = 0;
          this.#misses++;
        } else if (prior.speed && (x !== prior.x || z !== prior.z)) {
          if (this.#misses < 3 || ++this.#matches >= 3) this.#matches = this.#misses = 0;
        }
      }
    }
    while (this.#pending.length && (this.#pending[0]?.number ?? Infinity) <= update.input) {
      const edge = this.#pending.shift();
      if (!edge) break;
      this.#accepted = edge;
      if (edge.at === this.#pressedAt) {
        // A batch after a stall can contain a press the game has already
        // acted on for several ticks. Give that travel its original pace.
        const age = Math.max(0, frame - accepted) * FRAME_MS;
        this.#pressedAt = Math.max(this.#pressedAt, now - 145 - age);
      }
      if (edge.number === update.input) {
        // Rebase the local clock on the first update that can sample
        // this edge, even if a picture was dropped before its receipt.
        const shift = accepted + ((tick - accepted) & 1) - edge.tick;
        this.#start -= shift * FRAME_MS;
        for (const pending of this.#pending) pending.tick += shift;
        this.#latency = Math.min(14, Math.max(1, (now - edge.at) / FRAME_MS - (frame - accepted)));
      }
    }
    // A press during an arrival pause can start moving several ticks
    // after its receipt, without another edge.
    if (moving && !this.#accepted.buttons && this.controls.sent.number === update.input)
      this.#accepted = { buttons: movement(this.controls.sent.buttons), angle: this.controls.sent.angle };
    // Still unanswered when its estimated tick passes. Slide the whole
    // pending sequence together so a late receipt cannot undo a short tap.
    const first = this.#pending[0];
    if (first && first.tick <= tick) {
      const shift = tick + 2 - first.tick;
      this.#start -= shift * FRAME_MS;
      for (const pending of this.#pending) pending.tick += shift;
    }
    if (this.#anchor && old && old.update.frame + 1 === frame) {
      if (old.update.drawing !== drawing || update.ghosts.some((g, i) => g !== old.update.ghosts[i])) {
        this.#previous = old.update;
        this.#blendAt = now;
      }
    } else this.#previous = undefined;
    // Finish turning or braking before changing the lead. Switching
    // mid-turn cuts across the path when a monster moves in and out.
    const changing = this.#pending.length || this.#turnLead(now) || (this.#brake && speed);
    const paused =
      this.#anchor && changing && !(this.#accepted.buttons & 2) ? this.#anchor.paused : !!walk.paused;
    const view = fieldView(update, feet, this.#anchor);
    this.#anchor = { ...view, at: now, walk, paused, tick, hero, ground: this.#ground };
    if (
      !moving &&
      !speed &&
      feet.x === view.camera.x &&
      feet.z === view.camera.z &&
      !this.#pending.length &&
      !this.#accepted.buttons &&
      this.#last &&
      !this.#last.easing &&
      Math.hypot(this.#last.point.x - x, this.#last.point.z - z) < 2
    )
      this.#last = undefined;
  }

  // An immediate reversal includes a release sample and two updates
  // turning around. Look through those samples, then give back the
  // extra lead over the course of the turn.
  #turnLead(now: number) {
    return Math.max(0, 7.25 - Math.max(0, now - this.#reversedAt) / 46);
  }

  #project(a: Anchor, now: number, trail?: Point[]) {
    let pose = poseOf(a.walk);
    if (a.paused) return pose;
    const actors = a.walk.blockers;
    // Leave just over half a step for the timing of a release
    // between server samples. Facing still responds immediately.
    const lead = this.#turnLead(now) - 1.25;
    const until = Math.max(a.tick, Math.min(a.tick + 32, (now - this.#start) / FRAME_MS + lead));
    let direction = this.#accepted;
    let i = 0;
    for (let tick = a.tick + 2; tick <= until + 2; tick += 2) {
      while ((this.#pending[i]?.tick ?? Infinity) <= tick) direction = this.#pending[i++] ?? idle;
      const next = step(pose, direction.buttons, a.ground, actors, a.walk.camera, direction.angle);
      if (tick > until) {
        const t = (until - tick + 2) / 2;
        return { ...blend(pose, next, t), yaw: pose.yaw + signed(next.yaw - pose.yaw) * t };
      }
      if (next.paused) return next;
      trail?.push(pose);
      pose = next;
    }
    return pose;
  }
  draw(now: number) {
    const a = this.#anchor;
    if (!a || this.#menuStop) return;
    // After a stall the server may have advanced only a few ticks.
    // Rebase once the batch is displayed, leaving unanswered edges alone.
    if (!this.#pending.length && a.at - this.#start > (a.tick + 32) * FRAME_MS)
      this.#start = a.at - (a.tick + this.#latency) * FRAME_MS;
    const previous = this.#previous;
    // At 30 Hz a three-quarter update of buffering gives even motion
    // on both 60 and 120 Hz panels. Never count render calls as time.
    const weight = Math.max(0, 0.75 - (now - this.#blendAt) / (2 * FRAME_MS));
    if (!weight) this.#previous = undefined;
    if (this.#misses >= 3) {
      this.#last = { at: now, point: a.feet, rate: 0 };
      if (!this.#pending.length && !previous) return;
      const yaw = this.#project(a, now + 4 * FRAME_MS).yaw;
      return fieldPicture(a.update, previous, a.hero, a.feet, a.feet, yaw, [], weight);
    }
    if (!this.#pending.length && !this.#accepted.buttons && !a.walk.pose[5] && !this.#last) {
      if (previous)
        return fieldPicture(a.update, previous, a.hero, a.feet, a.feet, a.walk.pose[3], [], weight);
      return;
    }
    now = Math.max(now, this.#last?.at ?? 0);
    const trail: Point[] = [];
    const want = this.#project(a, now, trail);
    // The game turns before it accelerates.
    const yaw = now - this.#reversedAt < 200 ? want.yaw : this.#project(a, now + 4 * FRAME_MS).yaw;
    const shown = a.paused ? this.#approach(a, want, now) : this.#present(a, want, now);
    const last = this.#last;
    const rate =
      last && now > last.at
        ? (Math.hypot(shown.x - last.point.x, shown.z - last.point.z) * FRAME_MS) / ((now - last.at) * STEP)
        : (last?.rate ?? 0);
    // A latency spike can put the predicted stride past the B stance.
    // Resume from the planted feet, never from that speculative stride.
    this.#last = { at: now, point: shown, rate: a.paused ? 0 : rate };
    if (last && (a.paused || last.easing)) {
      // Keep the visual correction out of the replay and its velocity.
      const from = last.easing ?? last.point;
      const distance = Math.hypot(shown.x - from.x, shown.z - from.z);
      const limit = (0.61 * STEP * (now - last.at)) / FRAME_MS;
      if (distance > limit) this.#last.easing = blend(from, shown, limit / distance);
    }
    return fieldPicture(a.update, previous, a.hero, a.camera, this.#last.easing ?? shown, yaw, trail, weight);
  }

  // Near a handoff, follow the two-tick server stride. While the preview
  // is ahead, spend at most four fifths of each stride closing the gap.
  #approach(a: Anchor, pose: Point, now: number) {
    if (!a.walk.pose[5] || this.#accepted.buttons & 2) return pose;
    const phase = a.walk.pose[7];
    const from = strideStart(a);
    // Sample halfway through each display tick, stopping at the pose if pictures stall.
    const progress = (time: number) => Math.min(1, (1.5 - phase + (time - a.at) / FRAME_MS) / 2);
    const target = blend(from, pose, progress(now));
    if (!this.#last) return target;
    const stride = delta(pose, from);
    const { point, at } = this.#last;
    const gap = delta(target, point);
    const lengthSquared = stride.x ** 2 + stride.z ** 2;
    if (!lengthSquared) return target;
    // A turn can put the rest of the lead beside the new path. Pay
    // that back gradually too, without losing the forward movement.
    const minimum = 0.2 * (progress(now) - progress(at));
    const forward = Math.max(minimum, (gap.x * stride.x + gap.z * stride.z) / lengthSquared);
    const across = (gap.z * stride.x - gap.x * stride.z) / lengthSquared;
    const side = Math.max(-minimum, Math.min(minimum, across));
    return {
      x: point.x + stride.x * forward - stride.z * side,
      y: target.y,
      z: point.z + stride.z * forward + stride.x * side,
    };
  }

  #present(a: Anchor, want: Point, now: number): Point {
    if (!this.#last) return want;
    const { at, point } = this.#last;
    const edge = this.#pending.at(-1);
    // When the server stops short, finish the correction in a bounded
    // time even if it sends several more identical pictures.
    if (edge || this.#accepted.buttons || a.walk.pose[5] || a.walk.pose[6]) this.#settleBy = 0;
    else if (!this.#settleBy) this.#settleBy = now + 80;
    const elapsed = (now - at) / FRAME_MS;
    if (this.#accepted.buttons & 2 || this.#pending.some((e) => e.buttons & 2)) {
      // Never undo a stride while the B press is in flight.
      const d = delta(want, point);
      const heading = a.walk.pose[4] / 4096;
      if (d.x * Math.sin(heading) + d.z * Math.cos(heading) < 0) return point;
      const length = Math.hypot(d.x, d.z);
      return length > 0 ? blend(point, want, Math.min(1, (STEP * elapsed) / (2 * length))) : want;
    }
    if (this.#brake) {
      // Replay to rest. A receipt can move the endpoint, but it may
      // never make the next braking step faster than the preceding one.
      const end = (edge && this.#brake.end) || this.#project(a, now + 600);
      const left = delta(end, point);
      const distance = Math.hypot(left.x, left.y, left.z);
      const brake = this.#brake;
      // A receipt can place the stop just behind the last displayed
      // point. Carry up to half a cruise frame into the next walk
      // instead of visibly taking a step backwards at rest.
      const coast = delta(point, brake.start);
      if (distance <= STEP / 4 && coast.x * left.x + coast.z * left.z < 0) return point;
      const remaining = distance / STEP;
      // Rates are steps per display tick. Reserve a little coast until
      // the receipt, then use v² = 2ad for the remaining distance.
      const age = (now - brake.at) / FRAME_MS;
      // Until receipt the nearest 30 Hz sample can be half a stride
      // late. Budget that uncertainty before committing to a slower
      // coast, since a longer stop must not restart acceleration.
      const waiting = edge && !brake.end;
      const rate = waiting ? Math.max(0.36 - age * 0.02, (remaining + 0.5) / Math.max(1, 13 - age)) : 0.39;
      // The game sheds SPEED_CHANGE over two display ticks. While
      // waiting leave the same half-stride in hand for an early stop.
      const travel = waiting ? Math.max(0, remaining - 0.5) : remaining;
      // When both the release and the next picture are late, using up
      // the coast would mean stopping and restarting on receipt. Spread
      // the remaining distance over the measured 400 ms tail.
      const stalled = waiting && now - a.at > 100;
      brake.rate = Math.min(
        brake.rate,
        rate,
        stalled ? Math.max(0.05, remaining / Math.max(1, 400 / FRAME_MS - age)) : Infinity,
        this.#pending[0]?.at === this.#pressedAt && now - this.#pressedAt > 250 ? 0.08 : Infinity,
        Math.max(0.15, Math.sqrt((SPEED_CHANGE / STEP) * travel)),
      );
      return distance ? blend(point, end, Math.min(1, (STEP * brake.rate * elapsed) / distance)) : end;
    }
    const expected = this.#project(a, at);
    const residual = delta(point, expected);
    const remaining = this.#settleBy ? Math.max(1, this.#settleBy - at) : 55;
    const fade = Math.max(0, 1 - (now - at) / remaining);
    let shown = {
      x: want.x + residual.x * fade,
      y: want.y + residual.y * fade,
      z: want.z + residual.z * fade,
    };
    if (movement(this.controls.sent.buttons) && !this.#settleBy) {
      // A correction should not cancel the travel on a turn.
      const motion = delta(want, expected);
      const correction = delta(shown, point);
      if (!motion.x && !motion.z && Math.hypot(residual.x, residual.z) <= STEP / 4) {
        // With an immediate receipt the first short stride is already
        // committed. Let it through even when there is no replay yet.
        const stride = delta(poseOf(a.walk), strideStart(a));
        if (stride.x * correction.x + stride.z * correction.z <= 0) return point;
      }
      const dot = correction.x * motion.x + correction.z * motion.z;
      if (dot < 0.85 * (motion.x ** 2 + motion.z ** 2)) {
        shown = {
          x: point.x + motion.x * 0.85,
          y: point.y + motion.y * 0.85,
          z: point.z + motion.z * 0.85,
        };
      }
    }
    const distance = Math.hypot(shown.x - point.x, shown.z - point.z);
    const waiting = this.#pending[0]?.at === this.#pressedAt;
    // Do not outrun a short input if both edges are still in
    // flight. On longer trips allow for the extra playout time.
    const initial = Math.min(0.25, Math.max(0.115, (this.#latency - 6) * 0.04));
    const rate = Math.min(waiting ? initial : 0.61, Math.max(0, (now - this.#pressedAt - 62) / 280));
    const max = STEP * rate * elapsed;
    if (!this.#settleBy && distance > max) shown = blend(point, shown, max / distance);
    return shown;
  }
}
