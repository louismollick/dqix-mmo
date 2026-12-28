// Field geometry uses 12 fractional bits. Round at each vector operation,
// including intermediate projections, so a long walk doesn't drift.
export type Point = { x: number; y: number; z: number };
export type Triangle = { a: Point; b: Point; c: Point; n: Point };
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
  const k = squared ? (Math.floor(Math.sqrt(4 * squared)) * 2048) / squared : 0;
  return { x: Math.round(x * k), y: Math.round(y * k), z: Math.round(z * k) };
}
export function angle(dx: number, dz: number) {
  const { x, z } = normalize(dx, 0, dz);
  const ax = Math.abs(x),
    az = Math.abs(z);
  if (!ax && !az) return 0;
  const ratio = (div(Math.min(ax, az), Math.max(ax, az)) >> 5) / 128;
  const acute = Math.round(Q * Math.atan(ratio));
  const a = ax > az ? 6434 - acute : acute;
  return (x < 0 ? -1 : 1) * (z < 0 ? 12868 - a : a);
}

// Intersect a directed segment with a one-sided triangle. A plane hit
// outside the face needs an edge test in the second wall pass.
function hit(t: Triangle, start: Point, back: Point) {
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
  return mul(along, div(Q, d));
}

// Ground placement casts from one unit above the point. A stride starts
// half a unit higher, changing the fixed-point rounding of the hit.
const walkRay = { x: 0, y: 47104, z: 0 };
const placementRay = { x: 0, y: 45056, z: 0 };
export function floorHeight(t: Triangle, p: Point, mode: "walk" | "placement" = "walk") {
  const down = mode === "walk" ? walkRay : placementRay;
  const start = { x: p.x, y: p.y + (down.y - 40960), z: p.z };
  const fraction = hit(t, start, down);
  if (fraction === undefined || fraction < 0) return;
  const normal = cross(sub(t.b, t.a), sub(t.c, t.a));
  const k = div(dot(normal, t.a) - dot(normal, start), dot(normal, { x: 0, y: -down.y, z: 0 }));
  if (k >= 0 && k <= Q) return start.y + mul(-down.y, k) + 409;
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

export function slide(walls: Triangle[], p: Point, previous: Point) {
  const start = { ...p, y: p.y + radius };
  let center = start;
  let normal: Point | undefined, prior: Point | undefined;
  for (const edge of [false, true]) {
    for (const t of walls) {
      const offset = scale(t.n, -radius),
        fraction = hit(t, center, { x: -offset.x, y: -offset.y, z: -offset.z });
      if (fraction === undefined) continue;
      const before = center;
      if (!edge && fraction >= 0) {
        center = add(add(center, scale(offset, fraction)), scale(t.n, radius));
        normal = t.n;
      } else if (edge && fraction < 0) {
        const near = closest(t, center),
          v = sub(center, near);
        const d = mul(v.x, v.x) + mul(v.y, v.y) + mul(v.z, v.z);
        if (!d || d >= radius / 2) continue;
        center = add(near, scale(v, div(radius, Math.round(Math.sqrt(d * Q)))));
        normal ??= t.n;
      } else continue;
      if (prior) {
        const cos = dot(t.n, prior);
        if (cos > 2048 && cos < 4055) {
          const origin = { ...previous, y: start.y },
            travel = sub(start, origin);
          if (dot(sub(before, origin), travel) < 0 || dot(sub(center, origin), travel) < 0)
            return { x: previous.x, z: previous.z, normal };
        }
      }
      prior = t.n;
    }
  }
  if (normal) return { x: center.x, z: center.z, normal };
}
