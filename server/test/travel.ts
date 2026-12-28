import { readFileSync } from "node:fs";
import { BUTTONS, Console, type loadProgram } from "../src/console.ts";

const { left, up, a } = BUTTONS;
export const hold = (ticks: number, buttons: number) => Array<number>(ticks).fill(buttons);
export const chase = [...hold(70, left), ...hold(610, up | left)];
export const boarding = {
  seed: 1, // Keep wandering monsters off the route to the ship.
  save: "0666219",
  route: [...chase, ...hold(101, up), ...hold(181, up | left), ...hold(80, up), ...hold(3, up | a)],
};

export function startTravel(
  program: ReturnType<typeof loadProgram>,
  save: string,
  seed?: number,
  observe?: (c: Console) => void,
) {
  const c = new Console(program, {
    save: readFileSync(save),
    bootTime: 1760000000,
    language: 1,
  });
  const advance = (buttons: number) => {
    c.frame({ buttons });
    observe?.(c);
  };
  for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) advance(i % 60 < 4 ? a : 0);
  for (let i = 0; i < 120; i++) advance(0);
  if (seed !== undefined) {
    c.view.setBigUint64(0x02108ddc, BigInt(seed), true);
    c.view.setUint32(0x020eef30, seed, true);
  }
  return { c, advance };
}
