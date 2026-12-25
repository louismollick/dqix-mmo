import { Database } from "bun:sqlite";
import { expect, spyOn, test } from "bun:test";
import { existsSync, mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { Console, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { hasQuickSave, SLOT } from "../src/save.ts";
import { readVitals } from "../src/vitals.ts";
import { upgrade } from "../tools/upgrade.ts";

const { DQIX_BASE_SAVE = "", DQIX_ROM = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a build change requires a fresh, verified field save and leaves the old session intact",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "upgrade-"));
    const source = join(root, "old.sqlite"),
      pending = join(root, "stage"),
      ready = join(root, "ready");
    const db = openDatabase(source);
    try {
      const program = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
      const old = program.version;
      const accounts = new Accounts(db);
      const save = readFileSync(DQIX_BASE_SAVE);
      const u = accounts.provision(save);
      const token = accounts.signIn(u.code);
      const id = accounts.list(u.id)[0]?.id;
      if (!id || !token) throw new Error("Missing Hero");
      const session = await Game.open(db, program, id, save);
      await expect(upgrade("prepare", program, source, pending)).rejects.toThrow("controllable");
      expect(existsSync(pending)).toBe(false);
      for (let i = 0; i < 1200; i++) session.advance({ buttons: i < 330 && i % 60 < 4 ? 1 : 0 });
      expect(session.console.game.party_ready(0)).toBe(1);
      const last = session.console.state();
      // A late commit from a writer during replay invalidates the whole copy.
      const writing = upgrade("prepare", program, source, pending);
      accounts.provision();
      await expect(writing).rejects.toThrow("Source changed");
      expect(existsSync(pending)).toBe(false);
      const staged = await upgrade("prepare", program, source, pending);
      expect(staged.count).toBe(1);
      await expect(upgrade("prepare", program, source, pending)).rejects.toThrow();
      expect(existsSync(staged.path)).toBe(true);
      // Simulate a transfer produced by the previous layout, with state
      // embedded in games. A normal open must leave it usable by that build.
      const legacy = new Database(staged.path);
      legacy.exec(`ALTER TABLE games ADD COLUMN state BLOB;
        UPDATE games SET state=(SELECT state FROM snapshots WHERE snapshots.hero=games.hero);
        DROP TABLE snapshots`);
      const snapshot = () => legacy.query<{ state: Uint8Array }, []>("SELECT state FROM games").get()?.state;
      const before = snapshot();
      expect(before?.length).toBeGreaterThan(0);
      expect(() => openDatabase(staged.path)).toThrow("Old checkpoint layout");
      expect(snapshot()).toEqual(before);
      legacy.close();
      program.version = "ff".repeat(32);
      await expect(Game.open(db, program, id, save)).rejects.toThrow("previous game build");
      const result = await upgrade("finish", program, staged.path, ready);
      expect(result.count).toBe(1);
      const next = openDatabase(result.path);
      try {
        const migrated = new Accounts(next);
        expect(migrated.authenticate(token)).toBe(u.id);
        expect(migrated.list(u.id)[0]?.updated).toBe(accounts.list(u.id)[0]?.updated);
        expect(next.query("SELECT 1 FROM games").get()).toBeNull();
        const exported = migrated.hero(u.id, id)?.save;
        if (!exported) throw new Error("Expected an upgrade save");
        expect(hasQuickSave(exported)).toBe(true);
        expect(Buffer.compare(exported.subarray(0, SLOT), save.subarray(0, SLOT))).toBe(0);
        const backup = next.query<{ backup: Uint8Array }, []>("SELECT backup FROM heroes").get()?.backup;
        expect(backup).toEqual(new Uint8Array(save));
        const game = await Game.open(next, program, id, exported, 2);
        for (let i = 0; i < 1500 && !game.console.game.party_ready(0); i++)
          game.advance({ buttons: i % 60 < 4 ? 1 : 0 });
        expect(game.console.game.party_ready(0)).toBe(1);
        for (let i = 0; i < 30; i++) game.advance({ buttons: 0 });
        expect(readVitals(game.console)).toEqual(readVitals(session.console));
      } finally {
        next.close();
      }
      // Simulate a bad loader. The staged bytes and visible level are unchanged.
      const original = Console.prototype.portable;
      const writer = spyOn(Console.prototype, "portable").mockImplementation(function (this: Console, save) {
        const word = (at: number) => this.view.getUint32(at, true);
        const state = 0x020f33d8;
        const member = word(word(state + 8 + 4 * word(state + 0x3ac)) + 0x150);
        const xp = member + 0x138 + 4 * word(member + 0x950);
        this.view.setUint32(xp, word(xp) + 1, true);
        return original.call(this, save);
      });
      try {
        const lost = join(root, "xp");
        await expect(upgrade("finish", program, staged.path, lost)).rejects.toThrow("Progress changed");
        expect(writer).toHaveBeenCalledTimes(1);
        expect(existsSync(lost)).toBe(false);
      } finally {
        writer.mockRestore();
      }
      const stage = new Database(staged.path);
      expect(stage.query("SELECT 1 FROM pragma_table_info('games') WHERE name='state'").get()).not.toBeNull();
      stage.exec("UPDATE transfer SET expected='changed'");
      stage.close();
      const failed = join(root, "rejected");
      await expect(upgrade("finish", program, staged.path, failed)).rejects.toThrow("Progress changed");
      expect(existsSync(failed)).toBe(false);
      program.version = old;
      const reopened = await Game.open(db, program, id, save);
      expect(Buffer.compare(last, reopened.console.state())).toBe(0);
      expect(accounts.hero(u.id, id)?.save).toEqual(new Uint8Array(save));
      for (let i = 0; i < 100; i++) reopened.advance({ buttons: i < 4 ? 1024 : 0 });
      expect(reopened.console.memory[0x01ffd364]).toBe(2);
      await expect(upgrade("prepare", program, source, failed)).rejects.toThrow("controllable");
      expect(existsSync(failed)).toBe(false);
    } finally {
      db.close();
      rmSync(root, { recursive: true, force: true });
    }
  },
  30000,
);
