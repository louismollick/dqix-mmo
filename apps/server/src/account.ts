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
 * Each Hero also keeps one older save (`backup`, from the last hourly
 * rotation: up to about an hour old), for us to put back by hand if a save
 * goes wrong; players don't see it.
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
    // HeroRow.verified: 1 while every save the Hero had came from the shadow (heroes made before it: 0).
    if (!columns.has("verified"))
      this.sql.exec("ALTER TABLE heroes ADD COLUMN verified INTEGER NOT NULL DEFAULT 0");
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
        verified: number;
      }>("SELECT id, created, updated, summary, collection, source, verified FROM heroes ORDER BY created")
      .toArray()
      .map((r) => ({
        ...r,
        summary: r.summary ? (JSON.parse(r.summary) as HeroSummary) : null,
        collection: r.collection ? (JSON.parse(r.collection) as CollectionSummary) : null,
        verified: r.verified === 1,
      }));
  }

  /** A new Hero: a new game, or an imported save (refused unless the title could resume it). */
  create(save: Uint8Array | null): HeroRow | "full" | "bad save" {
    if (save && (save.byteLength !== SAVE_SIZE || resumeSlot(save) === null)) return "bad save";
    if (this.list().length >= MAX_HEROES) return "full";
    const now = Date.now();
    const collection = summaryJson(save);
    const row: HeroRow = {
      id: crypto.randomUUID(),
      created: now,
      updated: save ? now : null,
      summary: save && summarize(save),
      collection: collection ? (JSON.parse(collection) as CollectionSummary) : null,
      source: save ? "import" : null,
      verified: !save,
    };
    this.sql.exec(
      "INSERT INTO heroes (id, created, updated, save, summary, collection, source, verified) VALUES (?, ?, ?, ?, ?, ?, ?, ?)",
      row.id,
      row.created,
      row.updated,
      save,
      row.summary && JSON.stringify(row.summary),
      collection,
      row.source,
      row.verified ? 1 : 0,
    );
    if (save) this.report(row.id, save);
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
    const row = this.sql
      .exec<{ visit_lease: string | null }>("SELECT visit_lease FROM heroes WHERE id = ?", id)
      .toArray()[0];
    if (shadowOn(this.env) && row) return "shadowed";
    return this.store(id, lease, save, row?.visit_lease === lease ? "visit" : "page");
  }

  /**
   * The shadow host's write: the save its own copy of the game wrote, a solo
   * session's or (`visit`) a Visit's ("visit" source: on a Visit with a Hero
   * that wasn't verified, so this one isn't either, see visitStart). One
   * writer per lease: a lease a Visit started with takes only that Visit's.
   */
  shadowWrite(
    id: string,
    lease: string,
    save: Uint8Array,
    source: "shadow" | "visit",
    visit: boolean,
  ): "ok" | "taken" | "missing" | "bad save" {
    if (this.visitLease(id, lease) !== visit) return "taken";
    return this.store(id, lease, save, source);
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
   * (null: none yet) and whether the Hero is verified, unless the lease
   * isn't the Hero's any more. From then on that lease's saves come only
   * from the Visit: its server copy's, or without a shadow its page's.
   */
  visitStart(
    id: string,
    lease: string,
  ): { save: ArrayBuffer | null; verified: boolean } | "taken" | "missing" {
    const row = this.sql
      .exec<{ save: ArrayBuffer | null; lease: string | null; verified: number }>(
        "SELECT save, lease, verified FROM heroes WHERE id = ?",
        id,
      )
      .toArray()[0];
    if (!row) return "missing";
    if (row.lease !== lease) return "taken";
    this.sql.exec("UPDATE heroes SET visit_lease = ? WHERE id = ?", lease, id);
    return { save: row.save, verified: row.verified === 1 };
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
      "UPDATE heroes SET save = ?, updated = ?, summary = ?, collection = ?, source = ?, session = ?, verified = verified AND ? WHERE id = ?",
      save,
      now,
      JSON.stringify(summarize(save)),
      summaryJson(save),
      source,
      lease,
      source === "shadow" ? 1 : 0,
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
    const { verified } = this.sql
      .exec<{ verified: number }>("SELECT verified FROM heroes WHERE id = ?", id)
      .one();
    this.reported = this.reported
      .then(() => report(this.env, { player, hero: id, verified: verified === 1 }, save))
      .catch((e: unknown) => console.error("registry: report", e));
    this.ctx.waitUntil(this.reported);
  }

  /** The Hero's collection page (collection.ts), null without such a Hero or a save. */
  collection(id: string): HeroCollection | null {
    const save = this.read(id);
    return page(save ? new Uint8Array(save) : null);
  }

  /** A Visit's PC for this Hero is gone: its save comes from the others (see the top). */
  hold(id: string, lease: string): void {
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

  remove(id: string): void {
    this.sql.exec("DELETE FROM heroes WHERE id = ?", id);
  }
}
