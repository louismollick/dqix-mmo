import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { ArtReader } from "@dqix/wire/art";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { FlatChip } from "../../client/src/render/flat.ts";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { Fonts } from "../../client/src/render/letters.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { VolumeWindow } from "../../client/src/render/volume.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { readList } from "../src/lists.ts";
import { openMenu, submitMenu } from "../src/menu.ts";
import { shownBy } from "../src/picture.ts";
import { field, hold } from "./encounter.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "volume redraws locally through cursor movement, level changes and the last draw after Back",
  () => {
    const program = loadProgram(DQIX_ROM);
    const { rom } = program;
    const fonts = ["s7", "me"].map((file) => ({
      family: "Test",
      weight: 600,
      glyphs: readGlyphs(rom.file(`data/pack_lv5/fi_${file}.bin`), rom.file(`data/pack_lv5/fd_${file}.bin`)),
    }));
    const face = fonts[0];
    if (!face) throw Error("No small font");
    const volume = new VolumeWindow(rom, face);
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = field(program, readFileSync(DQIX_BASE_SAVE), language);
      hold(c, 60);
      c.frame(openMenu);
      for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) hold(c, 1);
      c.frame(submitMenu({ kind: "nativePage", page: "volume" }));
      hold(c, 36);
      function display(local: boolean) {
        const encoder = new Encoder(program.art);
        const decoder = new Decoder(new ArtReader(rom));
        const memory = new Memory();
        const main = new FlatChip(memory, memory.main, new Fonts(fonts));
        return () => {
          const list = readList(c, "test")?.list;
          const shown = shownBy(
            c,
            ++memory.now,
            undefined,
            local ? { dialogue: undefined, list } : undefined,
          );
          delete shown.hold;
          const update = decoder.decode(encoder.encode(shown, [], 0));
          for (const m of update.memory) memory.write(m.address, m.data, m.paint);
          if (update.volume) {
            expect(Bun.deepEquals(volume.list(update.volume), list)).toBeTrue();
            const window = shown.covers?.find((s) => s.size === 270 * 32);
            if (!window) throw Error("Missing volume cover");
            const offset = window.at - 0x6000000;
            expect(
              memory.main.backgrounds.bytes.subarray(offset, offset + window.size).some(Boolean),
            ).toBeFalse();
          }
          main.speech = update.volume ? volume.show(update.volume) : undefined;
          const picture = main.draw();
          main.prepareLetters();
          return { volume: update.volume, pixels: Bun.hash(picture.front), letters: picture.letters };
        };
      }
      const draw = display(true),
        reference = display(false);
      const check = () => {
        const local = draw(),
          original = reference();
        expect(local.pixels === original.pixels).toBeTrue();
        expect(Bun.deepEquals(local.letters, original.letters)).toBeTrue();
        return local.volume;
      };
      const before = check();
      expect(before?.language).toBe(language);
      hold(c, 2, BUTTONS.down);
      check();
      hold(c, 8);
      expect(check()?.arrow?.row).toBe(1);
      hold(c, 2, before?.effects === 5 ? BUTTONS.left : BUTTONS.right);
      expect(check()?.effects).not.toBe(before?.effects);
      hold(c, 10);
      hold(c, 1, BUTTONS.b);
      expect(check()).toBeDefined();
      hold(c, 5);
      expect(check()).toBeUndefined();
    }
  },
  30000,
);
