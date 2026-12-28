import { type CreationScreen, choices } from "@dqix/wire/messages";
import { lookOf, slots } from "./appearance.ts";
import type { Console } from "./console.ts";
import { Creation } from "./creation.ts";

// The body selector offers proportions, not model files or camera transforms.
// The starter outfit is already on the Hero before the first menu tick.
export function creationScreen(c: Console, revision: string): CreationScreen {
  const menu = new Creation(c);
  const { arms, colour } = lookOf(c, menu.member);
  const item = (slot: "torso" | "legs" | "feet") =>
    c.view.getInt16(menu.member + 0x488 + 2 * slots[slot], true);
  return {
    type: "creation",
    revision,
    language: menu.word(c.game.gInput.value + 28),
    outfit: { arms, colour, worn: { torso: item("torso"), legs: item("legs"), feet: item("feet") } },
    defaults: Array.from({ length: choices.gender }, (_, gender) => ({
      initial: {
        gender,
        body: 2,
        face: 0,
        hair: 0,
        skin: 3,
        eyes: gender ? 5 : 0,
        hairColour: gender ? 3 : 0,
      },
      bodies: Array.from({ length: choices.body }, (_, body) => {
        const scale = menu.word(0x0218aa70 + 4 * (gender * choices.body + body));
        return { width: scale & 65535, height: scale >>> 16 };
      }),
    })),
  };
}
