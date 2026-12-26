import { Database } from "bun:sqlite";
import { expect, spyOn, test } from "bun:test";
import {
  cpSync,
  existsSync,
  mkdirSync,
  mkdtempSync,
  readFileSync,
  rmSync,
  symlinkSync,
  writeFileSync,
} from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, Console, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { start } from "../src/main.ts";
import { previousReleases, releaseFor } from "../src/releases.ts";
import { hasQuickSave, SLOT } from "../src/save.ts";
import { Visit } from "../src/visit.ts";
import { readVitals } from "../src/vitals.ts";
import { backup } from "../tools/backup.ts";
import { upgrade } from "../tools/upgrade.ts";

const { DQIX_BASE_SAVE = "", DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a build change requires a fresh, verified field save and leaves the old session intact",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "upgrade-"));
    const source = join(root, "old.sqlite"),
      pending = join(root, "stage"),
      ready = join(root, "ready");
    const db = openDatabase(source);
    try {
      const program = loadProgram(DQIX_ROM);
      const old = program.version;
      const accounts = new Accounts(db);
      const save = readFileSync(DQIX_BASE_SAVE);
      const u = accounts.provision(save);
      const token = accounts.signIn(u.code);
      const id = accounts.list(u.id)[0]?.id;
      if (!id || !token) throw new Error("Missing Hero");
      const session = await Game.open(db, program, id, save);
      const early = await upgrade("prepare", program, source, join(root, "early"));
      expect(early.deferred).toBe(1);
      expect(() => openDatabase(early.path)).toThrow("Unfinished upgrade");
      for (let i = 0; i < 1200; i++) session.advance({ buttons: i < 330 && i % 60 < 4 ? 1 : 0 });
      expect(session.console.game.party_ready(0)).toBe(1);
      const last = session.console.state();
      // A late commit from a writer during replay invalidates the whole copy.
      const writing = upgrade("prepare", program, source, pending);
      accounts.provision();
      await expect(writing).rejects.toThrow("Source changed");
      expect(existsSync(pending)).toBe(false);
      const trap = spyOn(Console.prototype, "portable").mockImplementationOnce(() => {
        throw new WebAssembly.RuntimeError("writer");
      });
      try {
        const kept = await upgrade("prepare", program, source, join(root, "trapped"));
        expect(kept.deferred).toBe(1);
        expect((await upgrade("finish", program, kept.path, join(root, "retained"))).deferred).toBe(1);
      } finally {
        trap.mockRestore();
      }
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
      const held = await upgrade("prepare", program, source, failed);
      expect(held.deferred).toBe(1);
      expect(held.count).toBe(0);
    } finally {
      db.close();
      rmSync(root, { recursive: true, force: true });
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a live backup restores exact inputs and a mixed upgrade retains only the unsafe game",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "releases-"));
    const source = join(root, "live.sqlite");
    const db = openDatabase(source);
    try {
      // Use a separate source tree, including its own replay and game classes.
      const repo = join(import.meta.dir, "../..");
      for (const dir of ["server/src", "packages/rom/src", "packages/sound/src", "packages/wire/src"])
        cpSync(join(repo, dir), join(root, dir), { recursive: true });
      symlinkSync(join(repo, "server/node_modules"), join(root, "server/node_modules"));
      mkdirSync(join(root, "game"));
      symlinkSync(process.env.DQIX_BUILD ?? join(repo, "game/build"), join(root, "game/build"));
      // The pinned release uses its own build and source hash.
      writeFileSync(join(root, "server/src/revision.ts"), "export {};");
      // Optionally exercise a real retiring release, including its original
      // server code and binary, instead of the separately hashed test copy.
      const previous = await previousReleases(DQIX_ROM, process.env.DQIX_TEST_RELEASE || root);
      const old = [...previous.values()][0];
      if (!old) throw new Error("No previous build");
      const next = loadProgram(DQIX_ROM);
      expect(old.program.version).not.toBe(next.version);
      const accounts = new Accounts(db);
      const save = readFileSync(DQIX_BASE_SAVE);
      const { id } = accounts.provision();
      const a = accounts.create(id, save)?.id;
      const b = accounts.create(id, save)?.id;
      if (!a || !b) throw new Error("Missing Heroes");
      const first = await old.Game.open(db, old.program, a, save);
      const second = await old.Game.open(db, old.program, b, save);
      for (let i = 0; i < 1200; i++) first.advance({ buttons: i < 330 && i % 60 < 4 ? 1 : 0 });
      for (let i = 0; i < 17; i++) second.advance({ buttons: i % 6 < 3 ? 1 : 0 });
      const state = second.console.state();
      const snapshot = await backup(source, join(root, "backup"));
      await expect(backup(source, join(root, "backup"))).rejects.toThrow();
      second.advance({ buttons: 0 });
      const restored = await backup(snapshot.path, join(root, "rollback"));
      const prior = openDatabase(restored.path);
      try {
        const game = await old.Game.open(prior, old.program, b, save);
        expect(game.frame).toBe(17);
        expect(Buffer.compare(state, game.console.state())).toBe(0);
        game.advance({ buttons: 0 });
        expect(Buffer.compare(second.console.state(), game.console.state())).toBe(0);
      } finally {
        prior.close();
      }
      const stage = await upgrade("prepare", next, source, join(root, "stage"), previous);
      expect(stage.count).toBe(1);
      expect(stage.deferred).toBe(1);
      await expect(upgrade("finish", next, stage.path, join(root, "bad"))).rejects.toThrow(
        "Missing previous",
      );
      expect(existsSync(join(root, "bad"))).toBe(false);
      const done = await upgrade("finish", next, stage.path, join(root, "done"), previous);
      const copy = openDatabase(done.path);
      try {
        expect(() => start(next, new Accounts(copy), { port: 0, site: root })).toThrow("Missing previous");
        expect(releaseFor(copy, a, next, previous).program).toBe(next);
        const release = releaseFor(copy, b, next, previous);
        expect(release).toBe(old);
        const resumed = await release.Game.open(copy, release.program, b, save);
        expect(Buffer.compare(second.console.state(), resumed.console.state())).toBe(0);
        for (let i = 0; i < 1200; i++) resumed.advance({ buttons: i < 330 && i % 60 < 4 ? 1 : 0 });
        const later = await upgrade("prepare", next, done.path, join(root, "later"), previous);
        expect(later.deferred).toBe(0);
        expect(later.count).toBe(1);
        expect((await upgrade("finish", next, later.path, join(root, "final"))).count).toBe(1);
      } finally {
        copy.close();
      }
    } finally {
      db.close();
      rmSync(root, { recursive: true, force: true });
    }
  },
  60000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a retained Visit must be able to restore the disconnected guest's home",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "upgrade-visit-"));
    const source = join(root, "visit.sqlite");
    const db = openDatabase(source);
    try {
      const program = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      async function ready(name: string) {
        const save = readFileSync(join(DQIX_PARTY_SAVES, name));
        const { id } = accounts.provision(save);
        const hero = accounts.list(id)[0]?.id;
        if (!hero) throw new Error("Missing Hero");
        const game = await Game.open(db, program, hero, save);
        for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
          game.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
        return game;
      }
      const host = await ready("f0.sav");
      const guest = await ready("1.sav");
      const home = guest.console.state();
      Visit.start(host, guest);
      db.exec("UPDATE seats SET home=NULL WHERE slot=1");
      await expect(backup(source, join(root, "bad-backup"))).rejects.toThrow("guest home");
      // The Visit replays normally even with a home from a different build.
      home[16] = (home[16] ?? 0) ^ 1;
      db.query("UPDATE seats SET home=? WHERE slot=1").run(Bun.zstdCompressSync(home));
      const stage = await upgrade("prepare", program, source, join(root, "stage"));
      expect(stage.deferred).toBe(2);
      const readyPath = join(root, "ready");
      await expect(upgrade("finish", program, stage.path, readyPath)).rejects.toThrow("another build");
      expect(existsSync(readyPath)).toBe(false);
    } finally {
      db.close();
      rmSync(root, { recursive: true });
    }
  },
  30000,
);

test("invalid backups never publish a partial restore or overwrite an existing destination", async () => {
  const root = mkdtempSync(join(tmpdir(), "backup-"));
  const file = join(root, "source.sqlite");
  const target = join(root, "restored");
  const db = openDatabase(file);
  try {
    const accounts = new Accounts(db);
    const hero = accounts.create(accounts.provision().id);
    if (!hero) throw new Error("No Hero");
    db.query("INSERT INTO games VALUES (?,'test',0,0,'')").run(hero.id);
    await expect(backup(file, target)).rejects.toThrow("checkpoint");
    expect(existsSync(target)).toBe(false);
    db.exec("DELETE FROM games");
    const result = await backup(file, target);
    const prior = readFileSync(result.path);
    await expect(backup(file, target)).rejects.toThrow();
    expect(readFileSync(result.path)).toEqual(prior);
    db.exec("CREATE TABLE transfer(hero TEXT PRIMARY KEY)");
    const stage = join(root, "stage");
    await expect(backup(file, stage)).rejects.toThrow("Unfinished upgrade");
    expect(existsSync(stage)).toBe(false);
  } finally {
    db.close();
    rmSync(root, { recursive: true });
  }
});
