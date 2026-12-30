import { view } from "@dqix/rom/rom";
import { get } from "@dqix/wire/model/joints";
import { ModelPlayer } from "@dqix/wire/model/player";
import type { DisplayGhost } from "@dqix/wire/stream";
import type { BattleAssets, Kit } from "./assets.ts";
import { direction, lookAt, orbitEye, perspective, type Vector, type View } from "./lineup.ts";
import type { BattlePlayback } from "./player.ts";

type Orbit = NonNullable<BattlePlayback["orbit"]>;
type Idle = NonNullable<BattlePlayback["idle"]>;
type Camera = ReturnType<BattleAssets["opening"]>;
const fixed = (x: number) => Math.floor(x / 4096);
const mul = (a: number, b: number) => Math.round((a * b) / 4096);

function* spans(rates: Idle["rates"], tick: number) {
  for (const [i, rate] of rates.entries()) {
    if (tick <= rate.tick) return;
    const next = rates[i + 1];
    const count =
      next && next.tick <= tick ? Math.floor((next.tick - rate.tick) / 2) : Math.ceil((tick - rate.tick) / 2);
    yield { count, ms: rate.milliseconds };
  }
}

// A battle without an opening pan leaves the initial weapon stance
// running through the first command window, including any tempo changes.
export function partyIdle(idle: Idle, tick: number, clips: Kit["clips"], companion = false) {
  const stand = clips.get("stand");
  if (!stand) return;
  const loop = (view(stand.bytes).getUint16(4, true) - 1) * 4096;
  const step = (ms: number) => mul(Math.trunc(stand.speed * 4096), Math.trunc((ms * 4096) / 17));
  // A companion enters the same 200 ms blend as a monster, starting
  // one update earlier. A dressed character is already standing.
  let time = companion ? 0 : step(idle.firstMs);
  let hold = companion ? Math.max(0, 200 - 2 * idle.firstMs) : 0;
  let first = companion;
  for (const { count, ms } of spans(idle.rates, tick)) {
    const blend = Math.min(count, Math.ceil(hold / ms));
    hold = Math.max(0, hold - blend * ms);
    const remaining = count - blend;
    if (!remaining) continue;
    time += (remaining - Number(first)) * step(ms);
    first = false;
  }
  return { animation: "stand", time: loop ? time % loop : 0 };
}

// Party members start in their weapon stance, play the entrance once, then
// crossfade its last pose into the first frame of the stance.
export function partyEntrance(idle: Idle, tick: number, delay: number, clips: Kit["clips"]) {
  const stand = clips.get("stand");
  const start = clips.get("start");
  if (!stand || !start) return;
  const end = (view(start.bytes).getUint16(4, true) - 1) * 4096;
  const loop = (view(stand.bytes).getUint16(4, true) - 1) * 4096;
  const advance = (speed: number, ms: number) => mul(Math.trunc(speed * 4096), Math.trunc((ms * 4096) / 17));
  let time = advance(stand.speed, idle.firstMs);
  let blend = 0,
    hold = true;
  for (const { count, ms } of spans(idle.rates, tick)) {
    for (let i = 0; i < count; i++) {
      if (delay >= 0) {
        time = delay-- ? time + advance(stand.speed, ms) : 0;
      } else if (time < end && !blend) {
        time = Math.min(end, time + advance(start.speed, ms));
      } else if (blend < 200) {
        blend += ms;
        if (blend >= 200) time = 0;
      } else if (hold) {
        hold = false;
      } else if (loop > 0) {
        time = (time + advance(stand.speed, ms)) % loop;
      }
    }
  }
  if (delay >= 0 || blend >= 200) return { animation: "stand", time };
  return { animation: "start", time, standWeight: Math.floor((blend * 4096) / 200) };
}

// The entrance is advanced even while the opening camera faces the party.
// Blends freeze the clip clock, then the first update holds frame zero.
export function enemyIdle(idle: Idle, tick: number, id: number, clips: Kit["clips"], appear: boolean) {
  const stand = clips.get("stand");
  if (!stand) return;
  const arrival = idle.initial && appear ? clips.get("appear") : undefined;
  const rank = idle.order.indexOf(id);
  let delay = arrival && rank >= 0 ? 5 + Math.floor(16 / idle.order.length) * rank : 0;
  const duration = (clip: typeof stand) => (view(clip.bytes).getUint16(4, true) - 1) * 4096;
  const loop = duration(stand);
  const end = arrival ? duration(arrival) : 0;
  // Later lineups distribute the standing cycle over the shuffled group.
  // Turning advances it once, in addition to the ordinary update.
  const phase = !idle.initial && rank >= 0 ? Math.floor(4096 / idle.order.length) * rank : 0;
  // The shuffled arrival starts at the lowest nonzero opacity. Each
  // update adds the truncated step to that five-bit material value.
  let alpha = delay ? 0 : 31;
  let blend = idle.initial ? 200 : 0,
    hold = idle.initial,
    entering = false,
    time = mul(loop, phase);
  const advance = (ms: number, count: number) => {
    const dt = Math.trunc((ms * 4096) / 17);
    const idleStep = mul(Math.trunc(stand.speed * 4096), dt);
    const step = arrival ? mul(Math.trunc(arrival.speed * 4096), dt) : 0;
    while (count > 0) {
      if (alpha && alpha < 31) alpha = Math.min(31, alpha + Math.trunc((31 * ms) / 300));
      if (entering && time >= end) {
        entering = false;
        time = 0;
        blend = 200;
        hold = true;
      }
      if (blend > 0) blend = Math.max(0, blend - ms);
      else if (hold) hold = false;
      else if (entering) time = Math.min(end, time + step);
      else if (!delay) {
        // A long wait for input only needs one multiply per speed change.
        time = loop > 0 ? (time + idleStep * count) % loop : 0;
        return;
      }
      if (delay && --delay === 0) {
        alpha = 1;
        entering = true;
        time = 0;
        hold = true;
      }
      count--;
    }
  };
  advance(idle.firstMs, 1);
  for (const { ms, count } of spans(idle.rates, tick)) advance(ms, count);
  return { animation: entering ? "appear" : "stand", time, ...(alpha < 31 && { alpha }) };
}

function transform(m: number[], x: number, y: number, z: number): Vector {
  const component = (i: number) =>
    fixed(x * get(m, i) + y * get(m, i + 3) + z * get(m, i + 6)) + (m[9 + i] ?? 0);
  return [component(0), component(1), component(2)];
}

// The tracking hook reads the bone in view space and multiplies by the
// inverse view. Rounding in that round trip affects the next update's eye.
export function inverse(view: View) {
  const [a, b, c, d, e, f, g, h, i, x, y, z] = view;
  // Nitro rounds the first column of cofactors, then truncates the others.
  const A = fixed(e * i - f * h + 2048),
    B = fixed(d * i - f * g + 2048),
    C = fixed(d * h - e * g + 2048);
  const determinant = fixed(a * A - b * B + c * C + 2048);
  const reciprocal = Math.round(4096 ** 2 / determinant);
  const scale = (v: number) => fixed(reciprocal * v);
  const result = [
    scale(A),
    -scale(fixed(b * i - h * c)),
    scale(fixed(b * f - e * c)),
    -scale(B),
    scale(fixed(a * i - g * c)),
    -scale(fixed(a * f - d * c)),
    scale(C),
    -scale(fixed(a * h - g * b)),
    scale(fixed(a * e - d * b)),
  ];
  result.push(...transform(result, x, y, z).map((value) => -value));
  return result;
}

// The rig supplies the horizontal coordinates. Ground height stays with the
// actor even when the tracked bone moves up and down.
export function shadowPoint({ drawing, models }: DisplayGhost, slot: number) {
  const first = models.entries().next().value;
  if (!first) throw Error("Missing shadow caster");
  const [at, { record, resources }] = first;
  const player = new ModelPlayer((id) => resources.get(id));
  const view = Array.from(drawing.subarray(17, 29), (n) => n | 0) as View;
  player.matrices.current.position.set(view);
  player.matrices.current.normal.set(view);
  for (let i = 38; i < at; i += 1 + (get(drawing, i) >>> 8)) player.matrices.command(drawing, i);
  player.draw(record);
  const m = get(player.matrices.slots, slot).position;
  const [x, , z] = transform(inverse(view), get(m, 9), get(m, 10), get(m, 11));
  return { x: x / 4096, z: z / 4096 };
}

export function bones(view: View, body: Uint8Array, clip?: Uint8Array, time = 0, yaw = 0) {
  const player = new ModelPlayer((id) => (id === 1 ? body : clip));
  player.matrices.current.position.set(view);
  if (yaw) {
    const { sin, cos } = direction(yaw);
    player.matrices.multiply(Int32Array.of(cos, 0, -sin, 0, 4096, 0, sin, 0, cos), false, true);
  }
  player.draw({
    model: 1,
    flags: 4,
    refresh: true,
    hook: 6,
    upright: [0, 4096, 0],
    single: undefined,
    joints: {
      model: 1,
      clips: clip
        ? [
            {
              handle: 2,
              time,
              weight: 4096,
              texture: 0,
              tracks: Uint16Array.from({ length: clip[6] ?? 0 }, (_, i) => 256 + i),
            },
          ]
        : [],
    },
    materials: { model: 1, clips: [], diffuse: 0, specular: 0, polygon: 0 },
    end: 0,
  });
  const inv = inverse(view);
  return (index: number) => {
    const m = get(player.matrices.slots, index).position;
    return transform(inv, get(m, 9), get(m, 10), get(m, 11));
  };
}

function track(camera: Camera, view: View, time: number, scale: number) {
  const joint = bones(view, camera.body, camera.clip, time);
  const horizontal = mul(scale, 0x10a);
  const offset = mul(mul(scale, scale), scale);
  const point = (index: number): Vector => {
    const [x, y, z] = joint(index);
    return [mul(x, horizontal), mul(y, 0x10a) + 0xcc, mul(z, horizontal) - offset];
  };
  const target = point(3);
  return lookAt(orbitEye(point(1), target), target);
}

// The clip starts with an unadvanced pose. Cache by the opening cue so a
// replay or resize can sample the same tick without stepping the camera twice.
export class Opening {
  #camera?: Camera;
  #cue?: Orbit;
  #views: View[] = [];
  constructor(private readonly assets: BattleAssets) {}
  sample(cue: Orbit, rates: Idle["rates"], tick: number, { actors, rows }: BattlePlayback) {
    this.#camera ??= this.assets.opening();
    const camera = this.#camera;
    const shot = get(camera.shots, cue.choice);
    const [x, y, z, a, b, c] = cue.initial;
    if (this.#cue !== cue) {
      this.#cue = cue;
      this.#views = [lookAt([x, y, z], [a, b, c])];
    }
    let at = 0,
      time = shot.start * 4096;
    for (const { count, ms } of spans(rates, tick)) {
      const step = mul(Math.trunc(shot.speed * 4096), Math.trunc((ms * 4096) / 17));
      for (let k = 0; k < count; k++) {
        if (at) time = Math.min(shot.end * 4096, time + step);
        if (!this.#views[at + 1]) this.#views.push(track(camera, get(this.#views, at), time, cue.scale));
        at++;
      }
    }
    // The position rig stores four back-row bones, then four front-row
    // bones. The party is centred on the mean of the occupied bones.
    const joint = bones(get(this.#views, Math.max(0, at - 1)), camera.positions);
    let front = 4,
      back = 0,
      sum = 0;
    const positions = new Map<number, { x: number; z: number }>();
    for (const actor of actors) {
      if (actor.slot >= 4) continue;
      // The update reaches the screen on the following tick.
      const rear = rows ? (tick > rows.tick ? rows.back : rows.previous) & (1 << actor.slot) : actor.backRow;
      const [x, , z] = joint(rear ? ++back : ++front);
      sum += mul(x, 266);
      positions.set(actor.id, { x: mul(x, 266), z: mul(z, 266) });
    }
    const center = mul(sum, Math.trunc(4096 / positions.size));
    for (const point of positions.values()) {
      point.x = (point.x - center) / 4096;
      point.z /= 4096;
    }
    return { camera: [...perspective(15), ...get(this.#views, at)], positions };
  }
}
