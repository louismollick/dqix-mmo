/**
 * The shadow, from the page (docs/adr/0006-server-shadow.md): while a Hero is
 * played solo, the server runs its own copy of the game from the same save
 * with this game's journal (engine/runtime/journal.c), and the Hero's saves
 * are the ones that copy writes. This page sends the journal as it plays and
 * stores nothing itself.
 *
 * Where GameView's saves go: `settled()` once the server's copy
 * has checked past the newest save and stored it; `stopped` once nothing more
 * can be saved from here (the game no longer matched, the connection to the
 * server's copy dropped, the Hero was opened elsewhere).
 */
import { type ConsoleBoot, consoleEnv } from "@dqix-mmo/protocol/boot";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { storable } from "@dqix-mmo/protocol/save";
import { SHADOW_WIDE_CULL, ShadowMessage, type ShadowStart } from "@dqix-mmo/protocol/shadow";
import type { GameLanguage } from "@dqix-mmo/protocol/visit";
import type { DqixModule } from "../engine/engine";
import { report } from "../report";
import type { openHero } from "./heroes";

/**
 * What a game the shadow may follow starts with and the journal can't
 * carry: its clock (local time as if it were UTC, as the engine would set
 * it: io7.c rtc_base), DQVC's week and its language, fixed when the game
 * boots, which may be on the title screen before its Hero is picked
 * (TITLE_WAIT_S).
 */
export interface BootClock {
  rtc: number;
  utcOffset: number;
  dqvcWeek: number;
  /** The game's own language (language.ts LanguageSetup: the engine runs with its DQIX_LANGUAGE). */
  language: GameLanguage;
  /** When it booted (Unix ms). */
  at: number;
}

/**
 * The clock for a game booting now in `language`; `week`: DQVC's as the server gave it (else by this page's clock).
 * Dev: ?DQIX_RTC= (and ?DQIX_UTC_OFFSET=) pin it, for e2e scripts whose games must replay alike (random
 * encounters follow the clock); only a shadow host started with SHADOW_ANY_CLOCK=1 takes them (e2e/run.ts).
 */
export function bootClock(language: GameLanguage, week = dqvcWeek()): BootClock {
  const at = Date.now();
  const pinned = import.meta.env.DEV ? new URLSearchParams(location.search) : null;
  const pin = (key: string) => {
    const v = Number(pinned?.get(key) ?? Number.NaN);
    return Number.isInteger(v) ? v : null;
  };
  const utcOffset = pin("DQIX_UTC_OFFSET") ?? -new Date(at).getTimezoneOffset() * 60;
  const rtc = pin("DQIX_RTC") ?? Math.floor(at / 1000) + utcOffset;
  return { rtc, utcOffset, dqvcWeek: week, language, at };
}

/** What a solo game shares with its copy on the shadow host (protocol boot.ts): it can't journal these. */
export const soloBoot = (c: BootClock): ConsoleBoot => ({
  rtc: c.rtc,
  utcOffset: c.utcOffset,
  wideCull: SHADOW_WIDE_CULL,
  dqvcWeek: c.dqvcWeek,
  language: c.language,
});

/**
 * This page's console's whole environment: the journal on (from power-on: the
 * shadow replays it all), the built-in Wi-Fi (DQVC: dqvc.ts), and `local`
 * (dev params, a language file), which can't change what both copies share.
 */
export const shadowEnv = (
  c: BootClock,
  local: Readonly<Record<string, string>> = {},
): Record<string, string> => ({
  DQIX_JOURNAL: "1",
  DQIX_ONLINE: "builtin", // (DQVC: dqvc.ts)
  ...consoleEnv(soloBoot(c), local),
});

/** An opened Hero's solo game, followed (and its saves stored) by the server's copy. */
export const soloSaver = (opened: Awaited<ReturnType<typeof openHero>>, clock: BootClock) =>
  new ShadowSaver(
    opened.hero.id,
    opened.hero.lease,
    opened.shadow.url,
    opened.shadow.ticket,
    opened.save,
    clock,
  );

/** This tab's reloads in a row for `outdated` (sessionStorage), reset once a session's versions agree. */
const OUTDATED_RELOADS = "dqix-outdated-reloads";
/**
 * Reloads the page for a newer version of the site (the server's copy said
 * this one is outdated), at most 3 times in a row: false (no reload) when the
 * reloads didn't help, e.g. a site and server's copy that don't match yet.
 */
function reloadForUpdate(): boolean {
  const n = Number(sessionStorage.getItem(OUTDATED_RELOADS) ?? 0);
  if (n >= 3) return false;
  sessionStorage.setItem(OUTDATED_RELOADS, String(n + 1));
  setTimeout(() => location.reload(), 2000); // (a moment, so a deploy just going out can finish)
  return true;
}

/** Frames between two pieces of the journal sent (a 10th of a second). */
const SEND_EVERY = 6;
/** The server's copy looks at the card every 120 frames: a save is behind it once it checked this far past it. */
const CHECK_EVERY = 120;

export class ShadowSaver {
  stopped: string | null = null;
  failing = false;
  onChange: () => void = () => {};
  private readonly ws: WebSocket;
  private readonly unsent: Uint8Array<ArrayBuffer>[] = [];
  /** The server's copy has checked the game up to this frame (the game's own count). */
  checked = 0;
  private pending = 0;
  /** The game's frame when this page last saw the game save (0: not since it started). */
  private savedAt = 0;
  private sendNow = false;
  private waiting: { done: () => void; fail: (e: Error) => void }[] = [];
  private module: DqixModule | null = null;
  /** The newest save the game wrote that the server's copy will store too (storable's rule). */
  private latest: Uint8Array | null;

  constructor(
    readonly id: string,
    readonly lease: string,
    url: string,
    ticket: string,
    /** The save as the server has it (the server's copy starts from it). */
    stored: Uint8Array | null,
    /** What the game booted with (its engine ran with shadowEnv(clock)). */
    clock: BootClock,
  ) {
    this.latest = stored;
    const { rtc, utcOffset, dqvcWeek, language } = clock;
    const engine = import.meta.env.VITE_ENGINE_VERSION;
    const start: ShadowStart = { t: "start", engine, rtc, utcOffset, dqvcWeek, language };
    this.ws = new WebSocket(`${url.replace(/\/$/, "")}/session?ticket=${encodeURIComponent(ticket)}`);
    this.ws.binaryType = "arraybuffer";
    this.ws.onopen = () => {
      this.ws.send(JSON.stringify(start));
      for (const b of this.unsent.splice(0)) this.ws.send(b);
    };
    this.ws.onmessage = (e) => this.receive(String(e.data));
    this.ws.onclose = () =>
      this.stop(
        "shadow lost",
        "Lost the connection to the server's copy of your game: nothing more is saved here.",
      );
  }

  /** Once a frame (GameView): the journal goes out every SEND_EVERY frames, at once after a save. */
  frame(m: DqixModule, frame: number): void {
    this.module = m;
    if (this.stopped) {
      m._dqix_journal_take(); // nobody to send it to: taken so it doesn't pile up in the engine
      return;
    }
    if (!this.sendNow && frame % SEND_EVERY !== 0) return;
    this.sendNow = false;
    this.flush();
  }

  /** The game saved (engine.ts read the card): the server's copy stores the same save itself; true when it's one it stores. */
  push(save: Uint8Array<ArrayBuffer>): boolean {
    if (!storable(save, this.latest)) return false;
    this.latest = save;
    const m = this.module;
    if (m) this.savedAt = m.HEAPU32[m._dqix_frame() >> 2] ?? 0;
    this.sendNow = true;
    return true;
  }

  /** Resolves once the server's copy checked past the newest save and stored it. */
  settled(): Promise<void> {
    if (this.stopped) return Promise.reject(new Error(this.stopped));
    if (this.isSettled()) return Promise.resolve();
    this.flush();
    return new Promise((done, fail) => this.waiting.push({ done, fail }));
  }

  private isSettled() {
    return this.pending === 0 && (this.savedAt === 0 || this.checked >= this.savedAt + CHECK_EVERY);
  }

  private flush(): void {
    const m = this.module;
    if (!m) return;
    const n = m._dqix_journal_take();
    const at = m._dqix_journal_taken();
    const bytes = new Uint8Array(m.HEAPU8.subarray(at, at + n));
    if (this.ws.readyState === WebSocket.OPEN) this.ws.send(bytes);
    else if (this.ws.readyState === WebSocket.CONNECTING) this.unsent.push(bytes);
  }

  /** A message from the shadow host; one this page doesn't know stops saving (a newer host's stop must never look like saving). */
  private receive(data: string): void {
    let json: unknown;
    try {
      json = JSON.parse(data);
    } catch {
      json = null;
    }
    const parsed = ShadowMessage.safeParse(json);
    if (!parsed.success) {
      this.stop(
        "shadow stopped",
        "The server's copy sent something this page doesn't know, so nothing more is saved here.",
      );
      return;
    }
    const m = parsed.data;
    switch (m.t) {
      case "progress":
        sessionStorage.removeItem(OUTDATED_RELOADS); // (the versions agree)
        this.checked = m.frame;
        this.pending = m.pending;
        if (this.isSettled()) for (const w of this.waiting.splice(0)) w.done();
        break;
      case "caught":
        this.stop(
          "shadow caught",
          "Your game stopped matching the server's copy of it, so nothing more is saved here: your Hero stays at its last checked save.",
        );
        break;
      case "error":
        this.stop(
          "shadow stopped",
          `The server's copy of your game stopped: ${m.message}. Nothing more is saved here.`,
        );
        break;
      case "outdated":
        // this page is older (or newer) than the server's copy: a deploy is out, or going out
        if (reloadForUpdate()) break;
        this.stop(
          "shadow outdated",
          "This page runs another version of the game than the server's copy, so nothing more is saved here.",
        );
        break;
      default:
        m satisfies never;
    }
  }

  /** @param kind for the error report (report.ts) */
  private stop(kind: string, why: string): void {
    if (this.stopped) return;
    this.stopped = why;
    report(kind, why);
    for (const w of this.waiting.splice(0)) w.fail(new Error(why));
    this.ws.close();
    this.onChange();
  }
}
