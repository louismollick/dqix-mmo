import { backwards } from "@dqix/rom/backwards";
import { cellPosition } from "@dqix/rom/battle-placement";
import { angle, div, mul } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { normalize } from "@dqix/wire/model/joints";
import type { BattlePlayback } from "./player.ts";

export type Vector = [number, number, number];
type Size = { width: number; height: number };
export function direction(radians: number) {
  const theta = quantize(radians);
  return { sin: Math.round(4096 * Math.sin(theta)), cos: Math.round(4096 * Math.cos(theta)) };
}

export function quantize(radians: number) {
  const step = Math.trunc((radians << 16) / 0x6488) & 65535;
  return ((step >> 4) * Math.PI) / 2048;
}

export function perspective(degrees: number) {
  const { sin, cos } = direction(degrees * 71);
  const height = div(cos, sin);
  const near = 4096,
    far = 400 * 4096;
  return [
    div(height, 0x1555),
    0,
    0,
    0,
    0,
    height,
    0,
    0,
    0,
    0,
    div(far + near, near - far),
    -4096,
    0,
    0,
    div(2 * far, near - far),
    0,
  ];
}

function unit(x: number, y: number, z: number): Vector {
  const v = Int32Array.of(x, y, z);
  normalize(v, 0);
  return [v[0] ?? 0, v[1] ?? 0, v[2] ?? 0];
}

export type View = [...Vector, ...Vector, ...Vector, ...Vector];

export function lookAt(eye: Vector, target: Vector, roll = 0): View {
  const [x, y, z] = eye;
  const [a, b, c] = unit(x - target[0], y - target[1], z - target[2]);
  // A tilted shot first rotates the up vector around Z, then turns it
  // toward the target about the vertical axis.
  let up: Vector = [0, 4096, 0];
  if (roll) {
    const yaw = angle(target[0] - x, target[2] - z);
    const turn = direction(yaw < 0 ? yaw + 0x6488 : yaw);
    const tilt = direction(roll);
    up = [Math.floor((-tilt.sin * turn.cos) / 4096), tilt.cos, Math.floor((tilt.sin * turn.sin) / 4096)];
  }
  const [i, j, k] = up;
  const [r, t, s] = unit(
    Math.round((j * c - k * b) / 4096),
    Math.round((k * a - i * c) / 4096),
    Math.round((i * b - j * a) / 4096),
  );
  const upX = Math.round((b * s - c * t) / 4096),
    upY = Math.round((c * r - a * s) / 4096),
    upZ = Math.round((a * t - b * r) / 4096);
  const shift = (i: number, j: number, k: number) => -Math.round((x * i + y * j + z * k) / 4096);
  return [r, upX, a, t, upY, b, s, upZ, c, shift(r, t, s), shift(upX, upY, upZ), shift(a, b, c)];
}

export function battleData(rom: Rom, address: number, overlay = 0) {
  const entry = view(rom.read(rom.u32(0x50) + overlay * 32, 32));
  const file = rom.file(entry.getUint32(24, true));
  const offset = address - entry.getUint32(4, true);
  return entry.getUint8(31) & 1 ? backwards(file, offset) : file.subarray(offset);
}

// Party positions and facing belong to the lineup, before any movement
// onto the battle grid. Only the local ROM supplies the two fixed tables.
export function partyLineup(rom: Rom) {
  const table = view(battleData(rom, 0x021830e4));
  const y = table.getInt32(4, true);
  const z = table.getInt32(8, true);
  return (count: number, index: number) => {
    const x = (count - 1) * 0xc00 - index * 0x1800;
    const yaw = table.getInt32(0x74 + ((count - 1) * 4 + index) * 4, true);
    return { x, y, z, angle: quantize(yaw) };
  };
}

// The party-wide impact shot faces the formation from the opposite side.
export function partyWideCamera(count: number, x = 0, y = 0) {
  const width = (count - 1) * 0x1800 + 0x1000;
  const distance = Math.max(0x6800, div(mul(width, 0xf74), Math.trunc(2.2 * 0x424)) - 0x2800);
  const target: Vector = [x, 0x1333 + y, 0];
  return [...perspective(15), ...lookAt(orbitPosition(target, direction(0x3243), distance, 0), target)];
}

export function partyCamera(
  anchor: ReturnType<ReturnType<typeof partyLineup>>,
  drop: number,
  scale: number,
  updates: number,
  previousFov: number,
) {
  const { x, y, z, angle } = anchor;
  const height = y + 4096 - Math.trunc(drop * 4096);
  // The lens changes after the minimum distance has been calculated.
  const { sin, cos } = direction(previousFov * 71);
  const minimum = Math.trunc((0x1800 * cos) / sin);
  const start = Math.max(minimum, 0x4000 + mul(0x1800, Math.trunc(scale * 4096)));
  const distance = Math.max(0x3000, start - 20 * updates);
  const radius = Math.round(Math.sqrt(mul(distance, distance) * 4096));
  const offset = (axis: number) => Math.floor((radius * Math.round(axis * 4096)) / 4096);
  const eye: Vector = [x + offset(Math.sin(angle)), height, z + offset(Math.cos(angle))];
  return [...perspective(15), ...lookAt(eye, [x, height, z])];
}

export function dimensions(rom: Rom) {
  const file = unfold(rom.file("data/prm/mon_data.gp2"))[1]?.()[0];
  if (!file) throw Error("Missing monster sizes");
  const data = view(file);
  const sizes = new Map<number, Size & { shadow: number }>();
  const count = data.getUint16(0, true) & 4095;
  for (let i = 0; i < count; i++) {
    const at = 4 + 28 * i;
    sizes.set(data.getUint16(at + 8, true), {
      width: 4 * data.getInt16(at + 12, true),
      height: data.getInt16(at + 14, true),
      shadow: data.getInt16(at + 18, true),
    });
  }
  return sizes;
}

export function formation(state: BattlePlayback, sizes: Map<number, Size>, order: readonly number[]) {
  const places = new Map<number, number>();
  let width = 0,
    height = 0;
  const widths = order.map((id) => {
    const actor = state.actors.find((a) => a.id === id);
    const size = actor && sizes.get(actor.monster);
    if (!size) throw Error("Missing lineup actor");
    const span = actor.narrow && order.length > 1 ? mul(size.width, 0xb33) : size.width;
    width += span;
    height = Math.max(height, size.height);
    return span;
  });
  const gaps = order.length - 1;
  const available = 0x4000 + gaps * 0x199 - width;
  const gap = gaps <= 0 ? 0 : available < 0 ? 0x199 : Math.min(0xb33, Math.trunc(available / gaps));
  width += gap * gaps;
  let x = -Math.trunc(width / 2);
  order.forEach((id, i) => {
    const half = (widths[i] ?? 0) >> 1;
    places.set(id, x + half);
    x += 2 * half + gap;
  });
  return { places, width, height: height + 0x800 };
}

// Fit the lineup in the wide angle, then ease the opening orbit once per
// camera update. Drawing the same tick again must not advance the easing.
export function lineupCamera(size: Size, lineup: NonNullable<BattlePlayback["lineup"]>, updates: number) {
  const width = div(mul(size.width, 0xed6), Math.trunc(2.2 * 0x5fe)) - 0x2800;
  const height = div(mul(size.height, 0xed6), Math.trunc(1.5 * 0x5fe)) - 0x2800;
  const level = Math.max(0x1333, size.height >> 1);
  const [x, y, z, tx, ty, tz] = lineup.preset ?? [
    0,
    Math.min(level, 0x2000),
    Math.max(0x3000, width, height),
    0,
    level,
    0,
  ];
  const target: Vector = [tx, ty, tz];
  const eye = orbitEye([x, y, z], target, lineup.turn === 0 ? updates : undefined);
  return {
    camera: [...perspective(22), ...lookAt(eye, target)],
    facing(position: number) {
      // Turn toward the centre line at the preset depth, before easing.
      const yaw = angle(-position, z + 0x2800);
      return quantize(yaw < 0 ? yaw + 0x6488 : yaw);
    },
  };
}

export function orbitParameters([x, y, z]: Vector, [tx, ty, tz]: Vector) {
  let yaw = Math.fround(Math.atan2(x - tx, z - tz));
  if (yaw < 0) yaw = Math.fround(yaw + Math.fround(Math.PI * 2));

  const square = (x: number) => Math.fround(x * x);
  const desired = Math.trunc(
    Math.fround(Math.sqrt(Math.fround(square(z - tz) + Math.fround(square(x - tx) + square(y - ty))))),
  );
  const rise = y - ty;
  return { yaw: Math.trunc(yaw * 4096), desired, rise };
}

export function orbitEye([x, y, z]: Vector, [tx, ty, tz]: Vector, updates?: number): Vector {
  const { yaw, desired, rise } = orbitParameters([x, y, z], [tx, ty, tz]);
  const angle = direction(yaw);
  let distance = desired,
    dy = rise;
  if (updates !== undefined) {
    distance += 0x3000;
    dy += 0x800;
    for (let i = 0; i < updates; i++) {
      if (Math.abs(dy - rise) < 40 && Math.abs(distance - desired) < 40) {
        dy = rise;
        distance = desired;
        break;
      }
      distance += mul(desired - distance, 4096 - 0xf33);
      dy += mul(rise - dy, 4096 - 0xf33);
    }
  }
  return orbitPosition([tx, ty, tz], angle, distance, dy);
}

export function orbitPosition(
  [tx, ty, tz]: Vector,
  angle: ReturnType<typeof direction>,
  distance: number,
  dy: number,
): Vector {
  const ground = Math.round(Math.sqrt(Math.max(0, mul(distance, distance) - mul(dy, dy)) * 4096));
  return [
    tx + Math.floor((ground * angle.sin) / 4096),
    ty + dy,
    tz + Math.floor((ground * angle.cos) / 4096),
  ];
}

// At the reward screen the party returns to its cells, keeping the
// heading of the last action. Orbit around the centre of those cells.
export function resultsCamera(state: BattlePlayback, tick: number, heading: number) {
  const { results, actors } = state;
  if (!results || tick <= results.tick) return;
  const places = new Map<number, ReturnType<typeof cellPosition>>();
  for (const { id, cell } of results.cells)
    if (actors.some((a) => a.id === id && a.slot < 4)) places.set(id, cellPosition(cell));
  let x = 0,
    z = 0;
  for (const point of places.values()) {
    x += point.x;
    z += point.z;
  }
  const average = places.size ? div(4096, places.size * 4096) : 0;
  x = mul(x, average);
  z = mul(z, average);
  let distance = 0xc000 - Math.round(Math.hypot(x, 0xcc, z));
  if (distance < 0x8000) {
    const ratio = div(distance, 0x8000);
    x = mul(x, ratio);
    z = mul(z, ratio);
    distance = 0xc000;
  }
  const target: Vector = [x, 0x800, z];
  const start = actors.some((a) => a.remainsOnDefeat) ? -0x999 : heading - 0x648;
  const yaw = (start + 14 * Math.ceil((tick - results.tick) / 2) + 0x6488) % 0x6488;
  const eye = orbitPosition(target, direction(yaw), distance, 0x1000);
  return { places, camera: [...perspective(15), ...lookAt(eye, target)] };
}
