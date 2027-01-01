import type { Rom } from "@dqix/rom/rom";
import type { Dialogue } from "@dqix/wire/facts";
import { border, letter, rectangle, stamp, Tiles } from "@dqix/wire/tiles";
import type { SpeechFont } from "../game/dialogue.ts";
import type { GameFont } from "./fonts.ts";
import { Region } from "./memory.ts";

type Rect = { x: number; y: number; width: number; height: number };
type Sprite = { list: Uint16Array; sheet?: Region; ink?: number };

function mask(sheet: Region, { x, y, width, height }: Rect, top: number, bottom: number) {
  const left = x >> 3,
    right = (x + width) >> 3,
    first = y >> 3,
    last = (y + height) >> 3;
  for (let row = first; row <= last; row++) {
    const at = 0x7800 + row * 32;
    const edge = row === first ? top : row === last ? bottom : 9;
    sheet.halves[at + left] = edge;
    sheet.halves.fill(edge === 9 || edge >= 17 ? 1 : edge + 1, at + left + 1, at + right);
    sheet.halves[at + right] = edge + (edge === 9 || edge >= 17 ? 1 : 2);
  }
}

// A text plane and the four pieces of a service panel use the same
// eight frame tiles. Keep the final writer so enlarged letters stay sharp.
export class Canvas {
  constructor(
    private tiles: Tiles,
    private sheet: Region,
    private address: (x: number, y: number) => number,
  ) {}
  brush(x: number, y: number, brush: number, width = 8, height = 8) {
    for (let j = y & ~7; j < y + height; j += 8)
      for (let i = x & ~7; i < x + width; i += 8) {
        const offset = this.address(i, j);
        const writers = this.sheet.tiles.get(offset) ?? new Uint32Array(64);
        const bytes = this.sheet.bytes.subarray(offset, offset + 32);
        bytes.set(this.tiles.draw({ fill: 0, stamps: [stamp(brush, x - i, y - j)] }, bytes, writers));
        this.sheet.tiles.set(offset, writers);
      }
  }
  fill(x: number, y: number, width: number, height: number, colour: number) {
    for (let j = y & ~7; j < y + height; j += 8)
      for (let i = x & ~7; i < x + width; i += 8) {
        const at = this.address(i, j);
        const bytes = this.sheet.bytes.subarray(at, at + 32);
        bytes.set(
          this.tiles.draw({ fill: 0, stamps: [rectangle(colour, x - i, y - j, width, height)] }, bytes),
        );
      }
  }
  frame({ x, y, width, height }: Rect) {
    const right = x + width - 8,
      bottom = y + height - 8;
    for (let i = x + 8; i < right; i += 8) {
      this.brush(i, y, border(1));
      this.brush(i, bottom, border(6));
    }
    for (let j = y + 8; j < bottom; j += 8) {
      this.brush(x, j, border(3));
      this.brush(right, j, border(4));
    }
    this.brush(x, y, border(0));
    this.brush(right, y, border(2));
    this.brush(x, bottom, border(5));
    this.brush(right, bottom, border(7));
  }
}

export type LocalCanvas = {
  background: Region | undefined;
  palette?: Uint16Array;
  window?: Region;
  popup?: Region;
  layer?: 0 | 1;
  sprites: Sprite[];
};

export class SpeechCanvas {
  readonly sprites: Sprite[] = [];
  readonly background: Region | undefined;
  constructor(
    rom: Rom,
    face: SpeechFont,
    font: GameFont,
    d: Dialogue,
    turning: boolean,
    tiledChoice: boolean,
  ) {
    const tiles = new Tiles(rom);
    const p = d.prompt ?? d.leaving;
    // Native service sprites are a fixed two-row panel. Field offers use
    // the same variable-height text plane as scripted questions instead.
    const service = p?.service && !tiledChoice;
    const question = p && face.question(p, d.page.speaker);
    const glyph = (canvas: Canvas, x: number, y: number, g: number, colour: number) => {
      const shape = font.glyphs[g];
      if (shape?.width) canvas.brush(x, y, letter(1, g, colour), shape.width, 16);
    };
    const labels = (canvas: Canvas, x: number, y: number) => {
      question?.lines.forEach((line, i) => {
        for (const l of line.letters)
          if (l)
            glyph(
              canvas,
              x + 12 + l.x - (font.glyphs[l.glyph]?.left ?? 0),
              y + 8 + 16 * i,
              l.glyph,
              service ? (i === p.cursor ? 9 : 11) : 15,
            );
      });
    };
    if (d.layer === "background" || tiledChoice) {
      const bg = new Region(0x10000);
      this.background = bg;
      // The usual map starts 64 pixels down. Longer lists reach above it.
      const first = question ? Math.min(256, (question.y >> 3) * 32) : 256;
      for (let i = first; i < 768; i++) bg.halves[0x7c00 + i] = i;
      const canvas = new Canvas(tiles, bg, (x, y) => 0x8000 + y * 128 + x * 4);
      if (d.layer === "background") {
        const body = { x: 2, y: 116, width: 252, height: 74 };
        canvas.frame(body);
        mask(bg, body, 6, 11);
        if (d.page.speaker) {
          const { width, letters } = face.heading(d.page.speaker);
          const name = { x: 2, y: 97, width, height: 22 };
          for (const letter of letters) glyph(canvas, letter.x, 102, letter.glyph, 15);
          canvas.frame(name);
          mask(bg, name, 6, 17);
        }
      }
      if (question && !service && d.questionPhase !== "opening") {
        // The mask starts two pixels into a tile. Keep the labels and
        // cursor at their input coordinates even for unaligned service rows.
        const { x, y, height } = question;
        const left = (x & ~7) + 2;
        const rect = { x: left, y, width: 254 - left, height };
        if (d.questionPhase !== "frame") labels(canvas, x, y);
        canvas.frame(rect);
        // Only a tiled message shares its top edge with the choice mask.
        mask(bg, rect, 14, d.layer === "background" && y + height === 116 ? 19 : 11);
      }
      if (d.layer === "background" && d.more && !turning) {
        for (let i = 0; i < 4; i++) {
          const y = 182 + i;
          for (const x of [120, 128]) {
            const at = 0x8000 + (y & ~7) * 128 + x * 4;
            const bytes = bg.bytes.subarray(at, at + 32);
            const left = 125 + i - x;
            if (left < 8 && left + 7 - 2 * i > 0)
              bytes.set(tiles.draw({ fill: 0, stamps: [rectangle(15, left, y & 7, 7 - 2 * i, 1)] }, bytes));
          }
        }
      }
    }
    if (!p || !question) return;
    const { x, y, width } = question;
    const phase = d.cursorPhase ?? (tiledChoice && !d.questionPhase ? 0 : undefined);
    if (phase !== undefined) {
      this.sprites.push({ list: Uint16Array.of(y + 6 + 16 * p.cursor, 0x4000 + x - 4, phase * 4) });
    }
    if (service && d.questionPhase !== "opening") {
      const sheet = new Region(52 * 32);
      const canvas = new Canvas(tiles, sheet, (x, y) => {
        const col = x >> 3,
          row = y >> 3;
        return 32 * (x < 32 ? row * 4 + col : 24 + row * 2 + col - 4);
      });
      labels(canvas, 0, 0);
      canvas.frame({ x: 0, y: 0, width, height: 44 });
      // Four overlapping translucent squares behind the border.
      for (let j = 0; j < 28; j++)
        for (let i = 0; i < 28; i += 2)
          sheet.bytes[36 * 32 + (j >> 3) * 128 + (i >> 3) * 32 + (j & 7) * 4 + ((i & 7) >> 1)] = 17;
      const add = (a: number, b: number, tile: number) =>
        this.sprites.push({ list: Uint16Array.of(a, b, 0xe000 + tile), sheet });
      add(y, 0x8000 + x, 0);
      add(0x4000 + y + 32, 0x8000 + x, 16);
      add(0x8000 + y, 0x8000 + x + 32, 24);
      add(y + 32, 0x4000 + x + 32, 32);
      for (const top of [y + 2, y + 14])
        for (const left of [x + 2, x + width - 30]) add(0x400 + top, 0x8000 + left, 36);
    }
  }
}
