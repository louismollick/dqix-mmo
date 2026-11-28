import { DurableObject } from "cloudflare:workers";
import {
  parseVisitClientMessage,
  VISIT_LIMITS,
  type VisitPlayer,
  type VisitServerMessage,
} from "@dqix-mmo/protocol/visit";
import type { Env } from "./env";
import { RateLimit } from "./rate";

/** A player in the room. `k` is their console once the Visit started. */
interface Member {
  id: string;
  ws: WebSocket;
  name: string | null;
  host: boolean;
  save: string | null;
  rtt: number | null;
  k: number | null;
  limit: RateLimit;
}

/** Close codes the client acts on. */
export const CLOSE_ENDED = 4010;

/** Fingerprints kept waiting for the other PCs' (a PC far behind sends its own late). */
const MAX_PENDING_FINGERPRINTS = 1000;

/**
 * One Visit, keyed by its code: a lobby until the Host starts, then the wire
 * between the players' PCs (protocol: packages/protocol/src/visit.ts).
 *
 * Unlike the Map rooms it keeps state in memory (the saves, who is which
 * console, fingerprints waiting to be compared), so it doesn't hibernate:
 * the object stays up while anyone is connected, and during play inputs
 * arrive every frame anyway.
 */
export class VisitRoom extends DurableObject<Env> {
  private members: Member[] = [];
  private started = false;
  /** fingerprints[frame]: the first PC's, and how many PCs have sent theirs */
  private readonly fingerprints = new Map<number, { h: string[]; from: number }>();

  override async fetch(req: Request): Promise<Response> {
    if (req.headers.get("Upgrade") !== "websocket") return new Response("bad request", { status: 400 });
    const { 0: client, 1: server } = new WebSocketPair();
    server.accept();
    if (this.started) {
      // Joining a Visit in progress means restarting it with one more console (not yet).
      server.close(CLOSE_ENDED, "This Visit has already started.");
      return new Response(null, { status: 101, webSocket: client });
    }
    const me: Member = {
      id: crypto.randomUUID().slice(0, 8),
      ws: server,
      name: null,
      host: false,
      save: null,
      rtt: null,
      k: null,
      limit: new RateLimit(VISIT_LIMITS.messagesPerSecond, VISIT_LIMITS.messagesPerSecond * 3, Date.now()),
    };
    this.members.push(me);
    server.addEventListener("message", (e) => this.receive(me, e.data));
    server.addEventListener("close", () => this.left(me));
    server.addEventListener("error", () => this.left(me));
    return new Response(null, { status: 101, webSocket: client });
  }

  private receive(me: Member, raw: string | ArrayBuffer) {
    if (raw === "ping") return me.ws.send("pong");
    if (!me.limit.take(Date.now())) return this.end(`${me.name ?? "A player"} sent too many messages.`);
    const msg = parseVisitClientMessage(raw);
    if (!msg) return send(me.ws, { t: "error", message: "bad message" });
    switch (msg.t) {
      case "join": {
        if (this.started || me.name !== null) return;
        if (this.joined().length >= VISIT_LIMITS.players)
          return me.ws.close(CLOSE_ENDED, "This Visit is full.");
        if (msg.host && this.members.some((m) => m.host))
          return me.ws.close(CLOSE_ENDED, "This Visit already has a Host.");
        Object.assign(me, { name: msg.name, host: msg.host, save: msg.save });
        return this.sendLobby();
      }
      case "rtt":
        me.rtt = msg.ms;
        return this.started ? undefined : this.sendLobby();
      case "start":
        return this.start(me, msg.delay, msg.rtc, msg.utcOffset);
      case "in":
        if (me.k === null) return;
        return this.broadcast({ t: "in", k: me.k, f: msg.f, v: msg.v }, me);
      case "fp":
        return this.compare(msg.f, msg.h);
    }
  }

  /** The Host starts the Visit with everyone in the lobby: the Host is console 0, guests follow in join order. */
  private start(by: Member, delay: number, rtc: number, utcOffset: number) {
    const players = this.joined();
    if (!by.host || this.started) return send(by.ws, { t: "error", message: "only the Host can start" });
    if (players.length < 2) return send(by.ws, { t: "error", message: "nobody to play with yet" });
    players.sort((a, b) => Number(b.host) - Number(a.host));
    this.started = true;
    players.forEach((m, k) => {
      m.k = k;
    });
    for (const m of this.members.filter((m) => m.k === null))
      m.ws.close(CLOSE_ENDED, "The Visit started without you.");
    const saves = players.map((m) => ({ name: m.name ?? "?", save: m.save ?? "" }));
    for (const m of players) {
      send(m.ws, { t: "start", you: m.k ?? 0, delay, rtc, utcOffset, players: saves });
      m.save = null; // the room only passes saves on
    }
  }

  /** Every PC reports every console's fingerprint at the same frames; they must all agree. */
  private compare(frame: number, h: string[]) {
    const n = this.joined().length;
    const seen = this.fingerprints.get(frame);
    if (!seen) {
      this.fingerprints.set(frame, { h, from: 1 });
      if (this.fingerprints.size > MAX_PENDING_FINGERPRINTS) {
        const oldest = this.fingerprints.keys().next().value;
        if (oldest !== undefined) this.fingerprints.delete(oldest);
      }
      return;
    }
    const differs = h.findIndex((x, i) => x !== seen.h[i]);
    if (differs >= 0 || h.length !== seen.h.length) {
      const k = Math.max(0, differs);
      const who = this.members.find((m) => m.k === k)?.name ?? `console ${k + 1}`;
      return this.end(
        `Out of sync: the PCs disagree about ${who}'s game at frame ${frame}. The Visit can't go on; start a new one.`,
      );
    }
    if (++seen.from >= n) this.fingerprints.delete(frame);
  }

  private left(me: Member) {
    if (!this.members.includes(me)) return;
    this.members = this.members.filter((m) => m !== me);
    if (this.started && me.k !== null) return this.end(`${me.name ?? "A player"} left the Visit.`);
    if (!this.started) this.sendLobby();
    if (this.members.length === 0) this.reset();
  }

  /** Ends the Visit for everyone; the room is then free for a new one. */
  private end(reason: string) {
    const everyone = this.members;
    this.reset();
    for (const m of everyone) {
      send(m.ws, { t: "end", reason });
      m.ws.close(CLOSE_ENDED, "Visit ended");
    }
  }

  private reset() {
    this.members = [];
    this.started = false;
    this.fingerprints.clear();
  }

  private joined() {
    return this.members.filter((m) => m.name !== null);
  }

  private sendLobby() {
    const players: VisitPlayer[] = this.joined().map((m) => ({
      id: m.id,
      name: m.name ?? "?",
      host: m.host,
      rtt: m.rtt,
    }));
    for (const m of this.members) send(m.ws, { t: "lobby", you: m.id, players });
  }

  private broadcast(msg: VisitServerMessage, except: Member) {
    const data = JSON.stringify(msg);
    for (const m of this.members)
      if (m !== except && m.k !== null && m.ws.readyState === WebSocket.OPEN) m.ws.send(data);
  }
}

function send(ws: WebSocket, msg: VisitServerMessage) {
  if (ws.readyState === WebSocket.OPEN) ws.send(JSON.stringify(msg));
}
