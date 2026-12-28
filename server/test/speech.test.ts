import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import { GLYPH, WINDOW } from "@dqix/wire/commands";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { SpeechArt } from "../../client/src/render/speech.ts";
import { loadProgram } from "../src/console.ts";
import { Conversation } from "../src/dialogue.ts";
import { shownBy } from "../src/picture.ts";
import { fieldSpeech } from "../src/speech-surface.ts";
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
        const shown = shownBy(c, i, undefined, { dialogue: d });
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
