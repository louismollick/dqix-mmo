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

export function readMenu(c: Console) {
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
      if (item > 0) held.push({ index, item });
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
      equipment: categories.map((slot) => ({ slot, item: half(at + 0x488 + 2 * slots[slot]) })),
      tactic: member.hero ? null : (tactics.find((id) => id === word(at + 0x94c)) ?? null),
      row: position ? rows[1] : rows[0],
    });
  }
  return {
    gold: word(party + 0xf6c),
    members,
    bag: bag(party),
    important: bag(party + 0xe04),
    wardrobe: categories.map((slot, category) => ({
      slot,
      stacks: stacks(
        view,
        word(wardrobe + 0xbd0 + category * 4),
        word(wardrobe + 0xbf0 + category * 4),
        half(wardrobe + 0xc10 + category * 2),
      ),
    })),
    tactics: tactics.map((id) => ({ id, gameString: 0x109c + id })),
    rows,
    records: !!(access & 2),
    skills: !!(access & 4),
    callToArms: !!(access & 8),
  };
}

export type Menu = NonNullable<ReturnType<typeof readMenu>>;
export type MenuAction =
  | { kind: "setTactics"; member: number; tactic: Tactic }
  | { kind: "setLineup"; member: number; row: Row };

export type MenuRefusal = "closed" | "member" | "hero" | "choice" | "unchanged";

// Synchronous at a field boundary. In a Visit the caller owns the group
// checkpoint and must advance and commit all seats together.
export function applyMenu(c: Console, action: MenuAction): MenuRefusal | null {
  const menu = readMenu(c);
  if (!menu) return "closed";
  const member = menu.members.find((m) => m.id === action.member);
  if (!member?.selectable) return "member";
  switch (action.kind) {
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
