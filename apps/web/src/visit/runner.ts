/**
 * Runs a Visit on this PC: every player's console, one Worker each
 * (console-worker.ts), in lockstep through the air (air.ts), with the Visit
 * room (room.ts) as the wire to the other PCs.
 *
 *   - Other players' buttons arrive from the room; they go into their
 *     consoles' input rings.
 *   - This player's console takes the keyboard and mouse, is the one drawn
 *     (Enhanced: by itself, with WebGL2 on the page's canvas), and paces
 *     everything at the DS's 60 fps. Each frame it tells the page, which
 *     then sends its new buttons and, every 120 frames, every console's
 *     fingerprint to the room. The others draw no 3D (DQIX_NO3D).
 *   - Every console counts the same wide view as in view (the start's
 *     wideSide, DQIX_WIDE_CULL), drawn or not: what the game counts as in
 *     view is game state. This player's picture is never wider than that.
 *   - Only this player's own save is kept (onSave); the others' saves only
 *     ever live inside their hidden consoles.
 *   - Unless the player plays it themselves (dev: `bot: false`), the Visit
 *     bot (engine/runtime/visit_bot.c) starts the Visit in every console,
 *     from saves moved to the Quester's Rest, the Hero alone (protocol visit-save.ts). It needs no network,
 *     so everything runs as fast as this PC goes until every console's bot
 *     is done (onBots), then at the DS's pace.
 *   - Asking to end (askEnd()): the bot only knows the way home from the
 *     Quester's Rest 1F, so first every player goes back there. Each PC
 *     tells the others ("leaving"), and puts a spare input bit on its own
 *     console's buttons (CONTROL.goHome): once that player is free to walk
 *     (a battle, a line or a menu is theirs to finish), its bot warps it to
 *     the Quester's Rest 1F and stands it there ready. Every PC sees every
 *     console's bot (the Host's PC sets its bit last, once every Guest is
 *     ready); this player's buttons stop once theirs is ready, and once all
 *     are, the Host's PC ends it (end()).
 *   - Leaving alone (askLeave(), a Guest): this player's console goes back to
 *     the Quester's Rest 1F the same way, then it alone gets an end word of
 *     its own (LEAVE_ALONE), so its bot takes it home through Pavo and
 *     saves; then onEnded.
 *     The others play on: when its PC closes, the room says so ("gone",
 *     `left`) and every PC fills its console's buttons (fillGone), as for a
 *     PC gone, but without ending the Visit or sending its save.
 *   - Ending (end()): this player's console asks its bot to end the Visit
 *     with a spare input bit. Every PC sees that in its inputs and asks its
 *     own console too, so every Guest goes home through Pavo and every
 *     player, the Host included, saves there. Once every console is
 *     home (and this PC has sent what the others need), onEnded; at the
 *     latest after ENDING_LIMIT_MS, with the saves written so far (the
 *     page then tells a player who isn't home that their Visit wasn't saved).
 */

import { visitBoot, visitHostEnv, visitKept } from "@dqix-mmo/protocol/visit-save";
import { type DisplayMode, displayEnv } from "../display";
import type { GameBuild } from "../game/build";
import type { HudSource } from "../game/hud";
import { trackKeys } from "../game/input";
import type { LanguageSetup } from "../language";
import type { Screens } from "../ui/screens";
import { AIR_BYTES, Air, airLayout } from "./air";
import {
  allDone,
  allHome,
  BotPhase,
  type BotStatus,
  botStart,
  GONE,
  GONE_STAY,
  LEAVE_ALONE,
  LEAVE_BIT,
} from "./bot";
import { CONTROL, type ConsoleOut, type ConsoleStart, RAM_BYTES, SCREEN_BYTES } from "./console";
import { HUD_MIRROR_BYTES, readHudMirror } from "./hud-mirror";
import { fromBase64, type VisitRoomClient, type VisitStart } from "./room";

/** The DS's refresh rate. */
export const DS_FPS = 59.8261;
const FINGERPRINT_EVERY = 120; // frames, session.c's HASH_EVERY
const BATCH = 600; // frames of buttons per message at most (VISIT_LIMITS.inputBatch)
/** A console back for the end: in the Quester's Rest 1F ready, or (left alone, or ending) going home, or home. */
const BACK: readonly BotPhase[] = [BotPhase.ready, BotPhase.leaving, BotPhase.home];
// At most one message of buttons per this many ms (the room allows 150 a second).
// At 60 fps that is every frame; uncapped, several frames go together.
const SEND_EVERY_MS = 8;
/** A gone player's console's words go to the room (for the server's copy) this often, batched (ms). */
const FILL_EVERY_MS = 100;
/** After every console is home, how long this PC keeps running before closing. */
const ENDED_GRACE_MS = 3000;
/**
 * The longest an ending may take before the page closes anyway, with the
 * saves written so far. It takes 15-40 s (2-4 players, docs/spikes/visit-ending.md).
 */
const ENDING_LIMIT_MS = 120_000;
/** The longest the bots may take to start the Visit (20-40 s usually) before it is given up. */
const START_LIMIT_MS = 180_000;

export interface VisitOptions {
  start: VisitStart;
  room: VisitRoomClient;
  rom: Blob;
  build: GameBuild;
  /** The engine's wasm, compiled once for every console. */
  module: Promise<WebAssembly.Module>;
  screens: Screens;
  /** The canvas this player's console draws in Enhanced (it goes to its Worker), and the setting. */
  canvas: HTMLCanvasElement;
  display: DisplayMode;
  /** Frames per second for this player's console; 0 runs as fast as the lockstep allows (tests). */
  fps: number;
  /** The Visit bot starts the Visit (false: the players do it, dev). */
  bot: boolean;
  /** Extra environment for this player's console only (dev: DQIX_INPUT scripted presses). */
  env: Record<string, string>;
  /** This player's language (language.ts): a language file's environment and files go to their console only. */
  language: LanguageSetup;
  onSave: (save: Uint8Array<ArrayBuffer>) => void;
  /** Every console's bot, whenever one changes. */
  onBots: (bots: readonly BotStatus[]) => void;
  /** Asked to end, while players come back to the Quester's Rest 1F: the consoles not there yet. */
  onLeaving: (away: readonly number[]) => void;
  /** Someone asked to end the Visit to go on at once to Visit `next`, with one more player (askEnd's `next`). */
  onRestart: (next: string) => void;
  /** The Visit ended (end()) and every save is written: it can be closed. */
  onEnded: () => void;
  onLog: (k: number, line: string) => void;
  onError: (message: string) => void;
  /**
   * Each display frame once the Visit has started: this player's console's
   * HUD (what the engine tells it, its RAM), and whether it draws Enhanced
   * (else the page drew its screens, `screens`).
   */
  onHud: (hud: HudSource, enhanced: boolean) => void;
}

/** What tests read (window.__visit in dev). */
export interface VisitStats {
  frame: number;
  inputsSent: number;
  /** Every fingerprint sent, "<console> <frame> <hex>" (DQIX_HASHLOG's format). */
  fingerprints: string[];
  /** Every console's bot. */
  bots: BotStatus[];
  /** performance.now() when every bot was done (the Visit started), or null. */
  readyAt: number | null;
  /** performance.now() when this PC asked to end the Visit, and when every console was home, or null. */
  endingAt: number | null;
  /** performance.now() when this player asked to leave the Visit alone (askLeave), or null. */
  leavingAt: number | null;
  homeAt: number | null;
  /** performance.now() when it ended (onEnded), or null. */
  endedAt: number | null;
  /** This player's console draws Enhanced (with WebGL2, from its Worker); false: software, the page draws it. */
  enhanced: boolean;
  /** Its window's layout (web_gl.c dqix_gl_layout) once playing in Enhanced, else null (tests). */
  layout: number[] | null;
}

export class VisitRunner {
  readonly stats: VisitStats = {
    frame: 0,
    inputsSent: 0,
    fingerprints: [],
    bots: [],
    readyAt: null,
    endingAt: null,
    leavingAt: null,
    homeAt: null,
    endedAt: null,
    enhanced: false,
    layout: null,
  };
  private readonly workers: Worker[] = [];
  private readonly airBuffer = new SharedArrayBuffer(AIR_BYTES);
  private readonly control = new Int32Array(new SharedArrayBuffer(CONTROL.words * 4));
  private readonly screenBuffer = new SharedArrayBuffer(SCREEN_BYTES);
  /** This player's console's main RAM (0x02000000-0x023FFFFF), a few frames old at most. */
  readonly ram = new Uint8Array(new SharedArrayBuffer(RAM_BYTES));
  /** This player's console's HUD, each frame (hud-mirror.ts). */
  private readonly hudBuffer = new SharedArrayBuffer(HUD_MIRROR_BYTES);
  private air: Air | null = null;
  /** Other consoles' buttons not yet in their rings (before the air is known, or a full ring). */
  private readonly pending = new Map<number, { first: number; v: number[] }[]>();
  private nextFingerprint = FINGERPRINT_EVERY;
  private lastSend = 0;
  private sendTimer: ReturnType<typeof setTimeout> | null = null;
  private drawn = 0;
  private raf = 0;
  private readonly keys = trackKeys();
  /** End Visit was asked (askEnd), here or on another PC. */
  private asked = false;
  /** Gone players' consoles (their PC closed or stalled): the last frame of their own buttons. */
  private readonly gone = new Map<number, number>();
  /** Gone consoles whose players left the Visit home and saved: nothing to send or end for them. */
  private readonly left = new Set<number>();
  /** Consoles whose players chose to leave alone (LEAVE_ALONE in their buttons, the same on every PC). */
  private readonly alone = new Set<number>();
  /** Each Guest's first frame back in the Quester's Rest, going home or home (hostBackAt). */
  private readonly backAt = new Map<number, number>();
  /** The latest save of each other console here (kept()): a gone player's is sent once its console is home. */
  private readonly homeSaves = new Map<number, Uint8Array<ArrayBuffer>>();
  private readonly sentSaves = new Set<number>();
  /** Gone consoles' words filled here, not sent to the room yet (sendFills). */
  private readonly fills = new Map<number, { first: number; v: number[] }>();
  private fillTimer: ReturnType<typeof setTimeout> | null = null;
  /** Frames after the last Guest is back before a gone Host's console goes back too (far beyond any PC's lead). */
  private static readonly HOST_AFTER = 600;
  private startLimit: ReturnType<typeof setTimeout> | null = null;

  private constructor(private readonly o: VisitOptions) {}

  /**
   * Starts every console for the room's start message. Call it as soon as the
   * start arrives: from then on it takes the other PCs' buttons (they may
   * come before the consoles are up).
   */
  static start(o: VisitOptions): VisitRunner {
    const r = new VisitRunner(o);
    o.room.onInput = (k, first, v) => r.received(k, first, v);
    o.room.onLeaving = (_k, next) => r.leavingNews(next);
    o.room.onGone = (k, f, left) => r.goneNews(k, f, left);
    r.launch().catch((e: unknown) => o.onError(`Couldn't start the game: ${String(e)}`));
    addEventListener("blur", r.letGo);
    document.addEventListener("visibilitychange", r.letGo);
    return r;
  }

  stop() {
    if (this.sendTimer) clearTimeout(this.sendTimer);
    if (this.fillTimer) clearTimeout(this.fillTimer);
    if (this.startLimit) clearTimeout(this.startLimit);
    for (const w of this.workers) w.terminate();
    cancelAnimationFrame(this.raf);
    this.keys.dispose();
    removeEventListener("blur", this.letGo);
    document.removeEventListener("visibilitychange", this.letGo);
  }

  /**
   * Lets go of every button and stick when the page loses focus or is
   * hidden: draw() then stops writing (no animation frames in a hidden tab),
   * but the console keeps reading, so a held walk would go on in the Visit.
   */
  private readonly letGo = () => {
    for (const w of ["keys", "touch", "lx", "ly", "rx", "pointer"] as const)
      Atomics.store(this.control, CONTROL[w], 0);
    this.o.screens.release();
  };

  private async launch() {
    const { start, build } = this.o;
    const [rom, module] = await Promise.all([sharedCopy(this.o.rom), this.o.module]);
    const n = start.players.length;
    // dev, tests (e2e/visit.ts --hud): the Visit harness's scenario, on every console alike (visit_test.c)
    const test = Object.fromEntries(
      Object.entries(this.o.env).filter(([k]) => k.startsWith("DQIX_VISIT_TEST")),
    );
    this.stats.bots = start.players.map(() => botStart());
    if (!this.o.bot) this.ready();
    this.startLimit = setTimeout(() => {
      if (this.stats.readyAt !== null) return;
      const late = this.stats.bots.flatMap((b, k) =>
        b.phase === BotPhase.done ? [] : [start.players[k]?.name ?? `Player ${k + 1}`],
      );
      this.o.onError(
        `The Visit didn't start: ${late.join(", ")} didn't get there in time. Each player needs a save from after Pavo opens the Rapportal.`,
      );
    }, START_LIMIT_MS);
    for (let k = 0; k < n; k++) {
      const own = k === start.you;
      const canvas = own ? this.offscreen() : null;
      const w = new Worker(new URL("./console-worker.ts", import.meta.url), { type: "module" });
      w.onmessage = ({ data }: MessageEvent<ConsoleOut>) => this.fromConsole(k, data);
      w.onerror = (e) => this.o.onError(`Console ${k + 1} stopped: ${e.message}`);
      const raw = fromBase64(start.players[k]?.save ?? "");
      const save = this.o.bot ? visitBoot(raw, k, n) : raw;
      w.postMessage(
        {
          k,
          n,
          mine: start.you,
          glueUrl: build.glueUrl,
          module,
          air: this.airBuffer,
          rom,
          extract: build.extract,
          fonts: own ? build.fonts : new Map(), // (hidden consoles draw no text)
          files: own ? this.o.language.files : new Map(),
          save,
          env: {
            DQIX_SESSION: `web:${k}:${n}:${start.you}`,
            DQIX_RTC: String(start.rtc),
            DQIX_UTC_OFFSET: String(start.utcOffset),
            DQIX_DELAY: String(start.delay),
            ...(this.o.bot && {
              DQIX_VISIT_BOT: "1",
              ...visitHostEnv(fromBase64(start.players[0]?.save ?? ""), n, start.meet),
            }),
            ...(own
              ? { ...displayEnv(canvas ? this.o.display : "classic"), ...this.o.language.env, ...this.o.env }
              : { DQIX_GL: "0", DQIX_NO3D: "1", ...test }),
            // last, so nothing above can change them: the room's side and DQVC week, the same on every PC,
            // and this console's language as its player's page joined with it (the game's memory differs by language)
            DQIX_WIDE_CULL: String(start.wideSide),
            DQIX_DQVC_WEEK: String(start.dqvcWeek),
            DQIX_LANGUAGE: String(start.players[k]?.language ?? 1),
          },
          screen: own ? this.screenBuffer : null,
          control: own ? this.control.buffer : null,
          ram: own ? this.ram.buffer : null,
          hud: own ? this.hudBuffer : null,
          fps: this.o.fps,
          canvas,
        } satisfies ConsoleStart,
        canvas ? [canvas] : [],
      );
      this.workers.push(w);
    }
    this.raf = requestAnimationFrame(() => this.draw());
  }

  /**
   * The canvas for this player's console to draw Enhanced in, handed to its
   * Worker for good (one Visit per page); null for Classic, or when the
   * browser can't (no OffscreenCanvas): the console then draws in software.
   */
  private offscreen(): OffscreenCanvas | null {
    const c = this.o.canvas;
    if (this.o.display !== "enhanced" || !("transferControlToOffscreen" in c)) return null;
    try {
      return c.transferControlToOffscreen();
    } catch (e) {
      console.warn(`No OffscreenCanvas (${String(e)}): this console draws in software`);
      return null;
    }
  }

  private fromConsole(k: number, m: ConsoleOut) {
    switch (m.t) {
      case "layout":
        this.air = new Air(this.airBuffer, airLayout(m.layout));
        return this.flushPending();
      case "frame":
        this.stats.frame = m.frame;
        return this.pump(m.frame);
      case "save":
        if (k === this.o.start.you) return this.o.onSave(this.o.bot ? this.kept(m.save) : m.save);
        // another console: kept in case its player's PC is gone (sendGoneSaves, once it's home)
        if (this.o.bot) this.homeSaves.set(k, this.kept(m.save, k));
        return;
      case "log":
        return this.o.onLog(k, m.line);
      case "bot": {
        const { phase, party, tries, frame } = m;
        this.stats.bots = this.stats.bots.map((b, i) => (i === k ? { phase, party, tries, frame } : b));
        if (k > 0 && BACK.includes(phase) && !this.backAt.has(k)) this.backAt.set(k, frame);
        this.o.onBots(this.stats.bots);
        if (phase === BotPhase.home) this.sendGoneSaves(); // (its home save came just before, console-worker.ts)
        if (allDone(this.stats.bots)) this.ready();
        this.checkLeaving();
        this.checkAlone();
        if (allHome(this.stats.bots) && this.stats.homeAt === null) {
          this.stats.homeAt = performance.now();
          setTimeout(() => this.ended(), ENDED_GRACE_MS); // the others may still need this PC's last buttons
        }
        return;
      }
      case "exit":
        return this.o.onLog(k, `stopped at frame ${m.frame}`);
    }
  }

  /** The save console k's player keeps after the Visit (protocol visit-save.ts visitKept). */
  private kept(save: Uint8Array, k = this.o.start.you): Uint8Array<ArrayBuffer> {
    return visitKept(save, fromBase64(this.o.start.players[k]?.save ?? ""), k);
  }

  /**
   * End Visit: asks every player back to the Quester's Rest 1F (see the top).
   * Once the Visit has started; only once.
   */
  askEnd(next: string | null = null) {
    if (next) this.o.onRestart(next);
    if (this.stats.readyAt === null) return;
    // (an end already on its way: the others still need to hear where to go on to)
    if (this.asked) return void (next && this.o.room.sendLeaving(next));
    this.asked = true;
    this.o.room.sendLeaving(next);
    this.checkLeaving();
  }

  /**
   * This Guest leaves the Visit alone (see the top); the others play on.
   * Once the Visit has started, not once it is ending; only once.
   */
  askLeave() {
    const { stats } = this;
    if (
      stats.readyAt === null ||
      stats.endingAt !== null ||
      stats.leavingAt !== null ||
      this.o.start.you === 0
    )
      return;
    stats.leavingAt = performance.now();
    Atomics.store(this.control, CONTROL.goHome, 1);
    this.checkAlone();
  }

  /** Leaving alone, on each bot news: once this console stands ready it goes home; once it is home, onEnded. */
  private checkAlone() {
    if (this.stats.leavingAt === null || this.stats.endedAt !== null) return;
    const phase = this.stats.bots[this.o.start.you]?.phase;
    if (phase === BotPhase.ready && !Atomics.load(this.control, CONTROL.leave)) {
      Atomics.store(this.control, CONTROL.leave, 2);
      setTimeout(() => this.ended(), ENDING_LIMIT_MS);
    }
    if (phase === BotPhase.home) this.ended();
  }

  /** Another PC's player asked to end (`next`: to go on to that Visit). */
  private leavingNews(next: string | null) {
    if (next) this.o.onRestart(next);
    // Too early (this PC's bots are still starting the Visit): look again in a second, so it isn't lost.
    if (this.stats.readyAt === null) {
      setTimeout(() => this.leavingNews(null), 1000);
      return;
    }
    this.askEnd();
  }

  /**
   * Console k's PC is gone, its own buttons stop after frame f: from then on
   * every PC gives that console the same buttons (fillGone), so its bot plays
   * it home and the Visit goes on to its end. `left`: its player left the
   * Visit, home and saved: the others play on.
   */
  private goneNews(k: number, f: number, left = false) {
    this.gone.set(k, f);
    if (left) this.left.add(k);
    this.fillGone();
    this.checkLeaving(); // (an end waiting for everyone: this one may have been the last one away)
    if (left) return;
    this.sendGoneSaves();
    // A player leaving alone, gone before they were saved: their bot takes them home, and the others play on.
    if (this.alone.has(k)) return;
    // Its save is made at home: the Visit ends now, as any ending (its player can reload once it's stored).
    this.askEnd();
  }

  /**
   * Gone players' saves made at home on this PC (once each). Every PC still
   * here sends the same bytes; the room stores the first.
   */
  private sendGoneSaves() {
    for (const [k, save] of this.homeSaves)
      if (
        this.gone.has(k) &&
        !this.left.has(k) &&
        this.stats.bots[k]?.phase === BotPhase.home &&
        !this.sentSaves.has(k)
      ) {
        this.sentSaves.add(k);
        this.o.room.sendSave(k, save);
      }
  }

  /**
   * The frame from which a gone Host's console gets GONE (goes back): once
   * every Guest's bot is back (the frame each first was, kept: the same on
   * every PC, whatever news came since) plus HOST_AFTER, so every PC knows it
   * before writing that frame; until then GONE_STAY. Infinity while a Guest
   * is still away.
   */
  private hostBackAt(): number {
    const n = this.o.start.players.length;
    if (this.backAt.size < n - 1) return Number.POSITIVE_INFINITY;
    return Math.max(0, ...this.backAt.values()) + VisitRunner.HOST_AFTER;
  }

  /** The lowest console whose PC is still here: it ends the Visit. */
  private lowestHere(): number {
    return this.o.start.players.findIndex((_, k) => !this.gone.has(k));
  }

  /**
   * A gone console's buttons for frame n, the same on every PC: GONE, or the
   * end's LEAVE word when the lowest console still there at n has it. Written
   * once that console's frame n is known here, after the gone PC's own
   * buttons (up to its last frame) are all in; and sent to the room, for the
   * server's copy of the Visit (sendFills).
   */
  private fillGone() {
    const air = this.air;
    if (!air) return;
    for (const [k, last] of this.gone) {
      if (this.pending.get(k)?.length) continue; // its own buttons first
      for (;;) {
        const n = air.inputCount(k);
        if (n <= last) break; // (they come with the room's messages before "gone")
        const from = this.o.start.players.findIndex(
          (_, j) => (this.gone.get(j) ?? Number.POSITIVE_INFINITY) >= n,
        );
        if (from < 0 || air.inputCount(from) <= n) break;
        const w = air.readInputs(from, n, n + 1)[0] ?? 0;
        const word = w === LEAVE_BIT ? LEAVE_BIT : k === 0 && n < this.hostBackAt() ? GONE_STAY : GONE;
        if (air.writeInputs(k, n, [word]) < 1) break; // ring full: the console uses them up first
        const q = this.fills.get(k);
        if (q && q.first + q.v.length === n) q.v.push(word);
        else this.fills.set(k, { first: n, v: [word] });
        this.fillTimer ??= setTimeout(() => this.sendFills(), FILL_EVERY_MS);
      }
    }
  }

  /** The words filled for gone consoles, to the room: the server's copy plays them home with the first PC's. */
  private sendFills() {
    this.fillTimer = null;
    for (const [k, { first, v }] of this.fills)
      for (let i = 0; i < v.length; i += BATCH) this.o.room.sendFill(k, first + i, v.slice(i, i + BATCH));
    this.fills.clear();
  }

  /**
   * While asked to end, on each bot news: this player's console goes back
   * (CONTROL.goHome; the Host's only once every Guest is back, so no Guest
   * is left in a battle on the Host's map); once every console stands ready
   * (every console's bot, the same on every PC; one that left alone is
   * going home or home), the Host's PC ends it. This player's buttons stop
   * once theirs is ready.
   */
  private checkLeaving() {
    if (!this.asked || this.stats.endingAt !== null) return;
    const bots = this.stats.bots;
    const away = bots.flatMap((b, k) => (BACK.includes(b.phase) ? [] : [k]));
    const you = this.o.start.you;
    if (you !== 0 || away.every((k) => k === 0)) Atomics.store(this.control, CONTROL.goHome, 1);
    if (!away.length) {
      if (you === this.lowestHere()) this.end(); // one PC ends it (the Host's, unless gone); the others see it in its buttons
    } else this.o.onLeaving(away);
  }

  /** The Visit has started: this player's console keeps the DS's pace (until it ends). */
  private ready() {
    if (this.stats.readyAt !== null) return; // (once: the ending plays unpaced)
    this.stats.readyAt = performance.now();
    this.o.room.sendReady();
    Atomics.store(this.control, CONTROL.paced, 1);
  }

  /** This player's console has ended the Visit: home, its save written. */
  get home(): boolean {
    return this.stats.bots[this.o.start.you]?.phase === BotPhase.home;
  }

  /** The Visit is over for this player (once): onEnded. Also when another PC closed first, once this one is home. */
  ended() {
    if (this.stats.endedAt !== null) return;
    this.stats.endedAt = performance.now();
    this.o.onEnded();
  }

  /** Ends the Visit for everyone (only once it has started). */
  end() {
    if (this.stats.endingAt !== null) return;
    this.stats.endingAt = performance.now();
    setTimeout(() => this.ended(), ENDING_LIMIT_MS);
    Atomics.store(this.control, CONTROL.leave, 1);
    Atomics.store(this.control, CONTROL.paced, 0); // the bots play it out behind the screen, as fast as they go
  }

  /** Buttons from another PC, for its console k. */
  private received(k: number, first: number, v: number[]) {
    if (v.includes(LEAVE_BIT)) this.end(); // someone ended the Visit
    if (v.includes(LEAVE_ALONE)) this.alone.add(k); // (its own word: never filled in for a gone console)
    const q = this.pending.get(k) ?? [];
    q.push({ first, v });
    this.pending.set(k, q);
    this.flushPending();
  }

  private flushPending() {
    const air = this.air;
    if (!air) return;
    for (const [k, q] of this.pending) {
      while (q.length) {
        const b = q[0];
        if (!b) break;
        const took = air.writeInputs(k, b.first, b.v);
        if (took < b.v.length) {
          q[0] = { first: b.first + took, v: b.v.slice(took) };
          break; // ring full: the console uses them up first
        }
        q.shift();
      }
    }
    this.fillGone(); // (any console's buttons can be the ones a gone console's wait for)
  }

  /** After each frame of this player's console: send its new buttons and the fingerprints. */
  private pump(frame: number) {
    const air = this.air;
    if (!air) return;
    this.flushPending();
    this.sendInputs(air);
    for (;;) {
      const f = this.nextFingerprint;
      const h = this.o.start.players.map((_, k) => air.hash(k, f));
      if (h.every((x): x is string => x !== null)) {
        this.o.room.sendFingerprints(f, h);
        this.stats.fingerprints.push(...h.map((x, k) => `${k} ${f} ${x}`));
      } else if (frame - f < 3000) break; // not there yet; much older ones are gone from the ring
      this.nextFingerprint += FINGERPRINT_EVERY;
    }
  }

  /** Sends this console's new buttons, or soon if a message just went out. */
  private sendInputs(air: Air) {
    const wait = this.lastSend + SEND_EVERY_MS - performance.now();
    if (wait > 0) {
      this.sendTimer ??= setTimeout(() => {
        this.sendTimer = null;
        this.sendInputs(air);
      }, wait);
      return;
    }
    const mine = this.o.start.you;
    const have = air.inputCount(mine);
    while (this.stats.inputsSent < have) {
      const from = this.stats.inputsSent;
      const to = Math.min(have, from + BATCH);
      this.o.room.sendInputs(from, air.readInputs(mine, from, to));
      this.stats.inputsSent = to;
      this.lastSend = performance.now();
    }
  }

  /** Each display frame: draw this player's console when it has a new picture, and pass on the keys and the canvas's size. */
  private draw() {
    const frame = Atomics.load(new Uint32Array(this.screenBuffer, 0, 1), 0);
    const enhanced = Atomics.load(this.control, CONTROL.enhanced) === 1;
    this.stats.enhanced = enhanced;
    if (enhanced) this.o.screens.clear();
    else if (frame !== this.drawn) {
      this.drawn = frame;
      this.o.screens.draw(new Uint32Array(this.screenBuffer, 4, 256 * 384));
    }
    const c = this.o.canvas;
    Atomics.store(this.control, CONTROL.w, Math.round(c.clientWidth * devicePixelRatio));
    Atomics.store(this.control, CONTROL.h, Math.round(c.clientHeight * devicePixelRatio));
    // Behind the loading screen (starting or ending) the bot has the buttons: the player waits.
    // So does a player back in the Quester's Rest for the end, until the others are.
    const phase = this.stats.bots[this.o.start.you]?.phase;
    const playing =
      this.stats.readyAt !== null &&
      this.stats.endingAt === null &&
      phase !== BotPhase.ready &&
      phase !== BotPhase.leaving &&
      phase !== BotPhase.home;
    const touch = playing ? this.o.screens.touch : null;
    const pointer = playing ? this.o.screens.pointer : null;
    const { keys, sticks } = this.keys.read();
    Atomics.store(this.control, CONTROL.keys, playing ? keys : 0);
    Atomics.store(this.control, CONTROL.touch, touch ? 1 : 0);
    Atomics.store(this.control, CONTROL.x, touch?.x ?? 0);
    Atomics.store(this.control, CONTROL.y, touch?.y ?? 0);
    Atomics.store(this.control, CONTROL.lx, playing ? sticks.lx : 0);
    Atomics.store(this.control, CONTROL.ly, playing ? sticks.ly : 0);
    Atomics.store(this.control, CONTROL.rx, playing ? sticks.rx : 0);
    Atomics.store(this.control, CONTROL.pointer, pointer ? 1 : 0);
    Atomics.store(this.control, CONTROL.px, Math.round(pointer?.x ?? 0));
    Atomics.store(this.control, CONTROL.py, Math.round(pointer?.y ?? 0));
    if (this.stats.readyAt !== null && this.stats.endingAt === null) {
      const screen = new Uint32Array(this.screenBuffer, 4, 256 * 384);
      const hud = readHudMirror(this.hudBuffer, screen, this.ram, this.stats.frame); // (the console's frame: the HUD reads RAM every 10th)
      this.stats.layout = hud.layout ? [...hud.layout] : null;
      this.o.onHud(hud, enhanced);
    }
    this.raf = requestAnimationFrame(() => this.draw());
  }
}

/** The ROM in shared memory, read straight from storage: every console reads this one copy. */
async function sharedCopy(rom: Blob): Promise<Uint8Array<SharedArrayBuffer>> {
  const out = new Uint8Array(new SharedArrayBuffer(rom.size));
  let at = 0;
  for await (const chunk of rom.stream()) {
    out.set(chunk, at);
    at += chunk.length;
  }
  return out;
}
