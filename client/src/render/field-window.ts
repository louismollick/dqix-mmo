import type { Rom } from "@dqix/rom/rom";
import { member, strings } from "@dqix/rom/strings";
import type { FieldWindow } from "@dqix/wire/facts";
import type { NativeList } from "@dqix/wire/picture";
import { border, letter, Tiles } from "@dqix/wire/tiles";
import { type GameFont, ROWS } from "./fonts.ts";
import { Region } from "./memory.ts";
import { Panel } from "./panel.ts";
import { Canvas, type LocalCanvas } from "./speech-flat.ts";

const rows = [132, 145, 165] as const;
// The party rows are centred below the heading in an integral number of tiles.
function partyTop(n: number) {
  const height = Math.max(40, 16 * (n + 1));
  return 69 + Math.ceil((height - 13 * n) / 2);
}
export class FieldWindowArt {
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

  private origin(language: number) {
    const read = this.messages(language);
    const longest = Math.max(
      ...[4001, 4002, 4003, 4004, 4005, 4006, 4008, 4009].map((id) => this.panel.width(read(id))),
    );
    return 8 + ((longest + 24) & ~7);
  }
  private rows(v: FieldWindow) {
    if ("members" in v) {
      const x = this.origin(v.language) - 5;
      return v.members.map((m, i) => ({ x, y: partyTop(v.members.length) + 13 * i, text: m.name }));
    }
    const message = this.messages(v.language);
    return rows.map((y, i) => ({ x: 4, y, text: message(4600 + i) }));
  }
  list(v: FieldWindow): NativeList | undefined {
    if (!v.input || !v.arrow) return;
    const entries = this.rows(v);
    const n = entries.length;
    return {
      ...v.input,
      drawn: v.arrow.row,
      second: false,
      pick: true,
      paged: false,
      rows: entries.map(({ x, y }, i) => [x, y, (i + n - 1) % n, (i + 1) % n, -1, -1]),
      touch: entries.map(({ x, y, text }) => [x + 16, y + 3, this.panel.width(text) + 1, 12]),
    };
  }
  show(v: FieldWindow, movingTo?: number) {
    // All balances are known. Follow the locally moving cursor immediately.
    if ("members" in v && movingTo !== undefined && v.input) {
      const selected = this.rows(v).findIndex((row) => row.y === movingTo);
      if (selected >= 0) v = { ...v, selected };
    }
    const key =
      "members" in v
        ? JSON.stringify([v.language, v.members, v.selected, v.inactive])
        : [v.language, v.music, v.effects].join();
    const cursor = v.arrow ? v.arrow.phase * 4 + v.arrow.row : -1;
    if (!this.page || key !== this.key) {
      this.key = key;
      this.page = this.draw(v);
      this.shown = undefined;
    }
    if (!this.shown || cursor !== this.cursor) {
      this.cursor = cursor;
      const at = v.arrow && this.rows(v)[v.arrow.row];
      this.shown = {
        background: undefined,
        window: this.page,
        sprites: v.arrow && at ? [{ list: Uint16Array.of(at.y, 0x4000 + at.x, v.arrow.phase * 4) }] : [],
      };
    }
    return this.shown;
  }
  private draw(v: FieldWindow) {
    const sheet = new Region(0x10000);
    const canvas = new Canvas(this.tiles, sheet, (x, y) => y * 128 + x * 4);
    // BG2 is shared with the inactive menu. Only replace these windows.
    const frame = (x: number, y: number, width: number, height: number, joined = false) => {
      for (let j = y; j < y + height; j += 8)
        for (let i = x; i < x + width; i += 8) {
          const index = j * 4 + i / 8;
          sheet.halves[0x7800 + index] = index;
        }
      if (joined) canvas.brush(x, y, border(8));
      canvas.frame({ x, y, width, height });
      canvas.fill(x + 1, y + 16, width - 2, 1, 15);
    };
    const message = this.messages(v.language);
    const print = (id: number | string, x: number, y: number, ink = 15) => {
      this.panel.layout(typeof id === "string" ? id : message(id), (glyph, left) => {
        const shape = this.font.glyphs[glyph];
        if (shape) canvas.brush(x + left - shape.left, y, letter(0, glyph, ink), shape.width, ROWS);
      });
    };
    if ("members" in v) {
      const x = this.origin(v.language);
      const n = v.members.length;
      const y = (10 + 2 * n + Number(n === 1)) * 8;
      frame(x, 64, 72, y - 64, true);
      print(4100, x + 11, 67);
      v.members.forEach(({ name, hp, hpMax }, i) => {
        const ratio = hpMax ? hp / hpMax : 0;
        print(
          name,
          x + 11,
          partyTop(n) + 3 + 13 * i,
          ratio <= 0 ? 9 : ratio <= 0.08 ? 11 : ratio <= 0.25 ? 13 : 15,
        );
      });
      if (v.inactive)
        for (let i = 0; i < 4; i++)
          canvas.brush(x - 3 + 8 * (i & 1), partyTop(n) + 13 * v.selected + 8 * (i >> 1), border(16 + i));
      const title = this.panel.width(message(4101));
      const width = (title + 23) & ~7;
      frame(x, y, width, 32);
      print(4101, x + ((width - title + 1) >> 1), y + 3);
      const value = String(v.members[v.selected]?.points ?? 0);
      print(value, x + 63 - this.panel.width(value), y + 18);
      return sheet;
    }
    const { music, effects } = v;
    frame(8, 112, 240, 72, true);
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
    canvas.fill(86, 128, 1, 36, 15);
    canvas.fill(9, 164, 238, 1, 15);
    return sheet;
  }
}
