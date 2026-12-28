import type { Slot } from "./menu.ts";

/** Visible part IDs (including the default sleeves) and fixed-point body proportions. */
export type Look = {
  gender: number;
  width: number;
  height: number;
  face: number;
  hair: number;
  hairColour: number;
  eyes: number;
  skin: number;
  arms: number;
  colour: number;
  worn: Partial<Record<Slot, number>>;
};
