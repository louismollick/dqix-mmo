import type { Picture } from "./picture.ts";

/** One field Hero in the viewer's camera. Lists use local IDs. Only the
 * selected images and colours travel, at logical offsets in a private bank. */
export type Ghost = Pick<Picture, "drawing" | "lists"> & {
  textures: Map<number, Uint8Array>;
  /** Only the field delta uses this compact form. Render drawing as usual. */
  pose?: Uint32Array;
};

export type ProjectedGhost = Ghost & {
  /** Encoder only. Physical address for each selected logical texture. */
  source?: { addresses: Map<number, number>; origins: NonNullable<Picture["origins"]> };
};

/** The first 512 KB address texels. Six 16 KB palette slots follow. */
export const PALETTES = 0x80000;

/** TEXIMAGE_PARAM dimensions and layout. */
export const formatOf = (image: number) => (image >> 26) & 7;
export const widthOf = (image: number) => 8 << ((image >> 20) & 7);
export const heightOf = (image: number) => 8 << ((image >> 23) & 7);
export const BITS = [0, 8, 2, 4, 8, 2, 8, 16] as const;
export const COLOURS = [0, 32, 4, 16, 256, 0, 8, 0] as const;

/** Physical offsets of the selected texture banks. Unmapped slots read as zero. */
export function textureSlots(control: Uint8Array) {
  const slots = [-1, -1, -1, -1];
  for (let bank = 0; bank < 4; bank++) {
    const use = control[bank] ?? 0;
    if ((use & 0x87) === 0x83) slots[(use >> 3) & 3] = bank * 0x20000;
  }
  return slots;
}

export function texturePaletteSlots(control: Uint8Array) {
  const slots = [-1, -1, -1, -1, -1, -1];
  if (((control[4] ?? 0) & 0x87) === 0x83) for (let i = 0; i < 4; i++) slots[i] = PALETTES + i * 0x4000;
  for (const bank of [5, 6]) {
    const use = control[bank] ?? 0;
    const place = (use >> 3) & 3;
    if ((use & 0x87) === 0x83) slots[(place & 1) + (place >> 1) * 4] = 0x90000 + (bank - 5) * 0x4000;
  }
  return slots;
}

const VIEW = 22,
  PROJECTION = 3;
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

/** Map a model into the viewer's camera without altering its delta baseline. */
export function reproject(target: Uint32Array, source: Uint32Array): Uint32Array {
  if (target.length < VIEW + 12 || source.length < VIEW + 12) throw new Error("Missing field camera");
  const drawing = source.slice();
  const signed = new Int32Array(drawing.buffer);
  const from = signed.slice(VIEW, VIEW + 12);
  const to = new Int32Array(target.buffer, target.byteOffset + VIEW * 4, 12);

  let mode = 0;

  for (let i = 0; i < drawing.length; ) {
    const header = drawing[i] ?? 0;
    const at = i + 1;
    i = at + (header >>> 8);
    if (i > drawing.length) throw new Error("Invalid model command");
    if (header === 0x110) mode = drawing[at] ?? 0;
    if (header === 0x1016 && mode === 0) drawing.set(target.subarray(PROJECTION, PROJECTION + 16), at);
    if (header === 0xc17 && (mode === 1 || mode === 2)) {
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
  }
  return drawing;
}
