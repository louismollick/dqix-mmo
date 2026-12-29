import { add, atan2, div, mul, normalize, type Point, scale, sub } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import {
  battleData,
  direction,
  lookAt,
  orbitParameters,
  orbitPosition,
  perspective,
  type Vector,
} from "./lineup.ts";

const wrap = (a: number) => ((a % 0x6488) + 0x6488) % 0x6488;
const difference = (from: number, to: number) => wrap(to - from + 0x3244) - 0x3244;
const length = ({ x, y, z }: Point) => Math.round(Math.hypot(x, y, z));

type Subject = { slot: number; height: number };
export type Shot = { choice: number; side?: number; shake: number };

function minimumEyeHeight(radial: number) {
  const fraction = div(Math.max(0, Math.min(0x9000, radial - 0x8000)), 0x9000);
  return mul(4096 - direction(mul(fraction, 0x1922)).cos, 0x5000);
}

// Start with one snapped shot, then follow the moving actor and target once
// per simulation update. Sampling again from the same origin is deterministic.
export function trackingCamera(rom: Rom) {
  const table = view(battleData(rom, 0x0218325c));
  const orbits = view(battleData(rom, 0x021832c4));
  return (source: Subject, target: Subject, { choice, side }: Shot) => {
    const index = source.slot + target.slot;
    const roll = table.getInt16((index % 5) * 2, true);
    const centered = target.height < 0x2000 && (source.height >= 0x2000 || choice % 2 === 1);
    const level = choice < 30 ? 4096 : table.getInt32(60 + (index % 3) * 4, true);
    let yaw = side === undefined ? 0 : wrap((side < 2 ? 0x2d3c : 0x505) * (side % 2 ? -1 : 1));
    let distance = 0,
      height = level,
      floor = 0;
    const ease = (value: number, goal: number) =>
      Math.trunc(Math.fround(value + Math.fround(Math.fround(0.02) * (goal - value))));
    let focus: Point | undefined;
    let updates = 0;
    return {
      follow(actor: Point, enemy: Point) {
        const delta = sub(enemy, actor);
        const separation = length(delta);
        const axis = separation ? scale(delta, div(4096, separation)) : delta;
        const gap = separation > 0x6000 ? 0x2000 : separation >> 1;
        const offset = scale(axis, gap);
        const wanted = centered ? sub(enemy, offset) : add(actor, offset);
        const body = centered ? target : source;
        wanted.y = Math.min(4096, wanted.y + Math.trunc(body.height * 0.75));
        const heading = atan2(axis.x, axis.z) + (centered ? 0x3244 : 0);
        const left = wrap(Math.trunc(heading + 11581.19921875));
        const right = wrap(Math.trunc(heading - 11581.19921875));
        const turn = Math.abs(difference(yaw, left)) < Math.abs(difference(yaw, right)) ? left : right;
        const range =
          choice < 30
            ? Math.max(0x7000, Math.trunc(Math.fround(separation * Math.fround(1.6))))
            : table.getInt32(12 + 4 * (index % 3), true);
        updates++;
        if (!focus) {
          // A new side seeds the height limit from the orbit before the snap.
          if (side !== undefined) {
            const start = add(actor, offset);
            const eye = orbitPosition(
              [start.x, Math.trunc(start.y + source.height * 0.75), start.z],
              direction(yaw),
              orbits.getInt32(side * 12 + 8, true),
              orbits.getInt32(side * 12 + 4, true),
            );
            floor = minimumEyeHeight(Math.round(Math.hypot(eye[0], eye[2])));
          }
          focus = wanted;
          yaw = turn;
          distance = range;
        } else {
          const move = scale(sub(wanted, focus), 0xcc);
          const speed = length(move);
          const limit = updates * 0xcc;
          focus = add(focus, speed > limit ? scale(move, div(limit, speed)) : move);
          const maxTurn = updates * 20;
          const step = Math.trunc(Math.fround(difference(yaw, turn) * Math.fround(0.05)));
          yaw = wrap(yaw + Math.max(-maxTurn, Math.min(maxTurn, step)));
          distance = ease(distance, range);
          height = ease(height, level);
        }
        // The rim of the arena raises the eye. A correction also changes
        // the next orbit, including the quantization of its heading.
        const center: Vector = [focus.x, focus.y, focus.z];
        const eye = orbitPosition(center, direction(yaw), distance, height);
        const radial = Math.round(Math.hypot(eye[0], eye[2]));
        const minimum = minimumEyeHeight(radial);
        // The shot setup and its first ordinary update both advance the limit.
        if (updates === 1) floor += mul(minimum - floor, 0x333);
        floor += mul(minimum - floor, 0x333);
        if (radial > 0x11000 || eye[1] < floor || eye[1] > 0x5000) {
          if (radial > 0x11000) {
            const rim = scale(normalize(eye[0], 0, eye[2]), 0x11000);
            eye[0] = rim.x;
            eye[2] = rim.z;
          }
          eye[1] = Math.min(0x5000, Math.max(floor, eye[1]));
          const adjusted = orbitParameters(eye, center);
          height = adjusted.rise;
          yaw = adjusted.yaw;
          distance = adjusted.desired;
        }
      },
      matrix(amplitude = 0, signs = 0) {
        if (!focus) throw Error("Missing tracking subjects");
        const point: Vector = [focus.x, focus.y, focus.z];
        const eye = orbitPosition(point, direction(yaw), distance, height);
        if (amplitude > 0) {
          const offset: Vector = [signs & 1 ? -amplitude : amplitude, signs & 2 ? -amplitude : amplitude, 0];
          for (const i of [0, 1, 2] as const) {
            point[i] += offset[i];
            eye[i] += offset[i];
          }
        }
        return [...perspective(15), ...lookAt(eye, point, roll)];
      },
    };
  };
}
