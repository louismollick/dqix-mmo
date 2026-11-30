import { DurableObject } from "cloudflare:workers";
import { readCollection, type TreasureMap } from "@dqix-mmo/protocol/collection";
import {
  type Holder,
  REGISTRY_PAGE,
  type RegistryEntry,
  type RegistryHero,
  RegistryQuery,
  sightings,
  TIERS,
  tierOf,
} from "@dqix-mmo/protocol/registry";
import { summarize } from "@dqix-mmo/protocol/save";
import type { Env } from "./env";

/** Verified clearers listed per map. */
const CLEARERS = 5;

/**
 * The treasure-map registry (packages/protocol/src/registry.ts): one for the
 * whole game. Each Account reports every save it stores (report()); the
 * registry lists every map seen, credits the first verified Hero whose own
 * discovery it is (held nameless, then found by them: Sighting), keeps who
 * cleared it, and announces a verified Hero's
 * discovery or first clear of a map in an announced tier to everyone
 * online (the Social room's notices).
 *
 * Credit is earned once and kept: a Hero who later stops being verified
 * (a page's own save, a Visit with a Hero that wasn't verified) keeps what it was credited for, since that
 * save was the server's own.
 */
export class Registry extends DurableObject<Env> {
  private readonly sql = this.ctx.storage.sql;

  constructor(ctx: DurableObjectState, env: Env) {
    super(ctx, env);
    // tier: TIERS' index (0 the rarest). d_*: the first verified discoverer.
    this.sql.exec(`CREATE TABLE IF NOT EXISTS maps (
      key TEXT PRIMARY KEY, kind TEXT NOT NULL, name TEXT NOT NULL, level INTEGER NOT NULL,
      boss INTEGER NOT NULL, tier INTEGER NOT NULL, location INTEGER NOT NULL, found_by TEXT,
      seen INTEGER NOT NULL, d_player TEXT, d_hero TEXT, d_name TEXT, d_at INTEGER)`);
    this.sql.exec("CREATE INDEX IF NOT EXISTS maps_order ON maps (tier, level DESC, seen)");
    this.sql.exec(`CREATE TABLE IF NOT EXISTS clears (
      key TEXT NOT NULL, player TEXT NOT NULL, hero TEXT NOT NULL, name TEXT NOT NULL,
      verified INTEGER NOT NULL, at INTEGER NOT NULL, PRIMARY KEY (key, player, hero))`);
    // The maps each verified Hero held nameless (Sighting.fresh): only those can be its discoveries.
    this.sql.exec(
      "CREATE TABLE IF NOT EXISTS fresh (key TEXT NOT NULL, hero TEXT NOT NULL, PRIMARY KEY (key, hero))",
    );
  }

  /** A stored save's maps. Writes only what is new, so a save that changed nothing costs no writes. */
  async record(h: Holder, maps: TreasureMap[]): Promise<void> {
    const now = Date.now();
    const news: string[] = [];
    for (const s of sightings(h, maps)) {
      const m = s.map;
      const tier = tierOf(m);
      this.sql.exec(
        `INSERT INTO maps (key, kind, name, level, boss, tier, location, found_by, seen)
         VALUES (?, ?, ?, ?, ?, ?, ?, ?, ?)
         ON CONFLICT (key) DO UPDATE SET found_by = excluded.found_by
         WHERE found_by IS NULL AND excluded.found_by IS NOT NULL`,
        s.key,
        m.kind,
        m.name,
        m.level,
        m.boss,
        TIERS.indexOf(tier),
        m.location,
        m.discoveredBy,
        now,
      );
      // (held nameless in an earlier save: this one's nameless copy counts from the next)
      const found =
        s.discovers &&
        this.sql.exec(
          `UPDATE maps SET d_player = ?, d_hero = ?, d_name = ?, d_at = ?
           WHERE key = ? AND d_hero IS NULL AND EXISTS (SELECT 1 FROM fresh WHERE key = ? AND hero = ?)`,
          h.player,
          h.hero,
          h.name,
          now,
          s.key,
          s.key,
          h.hero,
        ).rowsWritten > 0;
      if (s.fresh) this.sql.exec("INSERT OR IGNORE INTO fresh (key, hero) VALUES (?, ?)", s.key, h.hero);
      const firstClear =
        s.clears &&
        h.verified &&
        this.sql.exec("SELECT 1 FROM clears WHERE key = ? AND verified = 1", s.key).toArray().length === 0;
      if (s.clears)
        this.sql.exec(
          "INSERT OR IGNORE INTO clears (key, player, hero, name, verified, at) VALUES (?, ?, ?, ?, ?, ?)",
          s.key,
          h.player,
          h.hero,
          h.name,
          h.verified ? 1 : 0,
          now,
        );
      if (!tier.announce || !(found || firstClear)) continue;
      const did =
        found && firstClear ? "discovered and cleared" : found ? "discovered" : "is the first to clear";
      news.push(`${h.name} ${did} ${m.name} Lv ${m.level}, a ${tier.name} map!`);
    }
    if (news.length) {
      const social = this.env.SOCIAL_ROOM.get(this.env.SOCIAL_ROOM.idFromName("world"));
      for (const line of news) await social.announce(line);
    }
  }

  /** The maps the page asked for: rarest, then highest, then first seen first. */
  list(q: RegistryQuery): RegistryEntry[] {
    const where: string[] = [];
    const args: (string | number)[] = [];
    if (q.tier) {
      where.push("tier = ?");
      args.push(TIERS.findIndex((t) => t.id === q.tier));
    }
    if (q.min) {
      where.push("level >= ?");
      args.push(q.min);
    }
    if (q.q) {
      // The map's name, or who found it (LIKE ignores ASCII case).
      const like = `%${q.q.replace(/[\\%_]/g, (c) => `\\${c}`)}%`;
      where.push("(name LIKE ? ESCAPE '\\' OR d_name LIKE ? ESCAPE '\\' OR found_by LIKE ? ESCAPE '\\')");
      args.push(like, like, like);
    }
    const rows = this.sql
      .exec<{
        key: string;
        kind: "regular" | "legacy";
        name: string;
        level: number;
        tier: number;
        location: number;
        found_by: string | null;
        seen: number;
        d_player: string | null;
        d_hero: string | null;
        d_name: string | null;
        d_at: number | null;
      }>(
        `SELECT key, kind, name, level, tier, location, found_by, seen, d_player, d_hero, d_name, d_at FROM maps
         ${where.length ? `WHERE ${where.join(" AND ")}` : ""}
         ORDER BY tier, level DESC, seen LIMIT ${REGISTRY_PAGE}`,
        ...args,
      )
      .toArray();
    return rows.map((r) => ({
      key: r.key,
      kind: r.kind,
      name: r.name,
      level: r.level,
      tier: TIERS[r.tier]?.id ?? "common",
      location: r.location,
      foundBy: r.found_by,
      discoverer:
        r.d_player && r.d_hero && r.d_name
          ? { player: r.d_player, hero: r.d_hero, name: r.d_name, at: r.d_at ?? 0 }
          : null,
      clearers: this.sql
        .exec<RegistryHero>(
          `SELECT player, hero, name, at FROM clears WHERE key = ? AND verified = 1 ORDER BY at LIMIT ${CLEARERS}`,
          r.key,
        )
        .toArray(),
      clears: this.sql.exec<{ n: number }>("SELECT COUNT(*) AS n FROM clears WHERE key = ?", r.key).one().n,
      seen: r.seen,
    }));
  }
}

const registry = (env: Env) => env.REGISTRY.get(env.REGISTRY.idFromName("world"));

/** Tells the registry what a stored save holds (the Account calls it on every save it stores). */
export async function report(env: Env, holder: Omit<Holder, "name">, save: Uint8Array): Promise<void> {
  const maps = readCollection(save)?.maps;
  const name = summarize(save)?.name;
  if (maps?.length && name) await registry(env).record({ ...holder, name }, maps);
}

/** GET /api/registry (protocol registry.ts): any signed-in player may look. */
export async function serveRegistry(url: URL, env: Env): Promise<Response> {
  const q = RegistryQuery.parse(Object.fromEntries(url.searchParams));
  return Response.json(await registry(env).list(q));
}
