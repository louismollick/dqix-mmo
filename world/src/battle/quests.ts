import { scriptFlag } from "../conditions.ts";
import type { Hero } from "../hero.ts";
import { giveItem, type Items } from "../items.ts";
import { scriptRoll } from "../script.ts";
import { selectDefeats } from "./quest-filters.ts";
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
export type QuestBattle = Pick<Round, "questCounters" | "publicSeed" | "kills" | "turns">;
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
    let selected: Round["kills"] = [];
    run(quest, (native, args) => {
      const [a = 0, b = 0] = args;
      if (((native >= 13 && native <= 17) || native === 37) && a !== quest)
        throw Error("Different quest slot");
      const counter = at + 10 + (native === 16 || native === 17 ? 2 * b : 0);
      if (counter < at + 10 || counter > at + 14) throw Error("Quest counter index");
      switch (native) {
        case 13:
        case 16: {
          const total = rows.getUint16(counter, true) + selected.length;
          if (total < 65535) rows.setUint16(counter, total, true);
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
        case 22:
          hero.flags.set(scriptFlag(a), !!b);
          break;
        case 23:
          return Number(hero.flags.has(scriptFlag(a)));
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
        case 17:
          return rows.getUint16(counter, true);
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
          selected = selectDefeats(round, selected, native, args);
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
