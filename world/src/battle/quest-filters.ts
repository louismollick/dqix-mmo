import type { Round } from "./record.ts";
import { required } from "./types.ts";

type Kill = Round["kills"][number];

// The two status commands test different details of the same snapshot.
// Each modifier is a signed three-bit level and also needs its active bit.
function status(k: Kill, attacker: boolean, mask: number) {
  const active = attacker ? k.attackerStatus : k.enemyStatus,
    timers = attacker ? k.attackerTimers : k.enemyTimers,
    types = attacker ? k.attackerStatusTypes : k.enemyStatusTypes,
    buffs = attacker ? k.attackerBuffs : k.enemyBuffs,
    tension = (attacker ? k.attackerStanceAndTension : k.enemyStanceAndTension) >>> 4;
  if (active & 2 && mask & (types & 3) && (types & 3) !== 3) return true;
  function level(index: number, bit: number, ...expected: number[]) {
    const value = (buffs << (29 - index * 3)) >> 29;
    return expected.some((n, i) => value === n && !!(mask & (1 << (bit + i))));
  }
  for (let i = 0; i < 3; i++) if (active & (0x400 << i) && level(i, 2 + i * 4, 2, 1, -1, -2)) return true;
  return !!(
    (active & 0x2000 && level(3, 14, 1)) ||
    (active & 0x4000 && level(4, 15, 2, 1)) ||
    (active & 0x8000 && level(5, 17, 2, 1)) ||
    (active & 0x10000 && level(6, 19, 2, 1, -1, -2)) ||
    (active & 0x20000 && level(7, 23, 2, 1)) ||
    (timers & 1 && level(8, 25, 2)) ||
    (active & 0x2000000 && level(9, 26, 2)) ||
    (active & 0x800000 && tension >= 1 && tension <= 3 && mask & (1 << (26 + tension)))
  );
}

function stance(k: Kill, attacker: boolean, mask: number) {
  const active = attacker ? k.attackerStatus : k.enemyStatus,
    type = ((attacker ? k.attackerStatusTypes : k.enemyStatusTypes) >> 2) & 15,
    pose = (attacker ? k.attackerStanceAndTension : k.enemyStanceAndTension) & 15;
  const effect = [2, 3, 5, 4, 7, 6, 8, 10, 9, 1].indexOf(type),
    stance = [1, 2, 4, 5, 6, 7, 8].indexOf(pose);
  return !!(
    (active & 0x80000 && effect >= 0 && mask & (1 << effect)) ||
    (stance >= 0 && mask & (1 << (10 + stance)))
  );
}

export function selectDefeats(
  round: Pick<Round, "kills" | "turns">,
  selected: Kill[],
  native: number,
  args: number[],
) {
  const [prior = 0, value = 0, direction = 0] = args;
  const source = prior ? selected : round.kills;
  switch (native) {
    case 0:
      return [];
    case 1:
      return source.filter((k) => k.monster === value);
    case 2:
      return source.filter((k) => k.enemyStatus & value);
    case 3:
      return source.filter((k) => k.enemyTimers & value);
    case 4:
    case 8:
      return source.filter((k) => status(k, native === 8, value));
    case 5:
    case 9:
      return source.filter((k) => stance(k, native === 9, value));
    case 6:
      return source.filter((k) => k.attackerStatus & value);
    case 7:
      return source.filter((k) => k.attackerTimers & value);
    case 10:
      return source.filter((k) => k.flags & value);
    case 11:
      for (let j = 1; j < args.length; j += 2) {
        const slot = required(args[j]),
          id = required(args[j + 1]);
        selected = (prior ? selected : round.kills).filter((k) => k.equipment[slot] === id);
      }
      return selected;
    case 12:
      return source.filter((k) => (direction ? k.turn >= value : k.turn < value));
    case 20:
      return source.filter((k) => k.action === value);
    case 24:
      return source.filter((k) => k.attackerTimers & 0x80 && ((k.attackerStatusTypes >> 9) & 7) === value);
    case 25:
      return source.filter((k) => (direction ? k.hpRatio >= value : k.hpRatio < value));
    case 26:
      return source.filter((k) => (k.attacker < 7 || k.attacker > 18) && k.equipment.every((id) => id <= 0));
    case 27:
      return source.filter((k) => (k.attacker < 7 || k.attacker > 18) && k.weaponType === Math.trunc(value));
    case 28:
      return source.filter((k) => k.critical);
    case 30:
      return source.filter((k) => k.regularBoss || k.legacyBoss);
    case 31: {
      // This command reverses the source switch. A group that would fill
      // the last slot is discarded in its entirety, even at exactly 16.
      const kills = prior ? round.kills : selected;
      const result: Kill[] = [];
      for (let turn = 0; turn < round.turns; turn++)
        for (let attacker = 0; attacker < 4; attacker++) {
          const group = kills.filter((k) => k.turn === turn && k.attacker === attacker && k.action === value);
          if (group.length >= direction && result.length + group.length < 16) result.push(...group);
        }
      return result;
    }
    case 32:
      return source.filter((k) => !(k.flags & 0x36));
    default:
      throw Error(`Unsupported battle quest native ${native}`);
  }
}
