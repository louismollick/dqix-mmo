import { DurableObject } from "cloudflare:workers";
import {
  type GhostState,
  type GuestCard,
  type HeroLook,
  LIMITS,
  type PlayerId,
  parseClientMessage,
  type RoomPlayer,
  type ServerMessage,
} from "@dqix-mmo/protocol";
import { mapRecords } from "@dqix-mmo/protocol/collection";
import { cardHoldsMap, checkCardMap } from "@dqix-mmo/protocol/registry";
import type { Env } from "./env";
import { RateLimit } from "./rate";

/** What each socket carries across hibernation. */
interface Attachment {
  /** The player (from their account, so one socket per player per room). */
  id: PlayerId;
  look: HeroLook | null;
  state: GhostState | null;
  /** The guest card as relayed (its map checked), and as the player last sent it. */
  card: GuestCard | null;
  sent?: GuestCard;
}

/** Close codes the client acts on. */
export const CLOSE_FULL = 4002;
export const CLOSE_REPLACED = 4003;
export const CLOSE_FLOOD = 4004;

/**
 * One Map Channel: relays where everyone's Hero is, what it looks like, and
 * Map chat. Stateless apart from the sockets themselves (WebSocket
 * hibernation), so an empty or quiet room costs nothing.
 */
export class MapRoom extends DurableObject<Env> {
  private readonly limits = new Map<WebSocket, RateLimit>();

  constructor(ctx: DurableObjectState, env: Env) {
    super(ctx, env);
    // Keepalive pings are answered without waking the object.
    ctx.setWebSocketAutoResponse(new WebSocketRequestResponsePair("ping", "pong"));
  }

  override async fetch(req: Request): Promise<Response> {
    const id = req.headers.get("X-Player");
    const channel = Number(req.headers.get("X-Channel"));
    if (!id || req.headers.get("Upgrade") !== "websocket")
      return new Response("bad request", { status: 400 });

    const { 0: client, 1: server } = new WebSocketPair();
    const others = this.ctx.getWebSockets();
    // One Hero per account per room: a second tab replaces the first.
    for (const ws of others) {
      if (att(ws)?.id !== id) continue;
      ws.serializeAttachment(null); // its close event then announces nothing
      ws.close(CLOSE_REPLACED, "connected elsewhere");
      this.limits.delete(ws);
    }
    const present = others.flatMap((ws) => {
      const a = att(ws);
      return a && a.id !== id ? [a] : [];
    });
    this.ctx.acceptWebSocket(server);
    if (present.length >= LIMITS.channelSize) {
      server.close(CLOSE_FULL, "channel full");
      return new Response(null, { status: 101, webSocket: client });
    }

    const me: Attachment = {
      id,
      look: null,
      state: null,
      card: null,
    };
    server.serializeAttachment(me);
    send(server, { t: "welcome", you: me.id, channel, players: present.map(player) });
    this.broadcast({ t: "join", player: player(me) }, server);
    return new Response(null, { status: 101, webSocket: client });
  }

  override async webSocketMessage(ws: WebSocket, raw: string | ArrayBuffer): Promise<void> {
    let limit = this.limits.get(ws);
    if (!limit) {
      limit = new RateLimit(LIMITS.messagesPerSecond, LIMITS.messagesPerSecond * 3, Date.now());
      this.limits.set(ws, limit);
    }
    if (!limit.take(Date.now())) return ws.close(CLOSE_FLOOD, "too many messages");

    const msg = parseClientMessage(raw);
    if (!msg) return send(ws, { t: "error", message: "bad message" });
    const me = att(ws);
    if (!me) return;
    switch (msg.t) {
      case "state":
        me.state = msg.s;
        ws.serializeAttachment(me);
        return this.broadcast({ t: "state", id: me.id, s: msg.s }, ws);
      case "look":
        me.look = msg.l;
        ws.serializeAttachment(me);
        return this.broadcast({ t: "look", id: me.id, l: msg.l }, ws);
      case "card": {
        if (me.sent === msg.card) return;
        me.sent = msg.card;
        ws.serializeAttachment(me);
        const card = await this.checked(me, msg.card);
        // Other messages may have come in meanwhile: only the newest card goes out, while the player is here.
        const now = att(ws);
        if (!now || now.sent !== msg.card || ws.readyState !== WebSocket.OPEN) return;
        now.card = card;
        ws.serializeAttachment(now);
        return this.broadcast({ t: "card", id: now.id, card }, ws);
      }
      case "chat":
        // Everyone, the sender included, so all clients show the same order.
        return this.broadcast({
          t: "chat",
          id: me.id,
          name: me.look?.name ?? "?",
          text: msg.text,
          at: Date.now(),
        });
    }
  }

  /**
   * The card with its treasure map dropped unless the sender's stored save
   * holds it as one of their cleared maps (protocol registry.ts
   * checkCardMap), so a map made up in a page doesn't spread. The save is
   * the Hero's in their look (one of their own account's).
   */
  private async checked(me: Attachment, card: GuestCard): Promise<GuestCard> {
    const bytes = Uint8Array.from(atob(card), (c) => c.charCodeAt(0));
    if (!cardHoldsMap(bytes)) return card;
    const hero = me.look?.hero;
    const save = hero ? await this.env.ACCOUNT.get(this.env.ACCOUNT.idFromName(me.id)).read(hero) : null;
    const out = checkCardMap(bytes, save ? mapRecords(new Uint8Array(save)) : []);
    return out === bytes ? card : btoa(String.fromCharCode(...out));
  }

  override async webSocketClose(ws: WebSocket): Promise<void> {
    this.left(ws);
  }

  override async webSocketError(ws: WebSocket): Promise<void> {
    this.left(ws);
  }

  private left(ws: WebSocket) {
    this.limits.delete(ws);
    const a = att(ws);
    if (a) this.broadcast({ t: "leave", id: a.id }, ws);
  }

  private broadcast(msg: ServerMessage, except?: WebSocket) {
    const data = JSON.stringify(msg);
    for (const ws of this.ctx.getWebSockets()) {
      if (ws !== except && ws.readyState === WebSocket.OPEN) ws.send(data);
    }
  }
}

/** null for a socket that was replaced by the same player's new one. */
const att = (ws: WebSocket) => ws.deserializeAttachment() as Attachment | null;
const player = (a: Attachment): RoomPlayer => ({ id: a.id, look: a.look, state: a.state, card: a.card });
function send(ws: WebSocket, msg: ServerMessage) {
  ws.send(JSON.stringify(msg));
}
