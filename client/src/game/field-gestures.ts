import type { Rom } from "@dqix/rom/rom";
import { strings } from "@dqix/rom/strings";
import { namedArchive } from "@dqix/rom/unfold";
import { letter, Tiles } from "@dqix/wire/tiles";
import { readGlyphs } from "../render/fonts.ts";
import type { Memory } from "../render/memory.ts";
import { Panel, pac } from "../render/panel.ts";
import { Canvas } from "../render/speech-flat.ts";

// Holding B opens four two-row labels. The lower one starts the sequence
// of up to four tricks. A blank first slot shows the next assigned trick.
export function gestureMenu(rom: Rom, language: number) {
  const locale = ["en", "fr", "de", "it", "es"][language - 1] ?? "en";
  const table = namedArchive(rom.file("data/bin/menu/str_sgs.gp2"))(`str_sgs_${locale}.nat`);
  const [masks, palette] = pac(rom.file("data/ani/bg_tm.pac"));
  if (!table || !masks || !palette) throw Error("Missing gesture menu");
  const name = strings(table);
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  const text = new Panel(rom, { glyphs, family: "", weight: 400 });
  const tiles = new Tiles(rom);
  let shown = "";
  return (memory: Memory, tricks?: number[]) => {
    const { registers, backgrounds } = memory.main;
    if (!tricks) {
      if (shown) {
        registers.words[0] = 0x10108;
        registers.words[2] = registers.words[3] = registers.words[20] = 0;
        shown = "";
      }
      return;
    }
    registers.words[0] = 0x10718;
    registers.words[2] = 0x1d010002;
    registers.words[3] = 0x31e00;
    registers.words[20] = 0x060a0142;
    const key = tricks.join("/");
    if (key === shown) return;
    shown = key;
    memory.write(0x05000000, palette.subarray(12));
    memory.write(0x06000000, new Uint8Array(0x10000));
    backgrounds.bytes.set(masks.subarray(16));
    let next = 3;
    function window(x: number, y: number, width: number, id = 0, sequence = false) {
      const start = next;
      // The lower plane darkens the scene only inside the rounded frame.
      for (let row = 0; row < 2; row++)
        for (let col = 0; col < width / 8; col++) {
          const at = (y / 8 + row) * 32 + x / 8 + col;
          const right = col === width / 8 - 1;
          backgrounds.halves[0x7400 + at] = col && !right ? 1 : 2 | (right ? 1024 : 0) | (row << 11);
          backgrounds.halves[0x7800 + at] = next++;
        }
      const canvas = new Canvas(
        tiles,
        backgrounds,
        (u, v) => 32 * (start + (v >> 3) * (width >> 3) + (u >> 3)),
      );
      canvas.frame({ x: 0, y: 0, width, height: 16 });
      if (sequence) for (let j = 0; j < 3; j++) canvas.fill(width - 14 + 4 * j, 10, 2, 2, 10);
      const label = name(id);
      const left = 1 + Math.ceil((width - text.width(label)) / 2);
      text.layout(label, (index, offset) => {
        const glyph = glyphs[index];
        if (glyph) canvas.brush(left + offset - glyph.left, 2, letter(0, index, 10), glyph.width, 12);
      });
    }
    window(72, 136, 112, tricks[0]);
    window(16, 152, 112, tricks[1]);
    window(128, 152, 112, tricks[2]);
    window(
      64,
      168,
      128,
      tricks.slice(3).find((id) => id > 0),
      !!tricks[3],
    );
  };
}
