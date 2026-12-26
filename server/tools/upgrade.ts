// Run both steps with the replacement tool and keep retiring builds available. Both
// commands work on new copies. Never load a suspended call on another build.
import type { Database } from "bun:sqlite";
import { createHash } from "node:crypto";
import { openDatabase } from "../src/accounts.ts";
import { recordMaps } from "../src/collection.ts";
import { type Console, loadProgram, type Program } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { previousReleases, type Release, releaseFor } from "../src/releases.ts";
import { hasQuickSave, SLOT } from "../src/save.ts";
import { hostOf } from "../src/visit.ts";
import { readVitals } from "../src/vitals.ts";
import { copyDatabase } from "./backup.ts";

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
type Previous = ReadonlyMap<string, Release>;
async function prepare(db: Database, program: Program, previous?: Previous) {
  db.exec("CREATE TABLE transfer(hero TEXT PRIMARY KEY REFERENCES heroes, expected TEXT NOT NULL)");
  const rows = db
    .query<{ hero: string }, []>("SELECT hero FROM games JOIN heroes ON hero=id WHERE deleted IS NULL")
    .all();
  let deferred = 0;
  for (const { hero } of rows) {
    const release = releaseFor(db, hero, program, previous);
    const hold = () => {
      db.query("INSERT INTO transfer VALUES(?,?)").run(hero, `hold:${release.program.version}`);
      deferred++;
    };
    const host = hostOf(db, hero);
    if (host) {
      if (host === hero) await release.Visit.open(db, release.program, host);
      hold();
      continue;
    }
    const save = saved(db, hero);
    const game = await release.Game.open(db, release.program, hero, save);
    let fresh: Uint8Array | undefined;
    try {
      fresh = game.console.portable(save);
    } catch {
      // Only the isolated export failed. Preserve the replayable game.
      console.warn("Quick Save export failed. Keeping the original checkpoint.");
    }
    if (!fresh) {
      hold();
      continue;
    }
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
  return { count: rows.length - deferred, deferred };
}

async function finish(db: Database, program: Program, previous?: Previous) {
  const rows = db.query<{ hero: string; expected: string }, []>("SELECT hero,expected FROM transfer").all();
  let deferred = 0;
  for (const { hero, expected } of rows) {
    const save = saved(db, hero);
    if (expected.startsWith("hold:")) {
      const release = releaseFor(db, hero, program, previous);
      if (
        expected !== `hold:${release.program.version}` ||
        !db.query("SELECT 1 FROM games WHERE hero=?").get(hero)
      )
        throw new Error("Deferred version changed");
      const host = hostOf(db, hero);
      if (!host) await release.Game.open(db, release.program, hero, save);
      else if (host === hero) {
        const visit = await release.Visit.open(db, release.program, host);
        // Opening a Visit replays the group but doesn't load a guest's
        // solo checkpoint until departure. Test it on the disposable seat.
        const homes = db
          .query<{ slot: number; home: Uint8Array }, [string]>(
            "SELECT slot,home FROM seats WHERE host=? AND slot<>0",
          )
          .all(host);
        for (const { slot, home } of homes) {
          const guest = visit.seats.get(slot);
          if (!guest || !home) throw new Error("Missing guest home");
          guest.console.restore(Bun.zstdDecompressSync(home));
        }
      }
      deferred++;
      continue;
    }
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
  if (
    db
      .query(`SELECT 1 FROM games g JOIN heroes h ON g.hero=h.id
    WHERE h.deleted IS NULL AND NOT EXISTS (
      SELECT 1 FROM transfer t WHERE t.hero=g.hero AND t.expected='hold:' || g.version)`)
      .get()
  )
    throw new Error("Unprepared checkpoint");
  db.exec("DROP TABLE transfer");
  return { count: rows.length - deferred, deferred };
}

/** The server must be stopped throughout. Publish only a closed, checked copy. */
export async function upgrade(
  step: "prepare" | "finish",
  program: Program,
  source: string,
  directory: string,
  previous?: Previous,
) {
  const name = step === "prepare" ? "pending.sqlite" : "preview.sqlite";
  const { path, result } = await copyDatabase(source, directory, name, async (file) => {
    const db = openDatabase(file, step === "finish" ? "upgrade-copy" : "prepare-copy");
    try {
      return await (step === "prepare" ? prepare : finish)(db, program, previous);
    } finally {
      db.close();
    }
  });
  if (!result) throw new Error("Upgrade failed");
  return { path, ...result };
}

if (import.meta.main) {
  const [step, source, directory] = process.argv.slice(2);
  if ((step !== "prepare" && step !== "finish") || !source || !directory)
    throw new Error("Usage: upgrade.ts prepare|finish SOURCE_DB NEW_DIRECTORY");
  const rom = process.env.DQIX_ROM ?? "rom/dqix.nds";
  const { count, deferred, path } = await upgrade(
    step,
    loadProgram(rom),
    source,
    directory,
    await previousReleases(rom),
  );
  console.log(`${count} transferred, ${deferred} retained on their original build, ${path}`);
}
