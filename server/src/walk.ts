import { type Piece, STEP } from "@dqix/rom/walk";
import { firstEndingAfter } from "@dqix/wire/art";
import { MODEL_CONFIG, NPC_PIECE } from "@dqix/wire/commands";
import { MODEL } from "@dqix/wire/model";
import type { Walk } from "@dqix/wire/stream";
import type { Console } from "./console.ts";
import { heroSlot } from "./vitals.ts";

const zone = 0x020fb3f0,
  state = 0x020f33d8;
const valid = (p: number, n: number) => p >= 0x2000000 && p + n <= 0x2400000;

// Only send a source if the live collision block belongs to this map.
// In particular an assembled floor may combine resources from unrelated files.
export function walking(c: Console, map: string, accepted: number, drawing: Uint32Array): Walk | undefined {
  const {
    view,
    memory,
    models: { program },
  } = c;
  const w = (p: number) => view.getInt32(p, true),
    h = (p: number) => view.getInt16(p, true);
  const id = heroSlot(view);
  if (id >= 4) return;
  const hero = w(state + 8 + 4 * id);
  if (!valid(hero, 192) || h(hero + 180) !== 393 || h(hero + 182) !== 40) return;
  const file = program.rom.paths.get(`data/map/${map}.amdj`);
  const list = w(zone + 0x824),
    count = w(zone + 0x82c);
  if (file === undefined || count <= 0 || count > 512 || !valid(list, count * 4)) return;
  const pieces: Piece[] = [];
  for (let i = 0; i < count; i++) {
    const e = w(list + i * 4);
    if (!valid(e, 40)) return;
    const obj = w(e + 36);
    if (!obj) continue;
    if (!valid(obj, 8)) return;
    const mesh = w(obj + 4);
    if (!mesh) continue;
    if (!valid(mesh, 4)) return;
    const header = w(mesh);
    const o = c.origins.ranges[firstEndingAfter(c.origins.ranges, header)];
    if (!o || o.start > header) return;
    const part = program.art.mapPart(file, o.archive, o.offset + header - o.start);
    if (!part) return;
    pieces.push([part.member, part.part, w(e + 8), w(e + 12), w(e + 16), h(e + 6), h(e + 2)]);
  }
  if (!pieces.length) return;
  const x = w(hero + 68),
    y = w(hero + 72),
    z = w(hero + 76);
  const blockers: Walk["blockers"] = [];
  // A placement can remain active when its sprite has disappeared.
  // Only describe a body already submitted in this viewer's drawing.
  const drawn = (x: number, z: number) => {
    let match = false;
    for (let j = 0; j < drawing.length; ) {
      const cmd = drawing[j] ?? 0;
      if (cmd === MODEL_CONFIG)
        match =
          Math.abs(((drawing[j + 48] ?? 0) | 0) - x) < 512 &&
          Math.abs(((drawing[j + 50] ?? 0) | 0) - z) < 512;
      if (match && (cmd === NPC_PIECE || (cmd & 255) === MODEL)) return true;
      j += 1 + (cmd >>> 8);
    }
    return false;
  };
  // Only the local NPC list. Never inspect another seat or the online roster.
  for (let i = 0; i < 32; i++) {
    const p = w(0x021075f4 + 12 + i * 4);
    if (!valid(p, 32) || w(p) & 0x48000) continue;
    const info = w(p + 8),
      placement = w(p + 12);
    if (!valid(info, 3) || memory[info + 2] === 1 || !valid(placement, 96)) continue;
    const model = w(p + 24),
      image = w(p + 20);
    const pos = image ? image + 4 : (model || w(p + 28)) + 68;
    if (!valid(pos, 12) || (model && !valid(model, 104))) continue;
    const circle = w(placement + 92);
    if (circle && !valid(circle, 16)) continue;
    const a = w(pos) + (circle ? w(circle) : 0),
      b = w(pos + 4) + (circle ? w(circle + 4) : 0),
      d = w(pos + 8) + (circle ? w(circle + 8) : 0);
    const radius = (circle ? w(circle + 12) : model ? w(model + 100) >> 1 : 2048) + (w(hero + 100) >> 1);
    if (Math.hypot(x - a, z - d) <= radius + 10 * STEP && Math.abs(y - b) < 8192 && drawn(w(pos), w(pos + 8)))
      blockers.push([a, b, d, radius]);
  }
  return {
    pieces,
    blockers,
    pose: [
      x,
      y,
      z,
      w(hero + 84),
      h(hero + 174),
      h(hero + 178),
      Number(memory[hero + 190] === 1),
      Number(c.fieldStep),
      accepted,
    ],
  };
}
