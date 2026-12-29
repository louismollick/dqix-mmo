import { type Rom, view } from "@dqix/rom/rom";
import { earned, monster } from "./collection.ts";
import type { Hero } from "./hero.ts";
import { type HeroRules, outfitStyles } from "./stats.ts";

// Each catalogue has one entry. The script owns the conditions, their
// order and the list of candidate IDs. The Hero provides its operands.
export function readSelection(rom: Rom) {
  return {
    battle: view(rom.file("data/scenario/title_btl.stb")),
    clear: view(rom.file("data/scenario/title_clr.stb")),
    general: view(rom.file("data/scenario/title_gyalel.stb")),
    skills: view(rom.file("data/scenario/title_skl.stb")),
  };
}
type Context = { month?: number; day?: number; completedGrotto?: 1 | 2 };
type Value = { tag: number; bits: number };
type Script<S> = {
  enter(file: DataView, s: S, entry: number): void;
  instruction(file: DataView, s: S): { id: number; args: Value[] } | undefined | "wait" | "return";
  writeRef(s: S, ref: Value, value: Value): void;
};
// Run at a settled boundary, after applying elapsed time to the records.
export function selectAccolades<S extends { frames: unknown[] }>(
  h: Hero,
  rules: HeroRules,
  context: Context | undefined,
  file: DataView,
  vm: Script<S>,
  s: S,
) {
  const ids: number[] = [];
  const flags = earned(h),
    data = view(h.records);
  const word = (offset: number) => data.getUint32(0x3c + offset, true);
  function time(offset: number) {
    return [data.getUint16(0x3c + offset, true), data.getUint8(0x3e + offset)];
  }
  function percent(count: number, total: number) {
    return Math.max(+!!count, Math.trunc((100 * count) / total));
  }
  const hero = h.party(h.order.indexOf(0));
  const style = outfitStyles(Array.from(hero.equipment, (id) => rules.items.get(id)));
  function query(id: number, args: Value[]) {
    const a = args[0]?.bits ?? 0,
      b = args[1]?.bits ?? 0;
    switch (id) {
      case 0:
        if (ids.length < 50) ids.push(a);
        return [];
      case 1:
        return [+flags.has(a)];
      case 101:
        return [hero.vocation, hero.levels[hero.vocation] ?? 0, hero.xp[hero.vocation] ?? 0];
      case 102:
        return [hero.sex];
      case 103: {
        for (let i = 1; i < args.length - 1; i += 2) {
          const slot = args[i]?.bits ?? -1;
          if (hero.equipment[slot > 2 ? slot - 1 : slot] !== args[i + 1]?.bits) return [0];
        }
        return [1];
      }
      case 105:
        return [style[[4, 0, 1, 2, 3, 5][b] ?? -1] ?? 0];
      case 106:
        return [hero.skillPoints[b] ?? 0];
      case 109:
        return [(word(16) >>> 9) & 16383];
      case 110:
        return [(word(12) >>> 14) & 16383];
      case 111:
        return [word(8) >>> 24];
      case 112:
        return [word(16) & 511];
      case 113:
        return [percent(word(16) >>> 23, 448)];
      case 114:
        return [percent(word(20) & 511, 307)];
      case 115:
        return [percent((word(20) >>> 9) & 511, 232)];
      case 116:
        return [percent((word(20) >>> 18) & 2047, 944)];
      case 117:
        return [h.bank];
      case 118: {
        if (context?.month === undefined || context.day === undefined)
          throw Error("Missing date for birthday check");
        const birthday = view(h.profile).getUint32(0, true);
        return [+(((birthday >>> 12) & 15) === context.month && ((birthday >>> 16) & 31) === context.day)];
      }
      case 119: {
        let n = 16;
        for (let i = 0; i < 16; i++) if (h.flags.has(0xc02 + i)) n++;
        return [n];
      }
      case 121:
        return [(word(24) >>> 9) & 127];
      case 122:
        return [(word(24) >>> 16) & 15];
      case 123:
        return time(0);
      case 124:
        return time(4);
      case 130:
        return [word(8) & 0xffffff];
      case 134:
        return [word(64) & 0xffffff];
      case 135:
        return [view(h.alchemy).getInt32(0, true)];
      case 165:
        return [+(hero.stat("hp") > 0)];
      case 201:
        return time(0x90);
      case 202:
        return time(0x94);
      case 203:
        return [word(0x98) & 131071];
      case 204:
        return [(word(0x98) >>> 17) & 127];
      case 205:
        return [(word(0x98) >>> 24) & 127];
      case 206:
        return [word(0x9c) & 131071];
      case 207:
        return [(word(0x9c) >>> 17) & 127];
      case 208:
        return [(word(0x9c) >>> 24) & 127];
      case 209:
        return [word(0xa0) & 511];
      case 210:
        return [word(0xa4) & 255];
      case 211:
        return [(word(0xa0) >>> 9) & 16383];
      case 212:
        return [(word(0xa4) >>> 8) & 16383];
      case 213:
        return [word(0xa8) & 0xffffff];
      case 214:
        return [word(0xa4) >>> 22];
      case 215:
        return [word(0xac)];
      case 251:
        return [monster(h, a).defeats];
      case 252:
        return [context?.completedGrotto === 1 ? word(12) & 127 : 0];
      case 253:
        return [context?.completedGrotto === 2 ? (word(12) >>> 7) & 127 : 0];
      default:
        throw Error(`Unknown accolade predicate ${id}`);
    }
  }
  if (s.frames.length) throw Error("Selection needs a fresh script");
  vm.enter(file, s, 100);
  while (s.frames.length) {
    const call = vm.instruction(file, s);
    if (!call || call === "return") continue;
    if (call === "wait") throw Error("Unexpected wait in accolade list");
    const values = query(call.id, call.args);
    for (const [i, n] of values.entries()) {
      const ref = call.args[call.args.length - values.length + i];
      if (ref?.tag === 3) vm.writeRef(s, ref, { tag: 0, bits: n | 0 });
    }
  }
  return ids;
}
