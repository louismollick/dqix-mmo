import type { Plan, Rect } from "../render/layout";
import { fit } from "../render/present";
import { ACROSS, MOVES } from "../render/windows";

/** One visible line, relative to the game canvas (0..1). Lines in one box share a group within this frame. */
export interface ReaderLine {
  text: string;
  x: number;
  y: number;
  width: number;
  height: number;
  group: number;
}

export type TextBox = Rect & { text: string; continued?: boolean; move: "sprite" | "background" | number };

/** Use the same screen crop, letterboxing and window shifts as the draw calls.
 * Keep sentences together when a translation wraps across several rows. */
export function readerLines(
  plan: Plan,
  width: number,
  height: number,
  main: readonly TextBox[],
  second: readonly TextBox[],
) {
  const lines: ReaderLine[] = [];
  if (!width || !height) return lines;
  const frame = fit(plan, width, height);
  for (const { from, part, to, light } of plan.pieces) {
    if (from === "held" || light <= 0) continue;
    let group = 0;
    for (const box of from === "main" ? main : second) {
      if (!box.continued) group = lines.length;
      let left = box.x;
      if (from === "main" && plan.movesWindows) {
        const cell = ((box.y + 6) >> 3) * ACROSS + ((box.x + 2) >> 3);
        const moved =
          typeof box.move === "number"
            ? plan.world.moves[box.move]
            : (plan.flat.moves[cell] ?? 0) & (box.move === "sprite" ? MOVES.SPRITES : MOVES.BACKGROUNDS);
        if (moved) left += plan.side;
      }

      const sx = to.w / part.w,
        sy = to.h / part.h;
      const { y: top, text } = box;
      // A cropped word is not a valid lookup target.
      if (
        !text.trim() ||
        left < part.x ||
        top < part.y ||
        left + box.w > part.x + part.w ||
        top + box.h > part.y + part.h
      )
        continue;
      lines.push({
        text,
        group,
        x: (frame.x + frame.zoom * (to.x + (left - part.x) * sx)) / width,
        y: (frame.y + frame.zoom * (to.y + (top - part.y) * sy)) / height,
        width: (frame.zoom * box.w * sx) / width,
        height: (frame.zoom * box.h * sy) / height,
      });
    }
  }
  // A row containing only the Hero's name still belongs to the sentence.
  const groups = new Set(lines.filter((line) => /[ぁ-ヿ一-龯]/u.test(line.text)).map((line) => line.group));
  return lines.filter((line) => groups.has(line.group));
}
