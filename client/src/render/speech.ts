import { GLYPH_SIZE, glyphTextures } from "@dqix/rom/glyph";
import type { Rom } from "@dqix/rom/rom";
import { member, strings } from "@dqix/rom/strings";
import { GLYPH, TRIANGLE, WINDOW } from "@dqix/wire/commands";
import type { Dialogue, SkillQuestion, StorySummary } from "@dqix/wire/facts";
import type { SceneStage } from "@dqix/wire/stage";
import type { Textures } from "@dqix/wire/textures";
import { SpeechFont } from "../game/dialogue.ts";
import type { GameFont } from "./fonts.ts";
import { type LocalCanvas, SpeechCanvas } from "./speech-flat.ts";
import { storyCanvas } from "./story.ts";

const pixel = 4096;

// The message task spends two polls on setup and uploads text in batches.
// The blend registers step once per field update and saturate at 16.
export function captionBlend(age: number, duration: number, length: number) {
  const phase = age - 2 - Math.floor(length / 24);
  const alpha = Math.min(phase, 61 + Math.floor(duration / 2) - phase);
  if (alpha <= 0) return;
  return { own: Math.min(16, alpha), other: Math.max(0, (31 - alpha) >> 1), backdrop: null };
}

export function speechWindow(out: number[], y: number, width: number, height: number, x = 2) {
  out.push(WINDOW, x * pixel, y * pixel, width * pixel, height * pixel, 0x7fff, 511);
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
  caption(d: Dialogue, stage?: SceneStage) {
    if (stage?.caption) {
      const blend = captionBlend(stage.tick - stage.caption.start, stage.caption.duration, d.limit);
      if (!blend) return;
      const lines = d.page.text.split("\n");
      const letters = lines.flatMap((line, i) => {
        const { width, letters } = this.face.line(line, 0, 96 - 10 * (lines.length - 1) + 20 * i);
        const left = 128 - (width >> 1);
        return letters.filter((l) => !!l).map((l) => ({ ...l, x: left + l.x, blend }));
      });
      return { letters, prepared: "", turning: false };
    }
    const offset = d.layer === "world" ? 1 : 0;
    const letters = this.face.line(d.page.text, 14 + offset, 126 + offset).letters.filter((l) => !!l);
    return {
      letters,
      prepared: letters.map((l) => this.font.glyphs[l.glyph]?.text || "\0").join(""),
      turning: false,
    };
  }
  flat(d: Dialogue | undefined, turning: boolean, story?: StorySummary, localPlanes = false) {
    const tiledChoice = localPlanes && !!d?.prompt;
    const key = story
      ? JSON.stringify(story)
      : d && (d.layer === "background" || tiledChoice || d.prompt?.service || d.leaving?.service)
        ? JSON.stringify([
            d.layer,
            tiledChoice,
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
          ? new SpeechCanvas(this.rom, this.face, this.font, d, turning, tiledChoice)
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
  choiceArrow: LocalCanvas["sprites"][number] | undefined;
  field(d: Dialogue | undefined, textures: Textures, question?: SkillQuestion) {
    const active = d?.layer === "world";
    const key = question
      ? JSON.stringify(question)
      : active
        ? [d.page.speaker, d.opening, d.more].join("|")
        : "";
    if (key !== this.key) {
      this.key = key;
      this.marks = [];
      this.choiceArrow = undefined;
      const out: number[] = [];
      if (question) this.skillQuestion(out, question);
      else if (active) {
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
    const draw = this.printer(out);
    for (const { x, glyph } of letters) if (glyph >= 0) draw(glyph, x, 102);
  }
  private printer(out: number[]) {
    const sheet = glyphTextures(this.rom, "me")[0];
    if (!sheet) throw Error("Missing message sheet");
    const slots = new Map<number, number>();
    return (glyph: number, x: number, y: number, colour = 0x7fff, clip = y) => {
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
      out.push(GLYPH, x, y, 0, start, 0x3990, colour, 31, clip);
    };
  }
  private skillQuestion(out: number[], q: SkillQuestion) {
    const draw = this.printer(out);
    const line = (text: string, x: number, y: number) =>
      this.face.line(text, x, y).letters.filter((l) => !!l);
    const message = line(q.text, 14, 126);
    const choice = q.choices;
    if (choice) {
      const read = strings(member(this.rom, "data/bin/menu/str_su.gp2", [2, 1, 3, 0, 4], q.language));
      const labels = [read(10), read(11)];
      const width = 24 + Math.max(...labels.map((label) => this.face.line(label, 0, 0).width));
      const x = 254 - width;
      speechWindow(out, 146, width, 44, x);
      const rows = labels.map((s, i) => line(s, x + 12, 154 + 16 * i));
      // The first pass can only draw letters already loaded for the question.
      const warming = choice.visible < rows.flat().length;
      rows.forEach((letters, row) => {
        out.push(0x11);
        for (const l of letters)
          if (!warming || message.some((m) => m.glyph === l.glyph))
            draw(
              l.glyph,
              l.x - (this.font.glyphs[l.glyph]?.left ?? 0),
              l.y,
              choice.touched === row ? 0xf0a : 0x7fff,
            );
        out.push(0x112, 1);
      });
      if (choice.arrow)
        this.choiceArrow = {
          list: Uint16Array.of(152 + 16 * choice.arrow.row, 0x4000 + x - 4, choice.arrow.phase * 4),
        };
    }
    speechWindow(out, 116, 252, 74);
    for (const l of message.slice(0, q.visible))
      draw(l.glyph, l.x - (this.font.glyphs[l.glyph]?.left ?? 0), l.y, 0x7fff, 124);
  }
}
