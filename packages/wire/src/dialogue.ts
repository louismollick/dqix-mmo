/** The game's formatted words. Non-negative values name glyphs in the player's message font.
 * Spaces and explicit line breaks each take one typing tick. */
export const SPACE = -1;
export const BREAK = -2;
export const SILENT = -3;

export type Page = {
  revision: string;
  glyphs: number[];
  end: "next" | "close" | "choice" | "script" | "timer";
};
export type Prompt = {
  options: ({ id: string } & ({ glyphs: number[] } | { stringId: number }))[];
  cancel: boolean;
  cursor: number;
  wrap: boolean;
  x: number;
  y: number;
  width: number;
  step: number;
};
export type Dialogue = {
  page: Page;
  ahead: Page[];
  source?: { archive: number; offset: number };
  controls: { at: number; kind: "pause" | "jingle" | "script" | "timer"; ticks?: number }[];
  muted: boolean;
  speaker: number[];
  layer: "background" | "world";
  /** The native clock at the start of this uninterrupted run of letters. */
  frame: number;
  position: number;
  limit: number;
  waiting: boolean;
  prompt?: Prompt;
};
