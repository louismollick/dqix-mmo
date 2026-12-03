import { DS_BIT } from "./input";
import type { Ram } from "./ram";

/** 1 while the title takes presses (its picture and menu; 0 in the logos and the opening movie), later when free to walk. */
const WALK = 0x02109da4;
/** RAM is garbage before the game clears it: nothing to go by in these first frames (engine/runtime/bootskip.c). */
const CLEARED = 120;
/** A is held this many frames out of every EVERY (the Visit bot's pace, engine/runtime/visit_bot.c). */
const PRESS = 4;
const EVERY = 24;
/** Frames the cover stays after the pick, while the title fades to black (it is black within 10). */
const FADE = 16;
/** The page takes the buttons back if the title never takes presses in this many frames (from power-on: about 760)... */
const NO_TITLE = 1800;
/** ...or isn't through in this many once it does (its menu: about 120; a quick save's messages and backup: about 550). */
const NO_PICK = 1200;

/** One frame of the skip: the buttons it presses, and whether the game is covered. */
export interface TitleStep {
  keys: number;
  cover: boolean;
}

/**
 * Presses through the game's own title for a Hero already picked on our list
 * or named in the URL: A from the start (the logos ignore it, it skips the
 * opening movie), until the title's menu takes it on its first line, which
 * is Continue with a save and Create a new adventure log on an empty card.
 * The menu's other lines (delete the log, Wi-Fi settings) are never the
 * player's to reach. A card with a quick save (autosave.c's) has no menu:
 * two messages ("Quick save log found...") and a backup written, then the
 * quick save loads; the same A presses go through them. Its presses are the
 * page's input like a player's, so the journal has them and the server's
 * copy runs the same.
 *
 * Measured natively: from power-on the title takes presses at frame 760 and
 * its menu the A at 882; from the logo the page holds the title on (6780),
 * at 6867 and 6990; with a quick save from power-on, at 759 and 1304. The
 * walk flag drops that frame: the game loading, or character creation,
 * which takes presses again 7 frames later.
 *
 * Call it once a frame, after the frame, with the engine's frame number: what
 * to press next frame, or null once it is over (the page's buttons again).
 * `cover`: the game is covered from the start (a Hero picked over the
 * running title); else from when the title takes presses (the logos show).
 * Either way until the title has faded out.
 */
export function titleSkip(cover: boolean): (read: Ram, frame: number) => TitleStep | null {
  let start = -1;
  /** The frame the title first took presses (-1: not yet). */
  let title = -1;
  /** The frame the menu took the A (-1: not yet). */
  let picked = -1;
  return (read, frame) => {
    if (start < 0) start = frame;
    if (picked < 0 && frame >= CLEARED) {
      if (read.u8(WALK) === 1) {
        if (title < 0) title = frame;
      } else if (title >= 0) picked = frame;
    }
    const covered = cover || title >= 0;
    if (picked >= 0) return frame - picked < FADE ? { keys: 0, cover: covered } : null;
    if (title < 0 ? frame - start >= NO_TITLE : frame - title >= NO_PICK) return null;
    return { keys: (frame - start) % EVERY < PRESS ? 1 << DS_BIT.a : 0, cover: covered };
  };
}
