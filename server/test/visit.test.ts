import { expect, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { hostOf, Visit } from "../src/visit.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a Visit commits all players together and survives a restart and an interrupted write",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "visit-"));
    const path = join(root, "visit.sqlite");
    let db = openDatabase(path);
    try {
      const p = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
      const ac = new Accounts(db);
      async function ready(name: string) {
        const save = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
        const { id } = ac.provision(save);
        const hero = ac.list(id)[0]?.id;
        if (!hero) throw new Error("Missing Hero");
        const game = await Game.open(db, p, hero, save);
        for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
          game.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
        expect(game.console.game.party_ready(0)).toBe(1);
        return { game, id, save };
      }
      const a = await ready("f0"),
        b = await ready("1");
      const host = a.game.hero,
        guest = b.game.hero;
      let visit = Visit.start(a.game, b.game);
      expect(hostOf(db, guest)).toBe(host);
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
