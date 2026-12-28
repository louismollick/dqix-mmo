import type { Look } from "@dqix/wire/appearance";
import type { Slot } from "@dqix/wire/menu";
import type { Console } from "./console.ts";
// Appearance offsets by slot. Category order comes from the wire menu.
export const slots: Record<Slot, number> = {
  weapon: 7,
  shield: 8,
  torso: 0,
  legs: 1,
  head: 6,
  arms: 4,
  feet: 5,
  accessory: 9,
};

export function lookOf({ view }: Console, member: number): Omit<Look, "worn"> {
  return appearanceAt(view, member + 0x488, view.getUint8(member + 0x56a));
}

export function appearanceAt(view: DataView, at: number, colour: number): Omit<Look, "worn"> {
  const item = (index: number) => view.getInt16(at + 2 * index, true);
  const colours = view.getUint8(at + 20);
  return {
    gender: colours & 1,
    skin: (colours >> 1) & 7,
    eyes: colours >> 4,
    hairColour: view.getUint8(at + 21) & 15,
    colour: colour & 15,
    face: item(2),
    hair: item(3),
    arms: item(11),
    width: item(12),
    height: item(13),
  };
}
