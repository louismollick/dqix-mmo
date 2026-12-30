import { cellPosition } from "./battle-placement.ts";
import { add, angle, div, mul, normalize, type Point, scale, sub } from "./contact.ts";

type Path = { path?: number[]; extension?: number };

export type WalkingFrame = { point: Point; yaw: number; rate: number; running: boolean };

// The path follows cubic segments. The first and last segment have their
// own basis. The optional extension bends the approach toward the target.
export function battlePaths(basis: DataView) {
  function spline(points: Point[], progress: number) {
    const i = progress >> 12,
      t = progress & 4095;
    const at = i === 0 ? 0x100 : i === points.length - 2 ? 0x80 : 0;
    const square = mul(t, t),
      cube = mul(square, t);
    const coordinate = (axis: "x" | "z") => {
      const coefficient = (row: number) => {
        let sum = 0;
        for (let j = 0; j < 4; j++)
          sum += basis.getInt32(at + 16 * row + 4 * j, true) * (points[i + j - 1]?.[axis] ?? 0);
        return Math.floor(sum / 4096);
      };
      return Math.trunc(
        (mul(cube, coefficient(0)) + mul(square, coefficient(1)) + mul(t, coefficient(2)) + coefficient(3)) /
          2,
      );
    };
    return { x: coordinate("x"), y: 0xcc, z: coordinate("z") };
  }
  return (cell: Path, step: number, start: number, origin?: Point, turn = 0xc90) => {
    const { path, extension } = cell;
    if (!path || path.length < 2) return;
    const points = path.map(cellPosition),
      last = points.at(-1);
    if (origin) points[0] = origin;
    let point = points[0];
    if (!point || !last) return;
    const target = extension === undefined ? undefined : cellPosition(extension);
    if (target) points.push(target);
    while (points.length < 4) points.push(points.at(-1) ?? last);
    const frame = mul(Math.trunc((step * 4096) / 17), 0xcc);
    let progress = 0,
      speed = 0,
      yaw = start,
      goal = start;
    const frames: WalkingFrame[] = [];
    while (progress < (path.length - 1) * 4096) {
      const index = progress >> 12;
      const a = points[index],
        b = points[index + 1];
      if (!a || !b) break;
      const length = Math.round(Math.hypot(a.x - b.x, a.z - b.z));
      if (!length) break;
      if (speed < 4096) speed += 0xcc;
      const stride = mul(mul(div(0x3000, length), frame), speed);
      const remaining = mul((path.length - 1) * 4096 - progress, 0x333);
      const movement = Math.min(stride, remaining);
      const running = stride <= remaining;
      if (movement <= 0) break;
      progress += movement;
      const next = remaining > 4 ? spline(points, progress) : last;
      const diff = ((goal - yaw + 0x96cc) % 0x6488) - 0x3244;
      yaw = (yaw + Math.min(turn, Math.max(-turn, diff)) + 0x6488) % 0x6488;
      if (running) goal = (angle(next.x - point.x, next.z - point.z) + 0x6488) % 0x6488;
      else if (target && frames.at(-1)?.running)
        goal = (angle(target.x - point.x, target.z - point.z) + 0x6488) % 0x6488;
      point = next;
      frames.push({ point, yaw, rate: Math.max(0xc00, Math.min(0x1400, movement * 12)), running });
      if (remaining <= 4) break;
    }
    return frames;
  };
}

// The pause between clips can outlast the current action.
export type SidestepPause = { count: number; delay: number };

// A bystander circles its own target, following that fighter's current
// position even while it moves. The next attack starts where this ends.
export function sidestep(
  actor: { id: number; cell: number },
  target: number,
  clip: { frames: number; speed: number },
  delays: DataView,
  step: number,
  aim: (update: number) => Point,
  updates: number,
  pause?: SidestepPause,
) {
  const origin = cellPosition(actor.cell);
  const frames = Math.trunc((clip.frames + 1) / clip.speed);
  const speed = Math.trunc(0xc00 / (frames * 17)) * step;
  const span =
    Math.ceil((clip.frames * 4096) / mul(Math.trunc(clip.speed * 4096), Math.trunc((step * 4096) / 17))) + 1;
  let point = origin;
  let facing = aim(0),
    from = origin,
    stopped = 0;
  let update = pause?.delay ?? 0,
    count = pause?.count ?? 0;
  while (update < updates) {
    facing = aim(update);
    from = point;
    const seed = actor.id + target + count,
      along = seed % 2;
    const before = sub(point, origin),
      to = sub(aim(update), origin);
    const reverse = along ? before.x * to.x + before.z * to.z > 0 : before.z * to.x > before.x * to.z;
    const start = update;
    const end = update + span * (1 + along);
    while (update < end && update < updates) {
      const d = sub(aim(++update), point);
      const n = normalize(d.x, d.y, d.z);
      point = add(point, scale(along ? n : { x: -n.z, y: 0, z: n.x }, reverse ? -speed : speed));
    }
    if (update < end) return { point, moving: true, facing, from, age: (update - start - 1) % span };
    stopped = update;
    count++;
    update += Math.ceil(delays.getInt32((seed % 3) * 4, true) / step);
  }
  return {
    point,
    moving: false,
    facing,
    from,
    age: updates - stopped,
    pause: { count, delay: update - updates },
  };
}
