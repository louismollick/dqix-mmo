import { latin1, type Rom, view } from "@dqix/rom/rom";
import { member } from "@dqix/rom/strings";
import type { StorySummary } from "@dqix/wire/facts";
import { letter, Tiles } from "@dqix/wire/tiles";
import type { SpeechFont } from "../game/dialogue.ts";
import { FlatChip } from "./flat.ts";
import { type GameFont, ROWS } from "./fonts.ts";
import { Fonts } from "./letters.ts";
import { Memory, Region } from "./memory.ts";
import { pac } from "./panel.ts";
import { Canvas, type LocalCanvas } from "./speech-flat.ts";

// Each chapter has its own script ID. Keep the optional hyphens until wrapping.
function paragraph(rom: Rom, story: StorySummary) {
  const script = member(rom, "data/scenario/str_ol.gp2", [2, 1, 3, 0, 4], story.language);
  const v = view(script);
  const pool = v.getUint32(4, true);
  for (let at = 40; at + 12 <= pool; at += 12) {
    if (v.getUint16(at, true) !== 103 || v.getUint32(at + 4, true) !== story.chapter) continue;
    const start = pool + v.getUint32(at + 8, true);
    return latin1(script.subarray(start, script.indexOf(0, start)))
      .replace(
        /<IF_(?:HERO_)?MALE>(.*?)<ELSE_(?:HERO_)?NOT_MALE>(.*?)<ENDIF_(?:HERO_)?MALE>/g,
        story.female ? "$2" : "$1",
      )
      .replace(
        /<IF_VOWEL_FR_HERO>(.*?)<ELSE_CONSONANT_FR_HERO>(.*?)<ENDIF_VOWEL_FR_HERO>/g,
        /^(?:[aeiouhy]|<.[aeiouy]>)/i.test(story.hero) ? "$1" : "$2",
      )
      .replaceAll("<val_1>", String(story.count))
      .replaceAll("<LEADER>", () => story.leader)
      .replaceAll("<HERO>", () => story.hero)
      .replace(/<Cap>(.)/g, (_, c: string) => c.toUpperCase())
      .replaceAll("\\n", "\n");
  }
  return "";
}

function storyLines(rom: Rom, face: SpeechFont, story: StorySummary) {
  const lines: string[] = [];
  for (const raw of paragraph(rom, story).split("\n")) {
    let line = "",
      join = "";
    // Unlike the dialogue painter, the wrapper keeps its kerning pair
    // across spaces and automatic breaks. Only a scripted newline resets it.
    let width = 0,
      previous = 255;
    for (const word of raw.split(/( |\[-\]|(?<=\w-))/)) {
      if (word === " " || word === "[-]") {
        join = word;
        continue;
      }
      let advance = 0;
      for (const glyph of face.glyphs(word)) {
        advance += face.advance(previous, glyph);
        if (glyph >= 0) previous = glyph;
      }
      width += (join === " " ? 4 : 0) + advance;
      if (line && width > 216) {
        lines.push(line + (join === "[-]" ? "-" : ""));
        line = word;
        width = advance;
      } else line += (join === " " ? " " : "") + word;
      join = "";
    }
    lines.push(line);
  }
  return lines;
}

export function storyCanvas(rom: Rom, face: SpeechFont, font: GameFont, story: StorySummary): LocalCanvas {
  const blocks = pac(rom.file("data/menu/bg_strdw.pac"));
  const [tiles, palette, page] = blocks;
  if (!tiles || !palette || !page) throw Error("Missing story background");
  const bg = new Region(0x10000);
  bg.bytes.set(tiles.subarray(16), 0x8000);
  bg.bytes.set(page.subarray(16), 0xf800);
  // The other languages replace just the two rows of the page heading.
  const heading = blocks[[2, 3, 5, 4, 6][story.language - 1] ?? 2];
  if (heading && heading !== page)
    for (let row = 0; row < 2; row++)
      bg.bytes.set(heading.subarray(16 + row * 56, 72 + row * 56), 0xf800 + (row + 2) * 64 + 4);
  for (let i = 0; i < 768; i++) bg.halves[0x7800 + i] = i + 3;
  const canvas = new Canvas(new Tiles(rom), bg, (x, y) => 96 + y * 128 + x * 4);
  // The script measures with kerning, then the menu paints plain advances.
  storyLines(rom, face, story).forEach((line, i) => {
    let x = 20;
    for (const id of face.glyphs(line)) {
      const shape = font.glyphs[id];
      if (shape?.width) canvas.brush(x, 35 + 16 * i, letter(1, id, 15), shape.width, ROWS);
      x += (shape?.width ?? 3) + 1;
    }
  });
  return {
    background: bg,
    palette: new Uint16Array(palette.buffer, palette.byteOffset + 12, 256),
    sprites: [],
  };
}

// Use the story screen's two text planes without changing the live field chip.
export function previewStory(canvas: LocalCanvas, fonts: readonly GameFont[], translating: boolean) {
  const memory = new Memory();
  const chip = new FlatChip(memory, memory.main, new Fonts(fonts));
  memory.write(0x04000304, Uint8Array.of(2, 0, 0, 0));
  memory.main.registers.words.set([0x10c18, 0, 0x70002, 0x1f091e00]);
  memory.main.registers.words[20] = 0x1f0040;
  chip.speech = canvas;
  const page = chip.draw();
  chip.prepareLetters(translating);
  return page;
}
