import { type Rom, view } from "@dqix/rom/rom";
import type { Chip, Memory, Region } from "../render/memory.ts";
import { pac } from "../render/panel.ts";
import type { Key } from "./creation-keyboard.ts";
import { member, strings } from "./menu-data.ts";

export function grid(step: number) {
  if (step === 0) return { x: 64, y: 48, width: 128, height: 32, dx: 0, dy: 48, cols: 1 };
  const colours = step === 5 || step === 6;
  return {
    x: colours ? 40 : 32,
    y: 40,
    width: 32,
    height: step === 1 ? 72 : 32,
    dx: colours ? 48 : 40,
    dy: step === 1 ? 0 : 40,
    cols: colours ? 4 : 5,
  };
}

function block(files: Uint8Array[], index: number) {
  const file = files[index];
  if (!file) throw Error("Missing creator resource");
  return file;
}

// Retain the sheet and tile offset so the renderer can recognise printed text.
function tiles(region: Region, sheet: string, data: Uint8Array, base = 0) {
  region.bytes.set(data, base);
  for (let offset = 0; offset + 32 <= data.length; offset += 32)
    if (!region.emptyTile(base + offset)) region.art.set(base + offset, { sheet, offset });
}

function background(
  memory: Memory,
  chip: Chip,
  files: Uint8Array[],
  sheet: string,
  base: number,
  highlight: number,
  palette: number,
) {
  const bg = chip.backgrounds;
  const layer = chip === memory.main ? 0x8000 : 0x10000;
  tiles(bg, sheet, block(files, base).subarray(16));
  tiles(bg, `${sheet}/selection`, block(files, highlight).subarray(16), layer);
  memory.palettes.bytes.set(block(files, palette).subarray(12), chip.half);
  function paint(index: number, x = 0, y = 0, upper = false, start = 0, rows?: number) {
    const data = view(block(files, index));
    const width = data.getUint16(4, true),
      height = rows ?? data.getUint16(6, true);
    const map = (upper ? 0xf000 : 0xe800) / 2;
    for (let j = 0; j < height; j++)
      for (let i = 0; i < width; i++)
        bg.halves[map + (y + j) * 32 + x + i] = data.getUint16(16 + 2 * ((j + start) * width + i), true);
  }
  function tint(x: number, y: number, w: number, h: number, ink: number, upper = false) {
    for (let j = 0; j < h; j++)
      for (let i = 0; i < w; i++) {
        const at = (upper ? 0xf000 : 0xe800) / 2 + 32 * (y + j) + x + i;
        bg.halves[at] = ((bg.halves[at] ?? 0) & 4095) | (ink << 12);
      }
  }
  return { paint, tint };
}

function cells(memory: Memory, chip: Chip, files: Uint8Array[], sheet: string) {
  const start = chip === memory.main ? 0 : 4;
  tiles(chip.sprites, sheet + start, block(files, start).subarray(48));
  memory.palettes.bytes.set(block(files, start + 1).subarray(40), chip.half + 512);
  const table = view(block(files, start + 2));
  const count = table.getUint16(24, true);
  const list = memory.spriteLists.halves;
  let slot = chip.half / 2;
  // NCER cells contain relative OAM entries, including wrapped negative offsets.
  return (cell: number, x: number, y: number, ink?: number) => {
    const first = slot;
    const at = 48 + cell * 8;
    let piece = 48 + count * 8 + table.getUint32(at + 4, true);
    for (let i = 0; i < table.getUint16(at, true); i++, piece += 6) {
      const a = table.getUint16(piece, true),
        b = table.getUint16(piece + 2, true),
        c = table.getUint16(piece + 4, true);
      list[slot] = (a & ~255) | ((a + y) & 255);
      list[slot + 1] = (b & ~511) | ((b + x) & 511);
      list[slot + 2] = ink === undefined ? c : (c & 4095) | (ink << 12);
      slot += 4;
    }
    return first;
  };
}

// Both cursors use a single looping NANR sequence of one-sprite cells.
// Update only the tile attribute so blinking never reloads a page or rig.
function arrow(memory: Memory, files: Uint8Array[], sub: boolean, slot: number) {
  const cell = view(block(files, sub ? 6 : 2)),
    animation = view(block(files, sub ? 7 : 3));
  const frames = 24 + animation.getUint32(32, true);
  const values = 24 + animation.getUint32(36, true);
  const pieces = 48 + 8 * cell.getUint16(24, true);
  const cycle: number[] = [];
  for (let i = 0; i < animation.getUint16(26, true); i++) {
    const at = frames + 8 * i;
    const index = animation.getUint16(values + animation.getUint32(at, true), true);
    const tile = cell.getUint16(pieces + cell.getUint32(52 + 8 * index, true) + 4, true);
    for (let n = animation.getUint16(at + 4, true); n > 0; n--) cycle.push(tile);
  }
  return (tick: number) => {
    const tile = cycle[tick % cycle.length];
    if (tile === undefined || memory.spriteLists.halves[slot + 2] === tile) return false;
    memory.spriteLists.write((slot + 2) * 2, Uint8Array.of(tile, tile >> 8), ++memory.now);
    return true;
  };
}

type Page = {
  step: number;
  gender: number;
  index: number;
  furthest: number;
  tab: number;
  key: Key;
  layout: number;
  no: boolean;
};
export class CreationPage {
  animate: (tick: number) => boolean = () => false;
  readonly text;
  readonly answerX;
  readonly #files = new Map<string, Uint8Array[]>();
  constructor(
    private rom: Rom,
    private language: number,
  ) {
    this.answerX = [224, 222, 218, 229, 229][language - 1] ?? 224;
    this.text = strings(member(rom, "data/bin/menu/str_cm.gp2", [2, 1, 3, 0, 4], language));
  }
  private files(path: string, order: number[] = []) {
    let files = this.#files.get(path);
    if (!files) {
      files = pac(member(this.rom, path, order, this.language)).filter((b) => b.length);
      this.#files.set(path, files);
    }
    return files;
  }
  draw(memory: Memory, { step, gender, index, furthest, tab, key, layout, no }: Page) {
    memory.clear();
    memory.write(0x04000304, Uint8Array.of(2, 0x82));
    const { main, second } = memory;
    // Portrait behind the selection layer, with the summary behind both.
    // Screen maps start at blocks 29 and 30 on each chip.
    const top = main.registers.halves,
      bottom = second.registers.halves;
    top.set([0x1f18, 1]);
    top.set([2, 0x1d03, 0x1e09, 0x1f0c], 4);
    top.set([0x844, 0x60a], 0x28);
    top[0x30] = 0x39;
    bottom.set([0x1710, 1]);
    bottom.set([0x1d02, 0x1e11, 0x1f18, 3], 4);
    const colours = this.rom.file("data/chara/palette.bin");
    memory.tables.halves.fill(view(colours).getUint16(colours.length - 4, true), 0, 8);
    memory.tables.halves[0x12] = 0x7fff;
    for (let i = 0; i < memory.spriteLists.halves.length; i += 4) memory.spriteLists.halves[i] = 192;
    const sprites = this.files(this.text(1000), [1, 0, 3, 2, 4]);
    const cursor = cells(memory, main, sprites, "cursor"),
      button = cells(memory, second, sprites, "buttons");
    const summary = background(memory, main, this.files(this.text(0), [4, 3, 0, 2, 1]), "summary", 1, 4, 7);
    summary.paint(3);
    const confirm = step === 8;
    if (!confirm) {
      const x = this.language === 4 ? 14 : 15;
      summary.paint(5, x, 6 + step * 2, true, 1 + step * 2, step === 7 ? 1 : 2);
      this.animate = arrow(memory, sprites, false, cursor(0, x * 8 - 12, 43 + step * 16));
      button(6, 21, 169);
      button(7, 14, 169);
      button(8, 59, 169);
      button(9, 142, 169);
      button(10, 200, 169);
    }
    for (let i = 0; i <= furthest; i++) button(11 + i, 120 + i * 16, 8, confirm ? 11 : i === step ? 9 : 10);
    const g = grid(step);
    const x = g.x + (index % g.cols) * g.dx,
      y = g.y + Math.floor(index / g.cols) * g.dy;
    if (step === 0) {
      const bg = background(memory, second, this.files(this.text(1), [3, 4, 1, 2, 0]), "gender", 0, 3, 7);
      bg.paint(2);
      bg.paint(4 + gender, 7, 5 + gender * 6, true);
    } else if (step < 7) {
      const path = this.text(1 + step + 100 * gender) || this.text(1 + step);
      const files = this.files(path);
      const bg = background(memory, second, files, path, 0, 6, files.length - 1);
      bg.paint(1);
      if (this.language !== 1)
        bg.paint(this.language === 4 ? 3 : this.language === 3 ? 4 : this.language, 1, 1);
      if (step === 1) bg.paint(7 + index, x / 8, y / 8, true);
      if (step === 2 || step === 4) {
        bg.paint(7, 4, 5, true);
        bg.tint(x / 8, y / 8, 4, 4, 2, true);
      }
      button(step === 1 ? 19 : 20, x, y);
    } else {
      const bg = background(memory, second, this.files(this.text(8), [3, 2, 0, 4, 1]), "keyboard", 0, 5, 11);
      bg.paint(1 + Math.log2(layout));
      bg.tint(2, 7, 28, 12, 1);
      if (confirm) {
        bottom[0x28] = 0xc1;
        bottom[0x2a] = 8;
        bg.paint(7, 0, 14, true);
        bg.paint(8, 24, 9, true);
        this.animate = arrow(memory, sprites, true, button(0, this.answerX - 16, no ? 93 : 77));
      } else bg.tint(key.x / 8, key.y / 8, key.width / 8, 2, 0);
    }
    if (confirm) return;
    const rect =
      tab >= 0
        ? { x: 120 + 16 * tab, y: 8, width: 16, height: 16 }
        : step === 7
          ? { ...key, height: 16 }
          : { ...g, x, y };
    const pad = step === 0 && tab < 0 ? 7 : 4;
    for (let i = 0; i < 4; i++)
      button(
        21 + i,
        rect.x + (i % 2 ? rect.width + pad - 8 : -pad),
        rect.y + (i >= 2 ? rect.height + pad - 8 : -pad),
      );
  }
}
