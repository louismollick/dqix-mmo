/**
 * The shadow host (docs/adr/0006-server-shadow.md): runs the server's own
 * copy of every player's solo game, from the journal their page sends, and
 * stores the saves that copy writes. On the operator's machine (Docker, see
 * README "Hosting the shadow"), next to the Worker that hands out tickets.
 *
 * Environment:
 *   SHADOW_API      the server's address (https://...), whose /api/shadow it calls
 *   SHADOW_SECRET   shared with the server (wrangler secret SHADOW_SECRET)
 *   DQIX_ROM        the operator's ROM (default /data/rom.nds)
 *   DQIX_DATA       where the game is built and sessions keep their card (default /data)
 *   DQIX_ENGINE     the engine's source (default ../../engine)
 *   ENGINE_VERSION  the engine's commit (a new one builds the game again)
 *   MAX_SESSIONS    games at once (default 15 per CPU core); more are turned away
 *   PORT            default 8790
 *   DQIX_SHADOW_BIN, DQIX_SHADOW_EXTRACT   an engine already built (tests): no build
 *
 * Routes:
 *   GET /session?ticket=T   the page's WebSocket: ShadowStart, then the journal
 *   GET /health             {"sessions": n, "max": m}
 */

import { readFileSync } from "node:fs";
import { cpus } from "node:os";
import { join, resolve } from "node:path";
import { SUPPORTED_ROM } from "@dqix-mmo/protocol/rom";
import { type ShadowMessage, ShadowStart, type Ticket, verifyTicket } from "@dqix-mmo/protocol/shadow";
import { buildGame } from "./build";
import { Session, type SessionConfig } from "./session";

const env = (name: string, fallback?: string): string => {
  const v = process.env[name] ?? fallback;
  if (v === undefined) throw new Error(`${name} is not set`);
  return v;
};

const data = env("DQIX_DATA", "/data");
const rom = env("DQIX_ROM", join(data, "rom.nds"));
const secret = env("SHADOW_SECRET");
// The same dump every player's page requires (apps/web/src/rom.ts): another would catch everyone.
const romSha1 = new Bun.CryptoHasher("sha1").update(readFileSync(rom)).digest("hex");
if (romSha1 !== SUPPORTED_ROM.sha1) throw new Error(`${rom} isn't the supported ROM (sha1 ${romSha1})`);
const built = process.env.DQIX_SHADOW_BIN
  ? { bin: process.env.DQIX_SHADOW_BIN, extract: env("DQIX_SHADOW_EXTRACT") }
  : buildGame({
      rom,
      engine: resolve(env("DQIX_ENGINE", join(import.meta.dir, "../../../engine"))),
      data,
      version: env("ENGINE_VERSION", "dev"),
    });
const cfg: SessionConfig = {
  api: env("SHADOW_API").replace(/\/$/, ""),
  secret,
  engine: [built.bin],
  rom,
  extract: built.extract,
  work: join(data, "sessions"),
};
const max = Number(process.env.MAX_SESSIONS ?? 15 * cpus().length);

/** The sessions running, by Hero (one each: opening a Hero elsewhere ends the old one). */
const sessions = new Map<string, Session>();
type Socket = { session: Session | null; token: string; ticket: Ticket };

const server = Bun.serve<Socket>({
  port: Number(process.env.PORT ?? 8790),
  async fetch(req, server) {
    const url = new URL(req.url);
    if (url.pathname === "/health") return Response.json({ sessions: sessions.size, max });
    if (url.pathname !== "/session") return new Response("not found", { status: 404 });
    const token = url.searchParams.get("ticket") ?? "";
    const ticket = await verifyTicket(secret, token);
    if (!ticket) return new Response("bad ticket", { status: 403 });
    if (server.upgrade(req, { data: { session: null, token, ticket } })) return undefined;
    return new Response("WebSocket only", { status: 400 });
  },
  websocket: {
    maxPayloadLength: 1 << 20,
    message(ws, msg) {
      const send = (m: ShadowMessage) => ws.send(JSON.stringify(m));
      if (typeof msg !== "string") {
        ws.data.session?.journal(new Uint8Array(msg));
        return;
      }
      if (ws.data.session) return;
      let start: ReturnType<typeof ShadowStart.safeParse>;
      try {
        start = ShadowStart.safeParse(JSON.parse(msg));
      } catch {
        return ws.close(1008, "bad start");
      }
      const t = ws.data.ticket;
      if (!start.success) return ws.close(1008, "bad start");
      if (sessions.size >= max) {
        send({ t: "error", message: "the server's copies are all busy" });
        return ws.close(1013, "busy");
      }
      const session = new Session(t, ws.data.token, cfg, send, () => {
        if (sessions.get(t.hero) === session) sessions.delete(t.hero);
        ws.close(1000, "done");
      });
      ws.data.session = session;
      // Once the server says this lease is the Hero's, it replaces any other session of the Hero.
      void session.start(start.data, () => {
        const old = sessions.get(t.hero);
        sessions.set(t.hero, session);
        if (old && old !== session) old.stop();
      });
    },
    close(ws) {
      ws.data.session?.leave();
    },
  },
});
console.log(`shadow host on :${server.port}, up to ${max} games, the game from ${rom}`);
