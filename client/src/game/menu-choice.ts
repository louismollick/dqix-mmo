import type { Menu, MenuAction } from "@dqix/wire/menu";
import { FRAME_MS } from "@dqix/wire/messages";

// Only predict changes visible in the selected rows. Healing, replacement
// previews, restrictions and final ordering all come from the next reply.
export function predict(menu: Menu, action: MenuAction) {
  if (action.kind === "itemCategory") {
    menu.lastItems = action.page;
    return;
  }
  const members = menu.members;
  if (action.kind === "moveGear" || action.kind === "discardGear") {
    const stacks = menu.wardrobe.find((w) => w.slot === action.slot)?.stacks;
    if (!stacks) return;
    const i = stacks.findIndex((s) => s.item === action.item),
      from = stacks[i];
    if (!from) return;
    if (action.kind === "discardGear") from.count--;
    else {
      const to = stacks.find((s) => s.count && s.cell === action.cell);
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
    const group = menu.wardrobe.find((w) => w.slot === action.slot);
    if (!group) return;
    const { stacks } = group;
    const next = action.kind === "equip" ? stacks.find((s) => s.item === action.item) : undefined;
    const preview = next?.choices.find((c) => c.member === m.id)?.preview;
    if (action.kind === "equip" && (!preview || !next)) return;
    const old = stacks.find((s) => s.item === current.item);
    if (old?.count === 99) return;
    let cell = 0;
    if (current.item !== null && !old?.count) {
      if (next?.count === 1) cell = next.cell;
      else {
        const occupied = new Set(stacks.filter((s) => s.count).map((s) => s.cell));
        while (occupied.has(cell)) cell++;
        if (cell >= group.capacity) return;
      }
    }
    if (preview) Object.assign(m.total, preview);
    if (next) next.count--;
    if (current.item !== null) {
      if (old) {
        // A queued action may already have reused the empty stack's cell.
        if (!old.count) old.cell = cell;
        old.count++;
      } else
        stacks.push({
          cell,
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
  if (to === "bag" && from.member !== "bag" && stack?.count === 99) return;
  if (from.member === "bag" && replaced && replaced.item !== from.item) {
    if (menu.bag.some((s) => s.item === replaced.item && s.count === 99)) return;
  }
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
  else if (to && dest) {
    // Removing an item from the same hand moves its empty slot back one.
    const index = replaced ? to.index : dest.held.length;
    dest.held[index] = { ...item, index };
  }
}

export const wrap = (i: number, n: number) => (n + (i % n)) % n;

// A fresh press wraps. Held directions stop at the edge, except when paging.
export function stepRow(row: number, step: number, count: number, repeat: boolean) {
  const next = row + step;
  return repeat && (next < 0 || next >= count) ? row : wrap(next, count);
}

// Schedule from the last deadline so a late presentation doesn't slow every
// repeat. After a stall, move once and resume without catching up in a burst.
export class MenuRepeat {
  private next = Infinity;
  private interval = 0;
  start(now: number, delay = 20, rate = 10) {
    this.next = now + delay * FRAME_MS;
    this.interval = rate * FRAME_MS;
  }
  due(now: number) {
    if (now < this.next) return false;
    this.next += this.interval;
    if (this.next <= now) this.next = now + this.interval;
    return true;
  }
}
