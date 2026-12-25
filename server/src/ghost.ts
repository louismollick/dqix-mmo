import {
  BITS,
  COLOURS,
  formatOf,
  type Ghost,
  heightOf,
  PALETTES,
  type ProjectedGhost,
  texturePaletteSlots,
  textureSlots,
  widthOf,
} from "@dqix/wire/ghost";
import { DRAW_FROM_MEMORY } from "@dqix/wire/picture";
import type { Console } from "./console.ts";
import type { Game } from "./game.ts";
import { readVitals } from "./vitals.ts";

// Nitro3DRenderConfig::SubmitToFifo begins each model with mode 0, projection,
// mode 2, view. Offsets count our expanded command headers as well as arguments.
const PROJECTION = 3;
const VIEW = 22;

export function fieldHero(c: Console, vitals = readVitals(c)) {
  const { game, view, memory } = c;
  const place = view.getUint16(0x020fb3f0, true);
  if (!place || memory[0x02109da4] !== 1 || !game.party_field_ready() || vitals?.battle !== false) return;
  const at = view.getUint32(game.gDrawn.value, true);
  const span = game.DrawnHero();
  const begin = view.getUint32(span, true);
  const end = view.getUint32(span + 4, true);
  if (end <= begin || end > view.getUint32(at, true) || end > 0x20000) return;
  const words = new Uint32Array(memory.buffer, at + 4 + 4 * begin, end - begin);
  if (
    words[0] !== 0x110 ||
    words[1] !== 0 ||
    words[2] !== 0x1016 ||
    words[19] !== 0x110 ||
    words[20] !== 2 ||
    words[21] !== 0xc17 ||
    words.length < VIEW + 12
  )
    return;
  return { place, words, begin, end };
}

// A blended bone is loaded in camera space. Undo the old camera's orthogonal
// axes and apply the new ones. Only the last row is a point. Normalize each
// axis because the game rounds its rotation matrix to 12 fractional bits.
function moveBone(words: Int32Array, from: Int32Array, to: Int32Array) {
  for (let row = 0; row < 12; row += 3) {
    const point = row === 9;
    const axis = (i: number) => {
      const x = from[i] ?? 0,
        y = from[i + 1] ?? 0,
        z = from[i + 2] ?? 0;
      const component = (j: number) => (words[row + j] ?? 0) - (point ? (from[9 + j] ?? 0) : 0);
      return (x * component(0) + y * component(1) + z * component(2)) / (x * x + y * y + z * z);
    };
    const x = axis(0),
      y = axis(3),
      z = axis(6);
    for (let i = 0; i < 3; i++)
      words[row + i] = Math.round(
        x * (to[i] ?? 0) + y * (to[i + 3] ?? 0) + z * (to[i + 6] ?? 0) + (point ? (to[9 + i] ?? 0) : 0),
      );
  }
}

/** Copy exactly the spans named by the Hero's materials, even across a
 * bank boundary. Do not send the other console's VRAM or bank registers. */
function materials(memory: Uint8Array) {
  const control = memory.subarray(0x04000240, 0x04000247);
  const dots = textureSlots(control);
  const colours = texturePaletteSlots(control);
  const addresses = new Map<number, number>();
  const textures: Ghost["textures"] = new Map();
  function copy(slots: number[], size: number, start: number, length: number, base: number) {
    for (let at = start; at < start + length; ) {
      const bank = slots[Math.floor(at / size)];
      if (bank === undefined || bank < 0) return false;
      const offset = at % size;
      const span = Math.min(start + length - at, size - offset);
      const from = 0x06800000 + bank + offset;
      if ((textures.get(base + at)?.length ?? 0) < span) {
        textures.set(base + at, memory.slice(from, from + span));
        addresses.set(base + at, from);
      }
      at += span;
    }
    return true;
  }
  function add(image: number, palette: number) {
    const format = formatOf(image);
    // Hero materials use fixed palettes. A compressed 4x4 image would need
    // its block table and individual colour ranges, never a whole palette bank.
    if (format === 5) return false;
    const length = (widthOf(image) * heightOf(image) * (BITS[format] ?? 0)) >> 3;
    return (
      copy(dots, 0x20000, (image & 0xffff) << 3, length, 0) &&
      copy(colours, 0x4000, palette << (format === 2 ? 3 : 4), (COLOURS[format] ?? 0) * 2, PALETTES)
    );
  }
  return { textures, addresses, add };
}

type VisibleGhost = ProjectedGhost & { hero: string };

/** The caller excludes Heroes already present in the viewer's Visit. */
export function ghostsFor(viewer: Console, others: Iterable<Pick<Game, "console" | "hero">>) {
  const ghosts: VisibleGhost[] = [];
  const target = fieldHero(viewer);
  if (!target) return ghosts;
  for (const { console: other, hero } of others) {
    if (viewer === other) continue;
    const source = fieldHero(other);
    if (!source || source.place !== target.place) continue;
    const ghost = project(target.words, source.words, other);
    if (ghost) ghosts.push({ ...ghost, hero });
  }
  return ghosts;
}

export function project(
  target: Uint32Array | undefined,
  source: Uint32Array,
  other: Console,
): ProjectedGhost | undefined {
  const memory = other.memory;
  const drawing = source.slice();
  const signed = new Int32Array(drawing.buffer);
  const from = signed.slice(VIEW, VIEW + 12);
  const to = target && new Int32Array(target.buffer, target.byteOffset + VIEW * 4, 12);
  const lists = new Map<number, Uint8Array>();
  const bank = materials(memory);
  let mode = 0;
  let image = 0;
  for (let i = 0; i < drawing.length; ) {
    const header = drawing[i] ?? 0;
    const at = i + 1;
    i = at + (header >>> 8);
    if (i > drawing.length) return;
    if (header === 0x110) mode = drawing[at] ?? 0;
    if (target && header === 0x1016 && mode === 0)
      drawing.set(target.subarray(PROJECTION, PROJECTION + 16), at);
    if (to && header === 0xc17 && (mode === 1 || mode === 2)) {
      const matrix = signed.subarray(at, i);
      if (matrix.every((v, j) => v === from[j])) matrix.set(to);
      else {
        moveBone(matrix, from, to);
        // RenderCommand_9 immediately replaces position. Keep the unused
        // translation zero after transforming a direction into this camera.
        if (mode === 2 && drawing[i] === 0x110 && drawing[i + 1] === 1 && drawing[i + 2] === 0xc17)
          matrix.fill(0, 9);
      }
    }
    // The field model sets the image, then the palette, before drawing its mesh.
    if (header === 0x12a) {
      image = drawing[at] ?? 0;
      if (formatOf(image) === 7 && !bank.add(image, 0)) return;
    }
    if (header === 0x12b && !bank.add(image, (drawing[at] ?? 0) & 0x1fff)) return;
    if ((header & 255) === DRAW_FROM_MEMORY) {
      const address = drawing[at] ?? 0,
        length = drawing[at + 1] ?? 0;
      if (
        header !== (0x200 | DRAW_FROM_MEMORY) ||
        address < 0x02000000 ||
        !length ||
        length % 4 ||
        address + length > 0x02400000
      )
        return;
      const id = lists.size + 1;
      lists.set(id, memory.slice(address, address + length));
      drawing[at] = id;
    }
  }
  return {
    drawing,
    lists,
    textures: bank.textures,
    source: { addresses: bank.addresses, origins: other.origins.ranges },
  };
}
