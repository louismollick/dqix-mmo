import { string } from "@dqix/rom/strings";
import type {
  Allocation,
  FieldWindow,
  MapDetail,
  MapList,
  PartyTricks,
  RecordStats,
  RecordsMenu,
  SkillPanel,
  SkillPoints,
} from "@dqix/wire/facts";
import type { Cover } from "@dqix/wire/stream";
import type { Console } from "./console.ts";
import { heroSlot, readVitals } from "./vitals.ts";

type Window = { map: number; offset: number; width: number; height: number };
const lastTricks = new WeakMap<Console, PartyTricks>();
const previous = new WeakMap<
  Console,
  { points: SkillPoints; name: Window; balance: Window; rows: number[] }
>();

// Battle and field both use the same allocation task.
export function readAllocation(c: Console, allocation: number, visibleStatus = true): Allocation {
  const { view, memory } = c;
  const word = (at: number) => view.getUint32(at, true);
  const half = (at: number) => view.getUint16(at, true);
  const language = word(c.game.gInput.value + 28);
  const skills = Array.from({ length: 5 }, (_, i) => ({
    id: view.getUint8(allocation + 0x6a9 + i),
    points: word(allocation + 0x674 + 4 * i),
    added: word(allocation + 0x688 + 4 * i),
    maxed: !!memory[allocation + 0x69c + i],
  }));
  return {
    language,
    skills,
    ...(visibleStatus && {
      status: {
        name: string(memory, word(allocation + 0x6a4)),
        level: word(allocation + 0x6b0),
        revocations: word(allocation + 0x6b8),
        stats: Array.from({ length: 7 }, (_, i) => half(allocation + 0x6be + i * 2)),
      },
    }),
    selected: word(allocation + 0x65c),
    remaining: word(allocation + 0x66c),
  };
}

export function readFieldWindow(c: Console, covers: Cover[]): FieldWindow | undefined {
  const { view, memory } = c;
  const word = (at: number) => view.getUint32(at, true);
  const half = (at: number) => view.getUint16(at, true);
  if (c.game.field_root() !== -2) return;
  const layer = word(0x0400000c);
  if (layer !== 0x1f081e01 && layer !== 0x1f081e00) return;
  const menu = word(0x021d83ac);
  const page = word(menu + 0x1bb8);
  const manager = menu + 0xec8;
  const count = view.getUint8(manager + 0xb4);
  const slot = (i: number) => word(manager + 0x9c) + i * 0xe0;
  const language = word(c.game.gInput.value + 28);
  const window = (w: number): Window => ({
    map: 0x0600f000 + 64 * half(w + 0xae) + 2 * half(w + 0xac),
    width: half(w + 0xa8),
    height: half(w + 0xaa),
    offset: word(w + 0xa0),
  });
  const visible = (w: Window) => (half(w.map) & 1023) === w.offset / 32;
  function cover(w: Window, bank = 0) {
    covers.push({ at: 0x06000000 + bank + w.offset, size: w.width * w.height * 32 });
    if (!visible(w)) return false;
    for (let i = 0; i < w.height; i++) covers.push({ at: w.map + 64 * i, size: w.width * 2 });
    return true;
  }
  // Touch leaves the row highlighted until the next window refresh. The
  // cursor bounds start one pixel above its label, ahead of the animated arrow.
  function touch(win: number, count: number, grid = false) {
    if (view.getUint8(win + 0xc5) & 2) {
      for (let i = 0; i < count; i++)
        if (
          (!grid || half(win + 12 + 2 * i) === half(win + 0xbc) + 8) &&
          half(win + 48 + 2 * i) === half(win + 0xbe) + 1
        )
          return { touched: i };
    }
    return {};
  }
  // The animated arrow trails a movement by two frames.
  function arrow(x: number, rows: number[], lastX = x) {
    for (let i = 0; i < 8; i++) {
      const at = 0x07000000 + i * 8;
      const row = rows.indexOf(half(at));
      if (row >= 0 && half(at + 2) === 0x4000 + (row === rows.length - 1 ? lastX : x)) {
        // The confirmation prompt borrows these slots once the list goes inactive.
        covers.push({ at: 0x07000000, size: 8 * 8, objects: true });
        return { row, phase: i };
      }
    }
  }

  if (layer === 0x1f081e00) {
    if (page !== 30) return;
    const allocation = menu + 0x1d70;
    const windows = allocation + 0x38;
    const win = word(windows + 0x9c);
    const open = view.getUint8(windows + 0xb4);
    // Confirm frees the list four ticks before its display map is cleared.
    if (!win || memory[win + 0xc4] !== (open ? 0 : 255) || word(win + 0xa4) !== 390 * 32) return;
    const list = open ? window(win) : { map: 0x0600f002, offset: word(win + 0xa0), width: 30, height: 13 };
    if (!cover(list)) return;
    // The lower pane stays mapped for two frames after its slot is freed.
    const status = {
      map: list.map + 64 * list.height,
      offset: list.offset + 32 * list.width * list.height,
      width: 15,
      height: 11,
    };
    const visibleStatus = visible(status) && cover(status);
    const cursor = arrow(4, [18, 31, 44, 57, 70, 86], 14);
    return {
      ...readAllocation(c, allocation, visibleStatus),
      ...touch(win, 6),
      ...(open <= 1 && { inactive: true as const }),
      ...(cursor && { arrow: cursor }),
    };
  }

  if (page === 33 || page === 34) {
    const list = { map: 0x0600f042, offset: word(slot(3) + 0xa0), width: 19, height: 23 };
    const popup = { map: 0x0600f848, offset: 6 * 32, width: 28, height: 19 };
    const icons = half(0x07000038) === 34 && half(0x0700003c) === 0x201c;
    // The tiles are ready four ticks before the list, and the icons lead it by two.
    if (!list.offset || (!icons && (count !== 4 || memory[slot(3) + 0xc4] !== 33))) return;
    const loaded = cover(list);
    if (!icons) return;
    covers.push({ at: 0x07000038, size: 32, objects: true });
    const result: PartyTricks = {
      language,
      tricks: Array.from({ length: 7 }, (_, i) =>
        Math.max(0, view.getInt8(menu + 0x1c7c + word(0x0216ca88 + 4 * i))),
      ),
    };
    if (!loaded) return { ...result, opening: true };
    if (half(list.map) & 4096) result.inactive = true;
    if (count === 5) result.pinned = half(menu + 0x1c0a);
    // The second window keeps its tiles for two ticks after the choice closes.
    if (cover(popup, 0x8000)) {
      const page = memory[menu + 0x2484] ?? 0;
      const unlocked = word(menu + 0x2480);
      result.choices = {
        page,
        ids: Array.from({ length: 16 }, (_, i) => {
          const id = half(0x020e87c0 + 2 * ((page * 16 + i + 1) % 32));
          return id && !(unlocked & (1 << (id - 1))) ? -1 : id;
        }),
      };
    }
    // The touch highlight survives the release of the window descriptor.
    const last = lastTricks.get(c);
    if (count < (result.choices ? 5 : 4) && last && !!last.choices === !!result.choices) {
      if (last.touched !== undefined) result.touched = last.touched;
    } else Object.assign(result, result.choices ? touch(slot(4), 16, true) : touch(slot(3), 8));
    lastTricks.set(c, result);
    const rows = [32, 56, 80, 104, 120, 136, 152, 172];
    for (let i = 0; i < 7; i++) {
      const at = 0x07000000 + 8 * i,
        x = half(at + 2) - 0x4000,
        y = half(at);
      const row = result.choices ? 2 * ((y - 12) / 16) + (x === 132 ? 1 : 0) : rows.indexOf(y);
      if (
        result.choices
          ? (x !== 28 && x !== 132) || (y - 12) % 16 || row < 0 || row >= 16
          : x !== 35 || row < 0
      )
        continue;
      result.arrow = { row, phase: i };
      covers.push({ at: 0x07000000, size: 56, objects: true });
      break;
    }
    return result;
  }

  // The colour swatches lead the windows by two ticks and their frame
  // follows the name change by two ticks. The underlying party stays put.
  if (page === 28 || page === 24) {
    const grid = 0x0600f800 + 3 * 64 + 8;
    const loaded = half(grid) === 417;
    if (loaded || (page === 28 && count === 10)) {
      covers.push({ at: 0x06008000 + 336 * 32, size: 370 * 32 });
      if (half(0x07000060) !== 32 || half(0x07000062) !== 0x4028) return;
      const col = (half(0x07000042) - 0x8020) / 32,
        row = (half(0x07000040) - 24) / 32;
      const colour = half(menu + 0x1c06);
      if (
        !Number.isInteger(col) ||
        !Number.isInteger(row) ||
        col < 0 ||
        col > 3 ||
        row < 0 ||
        row > 3 ||
        colour >= 16
      )
        return;
      covers.push(
        { at: 0x07000040, size: 68 * 8, objects: true },
        { at: 0x07000000 + 84 * 8, size: 16, objects: true },
        { at: 0x0500031e, size: 2 },
      );
      if (loaded) {
        for (let i = 0; i < 17; i++) covers.push({ at: grid + 64 * i, size: 34 });
        for (let i = 0; i < 9; i++) covers.push({ at: 0x0600f800 + (11 + i) * 64 + 42, size: 18 });
      }
      return { language, colour, frame: row * 4 + col, ...(!loaded && { opening: true as const }) };
    }
  }

  // The member list and points are freed before the fade to allocation
  // (or two frames before going back). Follow the mapped slots until cleared.
  let skills = previous.get(c);
  previous.delete(c);
  if (count >= 2 && memory[slot(count - 1) + 0xc4] === 31 && memory[slot(count - 2) + 0xc4] === 32) {
    const members: SkillPoints["members"] = [];
    const vitals = readVitals(c, true);
    const n = view.getUint8(menu + 0x1c73);
    for (let i = 0; i < n; i++) {
      const id = view.getUint8(menu + 0x1c6e + i);
      const actor = word(0x020f33d8 + 8 + 4 * id);
      const member = vitals?.members.find((m) => m.id === id);
      if (!member || !actor) return;
      const { name, hp, hpMax } = member;
      members.push({ name, hp, hpMax, points: half(word(actor + 0x150) + 0x564) });
    }
    const selected = half(menu + 0x1c08);
    if (!members[selected]) return;
    skills = {
      rows: members.map((_, i) => 8 * half(slot(count - 1) + 0xae) + half(slot(count - 1) + 48 + 2 * i) - 3),
      points: { members, selected, language, ...touch(slot(count - 1), members.length) },
      name: window(slot(count - 1)),
      balance: window(slot(count - 2)),
    };
  } else if (skills && !visible(skills.name)) skills = undefined;
  if (skills) {
    const { name, balance, points } = skills;
    const listed = cover(name);
    if (!cover(balance) || !listed) return;
    previous.set(c, skills);
    const cursor = arrow((name.map & 63) * 4 - 5, skills.rows);
    return { ...points, ...(!count && { inactive: true as const }), ...(cursor && { arrow: cursor }) };
  }

  if (page !== 35 && page !== 21) return;
  // Back pops this window before the display map changes.
  const closing = page === 21;
  const win = slot(closing ? count : count - 1);
  if (!count || memory[win + 0xc4] !== (closing ? 255 : 35) || word(win + 0xa4) !== 270 * 32) return;
  const volume = { map: 0x0600f000 + 14 * 64 + 2, offset: word(win + 0xa0), width: 30, height: 9 };
  if ((closing && !visible(volume)) || !cover(volume)) return;
  const cursor = arrow(4, [132, 145, 165]);
  return {
    language,
    ...touch(win, 3),
    music: view.getUint8(menu + 0x1c2c),
    effects: view.getUint8(menu + 0x1c2d),
    ...(cursor && { arrow: cursor }),
  };
}

// The original uploads the new text one tick before switching the turn counter.
const lastDetail = new WeakMap<Console, MapDetail>();
export function readMapDetail(c: Console, display: number, covers: Cover[]): MapDetail | undefined {
  if (display < 0x02000000 || display + 0x778 >= 0x02400000) return;
  const { view, memory } = c;
  const slot = 0x07000400 + 8 * 31;
  const half = (at: number) => view.getUint16(at, true);
  const loaded = view.getUint32(display + 0x774, true) === 0x3400;
  const visible = half(slot) === 0x4005 && half(slot + 4) === 0x4400;
  if (loaded || visible) covers.push({ at: 0x06600000, size: 0x2d80 });
  if (!visible) {
    lastDetail.delete(c);
    return;
  }
  covers.push({ at: slot, size: 38 * 8, objects: true });
  const pending = memory[display + 0x778];
  const last = lastDetail.get(c);
  if (pending && last) return last;
  const read = (offset: number) => string(memory, display + offset);
  const detail: MapDetail = {
    language: view.getUint32(c.game.gInput.value + 28, true),
    name: read(0x5b4),
    level: read(0x5f4),
    treasure: Array.from({ length: 3 }, (_, i) => ({
      name: read(0x5fc + 72 * i),
      rate: read(0x6d4 + 8 * i),
    })),
    ...(half(slot + 20 * 8) !== 192 && { turns: read(0x6ec) }),
    discovered: read(0x6f4),
    cleared: read(0x724),
    ...(half(slot + 2) === 0x8013 && { wireless: true }),
  };
  lastDetail.set(c, detail);
  return detail;
}

const closingMaps = new WeakMap<Console, MapList>();
// RefreshTreasureMapList resolves the eight localized names after each sort or page change.
export function readMaps(c: Console, covers: Cover[]): MapList | undefined {
  const { view, memory } = c;
  const word = (a: number) => view.getUint32(a, true);
  const half = (a: number) => view.getUint16(a, true);
  if (word(0x0400000c) !== 0x1f0b1e02 || half(0x0400000a) !== 0x1d01) return;
  const root = word(0x02171010);
  const start = 0x0600e800 + 64 * 5 + 2;
  const tile = 39;
  const previous = closingMaps.get(c);
  closingMaps.delete(c);
  let result: MapList;
  if (!root && previous) {
    // After leaving, the screen is released before its display map.
    result = {
      language: previous.language,
      maps: previous.maps,
      sort: previous.sort,
      page: previous.page,
      pages: previous.pages,
    };
  } else {
    if (root < 0x02000000 || root + 0x1900 > 0x02400000) return;
    const page = half(root + 0x18f6),
      pages = half(root + 0x18f8);
    const count = Math.min(8, view.getUint8(root + 0x18f4) - 8 * page);
    if (count < 1 || !pages || page >= pages) return;
    const maps: MapList["maps"] = [];
    for (let i = 0; i < count; i++) {
      const detail = root + 0xad4 + i * 0x1c4;
      const type = memory[detail + 1];
      if (type !== 1 && type !== 2) return;
      const name = detail + (type === 1 ? 0x67 : 0xbc);
      const level = detail + (type === 1 ? 0xa7 : 0x13c);
      maps.push({ name: string(memory, name), level: string(memory, level) });
    }
    const sort = view.getUint8(root + 0x18fa);
    if (sort > 2) return;
    result = { language: word(c.game.gInput.value + 28), maps, sort, page, pages };
  }
  const action = 519;
  // All three labels and the action sheet upload before their map is visible.
  covers.push({ at: 0x06000000 + 3 * 32, size: (action + 18 * 5 - 3) * 32 });
  if ((half(start) & 1023) !== tile) return;
  closingMaps.set(c, result);
  const bg = 0x0600e800;
  for (const [x, y] of [
    [2, 1],
    [22, 3],
  ] as const)
    for (let j = 0; j < 2; j++) covers.push({ at: bg + 64 * (y + j) + 2 * x, size: 18 });
  if ((half(bg + 9 * 64 + 14) & 1023) === action) {
    result.actions = "opening";
  }
  for (let row = 0; row < 16; row++) {
    const at = start + 64 * row;
    let run = 0;
    for (let i = 0; i <= 30; i++) {
      const expected =
        result.actions && row >= 4 && row < 9 && i >= 6 && i < 24
          ? action + 18 * (row - 4) + i - 6
          : tile + 30 * row + i;
      if (i < 30 && (half(at + i * 2) & 1023) === expected) run++;
      else if (run) {
        covers.push({ at: at + (i - run) * 2, size: run * 2 });
        run = 0;
      }
    }
  }
  if (half(start) & 0x1000) result.inactive = true;
  // The list keeps its arrow for two frames while the action box opens.
  const popup = result.actions && half(0x07000002) === 0x4034;
  const row = popup ? (half(0x07000000) - 76) / 15 : (half(0x07000000) - 43) / 13;
  if (Number.isInteger(row) && row >= 0 && (popup ? row < 2 : row < 8 && half(0x07000002) === 0x4006)) {
    if (popup) result.actions = "active";
    covers.push({ at: 0x07000000, size: 8, objects: true });
    result.arrow = { row, phase: half(0x07000004) / 4 };
  }
  return result;
}

// The sheet appears before its text and stays up through the menu fade.
export function readRecordStats(c: Console, display: number, covers: Cover[]): RecordStats | undefined {
  const { view, memory } = c;
  const word = (a: number) => view.getUint32(a, true);
  const half = (a: number) => view.getUint16(a, true);
  if (word(0x04001008) !== 0x0f080e01 || half(0x06207002) !== 1 || !display) return;
  const root = word(display + 0x201c);
  if (root < 0x02000000 || root + 0xb48 >= 0x02400000 || word(root + 0xb34)) return;
  const language = word(c.game.gInput.value + 28);
  covers.push(
    { at: 0x06200000, size: 0x3000 },
    { at: 0x06207000, size: 0x600 },
    { at: 0x06207800, size: 0x600 },
    { at: 0x06208000, size: 509 * 32 },
  );
  if (half(0x06207804) !== 21) return { language };
  const state = 0x020f33d8,
    records = state + 0x7540;
  const hero = word(word(state + 8 + 4 * heroSlot(view)) + 0x150);
  const female = !!(view.getUint8(hero + 0x49c) & 1);
  const id = (half(state + 0x56a2) << 18) >> 21;
  const flag = (id: number) => !!(view.getUint8(0x021088d0 + (id >> 3)) & (1 << (id & 7)));
  const alchemy = flag(0x1198);
  const guests = flag(0x1199);
  const counts = [
    Math.min(99999, word(records + 8) & 0xffffff),
    alchemy ? Math.min(99999, word(state + 0x7ac0)) : null,
    Math.max(0, (half(records + 16) & 511) - Number(!!word(root + 0xb0c))),
    view.getUint8(records + 11) || null,
    Math.min(9999, (word(records + 12) >>> 14) & 16383) || null,
    guests ? Math.min(9999, (half(records + 17) >> 1) & 16383) : null,
  ];
  const percent = (n: number, max: number) => (n ? Math.max(1, Math.floor((n * 100) / max)) : 0);
  const completion = [
    percent(half(records + 20) & 511, 307),
    percent((half(records + 22) >> 2) & 2047, 944),
    percent((half(records + 21) >> 1) & 511, 232),
  ];
  if (alchemy) completion.push(percent(half(records + 18) >> 7, 448));
  const time = (p: number) => half(p) * 60 + view.getUint8(p + 2);
  return {
    language,
    details: {
      hero: string(memory, hero + 0x3c),
      female,
      title: id > 0 ? id : (female ? 750 : 700) + view.getUint8(hero + 0x950),
      times: [time(root + 0xb40), time(root + 0xb44)],
      counts,
      completion,
    },
  };
}

// The records buttons are localized rows in a single ROM sheet. Read which
// entries the original chose and whether the submenu has focus.
export function readRecords(c: Console, covers: Cover[]): RecordsMenu | undefined {
  const { view, game } = c;
  if (view.getUint32(0x0400000c, true) !== 3) return;
  const half = (slot: number, offset = 0) => view.getUint16(0x07000000 + 8 * slot + offset, true);
  if (half(53, 4) !== 0x6550 || (half(53) & 255) !== 98) return;
  const records: number[] = [];
  let highlight = -1,
    inactive = false;
  for (let id = 0; id < 8; id++) {
    const slot = id * 5;
    if (half(slot) & 0x200) continue;
    const state = half(slot, 4) >> 12;
    if (!state) continue;
    if (state === 2) highlight = records.length;
    if (state === 3) inactive = true;
    records.push(id);
  }
  if (highlight < 0 || records.length > 6) return;
  const result: RecordsMenu = {
    language: view.getUint32(game.gInput.value + 28, true),
    records,
    highlight,
    above: half(51) === 0x4001,
    below: half(52) === 0x4068,
    ...(inactive && { inactive: true as const }),
  };
  if (half(63, 2) === 0x4004 && !(half(63) & 0x200)) {
    result.arrow = { row: highlight, phase: (half(63, 4) - 0x4134) / 4 };
  }
  for (const [slot, count] of [
    [0, 40],
    [51, 4],
    [63, 1],
  ] as const)
    covers.push({ at: 0x07000000 + slot * 8, size: count * 8, objects: true });
  return result;
}

const lastSkill = new WeakMap<Console, SkillPanel>();

// The second screen is loaded before the allocation list and survives it.
// While the game loads the next skill it still shows the previous entries.
export function readSkillPanel(c: Console, covers: Cover[]): SkillPanel | undefined {
  const { view } = c;
  const word = (at: number) => view.getUint32(at, true);
  const half = (at: number) => view.getUint16(at, true);
  const menu = word(0x021d83ac);
  if ((half(0x06207dfe) & 1023) !== 767 || c.game.field_root() !== -2 || word(menu + 0x1bb8) !== 30) {
    lastSkill.delete(c);
    return;
  }
  const panel = menu + 0x1d04;
  const member = view.getUint8(panel + 0x67);
  const row = view.getUint8(panel + 0x68);
  if (member > 3 || row > 4) return;
  const actor = word(word(0x020f33d8 + 8 + 4 * member) + 0x150);
  const skill = view.getUint8(0x020ee748 + 5 * view.getUint8(actor + 0x950) + row);
  if (!skill) return;
  const last = lastSkill.get(c);
  const language = word(c.game.gInput.value + 28);
  const points = view.getUint8(actor + 0x464 + skill);
  const loading = view.getUint8(panel + 0x69) & 1;
  const result: SkillPanel = loading && last ? last : { language, member, skill, points };
  // Icons retire separately from the text during a row change.
  const icon = view.getInt8(panel + 0x6a);
  if (!loading && icon >= 0) {
    for (let i = 0; i < 10; i++)
      if (half(0x07000500 + 8 * i) < 192) {
        result.icon = icon;
        break;
      }
  }
  lastSkill.set(c, result);
  covers.push(
    { at: 0x06200000, size: 0x6000 },
    { at: 0x06207800, size: 0x600 },
    { at: 0x07000500, size: 80, objects: true },
  );
  return result;
}
