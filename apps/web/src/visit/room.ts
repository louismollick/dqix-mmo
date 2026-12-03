import type { Spot } from "@dqix-mmo/protocol/save";
import {
  type GameLanguage,
  parseVisitServerMessage,
  type VisitClientMessage,
  type VisitCode,
  type VisitPlayer,
  type VisitServerMessage,
  visitRoomPath,
} from "@dqix-mmo/protocol/visit";
import type { ChatLine } from "../net/map-room";
import { roomUrl } from "../net/url";

export type VisitStart = Extract<VisitServerMessage, { t: "start" }>;

/** What the Visit screen shows. Replaced (not mutated) on every change. */
export interface VisitRoomView {
  status: "connecting" | "lobby" | "playing" | "ended";
  you: string | null;
  players: readonly VisitPlayer[];
  /** How many players the Host let in (the Host included); null for a dev Visit. */
  invited: number | null;
  /** Visit chat. */
  lines: readonly ChatLine[];
  /** Why the Visit ended (or couldn't start). */
  reason: string | null;
  /** With a shadow: the server's copy stored this player's save (true), or couldn't (why); null until then. */
  saved: true | string | null;
}

const PINGS = 5;
/** A Visit's wide side: 16:9 ((192 * 16 / 9 - 256) / 2 DS pixels each side). Wider windows draw no more than that. */
const WIDE_16_9 = 43;

/**
 * The connection to a Visit room (apps/server/src/visit-room.ts). Joins with
 * the player's save, measures the round trip to the room for the Host's
 * input delay, and, once the Host starts, hands the start and every other
 * console's buttons to the runner (`onStart`, `onInput`).
 */
export class VisitRoomClient {
  private ws: WebSocket | null = null;
  private view: VisitRoomView = {
    status: "connecting",
    you: null,
    players: [],
    invited: null,
    lines: [],
    reason: null,
    saved: null,
  };
  private readonly listeners = new Set<(v: VisitRoomView) => void>();
  private pingSent = 0;
  private rtts: number[] = [];

  onStart: (s: VisitStart) => void = () => {};
  onInput: (k: number, first: number, v: number[]) => void = () => {};
  /** Console k's player asked to end the Visit (`next`: to go on to that Visit, with one more player; else null). */
  onLeaving: (k: number, next: string | null) => void = () => {};
  /** Console k's PC is gone: its buttons stop after frame f (the others play it home; `left`: it was home and saved). */
  onGone: (k: number, f: number, left: boolean) => void = () => {};
  onEnd: (reason: string) => void = () => {};

  constructor(
    private readonly code: VisitCode,
    /** `host`: only a dev Visit's (else the room knows whose world it is). */
    private readonly me: {
      name: string;
      host: boolean;
      save: Uint8Array;
      /** The Hero and the lease this page opened it with: where its save goes if this PC is gone. */
      hero?: { id: string; lease: string };
      /** The game's language (language.ts): this player's console runs in it on every PC. */
      language: GameLanguage;
    },
    private readonly token: () => Promise<string | null>,
  ) {}

  get current(): VisitRoomView {
    return this.view;
  }

  subscribe(fn: (v: VisitRoomView) => void): () => void {
    this.listeners.add(fn);
    return () => this.listeners.delete(fn);
  }

  async connect() {
    // As the same player as in the Social room: a Visit lets in only the players its Host did.
    const ws = new WebSocket(roomUrl(visitRoomPath(this.code), await this.token()));
    this.ws = ws;
    ws.onopen = () => {
      const { name, host, save, hero, language } = this.me;
      const engine = import.meta.env.VITE_ENGINE_VERSION;
      this.send({ t: "join", name, host, save: base64(save), engine, language, ...(hero && { hero }) });
      this.ping();
    };
    ws.onmessage = (e) => this.receive(e.data);
    ws.onclose = (e) => {
      if (this.view.status !== "ended") this.ended(e.reason || "Lost the connection to the Visit.");
    };
  }

  /**
   * Host: starts with everyone in the lobby. The delay covers the slowest
   * player's round trip; the wide side is 16:9 (dev: other sides, 0 none).
   */
  start(opts: { delay?: number; rtc?: number; utcOffset?: number; wideSide?: number; meet?: Spot } = {}) {
    const worst = Math.max(0, ...this.view.players.map((p) => p.rtt ?? 100));
    const utcOffset = opts.utcOffset ?? -new Date().getTimezoneOffset() * 60;
    this.send({
      t: "start",
      delay: opts.delay ?? inputDelay(worst),
      // the consoles' clock as the engine takes it: local time as if it were UTC (io7.c rtc_base)
      rtc: opts.rtc ?? Math.floor(Date.now() / 1000) + utcOffset,
      utcOffset,
      wideSide: opts.wideSide ?? WIDE_16_9,
      ...(opts.meet && { meet: opts.meet }),
    });
  }

  /** Visit chat, to everyone in the room. */
  say(text: string) {
    this.send({ t: "say", text });
  }

  /** This PC's console's buttons for frames first, first+1, ... */
  sendInputs(first: number, v: number[]) {
    this.send({ t: "in", f: first, v });
  }

  /** A gone player's console k's words for frames first, first+1, ... as this PC filled them. */
  sendFill(k: number, first: number, v: number[]) {
    this.send({ t: "fill", k, f: first, v });
  }

  /** Every console's fingerprint at `frame`, as this PC sees them. */
  sendFingerprints(frame: number, h: string[]) {
    this.send({ t: "fp", f: frame, h });
  }

  /** Ending: this player wants to end (everyone goes back to the Quester's Rest 1F first). */
  sendLeaving(next: string | null = null) {
    this.send({ t: "leaving", ...(next && { next }) });
  }

  /** Every console's bot is done on this PC: from now on a PC gone is played home by the others. */
  sendReady() {
    this.send({ t: "ready" });
  }

  /** The save console k made at home, for its gone player (every PC still here sends it). */
  sendSave(k: number, save: Uint8Array) {
    this.send({ t: "save", k, save: base64(save) });
  }

  /**
   * With a shadow: resolves once the server's copy stored this player's save
   * (their game is home), rejects if it couldn't, the Visit ended first, or
   * it takes longer than `ms`.
   */
  serverSaved(ms: number): Promise<void> {
    return new Promise((done, fail) => {
      const check = (v: VisitRoomView) => {
        if (v.saved === true) done();
        else if (v.saved !== null) fail(new Error(v.saved));
        else if (v.status === "ended") fail(new Error(v.reason ?? "the Visit ended"));
        else return;
        clearTimeout(timer);
        off();
      };
      const timer = setTimeout(() => {
        off();
        fail(new Error("the server's copy of the Visit didn't save it in time"));
      }, ms);
      const off = this.subscribe(check);
      check(this.view);
    });
  }

  /** This player's game is home and its save stored: closing now is no loss. */
  bye() {
    this.send({ t: "bye" });
    this.close();
  }

  close() {
    this.view = { ...this.view, status: "ended" };
    this.ws?.close();
  }

  private send(msg: VisitClientMessage) {
    if (this.ws?.readyState === WebSocket.OPEN) this.ws.send(JSON.stringify(msg));
  }

  /** A few pings to the room; the best round trip goes to the lobby. */
  private ping() {
    this.pingSent = performance.now();
    this.ws?.send("ping");
  }

  private receive(raw: unknown) {
    if (raw === "pong") {
      this.rtts.push(Math.round(performance.now() - this.pingSent));
      if (this.rtts.length < PINGS) setTimeout(() => this.ping(), 200);
      else this.send({ t: "rtt", ms: Math.min(...this.rtts) });
      return;
    }
    const msg = parseVisitServerMessage(raw);
    if (!msg) return;
    switch (msg.t) {
      case "lobby":
        return this.update({ status: "lobby", you: msg.you, players: msg.players, invited: msg.invited });
      case "start":
        this.update({ status: "playing" });
        return this.onStart(msg);
      case "in":
        return this.onInput(msg.k, msg.f, msg.v);
      case "leaving":
        return this.onLeaving(msg.k, msg.next ?? null);
      case "gone":
        return this.onGone(msg.k, msg.f, msg.left ?? false);
      case "chat": {
        const line: ChatLine = { scope: "visit", id: null, name: msg.name, text: msg.text, at: msg.at };
        return this.update({ lines: [...this.view.lines, line].slice(-100) });
      }
      case "saved":
        return this.update({ saved: msg.error ?? true });
      case "end":
        return this.ended(msg.reason);
      case "error":
        console.warn("visit room:", msg.message);
    }
  }

  private ended(reason: string) {
    if (this.view.status === "ended") return;
    this.update({ status: "ended", reason });
    this.onEnd(reason);
  }

  private update(patch: Partial<VisitRoomView>) {
    this.view = { ...this.view, ...patch };
    for (const fn of this.listeners) fn(this.view);
  }
}

/**
 * Frames between a press and the frame it acts on, from the worst round
 * trip to the room in ms: a press goes PC -> room -> other PCs in about one
 * round trip, plus a margin (session.c's compute_delay).
 */
export function inputDelay(worstRttMs: number): number {
  return Math.min(20, Math.max(3, Math.floor((worstRttMs + 25) / 16.7) + 2));
}

function base64(bytes: Uint8Array): string {
  let s = "";
  for (let i = 0; i < bytes.length; i += 0x8000) s += String.fromCharCode(...bytes.subarray(i, i + 0x8000));
  return btoa(s);
}

/** Decodes a save from the room. */
export function fromBase64(s: string): Uint8Array<ArrayBuffer> {
  return Uint8Array.from(atob(s), (c) => c.charCodeAt(0));
}
