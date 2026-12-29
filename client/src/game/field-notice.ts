import { GLYPH_SIZE, glyphTextures } from "@dqix/rom/glyph";
import { palettes } from "@dqix/rom/palettes";
import type { Rom } from "@dqix/rom/rom";
import type { MessageGlyph } from "@dqix/wire/art";
import { GLYPH } from "@dqix/wire/commands";
import type { Field } from "@dqix/wire/facts";
import { PALETTES } from "@dqix/wire/ghost";
import { readGlyphs } from "../render/fonts.ts";
import { speechWindow } from "../render/speech.ts";
import { SpeechFont } from "./dialogue.ts";

// The speaker, dialogue box and floor banner share a fixed part of the
// field texture bank, including when a page opens between field steps.
export function messageBank(rom: Rom, icon: (index: number) => Uint8Array) {
  const ink = palettes(rom)[2];
  if (!ink) throw Error("Missing message palette");
  function bind(start: number, bytes: Uint8Array, name: string) {
    return { start, end: start + bytes.length, offset: 0, size: bytes.length, name, glyphs: [], bytes };
  }
  const bank = [bind(PALETTES + 0x3990, ink, "message-ink")];
  for (let i = 0; i < 8; i++) {
    const part = icon(37 + i);
    bank.push(
      bind(0x177e0 - i * 32, part.subarray(20, 52), `border/${i}`),
      bind(PALETTES + 0x3ad0 - i * 32, part.subarray(56, 88), `border-ink/${i}`),
    );
  }
  return bank;
}

export function fieldNotices(rom: Rom) {
  const table = rom.file("data/pack_lv5/fi_me.bin");
  const glyphs = readGlyphs(table, rom.file("data/pack_lv5/fd_me.bin"));
  const face = new SpeechFont(table, { glyphs, family: "", weight: 400 });
  const sheets = glyphTextures(rom, "me");
  return (
    notice: NonNullable<Field["notice"]>,
    words: number[],
    add: (start: number, data: Uint8Array, key: string, glyphs: MessageGlyph[]) => void,
  ) => {
    const floor = notice.kind === "floor";
    const sheet = sheets[floor ? 0 : 1];
    if (!sheet) throw Error("Missing field message resources");
    if (floor) speechWindow(words, 64, 252, 30);
    const { width, letters } = face.line(notice.text, 0, 0);
    const left = floor ? 128 - (width >> 1) : 14;
    // Grotto popup raises the text origin by three pixels within the clip.
    const top = floor ? 64 + 8 : 154;
    const y = floor ? top + 3 : top;
    const slots = new Map<number, number>();
    for (const letter of letters) {
      if (!letter) continue;
      const { glyph, x } = letter;
      let at = slots.get(glyph);
      if (at === undefined) {
        at = 0x10000 + slots.size * GLYPH_SIZE;
        slots.set(glyph, at);
        add(
          at,
          sheet.subarray(glyph * GLYPH_SIZE, (glyph + 1) * GLYPH_SIZE),
          `notice/${notice.kind}/${glyph}`,
          [{ offset: 0, font: 1, glyph, style: floor ? 0 : 1 }],
        );
      }
      words.push(GLYPH, left + x - (glyphs[glyph]?.left ?? 0), y, 0, at, 0x3990, 0x7fff, 31, top);
    }
  };
}
