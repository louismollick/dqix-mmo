// Field geometry uses 12 fractional bits. Round at each vector operation,
// including intermediate projections, so a long walk doesn't drift.
export type Point = { x: number; y: number; z: number };
export type Surface = readonly [number, number];
export type Triangle = { a: Point; b: Point; c: Point; n: Point; surface?: Surface | undefined };
export const Q = 4096;
export const radius = Q / 2;
const round = (n: number) => Math.round(n / Q) | 0;
export const mul = (a: number, b: number) => round(a * b);
export const div = (a: number, b: number) => Math.round((a * Q) / b) | 0;
export const add = (a: Point, b: Point) => ({ x: a.x + b.x, y: a.y + b.y, z: a.z + b.z });
export const sub = (a: Point, b: Point) => ({ x: a.x - b.x, y: a.y - b.y, z: a.z - b.z });
export const scale = (p: Point, k: number) => ({ x: mul(p.x, k), y: mul(p.y, k), z: mul(p.z, k) });
const dot = (a: Point, b: Point) => round(a.x * b.x + a.y * b.y + a.z * b.z);
const cross = (a: Point, b: Point) => ({
  x: round(a.y * b.z - a.z * b.y),
  y: round(a.z * b.x - a.x * b.z),
  z: round(a.x * b.y - a.y * b.x),
});
export function normalize(x: number, y: number, z: number) {
  const squared = x * x + y * y + z * z;
  // Nitro rounds down the reciprocal before multiplying by twice the length.
  const k = squared ? (Math.floor(2 ** 56 / squared) * Math.floor(Math.sqrt(4 * squared))) / 2 ** 45 : 0;
  return { x: Math.round(x * k), y: Math.round(y * k), z: Math.round(z * k) };
}
export function angle(dx: number, dz: number) {
  const { x, z } = normalize(dx, 0, dz);
  return atan2(x, z);
}
export function atan2(x: number, z: number) {
  const ax = Math.abs(x),
    az = Math.abs(z);
  if (!ax && !az) return 0;
  const ratio = (div(Math.min(ax, az), Math.max(ax, az)) >> 5) / 128;
  const acute = Math.round(Q * Math.atan(ratio));
  const a = ax > az ? 6434 - acute : acute;
  return ((x < 0 ? -1 : 1) * (z < 0 ? 12868 - a : a)) | 0;
}

// Intersect a directed segment with a one-sided triangle. A plane hit
// outside the face needs an edge test in the second wall pass.
function hit(t: Triangle, start: Point, back: Point, floor?: { height: number }) {
  const u = sub(t.b, t.a),
    v = sub(t.c, t.a),
    normal = cross(u, v);
  const d = dot(back, normal);
  if (d <= 0) return;
  const from = sub(start, t.a),
    along = dot(from, normal);
  if (along < 0 || along > d) return;
  const axis = cross(back, from),
    b = dot(v, axis),
    c = -dot(u, axis);
  if (b < 0 || c < 0 || b + c > d) return -1;
  const inv = div(Q, d);
  if (floor) {
    const second = mul(b, inv),
      third = mul(c, inv);
    floor.height = mul(t.a.y, Q - second - third) + mul(t.b.y, second) + mul(t.c.y, third);
  }
  return mul(along, inv);
}

export function floorHeight(triangles: Triangle[], p: Point, dx = 0, dz = 0) {
  return floorContact(triangles, p, dx, dz)?.height;
}
export function floorContact(triangles: Triangle[], p: Point, dx = 0, dz = 0, rise = 6144) {
  // The ledge probes offset the top twice in Z and leave the bottom Z alone.
  const start = { x: p.x + dx, y: p.y + rise, z: p.z + 2 * dz };
  const ray = { x: 0, y: 40960 + rise, z: 2 * dz };
  let best: Triangle | undefined,
    height = -Infinity;
  // Rank by rounded barycentric height. Intersect only the winning plane.
  const floor = { height: 0 };
  for (const t of triangles) {
    const fraction = hit(t, start, ray, floor);
    if (fraction === undefined || fraction < 0 || floor.height <= height) continue;
    best = t;
    height = floor.height;
  }
  if (!best) return;
  const normal = cross(sub(best.b, best.a), sub(best.c, best.a));
  const k = div(dot(normal, best.a) - dot(normal, start), dot(normal, { x: 0, y: -ray.y, z: -ray.z }));
  if (k >= 0 && k <= Q) return { height: start.y + mul(-ray.y, k) + 409, surface: best.surface };
}

// Closest point on a triangle boundary, using the Voronoi regions of
// the three vertices and their adjoining edges.
function closest({ a, b, c }: Triangle, p: Point) {
  const ab = sub(b, a),
    ac = sub(c, a);
  const s = dot(ab, sub(p, a)),
    t = dot(ac, sub(p, a));
  const u = dot(ab, sub(p, b)),
    v = dot(ac, sub(p, b));
  const w = dot(ab, sub(p, c)),
    r = dot(ac, sub(p, c));
  if (s <= 0 && t <= 0) return a;
  if (u >= 0 && u >= v) return b;
  if (s >= 0 && u <= 0 && mul(s, v) <= mul(u, t)) return add(a, scale(ab, div(s, s - u)));
  if (r >= 0 && r >= w) return c;
  if (t >= 0 && r <= 0 && mul(w, t) <= mul(s, r)) return add(a, scale(ac, div(t, t - r)));
  if (v >= u && w >= r && mul(u, r) <= mul(w, v)) return add(b, scale(sub(c, b), div(v - u, v - u + w - r)));
  return p;
}

export function slide(walls: Triangle[], p: Point, previous: Point | null, reach = radius) {
  const start = { ...p, y: p.y + radius };
  let center = start,
    priorCenter = start;
  let normal: Point | undefined, prior: Point | undefined;
  for (const edge of [false, true]) {
    for (const t of walls) {
      const offset = scale(t.n, -reach),
        fraction = hit(t, center, { x: -offset.x, y: -offset.y, z: -offset.z });
      if (fraction === undefined) continue;
      const before = center;
      if (!edge && fraction >= 0) {
        center = add(add(center, scale(offset, fraction)), scale(t.n, reach));
        normal = t.n;
      } else if (edge && fraction < 0) {
        const near = closest(t, center),
          v = sub(center, near);
        const d = mul(v.x, v.x) + mul(v.y, v.y) + mul(v.z, v.z);
        if (d >= mul(reach, reach)) continue;
        // A zero-length push still steers the next stride along this wall.
        center = d ? add(near, scale(v, div(reach, Math.round(Math.sqrt(d * Q))))) : near;
        normal ??= t.n;
      } else continue;
      if (prior && previous) {
        const cos = dot(t.n, prior);
        if (cos > 2048 && cos < 4055) {
          // A corner can undo the stride. Compare to the centre before
          // the preceding push, which may have crossed the desired path.
          const origin = { ...previous, y: start.y },
            travel = sub(start, origin),
            past = sub(priorCenter, origin),
            current = sub(center, origin);
          const change = sub(center, priorCenter);
          const gap = Math.round(Math.hypot(change.x, change.y, change.z));
          if (
            gap > 4 &&
            dot(past, current) < gap * 0x4cc &&
            (dot(past, travel) < 0 || dot(current, travel) < 0)
          )
            return { x: previous.x, z: previous.z, normal };
        }
      }
      priorCenter = before;
      prior = t.n;
    }
  }
  if (normal) return { x: center.x, z: center.z, normal };
}
