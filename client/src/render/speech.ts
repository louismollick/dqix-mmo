import { GLYPH_SIZE, glyphTextures } from "@dqix/rom/glyph";
import type { Rom } from "@dqix/rom/rom";
import { GLYPH, TRIANGLE, WINDOW } from "@dqix/wire/commands";
import type { Dialogue, StorySummary } from "@dqix/wire/facts";
import type { Textures } from "@dqix/wire/textures";
import { SpeechFont } from "../game/dialogue.ts";
import type { GameFont } from "./fonts.ts";
import { type LocalCanvas, SpeechCanvas } from "./speech-flat.ts";
import { storyCanvas } from "./story.ts";

const pixel = 4096;
export function speechWindow(out: number[], y: number, width: number, height: number) {
  out.push(WINDOW, 2 * pixel, y * pixel, width * pixel, height * pixel, 0x7fff, 511);
  // Eight edge materials, each one tile and one 16-colour palette.
  for (let i = 0; i < 8; i++) out.push(0x177e0 - 32 * i, 0x3ad0 - 32 * i);
}

function marker(out: number[]) {
  out.push(
    0x11,
    0x11,
    0x31c,
    128 * pixel,
    187 * pixel,
    0x400000,
    0x31b,
    6 * pixel,
    6 * pixel,
    pixel,
    TRIANGLE,
    0x3e1f00c0,
    0x7fff,
    0,
    0,
    0,
    -pixel,
    -pixel,
    0,
    pixel,
    -pixel,
    0,
    0x112,
    1,
    0x112,
    1,
  );
}

/** Draw the field window with the same materials and projection as the field.
 * The name uses unkerned advances, including the zero-width opening sign. */
export class SpeechArt {
  readonly face: SpeechFont;
  private source: Textures | undefined;
  private bindings: Textures = [];
  private key = "";
  private flatKey = "";
  private local: LocalCanvas | undefined;
  caption(d: Dialogue) {
    const offset = d.layer === "world" ? 1 : 0;
    const letters = this.face.line(d.page.text, 14 + offset, 126 + offset).letters.filter((l) => !!l);
    return {
      letters,
      prepared: letters.map((l) => this.font.glyphs[l.glyph]?.text || "\0").join(""),
      turning: false,
    };
  }
  flat(d: Dialogue | undefined, turning: boolean, story?: StorySummary) {
    const key = story
      ? JSON.stringify(story)
      : d && (d.layer === "background" || d.prompt?.service || d.leaving?.service)
        ? JSON.stringify([
            d.layer,
            d.page.speaker,
            d.more && !turning,
            d.prompt,
            d.leaving,
            d.questionPhase,
            d.cursorPhase,
          ])
        : "";
    if (key !== this.flatKey) {
      this.flatKey = key;
      this.local = story
        ? storyCanvas(this.rom, this.face, this.font, story)
        : d && key
          ? new SpeechCanvas(this.rom, this.face, this.font, d, turning)
          : undefined;
    }
    return this.local;
  }
  private marks: Textures[number][] = [];
  private frame = new Uint32Array();
  private blinking = this.frame;
  constructor(
    private rom: Rom,
    private font: GameFont,
  ) {
    this.face = new SpeechFont(rom.file("data/pack_lv5/fi_me.bin"), font);
  }
  field(d: Dialogue | undefined, textures: Textures) {
    const active = d?.layer === "world";
    const key = active ? [d.page.speaker, d.opening, d.more].join("|") : "";
    if (key !== this.key) {
      this.key = key;
      this.marks = [];
      const out: number[] = [];
      if (active) {
        if (d.page.speaker) this.name(out, d.page.speaker);
        if (!d.opening) speechWindow(out, 116, 252, 74);
      }
      this.frame = Uint32Array.from(out);
      if (active && d.more) marker(out);
      this.blinking = active && d.more ? Uint32Array.from(out) : this.frame;
      this.source = undefined;
    }
    if (this.source !== textures) {
      this.source = textures;
      this.bindings = this.marks.length
        ? [...textures, ...this.marks].sort((a, b) => a.start - b.start)
        : textures;
    }
    return this.bindings;
  }
  commands(turning: boolean) {
    return turning ? this.frame : this.blinking;
  }
  private name(out: number[], speaker: string) {
    const { width, letters } = this.face.heading(speaker);
    speechWindow(out, 97, width, 22);
    const sheet = glyphTextures(this.rom, "me")[0];
    if (!sheet) throw Error("Missing message sheet");
    const slots = new Map<number, number>();
    for (const { x, glyph } of letters) {
      if (glyph >= 0) {
        let start = slots.get(glyph);
        if (start === undefined) {
          start = 0x10000 + slots.size * GLYPH_SIZE;
          slots.set(glyph, start);
          this.marks.push({
            start,
            end: start + GLYPH_SIZE,
            offset: 0,
            size: GLYPH_SIZE,
            name: `speaker-${glyph}`,
            bytes: sheet.subarray(glyph * GLYPH_SIZE, (glyph + 1) * GLYPH_SIZE),
            glyphs: [{ offset: 0, font: 1, glyph, style: 0 }],
          });
        }
        out.push(GLYPH, x, 102, 0, start, 0x3990, 0x7fff, 31, 102);
      }
    }
  }
}
