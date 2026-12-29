import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import { GLYPH, WINDOW } from "@dqix/wire/commands";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { FieldPlayback } from "../../client/src/game/field-playback.ts";
import { FlatChip } from "../../client/src/render/flat.ts";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { Fonts } from "../../client/src/render/letters.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { SpeechArt } from "../../client/src/render/speech.ts";
import { previewStory } from "../../client/src/render/story.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Conversation } from "../src/dialogue.ts";
import { shownBy } from "../src/picture.ts";
import { fieldFrame } from "../src/player.ts";
import { fieldSpeech } from "../src/speech-surface.ts";
import { heroSlot } from "../src/vitals.ts";
import { field, hold } from "./encounter.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "", DQIX_QUESTS = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES || !DQIX_QUESTS)(
  "a fresh browser reconstructs a nameplate and a question from facts without native letter uploads",
  () => {
    const program = loadProgram(DQIX_ROM);
    const { rom } = program;
    const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_me.bin"), rom.file("data/pack_lv5/fd_me.bin"));
    const art = new SpeechArt(rom, { glyphs, weight: 400, family: "" });
    for (const named of [true, false]) {
      const c = field(
        program,
        readFileSync(named ? join(DQIX_PARTY_SAVES, "2.sav") : join(DQIX_QUESTS, "travel", "start.sav")),
      );
      const talk = new Conversation("test");
      if (named) hold(c, 40, 64);
      else {
        hold(c, 48);
        hold(c, 18, 64);
      }
      let seen = false;
      for (let i = 0; i < 750; i++) {
        c.frame({ buttons: i % 150 < 4 ? 1 : 0 });
        const d = talk.show(c, i);
        if (!d?.waiting || (named ? !d.page.speaker : !d.prompt || i - d.frame < 10)) continue;
        const shown = shownBy(c, i, { dialogue: d });
        const decoder = new Decoder(new ArtReader(rom));
        const update = decoder.decode(new Encoder(program.art).encode(shown, [], 0));
        const page = update.scene.dialogue;
        if (!page) throw Error("Missing speech");
        expect(update.scene.nativeTyping).toBeUndefined();
        expect(update.scene.dialogueGlyphs).toBeUndefined();
        expect(page.page).not.toHaveProperty("glyphs");
        if (named) {
          const original = shownBy(c, i).drawing;
          expect(original.includes(WINDOW)).toBeTrue();
          expect(original.includes(GLYPH)).toBeTrue();
          expect(update.drawing.includes(WINDOW)).toBeFalse();
          expect(update.drawing.includes(GLYPH)).toBeFalse();
          expect(update.textures.some((t) => t.glyphs.some((g) => g.font === 1))).toBeFalse();
          const sets = art.field(page, update.textures);
          expect(sets.length).toBeGreaterThan(update.textures.length);
          const frame = art.commands(false);
          expect(frame[0]).toBe(WINDOW);
          expect(frame.subarray(0, 23)).toEqual(
            original.slice(update.drawing.length - 2, update.drawing.length + 21),
          );
          // Never peel a partial window out of an unrelated drawing.
          const foreign = Uint32Array.of(...original.slice(0, -2), 0x11, ...original.slice(-2));
          expect(fieldSpeech(foreign, page)).toBeUndefined();
        } else {
          const local = shownBy(c, i, {
            dialogue: d,
            field: (scene) => fieldFrame({ console: c, frame: i, skippable: undefined }, {}, scene, [], 0),
          });
          const frame = new Decoder(new ArtReader(rom)).decode(new Encoder(program.art).encode(local, [], 0));
          expect(frame.field).toBeDefined();
          const memory = new Memory();
          new FieldPlayback(rom).prepare(frame, memory);
          expect((memory.main.registers.words[0] ?? 0) & 0xc00).toBe(0xc00);
          expect(memory.spriteLists.halves[0]).toBe(0x200);
          expect(memory.main.sprites.bytes.slice(0, 6 * 128)).toEqual(c.memory.slice(0x6400000, 0x6400300));
          expect(memory.palettes.bytes.slice(0x200, 0x220)).toEqual(c.memory.slice(0x5000200, 0x5000220));
          const p = page.prompt;
          if (!p) throw Error("Missing question");
          expect(p).not.toHaveProperty("width");
          const q = art.face.question(p);
          const w = c.view.getUint32(0x0210781c, true);
          expect([q.x, q.y, q.width]).toEqual(
            [0x144, 0x146, 0x148].map((offset) => c.view.getUint16(w + offset, true)),
          );
          const canvas = art.flat(page, false);
          expect(canvas?.background?.bytes.slice(0xf000)).toEqual(c.memory.slice(0x600f000, 0x6010000));
          expect(canvas?.sprites).toHaveLength(1);
          for (const transfer of update.memory)
            for (const paint of transfer.paint ?? []) {
              expect(
                shown.covers?.some((c) => paint.address >= c.at && paint.address < c.at + c.size),
              ).toBeFalse();
            }
        }
        seen = true;
        break;
      }
      expect(seen).toBeTrue();
    }
  },
  30000,
);

const { DQIX_BASE_SAVE = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a fresh browser draws Y from the chapter and party, then releases the page without uploading its letters",
  () => {
    const program = loadProgram(DQIX_ROM);
    const { rom } = program;
    const fonts = ["s7", "me"].map((file) => ({
      family: "Test",
      weight: 600,
      glyphs: readGlyphs(rom.file(`data/pack_lv5/fi_${file}.bin`), rom.file(`data/pack_lv5/fd_${file}.bin`)),
    }));
    const face = fonts[1];
    if (!face) throw Error("No message font");
    const art = new SpeechArt(rom, face);
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = field(program, readFileSync(DQIX_BASE_SAVE), language);
      hold(c, 60);
      if (language === 1) {
        // An initial A after a space changes the line break on this page.
        const state = 0x020f33d8;
        const actor = c.view.getUint32(state + 8 + 4 * heroSlot(c.view), true);
        const hero = c.view.getUint32(actor + 0x150, true);
        c.memory.set(Buffer.from("AveryJyn\0"), hero + 0x3c);
        c.view.setUint32(state + 0x5cbc, 1, true);
      }
      const start = shownBy(c, 1, {
        dialogue: undefined,
        field: (scene) => fieldFrame({ console: c, frame: 1, skippable: undefined }, {}, scene, [], 0),
      });
      const received = new Decoder(new ArtReader(rom)).decode(new Encoder(program.art).encode(start, [], 0));
      expect(received.field?.hud).toBe(true);
      const offer = received.scene.readyStory;
      if (!offer) throw Error("Missing field summary");
      const canvas = art.flat(undefined, false, offer);
      if (!canvas) throw Error("Missing summary art");
      const preview = previewStory(canvas, fonts, false);
      hold(c, 4, BUTTONS.y);
      hold(c, 120);
      function display(local: boolean) {
        const encoder = new Encoder(program.art);
        const decoder = new Decoder(new ArtReader(rom));
        const memory = new Memory();
        const main = new FlatChip(memory, memory.main, new Fonts(fonts));
        return () => {
          const shown = shownBy(c, ++memory.now, local ? { dialogue: undefined } : undefined);
          const update = decoder.decode(encoder.encode(shown, [], 0));
          for (const m of update.memory) memory.write(m.address, m.data, m.paint);
          if (local) expect(memory.main.backgrounds.tiles.size).toBe(0);
          const { story } = update.scene;
          main.speech = art.flat(undefined, false, story);
          const picture = main.draw();
          main.prepareLetters();
          return { story, pixels: Bun.hash(picture.front), letters: picture.letters };
        };
      }
      const draw = display(true),
        reference = display(false);
      const page = draw(),
        original = reference();
      expect(page.pixels === original.pixels).toBeTrue();
      expect(Bun.deepEquals(page.letters, original.letters)).toBeTrue();
      expect(page.story?.language).toBe(language);
      expect(Bun.deepEquals(offer, page.story)).toBeTrue();
      expect(Bun.hash(preview.front) === original.pixels).toBeTrue();
      expect(Bun.deepEquals(preview.letters, original.letters)).toBeTrue();
      expect(page.letters.length).toBeGreaterThan(0);
      hold(c, 4, BUTTONS.b);
      hold(c, 120);
      const closed = draw();
      expect(closed.story).toBeUndefined();
      expect(closed.pixels === reference().pixels).toBeTrue();
    }
  },
  30000,
);
