import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { member, strings } from "../../client/src/game/menu-data.ts";
import { Geometry } from "../../client/src/render/geometry.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, Console, type Language, loadProgram, type Program } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { shownBy } from "../src/picture.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
const withInn = test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES);
const save = (index: number) => readFileSync(join(DQIX_PARTY_SAVES, `${index}.sav`));
const idle = { buttons: 0 };
function boot(program: Program, save: Uint8Array, language: Language = 1) {
  const c = new Console(program, { save, bootTime: 1760000000, language });
  for (let i = 0; i < 2000 && !c.guestbook; i++) c.frame({ buttons: i >= 600 && i % 200 < 5 ? 1 : 0 });
  expect(c.guestbook).toBeGreaterThan(0);
  return c;
}
function stats(c: Console, book = c.guestbook) {
  const read = (at: number) => c.view.getUint32(at, true);
  return [read(book + 0x1b34), read(book + 0x1b38), (read(0x020f33d8 + 0x7550) >>> 9) & 16383];
}

withInn(
  "Pavo greets solo heroes in every language without offering wireless or saving",
  () => {
    const program = loadProgram(DQIX_ROM);
    const { right, up, a, b, down } = BUTTONS;
    for (const language of [1, 2, 3, 4, 5] as const) {
      const c = boot(program, save(1), language);
      const word = (at: number) => c.view.getUint32(at, true);
      const state = 0x020f33d8;
      const resources = word(state);
      const talk = word(resources + 0x3710);
      const task = word(resources + 0x3b00);
      function hold(buttons: number, frames: number) {
        for (let i = 0; i < frames; i++) c.frame({ buttons });
      }
      hold(0, 100);
      hold(right, 62);
      hold(up, 30);
      hold(0, 20);
      const writes = c.saveWrites;
      for (let visit = 0; visit < 3; visit++) {
        hold(a, 4);
        hold(0, 24);
        expect(word(talk + 0x124)).toBe(217);
        expect(word(talk + 0x11c)).toBe(5); // Reading the dialogue.
        for (let i = 0; i < 900 && !c.game.party_ready(0); i++) {
          expect(word(task + 0x24)).toBe(0);
          c.frame({ buttons: i % 40 < 4 ? b : 0 });
        }
        expect(c.game.party_ready(0)).toBeTruthy();
        hold(0, 40);
      }
      const z = () => word(word(state + 8) + 0x4c);
      const before = z();
      hold(down, 24);
      expect(z()).not.toBe(before);
      expect(c.saveWrites).toBe(writes);
    }
  },
  30000,
);

withInn(
  "a real guest, with or without a cleared map, survives a portable save",
  () => {
    const program = loadProgram(DQIX_ROM);
    const a = boot(program, save(1)),
      b = boot(program, save(2));
    const card = { player: b, greeting: true };
    const book = a.guestbook;
    const before = a.state();
    expect(a.canvass({ player: a, greeting: true })).toBe(false);
    expect(a.state()).toEqual(before);
    const profile = 0x020f33d8 + 0x569c;
    b.view.setUint32(profile, 0x91000000 | 1999 | (4 << 12) | (19 << 16), true);
    b.memory.set([18, 19, 255, 8, 0, 20, 21, 22], profile + 8);
    expect(b.greeting).toBe("AB 0");
    const source = b.state();
    const map = 0x020f98ce;
    let first = map;
    while (first < map + 99 * 28 && (b.view.getUint8(first) & 7) !== 4) first += 28;
    expect(first).toBeLessThan(map + 99 * 28);
    expect(a.canvass(card)).toBe(true);
    expect(b.state()).toEqual(source);
    expect(stats(a)).toEqual([1, 1, 1]);
    expect(a.memory.slice(book + 20, book + 26)).toEqual(b.playerId.slice());
    expect(a.view.getUint8(book + 11) >>> 7).toBe(1);
    expect(a.view.getUint8(book + 80) & 0x27).toBe(1);
    expect(a.memory.slice(book + 81, book + 108)).toEqual(b.memory.slice(first + 1, first + 28));
    expect(a.view.getUint32(book + 108, true) & 0x901fffff).toBe(2000 | (1 << 12) | (1 << 16));
    expect(a.view.getUint32(book + 112, true) & 0x7ffff).toBe(511 | (300 << 9));
    expect(a.memory.slice(book + 116, book + 124)).toEqual(new Uint8Array([18, 19, 255, 8, 0, 0, 0, 0]));
    const registered = a.state();
    expect(a.canvass(card)).toBe(false);
    expect(a.state()).toEqual(registered);
    const portable = a.portable(save(1));
    if (!portable) throw new Error("Missing export");
    const restored = boot(program, portable);
    expect(stats(restored)).toEqual([1, 1, 1]);
    expect(restored.memory.slice(book, book + 232)).toEqual(a.memory.slice(book, book + 232));
    expect(restored.canvass(card)).toBe(false);
    a.restore(before);
    b.memory.copyWithin(map, first, first + 28);
    b.memory[map - 2] = 1;
    b.memory[map + 21] = 0;
    expect(a.canvass(card)).toBe(true);
    expect(a.view.getUint8(book + 11) >>> 7).toBe(0);
    a.restore(before);
    b.memory.copyWithin(map + 28, first, first + 28);
    b.memory[map + 28 + 21] = 42;
    b.memory[map - 2] = 2;
    expect(a.canvass(card)).toBe(true);
    expect(a.view.getUint8(book + 80 + 21)).toBe(42);
    a.restore(before);
    b.memory[map - 2] = 0;
    a.view.setUint32(book + 0x1b38, 30, true);
    expect(a.canvass(card)).toBe(false);
    a.restore(before);
    expect(a.canvass({ ...card, greeting: false })).toBe(true);
    expect(a.view.getUint8(book + 11) >>> 7).toBe(0);
    expect(a.memory.slice(book + 116, book + 232).some(Boolean)).toBe(false);
  },
  15000,
);

withInn(
  "an inn exchange commits with the frame, rolls back on failure, and stays dismissed",
  async () => {
    const program = loadProgram(DQIX_ROM);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const s = save(1);
      const { id } = accounts.provision(s);
      const hero = accounts.list(id)[0]?.id ?? "";
      const open = () => Game.open(db, program, hero, s);
      let game = await open();
      for (let i = 0; i < 2000 && !game.console.guestbook; i++) game.advance({ buttons: i % 60 < 4 ? 1 : 0 });
      const book = game.console.guestbook;
      expect(book).toBeGreaterThan(0);
      const guests = [{ player: boot(program, save(2)), greeting: true }];
      const count = () => db.query("SELECT * FROM canvassed").all().length;
      db.exec(
        "CREATE TRIGGER fail BEFORE UPDATE OF checkpoint ON games BEGIN SELECT RAISE(ABORT,'disk error'); END",
      );
      expect(() => game.advance(idle, guests)).toThrow("disk error");
      db.exec("DROP TRIGGER fail");
      expect(count()).toBe(0);
      game = await open();
      expect(stats(game.console)).toEqual([0, 0, 0]);
      game.advance(idle, guests);
      expect(count()).toBe(1);
      for (let i = 0; i < 120; i++) game.advance(idle);
      const state = game.console.state();
      game = await open();
      expect(game.console.state()).toEqual(state);
      expect(stats(game.console)).toEqual([1, 1, 1]);
      // Same effect on occupancy and ID as Erinn sending the guest home.
      game.console.memory.fill(0, book, book + 232);
      game.console.view.setUint32(book + 0x1b38, 0, true);
      game.checkpoint();
      game = await open();
      game.advance(idle, guests);
      expect(stats(game.console)).toEqual([1, 0, 1]);
    } finally {
      db.close();
    }
  },
  15000,
);

withInn("all five inn translations use the same numbered rows for reception", () => {
  const { rom } = loadProgram(DQIX_ROM);
  for (let index = 0; index < 5; index++) {
    const choices = strings(member(rom, "data/bin/menu/str_rkm.gp2", [index], 1))(0x5c);
    expect(choices.match(/<N=\d+>/g)).toEqual(["<N=0>", "<N=1>", "<N=2>", "<N=3>"]);
  }
});

withInn(
  "Erinn's guestbook can reconnect over the inn and release its background on exit",
  async () => {
    const program = loadProgram(DQIX_ROM);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const s = save(1);
      const { id } = accounts.provision(s);
      const hero = accounts.list(id)[0]?.id ?? "";
      const open = () => Game.open(db, program, hero, s);
      let game = await open();
      for (let i = 0; i < 2000 && !game.console.guestbook; i++) game.advance({ buttons: i % 60 < 4 ? 1 : 0 });
      game.advance(idle, [{ player: boot(program, save(2)), greeting: true }]);
      // Advance Erinn's single arrival notice before opening the guestbook.
      for (let f = 0; f < 600; f++) {
        const buttons =
          f < 40
            ? 64
            : [60, 120, 180, 240, 300, 360, 480].some((x) => f >= x && f < x + 4)
              ? 1
              : f >= 420 && f < 424
                ? 128
                : 0;
        game.advance({ buttons });
        if (f === 458) {
          const { view, game: wasm } = game.console;
          const manager = view.getUint32(wasm.gList.value + 8, true);
          expect(view.getUint32(manager + 4, true)).toBe(3); // Touch cursor
          expect(view.getUint32(manager + 0x54, true)).toBe(3); // Button cursor
          expect(view.getInt32(wasm.gList.value + 24, true)).toBe(1);
        }
      }
      expect(game.background()).toBeDefined();
      const before = game.console.state();
      game = await open();
      expect(game.console.state()).toEqual(before);
      expect(game.background()).toBeDefined();
      for (let i = 0; i < 600 && !game.console.guestbook; i++) game.advance({ buttons: i % 24 < 4 ? 2 : 0 });
      expect(game.console.guestbook).toBeGreaterThan(0);
      expect(game.background()).toBeUndefined();
    } finally {
      db.close();
    }
  },
  15000,
);

withInn(
  "a carried-over guest cannot return after dismissal, even with no previous server history",
  async () => {
    const p = loadProgram(DQIX_ROM);
    const a = boot(p, save(1)),
      b = boot(p, save(2));
    const card = { player: b, greeting: true };
    expect(a.canvass(card)).toBe(true);
    const portable = a.portable(save(1));
    if (!portable) throw new Error("Missing export");
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const { id } = accounts.provision(portable);
      const hero = accounts.list(id)[0]?.id ?? "";
      const open = () => Game.open(db, p, hero, portable);
      let game = await open();
      for (let i = 0; i < 2000 && !game.console.guestbook; i++) game.advance({ buttons: i % 60 < 4 ? 1 : 0 });
      expect(stats(game.console)).toEqual([1, 1, 1]);
      const book = game.console.guestbook;
      game.console.memory.fill(0, book, book + 232);
      game.console.view.setUint32(book + 0x1b38, 0, true);
      game.checkpoint();
      game = await open();
      game.advance(idle, [card]);
      expect(stats(game.console)).toEqual([1, 0, 1]);
    } finally {
      db.close();
    }
  },
  15000,
);

withInn(
  "occupied slots and guest numbers must agree before the game can choose a bed",
  () => {
    const p = loadProgram(DQIX_ROM);
    const a = boot(p, save(1)),
      b = boot(p, save(2));
    for (let i = 1; i <= 30; i++) {
      b.playerId[0] = i;
      expect(a.canvass({ player: b, greeting: true })).toBe(true);
    }
    expect(stats(a)).toEqual([30, 30, 30]);
    b.playerId[0] = 31;
    const book = a.guestbook;
    a.view.setUint32(book + 0x1b38, 29, true);
    const inconsistent = a.state();
    expect(a.canvass({ player: b, greeting: true })).toBe(false);
    expect(a.state()).toEqual(inconsistent);
    a.view.setUint32(book + 16, 2, true);
    expect(a.canvass({ player: b, greeting: true })).toBe(false);
  },
  15000,
);

withInn(
  "the lounge keeps six guest models across reconnects and frees their slots at every expansion",
  () => {
    const program = loadProgram(DQIX_ROM);
    const c = boot(program, save(1)),
      other = boot(program, save(2));
    const book = c.guestbook;
    for (let i = 0; i < 30; i++) {
      other.playerId[0] = 50 + i;
      expect(c.canvass({ player: other, greeting: true })).toBe(true);
    }
    expect(stats(c, book)).toEqual([30, 30, 30]);
    const level = () => c.view.getUint32(book + 0x1b3c, true);
    expect(level()).toBe(1);
    const encoder = new Encoder(program.art),
      decoder = new Decoder(new ArtReader(program.rom));
    let frame = 0;
    function walk(buttons: number) {
      for (let i = 0; i < 590; i++) {
        c.frame({ buttons: i < 90 ? buttons : 0 });
        frame++;
      }
      return decoder.decode(encoder.encode(shownBy(c, frame), [], 0));
    }
    for (let stage = 1; stage <= 6; stage++) {
      const lounge = walk(BUTTONS.left);
      expect(lounge.guests.length).toBe(6);
      expect(
        lounge.guests.every(
          (m) => m.drawing.length > 0 && new Geometry().run(m).meshes.some(Boolean) && m.textures.length > 0,
        ),
      ).toBe(true);
      if (stage === 1) {
        const same = decoder.decode(encoder.encode(shownBy(c, frame), [], 0));
        expect(same.guests[0]).toBe(lounge.guests[0]);
        const resumed = new Console(program, { bootTime: 1760000000 });
        resumed.restore(c.state());
        const rejoined = new Decoder(new ArtReader(program.rom)).decode(
          new Encoder(program.art).encode(shownBy(resumed, frame), [], 0),
        );
        expect(rejoined.guests).toEqual(lounge.guests);
        expect(rejoined.drawing).toEqual(lounge.drawing);
      }
      const lobby = walk(BUTTONS.right);
      expect(lobby.guests.length).toBe(0);
      expect(level()).toBe(Math.min(6, stage + 1));
      expect(stats(c, book)).toEqual([30, 30, 30]);
    }
  },
  30000,
);

withInn("special guests arrive once and keep consumed events across export and import", () => {
  const program = loadProgram(DQIX_ROM, "");
  const input = save(1);
  const slot = input.subarray(0, 0x8000);
  slot.writeUInt32LE(2, 0x2d08); // Guest 1 already visited.
  slot.writeUInt32LE(0, 0x2d0c);
  slot[0x5a86] = 0;
  slot.writeUInt32LE(Bun.hash.crc32(slot.subarray(136, 28644)), 132);
  const c = boot(program, input);
  function check(c: Console, arrival: number) {
    expect(c.view.getUint32(c.guestbook + 0x1b48, true)).toBe(0xfffffe);
    expect(c.view.getUint32(c.guestbook + 0x1b4c, true)).toBe(0xfffffc);
    expect(c.memory[c.guestbook + 0x1b61]).toBe(arrival);
  }
  check(c, 1);
  c.memory[c.guestbook + 0x1b61] = 0;
  for (let i = 0; i < 60; i++) c.frame(idle);
  const packed = c.portable(input);
  if (!packed) throw Error("Could not export inn");
  check(boot(program, packed), 0);
});
