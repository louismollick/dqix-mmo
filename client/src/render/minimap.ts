import { type FlatChip, HEIGHT, WIDTH } from "./flat.ts";
import type { Memory } from "./memory.ts";

export const DIAMETER = 120;
export const PLATE_HEIGHT = 16;

/** RGBA pixels for the page. The plate's width depends on the place and language. */
export type MapImage = {
  terrain: Uint32Array<ArrayBuffer>;
  plate: Uint32Array<ArrayBuffer> | null;
};

/** The first of the four party dots on the second screen is the player's 8x8 sprite. */
function heroMark(memory: Memory) {
  const { second, spriteLists } = memory;
  const control = second.registers.words[0] ?? 0;
  if (!memory.isOn(second) || !(control & 0x1000) || control & 0x80) return null;
  const at = (second.half + 88 * 8) >> 1;
  const a = spriteLists.halves[at] ?? 0;
  const b = spriteLists.halves[at + 1] ?? 0;
  // Tile 0x140, palette 4. Story screens use the same sprite slot for other things.
  if (a >= HEIGHT || b >= WIDTH || spriteLists.halves[at + 2] !== 0x4140) return null;
  return { x: b + 4, y: a + 4 };
}

/** The gold line inside the dark rim of the place name, in FlatPicture's six-bit channels. */
function plateWidth(front: Uint32Array) {
  const gold = (x: number) => front[WIDTH + x] === 0x0c2434;
  let right = WIDTH - 1;
  while (right > WIDTH - 16 && !gold(right)) right--;
  let left = right;
  while (left > 0 && gold(left)) left--;
  const width = WIDTH - left;
  return right - left >= 24 && width < 200 ? width : 0;
}

/** Keep the same result while other sprites (party panels, etc.) change around the map. */
export class FieldMap {
  private version = -1;
  private marker: ReturnType<typeof heroMark> = null;
  private image: MapImage | null = null;

  read(chip: FlatChip, memory: Memory): MapImage | null {
    const { picture, mapLayer } = chip;
    if (!picture.isMap || picture.fade === -16) return null;
    // Another sprite can cover the marker without changing any composed pixels.
    const mark = heroMark(memory);
    if (picture.version === this.version && mark?.x === this.marker?.x && mark?.y === this.marker?.y)
      return this.image;
    this.version = picture.version;
    this.marker = mark;
    if (!mark) {
      this.image = null;
      return null;
    }

    const width = plateWidth(picture.front);
    const terrain = this.image?.terrain ?? new Uint32Array(DIAMETER * DIAMETER);
    let plate = this.image?.plate ?? null;
    if (width !== (plate?.length ?? 0) / PLATE_HEIGHT)
      plate = width ? new Uint32Array(width * PLATE_HEIGHT) : null;
    let changed = plate !== this.image?.plate;

    // BG0 alone, without the parchment or any sprites. Expand 5-bit channels by repeating their high bits.
    for (let y = 0, i = 0; y < DIAMETER; y++) {
      const row = mark.y + y - DIAMETER / 2;
      for (let x = 0; x < DIAMETER; x++, i++) {
        const col = mark.x + x - DIAMETER / 2;
        const pixel = col >= 0 && col < WIDTH ? (mapLayer[row * WIDTH + col] ?? 0) : 0;
        const rgb = ((pixel & 31) << 3) | ((pixel & 0x3e0) << 6) | ((pixel & 0x7c00) << 9);
        const rgba = pixel ? (0xff000000 | rgb | ((rgb >>> 5) & 0x070707)) >>> 0 : 0;
        if (terrain[i] !== rgba) changed = true;
        terrain[i] = rgba;
      }
    }
    // The plate includes the game's lettering. In the composed picture each channel already has 6 bits.
    if (plate) {
      for (let y = 0, i = 0; y < PLATE_HEIGHT; y++) {
        for (let x = WIDTH - width; x < WIDTH; x++, i++) {
          const pixel = picture.front[y * WIDTH + x] ?? 0;
          const rgba = (0xff000000 | (pixel << 2) | ((pixel >>> 4) & 0x030303)) >>> 0;
          if (plate[i] !== rgba) changed = true;
          plate[i] = rgba;
        }
      }
    }
    if (changed) this.image = { terrain, plate };
    return this.image;
  }
}
