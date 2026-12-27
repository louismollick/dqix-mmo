import type { Console } from "./console.ts";
import { readVitals } from "./vitals.ts";

const state = 0x020f33d8;
const party = state + 0x2a04;
const wardrobe = party + 0x1d4;

export function mayOpen({ game }: Console) {
  return game.field_menu() !== 0;
}

// CalculatePartyMemberStats stores each group in its own 32-bit word.
function stats(view: DataView, at: number) {
  const part = (n: number) => (view.getUint32(at + 4 * Math.floor(n / 3), true) >>> ((n % 3) * 10)) & 1023;
  return {
    strength: part(0),
    agility: part(1),
    resilience: part(2),
    deftness: part(3),
    charm: part(4),
    magicalMending: part(5),
    magicalMight: part(6),
    hp: part(7),
    mp: part(8),
  };
}

// A bag has at most one stack of each ROM item. Its index can change when
// the game compacts it. Two identical items in a hand need distinct indices.
function stacks(view: DataView, ids: number, counts: number, capacity: number) {
  const entries = [];
  for (let i = 0; i < capacity; i++) {
    const item = view.getInt16(ids + i * 2, true);
    const count = view.getInt8(counts + i);
    if (item > 0 && count > 0) entries.push({ item, count });
  }
  return entries;
}

const slots = { weapon: 7, shield: 8, torso: 0, legs: 1, head: 6, arms: 4, feet: 5, accessory: 9 };
export type Slot = keyof typeof slots;
const categories = Object.keys(slots) as Slot[];

const tactics = [0, 1, 2, 3, 4, 5] as const;
type Tactic = (typeof tactics)[number];
const rows = ["front", "back"] as const;
type Row = (typeof rows)[number];

function itemRules(c: Console, item: number) {
  const flags = c.game.field_item_flags(item);
  const discard = (flags >>> 14) & 3;
  return { discardable: !!discard, confirmTwice: discard === 2, keepWhenOrganising: !!(flags & (1 << 20)) };
}

function restriction(mask: number) {
  if (mask & 0x100) return "heroOnly";
  if (mask & 0x80) return "gender";
  if (mask & 0x10) return "revocations";
  if (mask & 2) return "vocation";
  if (mask & 1) return "skill";
  return mask & 0x3ff ? "choice" : null;
}

function preview(c: Console, member: number, item: number) {
  const at = c.game.field_preview(member, item);
  if (!at) return null;
  const half = (offset: number) => c.view.getInt16(at + offset, true);
  const rate = (offset: number) => c.view.getFloat32(at + offset, true);
  return {
    attack: half(0),
    defence: half(2),
    deftness: half(4),
    agility: half(6),
    magicalMight: half(8),
    magicalMending: half(10),
    hp: half(12),
    mp: half(14),
    mpAbsorption: rate(16),
    block: rate(20),
    evasion: rate(24),
    critical: rate(28),
  };
}

// Do not leave preview calculations on the suspended game thread's stack.
// Reserve the space above the ROM catalogue, outside the checkpoint ranges.
function onMenuStack<T>({ game }: Console, run: () => T) {
  const saved = game.__stack_pointer.value;
  game.__stack_pointer.value = 0x04080000;
  try {
    return run();
  } finally {
    game.__stack_pointer.value = saved;
  }
}

export function readMenu(c: Console) {
  return onMenuStack(c, () => snapshot(c));
}

function snapshot(c: Console) {
  const access = c.game.field_menu();
  if (!access) return null;
  const vitals = readVitals(c);
  if (!vitals || vitals.battle) return null;
  const { view, memory } = c;
  const word = (at: number) => view.getUint32(at, true);
  const half = (at: number) => view.getInt16(at, true);
  const bag = (at: number) => stacks(view, word(at), word(at + 4), half(at + 8));
  const own = memory.subarray(state + 0x5718, state + 0x5718 + view.getUint8(state + 0x571c));
  const members = [];
  for (const member of vitals.members) {
    const actor = word(state + 8 + member.id * 4);
    if (!actor) return null;
    const at = word(actor + 0x150);
    if (!at || half(at + 0x568) !== member.id) return null;
    // SetupFieldMenu builds the selection list from GetOwnPartyOrder,
    // excluding temporary followers. Never grant another seat control.
    const selectable = own.includes(member.id) && !word(actor + 0x1c4) && (!c.receiveParty || member.hero);
    const held = [];
    for (let index = 0; index < 8; index++) {
      const item = half(at + 0x454 + index * 2);
      if (item > 0) held.push({ index, item, ...itemRules(c, item) });
    }
    const position = (view.getUint8(word(actor + 0x134) + 0x3f) >> 6) & 1;
    members.push({
      ...member,
      selectable,
      held,
      base: stats(view, at + 0x91c),
      seeds: stats(view, at + 0x850 + member.vocation * 12),
      total: {
        ...stats(view, at),
        hp: member.hpMax,
        mp: member.mpMax,
        attack: half(at + 0x70),
        defence: half(at + 0x72),
      },
      experience: word(at + 0x138 + 4 * member.vocation),
      statusFlags: word(word(actor + 0x130)),
      equipment: categories.map((slot) => {
        const item = half(at + 0x488 + 2 * slots[slot]);
        return {
          slot,
          item: item < 0 ? null : item,
          cursed: item >= 0 && !!(c.game.field_restrictions(member.id, item) & 0x400),
        };
      }),
      tactic: member.hero ? null : (tactics.find((id) => id === word(at + 0x94c)) ?? null),
      row: position ? rows[1] : rows[0],
    });
  }
  const owners = members.filter((member) => member.selectable);
  return {
    gold: word(party + 0xf6c),
    members,
    bag: bag(party).map((stack) => ({ ...stack, ...itemRules(c, stack.item) })),
    bagCapacity: half(party + 8),
    important: bag(party + 0xe04),
    wardrobe: categories.map((slot, category) => ({
      slot,
      stacks: stacks(
        view,
        word(wardrobe + 0xbd0 + category * 4),
        word(wardrobe + 0xbf0 + category * 4),
        half(wardrobe + 0xc10 + category * 2),
      ).map(({ item, count }) => {
        let cursed = false;
        const choices = owners.map(({ id, equipment }) => {
          const mask = c.game.field_restrictions(id, item);
          cursed = !!(mask & 0x400);
          const current = equipment[category];
          const refusal: MenuRefusal | null =
            restriction(mask) ?? (current?.cursed ? "cursed" : current?.item === item ? "unchanged" : null);
          return { member: id, refusal, preview: refusal ? null : preview(c, id, item) };
        });
        return {
          item,
          count,
          cursed,
          choices,
        };
      }),
    })),
    tactics: tactics.map((id) => ({ id, gameString: 0x109c + id })),
    rows,
    records: !!(access & 2),
    skills: !!(access & 4),
    callToArms: !!(access & 8),
  };
}

export type Menu = NonNullable<ReturnType<typeof readMenu>>;
type Source = { member: "bag"; item: number } | { member: number; index: number; item: number };
type Destination = "bag" | { member: number; index: number; item: number | null };
type InventoryAction =
  | { kind: "transfer"; from: Source; to: Destination }
  | { kind: "discard"; from: Source }
  | { kind: "organise"; member: number | "all" };

export type MenuAction =
  | InventoryAction
  | { kind: "equip"; member: number; slot: Slot; item: number }
  | { kind: "unequip"; member: number; slot: Slot }
  | { kind: "setTactics"; member: number; tactic: Tactic }
  | { kind: "setLineup"; member: number; row: Row };

export type MenuRefusal =
  | NonNullable<ReturnType<typeof restriction>>
  | "protected"
  | "cursed"
  | "full"
  | "closed"
  | "member"
  | "hero"
  | "choice"
  | "unchanged";

// Synchronous at a field boundary. In a Visit the caller owns the group
// checkpoint and must advance and commit all seats together.
export function applyMenu(c: Console, action: MenuAction): MenuRefusal | null {
  return onMenuStack(c, () => apply(c, action));
}

function apply(c: Console, action: MenuAction): MenuRefusal | null {
  const menu = snapshot(c);
  if (!menu) return "closed";
  if (action.kind === "transfer" || action.kind === "discard" || action.kind === "organise")
    return inventory(c, menu, action);
  const member = menu.members.find((m) => m.id === action.member);
  if (!member?.selectable) return "member";
  switch (action.kind) {
    case "equip":
    case "unequip": {
      const current = member.equipment.find((piece) => piece.slot === action.slot);
      if (!current) return "choice";
      const category = categories.indexOf(current.slot);
      if (action.kind === "equip") {
        const stack = menu.wardrobe[category]?.stacks.find((s) => s.item === action.item);
        const choice = stack?.choices.find((candidate) => candidate.member === member.id);
        if (!choice) return "choice";
        if (choice.refusal) return choice.refusal;
      } else {
        if (current.cursed) return "cursed";
        if (current.item === null) return "unchanged";
      }
      const result = c.game.field_equip(
        member.id,
        slots[current.slot],
        category,
        action.kind === "equip" ? action.item : -1,
      );
      return result === 1 ? null : result === -1 ? "full" : "choice";
    }
    case "setTactics":
      if (member.hero) return "hero";
      if (!tactics.includes(action.tactic)) return "choice";
      if (member.tactic === action.tactic) return "unchanged";
      c.game.field_tactics(member.id, action.tactic);
      return null;
    case "setLineup":
      if (!rows.includes(action.row)) return "choice";
      if (member.row === action.row) return "unchanged";
      c.game.field_tactics(member.id, -1);
      return null;
  }
}

// A transfer covers moving within a hand, giving to an empty slot, and
// swapping with an occupied slot. Both items must still be where selected.
function inventory(c: Console, menu: Menu, action: InventoryAction): MenuRefusal | null {
  const own = menu.members.filter((m) => m.selectable);
  const counts = new Map(menu.bag.map((s) => [s.item, s.count]));
  function canAdd(item: number) {
    const n = counts.get(item) ?? 0;
    if (n >= 99 || (!n && counts.size >= menu.bagCapacity)) return false;
    counts.set(item, n + 1);
    return true;
  }
  if (action.kind === "organise") {
    const selected = own.filter((m) => action.member === "all" || action.member === m.id);
    if (!selected.length) return "member";
    // The original bag helper silently caps a stack. Check the entire
    // operation first so no item can be lost part way through.
    for (const member of selected)
      for (const held of member.held) if (!held.keepWhenOrganising && !canAdd(held.item)) return "full";
    for (const member of selected) c.game.field_transfer(member.id, 0, 0, -2, 0);
    return null;
  }
  const { from } = action;
  const source =
    from.member === "bag"
      ? menu.bag.find((s) => s.item === from.item)
      : own
          .find((m) => m.id === from.member)
          ?.held.find((h) => h.index === from.index && h.item === from.item);
  if (!source) return "choice";
  const holder = from.member === "bag" ? 4 : from.member;
  const index = from.member === "bag" ? 0 : from.index;
  let to = -1;
  let target = 0;
  if (action.kind === "discard") {
    if (!source.discardable) return "protected";
  } else if (action.to === "bag") {
    if (holder !== 4 && !canAdd(from.item)) return "full";
    to = 4;
  } else {
    const dest = action.to;
    const member = own.find((m) => m.id === dest.member);
    if (!member) return "member";
    to = member.id;
    target = dest.index;
    if (!Number.isInteger(target) || target < 0 || target >= 8) return "choice";
    const replaced = member.held[target]?.item ?? null;
    if (dest.item !== replaced) return "choice";
    if (holder === to && index === target) return "unchanged";
    if (holder === 4 && replaced !== null) {
      if (counts.get(from.item) === 1) counts.delete(from.item);
      else counts.set(from.item, (counts.get(from.item) ?? 0) - 1);
      if (!canAdd(replaced)) return "full";
    }
  }
  return c.game.field_transfer(holder, index, from.item, to, target) ? null : "member";
}
