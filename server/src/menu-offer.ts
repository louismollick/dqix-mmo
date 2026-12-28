import {
  type BagRow,
  type Gear,
  type MenuChanges,
  type PackedGear,
  type PackedItem,
  previewKeys,
} from "@dqix/wire/facts";
import type { Menu } from "@dqix/wire/menu";

function packGear(g: Gear): PackedGear {
  return [
    g.item,
    g.count,
    g.cell,
    g.vocations,
    g.discard,
    g.cursed,
    g.choices.map(({ member, refusal, preview }) => [
      member,
      refusal,
      preview && previewKeys.map((k) => preview[k]),
    ]),
  ];
}
function packItem(b: BagRow): PackedItem {
  return [b.item, b.count, b.places, b.drops, b.use, b.discardable, b.confirmTwice];
}
function rows<T, P>(before: T[] | undefined, after: T[], key: (value: T) => number, pack: (value: T) => P) {
  const previous = new Map(before?.map((v) => [key(v), v]));
  return after.map((v) => (Bun.deepEquals(previous.get(key(v)), v) ? key(v) : pack(v)));
}

// Compare only when the game's revision hint changes, or after a choice.
// Unchanged domains cost nothing, even on a large completed save.
export function menuChanges(before: Menu | undefined, next: Menu) {
  const { members, bag, wardrobe, shop, ...summary } = next;
  const changes: MenuChanges = {};
  for (const k of Object.keys(summary) as (keyof typeof summary)[]) {
    if (!Bun.deepEquals(before?.[k], summary[k])) Object.assign(changes, { [k]: summary[k] });
  }
  if (!Bun.deepEquals(before?.members, members))
    changes.members = rows(
      before?.members,
      members,
      (m) => m.id,
      (m) => m,
    );
  if (!Bun.deepEquals(before?.bag, bag)) changes.bag = rows(before?.bag, bag, (b) => b.item, packItem);
  const gear = wardrobe.flatMap((group, i) => {
    const prior = before?.wardrobe[i];
    return Bun.deepEquals(prior, group)
      ? []
      : [{ ...group, stacks: rows(prior?.stacks, group.stacks, (s) => s.item, packGear) }];
  });
  if (gear.length) changes.wardrobe = gear;
  if (!Bun.deepEquals(before?.shop, shop)) changes.shop = shop ?? null;
  return changes;
}
