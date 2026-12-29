import { BUTTONS } from "../src/console.ts";
import { boss, castSpells, falconStrike } from "./boss-route.ts";

const { a, down, right, left, up } = BUTTONS;

boss("Hexagoon", {
  frame: 105439,
  walk: 303,
  map: 7105,
  monster: 256,
  command: (_, hp, mp) => (hp <= 10 && mp >= 2 ? [down, a, a] : [a]),
  after: 7100,
  progress: 11,
});

boss("Wight Knight", {
  frame: 187175,
  walk: 500,
  map: 5200,
  monster: 257,
  command: (active) => [active === 0 ? right : down, a, a],
  after: 5200,
  progress: 18,
});

boss("Morag", {
  frame: 225914,
  walk: 395,
  approach({ hold, ready, progress, confirmUntil }) {
    // The later capture is inside a menu. Finish the first interaction,
    // then walk around the obstacle to start the second one.
    hold(24, left);
    hold(16, up);
    confirmUntil("first interaction", () => progress() === 22 && ready());
    hold(24);
    hold(16, up | right);
    hold(80, up);
    hold(14, up | left);
    hold(35, up);
  },
  map: 7306,
  monster: 258,
  command(active, _, mp, round) {
    // The spell menu remembers each member's selection between rounds.
    if (active === 0 && mp < 3) return [a];
    return round === 1 ? [down, a, up, a] : [down, a, a];
  },
  after: 7306,
  progress: 24,
});

boss("Ragin' Contagion", {
  frame: 307679,
  // Let the roaming monster cross the route before starting the walk.
  delay: 24,
  walk: 535,
  approach({ hold, ready, progress, confirmUntil }) {
    confirmUntil("first interaction", () => progress() === 32 && ready());
    hold(2);
    hold(9, up | right);
    hold(44, up);
  },
  map: 7402,
  monster: 259,
  command: castSpells,
  after: 7402,
  progress: 34,
});

boss("Master of Nu'un", {
  frame: 410922,
  delay: 2,
  walk: 44,
  map: 9008,
  monster: 260,
  command: castSpells,
  after: 9008,
  progress: 47,
});

boss("Lleviathan", {
  frame: 446565,
  walk: 233,
  approach({ hold, ready, progress, confirmUntil }) {
    hold(35, up);
    confirmUntil("beach conversation", () => progress() === 52 && ready());
    hold(44);
    hold(70, up);
  },
  map: 5500,
  monster: 261,
  command(active, hp, mp, round) {
    // Heal the third party member, then return to the offensive spell.
    if (active === 0 && round === 5) return [down, a, up, a, up, up, a];
    if (active === 0 && round === 6) return [down, a, down, a];
    return castSpells(active, hp, mp, round);
  },
  after: 1505,
  progress: 54,
});

boss("Tyrantula", {
  frame: 638717,
  walk: 125,
  approach({ hold, ready, confirmUntil }) {
    confirmUntil("start interaction", () => !ready());
    confirmUntil("first interaction", ready);
    hold(22, up | left);
  },
  map: 7906,
  monster: 263,
  command: falconStrike(),
  after: 7906,
  progress: 67,
});

boss("Grand Lizzier", {
  frame: 754619,
  walk: 286,
  map: 7806,
  monster: 264,
  command: falconStrike(),
  after: 205,
  progress: 84,
});
