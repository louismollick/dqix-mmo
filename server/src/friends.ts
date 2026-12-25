import type { Database } from "bun:sqlite";
import { randomBytes } from "node:crypto";
import type { Audience, Friend, Player, Protection, SettingsAction } from "@dqix/wire/social";

const newCode = () => randomBytes(5).toString("hex").toUpperCase();
const unavailable = "That Hero is unavailable.";

/** Account IDs stay in SQLite. Public IDs always refer to the specific Heroes the players picked. */
export class Friends {
  constructor(private readonly db: Database) {
    db.exec(`
      CREATE TABLE IF NOT EXISTS social_cards (
        hero TEXT PRIMARY KEY REFERENCES heroes, name TEXT NOT NULL, code TEXT UNIQUE NOT NULL
      );
      CREATE TABLE IF NOT EXISTS privacy (
        account TEXT PRIMARY KEY REFERENCES accounts, audience TEXT NOT NULL
      );
      CREATE TABLE IF NOT EXISTS friends (
        sender TEXT REFERENCES accounts, recipient TEXT REFERENCES accounts,
        src TEXT REFERENCES social_cards, dst TEXT REFERENCES social_cards,
        accepted INTEGER NOT NULL DEFAULT 0, PRIMARY KEY(sender,recipient)
      );
      CREATE INDEX IF NOT EXISTS incoming ON friends(recipient);
      CREATE TABLE IF NOT EXISTS protections (
        owner TEXT REFERENCES accounts, target TEXT REFERENCES accounts,
        hero TEXT REFERENCES social_cards, mode TEXT NOT NULL, PRIMARY KEY(owner,target)
      );
      CREATE TABLE IF NOT EXISTS reports (
        reporter TEXT REFERENCES accounts, target TEXT REFERENCES accounts, reason TEXT NOT NULL, created INTEGER NOT NULL
      );
    `);
  }

  owner(hero: string) {
    return this.db.query<{ account: string }, [string]>("SELECT account FROM heroes WHERE id=?").get(hero)
      ?.account;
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
        "SELECT * FROM friends WHERE (sender=? AND recipient=?) OR (sender=? AND recipient=?)",
      )
      .get(a, b, b, a);
  }

  visible(a: string, b: string) {
    if (a === b) return true;
    if (this.#blocked(a, b)) return false;
    const audiences = [this.audience(a), this.audience(b)];
    return (
      !audiences.includes("nobody") &&
      (!audiences.includes("friends") || !!this.#relationship(a, b)?.accepted)
    );
  }

  list(account: string, connected: (hero: string) => boolean) {
    const friends = this.db
      .query<Omit<Friend, "online">, string[]>(`
      SELECT c.hero AS id,c.name,
        CASE WHEN f.accepted THEN 'friend' WHEN f.sender=? THEN 'pending' ELSE 'incoming' END AS state
      FROM friends f JOIN social_cards c ON c.hero=CASE WHEN f.sender=? THEN f.dst ELSE f.src END
      WHERE f.sender=? OR f.recipient=? ORDER BY state='incoming' DESC,c.name
    `)
      .all(account, account, account, account)
      .map((f) => ({
        ...f,
        online: f.state === "friend" && connected(f.id),
      }));
    const protections = this.db
      .query<Protection, [string]>(`
      SELECT p.hero AS id,c.name,p.mode FROM protections p JOIN social_cards c ON c.hero=p.hero
      WHERE p.owner=? ORDER BY c.name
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
    const other = this.owner(id);
    if (!other || me === other || !this.db.query("SELECT 1 FROM social_cards WHERE hero=?").get(id))
      return unavailable;

    if (action.type === "report") {
      this.db.query("INSERT INTO reports VALUES (?,?,?,?)").run(me, other, action.reason, Date.now());
      return "Report saved locally.";
    }
    if (action.type === "protect") {
      if (action.mode === "allow")
        this.db.query("DELETE FROM protections WHERE owner=? AND target=?").run(me, other);
      else {
        this.db.query("INSERT OR REPLACE INTO protections VALUES (?,?,?,?)").run(me, other, id, action.mode);
        if (action.mode === "block")
          this.db
            .query("DELETE FROM friends WHERE (sender=? AND recipient=?) OR (sender=? AND recipient=?)")
            .run(me, other, other, me);
      }
      return;
    }
    const pair = this.#relationship(me, other);
    if (action.type === "request") {
      if (!player) return "Choose a Hero name first.";
      if (
        pair ||
        this.#blocked(me, other) ||
        this.audience(me) === "nobody" ||
        this.audience(other) === "nobody"
      )
        return unavailable;
      if (!byCode && !this.visible(me, other)) return unavailable;
      if (!this.db.query("SELECT 1 FROM heroes WHERE id=? AND deleted IS NULL").get(id)) return unavailable;
      this.db
        .query("INSERT INTO friends(sender,recipient,src,dst) VALUES (?,?,?,?)")
        .run(me, other, player.id, id);
      return "Friend request sent.";
    }
    if (!pair || (pair.sender === me ? pair.dst : pair.src) !== id) return unavailable;
    const state = pair.accepted ? "remove" : pair.sender === me ? "cancel" : "decline";
    if (action.action === "accept" && state === "decline")
      this.db.query("UPDATE friends SET accepted=1 WHERE sender=? AND recipient=?").run(other, me);
    else if (action.action === state)
      this.db.query("DELETE FROM friends WHERE src=? AND dst=?").run(pair.src, pair.dst);
    else return unavailable;
  }
}
