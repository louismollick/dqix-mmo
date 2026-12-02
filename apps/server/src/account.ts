import { DurableObject } from "cloudflare:workers";
import type { CollectionSummary } from "@dqix-mmo/protocol/collection";
import { type HeroCollection, type HeroRow, MAX_HEROES, type SaveSource } from "@dqix-mmo/protocol/heroes";
import { type HeroSummary, resumeSlot, SAVE_SIZE, summarize } from "@dqix-mmo/protocol/save";
import { page, refresh, summaryJson } from "./collection";
import { type Env, shadowOn } from "./env";
import { report } from "./registry";

/** How old the kept backup may get before the next save replaces it (ms). */
const BACKUP_EVERY_MS = 60 * 60 * 1000;
/** The longest a Visit may take to send a gone player's save (ms): the others play it home first. */
const HOLD_MS = 3 * 60 * 1000;

/**
 * One per account (keyed by PlayerId): its Heroes, each with its save
 * (protocol: packages/protocol/src/heroes.ts).
 *
 * A Hero is played on one device at a time: open() hands out a lease and
 * voids the one before, so the device that lost it gets "taken" on its next
 * write instead of overwriting newer progress.
 *
 * A Visit whose PC for this Hero is gone holds it (hold()) until the other
 * PCs send the save they played home (visitWrite(); with a shadow, its copy
 * stores it), the player stores their own under the same lease, the Visit
 * ends without one, or HOLD_MS pass: meanwhile open() answers "saving", so a
 * reload doesn't start from the save before the Visit and then lose the
 * Visit's earnings to it.
 *
 * Each Hero also keeps one older save (`backup`: the first save after
 * BACKUP_EVERY_MS moves the one it replaces there, so while played it is up
 * to about an hour older than the save) that an admin can put back (restore(),
 * README "Putting a save back"); players don't see it. Anything older
 * (a Hero deleted, a bad save noticed late) is Cloudflare's point-in-time
 * recovery of the whole account (same section).
 *
 * With a shadow (env.SHADOW_URL, docs/adr/0006-server-shadow.md), a Hero
 * is saved only by the shadow host (shadowWrite), solo or on a Visit: the
 * page's own writes are refused. A game caught no longer matching the
 * shadow's (caught, from the shadow host or the Visit room) voids the lease:
 * nothing that game saves after its last checked save is kept, and `caught`
 * counts how often it happened. Without a shadow a Visit's pages store their
 * own saves, only under the lease the Visit started with (visitStart).
 */
export class Account extends DurableObject<Env> {
  private readonly sql = this.ctx.storage.sql;
  /** The registry's reports, one after another: a Hero's saves reach it in the order they were stored. */
  private reported: Promise<void> = Promise.resolve();

  constructor(ctx: DurableObjectState, env: Env) {
    super(ctx, env);
    this.sql.exec(`CREATE TABLE IF NOT EXISTS heroes (
      id TEXT PRIMARY KEY, created INTEGER NOT NULL, updated INTEGER,
      save BLOB, lease TEXT, summary TEXT, backup BLOB, backup_at INTEGER)`);
    this.sql.exec(
      "CREATE TABLE IF NOT EXISTS holds (id TEXT PRIMARY KEY, lease TEXT NOT NULL, until INTEGER NOT NULL)",
    );
    const redone = refresh(this.sql); // the `collection` column (collection.ts)
    const columns = new Set(
      this.sql
        .exec<{ name: string }>("PRAGMA table_info(heroes)")
        .toArray()
        .map((c) => c.name),
    );
    if (!columns.has("visit_lease")) this.sql.exec("ALTER TABLE heroes ADD COLUMN visit_lease TEXT");
    if (!columns.has("caught"))
      this.sql.exec("ALTER TABLE heroes ADD COLUMN caught INTEGER NOT NULL DEFAULT 0");
    // Where the stored save came from (HeroRow.source), and the session (lease) that stored it: a
    // session found cheating later can be traced to the saves it made.
    if (!columns.has("source")) this.sql.exec("ALTER TABLE heroes ADD COLUMN source TEXT");
    if (!columns.has("session")) this.sql.exec("ALTER TABLE heroes ADD COLUMN session TEXT");
    // The Hero as last seen playing (HeroRow.portrait): the page's snapshot, a JPEG.
    if (!columns.has("portrait")) this.sql.exec("ALTER TABLE heroes ADD COLUMN portrait BLOB");
    // (Heroes once had a `verified` flag: every save from the shadow. The deployed server always has
    // one, so every Hero's saves are the shadow's, and the flag went, with the "visit" source: it
    // was either a page's or the shadow's, so it becomes unknown.)
    if (columns.has("verified")) {
      this.sql.exec("ALTER TABLE heroes DROP COLUMN verified");
      this.sql.exec("UPDATE heroes SET source = NULL WHERE source = 'visit'");
    }
    // Saves stored before the registry (or its decoder) knew them: reported once.
    for (const id of redone) {
      const save = this.read(id);
      if (save) this.report(id, new Uint8Array(save));
    }
  }

  list(): HeroRow[] {
    return this.sql
      .exec<{
        id: string;
        created: number;
        updated: number | null;
        summary: string | null;
        collection: string | null;
        source: SaveSource | null;
        portrait: ArrayBuffer | null;
      }>("SELECT id, created, updated, summary, collection, source, portrait FROM heroes ORDER BY created")
      .toArray()
      .map((r) => ({
        ...r,
        summary: r.summary ? (JSON.parse(r.summary) as HeroSummary) : null,
        collection: r.collection ? (JSON.parse(r.collection) as CollectionSummary) : null,
        portrait: r.portrait
          ? `data:image/jpeg;base64,${btoa(String.fromCharCode(...new Uint8Array(r.portrait)))}`
          : null,
      }));
  }

  /**
   * A new Hero: always a new game (its saves come only from playing it). The
   * one that never saved, if any, rather than another: a player has at most
   * one Hero not made yet. (It may be open in another tab, not saved yet: that
   * tab then finds it opened elsewhere.)
   */
  create(): HeroRow | "full" {
    const heroes = this.list();
    const [unsaved, ...more] = heroes.filter((h) => h.updated === null);
    for (const h of more) this.remove(h.id); // (from before: they hold nothing)
    if (unsaved) return unsaved;
    if (heroes.length >= MAX_HEROES) return "full";
    const row: HeroRow = {
      id: crypto.randomUUID(),
      created: Date.now(),
      updated: null,
      summary: null,
      collection: null,
      source: null,
      portrait: null,
    };
    this.sql.exec("INSERT INTO heroes (id, created) VALUES (?, ?)", row.id, row.created);
    return row;
  }

  /** Starts playing a Hero on this device: its save (null: a new game) and the lease its writes need. */
  open(id: string): { save: ArrayBuffer | null; lease: string } | "saving" | null {
    const row = this.sql
      .exec<{ save: ArrayBuffer | null }>("SELECT save FROM heroes WHERE id = ?", id)
      .toArray()[0];
    if (!row) return null;
    if (this.held(id)) return "saving";
    const lease = crypto.randomUUID();
    this.sql.exec("UPDATE heroes SET lease = ? WHERE id = ?", lease, id);
    return { save: row.save, lease };
  }

  /** The Hero's save (download), null when there is none yet, undefined when there is no such Hero. */
  read(id: string): ArrayBuffer | null | undefined {
    return this.sql
      .exec<{ save: ArrayBuffer | null }>("SELECT save FROM heroes WHERE id = ?", id)
      .toArray()[0]?.save;
  }

  /** The page's write (the player's own game): never with a shadow (its copy writes them all). */
  write(id: string, lease: string, save: Uint8Array): "ok" | "taken" | "missing" | "bad save" | "shadowed" {
    const exists = this.sql.exec("SELECT 1 FROM heroes WHERE id = ?", id).toArray().length > 0;
    if (shadowOn(this.env) && exists) return "shadowed";
    return this.store(id, lease, save, "page");
  }

  /**
   * The shadow host's write: the save its own copy of the game wrote, a solo
   * session's or (`visit`) a Visit's. One writer per lease: a lease a Visit
   * started with takes only that Visit's.
   */
  shadowWrite(
    id: string,
    lease: string,
    save: Uint8Array,
    visit: boolean,
  ): "ok" | "taken" | "missing" | "bad save" {
    if (this.visitLease(id, lease) !== visit) return "taken";
    return this.store(id, lease, save, "shadow");
  }

  /** The page playing this Hero (its lease) took a picture of them: their portrait from now on. */
  setPortrait(id: string, lease: string, jpeg: Uint8Array): "ok" | "taken" {
    const row = this.sql
      .exec<{ lease: string | null }>("SELECT lease FROM heroes WHERE id = ?", id)
      .toArray()[0];
    if (!row || row.lease !== lease) return "taken";
    this.sql.exec("UPDATE heroes SET portrait = ? WHERE id = ?", jpeg, id);
    return "ok";
  }

  /** The save a solo session's shadow starts from: the Hero's, while this lease is the one playing it (and not on a Visit). */
  shadowRead(id: string, lease: string): ArrayBuffer | null | "taken" | "missing" {
    const row = this.sql
      .exec<{ save: ArrayBuffer | null; lease: string | null }>(
        "SELECT save, lease FROM heroes WHERE id = ?",
        id,
      )
      .toArray()[0];
    if (!row) return "missing";
    return row.lease === lease && !this.visitLease(id, lease) ? row.save : "taken";
  }

  /** This lease is the one a Visit started with (visitStart). */
  private visitLease(id: string, lease: string): boolean {
    const row = this.sql
      .exec<{ visit_lease: string | null }>("SELECT visit_lease FROM heroes WHERE id = ?", id)
      .toArray()[0];
    return row?.visit_lease === lease;
  }

  /** The shadow caught this lease's game no longer matching (at that frame): its lease is void. */
  caught(id: string, lease: string, frame: number): "ok" | "taken" {
    const row = this.sql
      .exec<{ lease: string | null }>("SELECT lease FROM heroes WHERE id = ?", id)
      .toArray()[0];
    if (!row || row.lease !== lease) return "taken";
    this.sql.exec("UPDATE heroes SET lease = NULL, caught = caught + 1 WHERE id = ?", id);
    console.warn(`shadow: Hero ${id} caught at frame ${frame}`);
    return "ok";
  }

  /**
   * A Visit starts with this Hero under this lease: the save it starts from
   * (null: none yet), unless the lease isn't the Hero's any more. From then
   * on that lease's saves come only from the Visit: its server copy's, or
   * without a shadow its page's.
   */
  visitStart(id: string, lease: string): { save: ArrayBuffer | null } | "taken" | "missing" {
    const row = this.sql
      .exec<{ save: ArrayBuffer | null; lease: string | null }>(
        "SELECT save, lease FROM heroes WHERE id = ?",
        id,
      )
      .toArray()[0];
    if (!row) return "missing";
    if (row.lease !== lease) return "taken";
    this.sql.exec("UPDATE heroes SET visit_lease = ? WHERE id = ?", lease, id);
    return { save: row.save };
  }

  private store(
    id: string,
    lease: string,
    save: Uint8Array,
    source: SaveSource,
  ): "ok" | "taken" | "missing" | "bad save" {
    if (save.byteLength !== SAVE_SIZE || resumeSlot(save) === null) return "bad save";
    const row = this.sql
      .exec<{ lease: string | null; save: ArrayBuffer | null; backup_at: number | null }>(
        "SELECT lease, save, backup_at FROM heroes WHERE id = ?",
        id,
      )
      .toArray()[0];
    if (!row) return "missing";
    if (row.lease !== lease) return "taken";
    this.sql.exec("DELETE FROM holds WHERE id = ? AND lease = ?", id, lease); // the player stored their own
    const now = Date.now();
    if (row.save && (row.backup_at === null || now - row.backup_at >= BACKUP_EVERY_MS))
      this.sql.exec("UPDATE heroes SET backup = save, backup_at = ? WHERE id = ?", now, id);
    this.sql.exec(
      "UPDATE heroes SET save = ?, updated = ?, summary = ?, collection = ?, source = ?, session = ? WHERE id = ?",
      save,
      now,
      JSON.stringify(summarize(save)),
      summaryJson(save),
      source,
      lease,
      id,
    );
    this.report(id, save);
    return "ok";
  }

  /** Tells the treasure-map registry (registry.ts) what the save just stored holds; stored whether or not it hears. */
  private report(id: string, save: Uint8Array): void {
    const player = this.ctx.id.name; // (the PlayerId: index.ts names each Account by it)
    if (!player) {
      console.warn("registry: an Account without its name");
      return;
    }
    this.reported = this.reported
      .then(() => report(this.env, { player, hero: id }, save))
      .catch((e: unknown) => console.error("registry: report", e));
    this.ctx.waitUntil(this.reported);
  }

  /** The Hero's collection page (collection.ts), null without such a Hero or a save. */
  collection(id: string): HeroCollection | null {
    const save = this.read(id);
    return page(save ? new Uint8Array(save) : null);
  }

  /** A Visit's PC for this Hero is gone: its save comes from the others (see the top). Not once the Visit's lease is void (opened elsewhere, restored): that save would be refused anyway. */
  hold(id: string, lease: string): void {
    const row = this.sql
      .exec<{ lease: string | null; visit_lease: string | null }>(
        "SELECT lease, visit_lease FROM heroes WHERE id = ?",
        id,
      )
      .toArray()[0];
    if (row?.lease !== lease || row.visit_lease !== lease) return;
    this.sql.exec(
      "INSERT OR REPLACE INTO holds (id, lease, until) VALUES (?, ?, ?)",
      id,
      lease,
      Date.now() + HOLD_MS,
    );
  }

  /** The Visit ended without that save. */
  release(id: string, lease: string): void {
    this.sql.exec("DELETE FROM holds WHERE id = ? AND lease = ?", id, lease);
  }

  /** The save the others played home for a gone PC: stored if the Hero wasn't opened elsewhere since. */
  visitWrite(
    id: string,
    lease: string,
    save: Uint8Array,
  ): "ok" | "taken" | "missing" | "bad save" | "shadowed" {
    const r = this.write(id, lease, save);
    this.release(id, lease);
    return r;
  }

  private held(id: string): boolean {
    const hold = this.sql.exec<{ until: number }>("SELECT until FROM holds WHERE id = ?", id).toArray()[0];
    return !!hold && hold.until > Date.now();
  }

  /** For the admin (index.ts): the Heroes as listed, with when each backup was taken (null: none yet). */
  audit(): (HeroRow & { backupAt: number | null })[] {
    const at = new Map(
      this.sql
        .exec<{ id: string; backup_at: number | null }>("SELECT id, backup_at FROM heroes")
        .toArray()
        .map((r) => [r.id, r.backup_at]),
    );
    return this.list().map((h) => ({ ...h, backupAt: at.get(h.id) ?? null }));
  }

  /**
   * The admin puts the Hero's backup back (index.ts): the save and the backup
   * trade places, so restoring again undoes it, and the next hour's saves
   * don't rotate the replaced one away. The lease, a Visit's lease and its
   * hold are void: a game or Visit still playing the old save gets "taken"
   * on its next write, and the next open() starts from the restored save.
   * Where the restored save came from isn't kept (`source` and `session`
   * become null). The registry isn't told: it saw this save's maps when it
   * was first stored.
   */
  restore(id: string): "ok" | "missing" | "no backup" {
    const row = this.sql
      .exec<{ backup: ArrayBuffer | null }>("SELECT backup FROM heroes WHERE id = ?", id)
      .toArray()[0];
    if (!row) return "missing";
    if (!row.backup) return "no backup";
    const save = new Uint8Array(row.backup);
    const now = Date.now();
    this.sql.exec("DELETE FROM holds WHERE id = ?", id);
    // (SQLite reads every right-hand side from the row as it was: save and backup swap.)
    this.sql.exec(
      "UPDATE heroes SET save = backup, backup = save, backup_at = ?, updated = ?, summary = ?, collection = ?, source = NULL, session = NULL, lease = NULL, visit_lease = NULL WHERE id = ?",
      now,
      now,
      JSON.stringify(summarize(save)),
      summaryJson(save),
      id,
    );
    console.warn(`admin: Hero ${id} restored from its backup`);
    return "ok";
  }

  remove(id: string): void {
    this.sql.exec("DELETE FROM heroes WHERE id = ?", id);
  }
}
