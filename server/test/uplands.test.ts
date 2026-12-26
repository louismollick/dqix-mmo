import { expect } from "bun:test";
import { BUTTONS } from "../src/console.ts";
import { boss, doubleUp } from "./boss-route.ts";

const { a, down, left, right, up } = BUTTONS;

boss("Gadrongo", {
  frame: 912300,
  delay: 2,
  walk: 90,
  map: 8407,
  monster: 267,
  command: doubleUp,
  after: 8407,
  progress: 103,
});

boss("Greygnarl", {
  frame: 945713,
  walk: 143,
  approach({ hold, press, confirmUntil, ready }) {
    // The next capture is inside the Zoom menu. Leave the cave and
    // use Zoom to reach the upper ledge, as in the recording.
    hold(120, down);
    hold(60);
    press(BUTTONS.x, right, a, a, a, left, up, a, a);
    confirmUntil("Zoom to the ledge", ready);
    hold(220, up);
  },
  map: 8612,
  monster: 268,
  command: doubleUp,
  after: 8612,
  progress: 108,
});

boss("the Frightknight and two Stenchurions", {
  frame: 958816,
  walk: 108,
  approach({ hold }) {
    hold(25, up);
    hold(27, left);
    hold(13, down);
  },
  map: 2300,
  monster: 180, // The lone Frightknight
  command(active, hp, mp, round) {
    // Use Life Fource and confirm a target while multiple groups remain.
    if (round > 1 || active === 3) return [a, a];
    if (active === 2) return [right, a, right, up, a, down, a];
    return doubleUp(active, hp, mp, round);
  },
  after: 2300,
  progress: 109,
});

boss("Aggrosculpture alone", {
  frame: 974965,
  walk: 610,
  approach({ hold, party, ready, progress, confirmUntil }) {
    confirmUntil("return from the summit", () => progress() === 112 && ready());
    expect(party()?.members).toHaveLength(1);
    hold(62, down);
  },
  map: 8612,
  monster: 183,
  command: () => [a],
  after: 8612,
  progress: 113,
});
