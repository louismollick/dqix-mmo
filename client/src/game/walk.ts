import type { Rom } from "@dqix/rom/rom";
import { type Point, type Pose, STEP, signed, step, type Terrain, terrain } from "@dqix/rom/walk";
import { MODEL_CONFIG } from "@dqix/wire/commands";
import { FRAME_MS } from "@dqix/wire/messages";
import type { Update, Walk } from "@dqix/wire/stream";

import { delta, fieldPicture, position } from "./field.ts";

type Edge = { number: number; buttons: number; at: number; tick: number };
type Anchor = {
  update: Update;
  walk: Walk;
  tick: number;
  hero: number;
  feet: Point;
  camera: Point;
  ground: Terrain;
};
const mix = (a: number, b: number, t: number) => a + (b - a) * t;
const blend = (a: Point, b: Point, t: number) => ({
  x: mix(a.x, b.x, t),
  y: mix(a.y, b.y, t),
  z: mix(a.z, b.z, t),
});
function poseOf({ pose: [x, y, z, yaw, target, speed, moving] }: Walk): Pose {
  return { x, y, z, yaw, target, speed, moving: !!moving };
}
export class FieldWalk {
  #place?: number;
  #map?: string;
  #misses = 0;
  #anchor: Anchor | undefined;
  #previous: Update | undefined;
  #blendAt = 0;
  #pending: Edge[] = [];
  #held = 0;
  #latency = 6;
  #start = 0;
  #settleBy = 0;
  #pressedAt = 0;
  #last: { at: number; point: Point } | undefined;
  #pieces: Walk["pieces"] | undefined;
  #ground: Terrain | undefined;
  constructor(private readonly rom: Rom) {}

  input(buttons: number, number: number, now: number) {
    const a = this.#anchor;
    if (!a) return;
    if (buttons & ~240 || (buttons & 48) === 48 || (buttons & 192) === 192) {
      this.reset();
      return;
    }
    if (!this.#pending.length && !this.#held && !a.walk.pose[5]) {
      this.#pressedAt = now;
      const arrival = a.tick + 2 * Math.max(1, Math.round(this.#latency / 2));
      this.#start = now - arrival * FRAME_MS;
    }
    // Round a release down to the last sample. The next direction may
    // be on its way already and needs a sample of its own.
    const tick = Math.max(
      a.tick + 2,
      (this.#pending.at(-1)?.tick ?? 0) + 2,
      a.tick + 2 * Math.floor(((now - this.#start) / FRAME_MS - a.tick + Number(!!buttons)) / 2),
    );
    this.#pending.push({ number, buttons, at: now, tick });
  }
  reset() {
    this.#previous = undefined;
    this.#pending = [];
    this.#held = 0;
    this.#anchor = undefined;
    this.#last = undefined;
    this.#settleBy = 0;
  }
  // A stationary pose after the game sampled our direction means the
  // start was refused. Ease back as soon as we know, before playout.
  received({ frame, input, walk }: Update, now: number) {
    if (!walk || !this.#anchor || this.#anchor.walk.pose[5]) return;
    const edge = this.#pending.at(-1);
    if (edge ? edge.number !== input || !edge.buttons : !this.#held) return;
    const [, , , , , speed, moving, phase, accepted] = walk.pose;
    if (moving || speed || frame + phase - 1 < accepted) return;
    this.#held = 0;
    this.#pending = [];
    this.#settleBy = now + 50;
  }
  show(update: Update, now: number) {
    const { scene, walk, drawing, frame } = update;
    if (scene.place !== this.#place || scene.map !== this.#map) {
      this.reset();
      this.#misses = 0;
      this.#map = scene.map;
      this.#place = scene.place;
      this.#pieces = undefined;
    }
    if (this.#misses >= 3) return;
    const hero = scene.hero?.[0];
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
      return;
    }
    if (this.#pieces !== walk.pieces) {
      this.reset();
      this.#pieces = walk.pieces;
      try {
        this.#ground = terrain(this.rom, scene.map, walk.pieces);
      } catch {
        this.#ground = undefined;
      }
    }
    if (!this.#ground) return;
    const [x, , z, , , speed, moving, phase, accepted] = walk.pose;
    const tick = frame + phase - 1;
    const old = this.#anchor;
    const feet = position(drawing, hero + 48);
    if (
      !old ||
      Math.abs(signed(old.walk.camera - walk.camera)) > 1024 ||
      Math.hypot(x - old.feet.x, z - old.feet.z) > 8192
    ) {
      this.reset();
      this.#start = now - (tick + this.#latency) * FRAME_MS;
    } else if (tick === old.tick + 2 && update.input === old.update.input) {
      // Compare only consecutive movement updates under the same accepted
      // input. A late acknowledgment must never disable prediction.
      const prior = poseOf(old.walk);
      const next = step(prior, this.#held, old.ground, old.walk.blockers, old.walk.camera);
      const error = Math.hypot(next.x - x, next.y - walk.pose[1], next.z - z);
      if (error > STEP / 10) {
        if (++this.#misses >= 3) {
          this.reset();
          return;
        }
      } else if (prior.speed) this.#misses = 0;
    }
    while (this.#pending.length && (this.#pending[0]?.number ?? Infinity) <= update.input) {
      const edge = this.#pending.shift();
      if (!edge) break;
      this.#held = edge.buttons;
      if (edge.number === update.input) {
        // Rebase the local clock on the first update that can sample
        // this edge, even if a picture was dropped before its receipt.
        const shift = accepted + ((tick - accepted) & 1) - edge.tick;
        this.#start -= shift * FRAME_MS;
        for (const pending of this.#pending) pending.tick += shift;
        this.#latency = Math.min(14, Math.max(1, (now - edge.at) / FRAME_MS - (frame - accepted)));
      }
    }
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
    const camera = this.#anchor && old ? (drawing === old.update.drawing ? old.camera : old.feet) : feet;
    this.#anchor = { update, walk, tick, hero, feet, camera, ground: this.#ground };
    if (
      !moving &&
      !speed &&
      feet.x === camera.x &&
      feet.z === camera.z &&
      !this.#pending.length &&
      !this.#held &&
      this.#last &&
      Math.hypot(this.#last.point.x - x, this.#last.point.z - z) < 2
    )
      this.#last = undefined;
  }

  // The first travel is two movement updates after the press. Project
  // through both, then interpolate continuously on the display clock.
  #project(a: Anchor, now: number, trail?: Point[]) {
    let pose = poseOf(a.walk);
    const actors = a.walk.blockers;
    // Spend one tick of the initial lead as the Hero accelerates.
    const lead = 3 + Math.max(0, 1 - (now - this.#pressedAt) / 110);
    const until = Math.max(a.tick, Math.min(a.tick + 32, (now - this.#start) / FRAME_MS + lead));
    let buttons = this.#held;
    let i = 0;
    for (let tick = a.tick + 2; tick <= until + 2; tick += 2) {
      while ((this.#pending[i]?.tick ?? Infinity) <= tick) buttons = this.#pending[i++]?.buttons ?? 0;
      const next = step(pose, buttons, a.ground, actors, a.walk.camera);
      if (tick > until) {
        const t = (until - tick + 2) / 2;
        return { ...blend(pose, next, t), yaw: pose.yaw + signed(next.yaw - pose.yaw) * t };
      }
      trail?.push(pose);
      pose = next;
    }
    return pose;
  }
  draw(now: number) {
    const a = this.#anchor;
    if (!a) return;
    const previous = this.#previous;
    // At 30 Hz a three-quarter update of buffering gives even motion
    // on both 60 and 120 Hz panels. Never count render calls as time.
    const weight = Math.max(0, 0.75 - (now - this.#blendAt) / (2 * FRAME_MS));
    if (!weight) this.#previous = undefined;
    if (!this.#pending.length && !this.#held && !a.walk.pose[5] && !this.#last) {
      if (previous)
        return fieldPicture(a.update, previous, a.hero, a.feet, a.feet, a.walk.pose[3], [], weight);
      return;
    }
    now = Math.max(now, this.#last?.at ?? 0);
    const trail: Point[] = [];
    const want = this.#project(a, now, trail);
    let shown: Point = want;
    if (this.#last) {
      const { at, point } = this.#last;
      const expected = this.#project(a, at);
      const residual = delta(point, expected);
      const edge = this.#pending.at(-1);
      // When the server stops short, finish the correction in a bounded
      // time even if it sends several more identical pictures.
      if (edge || a.walk.pose[5] || a.walk.pose[6]) this.#settleBy = 0;
      else if (!this.#settleBy) this.#settleBy = now + 80;
      const remaining = this.#settleBy ? Math.max(1, this.#settleBy - at) : 55;
      const fade = Math.max(0, 1 - (now - at) / remaining);
      shown = { x: want.x + residual.x * fade, y: want.y + residual.y * fade, z: want.z + residual.z * fade };
      // Jitter may bunch a press and release together at the server.
      // Ease into a run until the first receipt, retaining enough coast
      // to avoid a standstill while waiting for the release receipt.
      const distance = Math.hypot(shown.x - point.x, shown.z - point.z);
      let rate = 0.65;
      if (edge?.buttons === 0) rate = 0.075 + 0.05 * Math.exp(-(now - edge.at) / 75);
      else if (edge && this.#pending[0]?.at === this.#pressedAt) rate = 0.085;
      const max = (STEP * rate * (now - at)) / FRAME_MS;
      if (!this.#settleBy && distance > max) shown = blend(point, shown, max / distance);
    }
    this.#last = { at: now, point: shown };
    return fieldPicture(a.update, previous, a.hero, a.camera, shown, want.yaw, trail, weight);
  }
}
