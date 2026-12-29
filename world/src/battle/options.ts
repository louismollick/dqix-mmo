import type { Battle } from "./battle.ts";

// A defeated actor can still own its slot until the next round.
export function enemyTargets(b: Battle) {
  return b.round.actors
    .slice(b.party.members.length)
    .flatMap((a, i) => (a.enemy && !a.enemy.dead && a.hp > 0 ? [192 + i] : []));
}
