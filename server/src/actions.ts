import type { Database } from "bun:sqlite";
import type { ActionReply } from "@dqix/wire/messages";

// A receipt and its journal entry share a transaction. Until a portable
// save includes the action, the receipt belongs to the recoverable game.
export class Receipts {
  constructor(
    private db: Database,
    private hero: string,
  ) {}
  find(id: string): ActionReply | undefined {
    const row = this.db
      .query<{ reason: ActionReply["reason"] | null }, [string, string]>(
        "SELECT reason FROM receipts WHERE hero=? AND id=?",
      )
      .get(this.hero, id);
    if (row) return { type: "actionReply", id, ...(row.reason && { reason: row.reason }) };
  }
  write(reply: ActionReply) {
    if (reply.reason === "busy") return;
    if (!this.db.inTransaction) throw Error("Receipt outside frame transaction");
    this.db.query("INSERT INTO receipts VALUES (?,?,?,0)").run(this.hero, reply.id, reply.reason ?? null);
  }
  dirty() {
    return !!this.db.query("SELECT 1 FROM receipts WHERE hero=? AND portable=0 LIMIT 1").get(this.hero);
  }
  saved() {
    this.db.query("UPDATE receipts SET portable=1 WHERE hero=? AND portable=0").run(this.hero);
    // Keep retries across reconnects bounded. Unsaved actions still belong to the journal.
    this.db
      .query(`DELETE FROM receipts WHERE hero=? AND portable=1 AND rowid < (
      SELECT rowid FROM receipts WHERE hero=? AND portable=1 ORDER BY rowid DESC LIMIT 1 OFFSET 99
    )`)
      .run(this.hero, this.hero);
  }
}
