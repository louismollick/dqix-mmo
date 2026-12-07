/**
 * What e2e scripts read from a page in dev (`vite`): window.__dqix, set by
 * GameView each frame, and window.__visit, set by VisitView. Typed here, so a
 * script reads them as they are instead of casting `window` to its own guess.
 */
import type { DqixModule } from "./engine/engine";
import { type GhostSlot, readGhosts } from "./game/ghosts";
import { heroesIn, heroSpotIn, readEngineHero } from "./game/hero";
import { type Ram, ram, ramOf } from "./game/ram";
import type { MapRoomClient } from "./net/map-room";
import type { ShadowSaver } from "./net/shadow";
import type { SocialClient } from "./net/social";
import type { VisitRoomClient } from "./visit/room";
import type { VisitRunner } from "./visit/runner";

export interface DqixHandle {
  module: DqixModule;
  /** The Hero's session (none on the title screen). */
  room: MapRoomClient | undefined;
  social: SocialClient | undefined;
  saver: ShadowSaver | undefined;
  /** The engine's Hero as it is, free to walk or not; null without one. */
  hero(): ReturnType<typeof readEngineHero>;
  /** The engine's Ghost table: the slots that are on. */
  ghosts(): GhostSlot[];
  /** The game's main RAM by DS address (names for addresses: game/ram.ts, passed in as page.evaluate's argument). */
  ram(): Ram;
}

export interface VisitHandle {
  runner: VisitRunner;
  room: VisitRoomClient;
  /** Where this PC's own console's Hero is (game/hero.ts heroesIn), in this page's copy of its RAM. */
  hero(): ReturnType<typeof heroesIn>["hero"];
  /** Its Map and place while free to walk, else null (game/hero.ts heroSpotIn). */
  spot(): ReturnType<typeof heroSpotIn>;
}

/** window.__visit (dev only). */
export function publishVisit(runner: VisitRunner, room: VisitRoomClient): void {
  window.__visit = {
    runner,
    room,
    hero: () => heroesIn(ramOf(runner.ram)).hero,
    spot: () => heroSpotIn(ramOf(runner.ram)),
  };
}

/** Frames FrameLog keeps (about 2 minutes at the DS's pace). */
export const FRAME_LOG = 8192;
/** Times FrameLog keeps per frame. */
export const FRAME_TIMES = 4;

/**
 * window.__dqixFrames (dev only): when each of the page's engine frames
 * started and ended its parts, for e2e/bench.ts. Frame n's 4 times
 * (performance.now(), at `times[(n % FRAME_LOG) * FRAME_TIMES]`): the engine
 * done with it (engine.ts webFrame called), the page's work on it done
 * (onFrame), the next frame due (the wait for the display over), back into
 * the engine. The engine's own time on frame n is its first time minus frame
 * n-1's last; the page's is the rest but the wait.
 */
export interface FrameLog {
  /** Frames logged so far: the newest is count - 1. */
  count: number;
  times: Float64Array;
  /** Pictures skipped so far (engine.ts frame skip: the frame after the one logged makes none). */
  skipped: number;
}

/** Lines keepConsole keeps at most. */
const CONSOLE_LINES = 2000;

/**
 * Starts window.__dqixConsole (dev only): the page's console info, warnings
 * and errors as lines ("[build] ..."), for e2e scripts that can't hear the
 * console (bench.ts on an iPhone, over WebDriver).
 */
export function keepConsole(): void {
  const lines: string[] = [];
  window.__dqixConsole = lines;
  const text = (x: unknown) => {
    if (typeof x === "string") return x;
    if (x instanceof Error) return x.message;
    try {
      return JSON.stringify(x);
    } catch {
      return String(x);
    }
  };
  for (const level of ["info", "warn", "error"] as const) {
    const was = console[level].bind(console);
    console[level] = (...args: unknown[]) => {
      if (lines.length < CONSOLE_LINES) lines.push(`${level}: ${args.map(text).join(" ")}`);
      was(...args);
    };
  }
}

/** Starts window.__dqixFrames (dev only): the engine logs each frame into it with logFrame. */
export function publishFrameLog(): FrameLog {
  const log = { count: 0, times: new Float64Array(FRAME_LOG * FRAME_TIMES), skipped: 0 };
  window.__dqixFrames = log;
  return log;
}

/** One frame's times (FrameLog says which), the last now; `skip`: the next frame makes no picture. */
export function logFrame(log: FrameLog, entered: number, paged: number, due: number, skip: boolean): void {
  if (skip) log.skipped++;
  const i = (log.count++ % FRAME_LOG) * FRAME_TIMES;
  log.times[i] = entered;
  log.times[i + 1] = paged;
  log.times[i + 2] = due;
  log.times[i + 3] = performance.now();
}

declare global {
  interface Window {
    __dqix?: DqixHandle;
    __visit?: VisitHandle;
    __dqixFrames?: FrameLog;
    /** The page's console lines (keepConsole). */
    __dqixConsole?: string[];
    /** Set by e2e scripts (player.ts): each report() the page makes (report.ts), in dev. */
    __dqixReport?: (kind: string, message: string) => void;
  }
}

/** window.__dqix for this frame (dev only). */
export function publishDqix(
  module: DqixModule,
  s: Pick<DqixHandle, "room" | "social" | "saver"> | null,
): void {
  window.__dqix = {
    module,
    room: s?.room,
    social: s?.social,
    saver: s?.saver,
    hero: () => readEngineHero(module),
    ghosts: () => readGhosts(module),
    ram: () => ram(module),
  };
}
