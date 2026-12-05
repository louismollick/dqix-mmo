import { DurableObject } from "cloudflare:workers";
import type { PlayerId } from "@dqix-mmo/protocol";
import {
  type AskKind,
  type HeroCard,
  ONLINE_LISTED,
  type OnlineNow,
  parseSocialClientMessage,
  SOCIAL_LIMITS,
  type SocialServerMessage,
} from "@dqix-mmo/protocol/social";
import type { Env } from "./env";
import { CLOSE_FLOOD, CLOSE_REPLACED } from "./map-room";
import { RateLimit } from "./rate";

/** A player who is online. */
interface Player {
  id: PlayerId;
  ws: WebSocket;
  hero: HeroCard | null;
  /** Asks waiting for this player's answer: asker -> what for, and when it lapses. */
  asks: Map<PlayerId, { kind: AskKind; until: number }>;
  limit: RateLimit;
}

/**
 * Everyone online, in one room for the whole game: asks to visit, invites
 * and whispers, which reach a player on any Map (Map chat stays in the Map
 * rooms, Visit chat in the Visit's). Protocol: packages/protocol/src/social.ts.
 *
 * An ask answered yes opens a Visit room in the Host's world for the two of
 * them, or adds the Guest to the one the Host has open; when that Visit is
 * already playing, the next one opens with everyone on it plus the Guest
 * (the Host's page restarts the Visit, visit/VisitView.tsx).
 *
 * Like the Visit room it keeps state in memory and doesn't hibernate: only
 * which Visit each Host has open is stored (hosting). One object handles a lot of whispers; if it ever isn't
 * enough, it can be split by player.
 */
export class SocialRoom extends DurableObject<Env> {
  private readonly players = new Map<PlayerId, Player>();
  /**
   * The last Visit each player opened as its Host (it outlives their page
   * switch to it). Stored too: a deploy restarts this room (its players
   * reconnect) while the Visit rooms run on (their own Worker), and a Host's
   * next guest must still go to the Visit they're on.
   */
  private readonly hosting = new Map<PlayerId, string>();
  private async hostingOf(id: PlayerId): Promise<string | undefined> {
    const code = this.hosting.get(id) ?? (await this.ctx.storage.get<string>(`hosting:${id}`));
    if (code) this.hosting.set(id, code);
    return code;
  }
  /** Answers are let in one at a time: two at once could each open a Visit for the same Host. */
  private admitting: Promise<void> = Promise.resolve();

  override async fetch(req: Request): Promise<Response> {
    const id = req.headers.get("X-Player");
    if (!id || req.headers.get("Upgrade") !== "websocket")
      return new Response("bad request", { status: 400 });
    const { 0: client, 1: ws } = new WebSocketPair();
    ws.accept();

    const old = this.players.get(id);
    // A second tab replaces the first.
    if (old) old.ws.close(CLOSE_REPLACED, "connected elsewhere");
    const me: Player = {
      id,
      ws,
      hero: old?.hero ?? null,
      asks: new Map(), // (the new page never showed the old one's)
      limit: new RateLimit(SOCIAL_LIMITS.messagesPerSecond, SOCIAL_LIMITS.messagesPerSecond * 3, Date.now()),
    };
    this.players.set(id, me);
    ws.addEventListener("message", (e) => this.receive(me, e.data));
    ws.addEventListener("close", () => this.left(me));
    ws.addEventListener("error", () => this.left(me));

    send(me, { t: "welcome", you: id });
    return new Response(null, { status: 101, webSocket: client });
  }

  /** Who's playing, for the landing page (index.ts serves it without sign-in). */
  online(): OnlineNow {
    const heroes = [...this.players.values()]
      .flatMap((p) => (p.hero ? [p.hero] : []))
      .sort((a, b) => b.level - a.level)
      .slice(0, ONLINE_LISTED)
      .map(({ name, vocation, level, title }) => ({ name, vocation, level, title }));
    return { count: this.players.size, heroes };
  }

  /** A line to everyone online, as a notice (the treasure-map registry's announcements, registry.ts). */
  announce(text: string): void {
    for (const p of this.players.values()) notice(p, text);
  }

  private receive(me: Player, raw: string | ArrayBuffer) {
    if (this.players.get(me.id) !== me) return;
    if (!me.limit.take(Date.now())) return me.ws.close(CLOSE_FLOOD, "too many messages");
    if (raw === "ping") return me.ws.send("pong");
    const msg = parseSocialClientMessage(raw);
    if (!msg) return send(me, { t: "error", message: "bad message" });
    switch (msg.t) {
      case "hero":
        me.hero = msg.hero;
        return;
      case "ask": {
        const to = this.find(me, msg.to);
        return to && this.ask(me, to, msg.kind);
      }
      case "answer":
        return this.answer(me, msg.from, msg.yes);
      case "whisper": {
        const to = this.find(me, msg.to);
        if (!to) return;
        const line = whisper(me, to, msg.text);
        send(to, line);
        if (to !== me) send(me, line);
        return;
      }
    }
  }

  private ask(me: Player, them: Player, kind: AskKind) {
    if (them === me) return;
    if (them.asks.size >= SOCIAL_LIMITS.pendingAsks && !them.asks.has(me.id)) {
      const oldest = them.asks.keys().next().value;
      if (oldest !== undefined) them.asks.delete(oldest);
    }
    them.asks.delete(me.id); // asking again renews it, as the newest
    them.asks.set(me.id, { kind, until: Date.now() + SOCIAL_LIMITS.askMs });
    send(them, { t: "ask", from: me.id, hero: me.hero, kind });
    notice(
      me,
      kind === "visit" ? `Asked to visit ${name(them)}'s world.` : `Invited ${name(them)} to your world.`,
    );
  }

  private answer(me: Player, from: PlayerId, yes: boolean) {
    const ask = me.asks.get(from);
    me.asks.delete(from);
    const them = this.players.get(from);
    if (!yes) return them && notice(them, `${name(me)} said no.`);
    if (!ask || ask.until < Date.now()) return notice(me, "That ask has lapsed.");
    if (!them) return notice(me, "They're not online any more.");
    const [host, guest] = ask.kind === "visit" ? [me, them] : [them, me];
    const next = this.admitting.then(() => this.admit(host, guest));
    this.admitting = next.catch((e: unknown) => console.error("social room: admit", e));
  }

  /**
   * Lets `guest` into `host`'s Visit: the one the Host has open if it hasn't
   * started (only the Guest is sent there), else a new one, for the two of
   * them or, after a Visit that is playing, for everyone on it as well.
   */
  private async admit(host: Player, guest: Player) {
    const open = await this.hostingOf(host.id);
    const now = open ? await this.visitRoom(open).admit(guest.id) : { t: "closed" as const };
    if (now.t === "full") {
      for (const p of [host, guest]) notice(p, `${name(host)}'s Visit is full.`);
      return;
    }
    if (now.t === "added" && open) return this.sendVisit([guest.id], open, host);
    const others = now.t === "started" ? now.players.filter((id) => id !== host.id && id !== guest.id) : [];
    const invited = [host.id, ...others, guest.id];
    const code = visitCode();
    await this.visitRoom(code).open(host.id, invited);
    this.hosting.set(host.id, code);
    await this.ctx.storage.put(`hosting:${host.id}`, code);
    // (the others on a playing Visit hear of it from the Host's page, as it ends that one: "leaving" next)
    this.sendVisit([host.id, guest.id], code, host);
  }

  /**
   * Each to the Visit `code` (looked up now: a page may have reconnected
   * during the Visit room's call). What they asked or were asked before is
   * dropped: a late yes would send them somewhere else.
   */
  private sendVisit(to: PlayerId[], code: string, host: Player) {
    for (const id of to) {
      for (const p of this.players.values()) p.asks.delete(id);
      const p = this.players.get(id);
      if (!p) continue;
      p.asks.clear();
      send(p, { t: "visit", code, host: host.id, name: name(host) });
    }
  }

  private visitRoom(code: string) {
    return this.env.VISIT_ROOM.get(this.env.VISIT_ROOM.idFromName(code));
  }

  private left(me: Player) {
    if (this.players.get(me.id) === me) this.players.delete(me.id); // (not if a newer tab replaced it)
  }

  /** The player picked, by id or by Hero name; null after telling `me` why there's none. */
  private find(me: Player, to: { id: PlayerId } | { name: string }): Player | null {
    if ("name" in to) return this.byName(me, to.name);
    const p = this.players.get(to.id);
    if (!p) notice(me, "They're not online.");
    return p ?? null;
  }

  /** The one online player with this Hero name (any case); null after telling `me` why there's none to pick. */
  private byName(me: Player, wanted: string): Player | null {
    const key = wanted.toLowerCase();
    const found = [...this.players.values()].filter((p) => p.hero?.name.toLowerCase() === key);
    if (found.length > 1) {
      notice(me, `More than one ${wanted} is online: pick yours from the list.`);
      return null;
    }
    if (!found[0]) {
      notice(me, `Nobody called ${wanted} is online.`);
      return null;
    }
    return found[0];
  }
}

const name = (p: Player) => p.hero?.name ?? "Someone";

function whisper(from: Player, to: Player, text: string): SocialServerMessage {
  return {
    t: "chat",
    from: { id: from.id, name: name(from) },
    to: { id: to.id, name: name(to) },
    text,
    at: Date.now(),
  };
}

/** A fresh Visit room code (VisitCode). */
function visitCode(): string {
  const abc = "ABCDEFGHJKLMNPQRSTUVWXYZ23456789";
  return [...crypto.getRandomValues(new Uint8Array(8))].map((b) => abc[b % abc.length]).join("");
}

function notice(p: Player, text: string) {
  send(p, { t: "notice", text });
}

function send(p: Player, msg: SocialServerMessage) {
  if (p.ws.readyState === WebSocket.OPEN) p.ws.send(JSON.stringify(msg));
}
