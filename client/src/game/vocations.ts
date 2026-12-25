/**
 * Vocation names by the game's own vocation number (the Hero's +0x950,
 * engine/runtime/ghost.c), as the DQIX save editor (github.com/DQIX/editor,
 * src/game/data.js) numbers them. Past Gladiator the numbers aren't in the
 * menu's order. 0, Guardian, is the Hero before the fall.
 */
const VOCATIONS: readonly string[] = [
  "Guardian",
  "Warrior",
  "Priest",
  "Mage",
  "Martial Artist",
  "Thief",
  "Minstrel",
  "Gladiator",
  "Armamentalist",
  "Paladin",
  "Sage",
  "Luminary",
  "Ranger",
];

export const vocationName = (v: number): string => VOCATIONS[v] ?? "";
