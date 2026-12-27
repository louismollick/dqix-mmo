import type { Menu, MenuAction } from "@dqix/wire/menu";

// Only predict changes visible in the selected rows. Healing, replacement
// previews, restrictions and final ordering all come from the next reply.
export function predict(menu: Menu, action: MenuAction) {
  const members = menu.members;
  if (action.kind === "moveGear" || action.kind === "discardGear") {
    const stacks = menu.wardrobe.find((w) => w.slot === action.slot)?.stacks;
    if (!stacks) return;
    const i = stacks.findIndex((s) => s.item === action.item),
      from = stacks[i];
    if (!from) return;
    if (action.kind === "discardGear") from.count--;
    else {
      const to = stacks.find((s) => s.cell === action.cell);
      if (to) to.cell = from.cell;
      from.cell = action.cell;
    }
    return;
  }
  if (
    action.kind === "setLineup" ||
    action.kind === "setTactics" ||
    action.kind === "equip" ||
    action.kind === "unequip"
  ) {
    const m = members.find((m) => m.id === action.member);
    if (!m) return;
    if (action.kind === "setLineup") {
      m.row = action.row;
      return;
    }
    if (action.kind === "setTactics") {
      m.tactic = action.tactic;
      return;
    }
    const current = m.equipment.find((e) => e.slot === action.slot);
    if (!current || current.cursed) return;
    const stacks = menu.wardrobe.find((w) => w.slot === action.slot)?.stacks;
    if (!stacks) return;
    const next = action.kind === "equip" ? stacks.find((s) => s.item === action.item) : undefined;
    const preview = next?.choices.find((c) => c.member === m.id)?.preview;
    if (action.kind === "equip" && (!preview || !next)) return;
    if (preview) Object.assign(m.total, preview);
    if (next) next.count--;
    if (current.item !== null) {
      const old = stacks.find((s) => s.item === current.item);
      if (old) old.count++;
      else
        stacks.push({
          cell: next?.count === 0 ? next.cell : Math.max(-1, ...stacks.map((s) => s.cell)) + 1,
          item: current.item,
          count: 1,
          vocations: current.vocations,
          discard: 0,
          cursed: false,
          choices: [],
        });
    }
    current.vocations = next?.vocations ?? 0;
    current.item = next?.item ?? null;
    current.cursed = next?.cursed ?? false;
    return;
  }
  if (action.kind !== "discard" && action.kind !== "transfer") return;
  const { from } = action;
  const source = members.find((m) => m.id === from.member);
  const stack = menu.bag.find((s) => s.item === from.item);
  const item = from.member === "bag" ? stack : source?.held[from.index];
  if (!item || item.item !== from.item) return;
  const to = action.kind === "transfer" ? action.to : undefined;
  const dest = to && to !== "bag" ? members.find((m) => m.id === to.member) : undefined;
  const replaced = to && to !== "bag" ? dest?.held[to.index] : undefined;
  function add(value: typeof item) {
    if (!value) return;
    const existing = menu.bag.find((s) => s.item === value.item);
    if (existing) existing.count++;
    else menu.bag.push({ ...value, count: 1 });
  }
  if (from.member !== "bag" && source) {
    if (replaced) source.held[from.index] = { ...replaced, index: from.index };
    else {
      source.held.splice(from.index, 1);
      source.held.forEach((v, i) => {
        v.index = i;
      });
    }
  } else if (stack) {
    if (!--stack.count) menu.bag.splice(menu.bag.indexOf(stack), 1);
    add(replaced);
  }
  if (to === "bag") add(item);
  else if (to && dest) dest.held[to.index] = { ...item, index: to.index };
}

export const wrap = (i: number, n: number) => (n + (i % n)) % n;
