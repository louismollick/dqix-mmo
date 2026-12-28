import { required } from "./records.ts";

export type Path = {
  points: number[][];
  duration: number;
  cursor?: number;
  stride?: number;
};

function distance(a: number[], b: number[]) {
  return Math.round(Math.hypot(...a.map((v, i) => v - required(b[i]))));
}

// Event paths divide time equally between successive points. Each segment is
// a cubic Hermite curve. The end tangent is zero, unlike the start tangent.
function sample(path: Path, at: number, span: number) {
  const i = Math.floor(at / span);
  const points = path.points;
  if (i >= points.length - 1) return required(points.at(-1));
  const t = Math.round(((at - i * span) * 4096) / span);
  const mul = (a: number, b: number) => Math.round((a * b) / 4096);
  const t2 = mul(t, t),
    t3 = mul(t2, t);
  return required(points[i]).map((v, j) => {
    const next = required(points[i + 1]?.[j]);
    const start = i ? Math.round((next - required(points[i - 1]?.[j])) / 2) : next - v;
    const end = i === points.length - 2 ? 0 : Math.round((required(points[i + 2]?.[j]) - v) / 2);
    return (
      v + mul(start, t) + mul(3 * (next - v) - 2 * start - end, t2) + mul(2 * (v - next) + start + end, t3)
    );
  });
}

// Measure the path at whole frames, then find the next point at least one
// stride away by stepping forward in the original's fractional increments.
export function follow(path: Path, previous: number[]) {
  const { points, duration } = path;
  if (points.length < 2 || duration < points.length - 1 || duration > 65535)
    throw Error("Invalid event motion path");
  const span = Math.trunc(duration / (points.length - 1)) * 4096,
    end = (points.length - 1) * span;
  if (path.cursor === undefined) {
    let last = required(points[0]),
      length = 0;
    for (let at = 4096; at <= end; at += 4096) {
      const next = sample(path, at, span);
      length += distance(last, next);
      last = next;
    }
    path.stride = Math.round(length / duration);
    path.cursor = 0;
    return required(points[0]);
  }
  if (!path.stride || path.cursor >= end) return;
  while (path.cursor < end) {
    path.cursor += 0x199;
    const next = sample(path, path.cursor, span);
    if (path.cursor >= end || distance(previous, next) >= path.stride) return next;
  }
}
