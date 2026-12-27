import type {
  InventoryAction,
  Menu,
  MenuAction,
  MenuRefusal,
  NativeChoice,
  Slot,
  Source,
  Use,
} from "@dqix/wire/menu";

export type { Menu, MenuAction, MenuRefusal, Slot } from "@dqix/wire/menu";

import { BUTTONS, type Console } from "./console.ts";
import { readVitals } from "./vitals.ts";

const state = 0x020f33d8;
const party = state + 0x2a04;
const wardrobe = party + 0x1d4;

export function mayOpen(c: Console) {
  return !c.fieldMenu && !!(c.game.field_menu() & 1);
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

const categories = Object.keys(slots) as Slot[];

const tactics = [0, 1, 2, 3, 4, 5] as const;

const rows = ["front", "back"] as const;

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

export function readMenu(c: Console): Menu | null {
  return onMenuStack(c, () => snapshot(c));
}

function menuAccess(c: Console) {
  const access = c.game.field_menu();
  return (c.fieldMenu ? access & 16 && !c.fieldMenu.closing : access & 1) ? access : 0;
}

function snapshot(c: Console): Menu | null {
  const access = menuAccess(c);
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
    const list = c.game.field_actions(member.id);
    if (!list) return null;
    const bonus = (n: number) => half(list + n * 2);
    const statusFlags = word(word(actor + 0x130));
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
    const current = preview(c, member.id, -1);
    if (!current) return null;
    members.push({
      ...member,
      selectable,
      held,
      base: stats(view, at + 0x91c),
      seeds: stats(view, at + 0x850 + member.vocation * 12),
      total: {
        ...stats(view, at),
        ...current,
        hp: member.hpMax,
        mp: member.mpMax,
        attack: half(at + 0x70),
        defence: half(at + 0x72),
      },
      experience: word(at + 0x138 + 4 * member.vocation),
      female: !!(view.getUint8(at + 0x49c) & 1),
      style: half(at + 0x0c) & 1023,
      // The order shown by Attributes is GetVocationSkill's five table entries.
      vocationSkills: Array.from({ length: 5 }, (_, i) => {
        const id = view.getUint8(0x020ee748 + 5 * member.vocation + i);
        return { id, points: view.getUint8(at + 0x464 + id) };
      }).filter((s) => s.id !== 0),
      statusFlags,
      reachable: !!word(list + 20),
      actions,
      skillBonuses: {
        strength: bonus(0),
        agility: bonus(1),
        resilience: bonus(2),
        deftness: bonus(3),
        charm: bonus(4),
        magicalMending: bonus(5),
        magicalMight: bonus(6),
        hp: bonus(7),
        mp: bonus(8),
      },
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
  type Member = (typeof members)[number];
  const reachable = owners.filter((m) => m.reachable);
  const living = reachable.filter((m) => !(m.statusFlags & 1)).map((m) => m.id);
  const fallen = reachable.filter((m) => m.statusFlags & 1).map((m) => m.id);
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
      use: effect ? { party: scope === "party", ...options(scope, holder) } : null,
      discardable: !!discard,
      confirmTwice: discard === 2,
      keepWhenOrganising: !!(flags & (1 << 20)),
    };
  }
  return {
    gold: word(party + 0xf6c),
    members: members.map((member) => ({
      ...member,
      held: member.held.map((h) => ({ ...h, ...itemRules(h.item, member) })),
      actions: member.actions.map((a) => ({ ...a, ...options(a.scope, member, a.cost) })),
    })),
    bag: bag(party).map((stack) => ({ ...stack, ...itemRules(stack.item) })),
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
  if (action.kind === "nativeMember") {
    const index = members.findIndex((m) => m.id === action.member);
    if (index < 0) return;
    if (action.page === "attributes")
      return [
        [1, 2],
        [14, index],
      ];
    return members.length === 1
      ? [[1, 1]]
      : [
          [1, 1],
          [2, index],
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
    ];
  }
  switch (action.page) {
    case "records":
      return menu.records ? [[1, 4]] : undefined;
    case "party":
      return [
        [1, 2],
        [14, members.length],
      ];
    case "bag":
      return menu.bag.length
        ? [
            [1, 0],
            [3, 0],
            [4, members.length],
          ]
        : undefined;
    case "important":
      return [
        [1, 0],
        [3, 1],
      ];
    case "maps":
      return [
        [1, 0],
        [3, 2],
      ];
    case "colours":
      return [
        [1, 5],
        [21, 1],
      ];
    default: {
      const rows = [
        "heal",
        "tactics",
        ...(menu.skills ? ["skills"] : []),
        "tricks",
        "profile",
        "volume",
        "save",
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
  if (!menu || !c.fieldMenu || c.game.field_root() <= 0) return "closed";
  if (
    action.kind === "nativeMember" ||
    action.kind === "nativePage" ||
    action.kind === "nativeSpell" ||
    action.kind === "nativeItem"
  ) {
    const path = route(menu, action);
    if (!path) return "choice";
    c.fieldMenu.route = { path, ticks: 0 };
    return;
  }
  if (action.kind === "cast" || action.kind === "use" || action.kind === "healAll")
    return use(c, menu, action);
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
    default:
      return "choice";
  }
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

export type MenuCommand = "open" | "close" | MenuAction;
export type MenuSession = {
  ticks: number;
  ready: boolean;
  closing: boolean;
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
  if (!c.fieldMenu) {
    if (command !== "open" || !mayOpen(c)) {
      answer(id, "closed");
      return 0;
    }
    c.fieldMenu = { ticks: 0, ready: false, closing: false };
    return BUTTONS.x;
  }
  const session = c.fieldMenu;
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
    const selected = c.game.field_pick(...step);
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
// Hash the four member records and inventory in place, without encoding a menu.
export function menuRevision(c: Console) {
  const access = menuAccess(c);
  if (!access) return null;
  const hash = (at: number, size: number, seed: bigint) =>
    Bun.hash.wyhash(c.memory.subarray(at, at + size), seed);
  let value = hash(state + 0x474, 4 * 0x964, BigInt((access & 14) | (c.receiveParty ? 32 : 0)));
  value = hash(party, 0xf80, value);
  value = hash(state + 0x5718, 5, value);
  return hash(0x020f8af5, 5, value);
}
