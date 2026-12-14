import { DS_BIT } from "./input";
import { type Ram, WALK_FLAG as WALK } from "./ram";

// WALK: 1 while the title takes presses (its picture and menu; 0 in the logos and the opening movie), later when free to walk.
/** RAM is garbage before the game clears it: nothing to go by in these first frames (engine/runtime/bootskip.c). */
const CLEARED = 120;
/**
 * The title's opening movie starts at this frame, still black (it fades in from 1682,
 * its music from about 1700). Before it: the power-on logos (Nintendo's, Square Enix's,
 * Level-5's), over at 903, then the credits on black (three names, silent), the last
 * gone at 1652. The DS can't skip them, so the page runs them unpaced under black
 * (ui/GameView.tsx). Measured natively, with nothing pressed.
 */
export const MOVIE_AT = 1665;
/**
 * Where the title screen holds the game until a Hero is picked, when nothing
 * is pressed: on its logo, at the end of its opening movie (about two
 * minutes). Its menu reads the card at frame 7003, and a Hero's save can go
 * in only before that (ui/GameView.tsx).
 */
export const HOLD_AT = 6780;
/** A is held this many frames out of every EVERY (the Visit bot's pace, engine/runtime/visit_bot.c). */
const PRESS = 4;
const EVERY = 24;
/** Frames the cover stays at least after the pick, while the title fades to black (it is black within 10). */
const FADE = 16;
/** What the window shows (Enhanced; engine/runtime/layout.h): the field, or a two-page menu (character creation). */
const WORLD = 0;
const PAGES = 1;
/**
 * Frames the cover stays at most after the pick, waiting for the one the game lands in. Under the cover the
 * engine draws one frame in 30 and decides its layout only on those, so it lags: character creation's two
 * pages come about 70 frames after the pick, the field about 250 (unpaced, well under a second).
 */
const SETTLE = 600;
/** The page takes the buttons back if the title never takes presses in this many frames (from power-on: about 760)... */
const NO_TITLE = 1800;
/** ...or isn't through in this many once it does (its menu: about 120; a quick save's messages and backup: about 550). */
const NO_PICK = 1200;

/**
 * Presses through the game's own title for a Hero already picked on our list
 * or named in the URL, under black: A from the start (the logos ignore it, it
 * skips the opening movie), until the title's menu takes it on its first
 * line, which is Continue with a save and Create a new adventure log on an
 * empty card. The menu's other lines (delete the log, Wi-Fi settings) are
 * never the player's to reach. A card with a quick save (autosave.c's) has no
 * menu: two messages ("Quick save log found...") and a backup written, then
 * the quick save loads; the same A presses go through them. Its presses are
 * the page's input like a player's, so the journal has them and the server's
 * copy runs the same.
 *
 * Measured natively: from power-on the title takes presses at frame 760 and
 * its menu the A at 882; from the logo the page holds the title on (6780),
 * at 6867 and 6990; with a quick save from power-on, at 759 and 1304. The
 * walk flag drops that frame: the game loading, or character creation,
 * which takes presses again 7 frames later.
 *
 * The black stays until the window shows what the game lands in as it will
 * be played: character creation's two pages for a new Hero (`newHero`),
 * else the field. Enhanced keeps the title's layout (its movie's top screen
 * alone, or the logos' two) while the next screen fades in, so lifted then,
 * character creation would show its top page alone for a second before both
 * its pages (`mode`: the Enhanced layout's mode; null in Classic, which shows
 * the DS's own screens as they are).
 *
 * Call it once a frame, after the frame, with the engine's frame number: the
 * buttons to press next frame, or null once it is over (the page's buttons
 * again, and the black lifted).
 */
export function titleSkip(
  newHero: boolean,
): (read: Ram, frame: number, mode: number | null) => number | null {
  const lands = newHero ? PAGES : WORLD;
  let start = -1;
  /** The frame the title first took presses (-1: not yet). */
  let title = -1;
  /** The frame the menu took the A (-1: not yet). */
  let picked = -1;
  return (read, frame, mode) => {
    if (start < 0) start = frame;
    if (picked < 0 && frame >= CLEARED) {
      if (read.u8(WALK) === 1) {
        if (title < 0) title = frame;
      } else if (title >= 0) picked = frame;
    }
    if (picked >= 0) {
      const settled = mode === null || mode === lands;
      return frame - picked < FADE || (!settled && frame - picked < SETTLE) ? 0 : null;
    }
    if (title < 0 ? frame - start >= NO_TITLE : frame - title >= NO_PICK) return null;
    return (frame - start) % EVERY < PRESS ? 1 << DS_BIT.a : 0;
  };
}
