import type { Plan, Rect } from "./layout.ts";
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
