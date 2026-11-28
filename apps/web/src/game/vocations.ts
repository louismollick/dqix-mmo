/**
 * Vocation names by the game's own vocation number (the Hero's +0x950,
 * engine/runtime/ghost.c), in the game's order. 0 is no vocation.
 */
const VOCATIONS = [
  "",
  "Warrior",
  "Priest",
  "Mage",
  "Martial Artist",
  "Thief",
  "Minstrel",
  "Gladiator",
  "Paladin",
  "Armamentalist",
  "Ranger",
  "Sage",
  "Luminary",
] as const;

export const vocationName = (v: number): string => VOCATIONS[v] ?? "";
