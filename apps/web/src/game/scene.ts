import type { EngineHud } from "./hud";
import { DS_BIT } from "./input";

/**
 * The engine draws one frame in this many while a scene is skipped (engine
 * dqix_set_unseen): the rest run as the server's copy runs them, with no
 * picture or sound. The drawn ones show the scene going by and keep the HUD's
 * reading of the screen (black, letterboxed) up to date.
 */
export const DRAW_EVERY = 30;
/** A is held this many frames out of every EVERY, through the scene's lines. */
const PRESS = 4;
const EVERY = 8;
/** The player is back in control once the Hero is free, and the screen in view on this many drawn frames in a row. */
const IN_VIEW = 2;
/** A scene that never hands control back: stopped anyway after this many frames (15 minutes of the game's time). */
const MAX = 60 * 60 * 15;

/** What a frame of the game says about scenes: the HUD's flags, and whether the Hero is free to walk. */
export interface SceneFrame {
  hud: Pick<EngineHud, "topBlank" | "scene" | "battle" | "nameKeys" | "menuPage">;
  free: boolean;
}

/** What the player plays themselves: a battle (its flag stays up in the fades after one, the Hero free again), a menu, the name. */
const theirs = ({ hud, free }: SceneFrame) => (hud.battle && !free) || hud.nameKeys || hud.menuPage;

/** A scene shows: the Hero isn't free, the top screen black or letterboxed (not a talk or a menu), nothing the player plays. */
export const inScene = (f: SceneFrame) => !f.free && (f.hud.scene || f.hud.topBlank) && !theirs(f);

/**
 * Skips one scene: presses A through its lines, until the player is back in
 * control (the Hero free and in view), a battle, a menu or the name's
 * keyboard. Its presses are the page's input like a player's, so the journal
 * has them and the server's copy runs the same.
 *
 * Call it once a frame, after the frame, with the engine's frame number and
 * whether that frame was drawn: what to press next frame, or null once the
 * skip is over (the player's buttons again).
 */
export function sceneSkip(): (f: SceneFrame, frame: number, drawn: boolean) => number | null {
  let start = -1;
  let inView = 0;
  return (f, frame, drawn) => {
    if (start < 0) start = frame;
    if (!f.free) inView = 0;
    else if (drawn) inView = f.hud.topBlank || f.hud.scene ? 0 : inView + 1;
    if (theirs(f) || inView >= IN_VIEW || frame - start >= MAX) return null;
    return !f.free && (frame - start) % EVERY < PRESS ? 1 << DS_BIT.a : 0;
  };
}
