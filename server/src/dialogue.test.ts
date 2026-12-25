import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { BUTTONS, Console, type Language, loadProgram } from "./console.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;

function expectLanguage(game: Console, language: Language) {
  expect(game.view.getUint16(0x027ffce4, true)).toBe(0x0400 | language);
  expect(game.memory[0x020f33d8 + 5]).toBe(language);
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "the priest's dialogue renders in each console's language after a restore",
  () => {
    const program = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
    const save = readFileSync(DQIX_BASE_SAVE);
    const bootTime = 1760000000;
    const pages = new Set<bigint>();
    for (const language of [1, 2, 3, 4, 5] as const) {
      const game = new Console(program, { save, bootTime, language });
      for (let frame = 0; frame < 1800; frame++)
        game.frame({ buttons: frame >= 600 && frame % 200 < 6 ? BUTTONS.a : 0 });
      expectLanguage(game, language);

      const resumed = new Console(program, { bootTime });
      resumed.frame({ buttons: 0 });
      expect(resumed.view.getUint16(0x027ffce4, true)).toBe(0x0401);
      resumed.restore(game.state());
      // The text box itself draws even when the queued glyph uploads never run.
      const glyphs = () => resumed.memory.slice(0x06810000, 0x06811000);
      for (let frame = 1800; frame < 1945; frame++) resumed.frame({ buttons: frame < 1806 ? BUTTONS.a : 0 });
      const first = glyphs();
      for (let frame = 1945; frame < 2213; frame++) resumed.frame({ buttons: frame < 1951 ? BUTTONS.a : 0 });
      expectLanguage(resumed, language);
      expect(first.some(Boolean)).toBe(true);
      expect(glyphs()).not.toEqual(first);
      pages.add(Bun.hash(first));
    }
    expect(pages.size).toBe(5);
  },
  20000,
);
