import type { Hero } from "../hero.ts";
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
  | { kind: "questReady"; quest: number };
export function credit(hero: Hero, round: Round, run: QuestScript) {
  const state = hero.questState,
    rows = new DataView(state.buffer, state.byteOffset + 4, 128);
  const events: QuestEvent[] = [];
  for (let i = 0; i < required(state[0]); i++) {
    const at = i * 16,
      bits = rows.getUint32(at, true);
    if (!(bits & 0x10000) || bits & 0x8000) continue;
    const quest = bits & 511,
      numbers = [0, 0, 0, 0];
    run(quest, (native, args) => {
      const [a = 0, b = 0] = args;
      if ((native === 14 || native === 15 || native === 37) && a !== quest)
        throw Error("Different quest slot");
      switch (native) {
        case 0:
          break; // Reset kill selection. No selection is retained across entries.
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
