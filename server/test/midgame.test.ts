import { expect } from "bun:test";
import { readCollection } from "../src/collection.ts";
import { BUTTONS } from "../src/console.ts";
import { boss, falconStrike, journey, type Route, resumeField } from "./boss-route.ts";

const { a, down, left, right, up, x } = BUTTONS;

const strike = falconStrike();
const command: Route["command"] = (active, hp, mp, round) => {
  // New abilities moved Egg On and Life Fource to the last page for each caster.
  if (round === 1 && active === 0) return [right, a, left, a, a];
  if (round === 1 && active === 2) return [right, a, right, down, a, down, a];
  return strike(active, hp, mp, round);
};

boss("Garth Goyle", {
  frame: 770916,
  walk: 245,
  approach({ hold, ready, progress, confirmUntil }) {
    // Stay left of the wall on the climb, then cross the bridge to the house.
    hold(12, left | up);
    hold(96, up);
    hold(144, right | up);
    hold(54, right);
    hold(12, up | right);
    hold(82, right);
    hold(86, down | right);
    hold(6, right);
    hold(54, right | up);
    hold(110, up);
    confirmUntil("enter the house", ready);
    hold(24);
    hold(27, down | left);
    confirmUntil("talk inside", () => progress() === 57 && ready());
    hold(90, down);
  },
  map: 1700,
  monster: 262,
  command,
  after: 1700,
  progress: 59,
});

boss("Larstastnaras", {
  frame: 791592,
  delay: 16,
  walk: 275,
  map: 2000,
  monster: 265,
  command,
  after: 2002,
  progress: 77,
});

boss("Dreadmaster", {
  frame: 824544,
  delay: 16,
  walk: 24,
  approach({ hold, ready, progress, confirmUntil }) {
    hold(100, up | left);
    confirmUntil("enter the classroom", () => progress() === 90 && ready());
    hold(84, up | left);
    hold(26, up);
    hold(24, up | left);
  },
  map: 8303,
  monster: 266,
  command,
  after: 2103,
  progress: 93,
});

journey(
  "recover from the scripted defeat aboard the Starflight Express",
  { frame: 843770, map: 2204, progress: 95 },
  async (game) => {
    const { press, hold, confirmUntil, ready, progress, party } = resumeField(game);
    expect(progress()).toBe(93);

    // Zoom to Alltrades Abbey, walk west and board the train.
    press(x, right, a, a, a, up, up, a, a);
    confirmUntil("Zoom", ready);
    hold(24);
    hold(264, left);
    press(a);
    confirmUntil("board the train", ready);
    hold(30);
    hold(72, up | right);
    confirmUntil("face Aquila", () => !!party()?.battle);
    expect(game.console.view.getUint16(0x020fb3f0, true)).toBe(6401);
    expect(party()?.members[0]?.hp).toBe(98);
    confirmUntil("scripted defeat", () => party()?.battle === false);
    expect(party()?.members[0]?.hp).toBe(10);
    confirmUntil("wake up", () => ready() && progress() === 95);
  },
  (save, result) => {
    expect(readCollection(result)?.tallies.bestiary).toEqual(readCollection(save)?.tallies.bestiary);
  },
);
