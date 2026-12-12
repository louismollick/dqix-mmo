/**
 * One shadowed session: the server's own copy of one player's game
 * (docs/adr/0006-server-shadow.md). It starts from the Hero's save as the
 * server has it, runs the player's journal (engine/runtime/journal.c, from
 * the page's WebSocket) through the engine in shadow mode, stores each save
 * that copy writes, and if the two games' memory ever differs it tells the
 * server (the lease is void: nothing after the last stored save counts) and
 * the page. A page whose socket dropped may come back to it (resume) within
 * RESUME_MS; meanwhile it runs what it has.
 */
import { mkdirSync, rmSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { bootEnv } from "@dqix-mmo/protocol/boot";
import { dqvcWeek } from "@dqix-mmo/protocol/dqvc";
import { emptyCard, storable } from "@dqix-mmo/protocol/save";
import {
  OPENING_SKIP_S,
  RESUME_MS,
  SHADOW_PATH,
  SHADOW_SECRET_HEADER,
  SHADOW_WIDE_CULL,
  type ShadowMessage,
  type ShadowStart,
  TITLE_WAIT_S,
  type Ticket,
} from "@dqix-mmo/protocol/shadow";

/** How far the page's clock may be from the server's (seconds): the game's day and timers run on it. */
const CLOCK_SLACK_S = 5 * 60;
/**
 * A game's clock (DQIX_RTC, DQIX_UTC_OFFSET) is the time now, give or take
 * CLOCK_SLACK_S, in any zone; or, for a game that booted on its title screen
 * before its Hero was picked, up to `waited` seconds before that.
 */
export const clockOk = (rtc: number, utcOffset: number, now = Date.now(), waited = 0) => {
  const behind = now / 1000 + utcOffset - rtc;
  return Math.abs(utcOffset) <= 14 * 3600 && behind >= -CLOCK_SLACK_S && behind <= waited + CLOCK_SLACK_S;
};
/** A game's DQVC week is the one at `at` (when it booted), give or take CLOCK_SLACK_S (a page that opened just before the restock). */
export const weekOk = (week: number, at = Date.now()) =>
  week >= dqvcWeek(at - CLOCK_SLACK_S * 1000) && week <= dqvcWeek(at + CLOCK_SLACK_S * 1000);
/** Journal the page may send before the engine runs (bytes). */
const EARLY_MAX = 4 << 20;
/** How long the server may take to hand over the starting save (ms). */
const START_MS = 30_000;

export interface SessionConfig {
  /** The server's base URL (its /api/shadow calls). */
  api: string;
  secret: string;
  /** The engine's command, before its arguments (the built binary; tests put a fake one). */
  engine: string[];
  rom: string;
  extract: string;
  /** Where sessions keep their card (a directory of their own each). */
  work: string;
  /** The engine's version (engine-version.ts): a page running another isn't checked. */
  version: string;
  /** Tests only (SHADOW_ANY_CLOCK=1, apps/web/e2e/run.ts): a game may boot at any time, so a pinned clock replays alike. */
  anyClock?: boolean;
  /** Where a session's one line about how it ended goes (default: the host's log); and one each time its page came back. */
  log?: (line: string) => void;
  /** How long it waits for a page whose socket dropped (default RESUME_MS; tests wait less). */
  resumeMs?: number;
}

/** The page's socket, as a session talks to it. */
export interface PageSocket {
  send(m: ShadowMessage): void;
  /** Done: the session ended (its last message, if any, went first). */
  close(): void;
}

/** Waits between tries of a save the server didn't take, and when to give up. */
export const RETRY_MS = [1000, 3000, 10_000, 30_000];
const GIVE_UP_MS = 5 * 60 * 1000;

export class Session {
  /** Checked up to this frame (0: no fingerprint has agreed yet). */
  frame = 0;
  private proc: ReturnType<typeof Bun.spawn<"pipe", "pipe", "ignore">> | null = null;
  private early: Uint8Array[] = [];
  private earlyBytes = 0;
  private latest: Uint8Array | null = null;
  /** The newest save not stored yet (a newer one replaces it), and whether one is being stored. */
  private waiting: Uint8Array<ArrayBuffer> | null = null;
  private storing: Promise<void> | null = null;
  /** No more saves are taken (caught, or the session failed). */
  private closed = false;
  private finished = false;
  private readonly dir: string;
  private readonly began = Date.now();
  /** Saves the game wrote that were ones to store, and how many the server took (the log's end line). */
  private written = 0;
  private stored = 0;
  private storedAt = 0;
  /** Why the page left (leave()): the end line's reason once the engine has run to the journal's end. */
  private left = "the page left";
  private leaving = false;
  /** The journal's pieces (binary messages) taken, and the number of the next one from the page's socket (resume). */
  private got = 0;
  private next = 0;
  /** While the page's socket is gone: until it comes back (resume), or leaves. */
  private away: ReturnType<typeof setTimeout> | null = null;

  constructor(
    readonly ticket: Ticket,
    /** The ticket as the page sent it: a page that comes back sends the same one. */
    readonly token: string,
    private readonly cfg: SessionConfig,
    /** The page's socket; null while it's gone (detach). */
    private page: PageSocket | null,
    /** Called once when the session is done, after its page's socket is closed. */
    private readonly done: () => void,
  ) {
    this.dir = join(cfg.work, crypto.randomUUID());
  }

  private send(m: ShadowMessage): void {
    this.page?.send(m);
  }

  private progress(): void {
    this.send({ t: "progress", frame: this.frame, pending: this.pending(), got: this.got });
  }

  /**
   * The page's start: the save it played from, the clock, DQVC's week, the language; then the engine
   * runs. `claim` runs once the server confirmed this lease is the Hero's
   * (the host then ends any other session of the Hero).
   */
  async start(s: ShadowStart, claim: () => void = () => {}, now = Date.now()): Promise<void> {
    try {
      if (s.engine !== this.cfg.version) return this.outdated();
      // booted on the title screen, up to TITLE_WAIT_S before its Hero was picked
      if (!this.cfg.anyClock && !clockOk(s.rtc, s.utcOffset, now, TITLE_WAIT_S))
        return this.fail("the game's clock isn't the time now");
      // the week when it booted: that one, or the last one for a page that booted just before the restock
      if (!this.cfg.anyClock && !weekOk(s.dqvcWeek, (s.rtc - s.utcOffset) * 1000))
        return this.fail("the game's DQVC week isn't the week it started in");
      const r = await this.call("/save", { signal: AbortSignal.timeout(START_MS) });
      if (this.closed) return;
      if (r.status === 409) return this.fail("this Hero was opened elsewhere");
      if (!r.ok && r.status !== 204) return this.fail(`the server answered ${r.status}`);
      const stored = r.status === 204 ? null : new Uint8Array(await r.arrayBuffer());
      if (this.closed) return;
      claim();
      this.latest = stored;
      mkdirSync(this.dir, { recursive: true });
      const card = join(this.dir, "game.sav");
      // a new game: the card as the game sets it up, as the page's (its title screen boots with it)
      writeFileSync(card, stored ?? emptyCard());
      this.proc = Bun.spawn([...this.cfg.engine, this.cfg.rom, this.cfg.extract, "0", "1", card], {
        cwd: this.dir,
        stdin: "pipe",
        stdout: "pipe",
        stderr: "ignore",
        env: {
          PATH: process.env.PATH ?? "",
          DQIX_SHADOW: "1",
          DQIX_JOURNAL_IN: "-",
          // the page's game booted this long ago (its title screen): the journal's pace counts from then,
          // by the page's clock, which may be up to CLOCK_SLACK_S fast (clockOk), and its title is pressed
          // through unpaced under a cover (game/title.ts), within that slack; a new Hero's opening may also
          // be skipped, that much further ahead (OPENING_SKIP_S)
          DQIX_JOURNAL_SINCE: String(
            Math.max(0, Math.round(now / 1000 + s.utcOffset - s.rtc)) +
              CLOCK_SLACK_S +
              (stored ? 0 : OPENING_SKIP_S),
          ),
          DQIX_NO_SETTINGS: "1",
          DQIX_ONLINE: "builtin", // (DQVC: protocol dqvc.ts)
          // what the page's game booted with (protocol boot.ts: as the page's net/shadow.ts soloBoot)
          ...bootEnv({
            rtc: s.rtc,
            utcOffset: s.utcOffset,
            wideCull: SHADOW_WIDE_CULL,
            dqvcWeek: s.dqvcWeek,
            language: s.language,
          }),
        },
      });
      for (const b of this.early.splice(0)) this.proc.stdin.write(b);
      this.proc.stdin.flush();
      void this.read(this.proc.stdout);
      void this.proc.exited.then((code) => {
        if (code !== 0 && !this.closed) this.fail(`the shadow stopped (${code})`); // (closed: we stopped it)
      });
    } catch (e) {
      this.fail(`couldn't start: ${e instanceof Error ? e.message : String(e)}`);
    }
  }

  /** When the page last sent journal (ms): a tab that stopped (hidden, asleep) is let go (main.ts). */
  heard = Date.now();

  /** A piece of the journal from the page's socket `from` (an old one's, after another took over, doesn't count). */
  journal(bytes: Uint8Array, from: PageSocket): void {
    if (from !== this.page) return;
    this.heard = Date.now();
    if (this.next++ < this.got) return; // (sent again after a resume: taken already)
    this.got++;
    if (this.closed) return;
    if (this.proc) {
      this.proc.stdin.write(bytes);
      this.proc.stdin.flush();
      return;
    }
    this.earlyBytes += bytes.byteLength;
    if (this.earlyBytes > EARLY_MAX) this.fail("too much journal before the game started");
    else this.early.push(bytes);
  }

  /**
   * The page's socket `page` closed with `code` (one another took over
   * doesn't count). 1000: the page closed it (it stopped saving), so it
   * leaves. Anything else, it waits for the page to come back (resume), and
   * leaves if it doesn't within RESUME_MS; the engine runs what came meanwhile.
   */
  socketClosed(page: PageSocket, code: number): void {
    if (page !== this.page || this.finished) return;
    this.page = null;
    const why = `the page's socket closed (${code})`;
    if (code === 1000) this.leave(why);
    else
      this.away = setTimeout(
        () => this.leave(`${why}, and it didn't come back`),
        this.cfg.resumeMs ?? RESUME_MS,
      );
  }

  /**
   * The page came back on a new socket, whose journal starts at piece `from`
   * (ShadowResume): it takes over from the one before (if that's still
   * open). False if the session can't go on with it: it ended or is
   * leaving, or pieces are missing.
   */
  resume(page: PageSocket, from: number): boolean {
    if (this.leaving || this.finished || from > this.got) return false;
    if (this.away) clearTimeout(this.away);
    this.away = null;
    const old = this.page;
    this.page = page;
    old?.close();
    this.next = from;
    (this.cfg.log ?? console.log)(
      `solo hero=${this.ticket.hero} player=${this.ticket.player}: its page came back at frame ${this.frame}`,
    );
    this.progress(); // (what it has: the page sends only what's after it from now on)
    return true;
  }

  /** The page left (`why`, for the log): the engine runs to the journal's end, stores the last save, and stops. */
  leave(why: string): void {
    if (this.leaving || this.finished) return;
    this.leaving = true;
    if (this.away) clearTimeout(this.away);
    this.left = why;
    if (this.proc) void this.proc.stdin.end();
    else this.stop(why);
  }

  /** Stops it now (`why`, for the log: the Hero was opened elsewhere, the host shuts down). */
  stop(why: string): void {
    this.closed = true;
    this.proc?.kill();
    this.finish(why);
  }

  private async read(stdout: ReadableStream<Uint8Array>): Promise<void> {
    const decoder = new TextDecoder();
    let buf = "";
    for await (const chunk of stdout) {
      buf += decoder.decode(chunk, { stream: true });
      for (let nl = buf.indexOf("\n"); nl >= 0; nl = buf.indexOf("\n")) {
        const line = buf.slice(0, nl);
        buf = buf.slice(nl + 1);
        await this.line(line);
        if (this.closed) return;
      }
    }
  }

  private async line(line: string): Promise<void> {
    const [what, f = "0", rest = ""] = line.split(" ", 3);
    const frame = Number(f);
    if (what === "ok") {
      this.frame = frame;
      this.progress();
    } else if (what === "save") {
      this.store(Uint8Array.from(atob(rest), (c) => c.charCodeAt(0)));
    } else if (what === "mismatch") {
      await this.caught(frame);
    } else if (what === "end") {
      await this.settled();
      this.finish(this.left);
    } else if (what === "error") {
      this.fail(`${f} ${rest}`.trim());
    }
  }

  private pending(): number {
    return (this.waiting ? 1 : 0) + (this.storing ? 1 : 0);
  }

  /** A save the shadow's copy wrote: stored if it's one to store, the newest when several wait. */
  private store(save: Uint8Array<ArrayBuffer>): void {
    if (this.closed || !storable(save, this.latest)) return;
    this.written++;
    this.latest = save;
    this.waiting = save;
    this.storing ??= this.storeAll();
  }

  /** Stores the newest waiting save, retrying what the server didn't take for now (a newer save replaces it). */
  private async storeAll(): Promise<void> {
    let tries = 0;
    let failing = 0;
    while (this.waiting && !this.finished) {
      const save = this.waiting;
      const r = await this.call("/save", { method: "PUT", body: save }).catch(() => null);
      if (r?.status === 409) this.fail("this Hero was opened elsewhere");
      else if (r && [400, 403, 404].includes(r.status))
        this.fail(`the server refused the save (${r.status})`);
      else if (!r?.ok) {
        failing ||= Date.now();
        if (Date.now() - failing > GIVE_UP_MS) {
          this.fail("the server hasn't taken the saves for minutes");
          break;
        }
        await Bun.sleep(RETRY_MS[Math.min(tries++, RETRY_MS.length - 1)] ?? 30_000);
        continue;
      }
      tries = 0;
      failing = 0;
      this.stored++;
      this.storedAt = Date.now();
      if (this.waiting === save) this.waiting = null;
      if (this.finished) break;
      this.send({ t: "progress", frame: this.frame, pending: this.waiting ? 1 : 0, got: this.got });
    }
    this.storing = null;
  }

  /** Every save taken so far is stored (or given up). */
  private async settled(): Promise<void> {
    while (this.storing) await this.storing;
  }

  /**
   * The game's memory differs from the shadow's at this frame. The saves the
   * shadow made before it are stored (they are its own), then the server
   * voids the lease, and only then is the page told. A difference before any
   * fingerprint ever agreed is a game the shadow can't follow (another
   * engine version), not a cheat.
   */
  private async caught(frame: number): Promise<void> {
    this.closed = true;
    this.proc?.kill();
    await this.settled();
    if (this.frame === 0) {
      this.send({ t: "error", message: "the server's copy doesn't run this version of the game" });
      return this.finish(`couldn't follow the game (differs at frame ${frame} before any check agreed)`);
    }
    const r = await this.call("/caught", { method: "POST" }, `&frame=${frame}`).catch(() => null);
    if (r?.ok) this.send({ t: "caught", frame });
    else
      this.send({
        t: "error",
        message: "the game stopped matching the server's copy, which couldn't tell the server",
      });
    this.finish(`caught at frame ${frame}${r?.ok ? "" : " (the server wasn't told)"}`);
  }

  /** The page runs another engine than this shadow: it's from an older (or newer) site, and reloads. */
  private outdated(): void {
    this.closed = true;
    this.send({ t: "outdated" });
    this.finish("the page runs another version of the game");
  }

  private fail(message: string): void {
    if (this.finished) return;
    this.closed = true;
    this.proc?.kill();
    this.send({ t: "error", message });
    this.finish(`failed: ${message}`);
  }

  /** Done (`why`): one line in the log, e.g. `solo hero=... ended after 2153 s, frame 129000, saves 3 written 3 stored (last 41 s ago): the page's socket closed (1001)`. */
  private finish(why: string): void {
    if (this.finished) return;
    this.finished = true;
    const s = (ms: number) => Math.round(ms / 1000);
    const last = this.storedAt ? ` (last ${s(Date.now() - this.storedAt)} s ago)` : "";
    (this.cfg.log ?? console.log)(
      `solo hero=${this.ticket.hero} player=${this.ticket.player} ended after ${s(Date.now() - this.began)} s, ` +
        `frame ${this.frame}, saves ${this.written} written ${this.stored} stored${last}: ${why}`,
    );
    this.closed = true;
    if (this.away) clearTimeout(this.away);
    rmSync(this.dir, { recursive: true, force: true });
    this.page?.close();
    this.page = null;
    this.done();
  }

  private call(what: string, init?: RequestInit, extra = ""): Promise<Response> {
    const url = `${this.cfg.api}${SHADOW_PATH}${what}?ticket=${encodeURIComponent(this.token)}${extra}`;
    return fetch(url, { ...init, headers: { [SHADOW_SECRET_HEADER]: this.cfg.secret } });
  }
}
