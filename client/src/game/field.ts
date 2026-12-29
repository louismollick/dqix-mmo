import type { Point } from "@dqix/rom/walk";
import { MODEL_CONFIG, NPC_PIECE } from "@dqix/wire/commands";
import { MODEL } from "@dqix/wire/model";
import type { Update, Walk } from "@dqix/wire/stream";

export const delta = (a: Point, b: Point) => ({ x: a.x - b.x, y: a.y - b.y, z: a.z - b.z });
export const position = (d: Uint32Array | number[], i: number) => ({
  x: (d[i] ?? 0) | 0,
  y: (d[i + 1] ?? 0) | 0,
  z: (d[i + 2] ?? 0) | 0,
});
function translate(d: Uint32Array, i: number, p: Point) {
  d[i] = (d[i] ?? 0) + Math.round(p.x);
  d[i + 1] = (d[i + 1] ?? 0) + Math.round(p.y);
  d[i + 2] = (d[i + 2] ?? 0) + Math.round(p.z);
}
function distance(a: Point, b: Point) {
  return Math.hypot(a.x - b.x, a.y - b.y, a.z - b.z);
}

// A model can have several roots (body, equipment, shadow). Move them
// together and leave all local bone transforms and material words intact.
function move(d: Uint32Array, at: number, end: number, travel: Point, yaw?: number) {
  const feet = position(d, at + 48);
  for (let i = at; i < end; ) {
    const header = d[i] ?? 0;
    if (header === MODEL_CONFIG) {
      const root = position(d, i + 48);
      if (distance(root, feet) > 1024) break;
      translate(d, i + 48, travel);
      if (yaw !== undefined && root.x === feet.x && root.z === feet.z && d[i + 43] === 4096) {
        const cos = Math.round(4096 * Math.cos(yaw / 4096)),
          sin = Math.round(4096 * Math.sin(yaw / 4096));
        d.set([cos, 0, -sin, 0, 4096, 0, sin, 0, cos], i + 39);
      }
    }
    i += 1 + (header >>> 8);
  }
}

function pan(d: Uint32Array, hero: number, offset: Point) {
  const view = d.slice(hero + 17, hero + 29);
  for (let i = 0; i < d.length; ) {
    const header = d[i] ?? 0;
    if (
      header === MODEL_CONFIG &&
      d[i + 26] === view[9] &&
      d[i + 27] === view[10] &&
      d[i + 28] === view[11]
    ) {
      for (let j = 0; j < 3; j++) {
        const x = (view[j] ?? 0) | 0,
          y = (view[3 + j] ?? 0) | 0,
          z = (view[6 + j] ?? 0) | 0;
        d[i + 26 + j] =
          (d[i + 26 + j] ?? 0) - Math.round((offset.x * x + offset.y * y + offset.z * z) / 4096);
      }
    }
    i += 1 + (header >>> 8);
  }
}

// The game's sprite used an earlier camera and whole screen pixels.
// Project the displayed head again, retaining subpixel movement.
export function head(d: Uint32Array | number[], hero: number, body: number, height: number) {
  const { x, y, z } = position(d, body + 48);
  const view = (column: number) => {
    const at = hero + 17 + column;
    return (
      (((d[at] ?? 0) | 0) * x + ((d[at + 3] ?? 0) | 0) * (y + height) + ((d[at + 6] ?? 0) | 0) * z) / 4096 +
      ((d[at + 9] ?? 0) | 0)
    );
  };
  const depth = -view(2);
  if (depth <= 0) return;
  return {
    x: 128 + (128 * view(0) * ((d[hero + 1] ?? 0) | 0)) / depth / 4096,
    y: 96 - (96 * view(1) * ((d[hero + 6] ?? 0) | 0)) / depth / 4096,
  };
}

function anchor(d: Uint32Array, hero: number, { body, height, sprite }: NonNullable<Walk["prompt"]>) {
  const point = head(d, hero, body, height);
  if (!point) return;
  d[sprite + 1] = Math.round((point.x - 12) * 4096);
  d[sprite + 2] = Math.round(point.y * 4096);
}

export function visitorHeads(d: Uint32Array, visitors: Record<number, string>) {
  return actors(d).flatMap(({ key, at }) => {
    const id = key && visitors[key];
    // Use this body's displayed camera and the party interaction icon height.
    const point = id && head(d, at, at, 0x1800);
    return id && point ? [{ id, ...point }] : [];
  });
}

// A different instance, cut or teleport must never interpolate. Use the
// submitted body handle, or the nearest sprite for billboard NPCs.
function actors(raw: Uint32Array) {
  const list = [];
  let at = -1;
  for (let i = 0; i < raw.length; ) {
    const cmd = raw[i] ?? 0;
    if (cmd === MODEL_CONFIG) at = i;
    if (at >= 0 && ((cmd & 255) === MODEL || cmd === NPC_PIECE)) {
      list.push({
        at,
        key: cmd === NPC_PIECE ? -(raw[i + 1] ?? 0) : raw[i + 1],
        point: position(raw, at + 48),
      });
      at = -1;
    }
    i += 1 + (cmd >>> 8);
  }
  return list;
}

export function fieldPicture(
  update: Update,
  previous: Update | undefined,
  hero: number,
  camera: Point,
  shown: Point,
  yaw: number,
  trail: Point[],
  weight = 0.5,
) {
  const offset = delta(shown, camera);
  const drawing = update.drawing.slice();
  const feet = position(drawing, hero + 48);
  const companions = update.walk?.companions ?? [];
  if (previous && previous.drawing !== update.drawing) {
    const old = actors(previous.drawing);
    for (const a of actors(update.drawing)) {
      if (a.at >= hero && a.at < (update.scene.hero?.[1] ?? 0)) continue;
      if (trail.length && companions.includes(a.at)) continue;
      const before = old.find((b) => b.key === a.key && distance(a.point, b.point) < 1400);
      if (!before || distance(a.point, before.point) === 0) continue;
      const v = delta(before.point, a.point);
      translate(drawing, a.at + 48, { x: v.x * weight, y: v.y * weight, z: v.z * weight });
    }
  }
  // Walk the same distance along the party line, including turns in the
  // predicted trail. The server alone can reveal another companion.
  // A correction can leave the displayed Hero short of the end of
  // the projected path. The party must not walk past it and back.
  const path = [feet, ...trail];
  if (companions.length) {
    let end = path.length;
    let nearest = Infinity;
    for (let i = path.length - 1; i >= 0; i--) {
      const d = distance(path[i] ?? feet, shown);
      if (d < nearest) {
        nearest = d;
        end = i + 1;
      }
    }
    path.length = end;
  }
  path.push(shown);
  let lead = 0;
  for (let i = 1; i < path.length; i++) lead += distance(path[i] ?? feet, path[i - 1] ?? feet);
  for (const at of companions) {
    const start = position(update.drawing, at + 48);
    let left = lead,
      point = start;
    for (const next of path) {
      const d = distance(point, next);
      if (d > left) {
        const v = delta(next, point);
        point = {
          x: point.x + (v.x * left) / d,
          y: point.y + (v.y * left) / d,
          z: point.z + (v.z * left) / d,
        };
        break;
      }
      left -= d;
      point = next;
    }
    // Party order and drawing order can differ. At a tight turn even
    // the next body can be within the equipment radius.
    let stop = hero > at ? hero : drawing.length;
    for (const other of companions) if (other > at && other < stop) stop = other;
    move(drawing, at, stop, delta(point, start));
    path.unshift(start);
  }
  move(drawing, hero, update.scene.hero?.[1] ?? hero, delta(shown, feet), yaw);
  pan(drawing, hero, offset);
  if (update.walk?.prompt) anchor(drawing, hero, update.walk.prompt);
  const ghostOffsets = update.ghosts.map((g, i) => {
    const id = update.scene.ghosts?.[i],
      before = previous?.ghosts[i];
    if (before && id && previous?.scene.ghosts?.[i] === id) {
      const v = delta(position(before.drawing, 48), position(g.drawing, 48));
      if (Math.hypot(v.x, v.y, v.z) < 1400)
        return delta({ x: v.x * weight, y: v.y * weight, z: v.z * weight }, offset);
    }
    return { x: -offset.x, y: -offset.y, z: -offset.z };
  });
  const pixels = (v: number) => Math.trunc((v * (update.walk?.scale ?? 0)) / 16777216);
  // The minimap marker follows the previous movement sample. On the
  // tick between drawings the feet are one sample ahead of the camera.
  const mark = update.walk?.pose[7] ? feet : camera;
  const map = { x: pixels(shown.x) - pixels(mark.x), y: pixels(shown.z) - pixels(mark.z) };
  return { drawing, models: update.models, ghostOffsets, map };
}
