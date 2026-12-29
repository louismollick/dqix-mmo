import type { Dialogue, MapDetail, RecordStats, SkillPanel, SkillQuestion, StorySummary } from "./facts.ts";
import type { Opening } from "./messages.ts";
/**
 * What the game shows at one moment, in the terms the game itself draws in:
 * the memory of the DS's two 2D chips, its textures, and an ordered list of 3D draws. The server never turns it into pixels; the client does.
 */

import type { PartyVitals } from "./vitals.ts";

/** The pieces of the DS's memory that make a picture: [address, length]. */
export const REGIONS = [
  [0x04000000, 0x70], // the 2D chip of the main screen; at 0x60 the 3D chip's switches
  [0x04000240, 0x10], // what each bank of video memory is used for
  [0x04000304, 4], // which chip has which screen
  [0x04000330, 0x90], // the 3D chip's edge colours, clear colour, fog and toon table
  [0x04001000, 0x70], // the 2D chip of the second screen
  [0x05000000, 0x800], // palettes
  [0x06000000, 0x80000], // backgrounds, main
  [0x06200000, 0x20000], // backgrounds, second
  [0x06400000, 0x40000], // sprites, main
  [0x06600000, 0x20000], // sprites, second
  [0x06880000, 0x24000], // extended palettes, E to I
  [0x07000000, 0x800], // sprite lists
] as const;

// The host uses sprite 88. Companions occupy 89–91, visiting Heroes 92–94.
export function playerMark(words: Uint16Array, id: number) {
  // While flying the Express, landmarks occupy 88 and the Hero moves to 68.
  const base = 0x400 >> 1;
  const host = words[base + 88 * 4 + 2] === 0x815e ? 68 : 88;
  const at = base + (id === 0 ? host : 91 + id) * 4;
  const y = words[at] ?? 192;
  const attr = words[at + 1] ?? 256;
  // Fallen Heroes use a larger coffin sprite with the same map anchor.
  const coffin = words[at + 2] === 0x6141;
  const x = coffin ? attr - 0x4000 : attr;
  if (y >= 192 || x < 0 || x >= 256) return null;
  if (!coffin && words[at + 2] !== 0x4140 + id * 0x1000) return null;
  return { x: x + 4, y: y + 4 };
}

/** Word capacity of one draw buffer. */
export const MAX_DRAWING = 0x20000;

/** Destinations are indices on the visible page. -1 leaves movement to the game. */
export type ListRow = [x: number, y: number, up: number, down: number, left: number, right: number];
export type NativeList = {
  revision: string;
  rows: ListRow[];
  paged?: boolean;
  touch?: [x: number, y: number, width: number, height: number][];
  cursor: number;
  drawn: number;
  second: boolean;
  pick: boolean;
};

/** What the game is doing, for the client to lay its two screens out on one. */
export type Scene = {
  screen:
    | "field"
    | "menu"
    | "shop"
    | "dialogue"
    | "battle"
    | "cutscene"
    | "pages"
    | "upper"
    | "lower"
    | "stacked";
  /** Restored games keep their boot language even when the preference changes. */
  english?: boolean;
  skip?: Opening;
  /** Same order as the visible models, independent of the nearby roster. */
  ghosts?: string[];
  /** Visible Visit seats keyed by their body model in this drawing. */
  visitors?: Record<number, string>;
  /** Command range for a field portrait. No image goes back to the server. */
  hero?: [begin: number, end: number];
  /** A live X menu task, including its native pages and transitions. */
  fieldMenu?: boolean;
  /** The map's file name, such as "M01M12". */
  map: string;
  /** The place's number; 0 before a game is running (the title, a new game). */
  place: number;
  vitals?: PartyVitals | null;
  skillPanel?: SkillPanel;
  mapDetail?: MapDetail;
  recordStats?: RecordStats;
  skillQuestion?: SkillQuestion;
  story?: StorySummary;
  readyStory?: StorySummary;
  dialogue?: Dialogue;
  /** A non-interactive line before or after a live offer. */
  caption?: Dialogue;
  /** Present only for a non-battle message drawn by the game. */
  nativeTyping?: boolean;
  list?: NativeList;
  dialogueNames?: string[];
  /** ROM font indices for the active page, including letters still being typed. */
  dialogueGlyphs?: number[];
  /** A visiting player's dot on the field map, including while dialogue hides vitals. */
  mapHero?: number;
};

/** A movie the client plays from its own ROM instead of the game's pictures. */
export type Movie = {
  /** The files of the two screens; "" where a screen goes on showing the game's picture. */
  upper: string;
  lower: string;
  frame: number;
  /** With how many of its characters are to be seen yet. */
  subtitle: { text: string; visible: number; isLower: boolean };
};
