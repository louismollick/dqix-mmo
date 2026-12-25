import { DRAW_FROM_MEMORY, type Picture, REGIONS } from "@dqix/wire/picture";
import type { Console } from "./console.ts";

/** Copies what a game shows now, whole. */
export function takePicture(game: Console): Picture {
  const { memory, view } = game;
  const at = view.getUint32(game.game.gDrawn.value, true);
  const length = view.getUint32(at, true);
  const drawing = new Uint32Array(memory.slice(at + 4, at + 4 + length * 4).buffer);
  const lists = new Map<number, Uint8Array>();
  for (let i = 0; i < length; i += 1 + ((drawing[i] ?? 0) >>> 8)) {
    if (((drawing[i] ?? 0) & 0xff) !== DRAW_FROM_MEMORY) continue;
    const from = drawing[i + 1] ?? 0;
    if (!lists.has(from)) lists.set(from, memory.slice(from, from + (drawing[i + 2] ?? 0)));
  }
  return { memory: REGIONS.map(([from, size]) => memory.slice(from, from + size)), drawing, lists };
}
