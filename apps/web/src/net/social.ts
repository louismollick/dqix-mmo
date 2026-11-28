import type { PlayerId } from "@dqix-mmo/protocol";
import {
  type HeroCard,
  type Party,
  parseSocialServerMessage,
  SOCIAL_LIMITS,
  SOCIAL_PATH,
  type SocialClientMessage,
} from "@dqix-mmo/protocol/social";
import type { ChatLine } from "./map-room";
import { roomUrl } from "./url";

/** Close codes from apps/server/src/map-room.ts (the Social room uses the same). */
const CLOSE_REPLACED = 4003;

/** An invite waiting for our answer. */
export interface Invite {
  from: PlayerId;
  hero: HeroCard | null;
}

/** What the UI reads. Replaced (not mutated) on every change. */
export interface SocialView {
  you: PlayerId | null;
  status: "connecting" | "open" | "closed";
  party: Party | null;
  invites: readonly Invite[];
  /** Party chat, whispers and notices. */
  lines: readonly ChatLine[];
}

/** The leader started a Visit: everyone in the Party meets in Visit room `code`, in `host`'s Home World. */
export interface VisitStart {
  code: string;
  host: PlayerId;
  party: Party | null;
}

const LINES_KEEP = 100;

/**
 * The connection to the Social room: Parties, Party chat and whispers, the
 * same on every Map. One per page, open for as long as it is (a Visit's page
 * keeps one too, so its player stays in their Party).
 *
 * Call `sendHero` whenever the Hero's card changes (it is re-sent on
 * reconnect). Subscribe to read the view, and `onVisit` for the leader's
 * "Start Visit".
 */
export class SocialClient {
  private ws: WebSocket | null = null;
  private view: SocialView = { you: null, status: "connecting", party: null, invites: [], lines: [] };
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

  /** Called when the Party's leader starts a Visit (on every member's tab, the leader's too). */
  onVisit(fn: (v: VisitStart) => void): () => void {
    this.visitListeners.add(fn);
    return () => this.visitListeners.delete(fn);
  }

  sendHero(hero: HeroCard) {
    if (JSON.stringify(hero) === JSON.stringify(this.hero)) return;
    this.hero = hero;
    this.send({ t: "hero", hero });
  }

  invite(to: PlayerId) {
    this.send({ t: "invite", to });
  }

  answer(from: PlayerId, accept: boolean) {
    this.update({ invites: this.view.invites.filter((i) => i.from !== from) });
    this.send({ t: accept ? "accept" : "decline", from });
  }

  leave() {
    this.send({ t: "leave" });
  }

  kick(id: PlayerId) {
    this.send({ t: "kick", id });
  }

  /** Party chat. */
  say(text: string) {
    this.send({ t: "say", text });
  }

  whisper(to: { id: PlayerId } | { name: string }, text: string) {
    this.send({ t: "whisper", to, text });
  }

  startVisit() {
    this.send({ t: "visit" });
  }

  /** Won't join the Visit `code`: its Host doesn't wait for us. */
  declineVisit(code: string) {
    this.send({ t: "visit-decline", code });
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
      case "party":
        return this.update({ party: msg.party });
      case "invite": {
        const invite = { from: msg.from, hero: msg.hero };
        this.update({ invites: [...this.view.invites.filter((i) => i.from !== msg.from), invite] });
        // The server lets it lapse; so does the prompt.
        setTimeout(
          () => this.update({ invites: this.view.invites.filter((i) => i !== invite) }),
          SOCIAL_LIMITS.inviteMs,
        );
        return;
      }
      case "chat":
        return this.line({
          scope: msg.scope,
          id: msg.from.id,
          name: msg.from.name,
          to: msg.to,
          text: msg.text,
          at: msg.at,
        });
      case "notice":
        return this.line({ scope: "notice", id: null, name: "", text: msg.text, at: Date.now() });
      case "visit": {
        const start = { code: msg.code, host: msg.host, party: this.view.party };
        const host = start.party?.members.find((m) => m.id === msg.host)?.hero?.name ?? "the leader";
        this.line({
          scope: "notice",
          id: null,
          name: "",
          text: `Visit ${msg.code} to ${host}'s world.`,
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
