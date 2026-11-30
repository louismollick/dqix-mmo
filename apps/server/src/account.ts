import { DurableObject } from "cloudflare:workers";
import { type HeroRow, MAX_HEROES } from "@dqix-mmo/protocol/heroes";
import { type HeroSummary, resumeSlot, SAVE_SIZE, summarize } from "@dqix-mmo/protocol/save";
import type { Env } from "./env";

/** How old the kept backup may get before the next save replaces it (ms). */
const BACKUP_EVERY_MS = 60 * 60 * 1000;

/**
 * One per account (keyed by PlayerId): its Heroes, each with its save
 * (protocol: packages/protocol/src/heroes.ts).
 *
 * A Hero is played on one device at a time: open() hands out a lease and
 * voids the one before, so the device that lost it gets "taken" on its next
 * write instead of overwriting newer progress.
 *
 * Each Hero also keeps one older save (`backup`, from the last hourly
 * rotation: up to about an hour old), for us to put back by hand if a save
 * goes wrong; players don't see it.
 */
export class Account extends DurableObject<Env> {
  private readonly sql = this.ctx.storage.sql;

  constructor(ctx: DurableObjectState, env: Env) {
    super(ctx, env);
    this.sql.exec(`CREATE TABLE IF NOT EXISTS heroes (
      id TEXT PRIMARY KEY, created INTEGER NOT NULL, updated INTEGER,
      save BLOB, lease TEXT, summary TEXT, backup BLOB, backup_at INTEGER)`);
  }

  list(): HeroRow[] {
    return this.sql
      .exec<{ id: string; created: number; updated: number | null; summary: string | null }>(
        "SELECT id, created, updated, summary FROM heroes ORDER BY created",
      )
      .toArray()
      .map((r) => ({ ...r, summary: r.summary ? (JSON.parse(r.summary) as HeroSummary) : null }));
  }

  /** A new Hero: a new game, or an imported save (refused unless the title could resume it). */
  create(save: Uint8Array | null): HeroRow | "full" | "bad save" {
    if (save && (save.byteLength !== SAVE_SIZE || resumeSlot(save) === null)) return "bad save";
    if (this.list().length >= MAX_HEROES) return "full";
    const now = Date.now();
    const row: HeroRow = {
      id: crypto.randomUUID(),
      created: now,
      updated: save ? now : null,
      summary: save && summarize(save),
    };
    this.sql.exec(
      "INSERT INTO heroes (id, created, updated, save, summary) VALUES (?, ?, ?, ?, ?)",
      row.id,
      row.created,
      row.updated,
      save,
      row.summary && JSON.stringify(row.summary),
    );
    return row;
  }

  /** Starts playing a Hero on this device: its save (null: a new game) and the lease its writes need. */
  open(id: string): { save: ArrayBuffer | null; lease: string } | null {
    const row = this.sql
      .exec<{ save: ArrayBuffer | null }>("SELECT save FROM heroes WHERE id = ?", id)
      .toArray()[0];
    if (!row) return null;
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

  write(id: string, lease: string, save: Uint8Array): "ok" | "taken" | "missing" | "bad save" {
    if (save.byteLength !== SAVE_SIZE || resumeSlot(save) === null) return "bad save";
    const row = this.sql
      .exec<{ lease: string | null; save: ArrayBuffer | null; backup_at: number | null }>(
        "SELECT lease, save, backup_at FROM heroes WHERE id = ?",
        id,
      )
      .toArray()[0];
    if (!row) return "missing";
    if (row.lease !== lease) return "taken";
    const now = Date.now();
    if (row.save && (row.backup_at === null || now - row.backup_at >= BACKUP_EVERY_MS))
      this.sql.exec("UPDATE heroes SET backup = save, backup_at = ? WHERE id = ?", now, id);
    this.sql.exec(
      "UPDATE heroes SET save = ?, updated = ?, summary = ? WHERE id = ?",
      save,
      now,
      JSON.stringify(summarize(save)),
      id,
    );
    return "ok";
  }

  remove(id: string): void {
    this.sql.exec("DELETE FROM heroes WHERE id = ?", id);
  }
}
