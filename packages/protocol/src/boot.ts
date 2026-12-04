/**
 * What a console's game must boot with for the server's copy of it to
 * compute the same game (docs/adr/0006-server-shadow.md): the clock, the wide
 * view it counts as in view, DQVC's week, the game's language and, on a
 * Visit, the input delay. The page and the shadow host both turn these into
 * the engine's environment here, so neither can leave one out, and nothing
 * else the page sets (a display, a language file, dev presses) can change one.
 */
import type { GameLanguage } from "./visit";

export interface ConsoleBoot {
  /** Local time as if it were UTC, in seconds, when the game booted (DQIX_RTC). */
  rtc: number;
  /** Seconds east of UTC (DQIX_UTC_OFFSET). */
  utcOffset: number;
  /** The wide side every copy counts as in view, drawn or not (DQIX_WIDE_CULL). */
  wideCull: number;
  /** DQVC's week (dqvc.ts). */
  dqvcWeek: number;
  language: GameLanguage;
  /** A Visit's input delay in frames (DQIX_DELAY); none solo. */
  delay?: number;
}

/** The engine's environment for these settings. */
export const bootEnv = (b: ConsoleBoot): Record<string, string> => ({
  DQIX_RTC: String(b.rtc),
  DQIX_UTC_OFFSET: String(b.utcOffset),
  DQIX_WIDE_CULL: String(b.wideCull),
  DQIX_DQVC_WEEK: String(b.dqvcWeek),
  DQIX_LANGUAGE: String(b.language),
  ...(b.delay !== undefined && { DQIX_DELAY: String(b.delay) }),
});

/** A console's whole environment: `local` (this host's own settings) under the boot settings, which always win. */
export function consoleEnv(
  boot: ConsoleBoot,
  local: Readonly<Record<string, string>>,
): Record<string, string> {
  const env = bootEnv(boot);
  for (const [k, v] of Object.entries(env))
    if (local[k] !== undefined && local[k] !== v)
      console.warn(`${k}=${local[k]} ignored: both copies of a console boot with ${v} (protocol boot.ts)`);
  return { ...local, ...env };
}

/** Console k of a Visit, from the room's start as every PC and the server's copy get it: its player's language. */
export const visitConsoleBoot = (
  start: {
    rtc: number;
    utcOffset: number;
    wideSide: number;
    dqvcWeek: number;
    delay: number;
    players: readonly { language: GameLanguage }[];
  },
  k: number,
): ConsoleBoot => ({
  rtc: start.rtc,
  utcOffset: start.utcOffset,
  wideCull: start.wideSide,
  dqvcWeek: start.dqvcWeek,
  language: start.players[k]?.language ?? 1,
  delay: start.delay,
});
