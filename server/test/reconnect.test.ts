import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { FlatChip } from "../../client/src/render/flat.ts";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { Geometry } from "../../client/src/render/geometry.ts";
import { Fonts } from "../../client/src/render/letters.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, Console, loadProgram, type Program } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { shownBy } from "../src/picture.ts";
import { Visit } from "../src/visit.ts";
import { geometryDigest } from "./story.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
const withSaves = test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES);
const { a, b, x, up, down, left, right } = BUTTONS;
const OVERLAY = 0x01ffd364;
const save = (name: string) => readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));

/** Every pixel of both 2D screens, the polygons between them and all video memory, as one tab has them. */
function tab({ rom }: Program) {
  const decoder = new Decoder(new ArtReader(rom));
  const memory = new Memory();
  const geometry = new Geometry();
  const read = (kind: string) => rom.file(`data/pack_lv5/${kind}_s7.bin`);
  const fonts = new Fonts([{ family: "Test", weight: 600, glyphs: readGlyphs(read("fi"), read("fd")) }]);
  const { main, second, palettes, banks, tables, spriteLists } = memory;
  const chips = [main, second].map((chip) => new FlatChip(memory, chip, fonts));
  const regions = [main, second].flatMap((c) => [c.registers, c.backgrounds, c.sprites]);
  regions.push(palettes, banks, tables, spriteLists);
  let drawing: Uint32Array | undefined;
  let world = "";
  return (message: Uint8Array) => {
    const update = decoder.decode(message);
    memory.now++;
    for (const { address, data, paint } of update.memory) memory.write(address, data, paint);
    memory.textures = update.textures;
    if (drawing !== update.drawing) {
      drawing = update.drawing;
      world = geometryDigest(geometry.run(update));
    }
    const screens = chips.map((chip) => {
      chip.draw();
      chip.prepareLetters();
      const { version, ...picture } = chip.picture;
      return Object.values(picture).map((part) =>
        ArrayBuffer.isView(part) ? Bun.hash(part) : JSON.stringify(part),
      );
    });
    const { scene, movie, guests } = update;
    return {
      screens,
      world,
      memory: regions.map(({ bytes }) => Bun.hash(bytes)),
      textures: Bun.hash(JSON.stringify(update.textures.map(({ bytes, glyphs, ...name }) => name))),
      guests: guests.map((guest) => geometryDigest(new Geometry().run(guest))),
      scene,
      movie,
    };
  };
}

/** A tab that was open all along beside one that reconnects behind the menu. */
function compare(program: Program, game: Game, advance: (buttons: number) => void) {
  const connect = () => ({ encoder: new Encoder(program.art), show: tab(program) });
  const original = connect();
  let rejoined: ReturnType<typeof connect> | undefined;
  let shown: ReturnType<typeof original.show> | undefined;
  let field: typeof shown;
  function play(ticks: number, buttons = 0) {
    for (let i = 0; i < ticks; i++) {
      const isOpen = !!game.background();
      advance(i < 4 ? buttons : 0);
      const next = ({ encoder, show }: typeof original) =>
        show(encoder.encode(shownBy(game.console, game.frame), [], 0));
      shown = next(original);
      if (!isOpen && game.background()) field = shown;
      if (rejoined) expect(next(rejoined), `tick ${game.frame}`).toEqual(shown);
    }
  }
  return {
    play,
    /** Reconnects, stays a while, then presses B until the menu has gone. */
    rejoin() {
      const background = game.background();
      if (!background || !field) throw Error("No menu is open");
      rejoined = connect();
      expect(rejoined.show(background)).toEqual(field);
      // The menu hides most of the field, so nothing here passes by accident.
      expect(shown).not.toEqual(field);
      play(60);
      for (let i = 0; i < 12 && game.background(); i++) play(60, b);
      expect(game.background()).toBeUndefined();
      play(120);
      return shown;
    },
  };
}

async function open(program: Program, accounts: Accounts, name: string) {
  const bytes = save(name);
  const { id } = accounts.provision(bytes);
  const hero = accounts.list(id)[0]?.id ?? "";
  const game = await Game.open(accounts.db, program, hero, bytes);
  for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
    game.advance({ buttons: i % 60 < 4 ? a : 0 });
  expect(game.console.game.party_ready(0)).toBe(1);
  return game;
}

withSaves(
  "a tab that reconnects in a menu or submenu shows what the open one shows, also after it closes",
  async () => {
    const accounts = new Accounts(openDatabase(":memory:"));
    try {
      const program = loadProgram(DQIX_ROM);
      const game = await open(program, accounts, "f0");
      for (const { path, overlay } of [
        { path: [x], overlay: 2 },
        { path: [x, down, a, a], overlay: 5 },
      ]) {
        const tabs = compare(program, game, (buttons) => game.advance({ buttons }));
        tabs.play(30);
        for (const button of path) tabs.play(70, button);
        expect(game.console.memory[OVERLAY]).toBe(overlay);
        tabs.rejoin();
      }
    } finally {
      accounts.db.close();
    }
  },
  60_000,
);

withSaves(
  "a tab that reconnects at the guestbook or in the lounge shows the same room and guests",
  async () => {
    const accounts = new Accounts(openDatabase(":memory:"));
    try {
      const program = loadProgram(DQIX_ROM);
      const other = new Console(program, { save: save("2"), bootTime: 1760000000 });
      for (let i = 0; i < 2000 && !other.guestbook; i++)
        other.frame({ buttons: i >= 600 && i % 200 < 5 ? a : 0 });
      async function lobby() {
        const game = await open(program, accounts, "1");
        game.advance({ buttons: 0 }, [{ player: other, greeting: true }]);
        return { game, tabs: compare(program, game, (buttons) => game.advance({ buttons })) };
      }
      const desk = await lobby();
      for (let i = 0; i < 10; i++) desk.tabs.play(4, up);
      desk.tabs.play(20);
      for (const button of [a, a, a, a, a, a, down, down, a]) desk.tabs.play(60, button);
      expect(desk.game.console.memory[OVERLAY]).toBe(3);
      desk.tabs.rejoin();

      const { game, tabs } = await lobby();
      for (let i = 0; i < 25; i++) tabs.play(4, left);
      tabs.play(200);
      tabs.play(70, x);
      expect(tabs.rejoin()?.guests).toHaveLength(1);
      // The guests go with the room.
      for (let i = 0; i < 25; i++) tabs.play(4, right);
      tabs.play(200);
      expect(game.console.guests).toHaveLength(0);
    } finally {
      accounts.db.close();
    }
  },
  60_000,
);

withSaves(
  "a guest who reconnects in a menu during a Visit shows the host's field behind it",
  async () => {
    const accounts = new Accounts(openDatabase(":memory:"));
    try {
      const program = loadProgram(DQIX_ROM);
      const host = await open(program, accounts, "f0"),
        guest = await open(program, accounts, "1");
      const visit = Visit.start(host, guest);
      for (let i = 0; i < 700; i++) visit.advance([]);
      const tabs = compare(program, guest, (buttons) => visit.advance([{ buttons: 0 }, { buttons }]));
      tabs.play(30);
      tabs.play(70, x);
      expect(guest.console.memory[OVERLAY]).toBe(2);
      tabs.rejoin();
    } finally {
      accounts.db.close();
    }
  },
  60_000,
);
