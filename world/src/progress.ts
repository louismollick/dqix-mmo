import { condition, type FieldContext } from "./conditions.ts";
import type { Hero } from "./hero.ts";
import { commands, records, required } from "./records.ts";

export function offers(file: DataView, hero: Hero, loaded?: number[]) {
  const { chapter, step } = hero.story;
  const map = hero.map >= 0xc3b5 && hero.map <= 0xc4e5 ? 0xc3b5 : hero.map;
  return Array.from(records(file), (r) => r.args)
    .filter(
      (q) =>
        q.length >= 11 &&
        q[1] === map &&
        (loaded
          ? loaded.includes(required(q[0]))
          : required(q[3]) * 100 + required(q[4]) <= chapter * 100 + step &&
            (required(q[6]) < 0 || hero.questStage(required(q[6])) === 3)),
    )
    .reverse();
}

export function refreshQuests(hero: Hero, quests: number[][], context: FieldContext, npc?: number) {
  for (const q of quests) {
    const id = required(q[0]),
      quest = hero.quest(id);
    if (npc !== undefined && q[2] !== npc) continue;
    if ((q[8] && !quest.unlocked) || (context.party === "guest" && !q[5])) continue;
    const passes = commands(q.slice(11)).conditions.every((cmd) => condition(hero, context, cmd));
    if (!passes) {
      if (npc !== undefined && quest.stage < 2) hero.setQuestStage(id, 0);
      continue;
    }
    if (quest.stage === 2) continue;
    if (quest.stage === 3 && (npc !== undefined || !q[5] || !q[7])) continue;
    hero.setQuestStage(id, 1);
    if (npc !== undefined) return;
  }
}

function apply(hero: Hero) {
  const at = hero.storyIndex * 28,
    bank = hero.storyRecords;
  hero.story = {
    ...hero.story,
    chapter: required(bank[at]),
    step: required(bank[at + 1]),
    subStep: required(bank[at + 2]),
  };
}
export function enterMap(hero: Hero, id: number) {
  hero.map = id;
  const within = (a: number, b: number) => id >= a && id <= b;
  if (within(4200, 4202) || within(9000, 9008)) hero.storyIndex = 1;
  else if (within(1700, 1706) || within(1800, 1808) || within(6000, 6001) || within(7700, 7709))
    hero.storyIndex = 2;
  else if (within(200, 219) || within(7802, 7809)) hero.storyIndex = 3;
  else if (within(2100, 2109) || within(8301, 8303)) hero.storyIndex = 4;
  else hero.storyIndex = 0;
  apply(hero);
}
export function clearFlags(hero: Hero, index: number, chapter: boolean) {
  const at = index * 28;
  if (chapter) hero.storyRecords.fill(0, at + 3, at + 7);
  hero.storyRecords.fill(0, at + (chapter ? 8 : 16), at + 28);
}
export function advance(hero: Hero, index: number, args: number[]) {
  const chapter = required(args[0]),
    step = required(args[1]),
    subStep = required(args[2]);
  const at = index * 28,
    bank = hero.storyRecords;
  const before = required(bank[at]) * 10000 + required(bank[at + 1]) * 100 + required(bank[at + 2]);
  if (before >= chapter * 10000 + step * 100 + subStep) return false;
  if (bank[at] !== chapter || bank[at + 1] !== step) clearFlags(hero, index, bank[at] !== chapter);
  bank.set([chapter, step, subStep], at);
  apply(hero);
  return true;
}

// The first clear freezes the completion percentages and play clocks in the save.
export function firstClear(hero: Hero) {
  const view = new DataView(hero.records.buffer, hero.records.byteOffset + 0x3c);
  if (view.getUint8(0xab) & 1) return;
  const word = (at: number) => view.getUint32(at, true);
  function put(at: number, value: number, mask = 0xffffffff) {
    view.setUint32(0x90 + at, (word(0x90 + at) & ~mask) | (value & mask), true);
  }
  function percentage(value: number, total: number) {
    return Math.max(Number(value > 0), Math.floor((100 * value) / total));
  }
  const members = hero.order.indexOf(0);
  const maxHp = members < 0 ? 0 : hero.party(members).stat("maxHp");
  const alchemy = new DataView(hero.alchemy.buffer, hero.alchemy.byteOffset).getUint32(0, true);
  const collections = word(20);
  put(0, word(0));
  put(4, word(4));
  put(
    8,
    (word(8) & 0x1ffff) |
      (percentage(collections & 511, 307) << 17) |
      (percentage(word(16) >>> 23, 448) << 24),
    0x7fffffff,
  );
  put(
    12,
    (alchemy & 0x1ffff) |
      (percentage(hero.itemCount, 232) << 17) |
      (percentage((collections >>> 18) & 2047, 944) << 24),
    0x7fffffff,
  );
  put(16, (word(16) & 511) | (((word(12) >>> 14) & 16383) << 9), 0x7fffff);
  put(20, (word(8) >>> 24) | (((word(16) >>> 9) & 16383) << 8) | (maxHp << 22));
  put(24, (word(0x40) & 0xffffff) | 0x1000000, 0x1ffffff);
  put(28, hero.gold + hero.bank);
}
