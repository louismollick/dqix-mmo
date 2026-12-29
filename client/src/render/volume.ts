import type { Rom } from "@dqix/rom/rom";
import { member, strings } from "@dqix/rom/strings";
import type { Volume } from "@dqix/wire/facts";
import type { NativeList } from "@dqix/wire/picture";
import { border, letter, Tiles } from "@dqix/wire/tiles";
import { type GameFont, ROWS } from "./fonts.ts";
import { Region } from "./memory.ts";
import { Panel } from "./panel.ts";
import { Canvas, type LocalCanvas } from "./speech-flat.ts";

// Only predict the highlighted number. The same press still goes to the game,
// which applies the actual volume and can reject or supersede the selection.
export class VolumeSelection {
  private pending: { number: number; key: "music" | "effects"; level: number; since?: number } | undefined;

  press(v: Volume, buttons: number, number: number) {
    if (this.pending || !v.input || v.input.cursor !== v.arrow?.row || (buttons !== 16 && buttons !== 32))
      return;
    const key = v.input.cursor === 0 ? "music" : v.input.cursor === 1 ? "effects" : undefined;
    if (!key) return;
    const level = v[key] + (buttons === 16 ? 1 : -1);
    if (level < 1 || level > 5) return;
    this.pending = { number, key, level };
    return { ...v, [key]: level };
  }

  show(v: Volume | undefined, input: number, frame: number) {
    const p = this.pending;
    if (!p) return v;
    // The game can acknowledge a press one tick before sampling the button.
    if (input >= p.number) p.since ??= frame;
    if (
      v?.input &&
      v[p.key] !== p.level &&
      input <= p.number &&
      (p.since === undefined || frame - p.since < 2)
    )
      return { ...v, [p.key]: p.level };
    this.pending = undefined;
    return v;
  }
}

const rows = [132, 145, 165] as const;
export class VolumeWindow {
  private panel;
  private tiles;
  private language = 0;
  private read?: (id: number) => string;
  private key = "";
  private page?: Region;
  private shown: LocalCanvas | undefined;
  private cursor = -1;
  constructor(
    private rom: Rom,
    private font: GameFont,
  ) {
    this.panel = new Panel(rom, font);
    this.tiles = new Tiles(rom);
  }
  private messages(language: number) {
    if (!this.read || this.language !== language) {
      this.language = language;
      this.read = strings(member(this.rom, "data/bin/menu/str_tm.gp2", [3, 2, 0, 4, 1], language));
    }
    return this.read;
  }
  list({ language, input, arrow }: Volume): NativeList | undefined {
    if (!input || !arrow) return;
    const message = this.messages(language);
    return {
      ...input,
      drawn: arrow.row,
      second: false,
      pick: true,
      paged: false,
      rows: rows.map((y, i) => [4, y, (i + 2) % 3, (i + 1) % 3, -1, -1]),
      touch: rows.map((y, i) => [20, y + 3, this.panel.width(message(4600 + i)) + 1, 12]),
    };
  }
  show(v: Volume) {
    const key = [v.language, v.music, v.effects].join();
    const cursor = v.arrow ? v.arrow.phase * 3 + v.arrow.row : -1;
    if (!this.page || key !== this.key) {
      this.key = key;
      this.page = this.draw(v);
      this.shown = undefined;
    }
    if (!this.shown || cursor !== this.cursor) {
      this.cursor = cursor;
      this.shown = {
        background: undefined,
        window: this.page,
        sprites: v.arrow ? [{ list: Uint16Array.of(rows[v.arrow.row] ?? 0, 0x4004, v.arrow.phase * 4) }] : [],
      };
    }
    return this.shown;
  }
  private draw({ language, music, effects }: Volume) {
    const sheet = new Region(0x10000);
    // BG2 is shared with the inactive menu. Only replace this window.
    for (let y = 14; y < 23; y++)
      for (let x = 1; x < 31; x++) {
        const index = y * 32 + x;
        sheet.halves[0x7800 + index] = index;
      }
    const canvas = new Canvas(this.tiles, sheet, (x, y) => y * 128 + x * 4);
    const message = this.messages(language);
    const print = (id: number, x: number, y: number, ink = 15) => {
      this.panel.layout(message(id), (glyph, left) => {
        const shape = this.font.glyphs[glyph];
        if (shape) canvas.brush(x + left - shape.left, y, letter(0, glyph, ink), shape.width, ROWS);
      });
    };
    // The top left corner overlaps the parent menu's left edge.
    canvas.brush(8, 112, border(8));
    canvas.frame({ x: 8, y: 112, width: 240, height: 72 });
    print(4006, (257 - this.panel.width(message(4006))) >> 1, 116);
    rows.forEach((y, i) => {
      print(4600 + i, 20, y + 3);
    });
    [music, effects].forEach((level, i) => {
      const y = 135 + i * 13;
      print(4603, 98, y, 3);
      for (let j = 0; j < 5; j++) print(4604 + j, 133 + 16 * j, y, level === j + 1 ? 5 : 15);
      print(4609, 214, y, 3);
      print(4610, 128 + 16 * (level - 1), y + 1);
    });
    canvas.fill(9, 128, 238, 1, 15);
    canvas.fill(86, 128, 1, 36, 15);
    canvas.fill(9, 164, 238, 1, 15);
    return sheet;
  }
}
