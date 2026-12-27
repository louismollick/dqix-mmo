import type { Database } from "bun:sqlite";
import type { ActionReply } from "@dqix/wire/messages";

// A receipt and its journal entry share a transaction. Until a portable
// save includes the action, both belong to the exact running build.
export class Receipts {
  constructor(
    private db: Database,
    private hero: string,
  ) {}
  find(id: string): ActionReply | undefined {
    const row = this.db
      .query<{ answer: Uint8Array }, [string, string]>("SELECT answer FROM receipts WHERE hero=? AND id=?")
      .get(this.hero, id);
    if (row) return JSON.parse(new TextDecoder().decode(Bun.zstdDecompressSync(row.answer)));
  }
  write(reply: ActionReply) {
    if (!this.db.inTransaction) throw Error("Receipt outside frame transaction");
    const bytes = Bun.zstdCompressSync(Buffer.from(JSON.stringify(reply)), { level: 1 });
    this.db.query("INSERT INTO receipts VALUES (?,?,?,0)").run(this.hero, reply.id, bytes);
  }
  dirty() {
    return !!this.db.query("SELECT 1 FROM receipts WHERE hero=? AND portable=0 LIMIT 1").get(this.hero);
  }
  saved() {
    this.db.query("UPDATE receipts SET portable=1 WHERE hero=? AND portable=0").run(this.hero);
  }
}
