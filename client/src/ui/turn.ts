/*
 * A phone held upright: the game is drawn turned a quarter clockwise
 * (styles.css and the final WebGL pass), so the game stays landscape even with the phone's
 * rotation lock on (iOS has no way for a page to lock it). Its top is along
 * the phone's right edge. Everything inside works in the page's own,
 * unturned pixels; these turn the browser's points and boxes into them.
 */

/** The same query as the turned interface in styles.css. */
const TURNED = "(orientation: portrait) and (pointer: coarse) and (max-width: 540px)";
const query = globalThis.matchMedia?.(TURNED);

/** Whether the game is drawn turned now. */
export const turned = () => query?.matches ?? false;

/** A point on the screen (clientX/Y) in the game page's CSS pixels. */
export function gamePoint(x: number, y: number): { x: number; y: number } {
  return turned() ? { x: y, y: innerWidth - x } : { x, y };
}

/** A box on the screen (getBoundingClientRect) in the game page's CSS pixels. */
export function gameRect(r: DOMRect): { x: number; y: number; w: number; h: number } {
  return turned()
    ? { x: r.top, y: innerWidth - r.right, w: r.height, h: r.width }
    : { x: r.x, y: r.y, w: r.width, h: r.height };
}
