import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { WINDOW_TILES } from "@dqix/wire/tiles";
import { BRUSH, FlatPicture, HOW, ON_TOP, WIDTH } from "./flat.ts";
import type { GameFont } from "./fonts.ts";

const WHITE = 0x3e3e3e;
const frame = [0, 0, 0x101010, 0, 0x202020, 0, 0x282828, 0, 0x343434, 0, WHITE];
let version = 0;

function colour(v: DataView, at: number) {
  const rgb = v.getUint16(at, true);
  return ((rgb & 31) << 1) | ((rgb & 992) << 4) | ((rgb & 31744) << 7);
}
type Sprite = { x: number; y: number; colour: number }[];

// Item SPRs split a rectangle into pieces, each stored row by row.
function sprite(bytes: Uint8Array): Sprite {
  const v = view(bytes),
    pieces = [];
  let at = 12;
  for (let i = 0; i < v.getUint16(8, true); i++) {
    const x = v.getInt16(at, true),
      y = v.getInt16(at + 2, true);
    const w = 8 << v.getUint16(at + 4, true),
      h = 8 << v.getUint16(at + 6, true);
    pieces.push({ x, y, w, h, data: at + 8 });
    at += 8 + (w * h) / 2;
  }
  const dots: Sprite = [];
  for (const { x, y, w, h, data } of pieces) {
    for (let j = 0; j < w * h; j++) {
      const c = ((bytes[data + (j >> 1)] ?? 0) >> ((j & 1) * 4)) & 15;
      if (c)
        dots.push({
          x: x - v.getUint16(4, true) / 2 + (j % w),
          y: y - v.getUint16(6, true) / 2 + Math.floor(j / w),
          colour: colour(v, at + 4 + 2 * c),
        });
    }
  }
  return dots;
}

export class Panel {
  readonly picture = new FlatPicture();
  readonly #glyphs = new Map<string, number>();
  readonly #kern = new Map<number, number>();
  readonly #borders: Uint8Array;
  readonly #sprites = new Map<string, Sprite>();
  readonly #arrow: Sprite = [];
  constructor(
    private rom: Rom,
    private font: GameFont,
  ) {
    this.#borders = rom.file(WINDOW_TILES).subarray(16);
    font.glyphs.forEach((g, i) => {
      if (g.text) this.#glyphs.set(g.text, i);
      this.#glyphs.set(g.code, i);
    });
    const metrics = view(rom.file("data/pack_lv5/fi_s7.bin"));
    for (let i = 0; i < metrics.getUint32(8, true); i++) {
      const at = metrics.getUint32(12, true) + 4 * i;
      this.#kern.set(metrics.getUint16(at, true), metrics.getInt8(at + 2));
    }
    const sheet = unfold(rom.file("data/ani/obj_tm.gp2"))[4]?.()[0];
    if (!sheet) throw Error("Missing menu arrow");
    const v = view(sheet);
    for (let i = 0; i < 256; i++) {
      const c = ((sheet[1504 + 4 * 32 + (i >> 1)] ?? 0) >> ((i & 1) * 4)) & 15;
      if (c)
        this.#arrow.push({
          x: ((i >> 6) & 1) * 8 + (i & 7),
          y: (i >> 7) * 8 + ((i >> 3) & 7),
          colour: colour(v, 8760 + 2 * c),
        });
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
    this.rect(x, y, w, h, background | (HOW.WORLD << 24), background);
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
  window(x: number, y: number, w: number, h: number) {
    const p = this.picture;
    p.letters = p.letters.filter((l) => l.y < y || l.y >= y + h || l.x < x || l.x >= x + w);
    this.rect(
      x + 2,
      y + 2,
      w - 4,
      h - 4,
      p.hasWorld ? (HOW.BLENDED | HOW.OVER_WORLD_ONLY) << 24 : 0x080808,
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
        if (c) this.dot(x + i, y + j, frame[c] ?? WHITE, true);
      }
  }
  private layout(text: string, paint?: (glyph: number, x: number) => void) {
    let x = 0,
      previous = 255;
    for (const code of text.match(/<[^>]+>|./g) ?? []) {
      if (code === " ") {
        x += 3;
        previous = 255;
        continue;
      }
      const id = this.#glyphs.get(code);
      const glyph = id === undefined ? undefined : this.font.glyphs[id];
      if (!glyph || id === undefined) continue;
      x += this.#kern.get(previous + 256 * id) ?? 0;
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
        font: 0,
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
  number(right: number, y: number, n: number | string) {
    this.text(right - this.width(String(n)), y, String(n));
  }
  wrap(x: number, y: number, width: number, rows: number, text: string, ink = WHITE) {
    let line = "";
    for (const word of text.split(/\s+/)) {
      const next = line ? `${line} ${word}` : word;
      if (line && this.width(next) > width) {
        this.text(x, y, line, width, ink);
        y += 12;
        if (--rows === 0) return;
        line = word;
      } else line = next;
    }
    this.text(x, y, line, width, ink);
  }
  cursor(x: number, y: number) {
    for (const d of this.#arrow) this.dot(x + d.x, y + d.y - 3, d.colour);
  }
  icon(path: string | undefined, x: number, y: number, scale = 1) {
    if (!path || !this.rom.paths.has(path)) return;
    let dots = this.#sprites.get(path);
    if (!dots) {
      dots = sprite(this.rom.file(path));
      this.#sprites.set(path, dots);
    }
    for (const d of dots) this.dot(x + Math.round(d.x * scale), y + Math.round(d.y * scale), d.colour);
  }
  list(x: number, y: number, w: number, labels: string[], selected: number, title?: string, step = 14) {
    this.window(x, y, w, Math.ceil((labels.length * step + 6 + (title ? 25 : 0)) / 8) * 8);
    if (title) {
      this.text(x + 12, y + 5, title, w - 17);
      this.rect(x + 2, y + 22, w - 4, 1, WHITE);
      y += 23;
    }
    labels.forEach((text, i) => {
      this.text(x + 12, y + 5 + i * step, text, w - 16);
    });
    if (selected >= 0) this.cursor(x - 4, y + 5 + step * selected);
  }
}
