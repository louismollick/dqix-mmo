import type { Database } from "bun:sqlite";
import { randomBytes } from "node:crypto";
import type { Audience, Friend, Player, Protection, SettingsAction } from "@dqix/wire/social";

const newCode = () => randomBytes(5).toString("hex").toUpperCase();
const unavailable = "That Hero is unavailable.";

/** Friendships link Heroes. Privacy, blocks and mutes apply to their accounts. */
export class Friends {
  constructor(private readonly db: Database) {
    db.exec(`
      CREATE TABLE IF NOT EXISTS social_cards (
        hero TEXT PRIMARY KEY REFERENCES heroes, name TEXT NOT NULL, code TEXT UNIQUE NOT NULL
      );
      CREATE TABLE IF NOT EXISTS privacy (
        account TEXT PRIMARY KEY REFERENCES accounts, audience TEXT NOT NULL
      );
      CREATE TABLE IF NOT EXISTS reports (
        reporter TEXT REFERENCES accounts, target TEXT REFERENCES accounts, reason TEXT NOT NULL, created INTEGER NOT NULL
      );
    `);
    // Early preview databases keyed friendships by account. Retain the
    // specific Heroes that sent and received each request.
    db.transaction(() => {
      const previous = db
        .query("SELECT 1 FROM pragma_table_info('friends') WHERE name='sender' AND pk=1")
        .get();
      if (previous)
        db.exec(`
        DROP INDEX IF EXISTS incoming;
        ALTER TABLE friends RENAME TO previous_friends;
        ALTER TABLE protections RENAME TO previous_protections;
      `);
      db.exec(`
      CREATE TABLE IF NOT EXISTS friends (
        sender TEXT REFERENCES accounts, recipient TEXT REFERENCES accounts,
        src TEXT REFERENCES social_cards, dst TEXT REFERENCES social_cards,
        accepted INTEGER NOT NULL DEFAULT 0, PRIMARY KEY(src,dst)
      );
      CREATE INDEX IF NOT EXISTS incoming ON friends(dst);
      CREATE TRIGGER IF NOT EXISTS retire_friends AFTER UPDATE OF deleted ON heroes
        WHEN NEW.deleted IS NOT NULL BEGIN
          DELETE FROM friends WHERE src=NEW.id OR dst=NEW.id;
        END;
      CREATE TABLE IF NOT EXISTS protections (
        owner TEXT REFERENCES accounts, target TEXT REFERENCES accounts,
        handle TEXT NOT NULL, mode TEXT NOT NULL, name TEXT NOT NULL, PRIMARY KEY(owner,target)
      );
      `);
      if (previous)
        db.exec(`
        INSERT INTO friends SELECT f.* FROM previous_friends f
          JOIN heroes a ON a.id=f.src JOIN heroes b ON b.id=f.dst
          WHERE a.deleted IS NULL AND b.deleted IS NULL;
        INSERT INTO protections SELECT p.owner,p.target,p.hero,p.mode,c.name
          FROM previous_protections p JOIN social_cards c ON c.hero=p.hero;
        DROP TABLE previous_friends;
        DROP TABLE previous_protections;
      `);
    })();
  }

  owner(hero: string) {
    return (
      this.db.query<{ account: string | null }, [string]>("SELECT account FROM heroes WHERE id=?").get(hero)
        ?.account ?? undefined
    );
  }

  card(player: Player) {
    const row = this.db
      .query<{ code: string }, [string]>("SELECT code FROM social_cards WHERE hero=?")
      .get(player.id);
    if (row) return row.code;
    const code = newCode();
    this.db.query("INSERT INTO social_cards VALUES (?,?,?)").run(player.id, player.name, code);
    return code;
  }

  // Old codes can be ordinary eight-letter words. Match only issued codes
  // so players can still talk about monsters, treasure and equipment.
  includesCode(text: string) {
    const line = text
      .normalize("NFKC")
      .replace(/\p{Cf}/gu, "")
      .toUpperCase();
    const candidates = /\b(?=([A-HJ-NP-Z2-9](?:[ -]?[A-HJ-NP-Z2-9]){7})\b)/g;
    for (const [, code] of line.matchAll(candidates))
      if (code && this.db.query("SELECT 1 FROM social_cards WHERE code=?").get(code.replace(/[ -]/g, "")))
        return true;
    return false;
  }

  audience(account: string) {
    return (
      this.db
        .query<{ audience: Audience }, [string]>("SELECT audience FROM privacy WHERE account=?")
        .get(account)?.audience ?? "everyone"
    );
  }

  #blocked(a: string, b: string) {
    return this.db
      .query(`SELECT 1 FROM protections WHERE mode='block'
      AND ((owner=? AND target=?) OR (owner=? AND target=?))`)
      .get(a, b, b, a);
  }

  muted(viewer: string, sender: string) {
    return !!this.db
      .query("SELECT 1 FROM protections WHERE owner=? AND target=? AND mode='mute'")
      .get(viewer, sender);
  }

  #relationship(a: string, b: string) {
    return this.db
      .query<{ sender: string; src: string; dst: string; accepted: number }, string[]>(
        "SELECT * FROM friends WHERE (src=? AND dst=?) OR (src=? AND dst=?)",
      )
      .get(a, b, b, a);
  }

  visible(src: string, dst: string) {
    const a = this.owner(src),
      b = this.owner(dst);
    if (!a || !b) return false;
    if (a === b) return true;
    if (this.#blocked(a, b)) return false;
    const audiences = [this.audience(a), this.audience(b)];
    return (
      !audiences.includes("nobody") &&
      (!audiences.includes("friends") || !!this.#relationship(src, dst)?.accepted)
    );
  }

  list(account: string, hero: string, connected: (hero: string) => boolean) {
    const friends = this.db
      .query<Omit<Friend, "online">, string[]>(`
      SELECT c.hero AS id,c.name,
        CASE WHEN f.accepted THEN 'friend' WHEN f.src=? THEN 'pending' ELSE 'incoming' END AS state
      FROM friends f JOIN social_cards c ON c.hero=CASE WHEN f.src=? THEN f.dst ELSE f.src END
      JOIN heroes h ON h.id=c.hero AND h.deleted IS NULL WHERE f.src=? OR f.dst=? ORDER BY state='incoming' DESC,c.name
    `)
      .all(hero, hero, hero, hero)
      .map((f) => ({
        ...f,
        online: f.state === "friend" && connected(f.id),
      }));
    const protections = this.db
      .query<Protection, [string]>(`
      SELECT handle AS id,name,mode FROM protections WHERE owner=? ORDER BY name
    `)
      .all(account);
    return { friends, protections, audience: this.audience(account) };
  }

  change(me: string, player: Player | undefined, action: SettingsAction) {
    if (action.type === "privacy") {
      this.db.query("INSERT OR REPLACE INTO privacy VALUES (?,?)").run(me, action.audience);
      if (action.audience === "nobody")
        this.db.query("DELETE FROM friends WHERE accepted=0 AND (sender=? OR recipient=?)").run(me, me);
      return;
    }
    if (action.type === "rotate") {
      if (!player) return "Choose a Hero name first.";
      this.db.query("UPDATE social_cards SET code=? WHERE hero=?").run(newCode(), player.id);
      return "Friend code replaced.";
    }
    const byCode = "code" in action;
    const id = byCode
      ? this.db
          .query<{ hero: string }, [string]>("SELECT hero FROM social_cards WHERE code=?")
          .get(action.code)?.hero
      : action.id;
    if (!id) return unavailable;
    if (action.type === "protect" && action.mode === "allow") {
      this.db.query("DELETE FROM protections WHERE owner=? AND handle=?").run(me, id);
      return;
    }
    const other = this.owner(id);
    if (!other || me === other || !this.db.query("SELECT 1 FROM social_cards WHERE hero=?").get(id))
      return unavailable;

    if (action.type === "report") {
      this.db.query("INSERT INTO reports VALUES (?,?,?,?)").run(me, other, action.reason, Date.now());
      return "Report saved locally.";
    }
    if (action.type === "protect") {
      this.db
        .query("INSERT OR REPLACE INTO protections SELECT ?,?,hero,?,name FROM social_cards WHERE hero=?")
        .run(me, other, action.mode, id);
      if (action.mode === "block")
        this.db
          .query("DELETE FROM friends WHERE (sender=? AND recipient=?) OR (sender=? AND recipient=?)")
          .run(me, other, other, me);
      return;
    }
    if (!player) return "Choose a Hero name first.";
    const pair = this.#relationship(player.id, id);
    if (action.type === "request") {
      if (
        pair ||
        this.#blocked(me, other) ||
        this.audience(me) === "nobody" ||
        this.audience(other) === "nobody"
      )
        return unavailable;
      if (!byCode && !this.visible(player.id, id)) return unavailable;
      if (!this.db.query("SELECT 1 FROM heroes WHERE id=? AND deleted IS NULL").get(id)) return unavailable;
      const full = this.db.query("SELECT 1 FROM friends WHERE src=? OR dst=? LIMIT 1 OFFSET 99");
      if (full.get(player.id, player.id) || full.get(id, id)) return "Friend list full.";
      this.db
        .query("INSERT INTO friends(sender,recipient,src,dst) VALUES (?,?,?,?)")
        .run(me, other, player.id, id);
      return "Friend request sent.";
    }
    if (!pair || (pair.sender === me ? pair.dst : pair.src) !== id) return unavailable;
    const state = pair.accepted ? "remove" : pair.sender === me ? "cancel" : "decline";
    if (action.action === "accept" && state === "decline")
      this.db.query("UPDATE friends SET accepted=1 WHERE src=? AND dst=?").run(id, player.id);
    else if (action.action === state)
      this.db.query("DELETE FROM friends WHERE src=? AND dst=?").run(pair.src, pair.dst);
    else return unavailable;
  }
}
