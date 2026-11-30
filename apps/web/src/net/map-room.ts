import {
  type GhostState,
  type GuestCard,
  type HeroLook,
  type MapId,
  mapRoomPath,
  type PlayerId,
  parseServerMessage,
  type RoomPlayer,
} from "@dqix-mmo/protocol";
import { roomUrl } from "./url";

/** Close codes from apps/server/src/map-room.ts. */
const CLOSE_FULL = 4002;
const CLOSE_REPLACED = 4003;

/**
 * A line in the chat box: Map chat (from this room), Visit chat (from the
 * Visit room, on a Visit's page), a whisper or a notice (from the Social
 * room, net/social.ts). `id` is who said it; a whisper's `to` is who it went to.
 */
export interface ChatLine {
  scope: "map" | "visit" | "whisper" | "notice";
  id: PlayerId | null;
  name: string;
  to?: { id: PlayerId; name: string } | null;
  text: string;
  at: number;
}

/** What the UI and the Ghost renderer read. Replaced (not mutated) on every change. */
export interface RoomView {
  map: MapId | null;
  channel: number;
  you: PlayerId | null;
  players: ReadonlyMap<PlayerId, RoomPlayer>;
  chat: readonly ChatLine[];
  status: "idle" | "connecting" | "open" | "closed";
}

/** Presence goes out at most this often (5 Hz); Ghosts glide over it (game/ghosts.ts). */
export const STATE_INTERVAL_MS = 200;
const CHAT_KEEP = 100;

/**
 * The connection to the room of whatever Map the local Hero is on.
 *
 * Call `setMap` whenever the game's Map changes (it reconnects to that Map's
 * room), `sendState` every frame (it sends only changes, at most 5 Hz) and
 * `sendLook` whenever the Hero's appearance changes. Subscribe to read the
 * room. A full Channel moves on to the next one by itself.
 */
export class MapRoomClient {
  private ws: WebSocket | null = null;
  private view: RoomView = { map: null, channel: 1, you: null, players: new Map(), chat: [], status: "idle" };
  private readonly listeners = new Set<(v: RoomView) => void>();
  private look: HeroLook | null = null;
  private card: GuestCard | null = null;
  private lastState: GhostState | null = null;
  private lastSentAt = 0;
  private pending: GhostState | null = null;
  private retry = 0;
  private ping: ReturnType<typeof setInterval> | null = null;

  /** @param token returns a session token for the server, or null when signed out / no accounts. */
  constructor(private readonly token: () => Promise<string | null>) {}

  get current(): RoomView {
    return this.view;
  }

  subscribe(fn: (v: RoomView) => void): () => void {
    this.listeners.add(fn);
    return () => this.listeners.delete(fn);
  }

  setMap(map: MapId | null) {
    if (map === this.view.map) return;
    this.card = null; // cards belong to the Quester's Rest; the client re-sends one there
    this.update({ map, channel: 1, you: null, players: new Map(), chat: [] });
    this.connect();
  }

  sendLook(look: HeroLook) {
    this.look = look;
    this.send({ t: "look", l: look });
  }

  /** Our guest card, while in the Quester's Rest (re-sent on reconnect). */
  sendCard(card: GuestCard) {
    if (card === this.card) return;
    this.card = card;
    this.send({ t: "card", card });
  }

  sendState(s: GhostState) {
    if (this.lastState && JSON.stringify(this.lastState) === JSON.stringify(s)) return;
    this.lastState = s;
    const now = performance.now();
    if (now - this.lastSentAt >= STATE_INTERVAL_MS) this.flushState(s, now);
    else this.pending = s;
  }

  sendChat(text: string) {
    this.send({ t: "chat", text });
  }

  /** Called once per game frame to send a held-back state when its time comes. */
  tick() {
    const now = performance.now();
    if (this.pending && now - this.lastSentAt >= STATE_INTERVAL_MS) this.flushState(this.pending, now);
  }

  close() {
    this.setMap(null);
  }

  private flushState(s: GhostState, now: number) {
    this.pending = null;
    this.lastSentAt = now;
    this.send({ t: "state", s });
  }

  private send(msg: object) {
    if (this.ws?.readyState === WebSocket.OPEN) this.ws.send(JSON.stringify(msg));
  }

  private async connect() {
    this.disconnect();
    const { map, channel } = this.view;
    if (map === null) return this.update({ status: "idle" });
    this.update({ status: "connecting" });
    const token = await this.token();
    if (map !== this.view.map || channel !== this.view.channel) return; // moved on meanwhile
    const url = roomUrl(mapRoomPath(map), token, { channel: String(channel) });
    const ws = new WebSocket(url);
    this.ws = ws;
    ws.onopen = () => {
      this.retry = 0;
      this.ping = setInterval(() => ws.readyState === WebSocket.OPEN && ws.send("ping"), 30_000);
      if (this.look) this.sendLook(this.look);
      if (this.card) this.send({ t: "card", card: this.card });
      if (this.lastState) this.flushState(this.lastState, performance.now());
    };
    ws.onmessage = (e) => this.receive(e.data);
    ws.onclose = (e) => {
      if (ws !== this.ws) return;
      this.disconnect();
      if (e.code === CLOSE_REPLACED) return this.update({ status: "closed" });
      if (e.code === CLOSE_FULL) this.update({ channel: this.view.channel + 1 });
      this.update({ status: "closed", players: new Map() });
      const wait = e.code === CLOSE_FULL ? 0 : Math.min(30_000, 1000 * 2 ** this.retry++);
      setTimeout(() => {
        if (this.view.map === map && !this.ws) this.connect();
      }, wait);
    };
  }

  private disconnect() {
    if (this.ping) clearInterval(this.ping);
    this.ping = null;
    const ws = this.ws;
    this.ws = null;
    if (ws && ws.readyState <= WebSocket.OPEN) ws.close();
  }

  private receive(raw: unknown) {
    if (raw === "pong") return;
    const msg = parseServerMessage(raw);
    if (!msg) return;
    const players = new Map(this.view.players);
    switch (msg.t) {
      case "welcome":
        return this.update({
          status: "open",
          you: msg.you,
          channel: msg.channel,
          players: new Map(msg.players.map((p) => [p.id, p])),
        });
      case "join":
        players.set(msg.player.id, msg.player);
        return this.update({ players });
      case "leave":
        players.delete(msg.id);
        return this.update({ players });
      case "state":
      case "look":
      case "card": {
        const p = players.get(msg.id) ?? { id: msg.id, look: null, state: null, card: null };
        players.set(
          msg.id,
          msg.t === "state"
            ? { ...p, state: msg.s }
            : msg.t === "look"
              ? { ...p, look: msg.l }
              : { ...p, card: msg.card },
        );
        return this.update({ players });
      }
      case "chat": {
        const line: ChatLine = { scope: "map", id: msg.id, name: msg.name, text: msg.text, at: msg.at };
        return this.update({ chat: [...this.view.chat, line].slice(-CHAT_KEEP) });
      }
      case "error":
        console.warn("map room:", msg.message);
    }
  }

  private update(patch: Partial<RoomView>) {
    this.view = { ...this.view, ...patch };
    for (const fn of this.listeners) fn(this.view);
  }
}
