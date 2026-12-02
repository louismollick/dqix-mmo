import type { PlayerId } from "@dqix-mmo/protocol";
import {
  type AskKind,
  type HeroCard,
  parseSocialServerMessage,
  SOCIAL_LIMITS,
  SOCIAL_PATH,
  type SocialClientMessage,
} from "@dqix-mmo/protocol/social";
import type { ChatLine } from "./map-room";
import { roomUrl } from "./url";

/** Close codes from apps/server/src/map-room.ts (the Social room uses the same). */
const CLOSE_REPLACED = 4003;

/** An ask waiting for our answer: to visit our world, or an invite to theirs. */
export interface Ask {
  from: PlayerId;
  hero: HeroCard | null;
  kind: AskKind;
}

/** What the UI reads. Replaced (not mutated) on every change. */
export interface SocialView {
  you: PlayerId | null;
  status: "connecting" | "open" | "closed";
  asks: readonly Ask[];
  /** Whispers and notices. */
  lines: readonly ChatLine[];
}

/** An ask was answered yes: go to Visit room `code`, in `host`'s Home World (`name`: the Host's Hero). */
export interface VisitStart {
  code: string;
  host: PlayerId;
  name: string;
}

const LINES_KEEP = 100;

/**
 * The connection to the Social room: asks to visit, invites and whispers,
 * the same on every Map. One per page, open for as long as it is (a Visit's
 * page keeps one too: its Host can let one more in, and everyone goes on to
 * the next Visit from it).
 *
 * Call `sendHero` whenever the Hero's card changes (it is re-sent on
 * reconnect). Subscribe to read the view, and `onVisit` for an ask answered
 * yes (ours or theirs): the Visit to go to.
 */
export class SocialClient {
  private ws: WebSocket | null = null;
  private view: SocialView = { you: null, status: "connecting", asks: [], lines: [] };
  private readonly listeners = new Set<(v: SocialView) => void>();
  private readonly visitListeners = new Set<(v: VisitStart) => void>();
  private hero: HeroCard | null = null;
  private retry = 0;
  private ping: ReturnType<typeof setInterval> | null = null;
  private closed = false;

  /** @param token returns a session token for the server, or null when signed out / no accounts. */
  constructor(private readonly token: () => Promise<string | null>) {
    this.connect();
  }

  get current(): SocialView {
    return this.view;
  }

  subscribe(fn: (v: SocialView) => void): () => void {
    this.listeners.add(fn);
    return () => this.listeners.delete(fn);
  }

  /** Called when an ask is answered yes, on both players' tabs (and on a playing Visit's, for the next one). */
  onVisit(fn: (v: VisitStart) => void): () => void {
    this.visitListeners.add(fn);
    return () => this.visitListeners.delete(fn);
  }

  sendHero(hero: HeroCard) {
    if (JSON.stringify(hero) === JSON.stringify(this.hero)) return;
    this.hero = hero;
    this.send({ t: "hero", hero });
  }

  /** The Hero name we last sent (sendHero), or null. */
  get name(): string | null {
    return this.hero?.name ?? null;
  }

  /** Our own Hero card, as we last sent it (sendHero), or null. */
  get card(): HeroCard | null {
    return this.hero;
  }

  /** Asks to visit that player's world ("visit"), or invites them to ours ("invite"). */
  ask(to: { id: PlayerId } | { name: string }, kind: AskKind) {
    this.send({ t: "ask", to, kind });
  }

  /** A notice in the chat box, from this page (not the server). */
  tell(text: string) {
    this.line({ scope: "notice", id: null, name: "", text, at: Date.now() });
  }

  /** Answers an ask. A yes is a No to every other one waiting: one Visit at a time. */
  answer(from: PlayerId, yes: boolean) {
    const others = yes ? this.view.asks.filter((a) => a.from !== from) : [];
    this.update({ asks: this.view.asks.filter((a) => a.from !== from && !yes) });
    this.send({ t: "answer", from, yes });
    for (const a of others) this.send({ t: "answer", from: a.from, yes: false });
  }

  whisper(to: { id: PlayerId } | { name: string }, text: string) {
    this.send({ t: "whisper", to, text });
  }

  close() {
    this.closed = true;
    this.disconnect();
  }

  private send(msg: SocialClientMessage) {
    if (this.ws?.readyState === WebSocket.OPEN) this.ws.send(JSON.stringify(msg));
  }

  private async connect() {
    this.disconnect();
    this.update({ status: "connecting" });
    const token = await this.token();
    if (this.closed) return;
    const ws = new WebSocket(roomUrl(SOCIAL_PATH, token));
    this.ws = ws;
    ws.onopen = () => {
      this.retry = 0;
      this.ping = setInterval(() => ws.readyState === WebSocket.OPEN && ws.send("ping"), 30_000);
      if (this.hero) this.send({ t: "hero", hero: this.hero });
    };
    ws.onmessage = (e) => this.receive(e.data);
    ws.onclose = (e) => {
      if (ws !== this.ws) return;
      this.disconnect();
      this.update({ status: "closed" });
      if (this.closed || e.code === CLOSE_REPLACED) return;
      setTimeout(
        () => !this.closed && !this.ws && this.connect(),
        Math.min(30_000, 1000 * 2 ** this.retry++),
      );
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
    const msg = parseSocialServerMessage(raw);
    if (!msg) return;
    switch (msg.t) {
      case "welcome":
        return this.update({ status: "open", you: msg.you });
      case "ask": {
        const ask: Ask = { from: msg.from, hero: msg.hero, kind: msg.kind };
        this.update({ asks: [...this.view.asks.filter((a) => a.from !== msg.from), ask] });
        // The server lets it lapse; so does the prompt.
        setTimeout(() => this.update({ asks: this.view.asks.filter((a) => a !== ask) }), SOCIAL_LIMITS.askMs);
        return;
      }
      case "chat":
        return this.line({
          scope: "whisper",
          id: msg.from.id,
          name: msg.from.name,
          to: msg.to,
          text: msg.text,
          at: msg.at,
        });
      case "notice":
        return this.line({ scope: "notice", id: null, name: "", text: msg.text, at: Date.now() });
      case "visit": {
        const start = { code: msg.code, host: msg.host, name: msg.name };
        const whose = msg.host === this.view.you ? "your" : `${msg.name}'s`;
        this.line({
          scope: "notice",
          id: null,
          name: "",
          text: `Visit ${msg.code} to ${whose} world.`,
          at: Date.now(),
        });
        for (const fn of this.visitListeners) fn(start);
        return;
      }
      case "error":
        console.warn("social room:", msg.message);
    }
  }

  private line(l: ChatLine) {
    this.update({ lines: [...this.view.lines, l].slice(-LINES_KEEP) });
  }

  private update(patch: Partial<SocialView>) {
    this.view = { ...this.view, ...patch };
    for (const fn of this.listeners) fn(this.view);
  }
}
