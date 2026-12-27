import { type Piece, STEP } from "@dqix/rom/walk";
import { firstEndingAfter } from "@dqix/wire/art";
import { MODEL_CONFIG, NPC_PIECE } from "@dqix/wire/commands";
import { MODEL } from "@dqix/wire/model";
import type { Shown, Walk } from "@dqix/wire/stream";
import type { Console } from "./console.ts";
import { heroSlot } from "./vitals.ts";

const zone = 0x020fb3f0,
  state = 0x020f33d8;
const valid = (p: number, n: number) => p >= 0x2000000 && p + n <= 0x2400000;

// A missing walk is an explicit lock. This runs only after commit, on
// the picture for the player who owns this console.
export function addWalking(c: Console, shown: Shown, accepted: number) {
  const { scene, frame, drawing, drawingNumber } = shown;
  if (!frame || !scene.hero || scene.skip || shown.movie || scene.overlays[0] === 2) return;
  shown.walk = walking(c, scene.map, accepted, drawing);
  if (shown.walk) shown.drawing = c.models.scenery(drawing, drawingNumber, scene.map);
}

// Only send a source if the live collision block belongs to this map.
// In particular an assembled floor may combine resources from unrelated files.
export function walking(c: Console, map: string, accepted: number, drawing: Uint32Array): Walk | undefined {
  // Only routes replayed against the server. A single unrotated block
  // also occurs in interiors with special collision, so shape alone is unsafe.
  if (!["C01", "F02", "F06", "F26"].includes(map)) return;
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
  if (!pieces.length || pieces.some((p) => p[5] !== 0) || (map.startsWith("F") && pieces.length !== 1))
    return;
  const x = w(hero + 68),
    y = w(hero + 72),
    z = w(hero + 76);
  const display = w(w(state) + 0x36d0);
  if (!valid(display, 60)) return;
  const scale = w(display + 0x38);
  // Match body handles already in the viewer's picture. Pass drawing
  // offsets in party order, never positions of undrawn companions.
  const companions: number[] = [];
  for (let i = 1; i < (memory[0x020f8af9] ?? 0) && i < 4; i++) {
    const slot = memory[0x020f8af5 + i] ?? 4;
    if (slot >= 4) continue;
    const p = w(state + 8 + 4 * slot);
    if (!valid(p, 12) || !(w(p) & 0x1000) || !valid(w(p + 8), 8)) continue;
    const model = w(w(p + 8) + 4);
    let at = -1;
    for (let j = 0; j < drawing.length; ) {
      const cmd = drawing[j] ?? 0;
      if (cmd === MODEL_CONFIG) at = j;
      if ((cmd & 255) === MODEL && drawing[j + 1] === model && at >= 0) {
        companions.push(at);
        break;
      }
      j += 1 + (cmd >>> 8);
    }
  }
  const blockers: Walk["blockers"] = [];
  // A placement can remain active when its sprite has disappeared.
  // Only describe a body already submitted in this viewer's drawing.
  const drawn = (x: number, z: number, sprite: boolean, model: number) => {
    // Sprites and models can stand on top of each other. A model's
    // shadow or a nearby Hero cannot make a missing sprite visible.
    if (!sprite && (!model || !valid(w(model + 8), 8))) return false;
    const handle = sprite ? 0 : w(w(model + 8) + 4);
    let match = false;
    for (let j = 0; j < drawing.length; ) {
      const cmd = drawing[j] ?? 0;
      if (cmd === MODEL_CONFIG)
        match =
          Math.abs(((drawing[j + 48] ?? 0) | 0) - x) < 512 &&
          Math.abs(((drawing[j + 50] ?? 0) | 0) - z) < 512;
      if (match && (sprite ? cmd === NPC_PIECE : (cmd & 255) === MODEL && drawing[j + 1] === handle))
        return true;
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
    if (
      Math.hypot(x - a, z - d) <= radius + 10 * STEP &&
      Math.abs(y - b) < 8192 &&
      drawn(w(pos), w(pos + 8), !!image, model)
    )
      blockers.push([a, b, d, radius]);
  }
  return {
    pieces,
    companions,
    scale,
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
