import { OPENING, type Piece, STEP } from "@dqix/rom/walk";
import { firstEndingAfter } from "@dqix/wire/art";
import { MODEL_CONFIG, NPC_PIECE, SPRITE } from "@dqix/wire/commands";
import { MODEL } from "@dqix/wire/model";
import type { Shown, Walk } from "@dqix/wire/stream";
import type { Console } from "./console.ts";
import { localHero } from "./ghost.ts";
import { heroSlot, readVitals } from "./vitals.ts";

// Start returning the lead four strides outside a possible encounter or mooring.
const approach = 4 * STEP;
const zone = 0x020fb3f0,
  state = 0x020f33d8;
const valid = (p: number, n: number) => p >= 0x2000000 && p + n <= 0x2400000;

// A missing walk is an explicit lock. This runs only after commit, on
// the picture for the player who owns this console.
export function addWalking(c: Console, shown: Shown, accepted: number, holdingB = false) {
  const { scene, frame, drawing, drawingNumber } = shown;
  if (!frame || scene.skip || scene.dialogue || shown.movie || scene.fieldMenu) return;
  // During a B stance the game stops accepting movement. Its camera
  // still needs one drawing to catch up with the owner's planted feet.
  const stance =
    holdingB && c.memory.subarray(0x01ffd364, 0x01ffd36a).includes(17) && !c.game.party_field_ready();
  if (!scene.hero) {
    // A pickup's line hides the party panel but hands the controls back
    // while it is still on screen.
    const hero = localHero(c, scene.vitals ?? readVitals(c, true), stance);
    if (!hero) return;
    scene.hero = [hero.begin, hero.end];
  }
  shown.walk = walking(c, scene.map, accepted, drawing);
  if (shown.walk) {
    if (stance) shown.walk.paused = true;
    shown.drawing = c.models.scenery(drawing, drawingNumber, scene.map);
  }
}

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

export function walking(c: Console, map: string, accepted: number, drawing: Uint32Array): Walk | undefined {
  const { view, memory } = c;
  const w = (p: number) => view.getInt32(p, true),
    h = (p: number) => view.getInt16(p, true);
  const id = heroSlot(view);
  if (id >= 4) return;
  const hero = w(state + 8 + 4 * id);
  if (!valid(hero, 192) || h(hero + 180) !== 393 || h(hero + 182) !== 40) return;
  const pieces = contactPieces(c, map);
  if (!pieces) return;
  const resources = w(state);
  const camera = w(state + 0x3b0);
  if (!pieces.length || camera < 0x02000000 || camera + 116 > view.byteLength) return;
  const x = w(hero + 68),
    y = w(hero + 72),
    z = w(hero + 76);
  const display = w(w(state) + 0x36d0);
  if (!valid(display, 60)) return;
  const scale = w(display + 0x38);
  // Most drawings have no nearby blockers or companions. Index roots
  // and body handles only on the first visibility check, in one pass.
  const roots: number[] = [];
  const bodies: { at: number; handle: number }[] = [];
  let sprite = -1;
  function indexDrawing() {
    if (roots.length) return;
    let at = -1,
      button = false;
    for (let i = 0; i < drawing.length; ) {
      const cmd = drawing[i] ?? 0;
      if (cmd === MODEL_CONFIG) {
        roots.push(i);
        at = i;
      } else if (at >= 0 && (cmd === NPC_PIECE || (cmd & 255) === MODEL))
        bodies.push({ at, handle: cmd === NPC_PIECE ? -1 : (drawing[i + 1] ?? 0) });
      // The field submits the interaction icon just after the X button.
      if (cmd === 0x31c && drawing[i + 4] === 0x31b && drawing[i + 8] === SPRITE) {
        if (button && drawing[i + 3] === 0) sprite = i;
        button = drawing[i + 1] === 212 * 4096 && drawing[i + 2] === 40 * 4096;
      }
      i += 1 + (cmd >>> 8);
    }
  }
  // Match body handles already in the viewer's picture. Pass drawing
  // offsets in party order, never positions of undrawn companions.
  const companions: number[] = [];
  for (let i = 1; i < (memory[0x020f8af9] ?? 0) && i < 4; i++) {
    const slot = memory[0x020f8af5 + i] ?? 4;
    if (slot >= 4) continue;
    const p = w(state + 8 + 4 * slot);
    if (!valid(p, 12) || !(w(p) & 0x1000) || !valid(w(p + 8), 8)) continue;
    const model = w(w(p + 8) + 4);
    indexDrawing();
    const body = bodies.find((b) => b.handle === model);
    if (body) companions.push(body.at);
  }
  const blockers: Walk["blockers"] = [];
  // A placement can remain active when its sprite has disappeared.
  // Only describe a body already submitted in this viewer's drawing.
  const drawn = (x: number, z: number, sprite: boolean, model: number, tolerance = 512) => {
    // Sprites and models can stand on top of each other. A model's
    // shadow or a nearby Hero cannot make a missing sprite visible.
    if (!sprite && (!valid(model, 12) || !valid(w(model + 8), 8))) return;
    const handle = sprite ? -1 : w(w(model + 8) + 4);
    indexDrawing();
    return bodies.find(
      ({ at, handle: id }) =>
        id === handle &&
        Math.abs(((drawing[at + 48] ?? 0) | 0) - x) < tolerance &&
        Math.abs(((drawing[at + 50] ?? 0) | 0) - z) < tolerance,
    );
  };
  // UpdateInteractionPrompt attaches most icons (doors, treasure, etc.)
  // to the leader. Other targets need their own visible root and height.
  const kind = memory[resources + 0x36b4],
    target = h(resources + 0x36b6);
  let prompt: Walk["prompt"];
  function attach(body: { at: number } | undefined, top: number) {
    if (body && sprite >= 0)
      prompt = { body: body.at, height: top - ((drawing[body.at + 49] ?? 0) | 0), sprite };
  }
  const visible = memory[resources + 0x36b5] !== 18;
  if (visible && kind !== 0) {
    const member = kind === 10 || kind === 13;
    const slot = member || kind === 9 ? target : id;
    const p = slot >= 0 && slot < 0xe9 ? w(state + 8 + 4 * slot) : 0;
    if (valid(p, 108)) {
      indexDrawing();
      const model = valid(w(p + 8), 8) && w(w(p + 8) + 4);
      attach(
        bodies.find((b) => b.handle === model),
        w(p + 72) + (member ? 0x1800 : w(p + 104)),
      );
    }
  }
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
    if (visible && kind === 0 && target === i && valid(placement, 100))
      attach(drawn(w(pos), w(pos + 8), !!image, model || w(p + 28)), w(pos + 4) + 0x1800 + w(placement + 96));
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
      blockers.push({ x: a, y: b, z: d, radius });
  }
  // Prompt bosses push the leader away. Ordinary wandering monsters
  // start encounters instead. Only the active group's drawn bodies
  // can be blockers, never monsters loaded for another zone.
  let nearbyMonster = false;
  const active = w(w(state) + 0x36f8);
  if (valid(active, 4)) {
    const first = 0x70 + 12 * (h(active + 2) & 3);
    for (let i = first; i < first + 12; i++) {
      const p = w(state + 8 + 4 * i);
      if (!valid(p, 0x188) || memory[p + 190] === 2) continue;
      const a = w(p + 68),
        b = w(p + 72),
        d = w(p + 76);
      if (y + w(hero + 104) < b || b + w(p + 104) < y) continue;
      const data = w(p + 0x184);
      if (data && !valid(data, 10)) continue;
      const radius = (w(hero + 100) >> 1) + (data ? h(data + 8) >> 1 : 2048);
      const flags = memory[p + 0x17d] ?? 0;
      const margin = flags & 6 ? 10 * STEP : approach;
      if (radius <= 0 || Math.hypot(x - a, z - d) > radius + margin) continue;
      if (flags & 6) {
        if (drawn(a, d, false, p)) blockers.push({ x: a, y: b, z: d, boss: radius });
      } else if (!(flags & 1) && drawn(a, d, false, p, 2 * STEP)) {
        // A chasing monster can move more than one stride between
        // drawings. Give back the lead before contact locks the field.
        nearbyMonster = true;
      }
    }
  }
  // Props are solid until broken. Require an exact match with
  // a rendered transform before including the object.
  for (const chest of [false, true]) {
    const list = w(zone + (chest ? 0x47c : 0x478)),
      n = memory[zone + (chest ? 0x477 : 0x476)] ?? 0;
    const stride = chest ? 36 : 0x368;
    if (!valid(list, n * stride)) continue;
    for (let i = 0; i < n; i++) {
      const p = list + i * stride;
      if (!chest && memory[p + 2]) continue;
      const at = chest ? p : p + 36;
      const a = w(at),
        b = w(at + 4),
        d = w(at + 8);
      if (Math.hypot(a - x, d - z) > 4096 + 10 * STEP || Math.abs(b - y) > 8192) continue;
      indexDrawing();
      for (const j of roots) {
        if (drawing[j + 48] === a >>> 0 && drawing[j + 49] === b >>> 0 && drawing[j + 50] === d >>> 0) {
          if (blockers.length >= 64) return;
          blockers.push(
            chest
              ? { x: a, y: b, z: d, chest: h(at + 12), closed: memory[at + 22] === 1 }
              : { x: a, y: b, z: d, pot: true },
          );
          break;
        }
      }
    }
  }
  return {
    ...((nearbyMonster || nearTransition(c, x, y, z)) && { paused: true }),
    ...(prompt && { prompt }),
    camera: w(camera + 112),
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
