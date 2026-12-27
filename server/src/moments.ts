import { Database } from "bun:sqlite";
import { mkdir, readdir, rename, rm, statfs, writeFile } from "node:fs/promises";
import type { Game } from "./game.ts";
import { hostOf } from "./visit.ts";

export const MAX_IMAGE = 2 << 20;
export const MAX_REPORTS = 100;

export async function reports(dir: string) {
  return (await readdir(dir)).filter((name) => /^\d{13}\.sqlite$/.test(name)).sort();
}

// A private database per report, containing only the rows recovery reads.
// Keep the Visit's seat order, including disconnected players.
function freeze(game: Game, info: string, picture: Uint8Array) {
  using copy = new Database(":memory:");
  copy.query("ATTACH ? AS live").run(game.db.filename);
  copy.transaction(() => {
    const host = hostOf(game.db, game.hero);
    copy.query("CREATE TABLE visits AS SELECT * FROM live.visits WHERE host=?").run(host ?? null);
    copy
      .query("CREATE TABLE seats AS SELECT * FROM live.seats WHERE host=? ORDER BY rowid")
      .run(host ?? null);
    copy
      .query(
        "CREATE TABLE heroes AS SELECT id,save FROM live.heroes WHERE id=? OR id IN (SELECT hero FROM seats)",
      )
      .run(game.hero);
    for (const table of ["games", "snapshots", "snapshot_parts", "inputs"])
      copy.exec(`CREATE TABLE ${table} AS SELECT * FROM live.${table} WHERE hero IN (SELECT id FROM heroes)`);
    copy.exec("CREATE TABLE report(info TEXT, picture BLOB)");
    copy.query("INSERT INTO report VALUES(?,?)").run(info, picture);
  })();
  return copy.serialize();
}

export class Moments {
  constructor(
    private build: string,
    private client?: string,
  ) {}
  private next = new Map<string, number>();
  private writing = false;

  async save(request: Request, account: string, current: () => { game?: Game; map?: string } | undefined) {
    const now = Date.now();
    const h = request.headers;
    const width = Number(h.get("x-width")),
      height = Number(h.get("x-height")),
      ratio = Number(h.get("x-ratio"));
    const agent = h.get("user-agent");
    if (
      h.get("content-type") !== "image/jpeg" ||
      !agent ||
      agent.length > 512 ||
      ![width, height].every((n) => Number.isInteger(n) && n > 0 && n <= 16384) ||
      !(ratio > 0 && ratio <= 16)
    )
      return 400;
    if ((this.next.get(account) ?? 0) > now) return 429;
    if (!current()?.game) return 409;
    for (const [id, until] of this.next) if (until <= now) this.next.delete(id);
    this.next.set(account, now + 60000);
    let picture: Uint8Array;
    try {
      const bytes = await request.bytes();
      if (bytes.length > MAX_IMAGE) return 413;
      if (bytes[0] !== 255 || bytes[1] !== 216) return 400;
      const image = new Bun.Image(bytes, { maxPixels: 1600 * 1600 });
      const meta = await image.metadata();
      if (meta.format !== "jpeg" || Math.max(meta.width, meta.height) > 1600) return 400;
      picture = await image.jpeg({ quality: 92 }).bytes();
      if (picture.length > MAX_IMAGE) return 413;
    } catch {
      return 400;
    }
    const { game, map = "" } = current() ?? {};
    if (!game) return 409;
    if (this.writing) return 503;
    this.writing = true;
    try {
      const dir = `${game.db.filename}.moments`;
      const time = Date.now();
      const { hero, frame } = game;
      const info = JSON.stringify({
        time,
        hero,
        frame,
        map,
        width,
        height,
        ratio,
        agent,
        build: this.build,
        client: this.client,
      });
      const data = freeze(game, info, picture);
      await mkdir(dir, { recursive: true, mode: 0o700 });
      const { bavail, bsize } = await statfs(dir);
      if (bavail * bsize < data.length + 256 * 1024 * 1024) return 507;
      const names = await reports(dir);
      await writeFile(`${dir}/pending`, data, { mode: 0o600 });
      for (const name of names.slice(0, Math.max(0, names.length - MAX_REPORTS + 1)))
        await rm(`${dir}/${name}`);
      await rename(`${dir}/pending`, `${dir}/${time}.sqlite`);
      return 204;
    } catch {
      return 503;
    } finally {
      this.writing = false;
    }
  }
}
