/**
 * One shadowed session: the server's own copy of one player's game
 * (docs/adr/0006-server-shadow.md). It starts from the Hero's save as the
 * server has it, runs the player's journal (engine/runtime/journal.c, from
 * the page's WebSocket) through the engine in shadow mode, stores each save
 * that copy writes, and if the two games' memory ever differs it tells the
 * server (the lease is void: nothing after the last stored save counts) and
 * the page.
 */
import { mkdirSync, rmSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { storable, withoutQuickSave } from "@dqix-mmo/protocol/save";
import {
  SHADOW_PATH,
  SHADOW_SECRET_HEADER,
  SHADOW_WIDE_CULL,
  type ShadowMessage,
  type ShadowStart,
  type Ticket,
} from "@dqix-mmo/protocol/shadow";

/** How far the page's clock may be from the server's (seconds): the game's day and timers run on it. */
const CLOCK_SLACK_S = 5 * 60;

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
}

export class Session {
  /** Checked up to this frame. */
  frame = 0;
  private proc: ReturnType<typeof Bun.spawn<"pipe", "pipe", "ignore">> | null = null;
  private early: Uint8Array[] = [];
  private latest: Uint8Array | null = null;
  private stores: Promise<void> = Promise.resolve();
  private pending = 0;
  private over = false;
  private finished = false;
  private readonly dir: string;

  constructor(
    readonly ticket: Ticket,
    private readonly token: string,
    private readonly cfg: SessionConfig,
    private readonly send: (m: ShadowMessage) => void,
    /** Called once when the session is done (the page's socket closes after it). */
    private readonly done: () => void,
  ) {
    this.dir = join(cfg.work, crypto.randomUUID());
  }

  /** The page's start: the save it played from, the clock; then the engine runs. */
  async start(s: ShadowStart, now = Date.now()): Promise<void> {
    const skew = Math.abs(s.rtc - (now / 1000 + s.utcOffset));
    if (Math.abs(s.utcOffset) > 14 * 3600 || skew > CLOCK_SLACK_S)
      return this.fail("the game's clock isn't the time now");
    const r = await this.call("/save");
    if (r.status === 409) return this.fail("this Hero was opened elsewhere");
    if (!r.ok && r.status !== 204) return this.fail(`the server answered ${r.status}`);
    const stored = r.status === 204 ? null : new Uint8Array(await r.arrayBuffer());
    this.latest = stored;
    mkdirSync(this.dir, { recursive: true });
    const card = join(this.dir, "game.sav");
    if (stored) writeFileSync(card, s.church ? withoutQuickSave(stored) : stored);
    if (this.over) return;
    this.proc = Bun.spawn([...this.cfg.engine, this.cfg.rom, this.cfg.extract, "0", "1", card], {
      cwd: this.dir,
      stdin: "pipe",
      stdout: "pipe",
      stderr: "ignore",
      env: {
        PATH: process.env.PATH ?? "",
        DQIX_SHADOW: "1",
        DQIX_JOURNAL_IN: "-",
        DQIX_NO_SETTINGS: "1",
        DQIX_RTC: String(s.rtc),
        DQIX_UTC_OFFSET: String(s.utcOffset),
        DQIX_WIDE_CULL: String(SHADOW_WIDE_CULL),
      },
    });
    for (const b of this.early.splice(0)) this.proc.stdin.write(b);
    this.proc.stdin.flush();
    void this.read(this.proc.stdout);
    void this.proc.exited.then((code) => {
      if (!this.over && code !== 0) this.fail(`the shadow stopped (${code})`);
    });
  }

  /** A piece of the journal from the page. */
  journal(bytes: Uint8Array): void {
    if (this.over) return;
    if (!this.proc) this.early.push(bytes);
    else {
      this.proc.stdin.write(bytes);
      this.proc.stdin.flush();
    }
  }

  /** The page left: the engine runs to the journal's end, stores the last save, and stops. */
  leave(): void {
    if (this.proc) void this.proc.stdin.end();
    else this.finish();
  }

  /** Stops it now (the Hero was opened elsewhere, the host shuts down). */
  stop(): void {
    this.over = true;
    this.proc?.kill();
    this.finish();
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
        if (this.over) return;
      }
    }
  }

  private async line(line: string): Promise<void> {
    const [what, f = "0", rest = ""] = line.split(" ", 3);
    const frame = Number(f);
    if (what === "ok") {
      this.frame = frame;
      this.send({ t: "progress", frame, pending: this.pending });
    } else if (what === "save") {
      this.store(Uint8Array.from(atob(rest), (c) => c.charCodeAt(0)));
    } else if (what === "mismatch") {
      await this.caught(frame);
    } else if (what === "end") {
      await this.stores;
      this.finish();
    } else if (what === "error") {
      this.fail(`${f} ${rest}`.trim());
    }
  }

  /** A save the shadow's copy wrote: stored in order, if it's one to store. */
  private store(save: Uint8Array<ArrayBuffer>): void {
    if (!storable(save, this.latest)) return;
    this.latest = save;
    this.pending++;
    this.stores = this.stores.then(async () => {
      if (this.over) return;
      const r = await this.call("/save", { method: "PUT", body: save }).catch(() => null);
      this.pending--;
      if (r?.status === 409) return this.fail("this Hero was opened elsewhere");
      if (!r?.ok) return this.fail("the server didn't take the save");
      this.send({ t: "progress", frame: this.frame, pending: this.pending });
    });
  }

  private async caught(frame: number): Promise<void> {
    this.over = true;
    this.proc?.kill();
    await this.stores;
    await this.call("/caught", { method: "POST" }, `&frame=${frame}`).catch(() => null);
    this.send({ t: "caught", frame });
    this.finish();
  }

  private fail(message: string): void {
    if (this.finished) return;
    this.over = true;
    this.proc?.kill();
    this.send({ t: "error", message });
    this.finish();
  }

  private finish(): void {
    if (this.finished) return;
    this.finished = true;
    this.over = true;
    rmSync(this.dir, { recursive: true, force: true });
    this.done();
  }

  private call(what: string, init?: RequestInit, extra = ""): Promise<Response> {
    const url = `${this.cfg.api}${SHADOW_PATH}${what}?ticket=${encodeURIComponent(this.token)}${extra}`;
    return fetch(url, { ...init, headers: { [SHADOW_SECRET_HEADER]: this.cfg.secret } });
  }
}
