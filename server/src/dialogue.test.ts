import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { BUTTONS, Console, loadProgram } from "./console.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "the priest's dialogue reaches texture memory after a restore",
  () => {
    const program = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
    const game = new Console(program, { save: readFileSync(DQIX_BASE_SAVE), bootTime: 1760000000 });
    for (let frame = 0; frame < 1800; frame++)
      game.frame({ buttons: frame >= 600 && frame % 200 < 6 ? BUTTONS.a : 0 });

    const resumed = new Console(program, { bootTime: 1760000000 });
    resumed.restore(game.state());
    // The text box itself draws even when the queued glyph uploads never run.
    const glyphs = () => resumed.memory.slice(0x06810000, 0x06811000);
    for (let frame = 1800; frame < 1945; frame++) resumed.frame({ buttons: frame < 1806 ? BUTTONS.a : 0 });
    const first = glyphs();
    for (let frame = 1945; frame < 2213; frame++) resumed.frame({ buttons: frame < 1951 ? BUTTONS.a : 0 });
    expect(first.some(Boolean)).toBe(true);
    expect(glyphs()).not.toEqual(first);
  },
);
