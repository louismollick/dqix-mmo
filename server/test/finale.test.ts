import { expect } from "bun:test";
import { BUTTONS } from "../src/console.ts";
import { boss, doubleUp } from "./boss-route.ts";

const { a, b, left, right, down, up } = BUTTONS;

boss("Corvus", {
  frame: 1245309,
  delay: 48,
  walk: 0,
  approach({ hold }) {
    hold(64, up);
  },
  map: 4424,
  monster: 275,
  command(active, hp, mp, round) {
    if (round === 1 && active === 2) return [right, a, right, up, a, down, a]; // Funereal Fource
    return doubleUp(active, hp, mp, round);
  },
  after: 4424,
  progress: 143,
});

boss("Barbarus and the final form of Corvus", {
  frame: 1255753,
  delay: 12,
  // The recorded menu inputs heal the party before the climb.
  walk: 403,
  approach({ press, hold, party }) {
    press(b, b, b);
    hold(45);
    expect(party()?.members.map((m) => m.hp)).toEqual([202, 202, 182, 191]);
    hold(245, up);
  },
  map: 4403,
  monster: 274,
  command(active, hp, mp, round) {
    if (round === 1 && active === 2) return [right, a, left, a, down, a]; // Life Fource
    return doubleUp(active, hp, mp, round);
  },
  next: {
    monster: 276,
    delay: 172,
    approach({ hold, progress }) {
      expect(progress()).toBe(145);
      hold(44, up);
    },
    // The party keeps its battle cursors and the Gladiator has a new skill page.
    command(active, _hp, _mp, round) {
      if (active === 0) return [right, a, a, a];
      if (active === 1) {
        if (round === 1) return [right, a, left, a]; // Double Up
        if (round === 2) return [right, a, left, up, up, a]; // Psyche Up
        return [right, a, left, down, a]; // Falcon Slash
      }
      if (active === 2) return round === 1 ? [right, a, a, down, a] : [down, a, a];
      if (round === 1) return [right, a, right, down, a, down, a]; // Whipping Boy
      return round === 2 ? [right, a, a, down, a] : [a];
    },
  },
  // Follow the ending and credits all the way back to a controllable field.
  aftermathTicks: 56000,
  after: 20007,
  logAt: 109,
  progress: 147,
});
