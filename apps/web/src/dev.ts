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

declare global {
  interface Window {
    __dqix?: DqixHandle;
    __visit?: VisitHandle;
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
