import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtIndex, ArtReader } from "@dqix/wire/art";
import { REGIONS } from "@dqix/wire/picture";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { shownBy } from "../src/picture.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "reconnect in Equip restores the field behind both pages",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const program = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
      const save = readFileSync(DQIX_BASE_SAVE);
      const accounts = new Accounts(db);
      const { id } = accounts.provision(save);
      const hero = accounts.list(id)[0]?.id ?? "";
      let game = await Game.open(db, program, hero, save);
      const through = (end: number, buttons = 0) => {
        while (game.frame < end) game.advance({ buttons });
      };
      const tap = (frame: number, buttons: number) => {
        through(frame);
        through(frame + 4, buttons);
      };
      for (let i = 0; i < 330; i += 60) tap(i, BUTTONS.a);
      through(450);
      through(565, BUTTONS.down);
      tap(800, BUTTONS.x);
      tap(850, BUTTONS.down);
      tap(900, BUTTONS.a);
      tap(955, BUTTONS.a);
      through(1100);
      const state = game.console.state();
      game = await Game.open(db, program, hero, save);
      const background = game.background();
      if (!background) throw new Error("Missing field");
      expect(background.scene.place).toBe(100);
      const encoder = new Encoder(new ArtIndex(program.rom));
      const decoder = new Decoder(new ArtReader(program.rom));
      const field = decoder.decode(encoder.background(background));
      expect(field.frame).toBe(0);
      expect(field.input).toBe(0);
      expect(field.sound).toEqual([]);
      expect(field.drawing.length).toBeGreaterThan(0);
      expect(Buffer.compare(game.console.state(), state)).toBe(0);
      game.advance({ buttons: 0 });
      const shown = shownBy(game.console, game.frame);
      const menu = decoder.decode(encoder.encode(shown, [], 0));
      expect(menu.scene.overlays[0]).toBe(5);
      expect(menu.frame).toBe(1101);
      expect(
        Buffer.compare(
          new Uint8Array(menu.drawing.buffer),
          new Uint8Array(shown.drawing.buffer, shown.drawing.byteOffset, shown.drawing.byteLength),
        ),
      ).toBe(0);
      for (const [start, size] of REGIONS) {
        const region = new Uint8Array(size);
        for (const picture of [field, menu])
          for (const { address, data } of picture.memory)
            if (address >= start && address < start + size) region.set(data, address - start);
        expect(Buffer.compare(region, shown.memory.subarray(start, start + size))).toBe(0);
      }
      tap(1140, BUTTONS.b);
      through(1210);
      expect(game.background()).toBeNull();
    } finally {
      db.close();
    }
  },
  20000,
);
