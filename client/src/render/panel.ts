import { kerning } from "@dqix/rom/glyph";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { WINDOW_TILES } from "@dqix/wire/tiles";
import { BRUSH, FlatPicture, HOW, ON_TOP, WIDTH } from "./flat.ts";
import { type GameFont, ROWS } from "./fonts.ts";
import { spriteParts } from "./sprite.ts";

const WHITE = 0x3e3e3e;
const frame = [0, 0, 0x101010, 0, 0x202020, 0, 0x282828, 0, 0x343434, 0, WHITE];
let version = 0;

function colour(v: DataView, at: number) {
  return tint(v.getUint16(at, true));
}
export function tint(rgb: number) {
  return ((rgb & 31) << 1) | ((rgb & 992) << 4) | ((rgb & 31744) << 7);
}
type Sprite = { x: number; y: number; colour: number }[];

function sprite(bytes: Uint8Array): Sprite {
  const { width, height, pieces, palette } = spriteParts(bytes);
  const v = view(palette);
  const dots: Sprite = [];
  for (const { x, y, w, h, data } of pieces) {
    for (let j = 0; j < w * h; j++) {
      const c = ((bytes[data + (j >> 1)] ?? 0) >> ((j & 1) * 4)) & 15;
      if (c)
        dots.push({
          x: x - width / 2 + (j % w),
          y: y - height / 2 + Math.floor(j / w),
          colour: colour(v, 2 * c),
        });
    }
  }
  return dots;
}

// A menu PAC stores linked character, palette and screen blocks.
// Tile and palette indices are local to the background.
export function pac(file: Uint8Array) {
  const blocks: Uint8Array[] = [];
  const v = view(file);
  for (let at = 0; at + 80 <= file.length; ) {
    const start = at + v.getUint32(at + 64, true);
    blocks.push(file.subarray(start, start + v.getUint32(at + 68, true)));
    const next = v.getUint32(at + 72, true);
    if (!next) break;
    at += next;
  }
  return blocks;
}

function backdrop(
  blocks: Uint8Array[],
  tiles: number,
  map: number,
  accent?: number,
  width = 256,
  height = 192,
  transparent = false,
) {
  const pixels = blocks[tiles],
    palette = blocks[1],
    screen = blocks[map];
  if (!pixels || !palette || !screen) throw Error("Missing menu background");
  const colours = view(palette),
    indices = view(screen);
  const out = new Uint32Array(width * height);
  for (let i = 0; i < out.length; i++) {
    const x = i % width,
      y = Math.floor(i / width);
    const entry = indices.getUint16(16 + 2 * ((y >> 3) * (width >> 3) + (x >> 3)), true);
    const u = (x & 7) ^ (entry & 1024 ? 7 : 0),
      w = (y & 7) ^ (entry & 2048 ? 7 : 0);
    const n = ((pixels[16 + 32 * (entry & 1023) + 4 * w + (u >> 1)] ?? 0) >> ((u & 1) * 4)) & 15;
    if (transparent && !n) {
      out[i] = 0xffffffff;
      continue;
    }
    const ink = colour(colours, 12 + 2 * ((entry >> 12) * 16 + n));
    if (accent !== undefined && n) {
      const offset = n - 7;
      let shaded = 0;
      for (let j = 0; j < 3; j++)
        shaded |= Math.max(0, Math.min(31, ((accent >>> (5 * j)) & 31) + offset)) << (1 + 8 * j);
      out[i] = shaded;
    } else out[i] = ink;
  }
  return out;
}

export type ListLabel = string | { text: string; ink: number | undefined };

export class Panel {
  readonly picture = new FlatPicture();
  readonly #glyphs = new Map<string, number>();
  readonly #kern;
  readonly #borders: Uint8Array;
  readonly #backgrounds = new Map<string, Uint32Array>();
  background(path: string, index: number, accent?: number) {
    const key = path + index + (accent ?? "");
    let picture = this.#backgrounds.get(key);
    if (!picture) {
      const parts = unfold(this.rom.file(path))[index]?.();
      const file = parts?.[0];
      if (!file || !parts) throw Error("Missing menu archive");
      picture = path.endsWith(".pac")
        ? backdrop(pac(file), 0, 2, accent)
        : parts.length === 1
          ? backdrop(pac(file), 2, 3)
          : backdrop(parts, 0, 2);
      this.#backgrounds.set(key, picture);
    }
    this.clear(false);
    this.picture.front.set(picture);
    this.picture.back.set(picture);
  }
  readonly #sprites = new Map<string, Sprite>();
  readonly #arrow: Sprite = [];
  readonly #inactive: Sprite = [];
  constructor(
    private rom: Rom,
    private font: GameFont,
    private face = 0,
    private borderStyle: "standard" | "battle" = "standard",
  ) {
    this.#borders = rom.file(WINDOW_TILES).subarray(16);
    // Later punctuation variants include padding. Use them only for their explicit codes.
    font.glyphs.forEach((g, i) => {
      if (g.text && !this.#glyphs.has(g.text)) this.#glyphs.set(g.text, i);
    });
    // Exact codes override the Unicode aliases. The first matching code wins.
    for (let i = font.glyphs.length - 1; i >= 0; i--) {
      const glyph = font.glyphs[i];
      if (glyph) this.#glyphs.set(glyph.code, i);
    }
    this.#kern = kerning(rom.file(this.face ? "data/pack_lv5/fi_me.bin" : "data/pack_lv5/fi_s7.bin"));
    const sheet = unfold(rom.file("data/ani/obj_tm.gp2"))[4]?.()[0];
    if (!sheet) throw Error("Missing menu arrow");
    const v = view(sheet);
    for (let i = 0; i < 256; i++) {
      const x = ((i >> 6) & 1) * 8 + (i & 7);
      const y = (i >> 7) * 8 + ((i >> 3) & 7);
      const c = ((sheet[1504 + 4 * 32 + (i >> 1)] ?? 0) >> ((i & 1) * 4)) & 15;
      if (c) this.#arrow.push({ x, y, colour: colour(v, 8760 + 2 * c) });
      // The inactive mark is stamped from four window tiles, two pixels
      // inside the moving cursor's origin, with a darker outline.
      const grey = ((this.#borders[16 * 32 + (i >> 1)] ?? 0) >> ((i & 1) * 4)) & 15;
      if (grey) {
        const shade = grey === 8 ? 0x202020 : grey === 6 ? 0x282828 : grey === 4 ? 0x181818 : 0x080808;
        this.#inactive.push({ x: x + 2, y, colour: shade });
      }
    }
  }

  clear(world = true, background = 0) {
    const p = this.picture;
    p.version = --version;
    p.hasWorld = world;
    p.worldWeight = 6;
    p.worldPlace = 25;
    p.front.fill(world ? HOW.WORLD << 24 : background);
    p.back.fill(background);
    p.order.fill(191);
    p.layers.fill(world ? ON_TOP.WORLD : ON_TOP.BACKDROP);
    p.brushes.fill(0);
    p.letters = [];
  }
  model(x: number, y: number, w: number, h: number, background: number) {
    this.picture.hasWorld = true;
    for (let i = y; i < y + h; i++) {
      for (let j = x; j < x + w; j++) {
        const at = i * WIDTH + j;
        this.picture.front[at] = (this.picture.front[at] ?? background) | (HOW.WORLD << 24);
      }
    }
  }
  finish() {
    const p = this.picture;
    p.bareFront.set(p.front);
    p.bareBack.set(p.back);
    return p;
  }
  rect(x: number, y: number, w: number, h: number, ink: number, background = 0) {
    const p = this.picture;
    for (let row = 0; row < h; row++) {
      const at = (y + row) * WIDTH + x;
      p.front.fill(ink, at, at + w);
      p.back.fill(background, at, at + w);
      p.order.fill(18, at, at + w);
      p.layers.fill(1, at, at + w);
    }
  }
  private dot(x: number, y: number, ink: number, border = false) {
    if (x < 0 || y < 0 || x >= 256 || y >= 192) return;
    const i = y * WIDTH + x,
      p = this.picture;
    p.front[i] = ink;
    p.layers[i] = border ? 2 : ON_TOP.SPRITE;
    p.brushes[i] = border ? BRUSH.BORDER : 0;
    p.order[i] = border ? 11 : 0;
  }
  window(
    x: number,
    y: number,
    w: number,
    h: number,
    fill?: number,
    ink?: (x: number, y: number, index: number) => number,
  ) {
    const p = this.picture;
    p.letters = p.letters.filter((l) => l.y < y || l.y >= y + h || l.x < x || l.x >= x + w);
    this.rect(
      x + 2,
      y + 2,
      w - 4,
      h - 4,
      fill ?? (p.hasWorld ? (HOW.BLENDED | HOW.OVER_WORLD_ONLY) << 24 : 0x080808),
      10 << 24,
    );
    for (let j = 0; j < h; j++)
      for (let i = 0; i < w; i++) {
        const col = i < 8 ? 0 : i >= w - 8 ? 2 : 1;
        const tile = j < 8 ? col : j >= h - 8 ? 5 + col : col === 0 ? 3 : col === 2 ? 4 : -1;
        if (tile < 0) continue;
        const tx = col === 2 ? i - w + 8 : i % 8,
          ty = j >= h - 8 ? j - h + 8 : j % 8;
        const c = ((this.#borders[tile * 32 + ty * 4 + (tx >> 1)] ?? 0) >> ((tx & 1) * 4)) & 15;
        if (c) this.dot(x + i, y + j, ink?.(x + i, y + j, c) ?? frame[c] ?? WHITE, true);
        else if (this.borderStyle === "battle" && col !== 1 && j >= h - 8 && j < ((h - 1) & ~7) && h & 7) {
          // A partial last row overlaps the side tiles. Clear pixels
          // of the corner still show the border stamped underneath.
          const side = col === 0 ? 3 : 4;
          const under = ((this.#borders[side * 32 + (j % 8) * 4 + (tx >> 1)] ?? 0) >> ((tx & 1) * 4)) & 15;
          if (under) this.dot(x + i, y + j, ink?.(x + i, y + j, under) ?? frame[under] ?? WHITE, true);
        }
      }
  }
  layout(text: string, paint?: (glyph: number, x: number) => void, kern = !paint || !!this.face) {
    let x = 0,
      previous = 255;
    for (const code of text.match(/<[^>]+>|./g) ?? []) {
      if (code === " ") {
        x += this.face ? 4 : 3;
        previous = 255;
        continue;
      }
      const id = this.#glyphs.get(code);
      const glyph = id === undefined ? undefined : this.font.glyphs[id];
      if (!glyph || id === undefined) continue;
      // The small font measures with kerning, but its tile painter advances
      // by the glyph width alone. The message font kerns both passes.
      if (kern) x += this.#kern.get(previous + 256 * id) ?? 0;
      if (glyph.ink) paint?.(id, x + glyph.left);
      x += glyph.width + 1;
      previous = id;
    }
    return x;
  }
  width(text: string) {
    return this.layout(text);
  }
  text(x: number, y: number, text: string, max = 256 - x, shown = WHITE) {
    const scale = Math.min(1, max / Math.max(1, this.width(text)));
    this.layout(text, (glyph, left) => {
      this.picture.letters.push({
        font: this.face,
        glyph,
        x: x + Math.round(scale * left),
        y,
        colour: 65535,
        shown,
        outline: -1,
        place: 11,
        isSprite: false,
      });
    });
  }
  // Only fully visible glyphs can use the scaled font. The one crossing
  // a wipe boundary still consists of individual dots on the tile layer.
  revealText(right: number) {
    const p = this.picture;
    p.letters = p.letters.filter((letter) => {
      const columns = this.font.glyphs[letter.glyph]?.columns;
      if (!columns || letter.x >= right) return false;
      if (letter.x + columns.length <= right) return true;
      for (let x = 0; letter.x + x < right; x++)
        for (let y = 0; y < ROWS; y++) {
          const at = (letter.y + y) * WIDTH + letter.x + x;
          if (((columns[x] ?? 0) >> y) & 1 && p.order[at] !== 0) p.front[at] = letter.shown;
        }
      return false;
    });
  }
  speech(lines: string[], y = 123) {
    this.picture.letters = [];
    for (const line of lines) {
      this.text(14, y, line, 228);
      y += 20;
    }
    return this.picture.letters;
  }
  number(right: number, y: number, n: number | string, shown = WHITE) {
    this.text(right - this.width(String(n)), y, String(n), undefined, shown);
  }
  wrap(x: number, y: number, width: number, rows: number, text: string, ink = WHITE, step = 12) {
    if (rows < 1) return;
    const words = text.split(/\s+/);
    // Keep normal line breaks when they fit. For longer translations,
    // let text() tighten the spacing instead of dropping the last words.
    const lines: string[] = [];
    for (let limit = width; ; limit += 4) {
      lines.length = 0;
      let line = "";
      for (const word of words) {
        const next = line ? `${line} ${word}` : word;
        if (line && this.width(next) > limit) {
          lines.push(line);
          line = word;
        } else line = next;
      }
      lines.push(line);
      if (lines.length <= rows) break;
    }
    for (const [i, line] of lines.entries()) this.text(x, y + i * step, line, width, ink);
  }
  vocation(id: number, x: number, y: number, usable?: boolean) {
    // Four tiles per vocation in the same sheet as the window frame.
    for (let i = 0; i < 256; i++) {
      const c = ((this.#borders[(40 + id * 4) * 32 + (i >> 1)] ?? 0) >> ((i & 1) * 4)) & 15;
      if (!c) continue;
      const shadow = c === 1 || c === 11;
      const symbol = shadow ? 0x0a0a0a : c === 12 ? 0x1c1c1c : 0x303030;
      const ink = usable === undefined ? WHITE : usable ? 0x101c2a : 0x142935;
      const sepia = usable ? 0x050b12 : 0x10202b;
      this.dot(
        x + ((i >> 6) & 1) * 8 + (i & 7),
        y + (i >> 7) * 8 + ((i >> 3) & 7),
        c === 14 ? ink : ink === WHITE ? symbol : sepia,
      );
    }
  }
  pageArrows(left: number, right: number, y: number) {
    for (let i = 0; i < 6; i++)
      for (let j = -i; j <= i; j++) {
        this.dot(left + i, y + j, WHITE);
        this.dot(right - i, y + j, WHITE);
      }
  }
  dimWindow() {
    const { front, order, letters } = this.picture;
    const dim = (c: number) => ((c >>> 1) & 0x1f1f1f) + ((c >>> 2) & 0x0f0f0f);
    for (let i = 0; i < front.length; i++) if (order[i] !== 191) front[i] = dim(front[i] ?? 0);
    for (const letter of letters) letter.shown = dim(letter.shown);
  }
  dimText() {
    // Each channel holds a doubled 5-bit value. Keep the hue of stat changes.
    for (const letter of this.picture.letters) letter.shown = ((letter.shown * 3) >>> 2) & 0x3e3e3e;
  }
  cursor(x: number, y: number, inactive = false) {
    for (const d of inactive ? this.#inactive : this.#arrow) this.dot(x + d.x, y + d.y - 3, d.colour);
  }
  readonly #archives = new Map<string, Uint8Array[]>();
  private blocks(path: string, index: number) {
    const key = path + index;
    let blocks = this.#archives.get(key);
    if (!blocks) {
      const file = unfold(this.rom.file(path))[index]?.()[0];
      if (!file) throw Error("Missing sprite archive");
      blocks = pac(file);
      this.#archives.set(key, blocks);
    }
    return blocks;
  }
  // Additional screen maps in a PAC share the base layer's tiles and palette.
  banner(path: string, map: number, x: number, y: number, w: number, h: number, fromY: number) {
    const key = `${path}:${map}`;
    let pixels = this.#backgrounds.get(key);
    if (!pixels) {
      pixels = backdrop(this.blocks(path, 0), 0, map, undefined, w, h, true);
      this.#backgrounds.set(key, pixels);
    }
    for (let i = Math.max(fromY, -y) * w; i < pixels.length; i++) {
      const colour = pixels[i];
      if (colour !== undefined && colour !== 0xffffffff)
        this.dot(x + (i % w), y + Math.floor(i / w), colour, true);
    }
  }
  // The localized equipment sort labels are small background maps.
  sortLabel(index: number, map: number) {
    const pixels = backdrop(this.blocks("data/ani/bg_eq.gp2", index), 2, map, undefined, 80, 16);
    for (let i = 0; i < pixels.length; i++) {
      const ink = pixels[i];
      if (ink) this.dot(176 + (i % 80), 176 + Math.floor(i / 80), ink);
    }
  }
  // 4bpp OBJ tiles, in the hardware's linear tile order.
  obj(
    path: string,
    index: number,
    tile: number,
    palette: number,
    x: number,
    y: number,
    w: number,
    h: number,
    accent?: number,
    accentIndex = 15,
  ) {
    const parts = this.blocks(path, index);
    const pixels = parts.find((b) => b[0] === 82 && b[1] === 71);
    const colours = parts.find((b) => b[0] === 82 && b[1] === 76);
    if (!pixels || !colours) return;
    const v = view(colours);
    for (let j = 0; j < h; j++)
      for (let i = 0; i < w; i++) {
        const n = tile + (j >> 3) * (w >> 3) + (i >> 3);
        const c = ((pixels[48 + 32 * n + (j & 7) * 4 + ((i & 7) >> 1)] ?? 0) >> ((i & 1) * 4)) & 15;
        const at = 40 + 32 * palette + 2 * c;
        if (c && at + 2 <= colours.length) {
          this.dot(x + i, y + j, c === accentIndex && accent !== undefined ? tint(accent) : colour(v, at));
        }
      }
  }
  icon(
    path: string | undefined,
    x: number,
    y: number,
    scale = 1,
    part?: number,
    palette?: (colour: number) => number,
  ) {
    if (!path || !this.rom.paths.has(path)) return;
    const key = path + (part ?? "");
    let dots = this.#sprites.get(key);
    if (!dots) {
      const file =
        part === undefined
          ? this.rom.file(path)
          : path.endsWith(".nsarc")
            ? unfold(this.rom.file(path))[part]?.()[0]
            : this.blocks(path, 0)[part];
      if (!file) return;
      dots = sprite(file);
      this.#sprites.set(key, dots);
    }
    for (const d of dots)
      this.dot(
        x + Math.round(d.x * scale),
        y + Math.round(d.y * scale),
        palette ? palette(d.colour) : d.colour,
      );
  }
  list(
    x: number,
    y: number,
    w: number,
    labels: ListLabel[],
    selected: number,
    title?: string,
    step = 14,
    inactive = false,
    inset = 5,
  ) {
    this.window(x, y, w, Math.ceil((labels.length * step + 6 + (title ? 25 : 0)) / 8) * 8);
    const ink = inactive ? 0x262626 : WHITE;
    if (title) {
      this.text(x + 12, y + inset, title, w - 17, ink);
      this.rect(x + 2, y + inset + 17, w - 4, 1, WHITE);
      y += 23;
    }
    labels.forEach((label, i) => {
      const text = typeof label === "string" ? label : label.text;
      const colour = inactive || typeof label === "string" ? ink : label.ink;
      this.text(x + 12, y + inset + i * step, text, w - 16, colour);
    });
    if (selected >= 0) this.cursor(x - 4, y + inset + step * selected, inactive);
  }
}
