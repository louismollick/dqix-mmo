import { DurableObject } from "cloudflare:workers";
import type { PlayerId } from "@dqix-mmo/protocol";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { hasAdventureLog } from "@dqix-mmo/protocol/save";
import {
  SHADOW_SECRET_HEADER,
  SHADOW_VISIT_PATH,
  type ShadowVisitIn,
  ShadowVisitOut,
  type ShadowVisitStart,
  shadowUrl,
  signTicket,
  TICKET_MS,
} from "@dqix-mmo/protocol/shadow";
import {
  type GameLanguage,
  parseVisitClientMessage,
  VISIT_LIMITS,
  type VisitPlayer,
  type VisitServerMessage,
} from "@dqix-mmo/protocol/visit";
import type { Env, VisitsEnv } from "./env";
import { RateLimit } from "./rate";

/**
 * What the main Worker in front of a Visit room tells it with each request
 * (visitRequest). A room keeps its code for up to a day across a deploy of the
 * main Worker (wrangler.visits.jsonc): keep these, open() and admit()
 * compatible with a room that old.
 */
const FRONT = {
  player: "X-Player",
  /** The shadow host's address for this Visit: its slot's (protocol shadowUrl). */
  shadowUrl: "X-Shadow-Url",
  shadowSlot: "X-Shadow-Slot",
  shadowSecret: SHADOW_SECRET_HEADER,
  /** "1" without accounts (local dev): a room nobody opened takes anyone. */
  open: "X-Visit-Open",
} as const;

/**
 * A request to a Visit room from the main Worker, as `player`: with the
 * shadow host this version of the site uses, and whether sign-in is on.
 * The Visit rooms run in a Worker of their own (wrangler.visits.jsonc), which
 * has no secrets or settings of its own: everything comes from here, never
 * from the page (each header is set, whatever the page sent).
 */
export function visitRequest(req: Request, player: string, env: Env): Request {
  const fwd = new Request(req);
  fwd.headers.set(FRONT.player, player);
  fwd.headers.set(FRONT.shadowUrl, shadowUrl(env.SHADOW_URL, env.SHADOW_SLOT));
  fwd.headers.set(FRONT.shadowSlot, env.SHADOW_SLOT ?? "");
  fwd.headers.set(FRONT.shadowSecret, env.SHADOW_SECRET);
  fwd.headers.set(FRONT.open, env.CLERK_SECRET_KEY ? "" : "1");
  return fwd;
}

/** A player in the room. `k` is their console once the Visit started. */
interface Member {
  id: string;
  player: PlayerId;
  ws: WebSocket;
  name: string | null;
  host: boolean;
  /** The Hero this player plays and the lease their page opened it with (where a gone PC's save goes). */
  hero: { id: string; lease: string } | null;
  /** The engine their page runs (the server's copy runs only its own). */
  engine: string;
  /** Their console's language (protocol GameLanguage), on every PC and the server's copy. */
  language: GameLanguage;
  rtt: number | null;
  k: number | null;
  /** The next frame of buttons expected from them (they come in order). */
  next: number;
  /** When their last buttons came (Date.now()). */
  lastInput: number;
  /** Past its loading screen: every bot done (the "ready" message). */
  ready: boolean;
  /** Its console is home in the server's copy, its page waits for the save (no more buttons). */
  home: boolean;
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
 * Each console starts from its player's Hero's save as the server has it
 * (Account.visitStart). The room also runs the server's own copy of the
 * Visit (docs/adr/0006-server-shadow.md): a WebSocket to the shadow host, which gets
 * the start and every console's buttons as the room relays them, sends back
 * every console's fingerprints (each PC's are compared with those instead of
 * each other's) and stores each player's save once they are home.
 *
 * Unlike the Map rooms it keeps state in memory (the saves, who is which
 * console, fingerprints waiting to be compared), so it doesn't hibernate:
 * the object stays up while anyone is connected, and during play inputs
 * arrive every frame anyway. Only who was let in is stored, as they may take
 * a while to come.
 */
export class VisitRoom extends DurableObject<VisitsEnv> {
  /**
   * The shadow host this Visit runs its server copy on: the slot of the main
   * Worker version that handled the room's first connection (visitRequest),
   * kept so a deploy meanwhile doesn't move the Visit. That's the slot of the
   * site version then, not necessarily of every page's engine: a lobby left
   * open across a deploy may not start (the shadow refuses another engine, or
   * the old slot has gone); its players open a new Visit.
   */
  private shadowHost: { url: string; slot: string; secret: string } | null = null;
  private members: Member[] = [];
  private started = false;
  /** Counts Visits ended: a start that awaited the server finds out whether its Visit is still on. */
  private epoch = 0;
  private invited: Invited | null = null;
  /** fingerprints[frame]: each PC's that came, and the server's copy's */
  private readonly fingerprints = new Map<number, { pcs: Map<Member, string[]>; shadow: string[] | null }>();
  /** The server's copy of this Visit, while it plays. */
  private shadow: WebSocket | null = null;
  /** A gone console's next frame the server's copy needs (the PCs still here fill it, "fill"). */
  private readonly filled = new Map<number, number>();
  /** Consoles whose save the server's copy stored or couldn't ("saved"): nothing to hold for. */
  private readonly answered = new Set<number>();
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
    const player = req.headers.get(FRONT.player);
    if (!player || req.headers.get("Upgrade") !== "websocket")
      return new Response("bad request", { status: 400 });
    this.shadowHost ??= {
      url: req.headers.get(FRONT.shadowUrl) ?? "",
      slot: req.headers.get(FRONT.shadowSlot) ?? "",
      secret: req.headers.get(FRONT.shadowSecret) ?? "",
    };
    const invited = await this.loadInvited();
    const { 0: client, 1: server } = new WebSocketPair();
    server.accept();
    const refuse = (reason: string) => {
      server.close(CLOSE_ENDED, reason);
      return new Response(null, { status: 101, webSocket: client });
    };
    // Joining a Visit in progress means restarting it with one more console: ask its Host again.
    if (this.started) return refuse("This Visit has already started: ask its Host again to be let in.");
    if (invited ? !invited.invited.includes(player) : req.headers.get(FRONT.open) !== "1")
      return refuse("This Visit is only for the players its Host let in.");
    if (this.members.some((m) => m.player === player)) return refuse("You're already in this Visit.");
    const me: Member = {
      id: crypto.randomUUID().slice(0, 8),
      player,
      ws: server,
      name: null,
      host: false,
      hero: null,
      engine: "",
      language: 1,
      rtt: null,
      k: null,
      next: 0,
      lastInput: 0,
      ready: false,
      home: false,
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
        Object.assign(me, {
          name: msg.name,
          host,
          hero: msg.hero ?? null,
          engine: msg.engine ?? "",
          language: msg.language,
        });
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
      case "start": {
        const epoch = this.epoch;
        return void this.start(me, msg).catch((e: unknown) => {
          console.error("visit: start", e);
          if (this.started && this.epoch === epoch)
            this.end("The Visit couldn't start: try again in a while.");
        });
      }
      case "in":
        if (me.k === null) return;
        if (msg.f !== me.next) return this.end(`${me.name}'s game sent its buttons out of order.`);
        me.next += msg.v.length;
        me.lastInput = Date.now();
        this.toShadow({ t: "in", k: me.k, f: msg.f, v: msg.v });
        return this.broadcast({ t: "in", k: me.k, f: msg.f, v: msg.v }, me);
      case "fill":
        return this.fill(msg.k, msg.f, msg.v);
      case "fp":
        return this.compare(msg.f, me, msg.h);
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
        // (backing out while the Visit starts: as leaving before every PC is ready)
        if (this.started && me.k !== null && !this.ready)
          return this.end(`${me.name ?? "A player"} left the Visit.`);
        if (!this.started && me.host) return this.end(`${me.name ?? "The Host"} left, so the Visit is off.`);
        if (!this.started && this.invited) {
          this.invited.invited = this.invited.invited.filter((p) => p !== me.player);
          void this.ctx.storage.put("invited", this.invited);
          this.sendLobby();
        }
        me.ws.close(CLOSE_ENDED, "Visit over");
        if (this.started && this.joined().length === 0) this.end("Visit over");
        else if (this.started && me.k !== null) this.leftFrom(me);
        return;
    }
  }

  /**
   * The Host starts the Visit with everyone in the lobby: the Host is console
   * 0, guests follow in join order. Each console starts from its Hero's save
   * as the server has it, and the server's copy starts too.
   */
  private async start(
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
    // A page from before game languages runs every console in English: with another language in the room,
    // every page must run the same engine (the shadow checks too; this fails earlier, in the lobby)
    if (players.some((m) => m.language !== 1) && new Set(players.map((m) => m.engine)).size > 1)
      return send(by.ws, {
        t: "error",
        message: "Everyone needs the same version of the game to visit in another language: reload the page.",
      });
    players.sort((a, b) => Number(b.host) - Number(a.host));
    this.started = true;
    const epoch = this.epoch;
    players.forEach((m, k) => {
      m.k = k;
    });
    for (const m of this.members.filter((m) => m.k === null))
      m.ws.close(CLOSE_ENDED, "The Visit started without you.");
    // Every console from its Hero's save as the server has it (the server's copy stores what it saves).
    const heroes = await Promise.all(
      players.map((m) => (m.hero ? this.account(m.player).visitStart(m.hero.id, m.hero.lease) : null)),
    );
    if (this.epoch !== epoch) return; // (ended meanwhile: someone left)
    const saves: string[] = [];
    for (const [k, m] of players.entries()) {
      const h = heroes[k];
      const who = m.name ?? "A player";
      if (h === "taken" || h === "missing") return this.end(`${who}'s Hero was opened elsewhere.`);
      if (h && !(h.save && hasAdventureLog(new Uint8Array(h.save))))
        return this.end(`${who}'s Hero hasn't saved at a church yet.`);
      if (!h?.save) return this.end(`${who} has no Hero: the server's copy of a Visit needs one.`);
      saves.push(toBase64(h.save));
    }
    const week = dqvcWeek();
    const shadow = await this.runShadow(players, saves, {
      delay,
      rtc,
      utcOffset,
      wideSide,
      dqvcWeek: week,
      meet,
    });
    if (this.epoch !== epoch) return void shadow?.close();
    if (!shadow) return this.end("The server's copy of the Visit couldn't start: try again in a while.");
    this.shadow = shadow;
    const now = Date.now();
    for (const m of players) m.lastInput = now + BOOT_GRACE_MS;
    for (const m of players) {
      send(m.ws, {
        t: "start",
        you: m.k ?? 0,
        delay,
        rtc,
        utcOffset,
        wideSide,
        dqvcWeek: week,
        players: players.map((p, k) => ({ name: p.name ?? "?", save: saves[k] ?? "", language: p.language })),
        ...(meet && { meet }),
      });
    }
    this.watch = setInterval(() => this.stalled(), 5000);
  }

  /**
   * The server's copy of this Visit (docs/adr/0006-server-shadow.md): a
   * WebSocket to the shadow host with the start, each console's save and its
   * player's ticket. Null when the shadow host can't be reached.
   */
  private async runShadow(
    players: Member[],
    saves: string[],
    o: Omit<ShadowVisitStart, "t" | "players">,
  ): Promise<WebSocket | null> {
    if (!this.shadowHost?.url || !this.shadowHost.secret) return null;
    const { secret, slot } = this.shadowHost;
    const exp = Date.now() + TICKET_MS;
    const tickets = await Promise.all(
      players.map((m) =>
        signTicket(secret, {
          player: m.player,
          hero: m.hero?.id ?? "",
          lease: m.hero?.lease ?? "",
          exp,
          visit: true,
          ...(slot && { slot }),
        }),
      ),
    );
    const url = `${this.shadowHost.url.replace(/^ws/, "http").replace(/\/$/, "")}${SHADOW_VISIT_PATH}`;
    const r = await fetch(url, { headers: { Upgrade: "websocket", [SHADOW_SECRET_HEADER]: secret } }).catch(
      (e: unknown) => {
        console.warn(`shadow: can't reach ${url}: ${String(e)}`);
        return null;
      },
    );
    const ws = r?.webSocket;
    if (!ws) return null;
    ws.accept();
    const start: ShadowVisitStart = {
      t: "start",
      ...o,
      players: players.map((m, k) => ({
        ticket: tickets[k] ?? "",
        save: saves[k] ?? "",
        engine: m.engine,
        language: m.language,
      })),
    };
    ws.send(JSON.stringify(start));
    ws.addEventListener("message", (e) => {
      if (this.shadow !== ws) return;
      let parsed: ReturnType<typeof ShadowVisitOut.safeParse>;
      try {
        parsed = ShadowVisitOut.safeParse(JSON.parse(String(e.data)));
      } catch {
        return;
      }
      if (!parsed.success) return; // (a newer shadow host's message: this room has nothing to do with it)
      const m = parsed.data;
      switch (m.t) {
        case "fp":
          return this.compare(m.f, null, m.h);
        case "saved":
          return this.saved(m.k, m.error);
        case "home":
          return this.home(m.k);
        case "error":
          return this.end(`The server's copy of the Visit stopped: ${m.message}.`);
        default:
          return m satisfies never;
      }
    });
    ws.addEventListener("close", () => {
      if (this.shadow === ws) this.end("The server's copy of the Visit stopped.");
    });
    return ws;
  }

  private toShadow(m: ShadowVisitIn) {
    if (this.shadow?.readyState === WebSocket.OPEN) this.shadow.send(JSON.stringify(m));
  }

  /**
   * A gone console's words as a PC still here filled them (only the gone
   * markers, protocol GoneWord): the first PC's go to the server's copy. Its
   * fill may start after the frames the room relayed: those between are the
   * bot's own nothing-pressed, which every copy of the console writes itself,
   * and the server's copy reads a gap as that too (air_input_put).
   */
  private fill(k: number, f: number, v: number[]) {
    const next = this.filled.get(k);
    if (next === undefined || f + v.length <= next) return;
    const from = Math.max(f, next);
    this.toShadow({ t: "in", k, f: from, v: v.slice(from - f) });
    this.filled.set(k, f + v.length);
  }

  /** Console k is home in the server's copy: its page sends no more buttons while it waits for the save. */
  private home(k: number) {
    const m = this.members.find((m) => m.k === k);
    if (m) m.home = true;
  }

  /** The server's copy stored console k's player's save (they're home), or couldn't: their page, or their hold. */
  private saved(k: number, error: string | undefined) {
    this.answered.add(k);
    const m = this.members.find((m) => m.k === k);
    if (m) send(m.ws, { t: "saved", ...(error && { error }) });
    const gone = this.gone.get(k);
    if (!gone) return;
    this.gone.delete(k); // stored (which lets the Hero go), or not: let it go
    if (error)
      this.inOrder(gone.player, () => this.account(gone.player).release(gone.hero.id, gone.hero.lease));
  }

  /** A PC that sends no buttons any more has stopped (its tab froze, or it waits for one that did). */
  private stalled() {
    const players = this.joined().filter((m) => !m.home); // (home ones wait for the server's copy, sending nothing)
    if (!players.length) return;
    if (!players.some((m) => Date.now() - m.lastInput > STALL_MS)) return;
    // Everyone waits for the one furthest behind.
    const behind = players.reduce((a, b) => (b.next < a.next ? b : a));
    if (!this.ready) return this.end(`${behind.name ?? "A player"}'s game stopped. The Visit can't go on.`);
    this.members = this.members.filter((m) => m !== behind);
    behind.ws.close(CLOSE_ENDED, "Your game stopped; the others take you home.");
    this.goneFrom(behind);
  }

  /**
   * A PC whose own console stopped matching the server's copy at `frame`: its
   * Hero's lease is void (nothing from this Visit is kept for it, as a solo
   * game caught), and it is gone from the Visit; the others play its console
   * home (once every PC is ready; before that the Visit ends).
   */
  private caught(m: Member, frame: number) {
    if (!this.members.includes(m)) return; // (caught already: its earlier fingerprints still wait)
    if (m.hero) {
      const { id, lease } = m.hero;
      this.inOrder(m.player, () => this.account(m.player).caught(id, lease, frame));
    }
    m.hero = null; // nothing to hold or store
    const who = m.name ?? "A player";
    if (!this.ready) return this.end(`${who}'s game stopped matching the server's copy of the Visit.`);
    this.members = this.members.filter((x) => x !== m);
    m.ws.close(
      CLOSE_ENDED,
      "Your game stopped matching the server's copy of the Visit, so nothing from it is kept for you",
    );
    this.goneFrom(m);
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
    if (!this.filled.has(me.k)) this.filled.set(me.k, me.next);
    // (its save already stored, or refused: nothing to wait for)
    if (me.hero && !this.answered.has(me.k)) {
      this.gone.set(me.k, { player: me.player, hero: me.hero });
      const { id, lease } = me.hero;
      this.inOrder(me.player, () => this.account(me.player).hold(id, lease));
    }
    this.broadcast({ t: "gone", k: me.k, f: me.next - 1 }, me);
  }

  /**
   * A player home and saved has closed while the others play on (they left
   * the Visit, or it is ending): like a PC gone, the others fill its console's
   * buttons from its last frame, but nothing is held or stored for it, and
   * nobody ends the Visit for it.
   */
  private leftFrom(me: Member) {
    if (me.k === null) return;
    if (!this.filled.has(me.k)) this.filled.set(me.k, me.next);
    this.broadcast({ t: "gone", k: me.k, f: me.next - 1, left: true }, me);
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

  /**
   * Every PC reports every console's fingerprint at the same frames (`from`;
   * null: the server's copy). Each PC must agree with the server's copy, and
   * a PC whose own console differs is caught.
   */
  private compare(frame: number, from: Member | null, h: string[]) {
    let seen = this.fingerprints.get(frame);
    if (!seen) {
      seen = { pcs: new Map(), shadow: null };
      this.fingerprints.set(frame, seen);
      if (this.fingerprints.size > MAX_PENDING_FINGERPRINTS) {
        const oldest = this.fingerprints.keys().next().value;
        if (oldest !== undefined) this.fingerprints.delete(oldest);
      }
    }
    if (from) seen.pcs.set(from, h);
    else seen.shadow = h;
    // the reference: the server's copy's; what to check against it now: what just came
    const ref = seen.shadow;
    if (!ref) return;
    const check: [Member, string[]][] = from ? [[from, h]] : [...seen.pcs];
    for (const [m, pc] of check) {
      if (!this.members.includes(m)) continue; // (gone since)
      const differs = pc.findIndex((x, i) => x !== ref[i]);
      if (differs < 0 && pc.length === ref.length) continue;
      // Caught: its own console differs, while it agrees about every gone one (whose words the first PC
      // still here sent: a page that sent others can't get an honest PC caught, only end the Visit).
      const gone = [...this.filled.keys()];
      const own = m.k !== null && pc[m.k] !== ref[m.k];
      if (own && gone.every((g) => pc[g] === ref[g])) return this.caught(m, frame);
      const k = Math.max(0, differs);
      const who = this.members.find((x) => x.k === k)?.name ?? `console ${k + 1}`;
      return this.end(
        `Out of sync: the PCs disagree about ${who}'s game at frame ${frame}. The Visit can't go on; start a new one.`,
      );
    }
    if (seen.pcs.size >= this.joined().length && seen.shadow) this.fingerprints.delete(frame);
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
    this.epoch++;
    this.fingerprints.clear();
    this.filled.clear();
    this.answered.clear();
    if (this.watch) clearInterval(this.watch);
    this.watch = null;
    if (this.invited) void this.ctx.storage.delete("invited");
    this.invited = null;
    this.ready = false;
    // Gone players' Heroes, held for their saves: let go once the server's copy has stored what got home.
    const gone = [...this.gone.values()];
    this.gone.clear();
    const release = () => {
      for (const { player, hero } of gone)
        this.inOrder(player, () => this.account(player).release(hero.id, hero.lease));
    };
    const shadow = this.shadow;
    this.shadow = null;
    if (shadow?.readyState === WebSocket.OPEN) {
      shadow.send(JSON.stringify({ t: "end" } satisfies ShadowVisitIn));
      shadow.addEventListener("close", release);
    } else release();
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

function toBase64(b: ArrayBuffer): string {
  const bytes = new Uint8Array(b);
  let s = "";
  for (let i = 0; i < bytes.length; i += 0x8000) s += String.fromCharCode(...bytes.subarray(i, i + 0x8000));
  return btoa(s);
}

function send(ws: WebSocket, msg: VisitServerMessage) {
  if (ws.readyState === WebSocket.OPEN) ws.send(JSON.stringify(msg));
}
