import { expect, setSystemTime, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, loadProgram, type Program } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { canJoin } from "../src/online.ts";
import { hostOf, Visit } from "../src/visit.ts";
import { upgrade } from "../tools/upgrade.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
async function ready(ac: Accounts, p: Program, name: string) {
  const save = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
  const { id } = ac.provision(save);
  const hero = ac.list(id)[0]?.id;
  if (!hero) throw new Error("Missing Hero");
  const game = await Game.open(ac.db, p, hero, save);
  for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
    game.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
  expect(game.console.game.party_ready(0)).toBe(1);
  return { game, id, save };
}

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a Visit commits all players together and survives a restart and an interrupted write",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "visit-"));
    const path = join(root, "visit.sqlite");
    let db = openDatabase(path);
    try {
      const p = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
      const ac = new Accounts(db);
      const a = await ready(ac, p, "f0"),
        b = await ready(ac, p, "1");
      const host = a.game.hero,
        guest = b.game.hero;
      let visit = Visit.start(a.game, b.game);
      expect(hostOf(db, guest)).toBe(host);
      await expect(upgrade("prepare", p, path, join(root, "stage"))).rejects.toThrow("End all Visits");
      expect(a.game.console.portable(a.save)).toBeUndefined();
      expect(b.game.console.portable(b.save)).toBeUndefined();
      expect(ac.remove(b.id, guest)).toBe(0);
      await expect(Game.open(db, p, guest, b.save)).rejects.toThrow("Visit");
      for (let i = 0; i < 38; i++) visit.advance([]);
      const initial = () =>
        Array.from(visit.seats, ([slot, player]) => ({
          slot,
          hero: player.hero,
          frame: player.frame,
          state: player.console.state(),
        }));
      async function reopen(expected = initial()) {
        db.close();
        db = openDatabase(path);
        visit = await Visit.open(db, p, host);
        const actual = initial();
        expect(actual.length).toBe(expected.length);
        for (const [i, row] of actual.entries()) {
          const other = expected[i];
          if (!other) throw new Error("Missing player");
          expect(row.slot).toBe(other.slot);
          expect(row.hero).toBe(other.hero);
          expect(row.frame).toBe(other.frame);
          expect(Buffer.compare(row.state, other.state)).toBe(0);
        }
      }
      await reopen();
      for (let i = 0; i < 300; i++)
        visit.advance([{ buttons: i > 205 ? BUTTONS.left : 0 }, { buttons: i > 250 ? BUTTONS.up : 0 }]);
      const before = initial();
      db.exec(
        `CREATE TEMP TRIGGER fail BEFORE UPDATE OF frame ON games WHEN OLD.hero='${guest}' BEGIN SELECT RAISE(ABORT,'disk error'); END`,
      );
      expect(() => visit.advance([])).toThrow("disk error");
      await reopen(before);
      const home = visit.leave(1);
      expect(hostOf(db, guest)).toBeUndefined();
      expect(
        Buffer.compare((await Game.open(db, p, guest, b.save)).console.state(), home.console.state()),
      ).toBe(0);
      await reopen();
      for (let i = 0; i < 200 && visit.seats.size; i++) visit.advance([]);
      expect(hostOf(db, host)).toBeUndefined();
      expect(
        Buffer.compare((await Game.open(db, p, host, a.save)).console.state(), visit.host.console.state()),
      ).toBe(0);
    } finally {
      db.close();
      rmSync(root, { recursive: true });
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a guest finishes the turn and goes home before the host returns to the results",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const p = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
      const accounts = new Accounts(db);
      setSystemTime(new Date(1760000000000));
      const host = await ready(accounts, p, "f0"),
        guest = await ready(accounts, p, "f1");
      let group = Visit.start(host.game, guest.game);
      const { right, left, up, down, a } = BUTTONS;
      const path = [left, left | up, right | up, right | down, right, right | up, right, up];
      for (let i = 0; i < 600; i++) group.advance([]);
      for (let i = 0; i < 800 && group.host.console.memory[0x02108eac] === 255; i++) {
        const buttons = path[Math.floor(i / 80) % path.length] ?? 0;
        group.advance([{ buttons }, { buttons }]);
      }
      const confirmGuest = (i: number) => group.advance([{ buttons: 0 }, { buttons: i % 20 < 5 ? a : 0 }]);
      for (let i = 0; i < 700 && !group.canSuspend([0]); i++) confirmGuest(i);
      expect(group.canSuspend([0])).toBe(true);
      const resume = () => Visit.open(db, p, host.game.hero);
      db.exec("CREATE TEMP TRIGGER fail BEFORE INSERT ON seats BEGIN SELECT RAISE(ABORT,'disk error'); END");
      expect(() => group.suspend([0])).toThrow("disk error");
      db.exec("DROP TRIGGER fail");
      group = await resume();
      expect(group.suspend([0])).toBe(true);
      group = await resume();
      expect(group.canSuspend([0])).toBe(false);
      for (let i = 0; i < 1200 && !group.seats.get(1)?.console.game.party_field_ready(); i++) confirmGuest(i);
      expect(group.seats.get(1)?.console.game.party_field_ready()).toBe(1);
      expect(group.host.console.game.party_field_ready()).toBe(0);
      const returned = group.leave(1);
      const home = await Game.open(db, p, guest.game.hero, guest.save);
      expect(Buffer.compare(home.console.state(), returned.console.state())).toBe(0);
      group = await resume();
      for (let i = 0; i < 800 && group.seats.size; i++) group.advance([{ buttons: i % 30 < 4 ? a : 0 }]);
      expect(group.seats.size).toBe(0);
      expect(group.host.console.game.party_ready(0)).toBe(1);
      const solo = await Game.open(db, p, host.game.hero, host.save);
      expect(Buffer.compare(solo.console.state(), group.host.console.state())).toBe(0);
    } finally {
      setSystemTime();
      db.close();
    }
  },
  20000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a church save and matching regional chapters cannot bypass the main story's inn unlock",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const p = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
      const ac = new Accounts(db);
      const { game: host } = await ready(ac, p, "f0");
      const { game: guest } = await ready(ac, p, "1");
      expect(canJoin([host], guest)).toBeUndefined();
      for (const game of [host, guest]) {
        game.console.memory.set([2, 7, 1], 0x02108844);
        expect(canJoin([host], guest)).toContain("Pavo");
        game.console.memory.set([3, 0, 1], 0x02108844);
        expect(canJoin([host], guest)).toContain("Pavo");
        game.console.memory.set([3, 1, 1], 0x02108844);
        expect(canJoin([host], guest)).toBeUndefined();
      }
      guest.console.view.setUint32(0x020f33d8 + 0x5cb0, 4, true);
      expect(canJoin([host], guest)).toContain("different points");
    } finally {
      db.close();
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a Visit restocks together after a menu closes, including after replay",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const friday = Date.UTC(2026, 11, 25, 8);
      setSystemTime(new Date(friday - 60000));
      const p = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
      const ac = new Accounts(db);
      const { game: host } = await ready(ac, p, "f0");
      const { game: guest } = await ready(ac, p, "1");
      const block = 0x020f33d8 + 0x5e6c;
      const shop = (g: Game) => g.console.memory.slice(block + 4, block + 0xf8);
      const price = (g: Game) => g.console.view.getUint32(block + 8, true) >>> 7;
      const home = shop(guest);
      p.sales = Array.from({ length: 52 }, (_, j) =>
        Array.from({ length: 6 }, (_, i) => [
          host.console.view.getUint16(0x020f33d8 + 0x2a10 + 2 * i, true),
          1,
          100 + j,
        ]),
      );
      let visit = Visit.start(host, guest);
      for (let i = 0; i < 800; i++) visit.advance([]);
      expect(shop(host)).toEqual(shop(guest));
      const before = price(host);
      for (let i = 0; i < 100; i++) visit.advance([{ buttons: i < 5 ? BUTTONS.x : 0 }]);
      expect(host.console.game.party_field_ready()).toBe(0);
      setSystemTime(new Date(friday + 1000));
      visit = await Visit.open(db, p, host.hero);
      for (let i = 0; i < 50; i++) visit.advance([]);
      expect(price(visit.host)).toBe(before);
      for (let i = 0; i < 300 && price(visit.host) === before; i++)
        visit.advance([{ buttons: i % 60 < 5 ? BUTTONS.b : 0 }]);
      expect(price(visit.host)).not.toBe(before);
      const expected = shop(visit.host);
      setSystemTime(new Date(friday - 60000));
      visit = await Visit.open(db, p, host.hero);
      for (const g of visit.seats.values()) expect(shop(g)).toEqual(expected);
      expect(shop(visit.leave(1))).toEqual(home);
    } finally {
      setSystemTime();
      db.close();
    }
  },
);
