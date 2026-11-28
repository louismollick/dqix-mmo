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
import type { Env } from "./env";
import { RateLimit } from "./rate";

/** What each socket carries across hibernation. */
interface Attachment {
  id: PlayerId;
  userId: string;
  look: HeroLook | null;
  state: GhostState | null;
  card: GuestCard | null;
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
    const userId = req.headers.get("X-User-Id");
    const channel = Number(req.headers.get("X-Channel"));
    if (!userId || req.headers.get("Upgrade") !== "websocket")
      return new Response("bad request", { status: 400 });

    const { 0: client, 1: server } = new WebSocketPair();
    const others = this.ctx.getWebSockets();
    // One Hero per account per room: a second tab replaces the first.
    for (const ws of others) {
      if (att(ws).userId !== userId) continue;
      ws.close(CLOSE_REPLACED, "connected elsewhere");
      this.left(ws);
    }
    const present = others.filter((ws) => att(ws).userId !== userId);
    this.ctx.acceptWebSocket(server);
    if (present.length >= LIMITS.channelSize) {
      server.close(CLOSE_FULL, "channel full");
      return new Response(null, { status: 101, webSocket: client });
    }

    const me: Attachment = {
      id: crypto.randomUUID().slice(0, 8),
      userId,
      look: null,
      state: null,
      card: null,
    };
    server.serializeAttachment(me);
    send(server, { t: "welcome", you: me.id, channel, players: present.map((ws) => player(att(ws))) });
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
    switch (msg.t) {
      case "state":
        me.state = msg.s;
        ws.serializeAttachment(me);
        return this.broadcast({ t: "state", id: me.id, s: msg.s }, ws);
      case "look":
        me.look = msg.l;
        ws.serializeAttachment(me);
        return this.broadcast({ t: "look", id: me.id, l: msg.l }, ws);
      case "card":
        if (me.card === msg.card) return;
        me.card = msg.card;
        ws.serializeAttachment(me);
        return this.broadcast({ t: "card", id: me.id, card: msg.card }, ws);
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

  override async webSocketClose(ws: WebSocket): Promise<void> {
    this.left(ws);
  }

  override async webSocketError(ws: WebSocket): Promise<void> {
    this.left(ws);
  }

  private left(ws: WebSocket) {
    this.limits.delete(ws);
    const a = ws.deserializeAttachment() as Attachment | null;
    if (a) this.broadcast({ t: "leave", id: a.id }, ws);
  }

  private broadcast(msg: ServerMessage, except?: WebSocket) {
    const data = JSON.stringify(msg);
    for (const ws of this.ctx.getWebSockets()) {
      if (ws !== except && ws.readyState === WebSocket.OPEN) ws.send(data);
    }
  }
}

const att = (ws: WebSocket) => ws.deserializeAttachment() as Attachment;
const player = (a: Attachment): RoomPlayer => ({ id: a.id, look: a.look, state: a.state, card: a.card });
function send(ws: WebSocket, msg: ServerMessage) {
  ws.send(JSON.stringify(msg));
}
