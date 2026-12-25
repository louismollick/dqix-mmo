/**
 * What the game shows at one moment, in the terms the game itself draws in:
 * the memory of the DS's two 2D chips, its textures, and the commands for its
 * 3D chip. The server never turns it into pixels; the client does.
 */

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
  [0x06800000, 0xa4000], // all banks, one after the other: textures and their palettes, extended palettes
  [0x07000000, 0x800], // sprite lists
] as const;

/** Our own 3D command: draw the list of commands at an address, of so many bytes. */
export const DRAW_FROM_MEMORY = 0xf0;

export type Picture = {
  /** By REGIONS' order. */
  memory: Uint8Array[];
  /** The 3D chip's commands: each a word (its number, from bit 8 how many words follow), then those. */
  drawing: Uint32Array;
  /** The command lists that DRAW_FROM_MEMORY names, by address. */
  lists: Map<number, Uint8Array>;
};
