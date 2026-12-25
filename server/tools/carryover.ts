import { createHash } from "node:crypto";
import { isDeepStrictEqual } from "node:util";
import { mapKey, TIERS, type TreasureMap, tierOf } from "@dqix/wire/collection";
import { openDatabase } from "../src/accounts.ts";
import { Friends } from "../src/friends.ts";
import { SLOT, storable, summarize } from "../src/save.ts";

interface LegacyHero {
  id: string;
  created: number;
  updated: number | null;
  save: Uint8Array | null;
  backup: Uint8Array | null;
  backup_at: number | null;
  summary: string | null;
  collection: string | null;
  source: "shadow" | "page" | null;
  caught: number;
  portrait: Uint8Array | null;
}

interface LegacyMap {
  key: string;
  kind: TreasureMap["kind"];
  name: string;
  level: number;
  boss: number;
  tier: number;
  location: number;
  found_by: string | null;
  seen: number;
  d_player: string | null;
  d_hero: string | null;
  d_name: string | null;
  d_at: number | null;
}

/** One synthetic snapshot. Account IDs are the old public player IDs. No leases or sessions. */
export interface SyntheticExport {
  synthetic: true;
  accounts: { id: string; heroes: LegacyHero[] }[];
  profiles: { id: string; hero: string; card: string; code: string }[];
  friends: { sender: string; recipient: string; accepted: 0 | 1 }[];
  protections: { owner: string; id: string; name: string; mode: "block" | "mute" }[];
  suspended: { id: string }[];
  maps: LegacyMap[];
  fresh: { key: string; hero: string }[];
  clears: { key: string; player: string; hero: string; name: string; at: number }[];
  counts: Record<
    | "accounts"
    | "heroes"
    | "saves"
    | "backups"
    | "portraits"
    | "profiles"
    | "friends"
    | "protections"
    | "suspended"
    | "maps"
    | "fresh"
    | "clears",
    number
  >;
}

function check(ok: unknown, field: string): asserts ok {
  if (!ok) throw new Error(`Invalid or conflicting ${field}`);
}

const integer = (n: unknown, min = 0, max = Number.MAX_SAFE_INTEGER): n is number =>
  typeof n === "number" && Number.isSafeInteger(n) && n >= min && n <= max;
const accountId = (id: unknown): id is string => typeof id === "string" && /^[0-9a-f]{16}$/.test(id);
const name = (s: unknown): s is string =>
  typeof s === "string" && s.length <= 16 && s.trim().length > 0 && !s.includes("\0");

function object(json: string): Record<string, unknown> {
  const value: unknown = JSON.parse(json);
  check(value && typeof value === "object" && !Array.isArray(value), "JSON metadata");
  return value as Record<string, unknown>;
}

function validateSave(bytes: Uint8Array) {
  check(bytes instanceof Uint8Array && storable(bytes, null), "save slots or checksum");
  for (const offset of [0, SLOT]) {
    const exists = bytes[offset + 21];
    check(exists === 0 || exists === 1, "slot flag");
    if (exists) check(integer(bytes[offset + 20], 0, offset === 0 ? 0 : 1), "quick save slot");
  }
  const hero = summarize(bytes);
  check(hero && name(hero.name) && integer(hero.level, 1, 99), "resumable Hero");
  return hero;
}

const heroId = (id: unknown): id is string =>
  typeof id === "string" && /^[a-f0-9]{8}-[a-f0-9]{4}-4[a-f0-9]{3}-[89ab][a-f0-9]{3}-[a-f0-9]{12}$/.test(id);

function validateHero(h: LegacyHero) {
  check(heroId(h.id), "Hero ID");
  check(integer(h.created) && integer(h.caught), "Hero metadata");
  check(h.source === null || h.source === "page" || h.source === "shadow", "source");
  if (h.save === null) {
    check(
      h.updated === null && h.summary === null && h.collection === null && h.source === null,
      "unsaved Hero",
    );
  } else {
    check(integer(h.updated, h.created), "save timestamp");
    const summary = validateSave(h.save);
    if (h.summary !== null) check(isDeepStrictEqual(summary, object(h.summary)), "save summary");
    if (h.collection !== null) check(integer(object(h.collection).v, 1), "collection version");
  }
  if (h.backup === null) check(h.backup_at === null, "backup timestamp");
  else {
    check(h.updated !== null && integer(h.backup_at, h.created, h.updated), "backup timestamp");
    validateSave(h.backup);
  }
  const p = h.portrait;
  if (p !== null)
    check(
      p instanceof Uint8Array &&
        p.length <= 32768 &&
        p[0] === 255 &&
        p[1] === 216 &&
        p.at(-2) === 255 &&
        p.at(-1) === 217,
      "portrait",
    );
}

function entry(m: LegacyMap): TreasureMap {
  const regular = m.kind === "regular";
  check(
    (regular || m.kind === "legacy") &&
      integer(m.level, 1, 99) &&
      integer(m.boss, 1, regular ? 12 : 13) &&
      integer(m.location, 1, 150) &&
      integer(m.seen) &&
      m.tier === TIERS.indexOf(tierOf(m)) &&
      typeof m.name === "string" &&
      m.name.trim() &&
      (m.found_by === null || name(m.found_by)),
    "map",
  );
  const parts = /^g(\d+)-(\d+)$/.exec(m.key);
  const quality = regular ? Number(parts?.[1]) : null;
  const seed = regular ? Number(parts?.[2]) : null;
  if (regular) check(integer(quality, 2, 248) && integer(seed, 0, 65535), "grotto key");
  const map: TreasureMap = {
    kind: m.kind,
    quality,
    seed,
    level: m.level,
    boss: m.boss,
    location: m.location,
    state: m.found_by === null ? "undiscovered" : "discovered",
    discoveredBy: m.found_by,
    clearedBy: null,
  };
  check(mapKey(map) === m.key, "map key");
  return map;
}

/** No path, external database, credentials or network. Dispose after inspecting the rehearsal. */
export class Carryover {
  readonly db = openDatabase(":memory:");
  readonly social = new Friends(this.db);

  constructor() {
    // Keep fields without a runtime equivalent separate from the current tables.
    this.db.exec(`
      CREATE TABLE legacy_heroes (hero TEXT PRIMARY KEY REFERENCES heroes, created INTEGER,
        updated INTEGER, backup_at INTEGER, summary TEXT, collection TEXT, source TEXT, caught INTEGER, portrait BLOB);
      CREATE TABLE legacy_cards (hero TEXT PRIMARY KEY REFERENCES social_cards, card TEXT);
      CREATE TABLE legacy_maps (key TEXT PRIMARY KEY REFERENCES maps, name TEXT, tier INTEGER);
      CREATE TABLE suspended (id TEXT PRIMARY KEY NOT NULL REFERENCES accounts);
    `);
  }

  [Symbol.dispose]() {
    this.db.close();
  }

  run(data: SyntheticExport) {
    const db = this.db;
    return db.transaction(() => {
      check(
        data.synthetic === true && !db.query("SELECT 1 FROM accounts LIMIT 1").get(),
        "snapshot or nonempty target",
      );
      for (const a of data.accounts) {
        check(accountId(a.id) && Array.isArray(a.heroes) && a.heroes.length <= 4, "account or Hero limit");
        // Sign-in compares SHA-256 hex strings. These placeholders can never match.
        db.query("INSERT INTO accounts(id,code) VALUES (?,?)").run(a.id, `disabled:${a.id}`);
        for (const h of a.heroes) {
          validateHero(h);
          db.query("INSERT INTO heroes(id, account, updated, save, backup) VALUES (?,?,?,?,?)").run(
            h.id,
            a.id,
            h.updated ?? h.created,
            h.save,
            h.backup,
          );
          db.query("INSERT INTO legacy_heroes VALUES (?,?,?,?,?,?,?,?,?)").run(
            h.id,
            h.created,
            h.updated,
            h.backup_at,
            h.summary,
            h.collection,
            h.source,
            h.caught,
            h.portrait,
          );
        }
      }
      this.importSocial(data);
      this.importRegistry(data);
      const counts = db
        .query<SyntheticExport["counts"], []>(`SELECT
        (SELECT count(*) FROM accounts) AS accounts, (SELECT count(*) FROM heroes WHERE deleted IS NULL) AS heroes,
        (SELECT count(save) FROM heroes) AS saves, (SELECT count(backup) FROM heroes) AS backups,
        (SELECT count(portrait) FROM legacy_heroes) AS portraits, (SELECT count(*) FROM social_cards) AS profiles,
        (SELECT count(*) FROM friends) AS friends, (SELECT count(*) FROM protections) AS protections,
        (SELECT count(*) FROM suspended) AS suspended, (SELECT count(*) FROM maps) AS maps,
        (SELECT count(*) FROM fresh) AS fresh, (SELECT count(*) FROM clears) AS clears`)
        .get();
      check(counts && isDeepStrictEqual(counts, data.counts), "export counts");
      return counts;
    })();
  }

  private importSocial(data: SyntheticExport) {
    const db = this.db;
    for (const p of data.profiles) {
      const card = object(p.card);
      check(
        accountId(p.id) &&
          this.social.owner(p.hero) === p.id &&
          (card.hero === undefined || card.hero === p.hero),
        "card owner",
      );
      check(
        name(card.name) &&
          integer(card.level, 1, 99) &&
          integer(card.vocation, 0, 31) &&
          (card.title == null || (typeof card.title === "string" && card.title.length <= 32)),
        "card",
      );
      check(typeof p.code === "string" && /^[A-HJ-NP-Z2-9]{8}$/.test(p.code), "friend code");
      db.query("INSERT INTO social_cards VALUES (?,?,?)").run(p.hero, card.name, p.code);
      db.query("INSERT INTO legacy_cards VALUES (?,?)").run(p.hero, p.card);
    }
    for (const { id } of data.suspended) db.query("INSERT INTO suspended VALUES (?)").run(id);
    for (const p of data.protections) {
      check(
        accountId(p.owner) &&
          accountId(p.id) &&
          p.owner !== p.id &&
          (p.mode === "block" || p.mode === "mute"),
        "protection",
      );
      // Legacy moderation identified an account and display name, never a Hero ID.
      const matches = db
        .query<{ hero: string }, [string, string]>(`SELECT hero FROM social_cards c
        JOIN heroes h ON h.id=c.hero WHERE h.account=? AND c.name=?`)
        .all(p.id, p.name);
      check(name(p.name), "protection name");
      // A stale or ambiguous display name cannot identify a Hero. Keep the
      // account protection removable without disclosing either account ID.
      const handle =
        matches.length === 1 && matches[0]
          ? matches[0].hero
          : "legacy-" +
            createHash("sha256")
              .update(p.owner + p.id)
              .digest("hex")
              .slice(0, 29);
      db.query("INSERT INTO protections VALUES (?,?,?,?,?)").run(p.owner, p.id, handle, p.mode, p.name);
    }
    for (const f of data.friends) {
      const a = this.social.owner(f.sender);
      const b = this.social.owner(f.recipient);
      check(a && b && a !== b && (f.accepted === 0 || f.accepted === 1), "friendship");
      // Two Heroes can befriend the same player independently.
      check(
        !db.query("SELECT 1 FROM friends WHERE src=? AND dst=?").get(f.recipient, f.sender) &&
          this.social.visible(f.sender, f.recipient),
        "duplicate or blocked friendship",
      );
      db.query("INSERT INTO friends VALUES (?,?,?,?,?)").run(a, b, f.sender, f.recipient, f.accepted);
    }
  }

  private importRegistry(data: SyntheticExport) {
    const db = this.db;
    // The old Registry outlives deleted Heroes. Preserve only a deleted
    // identity for such rows. Fresh sightings alone don't record an account.
    const historical = (hero: string, owner: string | null, field: string) => {
      check(heroId(hero) && (owner === null || accountId(owner)), field);
      const row = db
        .query<{ account: string | null; deleted: number | null }, [string]>(
          "SELECT account,deleted FROM heroes WHERE id=?",
        )
        .get(hero);
      if (!row) db.query("INSERT INTO heroes(id,account,updated,deleted) VALUES(?,?,0,0)").run(hero, owner);
      else if (owner !== null) {
        if (row.deleted !== null && row.account === null)
          db.query("UPDATE heroes SET account=? WHERE id=?").run(owner, hero);
        else check(row.account === owner, field);
      }
    };
    for (const m of data.maps) {
      const map = entry(m);
      if (m.d_hero === null)
        check(m.d_player === null && m.d_at === null && m.d_name === null, "partial discovery");
      else {
        check(
          m.kind === "regular" &&
            m.found_by !== null &&
            name(m.d_name) &&
            integer(m.d_at, m.seen) &&
            accountId(m.d_player),
          "discovery owner or metadata",
        );
        historical(m.d_hero, m.d_player, "discovery owner");
      }
      db.query(
        "INSERT INTO maps(key,entry,seen,found,discoverer,owner,discovered) VALUES (?,?,?,?,?,?,?)",
      ).run(m.key, JSON.stringify(map), m.seen, m.found_by, m.d_name, m.d_hero, m.d_at);
      db.query("INSERT INTO legacy_maps VALUES (?,?,?)").run(m.key, m.name, m.tier);
    }
    for (const f of data.fresh) {
      check(typeof f.key === "string" && typeof f.hero === "string", "fresh map");
      historical(f.hero, null, "fresh map");
      db.query("INSERT INTO fresh VALUES (?,?)").run(f.key, f.hero);
    }
    check(
      !db
        .query(`SELECT 1 FROM maps m WHERE owner IS NOT NULL AND NOT EXISTS
      (SELECT 1 FROM fresh f WHERE f.key=m.key AND f.hero=m.owner)`)
        .get(),
      "missing discovery provenance",
    );
    for (const c of data.clears) {
      check(
        accountId(c.player) &&
          name(c.name) &&
          integer(c.at) &&
          db.query("SELECT 1 FROM maps WHERE key=? AND seen<=?").get(c.key, c.at),
        "clear owner or metadata",
      );
      historical(c.hero, c.player, "clear owner");
      db.query("INSERT INTO clears VALUES (?,?,?,?)").run(c.key, c.hero, c.name, c.at);
    }
  }
}
