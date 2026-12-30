import { trackedPair, trackPoint } from "@dqix/rom/battle-motion";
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

type Subject = { slot: number; height: number };
type Orbit = { focus: Point; yaw: number; height: number; distance: number; roll: number; floor: number };
export type Shot = {
  choice: number;
  side?: number;
  shake: number;
  start?: Orbit;
  aims?: Record<number, number>;
  returning?: { id: number; point: Point; stand: number };
};

function minimumEyeHeight(radial: number) {
  const fraction = div(Math.max(0, Math.min(0x9000, radial - 0x8000)), 0x9000);
  return mul(4096 - direction(mul(fraction, 0x1922)).cos, 0x5000);
}

// Start with one snapped shot, then follow the moving actor and target once
// per simulation update. Sampling again from the same origin is deterministic.
export function trackingCamera(rom: Rom) {
  const table = view(battleData(rom, 0x0218325c));
  const orbits = view(battleData(rom, 0x021832c4));
  return (source: Subject, target: Subject, { choice, side, start }: Shot) => {
    const index = source.slot + target.slot;
    const wantedRoll = table.getInt16((index % 5) * 2, true);
    const level = choice < 30 ? 4096 : table.getInt32(60 + (index % 3) * 4, true);
    let roll = start?.roll ?? wantedRoll;
    let yaw =
      side === undefined ? (start?.yaw ?? 0) : wrap((side < 2 ? 0x2d3c : 0x505) * (side % 2 ? -1 : 1));
    let distance = start?.distance ?? 0,
      height = start?.height ?? level,
      floor = start?.floor ?? 0;
    const ease = (value: number, goal: number) =>
      Math.trunc(Math.fround(value + Math.fround(Math.fround(0.02) * (goal - value))));
    let focus = start?.focus;
    let updates = 0;
    return {
      follow(actor: Point, enemy: Point) {
        const { axis, centered, separation, offset, wanted } = trackedPair(
          actor,
          enemy,
          source.height,
          target.height,
          choice,
        );
        const heading = atan2(axis.x, axis.z) + (centered ? 0x3244 : 0);
        const left = wrap(Math.trunc(heading + 11581.19921875));
        const right = wrap(Math.trunc(heading - 11581.19921875));
        const turn = Math.abs(difference(yaw, left)) < Math.abs(difference(yaw, right)) ? left : right;
        const range =
          choice < 30
            ? Math.max(0x7000, Math.trunc(Math.fround(separation * Math.fround(1.6))))
            : table.getInt32(12 + 4 * (index % 3), true);
        updates++;
        if (updates === 1 && side !== undefined) {
          const base = add(actor, offset);
          base.y += Math.trunc(source.height * 0.75);
          const range = orbits.getInt32(side * 12 + 8, true);
          const rise = orbits.getInt32(side * 12 + 4, true);
          const eye = orbitPosition([base.x, base.y, base.z], direction(yaw), range, rise);
          floor = minimumEyeHeight(Math.round(Math.hypot(eye[0], eye[2])));
          // Changing sides starts a new orbit but keeps the previous roll.
          if (start) {
            focus = base;
            distance = range;
            height = rise;
          }
        }
        if (!focus) {
          focus = wanted;
          yaw = turn;
          distance = range;
        } else {
          focus = trackPoint(focus, sub(wanted, focus), updates);
          const maxTurn = updates * 20;
          const step = Math.trunc(Math.fround(difference(yaw, turn) * Math.fround(0.05)));
          yaw = wrap(yaw + Math.max(-maxTurn, Math.min(maxTurn, step)));
          const maxRoll = updates * 4;
          const tilt = Math.trunc(Math.fround(difference(roll, wantedRoll) * Math.fround(0.1)));
          if (tilt) roll = wrap(roll + Math.max(-maxRoll, Math.min(maxRoll, tilt)));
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
        if (updates === 1 && !start) floor += mul(minimum - floor, 0x333);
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
      snapshot() {
        if (!focus) throw Error("Missing tracking subjects");
        return { focus, yaw, height, distance, roll, floor };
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
