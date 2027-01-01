import type { BrowserMenu } from "../game/field-menu.ts";
import type { Plan, Rect } from "./layout.ts";
import type { Renderer } from "./renderer.ts";
import { fit } from "./viewport.ts";

/** The battle renderer can cover the field with two pages of its own. */
export function pageLayout(
  { screen, showHud }: Pick<Renderer, "screen" | "showHud">,
  { info, picture }: Pick<BrowserMenu, "info" | "picture">,
  skills: boolean,
) {
  if (skills) return { layout: "skills", hud: false } as const;
  if (info || screen === "pages") return { layout: "pages", hud: false } as const;
  const menu = picture || screen === "menu" || screen === "shop";
  return { layout: menu ? "menu" : "field", hud: showHud } as const;
}

/** A menu can stay open through rotation. Centre-crop the held background
 * to fit the new view without stretching it or sampling outside its edges. */
export function backgroundCrop(side: number, heldSide: number): Rect {
  const scale = Math.min(1, (128 + heldSide) / (128 + side));
  return { x: 128 - (128 + side) * scale, y: 96 * (1 - scale), w: (256 + 2 * side) * scale, h: 192 * scale };
}

/** Invert the layout, including letterboxing and cropped battle commands. */
export function stylus(
  plan: Pick<Plan, "width" | "height" | "pieces">,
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
    const u = Math.floor(part.x + ((px - to.x) * part.w) / to.w);
    const v = Math.floor(part.y + ((py - to.y) * part.h) / to.h);
    if (u >= 0 && u < 256 && v >= 0 && v < 192) return { x: u, y: v };
  }
}
