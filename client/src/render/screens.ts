import type { Piece, Plan, Rect } from "./layout.ts";
import { fit } from "./present.ts";

/** Server box tests keep up to twice the original width in view.
 * Narrower windows still need all 256 columns for menus and touch. */
export function extraWidth(width: number, height: number) {
  if (!width || !height) return 0;
  return Math.max(0, Math.min(128, Math.round((96 * width) / height) - 128));
}

/** A menu can stay open through rotation. Centre-crop the held background
 * to fit the new view without stretching it or sampling outside its edges. */
export function backgroundCrop(side: number, heldSide: number): Rect {
  const scale = Math.min(1, (128 + heldSide) / (128 + side));
  return { x: 128 - (128 + side) * scale, y: 96 * (1 - scale), w: (256 + 2 * side) * scale, h: 192 * scale };
}

/** Classic keeps the lower screen large, with the upper one clear of the touch controls. */
export function classic(plan: Plan, width: number, height: number, mainOnTop: boolean, touch: boolean): Plan {
  const part = { x: 0, y: 0, w: 256, h: 192 };
  const zoom = Math.min(width / 256, height / 192);
  const scale = Math.min(zoom, Math.max(1, Math.min(zoom / 2.5, 2.5)));
  const bottom = { x: (width - 256 * zoom) / 2, y: (height - 192 * zoom) / 2, w: 256 * zoom, h: 192 * zoom };
  const above = bottom.y >= 192 * scale + 16;
  const top = {
    x: width - 256 * scale - 8,
    y: above ? bottom.y - 192 * scale - 8 : touch ? 8 : height - 192 * scale - 8,
    w: 256 * scale,
    h: 192 * scale,
  };
  const screen = (isMain: boolean, to: Rect, solid: number): Piece => ({
    from: isMain ? "main" : "second",
    part,
    to,
    light: 1,
    solid,
    only: 0,
  });
  return {
    ...plan,
    width,
    height,
    side: 0,
    movesWindows: false,
    keepsWorld: false,
    pieces: [screen(!mainOnTop, bottom, 1), screen(mainOnTop, top, 0.9)],
  };
}

/** Invert the layout, including letterboxing and cropped battle commands. */
export function stylus(
  plan: Plan,
  width: number,
  height: number,
  mainOnTop: boolean,
  point: { x: number; y: number },
) {
  const { zoom, x, y } = fit(plan, width, height);
  const px = (point.x * width - x) / zoom;
  const py = (point.y * height - y) / zoom;
  for (let i = plan.pieces.length - 1; i >= 0; i--) {
    const piece = plan.pieces[i];
    if (!piece) continue;
    const { from, part, to } = piece;
    if (px < to.x || px >= to.x + to.w || py < to.y || py >= to.y + to.h) continue;
    if (from !== (mainOnTop ? "second" : "main")) return;
    let u = Math.floor(part.x + ((px - to.x) * part.w) / to.w);
    const v = Math.floor(part.y + ((py - to.y) * part.h) / to.h);
    if (from === "main" && plan.movesWindows) {
      // The widescreen compositor moves full windows towards the right edge.
      const original = u - plan.side;
      if (
        original >= 0 &&
        original < 256 &&
        (plan.flat.moves[(v >> 3) * 32 + (original >> 3)] ||
          plan.world.moved.some(
            (b) => original >= b.left && original <= b.right && v >= b.top && v <= b.bottom,
          ))
      )
        u = original;
    }
    if (u >= 0 && u < 256 && v >= 0 && v < 192) return { x: u, y: v };
  }
}
