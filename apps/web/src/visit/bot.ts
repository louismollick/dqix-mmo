/**
 * The Visit bot's progress, as each console reports it (engine/runtime/
 * visit_bot.h, VisitBotState): the loading screen's text, and when the
 * players get the buttons.
 */
import { VISIT_WORDS } from "@dqix-mmo/protocol/visit";

/** BOT_* in visit_bot.h. */
export const BotPhase = {
  off: 0,
  title: 1,
  field: 2,
  pavo: 3,
  /** Host: the Rapportal is open. Guest: arrived in the Host's world. */
  waiting: 4,
  /** Everyone is here: the player has the buttons. */
  done: 5,
  /** Ending: going home (a Guest) or waiting for the Guests to go (the Host), then saving. */
  leaving: 6,
  /** Ended: back in its own world, saved. */
  home: 7,
  /** Asked to end: back in the Quester's Rest 1F, free, standing still (VISIT_GO_HOME_BIT). */
  ready: 8,
} as const;
export type BotPhase = (typeof BotPhase)[keyof typeof BotPhase];

export interface BotStatus {
  phase: BotPhase;
  /** Heroes in the Visit's party, as this console sees it. */
  party: number;
  /** Guest: times it asked Pavo to visit (the first bridge often fails). */
  tries: number;
  /** The console's frame when it last changed. */
  frame: number;
}

export const botStart = (): BotStatus => ({ phase: BotPhase.title, party: 0, tries: 0, frame: 0 });

/**
 * Every console's bot has finished starting: the Visit is ready to play (one
 * back in the Quester's Rest to end it still plays, one that left alone is
 * going home or home).
 */
export const allDone = (bots: readonly BotStatus[]) => bots.every((b) => b.phase >= BotPhase.done);

/** Every console is home and saved: the Visit can close. */
export const allHome = (bots: readonly BotStatus[]) => bots.every((b) => b.phase === BotPhase.home);

/** The input that ends a Visit (VISIT_LEAVE_BIT in visit_bot.h). */
export const LEAVE_BIT = VISIT_WORDS.leaveBit;
/** The input of a Guest leaving the Visit alone (VISIT_LEAVE_ALONE): the same ending, for its console only. */
export const LEAVE_ALONE = VISIT_WORDS.leaveAlone;

/**
 * The input a gone player's console gets on every PC (VISIT_GONE in
 * visit_bot.h): the go-home bit with a touch no player can make (y 255 is
 * off the screen). Its bot then plays it home by itself.
 */
export const GONE = VISIT_WORDS.gone;
/**
 * The same without the go-home bit (VISIT_GONE_STAY): a gone Host's console
 * until every Guest is back, so the Host goes last as always (runner.ts
 * fillGone). Its bot finishes battles and lines but stays where it is.
 */
export const GONE_STAY = VISIT_WORDS.goneStay;

/**
 * The loading screen's line while the Visit starts, or null once it's ready.
 * `you` is this PC's console; the others are named.
 */
export function startingText(
  names: readonly string[],
  bots: readonly BotStatus[],
  you: number,
): string | null {
  if (allDone(bots)) return null;
  const late = bots.flatMap((b, k) =>
    b.phase < BotPhase.waiting && k !== you ? [names[k] ?? `Player ${k + 1}`] : [],
  );
  if (late.length) return `Starting Visit: waiting for ${late.join(", ")}`;
  return (bots[you]?.phase ?? 0) < BotPhase.waiting
    ? "Starting Visit: arriving"
    : "Starting Visit: almost there";
}

/** The screen's line while the Visit ends. */
export function endingText(names: readonly string[], bots: readonly BotStatus[], you: number): string {
  const late = bots.flatMap((b, k) =>
    b.phase !== BotPhase.home && k !== you ? [names[k] ?? `Player ${k + 1}`] : [],
  );
  if ((bots[you]?.phase ?? 0) !== BotPhase.home) return "Ending Visit: saving";
  return late.length ? `Ending Visit: waiting for ${late.join(", ")}` : "Visit over";
}
