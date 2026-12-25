// Run prepare on the retiring build and finish on its replacement. Both
// commands work on new copies. Never load a suspended call on another build.
import { Database } from "bun:sqlite";
import { createHash } from "node:crypto";
import { mkdirSync, renameSync, rmSync } from "node:fs";
import { join } from "node:path";
import { openDatabase } from "../src/accounts.ts";
import { recordMaps } from "../src/collection.ts";
import { type Console, loadProgram, type Program } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { hasQuickSave, SLOT } from "../src/save.ts";
import { readVitals } from "../src/vitals.ts";

function progress(c: Console, save: Uint8Array) {
  const state = 0x020f33d8;
  const party = state + 0x2a04;
  const word = (at: number) => c.view.getUint32(at, true);
  const object = word(state + 8 + 4 * word(state + 0x3ac));
  const vitals = readVitals(c);
  if (!vitals || vitals.battle || !object || !c.game.party_ready(0)) throw new Error("Cannot verify field");
  // A slope can settle a loaded model a few 1/4096 units from its saved location.
  const view = new DataView(save.buffer, save.byteOffset);
  for (let offset = 0; offset < 12; offset += 4) {
    const saved = view.getInt32(SLOT + 27108 + offset, true);
    const current = c.view.getInt32(object + 0x44 + offset, true);
    if (Math.abs(saved - current) > 16) throw new Error("Quick Save position changed");
  }
  const hash = createHash("sha256").update(save).update(JSON.stringify(vitals));
  // Map, story, flags, Hero stats, items, equipment and gold. Exclude
  // transient objects and clocks that the field naturally regenerates.
  for (const [at, size] of [
    [0x020fb3f0, 2],
    [state + 0x5cb0, 16],
    [0x02108844, 0x333],
    [word(object + 0x150), 0x94],
    [party + 0xc, 0x1c8],
    [party + 0x1d4, 0xbd0],
    [party + 0xf68, 8],
  ] as const)
    hash.update(c.memory.subarray(at, at + size));
  return hash.digest("hex");
}

function saved(db: Database, hero: string) {
  const row = db
    .query<{ save: Uint8Array | null }, [string]>("SELECT save FROM heroes WHERE id=? AND deleted IS NULL")
    .get(hero);
  if (!row) throw new Error("Missing Hero");
  return row.save;
}
async function prepare(db: Database, program: Program) {
  db.exec("CREATE TABLE transfer(hero TEXT PRIMARY KEY REFERENCES heroes, expected TEXT NOT NULL)");
  const rows = db
    .query<{ hero: string }, []>("SELECT hero FROM games JOIN heroes ON hero=id WHERE deleted IS NULL")
    .all();
  for (const { hero } of rows) {
    const save = saved(db, hero);
    const game = await Game.open(db, program, hero, save);
    const fresh = game.console.portable(save);
    if (!fresh) throw new Error("Return every Hero to a controllable field on the old build first");
    const expected = progress(game.console, fresh);
    db.transaction(() => {
      db.query("INSERT INTO transfer VALUES(?,?)").run(hero, expected);
      db.query(`UPDATE heroes SET backup=coalesce(backup,save),save=?,
        updated=coalesce((SELECT updated FROM profiles WHERE hero=heroes.id),updated)
        WHERE id=?`).run(fresh, hero);
      recordMaps(db, hero, fresh);
      // A staging copy must not be playable by mistake.
      db.query("UPDATE games SET version='pending' WHERE hero=?").run(hero);
    })();
  }
  return rows.length;
}

async function finish(db: Database, program: Program) {
  const rows = db.query<{ hero: string; expected: string }, []>("SELECT hero,expected FROM transfer").all();
  for (const { hero, expected } of rows) {
    const save = saved(db, hero);
    if (!save || !hasQuickSave(save)) throw new Error("Missing Quick Save");
    db.transaction(() => {
      for (const table of ["inputs", "backgrounds", "profiles"])
        db.query(`DELETE FROM ${table} WHERE hero=?`).run(hero);
      if (!db.query("DELETE FROM games WHERE hero=? AND version='pending'").run(hero).changes)
        throw new Error("Staged game changed");
    })();
    // Exercise the real boot and Continue path without writing input or
    // choosing a language for the player on their next connection.
    const { console: c } = await Game.open(db, program, hero, save);
    for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
    // The first controllable frame can still show just the leader.
    // Wait for the field order to include every active companion.
    const active = c.view.getUint8(0x020f33d8 + 0x2a04 + 0xf7c);
    for (let i = 0; i < 60 && readVitals(c)?.members.length !== active; i++) c.frame({ buttons: 0 });
    // Serialize the new live party independently. WriteSaveData writes
    // standby and active records in logical order, then held items, bags,
    // equipment, key items, gold and tricks, up to the return zone.
    const reloaded = c.portable(save);
    const party = (bytes: Uint8Array) => bytes.subarray(SLOT + 0x88, SLOT + 0x88 + 0x2c4c);
    if (!reloaded || Buffer.compare(party(save), party(reloaded)) || progress(c, save) !== expected)
      throw new Error("Progress changed on the new build");
    db.query("DELETE FROM games WHERE hero=?").run(hero);
  }
  if (db.query("SELECT 1 FROM games JOIN heroes ON hero=id WHERE deleted IS NULL").get())
    throw new Error("Unprepared checkpoint");
  db.exec("DROP TABLE transfer");
  return rows.length;
}

/** The server must be stopped throughout. Publish only a closed, checked copy. */
export async function upgrade(
  step: "prepare" | "finish",
  program: Program,
  source: string,
  directory: string,
) {
  const original = new Database(source, { readonly: true, strict: true });
  const revision = () =>
    original.query<{ data_version: number }, []>("PRAGMA data_version").get()?.data_version;
  try {
    const before = revision();
    if (original.query("SELECT 1 FROM seats").get()) throw new Error("End all Visits first");
    mkdirSync(directory, { mode: 0o700 });
    try {
      const file = join(directory, "working.sqlite");
      original.query("VACUUM INTO ?").run(file);
      const db = openDatabase(file, step === "finish" ? "upgrade-copy" : "live");
      let count: number;
      try {
        count = await (step === "prepare" ? prepare : finish)(db, program);
        if (
          db.query("PRAGMA foreign_key_check").get() ||
          db.query<{ integrity_check: string }, []>("PRAGMA integrity_check").get()?.integrity_check !== "ok"
        )
          throw new Error("Invalid copy");
        db.exec("PRAGMA wal_checkpoint(TRUNCATE); PRAGMA journal_mode=DELETE");
      } finally {
        db.close();
      }
      if (revision() !== before) throw new Error("Source changed during upgrade");
      const path = join(directory, step === "prepare" ? "pending.sqlite" : "preview.sqlite");
      renameSync(file, path);
      return { path, count };
    } catch (error) {
      rmSync(directory, { recursive: true, force: true });
      throw error;
    }
  } finally {
    original.close();
  }
}

if (import.meta.main) {
  const [step, source, directory] = process.argv.slice(2);
  if ((step !== "prepare" && step !== "finish") || !source || !directory)
    throw new Error("Usage: upgrade.ts prepare|finish SOURCE_DB NEW_DIRECTORY");
  const program = loadProgram(
    join(import.meta.dir, "../../game/build"),
    process.env.DQIX_ROM ?? "rom/dqix.nds",
  );
  const { count, path } = await upgrade(step, program, source, directory);
  console.log(`${count} Heroes, ${path}`);
}
