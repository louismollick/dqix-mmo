/**
 * The Visit bot's progress, as each console reports it (engine/runtime/
 * visit_bot.h, VisitBotState): the loading screen's text, and when the
 * players get the buttons.
 */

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
  leaving: 6,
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

/** Every console's bot has finished: the Visit is ready to play. */
export const allDone = (bots: readonly BotStatus[]) => bots.every((b) => b.phase === BotPhase.done);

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
