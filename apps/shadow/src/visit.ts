/**
 * The server's copy of a Visit (docs/adr/0006-server-shadow.md): every
 * console of it in one engine process (engine/runtime/session.c,
 * DQIX_SESSION=shadow:N, no picture or sound), booted from each player's
 * save as the server has it, the way every PC boots it (protocol
 * visit-save.ts), with every console's buttons as the Visit room relays
 * them. It sends the room every console's fingerprints (the room compares
 * each PC's with them) and, once a console is home at the Visit's end,
 * stores what its player keeps (visitKept) with that player's ticket, as a
 * solo session stores its saves. A player whose lease is void by then
 * (caught, or opened elsewhere) gets nothing stored.
 */
import { mkdirSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import { storable } from "@dqix-mmo/protocol/save";
import {
  SHADOW_PATH,
  SHADOW_SECRET_HEADER,
  type ShadowVisitOut,
  type ShadowVisitStart,
} from "@dqix-mmo/protocol/shadow";
import { visitBoot, visitHostEnv, visitKept } from "@dqix-mmo/protocol/visit-save";
import { clockOk, RETRY_MS, type SessionConfig, weekOk } from "./session";

/** How long a player's save may fail to store before it is given up (ms). */
const GIVE_UP_MS = 2 * 60 * 1000;
/** How long the consoles may still run once the Visit is over (its last buttons), before they are stopped. */
const END_MS = 5 * 60 * 1000;

const fromBase64 = (s: string) => new Uint8Array(Buffer.from(s, "base64"));

export class VisitShadow {
  /** Consoles: what the Visit costs the host (one share each). */
  readonly n: number;
  private proc: ReturnType<typeof Bun.spawn<"pipe", "ignore", "pipe">> | null = null;
  private readonly dir: string;
  /** Each console's save as the Visit started (what its player had). */
  private readonly starts: Uint8Array[];
  /** Fingerprints by frame, until every console's is in. */
  private readonly fps = new Map<number, (string | undefined)[]>();
  private readonly home = new Set<number>();
  private readonly storing: Promise<void>[] = [];
  private ended = false;
  private finished = false;

  constructor(
    private readonly s: ShadowVisitStart,
    private readonly cfg: SessionConfig,
    private readonly send: (m: ShadowVisitOut) => void,
    /** Called once when it is done (the room's socket closes after it). */
    private readonly done: () => void,
  ) {
    this.n = s.players.length;
    this.starts = s.players.map((p) => fromBase64(p.save));
    this.dir = join(cfg.work, crypto.randomUUID());
  }

  /** Runs the consoles, unless the Visit can't be checked (another engine, the clock). */
  start(now = Date.now()) {
    const other = this.s.players.findIndex((p) => p.engine !== this.cfg.version);
    if (other >= 0)
      return this.fail(`player ${other + 1}'s game runs another version than the server's copy`);
    if (!clockOk(this.s.rtc, this.s.utcOffset, now)) return this.fail("the Visit's clock isn't the time now");
    if (!weekOk(this.s.dqvcWeek, now)) return this.fail("the Visit's DQVC week isn't this week");
    try {
      mkdirSync(join(this.dir, "session"), { recursive: true });
      const env: Record<string, string> = {
        PATH: process.env.PATH ?? "",
        DQIX_SHADOW: "1",
        DQIX_SESSION: `shadow:${this.n}`,
        DQIX_DELAY: String(this.s.delay),
        DQIX_NO_SETTINGS: "1",
        DQIX_RTC: String(this.s.rtc),
        DQIX_UTC_OFFSET: String(this.s.utcOffset),
        DQIX_WIDE_CULL: String(this.s.wideSide),
        DQIX_DQVC_WEEK: String(this.s.dqvcWeek), // (as every PC's consoles: runner.ts)
        DQIX_VISIT_BOT: "1",
        ...visitHostEnv(this.starts[0] ?? new Uint8Array(), this.n, this.s.meet),
        DQIX_HASHLOG: "1", // "hash k F H" lines: every console's fingerprints
        DQIX_BOTLOG: "1", // "bot cK fF: home and saved": its save is written
        // each console in its player's language, as on every PC: console 0 is the process's own, the others session.c's
        DQIX_LANGUAGE: String(this.s.players[0]?.language ?? 1),
      };
      for (const [k, p] of this.s.players.entries()) if (k) env[`DQIX_LANGUAGE_${k}`] = String(p.language);
      for (const [k, start] of this.starts.entries()) {
        const card = k ? `start${k}.sav` : "game.sav";
        writeFileSync(join(this.dir, card), visitBoot(start, k, this.n));
        if (k) env[`DQIX_SAVE_${k}`] = join(this.dir, card);
      }
      this.proc = Bun.spawn([...this.cfg.engine, this.cfg.rom, this.cfg.extract, "0", "1", "game.sav"], {
        cwd: this.dir,
        env,
        stdin: "pipe",
        stdout: "ignore",
        stderr: "pipe",
      });
      const reading = this.read(this.proc.stderr);
      void this.proc.exited.then(async (code) => {
        if (code !== 0 && !this.finished && !this.ended)
          this.send({ t: "error", message: `the server's copy stopped (${code})` });
        await reading; // (its last lines: a console home just before the end)
        await Promise.all(this.storing);
        this.finish();
      });
    } catch (e) {
      this.fail(`couldn't start: ${e instanceof Error ? e.message : String(e)}`);
    }
  }

  /** Console k's words for frames f, f+1, ... (session.c relay_thread's record). */
  input(k: number, f: number, v: number[]): void {
    if (!this.proc || this.ended) return;
    const b = Buffer.alloc(7 + 4 * v.length);
    b.writeUInt8(k, 0);
    b.writeUInt32LE(f, 1);
    b.writeUInt16LE(v.length, 5);
    for (const [i, x] of v.entries()) b.writeUInt32LE(x, 7 + 4 * i);
    this.proc.stdin.write(b);
    this.proc.stdin.flush();
  }

  /** No more buttons: every console runs to its last frame, the saves of those home are stored, then done. */
  end(): void {
    if (this.ended) return;
    this.ended = true;
    if (!this.proc) {
      this.finish();
      return;
    }
    void this.proc.stdin.end();
    setTimeout(() => this.proc?.kill(), END_MS).unref(); // (a console that never gets to its end)
  }

  /** Stops it now (the host shuts down). */
  stop(): void {
    this.ended = true;
    this.proc?.kill();
    this.finish();
  }

  private async read(stderr: ReadableStream<Uint8Array>): Promise<void> {
    const decoder = new TextDecoder();
    let buf = "";
    for await (const chunk of stderr) {
      buf += decoder.decode(chunk, { stream: true });
      for (let nl = buf.indexOf("\n"); nl >= 0; nl = buf.indexOf("\n")) {
        this.line(buf.slice(0, nl));
        buf = buf.slice(nl + 1);
      }
    }
  }

  private line(line: string): void {
    const h = /^hash (\d) (\d+) ([0-9a-f]{16})$/.exec(line);
    if (h) {
      const f = Number(h[2]);
      const got = this.fps.get(f) ?? Array.from({ length: this.n }, (): string | undefined => undefined);
      got[Number(h[1])] = h[3];
      if (got.every((x): x is string => x !== undefined)) {
        this.fps.delete(f);
        this.send({ t: "fp", f, h: got });
      } else this.fps.set(f, got);
      return;
    }
    const home = /^bot c(\d) f\d+: home and saved$/.exec(line);
    if (home) {
      const k = Number(home[1]);
      if (k < this.n && !this.home.has(k)) {
        this.home.add(k);
        this.send({ t: "home", k });
        this.storing.push(this.store(k));
      }
    }
  }

  /** Console k is home: its card holds the Visit's last save; its player keeps what visitKept makes of it. */
  private async store(k: number): Promise<void> {
    const start = this.starts[k];
    const player = this.s.players[k];
    if (!start || !player) return;
    let save: Uint8Array<ArrayBuffer>;
    try {
      const card = readFileSync(join(this.dir, k ? `session/console${k + 1}.sav` : "game.sav"));
      save = visitKept(card, start, k);
    } catch (e) {
      return this.send({ t: "saved", k, error: `no save (${e instanceof Error ? e.message : String(e)})` });
    }
    if (!storable(save, null))
      return this.send({ t: "saved", k, error: "the game's save isn't one to store" });
    const url = `${this.cfg.api}${SHADOW_PATH}/save?ticket=${encodeURIComponent(player.ticket)}`;
    const since = Date.now();
    for (let tries = 0; ; tries++) {
      const r = await fetch(url, {
        method: "PUT",
        body: save,
        headers: { [SHADOW_SECRET_HEADER]: this.cfg.secret },
      }).catch(() => null);
      if (r?.ok) return this.send({ t: "saved", k });
      if (r?.status === 409)
        return this.send({ t: "saved", k, error: "the Hero was opened elsewhere, or caught" });
      if (r && [400, 403, 404].includes(r.status))
        return this.send({ t: "saved", k, error: `the server refused the save (${r.status})` });
      if (Date.now() - since > GIVE_UP_MS)
        return this.send({ t: "saved", k, error: "the server hasn't taken the save for minutes" });
      await Bun.sleep(RETRY_MS[Math.min(tries, RETRY_MS.length - 1)] ?? 30_000);
    }
  }

  private fail(message: string): void {
    this.send({ t: "error", message });
    this.stop();
  }

  private finish(): void {
    if (this.finished) return;
    this.finished = true;
    rmSync(this.dir, { recursive: true, force: true });
    this.done();
  }
}
