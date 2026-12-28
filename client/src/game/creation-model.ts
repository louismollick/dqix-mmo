import type { Look } from "@dqix/wire/appearance";
import { type Appearance, type CreationScreen, FRAME_MS } from "@dqix/wire/messages";
import type { Update } from "@dqix/wire/stream";
import type { Appearances } from "./appearance.ts";
import { portrait } from "./portrait.ts";

export function creationLook(screen: CreationScreen, choice: Appearance): Look {
  const { gender, skin, eyes, hairColour } = choice;
  const scale = screen.defaults[gender]?.bodies[choice.body];
  if (!scale) throw Error("Unknown body type");
  // The default style is offered first, ahead of the lower numbered styles.
  function style(index: number, first: number) {
    return index === 0 ? first : index <= first ? index - 1 : index;
  }
  return {
    ...screen.outfit,
    ...scale,
    gender,
    skin,
    eyes,
    hairColour,
    face: 9020 + style(choice.face, gender ? 1 : 4),
    hair: 9000 + style(choice.hair, gender ? 6 : 0),
  };
}

export function preview(appearances: Appearances, screen: CreationScreen, choice: Appearance, step: number) {
  const rig = appearances.resolve(creationLook(screen, choice));
  const camera = step === 4 || step === 6 ? "face" : "body";
  return (now: number, angle: number): Update => {
    const time = 4096 + (Math.floor((now / FRAME_MS) * 655) % (12 * 4096));
    return {
      ...portrait(rig, camera, angle, time),
      scene: { screen: "pages", map: "", place: 0, english: screen.language === 1 },
      frame: 0,
      input: 0,
      ghosts: [],
      guests: [],
      memory: [],
      movie: null,
      sound: [],
    };
  };
}
