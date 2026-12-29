import type { Hero } from "./hero.ts";
import { addStack, type Item, itemCount, recordObtained, takeItem } from "./items.ts";
import { required } from "./records.ts";
import { type HeroRules, refreshStats } from "./stats.ts";

// Story gifts fill the party's pockets in order before using the bag, unless
// the item requests direct delivery. An existing full stack still counts.
export function reward(hero: Hero, item: Item, count: number) {
  let left = count;
  if (item.category === 8 && !(item.flags & 0x2000000)) {
    for (let i = 0; i < hero.order.length && left; i++) {
      if (hero.party(i).npcKind) continue;
      const held = hero.held(i);
      for (let j = 0; j < held.length && left; j++)
        if (required(held[j]) < 0) {
          held[j] = item.id;
          left--;
        }
    }
  }
  left -= addStack(hero, item, left);
  if (left < count || itemCount(hero, item)) recordObtained(hero, item);
  return count - left;
}
export function surrender(hero: Hero, item: Item, count: number, rules?: HeroRules) {
  let removed = Math.min(count, itemCount(hero, item, true));
  if (removed) takeItem(hero, item, removed, true);
  for (let i = 0; i < hero.order.length && removed < count; i++) {
    const member = hero.party(i),
      eq = member.equipment,
      index = eq.indexOf(item.id);
    if (index < 0) continue;
    const stats = required(rules);
    eq[index] = -1;
    refreshStats(member, stats);
    removed++;
  }
  return removed;
}
