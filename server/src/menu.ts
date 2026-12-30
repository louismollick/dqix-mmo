import { view as dataView } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type {
  InventoryAction,
  Menu,
  MenuAction,
  MenuRefusal,
  NativeChoice,
  Source,
  Use,
} from "@dqix/wire/menu";
import { slots as categories, isTrade, lineupRows as rows, tactics } from "@dqix/wire/menu";
import { lookOf, slots } from "./appearance.ts";
import { discoveries } from "./item-sources.ts";
import { attributes, preview } from "./menu-attributes.ts";
import { merchant, trade } from "./merchant.ts";

export type { Menu, MenuAction, MenuRefusal, Slot } from "@dqix/wire/menu";
export { slots } from "./appearance.ts";

import { BUTTONS, type Console } from "./console.ts";
import { heroSlot, readVitals } from "./vitals.ts";

const state = 0x020f33d8;
const party = state + 0x2a04;
// GetTreasureMapCount reads the first byte of the live list, including buried maps.
const maps = state + 0x64f4;
const important = party + 0xe04;
const wardrobe = party + 0x1d4;

export function mayOpen(c: Console) {
  return !c.fieldMenu && !!(c.game.field_menu() & 1);
}

// A bag has at most one stack of each ROM item. Its index can change when
// the game compacts it. Two identical items in a hand need distinct indices.
function stacks(view: DataView, ids: number, counts: number, capacity: number) {
  const entries = [];
  for (let i = 0; i < capacity; i++) {
    const item = view.getInt16(ids + i * 2, true);
    const count = view.getInt8(counts + i);
    if (item > 0 && count > 0) entries.push({ item, count, cell: i });
  }
  return entries;
}

function restriction(mask: number) {
  if (mask & 0x100) return "heroOnly";
  if (mask & 0x80) return "gender";
  if (mask & 0x10) return "revocations";
  if (mask & 2) return "vocation";
  if (mask & 1) return "skill";
  return mask & 0x3ff ? "choice" : null;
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

export function readMenu(c: Console): Menu | null {
  return onMenuStack(c, () => snapshot(c));
}

function menuAccess(c: Console) {
  if (!c.fieldMenu && c.game.shop_root()) return 32;
  const access = c.game.field_menu();
  return (c.fieldMenu ? access & 16 && !c.fieldMenu.closing : access & 1) ? access : 0;
}

// UpdateItemCategoryWindow records the last confirmed row on the local Hero,
// even when the bag is empty. The window itself always opens on the first row.
function itemCategory(view: DataView) {
  const hero = heroSlot(view);
  if (hero >= 4) return;
  const actor = view.getUint32(state + 8 + 4 * hero, true);
  const member = actor && view.getUint32(actor + 0x150, true);
  if (member && view.getUint16(member + 0x568, true) === hero) return member + 0x95a;
}

function snapshot(c: Console): Menu | null {
  const access = menuAccess(c);
  if (!access) return null;
  const vitals = readVitals(c, access === 32);
  if (!vitals || vitals.battle) return null;
  const { view, memory } = c;
  const word = (at: number) => view.getUint32(at, true);
  const half = (at: number) => view.getInt16(at, true);
  const own = memory.subarray(state + 0x5718, state + 0x5718 + view.getUint8(state + 0x571c));
  const members = [];
  const living: number[] = [],
    fallen: number[] = [];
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
    const list = c.game.field_actions(member.id);
    if (!list) return null;
    const statusFlags = word(word(actor + 0x130));
    if (selectable && word(list + 20)) (statusFlags & 1 ? fallen : living).push(member.id);
    const actions = [];
    const count = selectable ? half(list + 18) : 0;
    for (let i = 0; i < count; i++) {
      const row = list + 24 + i * 4;
      const id = half(row);
      actions.push({
        id,
        cost: view.getUint8(row + 2),
        ability: view.getUint8(row + 3) === 1,
        scope: actionScope(id),
      } as const);
    }
    const current = preview(c, member.id, -1, access !== 32);
    if (!current) return null;
    // Only these three packed stats are absent from the equipment preview.
    const stat = (n: number) => (word(at + 4 * Math.floor(n / 3)) >>> ((n % 3) * 10)) & 1023;
    members.push({
      ...member,
      ...attributes(c, at, member.vocation, held, list),
      selectable,
      colour: half(0x02109dcc + 32 * (view.getUint8(at + 0x56a) & 15) + 30),
      appearance: lookOf(c, at),
      held,
      total: {
        strength: stat(0),
        resilience: stat(2),
        charm: stat(4),
        ...current,
        hp: member.hpMax,
        attack: half(at + 0x70),
        defence: half(at + 0x72),
      },
      female: !!(view.getUint8(at + 0x49c) & 1),
      style: half(at + 0x0c) & 1023,
      statusFlags,
      actions,
      equipment: categories.map((slot) => {
        const item = half(at + 0x488 + 2 * slots[slot]);
        return {
          slot,
          item: item < 0 ? null : item,
          vocations: item >= 0 ? c.game.field_vocations(item) : 0,
          cursed: item >= 0 && !!(c.game.field_restrictions(member.id, item) & 0x400),
        };
      }),
      tactic: member.hero ? null : (tactics.find((id) => id === word(at + 0x94c)) ?? null),
      row: position ? rows[1] : rows[0],
    });
  }
  const owners = members.filter((member) => member.selectable);
  type Member = (typeof members)[number];
  function options(scope: ReturnType<typeof actionScope>, caster?: Member, cost = 0) {
    const targets =
      scope === "self" && caster
        ? [caster.id]
        : scope === "living"
          ? living
          : scope === "fallen"
            ? fallen
            : [];
    let disabled: MenuRefusal | null = null;
    if (scope === "native") disabled = "native";
    else if (caster && !caster.selectable) disabled = "anotherSeat";
    else if (caster && caster.statusFlags & 1) disabled = "dead";
    else if (caster && caster.mp < cost) disabled = "mp";
    else if (scope === "party" && c.receiveParty) disabled = "anotherSeat";
    else if (scope !== "party" && !targets.length) disabled = "target";
    return { targets, disabled };
  }
  const sources = discoveries(c);
  function itemRules(item: number, holder?: Member) {
    const flags = c.game.field_item_flags(item);
    const discard = (flags >>> 14) & 3;
    const effect = c.game.field_effect(item);
    const scope = !effect
      ? "native"
      : effect >> 12 === 3
        ? "party"
        : ((effect >> 5) & 127) === 18
          ? "fallen"
          : "living";
    return {
      ...sources(item),
      use: effect ? { party: scope === "party", ...options(scope, holder) } : null,
      discardable: !!discard,
      confirmTwice: discard === 2,
    };
  }
  const category = itemCategory(view);
  const last = category && half(category);
  const menu: Menu = {
    lastItems: last === 1 ? "important" : last === 2 ? "maps" : "everyday",
    bank: word(party + 0xf68),
    medals: word(party + 0xf74),
    minutes: half(state + 0x7540) * 60 + view.getUint8(state + 0x7542),
    gold: word(party + 0xf6c),
    members: members.map((member) => {
      const { statusFlags: _, ...shown } = member;
      return {
        ...shown,
        held: member.held.map((h) => ({ ...h, ...itemRules(h.item, member) })),
        actions: member.actions.map((a) => ({ ...a, ...options(a.scope, member, a.cost) })),
      };
    }),
    important: stacks(view, word(important), word(important + 4), half(important + 8)).map(
      ({ item, count }) => ({
        item,
        count,
        ...sources(item),
      }),
    ),
    bag: stacks(view, word(party), word(party + 4), half(party + 8)).map(({ item, count }) => ({
      item,
      count,
      ...itemRules(item),
    })),
    wardrobe: categories.map((slot, category) => ({
      slot,
      capacity: half(wardrobe + 0xc10 + category * 2),
      stacks: stacks(
        view,
        word(wardrobe + 0xbd0 + category * 4),
        word(wardrobe + 0xbf0 + category * 4),
        half(wardrobe + 0xc10 + category * 2),
      ).map(({ item, count, cell }) => {
        let cursed = false;
        const choices = owners.map(({ id, equipment }) => {
          const mask = c.game.field_restrictions(id, item);
          cursed = !!(mask & 0x400);
          const current = equipment[category];
          const refusal: MenuRefusal | null =
            restriction(mask) ?? (current?.cursed ? "cursed" : current?.item === item ? "unchanged" : null);
          return { member: id, refusal, preview: refusal ? null : preview(c, id, item, access !== 32) };
        });
        return {
          item,
          count,
          cell,
          vocations: c.game.field_vocations(item),
          discard: (c.game.field_item_flags(item) >>> 14) & 3,
          cursed,
          choices,
        };
      }),
    })),
    tactics: tactics.map((id) => ({ id, gameString: 0x109c + id })),
    maps: view.getUint8(maps) !== 0,
    records: !!(access & 2),
    skills: !!(access & 4),
    callToArms: !!(access & 8),
  };
  if (access === 32) {
    const shop = merchant(c, menu);
    if (!shop) return null;
    menu.shop = shop;
  }
  return menu;
}

// These branches of UseFieldAction resolve without starting a second task.
function actionScope(id: number) {
  switch (id) {
    case 0x1e:
    case 0x1f:
    case 0x20:
    case 0x21:
    case 0xd1:
    case 0x23:
      return "living";
    case 0x26:
    case 0x27:
      return "fallen";
    case 0x22:
    case 0x310:
      return "party";
    case 0xa2:
    case 0xa4:
      return "self";
    default:
      return "native";
  }
}

type Step = [page: number, row: number];
function route(menu: Menu, action: NativeChoice): Step[] | undefined {
  const members = menu.members.filter((m) => m.selectable);
  if (action.kind === "nativeColour") {
    const index = members.findIndex((m) => m.id === action.member);
    if (index < 0) return;
    return [
      [1, 5],
      [21, 1],
      [24, 2 * (members.length + 1) + index],
    ];
  }
  if (action.kind === "nativeSpell") {
    const index = members.findIndex((m) => m.id === action.member);
    const spell = members[index]?.actions.findIndex((a) => a.id === action.action && a.scope === "native");
    if (spell === undefined || spell < 0) return;
    return [
      [1, 3],
      [16, index],
      [17, spell],
    ];
  }
  if (action.kind === "nativeItem") {
    const from = action.from;
    if (!sourceItem(menu, from)) return;
    const bag = from.member === "bag";
    const index = bag ? members.length : members.findIndex((m) => m.id === from.member);
    const row = bag ? menu.bag.findIndex((s) => s.item === from.item) : from.index;
    if (index < 0 || row < 0) return;
    return [
      [1, 0],
      [3, 0],
      [4, index],
      [5, row],
      [6, 0],
    ];
  }
  switch (action.page) {
    case "records":
      return menu.records ? [[1, 4]] : undefined;
    case "maps":
      if (!menu.maps) return;
      return [
        [1, 0],
        [3, 2],
      ];
    default: {
      const rows = [
        "heal",
        "tactics",
        ...(menu.skills ? ["skills"] : []),
        "tricks",
        "profile",
        "volume",
        null, // The native menu still counts Quick Save before Call to Arms.
        ...(menu.callToArms ? ["call"] : []),
      ];
      const index = rows.indexOf(action.page);
      if (index >= 2)
        return [
          [1, 5],
          [21, index],
        ];
    }
  }
}

function apply(c: Console, action: MenuAction): MenuRefusal | null | undefined {
  const menu = snapshot(c);
  if (!menu || !c.fieldMenu || c.game.field_root() <= 0 || isTrade(action)) return "closed";
  if (
    action.kind === "nativeColour" ||
    action.kind === "nativePage" ||
    action.kind === "nativeSpell" ||
    action.kind === "nativeItem"
  ) {
    const path = route(menu, action);
    if (!path) return "choice";
    c.fieldMenu.route = { path, ticks: 0 };
    return;
  }
  if (action.kind === "itemCategory") {
    const at = itemCategory(c.view);
    if (!at) return "member";
    c.view.setInt16(at, action.page === "important" ? 1 : 0, true);
    return null;
  }
  if (action.kind === "cast" || action.kind === "use" || action.kind === "healAll")
    return use(c, menu, action);
  if (action.kind === "transfer" || action.kind === "discard" || action.kind === "organise")
    return inventory(c, menu, action);
  if (
    action.kind === "sortBag" ||
    action.kind === "sortGear" ||
    action.kind === "moveGear" ||
    action.kind === "discardGear"
  )
    return arrange(c, menu, action);
  if (
    action.kind === "allocate" ||
    action.kind === "mapChoice" ||
    action.kind === "setColour" ||
    action.kind === "setProfile" ||
    action.kind === "setVolume" ||
    action.kind === "assignTrick"
  )
    return "native";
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
    default:
      return "choice";
  }
}

// These are the game's two parallel arrays (item number and quantity).
// Native Move and Discard leave holes. Only Sort packs the whole category.
function arrange(
  c: Console,
  menu: Menu,
  action: Extract<MenuAction, { kind: "sortBag" | "sortGear" | "moveGear" | "discardGear" }>,
): MenuRefusal | null {
  const cat = action.kind === "sortBag" ? -1 : categories.indexOf(action.slot);
  const gear = menu.wardrobe[cat]?.stacks;
  if (action.kind !== "sortBag" && !gear) return "choice";
  const list = gear ?? menu.bag;
  const length = gear ? c.view.getUint16(wardrobe + 0xc10 + cat * 2, true) : c.view.getInt16(party + 8, true);
  const ids = c.view.getUint32(gear ? wardrobe + 0xbd0 + cat * 4 : party, true);
  const counts = c.view.getUint32(gear ? wardrobe + 0xbf0 + cat * 4 : party + 4, true);
  const write = (cell: number, stack?: { item: number; count: number }) => {
    c.view.setInt16(ids + cell * 2, stack?.count ? stack.item : -1, true);
    c.view.setInt8(counts + cell, stack?.count ?? 0);
  };
  if (action.kind === "moveGear" || action.kind === "discardGear") {
    const source = gear?.find((s) => s.item === action.item);
    if (!gear || !source) return "choice";
    if (action.kind === "moveGear") {
      if (action.cell < 0 || action.cell >= length || source.cell === action.cell) return "choice";
      const target = gear.find((s) => s.cell === action.cell);
      if ((target?.item ?? null) !== action.to) return "choice";
      write(source.cell, target);
      write(action.cell, source);
    } else {
      if (source.discard !== 1 && source.discard !== 2) return "protected";
      write(source.cell, { item: source.item, count: source.count - 1 });
    }
    return null;
  }
  if (action.kind === "sortGear" && !menu.members.some((m) => m.id === action.member && m.selectable))
    return "member";
  if (action.kind === "sortGear" && action.by === "equippable") {
    const rank = (s: Menu["wardrobe"][number]["stacks"][number]) =>
      Number(!!restriction(c.game.field_restrictions(action.member, s.item)));
    gear?.sort((a, b) => rank(a) - rank(b));
  } else {
    // The localized item sort archive has separate ranks for type and name.
    const lang = c.view.getUint32(c.game.gInput.value + 28, true);
    const bytes = unfold(c.models.program.rom.file("data/prm/itemsort.gp2"))[
      [3, 2, 0, 4, 1][lang - 1] ?? 3
    ]?.()[0];
    if (!bytes) return "choice";
    const table = dataView(bytes),
      ranks = new Map<number, number>();
    for (let at = 48; at + 20 <= table.getUint32(4, true); at += 28)
      ranks.set(
        table.getUint16(at, true),
        table.getUint16(at + (action.by === "name" ? 8 : 4), true) * 65536 - at,
      );
    list.sort((a, b) => (ranks.get(a.item) ?? Infinity) - (ranks.get(b.item) ?? Infinity));
  }
  for (let i = 0; i < length; i++) write(i, list[i]);
  return null;
}

function sourceItem(menu: Menu, from: Source) {
  return from.member === "bag"
    ? menu.bag.find((s) => s.item === from.item)
    : menu.members
        .find((m) => m.selectable && m.id === from.member)
        ?.held.find((h) => h.index === from.index && h.item === from.item);
}

// A transfer covers moving within a hand, giving to an empty slot, and
// swapping with an occupied slot. Both items must still be where selected.
function inventory(c: Console, menu: Menu, action: InventoryAction): MenuRefusal | null {
  const own = menu.members.filter((m) => m.selectable);
  const counts = new Map(menu.bag.map((s) => [s.item, s.count]));
  function canAdd(item: number) {
    const n = counts.get(item) ?? 0;
    if (n >= 99 || (!n && counts.size >= c.view.getInt16(party + 8, true))) return false;
    counts.set(item, n + 1);
    return true;
  }
  if (action.kind === "organise") {
    const selected = own.filter((m) => action.member === "all" || action.member === m.id);
    if (!selected.length) return "member";
    // The original bag helper silently caps a stack. Check the entire
    // operation first so no item can be lost part way through.
    for (const member of selected)
      for (const { item } of member.held)
        if (!(c.game.field_item_flags(item) & (1 << 20)) && !canAdd(item)) return "full";
    for (const member of selected) c.game.field_transfer(member.id, 0, 0, -2, 0);
    return null;
  }
  const { from } = action;
  const source = sourceItem(menu, from);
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

function use(c: Console, menu: Menu, action: Use): MenuRefusal | null | undefined {
  // A refused selection never queues a wireless request. Revalidate it
  // on the group tick that grants the lock, before applying any effects.
  function requestLock() {
    const session = c.fieldMenu;
    if (!session || !c.receiveParty || session.waiting) return false;
    c.game.field_lock(1);
    session.waiting = 1;
    return true;
  }
  if (action.kind === "healAll") {
    const result = c.game.field_use(0, 0, 0, -2);
    if (result < 0) throw Error("Heal All did not finish");
    return result ? null : "noEffect";
  }
  const target = menu.members.find((m) => m.id === action.target);
  if (target && !target.selectable) return "anotherSeat";
  if (action.kind === "cast") {
    const caster = menu.members.find((m) => m.id === action.member);
    if (!caster?.selectable) return "member";
    const spell = caster.actions.find((a) => a.id === action.action);
    if (!spell) return "choice";
    if (spell.disabled) return spell.disabled;
    if (spell.scope === "party" ? action.target !== "party" : !target || !spell.targets.includes(target.id))
      return "target";
    if (requestLock()) return undefined;
    const result = c.game.field_use(caster.id, target?.id ?? caster.id, spell.id, -1);
    if (result === -2) return "full";
    return result ? null : "noEffect";
  }
  const { from } = action;
  const item = sourceItem(menu, from);
  if (!item) return "choice";
  if (!item.use) return "native";
  if (item.use.disabled) return item.use.disabled;
  if (item.use.party ? action.target !== "party" : !target || !item.use.targets.includes(target.id))
    return "target";
  const holder = from.member === "bag" ? 4 : from.member;
  const index = from.member === "bag" ? 0 : from.index;
  if (requestLock()) return undefined;
  return c.game.field_use(holder, target?.id ?? 0, from.item, index) ? null : "noEffect";
}

export type MenuCommand = "resume" | "open" | "close" | MenuAction;
export type MenuSession = {
  ticks: number;
  ready: boolean;
  closing: boolean;
  returning?: number;
  pending?: MenuAction;
  pendingId?: string;
  route?: { path: Step[]; ticks: number };
  waiting?: number;
};

// Journal these just like a key press. A Visit consumes them on the shared
// clock. A queued choice is validated again only when it can run.
export const openMenu = { buttons: 0, menu: "open" } as const;
export const closeMenu = { buttons: 0, menu: "close" } as const;
export const submitMenu = (menu: MenuAction) => ({ buttons: 0, menu });

export function advanceMenu(c: Console, command?: MenuCommand, id?: string) {
  function answer(key: string | undefined, reason: MenuRefusal | null) {
    if (key) c.menuResults.push({ id: key, reason });
    c.menuResult = reason;
  }
  if (typeof command === "object" && isTrade(command)) {
    const action = command;
    answer(
      id,
      onMenuStack(c, () => trade(c, snapshot(c), action)),
    );
    return 0;
  }
  const fade = c.view.getUint16(0x0400106c, true) & 31;
  if (!c.fieldMenu) {
    if (command === "resume" && c.game.field_root() > 0) {
      // The graphics can trail the prompt. Publish the root before holding it.
      c.fieldMenu = { ticks: 0, ready: true, closing: false, returning: 6 };
      return 0;
    }
    if (command !== "open" || !mayOpen(c)) {
      answer(id, "closed");
      return 0;
    }
    // X is usable before the map has finished fading back in. Keep
    // sending pictures on an immediate reopen until the map is bright.
    c.fieldMenu = { ticks: 0, ready: false, closing: false, ...(fade && { returning: 6 }) };
    return BUTTONS.x;
  }
  const session = c.fieldMenu;
  if (session.returning && !fade) session.returning--;
  const root = c.game.field_root();
  if (command === "close" || (session.ready && root <= 0 && !session.route)) session.closing = true;
  if (typeof command === "object") {
    if (session.closing) answer(id, "closed");
    else if (session.pending) answer(id, "busy");
    else {
      session.pending = command;
      if (id) session.pendingId = id;
    }
  }
  function finish(reason: MenuRefusal | null | undefined) {
    if (reason === undefined) return;
    answer(session.pendingId, reason);
    delete session.pending;
    delete session.pendingId;
  }
  if (session.route) {
    const route = session.route;
    const step = route.path[0];
    if (session.closing || !step || ++session.ticks > 120) {
      finish("closed");
      c.fieldMenu = null;
      return 0;
    }
    // Loading the map can skip an input sample at full black. Once the
    // fade-in starts the list accepts input, even while the map is dim.
    if (session.returning && fade === 16) return 0;
    // The Items window redraws its cursor only on a button move. From
    // the first item, Up wraps to Maps.
    const move = step[0] === 3 && step[1] !== 0 && route.ticks < 2;
    const selected = move && route.ticks ? 1 : c.game.field_pick(step[0], move ? 0 : step[1]);
    if (selected < 0) {
      route.path.shift();
      if (route.ticks < 5 || !route.path.length) {
        finish(route.ticks < 5 ? "closed" : null);
        c.fieldMenu = null;
      }
      route.ticks = 0;
      return 0;
    }
    if (!selected) return 0;
    // Release before the next page. Each original window has a tick to
    // rebuild its highlighted row and description before accepting A.
    route.ticks++;
    if (move) return BUTTONS.up;
    return route.ticks === 5 || route.ticks === 6 ? BUTTONS.a : 0;
  }
  if (session.closing && session.pending) finish("closed");
  session.ticks++;
  // Drain a pending request even on disconnect. Releasing before the
  // owner is known could leave a lock behind on the other seats.
  if (session.waiting) {
    const result = c.game.field_lock(0);
    if (!result && ++session.waiting < 120) return 0;
    const action = session.pending;
    if (!session.closing && result > 0 && action) finish(onMenuStack(c, () => apply(c, action)));
    else if (!session.closing) finish("busy");
    c.game.field_lock(-1);
    delete session.waiting;
    if (!session.closing) return 0;
    session.ticks = 0;
  }
  if (
    root === -2 ||
    (root === 0 && ((session.closing && c.game.field_menu() & 1) || session.ticks >= 30)) ||
    session.ticks >= 120
  ) {
    finish("closed");
    c.fieldMenu = null;
    return 0;
  }
  // Field controls are sampled every other game tick. Never send a
  // second press, or let a closing B reach the next prompt.
  if (root <= 0) return !session.ready && !session.closing && session.ticks === 1 ? BUTTONS.x : 0;
  session.ready = true;
  if (session.closing) return session.ticks % 6 <= 3 ? BUTTONS.b : 0;
  session.ticks = 0;
  const action = session.pending;
  if (!action) return 0;
  finish(onMenuStack(c, () => apply(c, action)));
  return 0;
}

// A hint for reusing a snapshot, never proof that a submitted choice is valid.
// Hash member records and inventory in place, without encoding a menu.
export function menuRevision(c: Console) {
  const access = menuAccess(c);
  if (!access) return null;
  const hash = (at: number, size: number, seed: bigint) =>
    Bun.hash.wyhash(c.memory.subarray(at, at + size), seed);
  let value = BigInt((access & 14) | (c.receiveParty ? 32 : 0));
  if (access === 32 && c.receiveParty) {
    // A Visit merchant serves only this Hero. Remote equipment updates
    // must not replace the offer while the player is browsing.
    const hero = heroSlot(c.view);
    for (let i = 0; i < 4; i++) {
      const at = state + 0x474 + i * 0x964;
      if (c.view.getUint16(at + 0x568, true) === hero) value = hash(at, 0x964, value);
    }
  } else value = hash(state + 0x474, 4 * 0x964, value);
  value = hash(maps, 1, value);
  value = hash(party, 0xf80, value);
  value = hash(state + 0x5718, 5, value);
  if (access === 32) {
    const shop = c.game.shop_root();
    value = hash(shop + 0x835, 0x3c, value);
    value = hash(shop + 0x101c, 0x1a, value);
  }
  return hash(0x020f8af5, 5, value);
}
