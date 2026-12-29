import { STEP } from "@dqix/rom/walk";
import { ArtReader } from "@dqix/wire/art";
import { MODEL_CONFIG } from "@dqix/wire/commands";
import { BITS, COLOURS, formatOf, type Ghost, heightOf, PALETTES, widthOf } from "@dqix/wire/ghost";
import { MODEL, readModel } from "@dqix/wire/model";
import { dictionary } from "@dqix/wire/model/materials";
import { MAX_DRAWING } from "@dqix/wire/picture";
import { poseLayout } from "@dqix/wire/pose";
import { type Binding, select } from "@dqix/wire/textures";
import type { Console } from "./console.ts";
import { readVitals } from "./vitals.ts";

export function fieldHero(c: Console, vitals = readVitals(c)) {
  if (c.memory[0x02109da4] === 1) return localHero(c, vitals);
}

// Private floors still draw the owner. Never use this for another viewer.
export function localHero(c: Console, vitals = readVitals(c), stance = false) {
  const { game, view, memory } = c;
  const place = view.getUint16(0x020fb3f0, true);
  if (!place || (!stance && !game.party_field_ready()) || vitals?.battle !== false) return;
  const at = view.getUint32(game.gDrawn.value, true);
  const span = game.DrawnHero();
  const begin = view.getUint32(span, true);
  const end = view.getUint32(span + 4, true);
  if (end <= begin || end > MAX_DRAWING || end > view.getUint32(at, true)) return;
  const words = new Uint32Array(memory.buffer, at + 4 + 4 * begin, end - begin);
  if (words[0] !== MODEL_CONFIG) return;
  return { place, words, begin, end };
}

type VisibleGhost = Ghost & { hero: string };
// A Visit and the viewer's companions are part of the local drawing.
// Only Heroes from other worlds compete for these slots.
export const GHOST_LIMIT = 19;

export function nearestBy<T>(
  ghosts: T[],
  previous: readonly string[],
  key: (item: T) => string,
  distance: (item: T) => number,
) {
  if (ghosts.length <= GHOST_LIMIT) return ghosts;
  const slots = new Map(previous.map((hero, slot) => [hero, slot]));
  const ranked = ghosts.map((model) => {
    const slot = slots.get(key(model));
    // About one body width. Small reversals would otherwise swap whole models every frame.
    return { model, slot, score: distance(model) - (slot === undefined ? 0 : 6 * STEP) };
  });
  ranked.sort((a, b) => a.score - b.score);
  // Deltas and interpolation both use the slot. Replace only departing Heroes.
  const result: T[] = [];
  const arrivals: T[] = [];
  for (const { model, slot } of ranked.slice(0, GHOST_LIMIT)) {
    if (slot === undefined) arrivals.push(model);
    else result[slot] = model;
  }
  let next = 0;
  for (const model of arrivals) {
    while (result[next]) next++;
    result[next++] = model;
  }
  return result;
}

type Capture = {
  bindings: readonly Binding[];
  model: VisibleGhost;
};
const readers = new WeakMap<Console["models"]["program"], ArtReader>();

export function modelOf(source: Uint32Array, other: Console, old?: Capture): Ghost | undefined {
  const drawing = source.slice();
  const bindings = other.textures.bindings();
  if (old?.bindings === bindings && poseLayout(drawing, old.model.drawing, true))
    return { drawing, textures: old.model.textures };
  if (!bindings.length) return;
  const needed = new Map<number, number>();
  function include(start: number, length: number) {
    if (length) needed.set(start, Math.max(needed.get(start) ?? 0, start + length));
  }
  const { program } = other.models;
  let reader = readers.get(program);
  if (!reader) {
    reader = new ArtReader(program.rom);
    readers.set(program, reader);
  }
  // Select only the images and colours named by this Hero from
  // the same immutable resource snapshot the browser will use, even if
  // the game has already changed gear or freed the temporary inn model.
  for (let at = 0; at < drawing.length; ) {
    const header = drawing[at] ?? 0;
    if ((header & 255) === MODEL) {
      const handle = drawing[at + 1];
      let data: Uint8Array | undefined;
      readModel(drawing, at, (id, ref) => {
        if (id === handle) data = reader.model(ref);
      });
      if (!data) return;
      const d = new DataView(data.buffer, data.byteOffset, data.byteLength);
      const table = d.getUint32(8, true);
      const offsets = dictionary(d, table + 4, (p) => table + d.getUint32(p, true));
      for (const p of offsets) {
        const image = d.getUint32(p + 20, true);
        const format = formatOf(image);
        if (!format) continue;
        // Hero materials use fixed palettes, never 4x4 blocks.
        if (format === 5) return;
        const palette = d.getUint16(p + 28, true) & 0x1fff;
        include((image & 0xffff) << 3, (widthOf(image) * heightOf(image) * (BITS[format] ?? 0)) >> 3);
        include(PALETTES + (palette << (format === 2 ? 3 : 4)), (COLOURS[format] ?? 0) * 2);
      }
    }
    at += 1 + (header >>> 8);
  }
  const textures: Binding[] = [];
  let last = 0;
  for (const [from, end] of [...needed].sort(([a], [b]) => a - b)) {
    // Some of the game's palettes stop before their format's last colour, as
    // on body armour 13172. An image must be whole, a palette must have a start.
    const pieces = select(bindings, from, end);
    if (pieces[0]?.start !== from) return;
    let bound = from;
    for (const piece of pieces) {
      if (from < PALETTES && piece.start !== bound) return;
      bound = piece.end;
      if (piece.end > last) textures.push(...select([piece], Math.max(last, piece.start), piece.end));
      last = Math.max(last, piece.end);
    }
    if (from < PALETTES && bound !== end) return;
  }
  return { drawing, textures };
}
