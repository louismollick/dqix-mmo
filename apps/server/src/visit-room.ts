import { DurableObject } from "cloudflare:workers";
import type { PlayerId } from "@dqix-mmo/protocol";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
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
  player: PlayerId;
  ws: WebSocket;
  name: string | null;
  host: boolean;
  save: string | null;
  /** The Hero this player plays and the lease their page opened it with (where a gone PC's save goes). */
  hero: { id: string; lease: string } | null;
  rtt: number | null;
  k: number | null;
  /** The next frame of buttons expected from them (they come in order). */
  next: number;
  /** When their last buttons came (Date.now()). */
  lastInput: number;
  /** Past its loading screen: every bot done (the "ready" message). */
  ready: boolean;
  limit: RateLimit;
}

/** A Visit as the Social room opened it: who hosts, and who may join. */
interface Invited {
  host: PlayerId;
  /** The players let in, the Host included, in the order they were. */
  invited: PlayerId[];
}

/** What admit() did: let them in, or why not (the Visit plays already: who is on it). */
export type Admitted =
  | { t: "added" }
  | { t: "full" }
  | { t: "closed" }
  | { t: "started"; players: PlayerId[] };

/** Close codes the client acts on. */
export const CLOSE_ENDED = 4010;

/** Fingerprints kept waiting for the other PCs' (a PC far behind sends its own late). */
const MAX_PENDING_FINGERPRINTS = 1000;
/** A PC that sends no buttons for this long has stopped: the Visit ends (ms). */
export const STALL_MS = 30_000;
/** Extra time for the first buttons: each PC still copies the ROM and boots its consoles. */
const BOOT_GRACE_MS = 60_000;

/**
 * One Visit, keyed by its code: a lobby until the Host starts, then the wire
 * between the players' PCs (protocol: packages/protocol/src/visit.ts).
 *
 * The Social room opens it (open()) once an ask is answered yes, and lets
 * more players in (admit()) until the Host starts: only they get in, and the
 * Host is the one whose world it is. Without accounts (local dev), a room
 * nobody opened takes anyone, and the Host says so itself (the dev URL,
 * apps/web/src/visit/VisitView.tsx).
 *
 * Unlike the Map rooms it keeps state in memory (the saves, who is which
 * console, fingerprints waiting to be compared), so it doesn't hibernate:
 * the object stays up while anyone is connected, and during play inputs
 * arrive every frame anyway. Only who was let in is stored, as they may take
 * a while to come.
 */
export class VisitRoom extends DurableObject<Env> {
  private members: Member[] = [];
  private started = false;
  private invited: Invited | null = null;
  /** fingerprints[frame]: the first PC's, and how many PCs have sent theirs */
  private readonly fingerprints = new Map<number, { h: string[]; from: number }>();
  private watch: ReturnType<typeof setInterval> | null = null;
  /** Every PC said every bot is done: from now on a PC that goes is played home by the others (before that, every copy of its console may not be at the same point yet). */
  private ready = false;
  /** Gone players whose save the others will send: console k, whose Hero, with which lease. */
  private readonly gone = new Map<number, { player: string; hero: { id: string; lease: string } }>();

  /** The Social room: a Visit in `host`'s world, for these players (the Host among them). */
  async open(host: PlayerId, invited: PlayerId[]): Promise<void> {
    this.invited = { host, invited };
    await this.ctx.storage.put("invited", this.invited);
  }

  /** The Social room: one more player for this Visit, while it hasn't started. */
  async admit(player: PlayerId): Promise<Admitted> {
    const v = await this.loadInvited();
    if (!v) return { t: "closed" };
    if (this.started) {
      const players = this.joined().map((m) => m.player);
      if (players.includes(player)) return { t: "added" }; // (on it already)
      return players.length >= VISIT_LIMITS.players ? { t: "full" } : { t: "started", players };
    }
    if (v.invited.includes(player)) return { t: "added" };
    if (v.invited.length >= VISIT_LIMITS.players) return { t: "full" };
    v.invited.push(player);
    await this.ctx.storage.put("invited", v);
    this.sendLobby();
    return { t: "added" };
  }

  override async fetch(req: Request): Promise<Response> {
    const player = req.headers.get("X-Player");
    if (!player || req.headers.get("Upgrade") !== "websocket")
      return new Response("bad request", { status: 400 });
    const invited = await this.loadInvited();
    const { 0: client, 1: server } = new WebSocketPair();
    server.accept();
    const refuse = (reason: string) => {
      server.close(CLOSE_ENDED, reason);
      return new Response(null, { status: 101, webSocket: client });
    };
    // Joining a Visit in progress means restarting it with one more console: ask its Host again.
    if (this.started) return refuse("This Visit has already started: ask its Host again to be let in.");
    if (invited ? !invited.invited.includes(player) : !!this.env.CLERK_SECRET_KEY)
      return refuse("This Visit is only for the players its Host let in.");
    if (this.members.some((m) => m.player === player)) return refuse("You're already in this Visit.");
    const me: Member = {
      id: crypto.randomUUID().slice(0, 8),
      player,
      ws: server,
      name: null,
      host: false,
      save: null,
      hero: null,
      rtt: null,
      k: null,
      next: 0,
      lastInput: 0,
      ready: false,
      limit: new RateLimit(VISIT_LIMITS.messagesPerSecond, VISIT_LIMITS.messagesPerSecond * 3, Date.now()),
    };
    this.members.push(me);
    server.addEventListener("message", (e) => this.receive(me, e.data));
    server.addEventListener("close", () => this.left(me));
    server.addEventListener("error", () => this.left(me));
    return new Response(null, { status: 101, webSocket: client });
  }

  private async loadInvited(): Promise<Invited | null> {
    this.invited ??= (await this.ctx.storage.get<Invited>("invited")) ?? null;
    return this.invited;
  }

  private receive(me: Member, raw: string | ArrayBuffer) {
    // A PC already gone (stalled, closed) or said bye: what it still sends is late, and others filled its frames.
    if (!this.members.includes(me)) return;
    if (!me.limit.take(Date.now())) return this.end(`${me.name ?? "A player"} sent too many messages.`);
    if (raw === "ping") return me.ws.send("pong");
    const msg = parseVisitClientMessage(raw);
    if (!msg) return send(me.ws, { t: "error", message: "bad message" });
    switch (msg.t) {
      case "join": {
        if (this.started || me.name !== null) return;
        if (this.joined().length >= VISIT_LIMITS.players)
          return me.ws.close(CLOSE_ENDED, "This Visit is full.");
        // The Host is the one whose world it is; a dev Visit's says so itself.
        const host = this.invited ? this.invited.host === me.player : msg.host;
        if (host && this.members.some((m) => m.host))
          return me.ws.close(CLOSE_ENDED, "This Visit already has a Host.");
        Object.assign(me, { name: msg.name, host, save: msg.save, hero: msg.hero ?? null });
        return this.sendLobby();
      }
      case "say": {
        if (me.name === null) return;
        const line: VisitServerMessage = { t: "chat", name: me.name, text: msg.text, at: Date.now() };
        for (const m of this.joined()) send(m.ws, line);
        return;
      }
      case "rtt":
        me.rtt = msg.ms;
        return this.started ? undefined : this.sendLobby();
      case "start":
        return this.start(me, msg);
      case "in":
        if (me.k === null) return;
        if (msg.f !== me.next) return this.end(`${me.name}'s game sent its buttons out of order.`);
        me.next += msg.v.length;
        me.lastInput = Date.now();
        return this.broadcast({ t: "in", k: me.k, f: msg.f, v: msg.v }, me);
      case "fp":
        return this.compare(msg.f, msg.h);
      case "leaving":
        if (me.k === null) return;
        return this.broadcast({ t: "leaving", k: me.k, ...(msg.next && { next: msg.next }) }, me);
      case "ready":
        me.ready = true;
        this.ready ||= this.started && this.joined().every((m) => m.ready);
        return;
      case "bye":
        // home and stored: closing now is no loss, not a PC gone (in the lobby: a Guest backing out frees their place)
        this.members = this.members.filter((m) => m !== me);
        if (!this.started && me.host) return this.end(`${me.name ?? "The Host"} left, so the Visit is off.`);
        if (!this.started && this.invited) {
          this.invited.invited = this.invited.invited.filter((p) => p !== me.player);
          void this.ctx.storage.put("invited", this.invited);
          this.sendLobby();
        }
        me.ws.close(CLOSE_ENDED, "Visit over");
        if (this.started && this.joined().length === 0) this.end("Visit over");
        return;
      case "save":
        // every PC still here sends the same one (its console home there, runner.ts): the first is stored
        if (me.k === null) return;
        return this.storeSave(msg.k, msg.save);
    }
  }

  /** The Host starts the Visit with everyone in the lobby: the Host is console 0, guests follow in join order. */
  private start(
    by: Member,
    {
      delay,
      rtc,
      utcOffset,
      wideSide,
      meet,
    }: {
      delay: number;
      rtc: number;
      utcOffset: number;
      wideSide: number;
      meet?: { map: number; x: number; y: number; z: number } | undefined;
    },
  ) {
    const players = this.joined();
    if (!by.host || this.started) return send(by.ws, { t: "error", message: "only the Host can start" });
    if (players.length < 2) return send(by.ws, { t: "error", message: "nobody to play with yet" });
    players.sort((a, b) => Number(b.host) - Number(a.host));
    this.started = true;
    const now = Date.now();
    players.forEach((m, k) => {
      m.k = k;
      m.lastInput = now + BOOT_GRACE_MS;
    });
    for (const m of this.members.filter((m) => m.k === null))
      m.ws.close(CLOSE_ENDED, "The Visit started without you.");
    // Visits aren't shadowed (docs/adr/0006-server-shadow.md): their pages store their own saves.
    for (const m of players)
      if (m.hero) {
        const { id, lease } = m.hero;
        this.inOrder(m.player, () => this.account(m.player).permitVisit(id, lease));
      }
    const saves = players.map((m) => ({ name: m.name ?? "?", save: m.save ?? "" }));
    const week = dqvcWeek(now);
    for (const m of players) {
      send(m.ws, {
        t: "start",
        you: m.k ?? 0,
        delay,
        rtc,
        utcOffset,
        wideSide,
        dqvcWeek: week,
        players: saves,
        ...(meet && { meet }),
      });
      m.save = null; // the room only passes saves on
    }
    this.watch = setInterval(() => this.stalled(), 5000);
  }

  /** A PC that sends no buttons any more has stopped (its tab froze, or it waits for one that did). */
  private stalled() {
    const players = this.joined();
    if (!players.some((m) => Date.now() - m.lastInput > STALL_MS)) return;
    // Everyone waits for the one furthest behind.
    const behind = players.reduce((a, b) => (b.next < a.next ? b : a));
    if (!this.ready) return this.end(`${behind.name ?? "A player"}'s game stopped. The Visit can't go on.`);
    this.members = this.members.filter((m) => m !== behind);
    behind.ws.close(CLOSE_ENDED, "Your game stopped; the others take you home.");
    this.goneFrom(behind);
  }

  /**
   * A PC has gone after the start (closed, or stalled): the others play its
   * console home from its last frame (runner.ts), and each sends the save it
   * made there; the first is stored. Its Hero is held meanwhile (account.ts).
   * Nobody left: the end.
   */
  private goneFrom(me: Member) {
    if (me.k === null) return;
    if (this.joined().length === 0) return this.end(`${me.name ?? "A player"} left the Visit.`);
    if (me.hero) {
      this.gone.set(me.k, { player: me.player, hero: me.hero });
      const { id, lease } = me.hero;
      this.inOrder(me.player, () => this.account(me.player).hold(id, lease));
    }
    this.broadcast({ t: "gone", k: me.k, f: me.next - 1 }, me);
  }

  private account(player: string) {
    return this.env.ACCOUNT.get(this.env.ACCOUNT.idFromName(player));
  }

  /** Account calls for a player, one after another (a hold must not land after its save or release). */
  private readonly queued = new Map<string, Promise<unknown>>();
  private inOrder(player: string, call: () => Promise<unknown>) {
    const next = (this.queued.get(player) ?? Promise.resolve()).then(call, call);
    this.queued.set(player, next);
  }

  /** The save a gone player's console made at home, from one of the others. */
  private storeSave(k: number, save: string) {
    const gone = this.gone.get(k);
    if (!gone) return;
    this.gone.delete(k);
    const bytes = Uint8Array.from(atob(save), (c) => c.charCodeAt(0));
    this.inOrder(gone.player, () =>
      this.account(gone.player).visitWrite(gone.hero.id, gone.hero.lease, bytes),
    );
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
    if (this.started && me.k !== null) {
      if (this.ready) return this.goneFrom(me);
      return this.end(`${me.name ?? "A player"} left the Visit.`);
    }
    if (me.host) return this.end(`${me.name ?? "The Host"} left, so the Visit is off.`);
    this.sendLobby();
  }

  /** Ends the Visit for everyone; the room is then closed to its players (open for a dev Visit). */
  private end(reason: string) {
    const everyone = this.members;
    this.members = [];
    this.started = false;
    this.fingerprints.clear();
    if (this.watch) clearInterval(this.watch);
    this.watch = null;
    if (this.invited) void this.ctx.storage.delete("invited");
    this.invited = null;
    this.ready = false;
    for (const { player, hero } of this.gone.values())
      this.inOrder(player, () => this.account(player).release(hero.id, hero.lease));
    this.gone.clear();
    for (const m of everyone) {
      send(m.ws, { t: "end", reason });
      m.ws.close(CLOSE_ENDED, "Visit ended");
    }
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
    const invited = this.invited?.invited.length ?? null;
    for (const m of this.members) send(m.ws, { t: "lobby", you: m.id, players, invited });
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
