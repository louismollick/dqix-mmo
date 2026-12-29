import { OPENING, type Piece, STEP } from "@dqix/rom/walk";
import { firstEndingAfter } from "@dqix/wire/art";
import type { Console } from "./console.ts";

// Start returning the lead four strides outside a possible encounter or mooring.
const approach = 4 * STEP;
const zone = 0x020fb3f0,
  state = 0x020f33d8;
const valid = (p: number, n: number) => p >= 0x2000000 && p + n <= 0x2400000;

// Collision geometry is part of the zone. Reading it needs neither a
// submitted model nor a frame from the viewer.
export function contactPieces(c: Console, map: string) {
  const {
    view,
    memory,
    models: { program },
  } = c;
  const w = (p: number) => view.getInt32(p, true),
    h = (p: number) => view.getInt16(p, true);
  const file = program.rom.paths.get(`data/map/${map}.amdj`);
  const assembled = !!memory[zone + 0x23b8];
  const list = w(zone + (assembled ? 0x420 : 0x824)),
    count = w(zone + 0x82c);
  if (
    count <= 0 ||
    count > 512 ||
    !valid(list, assembled ? 256 * 72 : count * 4) ||
    (assembled && count !== 257)
  )
    return;
  const pieces: Piece[] = [];
  // The game counts pushes before swinging a door open. Keep the
  // approach slowdown, but let the preview pass the moving leaf. Only
  // match the prompted entry, never a lock or a zone transition.
  const resources = w(state);
  const pushing = !assembled && memory[resources + 0x36b4] === 4 && h(resources + 0x42ec) > 0;
  function opening(entry: number) {
    const group = w(zone + 0x41c);
    if (!valid(group, 72)) return false;
    const start = w(group + 68);
    if (entry < start || entry >= start + w(group + 20) * 112) return false;
    const n = memory[resources + 0x36b8] ?? 0;
    for (let j = 0; j < n && j < 2; j++) {
      const door = w(resources + 0x36bc + 4 * j);
      if (!valid(door, 48) || h(door + 46) & 0xd0) continue;
      if (memory[door + 44] === w(group) && memory[door + 45] === h(entry)) return true;
    }
    return false;
  }
  for (let i = 0; i < count; i++) {
    // Assembled floors use a 16 by 16 grid of tile models and a
    // separate stair model. The same tile can occur at many rotations.
    let e: number;
    const tile = list + i * 72;
    const stairs = zone + 0x23ec + 0x1c8;
    if (assembled) {
      let model = w(i === 256 ? zone + 0x41c : tile);
      if (!model) continue;
      if (i === 256)
        for (let k = 0; k < 4; k++) {
          if (!valid(model, 88)) return;
          model = w(model + 84);
        }
      if (!valid(model, 72) || !valid(w(model + 68), 48)) return;
      e = w(w(model + 68) + 44);
      if (!e) continue;
    } else e = w(list + i * 4);
    if (!valid(e, 44)) return;
    let flags = h(e + 2) & 0xffff;
    let depth = 0;
    for (let p = w(e + 40); p; p = w(p + 40)) {
      if (!valid(p, 44) || ++depth > 32) return;
      flags |= h(p + 2) & 4;
    }
    const obj = w(e + 36);
    if (!obj) continue;
    if (!valid(obj, 8)) return;
    const mesh = w(obj + 4);
    if (!mesh) continue;
    if (pushing && opening(w(e + 40) || e)) flags |= OPENING;
    if (!valid(mesh, 4)) return;
    const header = w(mesh);
    const o = c.origins.ranges[firstEndingAfter(c.origins.ranges, header)];
    if (!o || o.start > header) return;
    const part = program.art.mapPart(o.archive, o.offset + header - o.start);
    if (!part) return;
    if (assembled) {
      const base = i === 256 ? stairs + 56 : tile + 60;
      pieces.push([
        part.member,
        part.part,
        w(base),
        0,
        w(base + 8),
        w(i === 256 ? stairs + 68 : tile + 56),
        flags,
        part.file,
        i,
      ]);
    } else {
      const piece: Piece = [part.member, part.part, w(e + 8), w(e + 12), w(e + 16), h(e + 6), flags];
      if (part.file !== file) piece.push(part.file);
      pieces.push(piece);
    }
  }
  return pieces;
}

export function nearTransition(c: Console, x: number, y: number, z: number) {
  const w = (p: number) => c.view.getInt32(p, true),
    h = (p: number) => c.view.getInt16(p, true);
  // Ladders take control automatically. Leave room for the full lead
  // even when a held direction carries the Hero straight into a climb.
  function near(type: 9 | 10) {
    if (type === 10 && h(zone + 0x2786) !== h(zone)) return false;
    const margin = type === 9 ? 7 * STEP : approach;
    let p = w(zone + 0x6c + 0x3c + 4 * type);
    for (let i = 0; i < 256 && valid(p, 116); i++, p = w(p + 112)) {
      if (w(p + 40) & 8 || (type === 10 && h(p + 44) !== h(zone + 0x2784))) continue;
      if (Math.abs(y - w(p + 12)) > w(p + 24)) continue;
      const radius = Math.sqrt(w(p + 36) * 4096);
      if (Math.hypot(x - w(p + 8), z - w(p + 16)) <= radius + margin) return true;
    }
    return false;
  }
  return near(9) || near(10);
}
