import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { normalize } from "@dqix/wire/model/joints";
import type { BattlePlayback } from "./player.ts";

type Vector = [number, number, number];
type Size = { width: number; height: number };
const mul = (a: number, b: number) => Math.round((a * b) / 4096);
const div = (a: number, b: number) => Math.round((a * 4096) / b);
function direction(radians: number) {
  const step = Math.trunc((radians << 16) / 0x6488) & 65535;
  const angle = ((step >> 4) * Math.PI) / 2048;
  return { sin: Math.round(4096 * Math.sin(angle)), cos: Math.round(4096 * Math.cos(angle)) };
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

function lookAt(eye: Vector, target: Vector) {
  const [x, y, z] = eye;
  const [a, b, c] = unit(x - target[0], y - target[1], z - target[2]);
  const [r, _, s] = unit(c, 0, -a);
  const upX = mul(b, s),
    upY = Math.round((c * r - a * s) / 4096),
    upZ = -mul(b, r);
  const shift = (i: number, j: number, k: number) => -Math.round((x * i + y * j + z * k) / 4096);
  return [r, upX, a, 0, upY, b, s, upZ, c, shift(r, 0, s), shift(upX, upY, upZ), shift(a, b, c)];
}

export function dimensions(rom: Rom) {
  const file = unfold(rom.file("data/prm/mon_data.gp2"))[1]?.()[0];
  if (!file) throw Error("Missing monster sizes");
  const data = view(file);
  const sizes = new Map<number, Size>();
  const count = data.getUint16(0, true) & 4095;
  for (let i = 0; i < count; i++) {
    const at = 4 + 28 * i;
    sizes.set(data.getUint16(at + 8, true), {
      width: 4 * data.getInt16(at + 12, true),
      height: data.getInt16(at + 14, true),
    });
  }
  return sizes;
}

export function formation(state: BattlePlayback, sizes: Map<number, Size>) {
  const places = new Map<number, number>();
  const members = state.actors.filter((a) => a.slot < 4);
  for (const [i, a] of members.entries()) places.set(a.id, (members.length - 1 - 2 * i) * 0xc00);
  const order = state.lineup?.enemies ?? [];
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
  let yaw = Math.fround(Math.atan2(x - tx, z - tz));
  if (yaw < 0) yaw = Math.fround(yaw + Math.fround(Math.PI * 2));
  const angle = direction(Math.trunc(yaw * 4096));
  const square = (x: number) => Math.fround(x * x);
  const desired = Math.trunc(
    Math.fround(Math.sqrt(Math.fround(square(z - tz) + Math.fround(square(x - tx) + square(y - ty))))),
  );
  const rise = y - ty;
  let distance = desired,
    dy = rise;
  if (lineup.turn === 0) {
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
  const ground = Math.round(Math.sqrt(Math.max(0, mul(distance, distance) - mul(dy, dy)) * 4096));
  const eye: Vector = [
    tx + Math.floor((ground * angle.sin) / 4096),
    ty + dy,
    tz + Math.floor((ground * angle.cos) / 4096),
  ];
  return [...perspective(22), ...lookAt(eye, [tx, ty, tz])];
}
