import {
  angle,
  div,
  floorContact,
  floorHeight,
  mul,
  normalize,
  type Point,
  Q,
  radius as R,
  type Surface,
  slide,
  type Triangle,
} from "./contact.ts";
import { type Rom, view } from "./rom.ts";
import { unfold } from "./unfold.ts";

export type { Point } from "./contact.ts";
export type Pose = Point & {
  yaw: number;
  target: number;
  speed: number;
  moving: boolean;
  paused?: boolean;
  stopped?: boolean;
  fall?: number;
  surface?: Surface | undefined;
};
export type Blocker = Point &
  (
    | { radius: number }
    | { boss: number }
    | { pot: true; suppressPrompt?: boolean }
    | { chest: number; closed: boolean }
  );
export const OPENING = 1 << 16;
export type Piece = [
  member: number,
  part: number,
  x: number,
  y: number,
  z: number,
  angle: number,
  flags: number,
  file?: number,
  tile?: number,
];

type Box = Point & { dx: number; dy: number; dz: number; cos: number; sin: number };
export const STEP = 786;
export const SPEED_CHANGE = 80;

// Map feature records have packed two-bit argument types followed by aligned words.
function features(rom: Rom, map: string) {
  // Some archives put a BTX0 texture before the feature records.
  const members = unfold(rom.file(`data/map/${map}.ambl`));
  const first = members[0]?.()[0];
  const bytes = first && view(first).getUint32(0, true) === 0x30585442 ? members[1]?.()[0] : first;
  if (!bytes) throw Error("Missing map features");
  const data = view(bytes);
  const exits: Box[] = [],
    prompts: Prompt[] = [];
  let at = 16;
  for (let count = data.getUint32(0, true); count > 0; count--) {
    const op = data.getUint16(at, true),
      n = data.getUint8(at + 2);
    const start = at + 4 * Math.ceil((3 + n / 4) / 4);
    if (op === 114 || (op === 115 && n >= 9)) {
      const arg = (i: number) => {
        const kind = (data.getUint8(at + 3 + (i >> 2)) >> (2 * (i & 3))) & 3;
        if (i >= n || (kind !== 1 && kind !== 2)) throw Error("Unknown map feature");
        return Math.trunc(
          Q * (kind === 1 ? data.getInt32(start + i * 4, true) : data.getFloat32(start + i * 4, true)),
        );
      };
      const i = op === 115 ? 1 : 0;
      const kind = i ? arg(0) / Q : 0;
      if (i ? kind === 2 || kind === 5 || kind === 8 : arg(7) !== Q) {
        const angle = arg(i + 6) / Q;
        const box = {
          x: arg(i),
          y: arg(i + 1),
          z: arg(i + 2),
          dx: arg(i + 3) >> 1,
          dy: arg(i + 4) >> 1,
          dz: arg(i + 5) >> 1,
          cos: Math.cos(angle),
          sin: Math.sin(angle),
        };
        if (i) prompts.push({ ...box, kind, facing: arg(8) });
        else exits.push(box);
      }
    }
    at = start + 4 * n;
  }
  return { exits, prompts };
}

type Prompt = Box & { kind: number; facing: number };
function inside(e: Box, x: number, y: number, z: number, margin = 0) {
  const u = x - e.x,
    v = z - e.z;
  return (
    Math.abs(y - e.y) <= e.dy &&
    Math.abs(e.cos * u - e.sin * v) <= e.dx + margin &&
    Math.abs(e.sin * u + e.cos * v) <= e.dz + margin
  );
}

// The leader slows down on approach even before the door opens.
function approach(s: Pose, prompts: Prompt[], direction: number | undefined) {
  let speed = s.speed,
    door = false;
  for (const p of prompts) {
    if ((p.kind === 2 && door) || !inside(p, s.x, s.y, s.z)) continue;
    const dot = direction === undefined ? 0 : Math.round(Math.cos((p.facing - direction) / Q) * Q);
    if (p.kind === 2 ? dot <= 409 : dot >= (p.kind === 5 ? 1228 : 819)) {
      speed = mul(speed, 3276);
      if (p.kind === 2) door = true;
    }
  }
  return speed;
}

type Mesh = { query: (x: number, z: number, extent?: number) => Triangle[]; unit: number };
type Block = Point & Mesh & { sin: number; cos: number };
export type Terrain = {
  ledges?: { x: number; z: number }[];
  blocks: Block[];
  tiles?: Map<number, Block>;
  exits: Box[];
  prompts: Prompt[];
};

// Staggered rows in the ROM already index nearby triangles. Visit the
// center hexagon, its vertical neighbors and then its sides, in order.
function mesh(bytes: Uint8Array): Mesh {
  const v = view(bytes);
  const u = (at: number) => v.getUint32(at, true),
    h = (at: number) => v.getInt16(at, true);
  const count = u(20),
    unit = 2 ** u(4),
    size = h(24),
    width = u(28),
    height = u(32);
  const counts = u(40),
    starts = u(44),
    indices = u(48);
  const cells = width * height + (height >> 1);
  if (
    u(0) !== 3 ||
    u(36) !== 60 ||
    counts !== 60 + 28 * count ||
    unit > Q ||
    size <= 0 ||
    !cells ||
    counts + cells > starts ||
    starts + cells * 2 > indices ||
    indices > bytes.length ||
    u(52) > 128 ||
    u(56) + 8 * u(52) > bytes.length
  )
    throw Error("Unsupported collision mesh");
  const surfaces = Array.from({ length: u(52) }, (_, i) => [u(u(56) + 8 * i), u(u(56) + 8 * i + 4)] as const);
  const faces: Triangle[] = [];
  for (let i = 0; i < count; i++) {
    const point = (j: number, s = unit) => {
      const at = 60 + 28 * i + j * 2;
      return { x: h(at) * s, y: h(at + 2) * s, z: h(at + 4) * s };
    };
    const surface = surfaces[v.getUint8(60 + 28 * i + 27) >>> 1];
    faces.push({ surface, a: point(0), b: point(3), c: point(6), n: point(9, 1) });
  }
  // Reject unsupported layouts at load time, before a frame queries them.
  for (let i = 0; i < cells; i++) {
    const end = v.getUint16(starts + 2 * i, true) + v.getUint8(counts + i);
    if (indices + end * 2 > bytes.length) throw Error("Invalid collision grid");
  }
  const cache = new Map<number, Triangle[]>();
  const col = (d: number) => Math.trunc(div(d, size) / Q);
  return {
    unit,
    query(x, z, extent = R) {
      // The grid lookup takes the midpoint *after* quantizing both ends
      // of the box. Odd monster widths can select a different first cell.
      const mid = (v: number) =>
        Math.trunc((Math.floor((v + extent) / unit) + Math.floor((v - extent) / unit)) / 2);
      const row = col(mid(z) - h(12)),
        odd = row & 1;
      const column = col(mid(x) - h(8) + (odd ? size >> 1 : 0));
      if (cells > 7 && (row < 0 || row >= height || column < 0 || column >= width + odd)) return [];
      const key = cells <= 7 ? 0 : row * width + column + (row >> 1);
      const previous = cache.get(key);
      if (previous) return previous;
      const selected = new Set<Triangle>();
      function visit(cell: number) {
        const offset = indices + 2 * v.getUint16(starts + 2 * cell, true);
        for (let i = 0; i < v.getUint8(counts + cell); i++) {
          const face = faces[v.getUint16(offset + 2 * i, true)];
          if (!face) throw Error("Invalid collision face");
          selected.add(face);
        }
      }
      if (cells <= 7) for (let i = 0; i < cells; i++) visit(i);
      else {
        visit(key);
        if (row > 0) {
          if (!odd) visit(key - width);
          if (!odd || column > 0) visit(key - width - 1);
          if (odd && column < width) visit(key - width);
        }
        if (row + 1 < height) {
          if (!odd || column > 0) visit(key + width);
          if (!odd || column < width) visit(key + width + 1);
        }
        if (column > 0) visit(key - 1);
        if (column + 1 < width + odd) visit(key + 1);
      }
      const result = [...selected];
      cache.set(key, result);
      return result;
    },
  };
}

export function terrain(rom: Rom, map: string, pieces: Piece[]): Terrain {
  const files = new Map<number, ReturnType<typeof unfold>>();
  const meshes = new Map<string, Mesh>();
  const main = rom.paths.get(`data/map/${map}.amdj`);
  const blocks: Block[] = [],
    tiles = new Map<number, Block>();
  for (const [member, part, x, y, z, angle, flags, file = main, tile] of pieces) {
    if (flags & (tile === undefined ? 5 | OPENING : 4)) continue;
    if (file === undefined) throw Error("Missing collision archive");
    const id = [file, member, part].join("/");
    let shape = meshes.get(id);
    if (!shape) {
      let members = files.get(file);
      if (!members) {
        members = unfold(rom.file(file));
        files.set(file, members);
      }
      const bytes = members[member]?.()[part];
      if (!bytes) throw Error("Missing collision mesh");
      shape = mesh(bytes);
      meshes.set(id, shape);
    }
    const turns = Math.round(angle / 6434);
    if (Math.abs(angle - turns * 6434) > 2) throw Error("Unsupported rotation");
    const sin = Math.round(Math.sin((turns * Math.PI) / 2)),
      cos = Math.round(Math.cos((turns * Math.PI) / 2));
    const block = { x, y, z, sin, cos, ...shape };
    if (tile !== undefined && tile < 256) tiles.set(tile, block);
    else blocks.push(block);
  }
  if (tiles.size) return { blocks, tiles, exits: [], prompts: [] };
  if (!blocks.length) throw Error("No active collision mesh");
  // A private floor may reuse another map's collision and features.
  const source =
    !rom.paths.has(`data/map/${map}.ambl`) && pieces[0]?.[7] !== undefined
      ? [...rom.paths].find(([, id]) => id === pieces[0]?.[7])?.[0].slice(9, -5)
      : map;
  if (!source) throw Error("Missing map features");
  // An open door keeps its interaction box, but its collision piece
  // is inactive. A hinge can lie up to one radius outside the box.
  const { exits, prompts } = features(rom, source);
  return {
    blocks,
    exits,
    prompts: prompts.filter(
      (p) => p.kind !== 2 || !pieces.some((t) => t[6] & 1 && inside(p, t[2], p.y, t[4], R)),
    ),
  };
}

// Four vertical sides. Half extents measured by approaching the chest
// along each axis. Build the faces locally so they use the same edge test.
function chestFaces() {
  const faces: Triangle[] = [];
  // Walk the perimeter from the front towards the negative X side.
  for (let i = 0; i < 4; i++) {
    const side = !!(i & 1),
      sign = i === 0 || i === 3 ? 1 : -1;
    const x = side ? 1800 * sign : 0,
      z = side ? 0 : 1375 * sign;
    const dx = side ? 0 : 1800 * sign,
      dz = side ? -1375 * sign : 0;
    const a = { x: x - dx, y: 0, z: z - dz },
      b = { x: x + dx, y: 0, z: z + dz };
    const c = { ...a, y: Q },
      d = { ...b, y: Q };
    const n = { x: side ? sign * Q : 0, y: 0, z: side ? 0 : sign * Q };
    // Order matters at corners. Test the upper triangle first.
    faces.push({ a: d, b: c, c: b, n }, { a: c, b: a, c: b, n });
  }
  return faces;
}
const chestWalls = chestFaces();

function chestContact(chest: Point & { chest: number }, x: number, y: number, z: number, reach = R) {
  const u = x - chest.x,
    v = z - chest.z;
  if (Math.abs(y - chest.y) > Q || mul(u, u) + mul(v, v) > Q) return;
  const a = (25735 - chest.chest) / Q;
  const s = Math.trunc(Math.fround(Math.sin(a)) * Q),
    c = Math.trunc(Math.fround(Math.cos(a)) * Q);
  const local = { x: Math.floor((u * c + v * s) / Q), y: y - chest.y, z: Math.floor((v * c - u * s) / Q) };
  const hit = slide(chestWalls, local, local, reach);
  if (!hit) return;
  // Nitro rounds the determinant once, then truncates each signed
  // inverse coefficient separately, including the negative sine.
  const inv = div(Q, Math.round((s * s + c * c) / Q)),
    cos = Math.floor((c * inv) / Q),
    sin = Math.floor((s * inv) / Q),
    negativeSin = Math.floor((-s * inv) / Q);
  return {
    x: chest.x + Math.floor((hit.x * cos + hit.z * negativeSin) / Q),
    z: chest.z + Math.floor((hit.z * cos + hit.x * sin) / Q),
    normal: angle(hit.normal.x, hit.normal.z),
    wall: hit.normal,
  };
}

export function resolve(
  { blocks, tiles, ledges, snapToGround }: Terrain & { snapToGround?: boolean },
  { x, y, z }: Point,
  actors: Blocker[],
  previous: Pose | null,
  yaw: number,
  input: number | undefined,
  startHeight = y,
  collideWalls = true,
  body?: { radius: number; height: number },
) {
  const reach = body ? Math.max(R, body.radius >> 2) : R;
  let wallNormal: Point | undefined;
  let pot: Point | undefined,
    offset = 3217;
  let chestPrompt: Point | undefined,
    facing = 3217;
  let contact: Point | undefined;
  let touched = false,
    normal: number | undefined;
  for (const p of actors) {
    if ("boss" in p) continue;
    if ("chest" in p) {
      if (previous) {
        const u = p.x - previous.x,
          v = p.z - previous.z;
        if (p.closed && Math.abs(p.y - previous.y) <= Q && mul(u, u) + mul(v, v) <= 6144) {
          const angleTo = Math.abs(signed(angle(u, v) - previous.yaw));
          if (angleTo < facing) {
            chestPrompt = p;
            facing = angleTo;
          }
        }
      }
      if (!collideWalls) continue;
      const hit = chestContact(p, x, y, z, reach);
      if (hit) {
        contact ??= { x, y, z };
        x = hit.x;
        z = hit.z;
        normal = hit.normal;
        wallNormal = hit.wall;
      }
      continue;
    }
    const dx = x - p.x,
      dz = z - p.z,
      d = Math.round(Math.hypot(dx, dz));

    if ("pot" in p) {
      if (d >= 5120 || Math.abs(y - p.y) >= Q) continue;
      if (d < Q) {
        touched = true;
        const unit = normalize(dx, 0, dz);
        x = p.x + unit.x;
        z = p.z + unit.z;
      }
      if (p.suppressPrompt) continue;
      const relative = Math.abs(signed(angle(p.x - x, p.z - z) - yaw));
      if (relative < offset) {
        pot = p;
        offset = relative;
      }
      continue;
    }
    if (d > p.radius || Math.abs(y - p.y) >= 8192) continue;
    touched = true;
    const push = div(p.radius, Math.max(R, d));
    x = p.x + mul(dx, push);
    z = p.z + mul(dz, push);
  }
  const probe = contact ?? { x, y, z };
  // The prompt slows the next step only if a wall changed this
  // probe. A pot's own radial push happens before the wall pass.
  function slows(end: Point) {
    const prop = chestPrompt ?? (!contact ? pot : undefined);
    if (!prop || (probe.x === end.x && probe.y === end.y && probe.z === end.z)) return Q;
    if (input !== undefined && Math.cos((angle(prop.x - end.x, prop.z - end.z) - input) / Q) < 0) return Q;
    return chestPrompt ? 3276 : 3153;
  }

  let surface: Surface | undefined;
  let drop = false,
    ground = startHeight - 40960,
    wall = false;
  // Large roaming monsters widen the search and push sphere. The
  // sphere centre and the step height still use the ordinary foot offset.
  const extent = body ? body.radius >> 1 : R;
  // Only one grotto tile participates, followed by its stairs. In a
  // multi-piece room all meshes query the initial box, but each push changes the next sphere.
  const tile = tiles?.get(Math.trunc((x + 16384) / 32768) + 16 * Math.trunc((z + 16384) / 32768));
  if (tiles && !tile) return;
  for (const block of tile ? [tile, ...blocks] : blocks) {
    const { sin, cos, unit } = block;
    const local = {
      x: (x - block.x) * cos - (z - block.z) * sin,
      y: y - block.y,
      z: (z - block.z) * cos + (x - block.x) * sin,
    };
    const walls: Triangle[] = [];
    const floors: Triangle[] = [];
    const box = tiles ? local : { x: probe.x - block.x, y: probe.y - block.y, z: probe.z - block.z };
    for (const t of block.query(box.x, box.z, extent)) {
      const { a, b, c, n } = t;
      if (
        Math.min(a.x, b.x, c.x) > box.x + extent ||
        Math.max(a.x, b.x, c.x) + unit <= box.x - extent ||
        Math.min(a.z, b.z, c.z) > box.z + extent ||
        Math.max(a.z, b.z, c.z) + unit <= box.z - extent ||
        Math.min(a.y, b.y, c.y) > box.y + (body?.height ?? 6144) ||
        Math.max(a.y, b.y, c.y) + unit <= box.y - 40960
      )
        continue;
      (n.y > R ? floors : walls).push(t);
    }
    // The highest face wins before the step-height check, even under a low ceiling.
    const floor = floorContact(floors, local);
    const highest = (floor?.height ?? -Infinity) + block.y;
    if (highest > ground) {
      // The first collision after placement can reach a floor 1.5 units
      // below the feet or lift the party through a high step (02192b48).
      if (startHeight - highest >= (snapToGround ? 6144 : R)) {
        const supported = ledges?.some(({ x, z }) => {
          const h = floorHeight(floors, local, x, z);
          if (h === undefined) return false;
          const d = startHeight - h - block.y;
          return d > 0 && d < R;
        });
        if (!supported) drop = true;
      } else if (snapToGround || highest - startHeight < Q) {
        ground = highest;
        if (!tile || block === tile) surface = floor?.surface;
        drop = false;
        y = Math.abs(startHeight - ground) > 40 ? ground : startHeight;
      }
    }
    if (!collideWalls || !walls.length) continue;
    const hit = slide(walls, local, previous, reach);
    if (!hit) continue;
    wall = true;
    x = block.x + cos * hit.x + sin * hit.z;
    z = block.z + cos * hit.z - sin * hit.x;
    // The game turns along the reported mesh normal, even on a rotated tile.
    normal = angle(hit.normal.x, hit.normal.z);
    wallNormal = hit.normal;
  }
  // A second overlap after sliding cancels travel for this update.
  if (
    previous &&
    normal !== undefined &&
    actors.some((p) => {
      if ("boss" in p) return false;
      if ("chest" in p) return wall && chestContact(p, x, y, z);
      const d = Math.round(Math.hypot(x - p.x, z - p.z));
      return "pot" in p ? Math.abs(y - p.y) < Q && d < Q : Math.abs(y - p.y) < 8192 && d <= p.radius;
    })
  )
    return { x: previous.x, y: previous.y, z: previous.z, normal: undefined, drag: slows(previous) };

  return {
    x: Math.round(x),
    y,
    z: Math.round(z),
    drop,
    surface,
    wallNormal,
    normal: touched ? undefined : normal,
    drag: slows({ x, y, z }),
  };
}

const half = 12868,
  turn = 2 * half,
  limit = STEP / 2;

// A reversal starts at the last zoom, including the integer rounding of
// each intermediate step. Once settled the remaining ticks cost nothing.
export function closeupWeight(ticks: number, approach: boolean, weight: number) {
  for (let i = 0; i < ticks; i++) {
    const change = Math.trunc(((approach ? Q : 0) - weight) / 10);
    if (!change) break;
    weight += change;
  }
  return weight;
}

export const signed = (a: number) => (a > half ? a - turn : a < -half ? a + turn : a);
const wrap = (a: number) => (a < 0 ? a + turn : a > turn ? a - turn : a);

export function buttonYaw(buttons: number) {
  const x = Number(!!(buttons & 16)) - Number(!!(buttons & 32));
  const z = Number(!!(buttons & 128)) - Number(!!(buttons & 64));
  return Math.round((Math.atan2(x, z) * half) / Math.PI);
}

export const stickYaw = (angle: number) => Math.round((angle * turn) / 128);

// One 30 Hz movement update. Travel uses the previous target and speed.
// Buttons sampled on this update set the next target.
export function step(
  s: Pose,
  buttons: number,
  geom: Terrain,
  actors: Blocker[],
  camera = 0,
  stick?: number,
  onStride?: (point: Pose) => void,
): Pose {
  if (s.stopped) return s;
  // B lets the current stride land, holds the Hero still while down,
  // then consumes one movement update releasing the stance.
  if (s.paused) return buttons & 2 ? s : { ...s, paused: false };
  // A prompt boss pushes the leader out before the stride. At full
  // speed the resulting feet can be a step inside its contact sphere.
  for (const p of actors) {
    if (!("boss" in p)) continue;
    const dx = s.x - p.x,
      dy = s.y - p.y,
      dz = s.z - p.z;
    if (Math.hypot(dx, dy, dz) >= p.boss) continue;
    const n = normalize(dx, dy, dz);
    s = { ...s, x: p.x + mul(n.x, p.boss), y: p.y + mul(n.y, p.boss), z: p.z + mul(n.z, p.boss) };
  }
  const moving = !s.fall && !(buttons & 2) && !!(buttons & 240);
  const target = moving
    ? wrap(camera + (stick === undefined ? buttonYaw(buttons) : stickYaw(stick)))
    : s.target;
  const current = approach(s, geom.prompts, moving ? target : undefined);
  const stride = advance({ ...s, speed: current }, limit, SPEED_CHANGE, 1608);
  stride.moving = moving;
  stride.target = target;
  // The field updates its path node before terrain and wall pushes.
  onStride?.(stride);
  const landed = land(s, stride, geom, actors, true);
  if (!(buttons & 2) || landed.stopped || landed.fall) return landed;
  return { ...landed, speed: 0, paused: true };
}

// Motion uses the previous target. The next one comes from either the
// controller or the companion's trail before field collision is resolved.
export function advance(
  s: Pose,
  limit: number,
  acceleration: number,
  turnRate: number,
  ticks = 2,
  direction: "target" | "facing" = "target",
): Pose {
  const turnBy = signed(s.target - s.yaw);
  // Zero and a full turn are the same heading. Keep the recorded
  // representation while aligned, including on an idle update.
  const yaw =
    turnBy === 0
      ? s.yaw
      : Math.abs(turnBy) < turnRate
        ? s.target
        : wrap(s.yaw + Math.sign(turnBy) * turnRate);
  const speed =
    ticks * Math.min(Math.max(0, s.speed), mul(limit, Q - div(Math.abs(signed(s.target - yaw)), half)));
  const heading = direction === "facing" ? yaw : s.target;
  const a = (Math.floor((heading * Q) / turn) * 2 * Math.PI) / Q;
  const travelX = mul(Math.round(Math.sin(a) * Q), speed),
    travelZ = mul(Math.round(Math.cos(a) * Q), speed);
  let height = s.y - (s.fall ?? 0);
  if (height < -204800) height = 204800;
  const next = s.moving
    ? s.speed < limit
      ? s.speed + acceleration
      : Math.max(s.speed - acceleration, limit)
    : s.speed > 0
      ? s.speed - acceleration
      : 0;
  return { ...s, x: s.x + travelX, y: height, z: s.z + travelZ, yaw, speed: next };
}

export function land(s: Pose, stride: Pose, geom: Terrain, actors: Blocker[], leader: boolean): Pose {
  const { yaw, moving, y: height } = stride;
  let target = stride.target;
  const travelX = stride.x - s.x,
    travelZ = stride.z - s.z;
  const moved = Math.round(Math.hypot(travelX, travelZ, height - s.y));
  // Only the leader resolves long strides in two rounded half steps.
  const split = leader && moved > 819;
  const delta = { x: travelX, y: height - s.y, z: travelZ };
  if (split) for (const k of ["x", "y", "z"] as const) delta[k] = Math.round(delta[k] / 2);
  const mid = { x: s.x + delta.x, y: s.y + delta.y, z: s.z + delta.z };
  let out = resolve(
    geom,
    mid,
    actors,
    split ? { ...s, ...mid } : s,
    yaw,
    moving ? target : undefined,
    height,
    leader,
  );
  const first = out?.surface;
  if (split && out) {
    const end = { x: out.x + delta.x, y: out.y + delta.y, z: out.z + delta.z };
    out = resolve(
      geom,
      end,
      actors,
      { ...s, x: out.x, y: out.y, z: out.z },
      yaw,
      moving ? target : undefined,
      height,
    );
  }
  if (!out || (out.drop && !geom.ledges) || geom.exits.some((e) => inside(e, out.x, out.y, out.z)))
    return { ...s, stopped: true };
  const dx = out.x - s.x,
    dy = out.y - s.y,
    dz = out.z - s.z;
  const d = Math.round(Math.hypot(dx, dy, dz));
  if (out.normal !== undefined && d >= 40) {
    const relative = signed(target - out.normal);
    if (Math.abs(relative) > 6434 && Math.abs(relative) <= 10294) {
      const tangent = Math.trunc(out.normal + Math.sign(relative) * 6772.632);
      if (Math.abs(signed(tangent - angle(dx, dz))) <= 643) target = wrap(tangent);
    }
  }
  let x = out.x,
    y = out.y,
    z = out.z;
  if (Math.max(Math.abs(dx), Math.abs(dy), Math.abs(dz)) <= 4) {
    x = s.x;
    y = s.y;
    z = s.z;
  } else if (moved > 0 && d > moved) {
    const unit = normalize(dx, dy, dz);
    x = s.x + mul(unit.x, moved);
    y = s.y + mul(unit.y, moved);
    z = s.z + mul(unit.z, moved);
  }
  const surface = out.surface ?? first ?? s.surface;
  if (out.drop)
    return {
      x,
      y,
      z,
      yaw,
      target,
      moving: false,
      surface,
      speed: leader ? 0 : stride.speed,
      fall: Math.min(Q, (s.fall ?? 0) + 81),
    };
  return { x, y, z, yaw, target, moving, surface, speed: mul(out.drag, stride.speed) };
}
