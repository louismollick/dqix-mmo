import { DRAW_FROM_MEMORY } from "@dqix/wire/picture";
import type { Console } from "./console.ts";
import { readVitals } from "./vitals.ts";

// Nitro3DRenderConfig::SubmitToFifo begins each model with mode 0, projection,
// mode 2, view. Offsets count our expanded command headers as well as arguments.
const PROJECTION = 3;
const VIEW = 22;

function fieldHero(c: Console) {
  const { game, view, memory } = c;
  const place = view.getUint16(0x020fb3f0, true);
  if (!place || memory[0x02109da4] !== 1 || !game.party_field_ready() || readVitals(c)?.battle !== false)
    return;
  const at = view.getUint32(game.gDrawn.value, true);
  const span = game.DrawnHero();
  const begin = view.getUint32(span, true);
  const end = view.getUint32(span + 4, true);
  if (end <= begin || end > view.getUint32(at, true)) return;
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
  return { place, words };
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

/** A separate drawing for Geometry, with its own mesh IDs. Its texture and
 * palette numbers still refer to the other Hero's video banks. The caller
 * must resolve them there and keep them separate from the viewer's. */
export function ghostFor(viewer: Console, other: Console) {
  if (viewer === other) return;
  const target = fieldHero(viewer),
    source = fieldHero(other);
  if (!target || !source || source.place !== target.place) return;
  const drawing = source.words.slice();
  const signed = new Int32Array(drawing.buffer);
  const from = signed.slice(VIEW, VIEW + 12);
  const to = new Int32Array(target.words.buffer, target.words.byteOffset + VIEW * 4, 12);
  const lists = new Map<number, Uint8Array>();
  let mode = 0;
  for (let i = 0; i < drawing.length; ) {
    const header = drawing[i] ?? 0;
    const at = i + 1;
    i = at + (header >>> 8);
    if (i > drawing.length) return;
    if (header === 0x110) mode = drawing[at] ?? 0;
    if (header === 0x1016 && mode === 0) drawing.set(target.words.subarray(PROJECTION, PROJECTION + 16), at);
    if (header === 0xc17 && (mode === 1 || mode === 2)) {
      const matrix = signed.subarray(at, i);
      if (matrix.every((v, j) => v === from[j])) matrix.set(to);
      else {
        moveBone(matrix, from, to);
        // RenderCommand_9 loads a 3x3 direction as 4x3, then immediately
        // replaces position. Discard its three unused words of stack data.
        if (mode === 2 && drawing[i] === 0x110 && drawing[i + 1] === 1 && drawing[i + 2] === 0xc17)
          matrix.fill(0, 9);
      }
    }
    if ((header & 255) === DRAW_FROM_MEMORY) {
      const address = drawing[at] ?? 0,
        length = drawing[at + 1] ?? 0;
      if (!address || !length || address + length > other.memory.length) return;
      const id = lists.size + 1;
      lists.set(id, other.memory.slice(address, address + length));
      drawing[at] = id;
    }
  }
  return { drawing, lists };
}
