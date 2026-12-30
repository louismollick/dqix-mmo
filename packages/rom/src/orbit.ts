import { mul } from "./contact.ts";

export type Vector = [number, number, number];
export function direction(radians: number) {
  const theta = quantize(radians);
  return { sin: Math.round(4096 * Math.sin(theta)), cos: Math.round(4096 * Math.cos(theta)) };
}

export function quantize(radians: number) {
  const step = Math.trunc((radians << 16) / 0x6488) & 65535;
  return ((step >> 4) * Math.PI) / 2048;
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
