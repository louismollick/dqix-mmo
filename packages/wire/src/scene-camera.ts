import { type Point, Q } from "@dqix/rom/contact";
import { direction, orbitParameters, orbitPosition, type Vector } from "@dqix/rom/orbit";
import type { SceneClip } from "./scene-actor.ts";
import type { SceneCue } from "./stage.ts";

type Move = { from: Point; step: Point; start: number; duration: number; snap?: Point };
type Track = Point | Move;
type Follow = { focus: Point; start: number; duration: number };
type Shot = {
  follow?: Follow;
  target?: Track;
  orbit?: Track;
  eye?: { step: Point; remaining: number };
  roll?: number;
  fov?: number;
  zoom?: { start: number; target: number; remaining: number };
};

export type SceneCamera = Shot & {
  bones?: {
    slot: number;
    eye: string;
    target: string;
    origin?: string;
    relativeTo?: number;
    start: number;
    seed?: SceneClip & { roll?: number };
  };
  saved?: Shot;
};

const circle = 0x6488;
function yaw(value: number) {
  return value < 0 ? value + circle : value > circle ? value - circle : value;
}

// A command runs on its issuing tick. The game rounds the velocity per
// display frame before applying two frames of it on each script update.
function sample(track: Track, tick: number, orbit = false): Point {
  if (!("step" in track)) return track;
  const age = Math.min(track.duration, tick - track.start + 1);
  if (age === track.duration && track.snap) return track.snap;
  const { from, step } = track;
  const x = from.x + age * step.x;
  return { x: orbit ? yaw(x) : x, y: from.y + age * step.y, z: from.z + age * step.z };
}

export function sceneView(camera: SceneCamera | undefined, tick: number) {
  if (!camera?.orbit || !camera.target) return;
  return {
    target: sample(camera.target, tick),
    orbit: sample(camera.orbit, tick, true),
    roll: camera.roll ?? 0,
    fov: camera.fov ?? 15,
  };
}

function move(
  track: Track | undefined,
  to: Point,
  tick: number,
  duration: number,
  direction?: number,
  snap = false,
): Track {
  if (!track || !duration) return to;
  const from = sample(track, tick - 1, direction !== undefined);
  const delta = (d: number) => 2 * Math.round(d / (2 * duration)) || 0;
  let x = delta(to.x - from.x);
  if (direction !== undefined) {
    const forward = yaw(to.x - from.x),
      backward = yaw(from.x - to.x);
    x = (direction < 0 ? forward < backward : direction !== 0) ? delta(forward) : -delta(backward) || 0;
  }
  return {
    from,
    step: { x, y: delta(to.y - from.y), z: delta(to.z - from.z) },
    start: tick,
    duration,
    ...(snap && { snap: to }),
  };
}

// The map determines the follow camera's offset and height. Both eye and
// target use the command player's rounded velocity, without an end snap.
export function followPoint(from: Point, to: Point, { start, duration }: Follow, tick: number) {
  return sample(move(from, to, start, duration), tick);
}

export function cameraCue(
  camera: SceneCamera | undefined,
  { command, args }: SceneCue,
  tick: number,
  leader?: number[],
): SceneCamera | undefined {
  const number = (i: number, fallback = 0) => (typeof args[i] === "number" ? args[i] : fallback);
  const point = (i: number) => ({
    x: Math.trunc(number(i) * Q),
    y: Math.trunc(number(i + 1) * Q),
    z: Math.trunc(number(i + 2) * Q),
  });
  switch (command) {
    case 531:
      return camera?.saved ?? camera;
    case 552:
    case 572: {
      const index = number(0);
      const slot = command === 552 && index < 0 ? 159 - index : index;
      const name = (i: number) => (typeof args[i] === "string" ? args[i] : "");
      return {
        saved: camera?.saved ?? camera ?? {},
        bones: {
          slot,
          eye: name(1),
          target: name(2),
          start: tick,
          ...(command === 552 && { origin: name(3), relativeTo: number(4) }),
        },
      };
    }
    case 300: {
      // Reset the queues, leaving the last applied view in place.
      return sceneView(camera, tick - 1) ?? (camera && { fov: camera.fov ?? 15, roll: camera.roll ?? 0 });
    }
    case 328: {
      if (!leader) return camera;
      const [x = 0, y = 0, z = 0] = leader;
      return { ...camera, follow: { focus: { x, y, z }, start: tick, duration: number(0) } };
    }
    case 532:
      return { ...camera, fov: number(0) };
    case 580:
      return {
        ...camera,
        zoom: { start: tick, target: Math.trunc(number(0) * Q), remaining: number(1) * 33 },
      };
    case 303:
      return { ...camera, target: point(0) };
    // In a paired eye/target move the orbit channel places the eye last.
    case 304:
      return { ...camera, target: move(camera?.target, point(3), tick, number(6), undefined, !!number(7)) };
    case 305:
    case 321:
      return { ...camera, target: move(camera?.target, point(0), tick, number(3)) };
    case 322:
      return {
        ...camera,
        target: move(camera?.target, point(0), tick, number(6)),
        orbit: move(camera?.orbit, point(3), tick, number(6), number(7, -1)),
      };
    case 306: {
      const current = sceneView(camera, tick - 1);
      if (!current) return camera;
      const { orbit, target } = current;
      const [x, y, z] = orbitPosition([target.x, target.y, target.z], direction(orbit.x), orbit.z, orbit.y);
      const duration = number(3);
      const travel = move({ x, y, z }, point(0), tick, duration);
      return "step" in travel ? { ...camera, eye: { step: travel.step, remaining: duration } } : camera;
    }
    case 310:
      return { ...camera, orbit: point(0) };
    case 311:
      return { ...camera, orbit: move(camera?.orbit, point(0), tick, number(3), number(4, -1), !!number(5)) };
    case 327:
      return { ...camera, roll: yaw(Math.round(number(0) * 0x47)) };
    default:
      return camera;
  }
}

// Moving the eye re-computes the orbit each tick. Rounding the previous
// eye back through the orbit is observable even on a straight dolly.
export function advanceCamera(camera: SceneCamera, tick: number) {
  const eye = camera.eye;
  if (eye && camera.orbit && camera.target) {
    const target = sample(camera.target, tick);
    const centre: Vector = [target.x, target.y, target.z];
    const orbit = sample(camera.orbit, tick - 1, true);
    const [x, y, z] = orbitPosition(centre, direction(orbit.x), orbit.z, orbit.y);
    const { yaw, rise, desired } = orbitParameters([x + eye.step.x, y + eye.step.y, z + eye.step.z], centre);
    camera.orbit = { x: yaw, y: rise, z: desired };
    if (eye.remaining <= 1) delete camera.eye;
    else camera.eye = { ...eye, remaining: eye.remaining - 1 };
  }
  // The lens runs in milliseconds. Round the float operation, then
  // truncate back to fixed point each tick.
  const zoom = camera.zoom;
  if (!zoom) return;
  const from = Math.trunc((camera.fov ?? 15) * Q);
  const f = Math.fround;
  if (zoom.remaining <= 33) {
    camera.fov = zoom.target / Q;
    delete camera.zoom;
  } else {
    camera.fov = Math.trunc(f(from + f((zoom.target - from) * f(33 / zoom.remaining)))) / Q;
    camera.zoom = { ...zoom, remaining: zoom.remaining - 33 };
  }
}
