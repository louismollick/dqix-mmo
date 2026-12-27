import { type Rom, view } from "./rom.ts";
import { unfold } from "./unfold.ts";

export type Point = { x: number; y: number; z: number };
export type Pose = Point & { yaw: number; target: number; speed: number; moving: boolean; stopped?: boolean };
export type Circle = Point & { radius: number };
export type Piece = [
  member: number,
  part: number,
  x: number,
  y: number,
  z: number,
  angle: number,
  flags: number,
];
type Triangle = { a: Point; b: Point; c: Point; n: Point };
type Exit = Point & { dx: number; dy: number; dz: number; cos: number; sin: number };
export type Terrain = { triangles: Triangle[]; exits: Exit[] };

const Q = 4096,
  R = 2048;
export const STEP = 786;

// Map feature records have packed two-bit argument types followed by aligned words.
function exits(rom: Rom, map: string) {
  const bytes = unfold(rom.file(`data/map/${map}.ambl`))[0]?.()[0];
  if (!bytes) throw Error("Missing map features");
  const data = view(bytes);
  const result: Exit[] = [];
  let at = 16;
  for (let count = data.getUint32(0, true); count > 0; count--) {
    const op = data.getUint16(at, true),
      n = data.getUint8(at + 2);
    const start = at + 4 * Math.ceil((3 + n / 4) / 4);
    if (op === 114) {
      const arg = (i: number) => {
        const kind = (data.getUint8(at + 3 + (i >> 2)) >> (2 * (i & 3))) & 3;
        if (i >= n || (kind !== 1 && kind !== 2)) throw Error("Unknown exit");
        return Math.trunc(
          Q * (kind === 1 ? data.getInt32(start + i * 4, true) : data.getFloat32(start + i * 4, true)),
        );
      };
      const angle = arg(6) / Q;
      if (arg(7) !== Q)
        result.push({
          x: arg(0),
          y: arg(1),
          z: arg(2),
          dx: arg(3) >> 1,
          dy: arg(4) >> 1,
          dz: arg(5) >> 1,
          cos: Math.cos(angle),
          sin: Math.sin(angle),
        });
    }
    at = start + 4 * n;
  }
  return result;
}

export function terrain(rom: Rom, map: string, pieces: Piece[]): Terrain {
  const members = unfold(rom.file(`data/map/${map}.amdj`));
  const triangles: Triangle[] = [];
  for (const [member, part, x, y, z, angle, flags] of pieces) {
    if (flags & 4) continue;
    const bytes = members[member]?.()[part];
    if (!bytes) throw Error("Missing collision mesh");
    const v = view(bytes);
    const count = v.getUint32(20, true),
      scale = 2 ** v.getUint32(4, true);
    if (
      v.getUint32(0, true) !== 3 ||
      v.getUint32(36, true) !== 60 ||
      v.getUint32(40, true) !== 60 + 28 * count ||
      60 + 28 * count > bytes.length ||
      scale > Q
    )
      throw Error("Unsupported collision mesh");
    const s = Math.sin(angle / Q),
      c = Math.cos(angle / Q);
    for (let i = 0; i < count; i++) {
      const point = (j: number, unit = scale) => {
        const at = 60 + 28 * i + j * 2;
        const u = v.getInt16(at, true) * unit,
          w = v.getInt16(at + 4, true) * unit;
        return {
          x: c * u + s * w + (j === 9 ? 0 : x),
          y: v.getInt16(at + 2, true) * unit + (j === 9 ? 0 : y),
          z: c * w - s * u + (j === 9 ? 0 : z),
        };
      };
      triangles.push({ a: point(0), b: point(3), c: point(6), n: point(9, 1 / Q) });
    }
  }
  return { triangles, exits: exits(rom, map) };
}

// Intersect the wall with the horizontal plane through the centre of the Hero.
function section(a: Point, b: Point, y: number) {
  if (a.y > y === b.y > y) return;
  const t = (y - a.y) / (b.y - a.y);
  return { x: a.x + t * (b.x - a.x), z: a.z + t * (b.z - a.z) };
}

function resolve({ triangles, exits }: Terrain, { x, y, z }: Point, actors: Circle[]) {
  for (const p of actors) {
    const dx = x - p.x,
      dz = z - p.z,
      d = Math.hypot(dx, dz);
    if (d >= p.radius || Math.abs(y - p.y) >= 8192) continue;
    const push = p.radius / Math.max(R, d);
    x = p.x + dx * push;
    z = p.z + dz * push;
  }
  let ground = -Infinity,
    normal: number | undefined;
  const walls = [];
  for (const { a, b, c, n } of triangles) {
    if (
      Math.min(a.x, b.x, c.x) > x + R ||
      Math.max(a.x, b.x, c.x) < x - R ||
      Math.min(a.z, b.z, c.z) > z + R ||
      Math.max(a.z, b.z, c.z) < z - R
    )
      continue;
    if (n.y > 0.5) {
      const u = b.x - a.x,
        v = b.z - a.z,
        w = c.x - a.x,
        j = c.z - a.z,
        k = x - a.x,
        l = z - a.z;
      const det = u * j - v * w,
        s = (k * j - l * w) / det,
        f = (l * u - k * v) / det;
      if (s >= 0 && f >= 0 && s + f <= 1) {
        const height = a.y + (b.y - a.y) * s + (c.y - a.y) * f + 409;
        if (height - y < Q) ground = Math.max(ground, height);
      }
    } else {
      const ab = section(a, b, y + R),
        bc = section(b, c, y + R),
        ca = section(c, a, y + R);
      const p = ab ?? bc,
        q = ca ?? bc;
      if (p && q && p !== q) walls.push({ p, q, n });
    }
  }
  for (let pass = 0; pass < 2; pass++)
    for (const { p, q, n } of walls) {
      const u = q.x - p.x,
        v = q.z - p.z;
      const t = Math.max(0, Math.min(1, ((x - p.x) * u + (z - p.z) * v) / (u * u + v * v || 1)));
      const dx = x - p.x - t * u,
        dz = z - p.z - t * v,
        d = Math.hypot(dx, dz);
      if (d >= R || d < 0.01 || dx * n.x + dz * n.z < 0) continue;
      x += dx * (R / d - 1);
      z += dz * (R / d - 1);
      normal = Math.round(Math.atan2(n.x, n.z) * Q);
    }
  // Sliding along a wall can put us back inside a blocker. Wait for
  // the next pose instead of pushing through the gap between them.
  if (
    normal !== undefined &&
    actors.some((p) => Math.abs(y - p.y) < 8192 && Math.hypot(x - p.x, z - p.z) < p.radius - 1)
  )
    return;
  if (
    ground <= y - R ||
    exits.some((e) => {
      const u = x - e.x,
        v = z - e.z;
      return (
        Math.abs(y - e.y) <= e.dy &&
        Math.abs(e.cos * u - e.sin * v) <= e.dx &&
        Math.abs(e.sin * u + e.cos * v) <= e.dz
      );
    })
  )
    return;
  if (Math.abs(y - ground) > 40) y = Math.round(ground);
  return { x: Math.round(x), y, z: Math.round(z), normal };
}

const half = 12868,
  turn = 2 * half,
  limit = STEP / 2;
export const signed = (a: number) => (a > half ? a - turn : a < -half ? a + turn : a);
const wrap = (a: number) => (a + turn) % turn;

// One 30 Hz movement update. Travel uses the previous target and speed.
// Buttons sampled on this update set the next target.
export function step(s: Pose, buttons: number, geom: Terrain, actors: Circle[]): Pose {
  if (s.stopped) return s;
  const yaw = wrap(s.yaw + Math.max(-1608, Math.min(1608, signed(s.target - s.yaw))));
  const speed =
    2 * Math.min(Math.max(0, s.speed), Math.round(limit * (1 - Math.abs(signed(s.target - yaw)) / half)));
  const a = (s.target * Math.PI) / half;
  const out = resolve(
    geom,
    { x: s.x + Math.round(Math.sin(a) * speed), y: s.y, z: s.z + Math.round(Math.cos(a) * speed) },
    actors,
  );
  if (!out) return { ...s, stopped: true };
  const moving = !!(buttons & 240);
  let target = moving
    ? wrap(
        Math.round(
          (Math.atan2(
            Number(!!(buttons & 16)) - Number(!!(buttons & 32)),
            Number(!!(buttons & 128)) - Number(!!(buttons & 64)),
          ) *
            half) /
            Math.PI,
        ),
      )
    : s.target;
  const dx = out.x - s.x,
    dy = out.y - s.y,
    dz = out.z - s.z;
  const d = Math.hypot(dx, dy, dz);
  if (out.normal !== undefined && d >= 40) {
    const relative = signed(wrap(target - out.normal));
    if (Math.abs(relative) > 6434 && Math.abs(relative) < 10294) {
      const tangent = out.normal + Math.sign(relative) * 6772;
      if (Math.abs(signed(tangent - Math.atan2(dx, dz) * Q)) < 643) target = wrap(tangent);
    }
  }
  const scale = Math.max(Math.abs(dx), Math.abs(dy), Math.abs(dz)) <= 64 ? 0 : Math.min(1, speed / d);
  return {
    x: s.x + Math.round(dx * scale),
    y: s.y + Math.round(dy * scale),
    z: s.z + Math.round(dz * scale),
    yaw,
    target,
    moving,
    speed: s.moving ? (s.speed < limit ? s.speed + 80 : limit) : s.speed > 0 ? s.speed - 80 : 0,
  };
}
