import { scriptFlag } from "../conditions.ts";
import type { Hero } from "../hero.ts";
import { giveItem, type Items } from "../items.ts";
import { scriptRoll } from "../script.ts";
import type { Round } from "./record.ts";
import { required } from "./types.ts";

// The story machine runs the SB2 entry. Battle owns the native calls it
// makes. A returned number goes into the command's output reference.
export type QuestScript = (
  entry: number,
  call: (native: number, args: number[]) => number | undefined,
) => void;
export type QuestEvent =
  | { kind: "questMessage"; quest: number; message: number; numbers: number[] }
  | { kind: "questReady"; quest: number }
  | { kind: "questRoll"; quest: number; seed: string; value: number }
  | { kind: "questItem"; quest: number; item: number; count: number };
type Kill = Pick<
  Round["kills"][number],
  "monster" | "flags" | "attacker" | "action" | "attackerStatus" | "equipment" | "weaponType"
>;
export type QuestBattle = Pick<Round, "questCounters" | "publicSeed"> & { kills: Kill[] };
export function credit(hero: Hero, round: QuestBattle, run: QuestScript, items?: Items) {
  const state = hero.questState,
    rows = new DataView(state.buffer, state.byteOffset + 4, 128);
  const events: QuestEvent[] = [];
  let seed = round.publicSeed;
  for (let i = 0; i < required(state[0]); i++) {
    const at = i * 16,
      bits = rows.getUint32(at, true);
    if (!(bits & 0x10000) || bits & 0x8000) continue;
    const quest = bits & 511,
      numbers = [0, 0, 0, 0];
    let selected: Kill[] = [];
    run(quest, (native, args) => {
      const [a = 0, b = 0] = args;
      const filter = (test: (kill: Kill) => boolean) => {
        selected = (a ? selected : round.kills).filter(test);
      };
      if ((native === 13 || native === 14 || native === 15 || native === 37) && a !== quest)
        throw Error("Different quest slot");
      switch (native) {
        case 0:
          selected = [];
          break;
        case 1:
          filter((k) => k.monster === b);
          break;
        case 6:
          filter((k) => !!(k.attackerStatus & b));
          break;
        case 11:
          for (let j = 1; j < args.length; j += 2) {
            const slot = required(args[j]),
              id = required(args[j + 1]);
            filter((k) => k.equipment[slot] === id);
          }
          break;
        case 13: {
          const total = rows.getUint16(at + 10, true) + selected.length;
          if (total < 65535) rows.setUint16(at + 10, total, true);
          break;
        }
        case 18:
          return (a ? selected : round.kills).length;
        case 19: {
          const roll = scriptRoll(BigInt(`0x${seed}`), a + 1);
          seed = roll.seed.toString(16);
          events.push({ kind: "questRoll", quest, seed, value: roll.value });
          return roll.value;
        }
        case 20:
          filter((k) => k.action === b);
          break;
        case 22:
          hero.flags.set(scriptFlag(a), !!b);
          break;
        case 23:
          return Number(hero.flags.has(scriptFlag(a)));
        case 27:
          filter((k) => (k.attacker < 7 || k.attacker > 18) && k.weaponType === Math.trunc(b));
          break;
        case 32:
          filter((k) => !(k.flags & 0x36));
          break;
        case 38: {
          const item = required(items?.get(a));
          if (item.category !== 9) throw Error("Expected quest item");
          for (const change of giveItem(hero, item, b)) {
            if (change.kind === "received")
              events.push({ kind: "questItem", quest, item: a, count: change.count });
          }
          break;
        }
        case 40: {
          const bag = hero.importantBag;
          return bag.counts[bag.ids.indexOf(a)] ?? 0;
        }
        case 21:
          return a === 0 ? hero.map : Math.trunc(hero.map / 100);
        case 41:
          if (round.questCounters[a] === undefined) throw Error("Quest battle counter");
          return round.questCounters[a];
        case 14:
          return rows.getUint16(at + 10, true);
        case 37:
          rows.setUint16(at + 10, Math.min(65535, b), true);
          break;
        case 15:
          rows.setUint16(at, rows.getUint16(at, true) | 0x4000, true);
          break;
        case 34:
          if (a < 0 || a >= 4) throw Error("Quest number");
          numbers[a] = b;
          break;
        case 33:
          events.push({ kind: "questMessage", quest, message: a, numbers: numbers.slice() });
          break;
        default:
          throw Error(`Unsupported battle quest native ${native}`);
      }
      return undefined;
    });
    const flags = rows.getUint16(at, true);
    if (flags & 0x4000) {
      rows.setUint16(at, flags | 0x8000, true);
      events.push({ kind: "questReady", quest });
    }
  }
  return events;
}
