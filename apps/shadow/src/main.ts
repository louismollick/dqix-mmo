/**
 * The shadow host (docs/adr/0006-server-shadow.md): runs the server's own
 * copy of every player's solo game, from the journal their page sends, and
 * stores the saves that copy writes; and of every Visit, from the buttons its
 * Visit room relays (visit.ts). On the operator's machine (Docker, see
 * README "Hosting the shadow"), next to the Worker that hands out tickets.
 *
 * Environment:
 *   SHADOW_API      the server's address (https://...), whose /api/shadow it calls
 *   SHADOW_SECRET   shared with the server (wrangler secret SHADOW_SECRET)
 *   DQIX_ROM        the operator's ROM (default /data/rom.nds)
 *   DQIX_DATA       where the game is built and sessions keep their card (default /data)
 *   DQIX_ENGINE     the engine's source (default ../../engine): its hash is the engine's
 *                   version (engine-version.ts); a new one builds the game again
 *   MAX_SESSIONS    consoles at once (default 15 per CPU core): a solo game is one, a
 *                   Visit one per player; more are turned away
 *   SLOT            the operator's slot it runs in (s1..s4, README "Hosting the shadow"):
 *                   it takes only tickets for that slot, and keeps its games apart from
 *                   the other slots' (sessions-<slot>). Unset: one shadow (dev, e2e)
 *   PORT            default 8790
 *   DQIX_SHADOW_BIN, DQIX_SHADOW_EXTRACT   an engine already built (tests): no build
 *   SHADOW_ANY_CLOCK=1  tests only: games may boot at any time (e2e scripts pin the
 *                   clock, so random encounters replay alike); never in production
 *
 * Routes:
 *   GET /session?ticket=T   the page's WebSocket: ShadowStart (or ShadowResume), then the journal
 *   GET /visit              a Visit room's WebSocket (with the secret): ShadowVisitStart, then its buttons
 *   GET /health             {"sessions": n, "visits": v, "max": m}
 *
 * SIGTERM (a newer slot takes the site's new games): it drains. It goes on
 * serving whatever still reaches it (games already running, older pages and
 * Visit rooms), lets go of games idle for IDLE_MS, and exits once nothing is
 * left: no socket, game, Visit or save still being stored.
 */

import { timingSafeEqual } from "node:crypto";
import { readFileSync, rmSync } from "node:fs";
import { cpus } from "node:os";
import { join, resolve } from "node:path";
import { SUPPORTED_ROM } from "@dqix-mmo/protocol/rom";
import {
  SHADOW_GONE,
  SHADOW_SECRET_HEADER,
  SHADOW_VISIT_PATH,
  ShadowHello,
  ShadowVisitIn,
  type ShadowVisitOut,
  ShadowVisitStart,
  type Ticket,
  ticketForSlot,
  verifyTicket,
} from "@dqix-mmo/protocol/shadow";
import { buildGame } from "./build";
import { drain } from "./drain";
import { engineVersion } from "./engine-version";
import { type PageSocket, Session, type SessionConfig } from "./session";
import { VisitShadow } from "./visit";

const env = (name: string, fallback?: string): string => {
  const v = process.env[name] ?? fallback;
  if (v === undefined) throw new Error(`${name} is not set`);
  return v;
};

const data = resolve(env("DQIX_DATA", "/data")); // (builds run in engine/, games in their session's directory)
const rom = resolve(env("DQIX_ROM", join(data, "rom.nds")));
const secret = env("SHADOW_SECRET");
const secretBytes = Buffer.from(secret);
// The same dump every player's page requires (apps/web/src/rom.ts): another would catch everyone.
const romSha1 = new Bun.CryptoHasher("sha1").update(readFileSync(rom)).digest("hex");
if (romSha1 !== SUPPORTED_ROM.sha1) throw new Error(`${rom} isn't the supported ROM (sha1 ${romSha1})`);
const engine = resolve(env("DQIX_ENGINE", join(import.meta.dir, "../../../engine")));
const version = engineVersion(engine);
const slot = process.env.SLOT ?? "";
const built = process.env.DQIX_SHADOW_BIN
  ? { bin: resolve(process.env.DQIX_SHADOW_BIN), extract: resolve(env("DQIX_SHADOW_EXTRACT")) } // (games run in a directory of their own)
  : buildGame({ rom, engine, data, version, prune: !slot });
const cfg: SessionConfig = {
  api: env("SHADOW_API").replace(/\/$/, ""),
  secret,
  engine: [built.bin],
  rom,
  extract: built.extract,
  // (a slot's apart from the others' and from sessions/, which a shadow without a slot wipes at start)
  work: join(data, slot ? `sessions-${slot}` : "sessions"),
  version,
  anyClock: process.env.SHADOW_ANY_CLOCK === "1",
};
// Sessions left by a host that was stopped mid-game (they're scratch: their saves are on the server).
rmSync(cfg.work, { recursive: true, force: true });
const max = Number(process.env.MAX_SESSIONS ?? 15 * cpus().length);
/** Sessions one account may have at once (its Heroes: protocol MAX_HEROES). */
const PER_ACCOUNT = 4;
/** A solo session idle this long may be let go when the host is full (room()). */
const IDLE_MS = 10 * 60 * 1000;
/** Sessions whose server call hasn't returned yet: they count against the limits too. */
const starting = new Set<Session>();

/** The sessions running, by Hero (one each: opening a Hero elsewhere ends the old one). */
const sessions = new Map<string, Session>();
/** The Visits running: a console share each of their players. */
const visits = new Set<VisitShadow>();
/** Every open socket, solo and Visit: a draining host waits for them too. */
const sockets = new Set<Bun.ServerWebSocket<Socket>>();
/** Consoles running or starting, solo and on Visits (MAX_SESSIONS). */
const busy = () => sessions.size + starting.size + [...visits].reduce((n, v) => n + v.n, 0);
/**
 * Room for `n` more consoles: if the host is full, the session whose page
 * sent nothing for longest (a hidden or sleeping tab), if that's at least
 * IDLE_MS, is let go (it stores its last save and its page says it lost the
 * connection).
 */
function room(n: number): boolean {
  if (busy() + n <= max) return true;
  const idlest = [...sessions.values()].sort((a, b) => a.heard - b.heard)[0];
  if (!idlest || Date.now() - idlest.heard < IDLE_MS || busy() - 1 + n > max) return false;
  idlest.leave("let go: idle while the host was full");
  return true;
}

/** A page's socket: `page` (once it's open) is how its session talks to it. */
type Solo = { kind: "solo"; session: Session | null; token: string; ticket: Ticket; page: PageSocket | null };
/** A Visit room's socket: its messages before the Visit runs wait in `early`. */
type Visit = { kind: "visit"; visit: VisitShadow | null; early: string[] | null };
type Socket = Solo | Visit;

/** A Visit's room: the start (its tickets checked), then its buttons; closing it ends the Visit. */
async function visitMessage(ws: Bun.ServerWebSocket<Visit>, msg: string): Promise<void> {
  const send = (m: ShadowVisitOut) => ws.send(JSON.stringify(m));
  if (ws.data.early) return void ws.data.early.push(msg);
  if (ws.data.visit) {
    let m: ReturnType<typeof ShadowVisitIn.safeParse>;
    try {
      m = ShadowVisitIn.safeParse(JSON.parse(msg));
    } catch {
      return;
    }
    if (!m.success) return;
    if (m.data.t === "in") ws.data.visit.input(m.data.k, m.data.f, m.data.v);
    else ws.data.visit.end();
    return;
  }
  ws.data.early = [];
  let start: ReturnType<typeof ShadowVisitStart.safeParse>;
  try {
    start = ShadowVisitStart.safeParse(JSON.parse(msg));
  } catch {
    return ws.close(1008, "bad start");
  }
  if (!start.success) return ws.close(1008, "bad start");
  for (const p of start.data.players)
    if (!ticketForSlot(await verifyTicket(secret, p.ticket), slot)) return ws.close(1008, "bad ticket");
  // (the room left while its tickets were checked: no Visit, or it would run with nobody to end it)
  if (!sockets.has(ws)) return;
  if (!room(start.data.players.length)) {
    send({ t: "error", message: "the server's copies are all busy" });
    return ws.close(1013, "busy");
  }
  const visit = new VisitShadow(start.data, cfg, send, () => {
    visits.delete(visit);
    ws.close(1000, "done");
  });
  visits.add(visit);
  ws.data.visit = visit;
  visit.start();
  const early = ws.data.early;
  ws.data.early = null;
  for (const m of early) await visitMessage(ws, m);
}

const server = Bun.serve<Socket>({
  port: Number(process.env.PORT ?? 8790),
  async fetch(req, server) {
    const url = new URL(req.url);
    if (url.pathname === "/health")
      return Response.json({ sessions: sessions.size, visits: visits.size, max });
    if (url.pathname === SHADOW_VISIT_PATH) {
      const given = Buffer.from(req.headers.get(SHADOW_SECRET_HEADER) ?? "");
      if (given.byteLength !== secretBytes.byteLength || !timingSafeEqual(given, secretBytes))
        return new Response("not the server", { status: 403 });
      if (server.upgrade(req, { data: { kind: "visit", visit: null, early: null } })) return undefined;
      return new Response("WebSocket only", { status: 400 });
    }
    if (url.pathname !== "/session") return new Response("not found", { status: 404 });
    const token = url.searchParams.get("ticket") ?? "";
    const ticket = await verifyTicket(secret, token);
    if (!ticketForSlot(ticket, slot)) return new Response("bad ticket", { status: 403 });
    if (server.upgrade(req, { data: { kind: "solo", session: null, token, ticket, page: null } }))
      return undefined;
    return new Response("WebSocket only", { status: 400 });
  },
  websocket: {
    maxPayloadLength: 1 << 20,
    perMessageDeflate: true, // the journal (the Ghosts' poses) compresses well
    open(ws) {
      sockets.add(ws);
      if (ws.data.kind === "solo")
        ws.data.page = { send: (m) => ws.send(JSON.stringify(m)), close: () => ws.close(1000, "done") };
    },
    message(ws, msg) {
      if (ws.data.kind === "visit") {
        if (typeof msg === "string") void visitMessage(ws as Bun.ServerWebSocket<Visit>, msg);
        return;
      }
      const data = ws.data;
      const page = data.page;
      if (!page) return;
      if (typeof msg !== "string") {
        data.session?.journal(new Uint8Array(msg), page);
        return;
      }
      if (data.session) return;
      let start: ReturnType<typeof ShadowHello.safeParse>;
      try {
        start = ShadowHello.safeParse(JSON.parse(msg));
      } catch {
        return ws.close(1008, "bad start");
      }
      const t = data.ticket;
      if (!start.success) return ws.close(1008, "bad start");
      // A page whose socket dropped, back: its session, if it's still there, goes on with this socket.
      if (start.data.t === "resume") {
        const from = start.data.from;
        const session = [...sessions.values(), ...starting].find((s) => s.token === data.token);
        if (!session?.resume(page, from)) return ws.close(SHADOW_GONE, "gone");
        data.session = session;
        return;
      }
      const send = page.send;
      const all = [...sessions.values(), ...starting];
      if (all.filter((s) => s.ticket.player === t.player && s.ticket.hero !== t.hero).length >= PER_ACCOUNT) {
        send({ t: "error", message: "this account already plays as many Heroes as it can at once" });
        return ws.close(1013, "busy");
      }
      if (!room(1)) {
        send({ t: "error", message: "the server's copies are all busy" });
        return ws.close(1013, "busy");
      }
      const session = new Session(t, data.token, cfg, page, () => {
        starting.delete(session);
        if (sessions.get(t.hero) === session) sessions.delete(t.hero);
      });
      data.session = session;
      starting.add(session);
      // Once the server says this lease is the Hero's, it replaces any other session of the Hero.
      void session.start(start.data, () => {
        starting.delete(session);
        const old = sessions.get(t.hero);
        sessions.set(t.hero, session);
        if (old && old !== session) old.stop("the Hero was opened in a newer session");
      });
    },
    close(ws, code) {
      sockets.delete(ws);
      // A Visit's room gone: run what came and store who got home (as its "end").
      if (ws.data.kind === "visit") ws.data.visit?.end();
      else if (ws.data.page) ws.data.session?.socketClosed(ws.data.page, code);
    },
  },
});
let draining = false;
process.on("SIGTERM", () => {
  if (draining) return; // (the VPS deploy script's `commit`, outside this repo: deploy.yml, sends it to every older slot, again each deploy)
  draining = true;
  console.log(`draining: ${busy()} consoles, ${sockets.size} sockets`);
  drain({
    sessions: () => sessions.values(),
    empty: () => !sockets.size && !sessions.size && !starting.size && !visits.size,
    exit: () => {
      console.log("drained: nothing left, exiting");
      process.exit(0);
    },
    idleMs: IDLE_MS,
  });
});

console.log(`engine ${version}`);
console.log(`shadow host on :${server.port}, up to ${max} consoles, the game from ${rom}`);
