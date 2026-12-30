import type { Examination } from "@dqix/wire/room";
import { scriptRoll } from "../script.ts";
import type { Battle } from "./battle.ts";
import { enemyTargets } from "./options.ts";
import type { Round } from "./record.ts";
import type { Rules } from "./tables.ts";
import { required } from "./types.ts";

// Examine reports the first active condition in the command window's
// priority order (0217ff34). Each stat stage is a signed three-bit value.
function condition(a: Round["actors"][number]) {
  const { status, statusTypes } = a;
  const stage = (i: number) => (a.buffStages << (29 - 3 * i)) >> 29;
  const shift = (i: number, first: number) => {
    const n = stage(i);
    if (n && Math.abs(n) <= 2) return first + (n > 0 ? 2 : 1) - n;
  };
  if (a.tension) return a.tension <= 4 ? 60 - a.tension : undefined;
  if (status & 0x400) return shift(0, 31);
  if (status & 0x800) return shift(1, 35);
  if (status & 0x1000) return shift(2, 39);
  if (status & 0x200) return 21;
  if (status & 0x10000000) return 24;
  if (status & 0x200000) return 25;
  if (status & 0x10000) return shift(6, 48);
  if (status & 0x2000000 && stage(9) === 2) return 55;
  if (status & 0x4000) return stage(4) > 0 ? shift(4, 44) : undefined;
  if (status & 0x8000) return stage(5) > 0 ? shift(5, 46) : undefined;
  if (status & 8) return 6;
  if (status & 16) return 7;
  if (status & 32) return 8;
  if (status & 0x80000)
    return [undefined, undefined, 9, 11, 12, 10, undefined, 14, 15][(statusTypes >>> 2) & 15];
  if (status & 64) return [undefined, 16, 18, 17, 19][(statusTypes >>> 6) & 7];
  if (status & 256) return 20;
  if (status & 2) return [undefined, 23, 22][statusTypes & 3];
  if (status & 0x2000 && stage(3) === 1) return 43;
  if (status & 0x20000 && (stage(7) === 1 || stage(7) === 2)) return 51 + stage(7);
}

// Only the public generator advances, once per enraged enemy, or once
// for the fallback line if no enemy has a reportable condition.
export function examine(rules: Rules, battle: Battle, name: (id: number) => string) {
  const { round, party, encounter } = battle;
  let seed = BigInt(`0x${round.publicSeed}`);
  const draw = (width: number) => {
    const roll = scriptRoll(seed, width);
    seed = roll.seed;
    return roll.value;
  };
  const lines: Examination["lines"] = [];
  const targets = enemyTargets(battle);
  if (!targets.length) return;
  let best = -1,
    strongest = 0;
  for (const id of targets) {
    const a = required(round.actors[party.members.length + id - 192]);
    const { monster } = required(a.enemy ?? undefined);
    const letter = a.letter;
    if (a.timedEffects & 0x1000) {
      lines.push({ monster, letter, key: 4 + draw(2), target: name(a.rageTarget) });
    } else {
      const key = condition(a);
      if (key !== undefined) lines.push({ monster, letter, key });
    }
    const rank = rules.monsterRank.get(monster) ?? 0;
    if (rank > best) {
      best = rank;
      strongest = monster;
    }
  }
  if (!lines.length) {
    let key = draw(100) & 1;
    if (!round.turns && encounter.surprise === 1) key = 60 + (encounter.lead & 1);
    lines.push({ monster: strongest, letter: 0, key: key + (targets.length > 1 ? 2 : 0) });
  }
  const examination: Examination = {
    lines,
    solo: party.members.length === 1,
    leader: name(required(party.members[0]).id),
  };
  return { examination, battle: { ...battle, round: { ...round, publicSeed: seed.toString(16) } } };
}
