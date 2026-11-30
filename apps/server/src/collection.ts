import { COLLECTION_VERSION, readCollection, summarizeCollection } from "@dqix-mmo/protocol/collection";
import type { HeroCollection } from "@dqix-mmo/protocol/heroes";
import { summarize } from "@dqix-mmo/protocol/save";
import type { Env } from "./env";

/**
 * Heroes' collections (packages/protocol/src/collection.ts) on the server.
 * The Account keeps each Hero's summary in its `collection` column, made
 * from the save whenever one is stored (summaryJson); the collection page
 * reads the whole of it from the save itself (page). Both are pure
 * functions of the save, so a new decoder only needs COLLECTION_VERSION
 * bumped: refresh() redoes the stored summaries.
 */

/** The `collection` column's value for a save (null: none the title can resume). */
export function summaryJson(save: Uint8Array | null): string | null {
  const c = save && readCollection(save);
  return c ? JSON.stringify(summarizeCollection(c)) : null;
}

/** A Hero's collection page, from its save (null: none yet). */
export function page(save: Uint8Array | null): HeroCollection | null {
  const hero = save && summarize(save);
  const collection = save && readCollection(save);
  if (!hero || !collection) return null;
  const { name, vocation, level } = hero; // not where it last saved
  return { hero: { name, vocation, level }, collection };
}

/**
 * Adds the `collection` column to an older table, and makes the summary of
 * every save stored before it or by an older decoder. A handful of rows
 * (MAX_HEROES), so it runs whenever the Account starts. Returns the Heroes
 * it redid (their saves are new to a new decoder: the Account reports them
 * to the treasure-map registry).
 */
export function refresh(sql: SqlStorage): string[] {
  const redone: string[] = [];
  if (!sql.exec("SELECT * FROM heroes LIMIT 0").columnNames.includes("collection"))
    sql.exec("ALTER TABLE heroes ADD COLUMN collection TEXT");
  const rows = sql
    .exec<{ id: string; collection: string | null }>(
      "SELECT id, collection FROM heroes WHERE save IS NOT NULL",
    )
    .toArray();
  for (const r of rows) {
    if (r.collection && (JSON.parse(r.collection) as { v?: number }).v === COLLECTION_VERSION) continue;
    const save = sql.exec<{ save: ArrayBuffer }>("SELECT save FROM heroes WHERE id = ?", r.id).one().save;
    sql.exec("UPDATE heroes SET collection = ? WHERE id = ?", summaryJson(new Uint8Array(save)), r.id);
    redone.push(r.id);
  }
  return redone;
}

export const COLLECTION_ROUTE = /^\/api\/collections\/(me|[0-9a-f]{16})\/([0-9a-f-]{36})$/;

/** GET /api/collections/:player/:id (protocol heroes.ts): any signed-in player may look. */
export async function serveCollection(m: RegExpMatchArray, me: string, env: Env): Promise<Response> {
  const player = m[1] === "me" ? me : (m[1] ?? "");
  const account = env.ACCOUNT.get(env.ACCOUNT.idFromName(player));
  const found = await account.collection(m[2] ?? "");
  return found ? Response.json(found) : new Response("no such Hero, or no save yet", { status: 404 });
}
