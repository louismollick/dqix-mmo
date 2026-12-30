import { expect } from "bun:test";
import { type Battle, choose } from "../../src/battle/battle.ts";
import { enemyTargets, options } from "../../src/battle/options.ts";
import type { Rules } from "../../src/battle/tables.ts";
import type { Choice } from "../../src/battle/types.ts";

// Calculation recordings include commands for sleeping actors. They do
// not receive a cursor. Individual coup targets are placeholders when
// the four orders will be replaced by a single joint action.
export function recorded(rules: Rules, b: Battle, seat: number, c: Choice) {
  const index = b.party.members.findIndex((m) => m.id === c.member);
  if ((b.round.actors[index]?.status ?? 0) & 0x80019) return b;
  // The calculator also records attacks aimed at a defeated slot. It
  // spends a random draw retargeting. The manual panel cannot select it.
  if (c.kind === "attack" && !enemyTargets(b).includes(c.target)) {
    expect(() => choose(rules, b, seat, c)).toThrow(
      enemyTargets(b).length ? "Invalid target" : "Unavailable command",
    );
    return { ...b, choices: [...b.choices, c] };
  }
  return choose(rules, b, seat, c);
}

export function coupOrder(rules: Rules, b: Battle, member: number) {
  const move = options(rules, b, member).coup;
  return { kind: "coup" as const, member, ...(move?.targets && { target: move.targets[0] }) };
}
