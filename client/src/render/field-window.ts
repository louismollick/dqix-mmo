import { type Rom, view } from "@dqix/rom/rom";
import { labels, member, string, strings } from "@dqix/rom/strings";
import type {
  ColourChoice,
  FieldWindow,
  MapDetail,
  PartyTricks,
  RecordStats,
  RecordsMenu,
  SkillPanel,
} from "@dqix/wire/facts";
import type { NativeList, Scene } from "@dqix/wire/picture";
import { border, letter, smallLetter, Tiles } from "@dqix/wire/tiles";
import { SPRITE_HEIGHTS, SPRITE_WIDTHS } from "./flat.ts";
import { type GameFont, ROWS } from "./fonts.ts";
import { Region } from "./memory.ts";
import { Panel, pac } from "./panel.ts";
import { Canvas, type LocalCanvas } from "./speech-flat.ts";

// This menu has no server pick offer. Only preview movement between visible
// rows. Confirm, scrolling and held repeats go through the original input.
export function recordRows(v: RecordsMenu, scene: Scene): NativeList | undefined {
  // The commentary stays visible after it releases input. The worker gives
  // active dialogue first refusal on each press.
  if (scene.list || scene.dialogue?.prompt || !v.arrow || v.inactive) return scene.list;
  return {
    revision: `records-${v.records.join("-")}`,
    drawn: v.arrow.row,
    cursor: v.highlight,
    second: false,
    pick: false,
    paged: false,
    rows: v.records.map((_, i) => [4, 7 + 16 * i, i - 1, i + 1 < v.records.length ? i + 1 : -1, -1, -1]),
  };
}

// Button strips and cursor frames share the original localized sprite sheet.
function recordsMenu(v: RecordsMenu, movingTo?: number): LocalCanvas {
  const highlight = movingTo === undefined ? v.highlight : (movingTo - 7) / 16;
  const sprites: LocalCanvas["sprites"] = [];
  function add(y: number, x: number, tile: number) {
    sprites.push({ list: Uint16Array.of(y, x, tile) });
  }
  v.records.forEach((id, row) => {
    const y = 8 + 16 * row;
    const colour = row === highlight ? 2 : v.inactive ? 3 : 1;
    const first = (colour << 12) + 0x400 + (id ? 36 + (id - 1) * 34 : 0);
    if (!id) {
      add(y, 0x4000 + 136, first);
      // The first button is packed from the right, with an overlapping end cap.
      for (let i = 0; i < 4; i++) add(0x4000 + y, 0x8000 + Math.min(104, 112 - 32 * i), first + 4 + 8 * i);
    } else {
      for (let i = 0; i < 4; i++) add(0x4000 + y, 0x8000 + 16 + 32 * i, first + 8 * i);
      add(0x8000 + y, 144, first + 32);
    }
  });
  if (v.above) add(0x4001, 70, 0x554c);
  if (v.below) add(0x4068, 70, 0x554e);
  // The localized footer has a short second piece in three languages.
  if (v.language === 3 || v.language === 4) {
    const wide = v.language === 4;
    add(98 + (wide ? 0 : 0x8000), 232 + (wide ? 0x4000 : 0), 0x6550);
    add(0x4062, 0x8000 + 200, 0x6550 + (wide ? 4 : 2));
  } else {
    add(0x4062, 0x8000 + 200, 0x6550);
    if (v.language === 2) add(0x8062, 232, 0x6558);
  }
  if (v.arrow) add(7 + 16 * v.arrow.row, 0x4004, 0x4134 + 4 * v.arrow.phase);
  return { background: undefined, sprites };
}

// NCER cell entries give sprite shapes, palette banks and tile offsets.
// Their offsets are relative to the end of the cell table.
function cellParts(data: DataView, id: number) {
  const cell = 128 + id * 8;
  const start = 128 + 8 * data.getUint16(104, true) + data.getUint32(cell + 4, true);
  return Array.from({ length: data.getUint16(cell, true) }, (_, i) => {
    const at = start + i * 6;
    return [data.getUint16(at, true), data.getUint16(at + 2, true), data.getUint16(at + 4, true)] as const;
  });
}

const trickRows = [32, 56, 80, 104, 120, 136, 152, 172];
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
  private allocation: ((id: number) => string) | undefined;
  private level = "";
  private key = "";
  private page?: LocalCanvas;
  private shown: LocalCanvas | undefined;
  private cursor = -1;
  vocationX = 0;
  constructor(
    private rom: Rom,
    private font: GameFont,
    private battle = false,
  ) {
    this.panel = new Panel(rom, font);
    this.tiles = new Tiles(rom);
  }
  private entries?: LocalCanvas;
  private entryKey = "";
  skillPanel(v: SkillPanel) {
    const key = JSON.stringify(v);
    if (this.entries && key === this.entryKey) return this.entries;
    const background = new Region(0x8000);
    const art = pac(this.rom.file("data/ani/bg_skn.pac"))[0];
    if (!art) throw Error("Missing skill panel");
    background.bytes.set(art.subarray(16));
    for (let i = 0; i < 768; i++) background.halves[0x3c00 + i] = i | (v.member << 12);
    const canvas = new Canvas(this.tiles, background, (x, y) => y * 128 + x * 4);
    const print = (s: string, x: number, y: number, colour: number) =>
      this.panel.layout(s, (glyph, left) => {
        const shape = this.font.glyphs[glyph];
        if (shape) canvas.brush(x + left - shape.left, y, letter(0, glyph, colour), shape.width, ROWS);
      });
    const caption = labels(
      member(this.rom, "data/bin/str_sklc.gp2", [3, 2, 0, 4, 1], v.language),
      24,
    )(v.skill);
    print(caption, (257 - this.panel.width(caption)) >> 1, 12, 15);

    const bytes = member(this.rom, "data/prm/sklname.gp2", [1, 0, 3, 2, 4], v.language);
    const data = view(bytes);
    const pool = data.getUint32(4, true);
    const rows = [];
    // The skill-name script stores a name, icon flag, skill and cost per entry.
    for (let at = 32; at + 32 <= pool; at += 32) {
      if (data.getUint32(at + 20, true) !== v.skill) continue;
      const name = string(bytes, pool + data.getUint32(at + 12, true))
        .replace(/\[[a-z]+\]/g, "")
        .replace(/<Cap>(<.\w>|.)/g, (_, s: string) => s.toUpperCase());
      if (!data.getUint32(at + 24, true)) continue;
      rows.push({ name, icon: data.getUint32(at + 28, true), cost: data.getUint32(at + 24, true) });
    }
    const sprites: LocalCanvas["sprites"] = [];
    rows
      .sort((a, b) => a.cost - b.cost)
      .slice(0, 10)
      .forEach(({ name, icon, cost }, i) => {
        const y = 30 + 15 * i;
        const ink = v.points >= cost ? 15 : 3;
        print(String(cost), 35 - this.panel.width(String(cost)), y, ink);
        print(name, 46, y, ink);
        if (icon && v.icon !== undefined)
          sprites.push({
            list: Uint16Array.of(
              y - 2,
              0x4000 + 45 + this.panel.width(name),
              (ink === 15 ? 0x1000 : 0x2000) + v.icon * 4,
            ),
          });
      });
    this.entryKey = key;
    this.entries = { background, sprites, layer: 0 };
    return this.entries;
  }
  recordStats(v: RecordStats): LocalCanvas {
    const key = JSON.stringify(v);
    if (this.entries && key === this.entryKey) return this.entries;
    const background = new Region(0x10000);
    const art = member(this.rom, "data/ani/bg_jrs.gp2", [4, 3, 0, 2, 1], v.language);
    background.bytes.set(art.subarray(96, 96 + 0x3000));
    background.bytes.set(art.subarray(13088, 13088 + 0x600), 0x7000);
    for (let i = 0; i < 0x3000; i += 32)
      if (!background.emptyTile(i)) background.art.set(i, { sheet: `records-${v.language}`, offset: i });
    const d = v.details;
    if (d) {
      const read = strings(member(this.rom, "data/bin/menu/str_jr.gp2", [2, 1, 3, 0, 4], v.language));
      const print = (s: string, x: number, y: number, ink = 15) =>
        this.panel.layout(
          s,
          (glyph, left) => {
            const shape = this.font.glyphs[glyph];
            if (shape) canvas.brush(x + left - shape.left, y, letter(0, glyph, ink), shape.width, ROWS);
          },
          true,
        );
      const canvas = new Canvas(
        this.tiles,
        background,
        (x, y) => 0x8000 + 32 * ((background.halves[0x3c00 + (y >> 3) * 32 + (x >> 3)] ?? 0) & 1023),
      );
      const box = (x: number, y: number, w: number, h: number, tile: number, bank = 0) => {
        for (let j = 0; j < h; j++)
          for (let i = 0; i < w; i++)
            background.halves[0x3c00 + (y + j) * 32 + x + i] = (bank << 12) + tile + j * w + i;
      };
      box(7, 7, 5, 2, 1);
      box(7, 12, 5, 2, 11);
      box(2, 0, 30, 3, 21);
      box(13, 3, 18, 11, 111);
      box(1, 15, 22, 8, 309, 1);
      box(27, 15, 3, 8, 485, 1);
      const title =
        d.title < 700
          ? strings(
              member(
                this.rom,
                `data/bin/ttlname${+d.female}.gp2`,
                d.female ? [2, 3, 1, 4, 0] : [1, 2, 4, 0, 3],
                v.language,
              ),
            )(d.title)
          : labels(member(this.rom, "data/bin/profstr.gp2", [4, 3, 0, 2, 1], v.language))(20000 + d.title);
      const heading = read(100)
        .replace(
          /<IF_VOWEL_FR_TARGET>(.*?)<ELSE_CONSONANT_FR_TARGET>(.*?)<ENDIF_VOWEL_FR_TARGET>/g,
          /^(?:[aeiouhy]|<.[aeiouy]>)/i.test(d.hero) ? "$1" : "$2",
        )
        .replace(
          /<IF_TARGET_M>(.*?)<IF_TARGET_F>(.*?)<IF_TARGET_N>.*?<ENDIF_TARGET_MFN>/g,
          d.female ? "$2" : "$1",
        )
        .replace("<TARGET>", () => d.hero)
        .replace("<str_1>", () => title)
        .replace(/<Cap>(.)/g, (_, s: string) => s.toUpperCase());
      // Long titles share the same 24-pixel strip on two lines.
      const lines = [""];
      for (const word of heading.split(" ")) {
        const last = lines.at(-1);
        const line = last ? `${last} ${word}` : word;
        if (last && this.panel.width(line) > 238) lines.push(word);
        else lines[lines.length - 1] = line;
      }
      lines.forEach((s, i) => {
        print(s, 17, lines.length === 1 ? 7 : 2 + 10 * i);
      });
      const number = (n: number) => String(n).padStart(2, "0");
      d.times.forEach((time, i) => {
        const hours = number(Math.floor(time / 60)),
          minutes = number(time % 60),
          y = 58 + 40 * i;
        print(hours, 77 - this.panel.width(hours), y, 14);
        print(":", 79, y, 14);
        print(minutes, 93 - this.panel.width(minutes), y, 14);
      });
      let y = 31;
      d.counts.forEach((value, i) => {
        if (value === null) return;
        print(read(120 + i).split("<val_")[0] ?? "", 106, y, 14);
        print(String(value), 243 - this.panel.width(String(value)), y, 14);
        y += 14;
      });
      d.completion.forEach((value, i) => {
        const y = 124 + 15 * i;
        print(read(130 + i), 12, y);
        const text = read(140 + i).replace(/<val_\d>/, String(value));
        print(text, 241 - this.panel.width(text), y);
      });
    }
    this.entryKey = key;
    this.entries = { background, window: background, sprites: [], layer: 1 };
    return this.entries;
  }
  mapDetail(v: MapDetail): LocalCanvas {
    const key = JSON.stringify(v);
    if (this.entries && key === this.entryKey) return this.entries;
    const asset = member(this.rom, "data/ani/tmuo.gp2", [3, 2, 0, 4, 1], v.language);
    const data = view(asset);
    const sheet = new Region(0x3000);
    sheet.bytes.set(asset.subarray(768, 768 + sheet.size));
    // Keep the unprinted tiles so labels baked into the artwork stay sharp.
    const base = sheet.words.slice();
    for (let i = 0; i < sheet.size; i += 32)
      if (!sheet.emptyTile(i))
        sheet.art.set(i, { sheet: `map-${v.language}`, offset: i, base: base.subarray(i / 4, i / 4 + 8) });
    const sprites: LocalCanvas["sprites"] = [];
    // The local cell table supplies sprite shapes, palettes and tile offsets.
    const group = (id: number, x: number, y: number) => {
      const offsets = new Map<number, number>();
      for (const [a, b, c] of cellParts(data, id)) {
        sprites.push({ sheet, list: Uint16Array.of(a + y, b + x, c | 1024) });
        const w = SPRITE_WIDTHS[(a >> 14) as 0][(b >> 14) as 0];
        const h = SPRITE_HEIGHTS[(a >> 14) as 0][(b >> 14) as 0];
        for (let j = 0; j < h; j += 8)
          for (let k = 0; k < w; k += 8)
            offsets.set(((a & 255) + j) * 256 + (b & 511) + k, (c & 1023) * 32 + (j * w) / 2 + k * 4);
      }
      const canvas = new Canvas(this.tiles, sheet, (x, y) => offsets.get(y * 256 + x) ?? sheet.size);
      return (text: string, x: number, y: number) =>
        this.panel.layout(
          text,
          (glyph, left) => {
            const shape = this.font.glyphs[glyph];
            if (shape) canvas.brush(x + left - shape.left, y, letter(0, glyph, 15), shape.width, ROWS);
          },
          true,
        );
    };
    const title = group(0, v.wireless ? 19 : 5, 5);
    title(v.level, title(v.name, 6, 2) + 9, 2);
    const treasure = group(1, 106, 130);
    v.treasure.forEach(({ name, rate }, i) => {
      treasure(name, 10, 16 + i * 13);
      treasure(
        rate,
        rate.length === 1 ? 125 : rate.length === 2 ? 120 : 116,
        (rate.length === 1 ? 15 : 16) + i * 13,
      );
    });
    if (v.turns !== undefined) group(2, 5, v.wireless ? 41 : 30)(v.turns, v.language >= 4 ? 184 : 176, 6);
    const by = group(3, 0, 129);
    by(v.discovered, 96 - this.panel.width(v.discovered), 20);
    by(v.cleared, 96 - this.panel.width(v.cleared), 44);
    this.entryKey = key;
    this.entries = { background: undefined, sprites };
    return this.entries;
  }
  private messages(language: number) {
    if (!this.read || this.language !== language) {
      this.language = language;
      this.allocation = undefined;
      this.level = strings(member(this.rom, "data/bin/strstd.gp2", [4, 3, 0, 2, 1], language))(1011);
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
  skillMessages(language: number) {
    this.messages(language);
    this.allocation ??= strings(member(this.rom, "data/bin/menu/str_su.gp2", [2, 1, 3, 0, 4], language));
    return this.allocation;
  }
  private colourChoice(v: ColourChoice): LocalCanvas {
    const sprites: LocalCanvas["sprites"] = [];
    const art = view(member(this.rom, "data/ani/obj_tm.gp2", [4, 3, 0, 2, 1], v.language));
    function group(id: number, x: number, y: number, ink?: number) {
      for (const [a, b, c] of cellParts(art, id)) {
        const list = Uint16Array.of((a & ~255) | ((a + y) & 255), (b & ~511) | ((b + x) & 511), c);
        sprites.push({ list, ...(ink !== undefined && { ink }) });
      }
    }
    group(17, 40 + 32 * (v.frame % 4), 32 + 32 * (v.frame >> 2));
    for (let i = 0; i < 16; i++) group(22 + i, 40 + 32 * (i % 4), 32 + 32 * (i >> 2));
    const ink = view(this.rom.file("data/bin/percol.bin")).getUint16(36 + 76 * v.colour + 15 * 4, true);
    group(20, 184, 112, ink);
    if (v.opening) return { background: undefined, sprites };
    const popup = new Region(0x10000);
    const canvas = new Canvas(this.tiles, popup, (x, y) => 0x8000 + y * 128 + x * 4);
    const box = (x: number, y: number, n: number) => {
      for (let j = y; j < y + n; j++)
        for (let i = x; i < x + n; i++) {
          const tile = j * 32 + i;
          popup.halves[0x7c00 + tile] = tile;
        }
      canvas.frame({ x: x * 8, y: y * 8, width: n * 8, height: n * 8 });
    };
    box(4, 3, 17);
    box(21, 11, 9);
    canvas.fill(169, 104, 70, 1, 15);
    const read = this.messages(v.language);
    const centred = (s: string, y: number) => {
      const x = 169 + ((73 - this.panel.width(s)) >> 1);
      this.panel.layout(
        s,
        (glyph, left) => {
          const shape = this.font.glyphs[glyph];
          if (shape) canvas.brush(x + left - shape.left, y, letter(0, glyph, 15), shape.width, ROWS);
        },
        true,
      );
    };
    centred(read(4400), 92);
    centred(read(4401 + v.colour), 146);
    return { background: undefined, sprites, popup };
  }
  private rows(v: Exclude<FieldWindow, RecordsMenu>) {
    if ("tricks" in v) {
      const read = this.messages(v.language);
      if (v.choices)
        return v.choices.ids.map((id, i) => ({
          x: 28 + 104 * (i % 2),
          y: 12 + 16 * (i >> 1),
          text: read(0x119d + id),
        }));
      return trickRows.map((y, i) => ({
        x: 35,
        y,
        text: read(i === 7 ? 0x11fa : 0x119d + (v.tricks[i] ?? 0)),
      }));
    }
    if ("maps" in v && v.actions === "active") return [76, 91].map((y) => ({ x: 52, y, text: "" }));
    if ("maps" in v) return Array.from({ length: 8 }, (_, i) => ({ x: 6, y: 43 + i * 13, text: "" }));
    if ("skills" in v) {
      const read = this.skillMessages(v.language);
      return [
        ...v.skills.map((s, i) => ({ x: 4, y: 18 + 13 * i, text: read(100 + s.id) })),
        {
          x: 14,
          y: 86,
          text: read(10007).split(/<[^>]*[=,]120>/)[0] ?? "",
        },
      ];
    }
    if ("members" in v) {
      const x = this.origin(v.language) - 5;
      return v.members.map((m, i) => ({ x, y: partyTop(v.members.length) + 13 * i, text: m.name }));
    }
    const message = this.messages(v.language);
    return rows.map((y, i) => ({ x: 4, y, text: message(4600 + i) }));
  }
  list(v: FieldWindow): NativeList | undefined {
    if ("records" in v || !v.input || !v.arrow) return;
    const entries = this.rows(v);
    const maps = "maps" in v && v.actions !== "active";
    const choices = "tricks" in v && !!v.choices;
    const n = maps ? v.maps.length : entries.length;
    return {
      ...v.input,
      drawn: v.arrow.row,
      second: false,
      pick: !("skills" in v),
      paged: choices || (maps && v.pages > 1),
      rows: entries.map(({ x, y }, i) => {
        if (choices) return [x, y, (i + 14) % 16, (i + 2) % 16, i % 2 ? i - 1 : -1, i % 2 ? -1 : i + 1];
        if (i >= n) return [-256, -256, i === n ? n - 1 : -1, i === n ? 0 : -1, -1, -1];
        return [x, y, n === 1 ? -1 : (i + n - 1) % n, n === 1 ? -1 : (i + 1) % n, -1, -1];
      }),
      ...(!("maps" in v) && {
        touch: entries.map(({ x, y, text }, i): [number, number, number, number] => [
          x + 16,
          y + 3,
          "tricks" in v && !choices && i < 7 ? 101 : this.panel.width(text) + 1,
          12,
        ]),
      }),
    };
  }
  private partyTricks(v: PartyTricks): LocalCanvas {
    const sprites = Array.from({ length: 4 }, (_, i) => ({
      list: Uint16Array.of(34 + 24 * i, 0x400e, 0x201c + 4 * i),
    }));
    if (v.opening) return { background: undefined, sprites };
    const window = new Region(0x10000);
    let canvas = new Canvas(this.tiles, window, (x, y) => y * 128 + x * 4);
    for (let y = 1; y < 24; y++)
      for (let x = 1; x < 20; x++) {
        if (v.choices && x >= 4 && y < 20) continue;
        const tile = y * 32 + x;
        window.halves[0x7800 + tile] = tile | (v.inactive ? 4096 : 0);
      }
    canvas.frame({ x: 8, y: 8, width: 152, height: 184 });
    for (const y of [25, 170]) canvas.fill(9, y, 150, 1, 15);
    const print = (s: string, x: number, y: number, ink = 15) =>
      this.panel.layout(
        s,
        (glyph, left) => {
          const shape = this.font.glyphs[glyph];
          if (shape) canvas.brush(x + left - shape.left, y, letter(0, glyph, ink), shape.width, ROWS);
        },
        true,
      );
    const read = this.messages(v.language);
    const title = read(0x1194);
    print(title, 8 + ((153 - this.panel.width(title)) >> 1), 13);
    const rows = this.rows(v);
    trickRows.forEach((y, i) => {
      const text = read(i === 7 ? 0x11fa : 0x119d + (v.tricks[i] ?? 0));
      if (i < 7) {
        for (const dy of [1, 15]) canvas.fill(50, y + dy, 102, 1, 3);
        for (const x of [49, 152]) canvas.fill(x, y + 2, 1, 13, 3);
      }
      print(
        text,
        51 + (v.tricks[i] === 0 ? 1 + ((100 - this.panel.width(text)) >> 1) : 0),
        y + 3,
        !v.choices && v.touched === i ? 5 : 15,
      );
      if (v.pinned === i)
        for (let k = 0; k < 4; k++) canvas.brush(37 + 8 * (k & 1), y + 8 * (k >> 1), border(16 + k));
    });
    if (!v.choices) return { background: undefined, window, sprites };
    const popup = new Region(0x10000);
    canvas = new Canvas(this.tiles, popup, (x, y) => 0x8000 + y * 128 + x * 4);
    for (let y = 1; y < 20; y++)
      for (let x = 4; x < 32; x++) {
        const tile = y * 32 + x;
        popup.halves[0x7c00 + tile] = tile;
      }
    canvas.brush(32, 8, border(12));
    canvas.frame({ x: 32, y: 8, width: 224, height: 152 });
    rows.forEach(({ text, x, y }, i) => {
      print(text, x + 16, y + 3, v.touched === i ? 5 : 15);
    });
    const page = String(v.choices.page + 1);
    print(page, 142 - this.panel.width(page), 147);
    print("/", 143, 147);
    print("2", 148, 147);
    canvas.brush(36, 149, smallLetter(15));
    canvas.brush(245, 149, smallLetter(14));
    return { background: undefined, window, popup, sprites };
  }
  show(v: FieldWindow, movingTo?: number) {
    if ("records" in v) return recordsMenu(v, movingTo);
    if ("colour" in v) {
      const key = JSON.stringify(v);
      if (!this.shown || this.key !== key) {
        this.shown = this.colourChoice(v);
        this.key = key;
      }
      return this.shown;
    }
    // All balances are known. Follow the locally moving cursor immediately.
    if ("selected" in v && movingTo !== undefined && v.input) {
      const selected = this.rows(v).findIndex((row) => row.y === movingTo);
      if (selected >= 0) v = { ...v, selected };
    }
    const { arrow, input, ...contents } = v;
    const key = JSON.stringify(contents);
    const cursor = v.arrow ? v.arrow.phase * 16 + v.arrow.row : -1;
    if (!this.page || key !== this.key) {
      this.key = key;
      this.page =
        "tricks" in v
          ? this.partyTricks(v)
          : {
              background: undefined,
              window: this.draw(v),
              ...("maps" in v && { layer: 1 as const }),
              sprites: [],
            };
      this.shown = undefined;
    }
    if (!this.shown || cursor !== this.cursor) {
      this.cursor = cursor;
      const at = v.arrow && this.rows(v)[v.arrow.row];
      this.shown = {
        ...this.page,
        sprites:
          v.arrow && at
            ? [{ list: Uint16Array.of(at.y, 0x4000 + at.x, v.arrow.phase * 4) }, ...this.page.sprites]
            : this.page.sprites,
      };
    }
    return this.shown;
  }
  private draw(v: Exclude<FieldWindow, RecordsMenu | ColourChoice | PartyTricks>) {
    const sheet = new Region(0x10000);
    const canvas = new Canvas(this.tiles, sheet, (x, y) => y * 128 + x * 4);
    // BG2 is shared with the inactive menu. Only replace these windows.
    const frame = (x: number, y: number, width: number, height: number, joined = false) => {
      for (let j = y; j < y + height; j += 8)
        for (let i = x; i < x + width; i += 8) {
          const index = j * 4 + i / 8;
          sheet.halves[0x7800 + index] = index;
        }
      // In battle the opaque window sits over the battle background.
      if (this.battle) canvas.fill(x + 2, y + 2, width - 4, height - 4, 1);
      if (joined) canvas.brush(x, y, border(8));
      canvas.frame({ x, y, width, height });
      canvas.fill(x + 1, y + 16, width - 2, 1, 15);
    };
    const message = this.messages(v.language);
    const print = (id: number | string, x: number, y: number, ink = 15, kern = false) => {
      return this.panel.layout(
        typeof id === "string" ? id : message(id),
        (glyph, left) => {
          const shape = this.font.glyphs[glyph];
          if (shape) canvas.brush(x + left - shape.left, y, letter(0, glyph, ink), shape.width, ROWS);
        },
        kern,
      );
    };
    if ("maps" in v) {
      const read = labels(member(this.rom, "data/bin/menu/tm_st.gp2", [3, 4, 1, 2, 0], v.language));
      for (const [x, y] of [
        [2, 1],
        [22, 3],
      ] as const)
        for (let j = 0; j < 2; j++)
          for (let i = 0; i < 9; i++) {
            const index = (y + j) * 32 + x + i;
            sheet.halves[0x7400 + index] = index;
          }
      print(read(4), 16, 11);
      const sort = read(v.sort === 0 ? 17 : 4 + v.sort);
      print(sort, 245 - this.panel.width(sort), 27, 14);
      for (let y = 40; y < 168; y += 8)
        for (let x = 8; x < 248; x += 8) {
          const index = y * 4 + x / 8;
          sheet.halves[0x7400 + index] = index | (v.inactive ? 4096 : 0);
        }
      canvas.frame({ x: 8, y: 40, width: 240, height: 128 });
      v.maps.forEach(({ name, level }, i) => {
        print(name, 38, 46 + i * 13, 15, false);
        print(level, 216, 46 + i * 13, 15, false);
      });
      if (v.pages > 1) {
        canvas.brush(12, 157, smallLetter(15));
        canvas.brush(237, 157, smallLetter(14));
        const page = String(v.page + 1);
        print(page, 126 - this.panel.width(page), 155);
        print("/", 127, 155);
        print(String(v.pages), 132, 155);
      }
      if (v.actions) {
        for (let y = 9; y < 14; y++)
          for (let x = 7; x < 25; x++) {
            const index = y * 32 + x;
            sheet.halves[0x7400 + index] = index;
            sheet.bytes.fill(0, index * 32, index * 32 + 32);
            sheet.tiles.delete(index * 32);
          }
        canvas.frame({ x: 56, y: 72, width: 144, height: 40 });
        print(read(7), 68, 79);
        print(read(8), 68, 94);
      }
      return sheet;
    }
    const marker = (x: number, y: number) => {
      for (let i = 0; i < 4; i++) canvas.brush(x + 2 + 8 * (i & 1), y + 8 * (i >> 1), border(16 + i));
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
          v.touched === i ? 5 : ratio <= 0 ? 9 : ratio <= 0.08 ? 11 : ratio <= 0.25 ? 13 : 15,
        );
      });
      if (v.inactive) marker(x - 5, partyTop(n) + 13 * v.selected);
      const title = this.panel.width(message(4101));
      const width = (title + 23) & ~7;
      frame(x, y, width, 32);
      print(4101, x + ((width - title + 1) >> 1), y + 3);
      const value = String(v.members[v.selected]?.points ?? 0);
      print(value, x + 63 - this.panel.width(value), y + 18);
      return sheet;
    }
    if ("skills" in v) {
      const read = this.skillMessages(v.language);
      if (v.status) {
        frame(8, 104, 120, 88);
        const { name, level, revocations, stats } = v.status;
        const caption = this.level + level;
        const width = this.panel.width(name) + 18 + this.panel.width(caption) + (revocations ? 9 : 0);
        const x = 8 + ((122 - width) >> 1);
        this.vocationX = x + this.panel.width(name) + 3;
        let at = x + print(name, x, 108) + 18;
        if (revocations) {
          const rank = read(300 + revocations);
          print(rank, at - 2, 108, revocations === 10 ? 13 : 5);
          at += 2 + this.panel.width(rank);
        }
        print(caption, at, 108, 15, true);
        for (let i = 0; i < 5; i++) {
          const y = 125 + 13 * i;
          print(read(400 + i), 14, y);
          if (i < 2) {
            const current = String(stats[2 * i]);
            print(current, 92 - this.panel.width(current), y);
            print("/", 92, y);
          }
          const value = String(stats[i < 2 ? 2 * i + 1 : i + 2]);
          print(value, 111 - this.panel.width(value), y);
        }
      }
      const title = read(10008);
      frame(8, 0, 240, 104);
      print(title, 8 + ((241 - this.panel.width(title)) >> 1), 3);
      canvas.fill(9, 87, 238, 1, 15);
      canvas.fill(98, 16, 1, 71, 15);
      const symbols =
        read(10003)
          .match(/<[^>]+>/g)
          ?.filter((code) => this.panel.width(code) > 0) ?? [];
      v.skills.forEach(({ id, points, added, maxed }, i) => {
        const y = 22 + 13 * i,
          ink = maxed ? 3 : 15;
        print(read(100 + id), 20, y - 1, v.touched === i ? 5 : ink);
        const right = (n: number, x: number) => print(String(n), x - this.panel.width(String(n)), y, ink);
        if (!maxed && v.selected === i) {
          print(symbols[0] ?? "", 102, y);
          print(symbols[1] ?? "", 133, y);
        }
        right(added, 127);
        right(points, 182);
        if (added) {
          print("+", 108, y);
          print(symbols[2] ?? "", 187, y);
          right(points + added, 215);
        }
      });
      const footer = read(10007).split(/<[^>]*[=,]120>/);
      print(footer[0] ?? "", 30, 89, v.touched === 5 ? 5 : 15);
      print(footer.slice(1).join("").replace("%4d", String(v.remaining).padStart(4)), 128, 89);
      if (v.inactive) {
        const row = this.rows(v)[v.selected];
        if (row) marker(row.x, row.y);
      }
      return sheet;
    }
    const { music, effects } = v;
    frame(8, 112, 240, 72, true);
    print(4006, (257 - this.panel.width(message(4006))) >> 1, 116);
    rows.forEach((y, i) => {
      print(4600 + i, 20, y + 3, v.touched === i ? 5 : 15);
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
