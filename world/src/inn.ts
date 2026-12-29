import type { Module } from "@dqix/rom/program";
import { readMap, sharedMap } from "./grotto/maps.ts";
import type { Hero, Member } from "./hero.ts";

export function innEquipment(modules: readonly Module[]) {
  const main = modules.find((m) => m.name === "main");
  if (!main) throw Error("Missing appearance data");
  const at = 0x020e8bd8 - main.base;
  return main.bytes.slice(at, at + 20);
}

export function inInn(map: number) {
  return map >= 0xc3b5 && map <= 0xc55b;
}

export function* guests(hero: Hero) {
  for (let i = 0; i < 30; i++) yield hero.guestbook.subarray(i * 232, (i + 1) * 232);
}

export function guestNumber(entry: Uint8Array) {
  const state = new DataView(entry.buffer, entry.byteOffset).getUint32(16, true);
  return state & 3 ? state >>> 2 : 0;
}

function summary(h: Hero, m: Member, out: DataView) {
  const view = new DataView(h.records.buffer, h.records.byteOffset + 0x3c);
  const word = (at: number) => view.getUint32(at, true);
  const percent = (n: number, total: number) => Math.max(+(n > 0), Math.floor((100 * n) / total)) & 127;
  const alchemy = new DataView(h.alchemy.buffer, h.alchemy.byteOffset).getUint32(0, true);
  out.setUint32(56, (word(0) & 16383) | ((alchemy & 0x1ffff) << 14) | 0x80000000, true);
  out.setUint32(60, (word(4) & 16383) | ((word(8) & 0x1ffff) << 14), true);
  out.setUint32(
    64,
    (view.getUint8(2) & 127) |
      ((view.getUint8(6) & 127) << 7) |
      (percent(word(20) & 511, 307) << 14) |
      (percent(h.itemCount, 232) << 21),
    true,
  );
  out.setUint32(
    68,
    (word(16) & 511) | (((word(12) >>> 14) & 16383) << 10) | (percent(h.wardrobeCount, 944) << 24),
    true,
  );
  out.setUint32(72, (word(8) >>> 24) | (h.canvassed << 9) | (percent(word(16) >>> 23, 448) << 23), true);
  out.setUint16(76, h.title, true);
  out.setUint8(78, m.sex | (((m.revocations[m.vocation] ?? 0) & 15) << 1));
  out.setUint8(79, m.colour);
}

function firstMap(h: Hero) {
  for (let i = 0; i < Math.min(99, h.treasureMaps[0] ?? 0); i++) {
    try {
      const map = readMap(h, i);
      if (map.state === "cleared" && map.discoveredBy && map.clearedBy) return sharedMap(h, i);
    } catch {
      // Skip a malformed imported map without blocking later valid ones.
    }
  }
}

export type Arrival = { year: number; month: number; day: number; greeting: boolean };
function card(from: Hero, number: number, date: Arrival) {
  const data = new Uint8Array(232),
    view = new DataView(data.buffer);
  const m = from.party(from.order.indexOf(0));
  const map = firstMap(from);
  for (let i = 0; i < 10 && m.nameGlyphs[i]; i++) data[i] = m.nameGlyphs[i] ?? 0;
  data[11] = (map ? 128 : 0) | (date.year % 100);
  view.setUint32(
    12,
    (m.vocation & 15) |
      32 |
      (((m.levels[m.vocation] ?? 0) & 127) << 8) |
      (date.month << 15) |
      (date.day << 19) |
      0x40000000,
    true,
  );
  view.setUint32(16, (number << 2) | 2, true);
  data.set(from.playerId, 20);
  data.set(m.appearance, 26);
  summary(from, m, view);
  if (map) data.set(map, 80);
  else data[80] = 1;
  // A card can leave the server in another Hero's save. Strip age,
  // birthday, region and everything after the greeting terminator.
  data.set(from.profile.subarray(0, 8), 108);
  view.setUint32(
    108,
    (view.getUint32(108, true) & 0x6fe00000) | 0x4000000 | 2000 | (1 << 12) | (1 << 16),
    true,
  );
  view.setUint32(112, (view.getUint32(112, true) & 0xfff80000) | 511 | (300 << 9), true);
  if (date.greeting)
    for (let i = 0; i < 57 && from.profile[8 + i]; i++) data[116 + i] = from.profile[8 + i] ?? 0;
  return data;
}

function sameId(a: Uint8Array, b: Uint8Array) {
  return a.every((v, i) => b[i] === v);
}
function reserved(entry: Uint8Array) {
  const suite = (entry[12] ?? 0) >>> 4;
  return suite === 9 || suite === 10;
}

// Insert at the front of the ordinary rooms. Reserved suite guests
// stay in their slots. Never evict anyone from a full or inconsistent book.
export function canvass(to: Hero, from: Hero, date: Arrival) {
  if (!from.playerId.some(Boolean) || sameId(to.playerId, from.playerId) || !from.order.includes(0))
    return false;
  const entries = [...guests(to)];
  let occupied = 0,
    free = -1;
  for (const [i, entry] of entries.entries()) {
    if (sameId(from.playerId, entry.subarray(20, 26))) return false;
    const state = new DataView(entry.buffer, entry.byteOffset).getUint32(16, true);
    if (!!(state & 3) !== !!(state >>> 2)) return false;
    if (state) occupied++;
    else if (free < 0) free = i;
  }
  if (free < 0 || occupied !== to.occupants) return false;
  const incoming = card(from, to.guestTotal + 1, date);
  let index = free;
  for (let i = free - 1; i >= 0; i--) {
    const entry = entries[i];
    if (!entry || reserved(entry)) continue;
    entries[index]?.set(entry);
    index = i;
  }
  if (index !== free) {
    for (const [i, entry] of entries.entries())
      if (!reserved(entry)) entry[12] = ((entry[12] ?? 0) & 15) | ((2 + Math.floor(i / 6)) << 4);
  }
  if (index >= 6) {
    entries[index]?.set(entries[0] ?? []);
    index = 0;
  }
  entries[index]?.set(incoming);
  to.occupants++;
  to.guestTotal++;
  to.canvassed = Math.min(9999, to.canvassed + 1);
  return true;
}

// ResetGuestRecord leaves the old level and the bytes past the greeting
// terminator intact. The durable meeting receipt lives outside this book.
export function dismiss(h: Hero, number: number, equipment: Uint8Array) {
  if (!number || !h.occupants || equipment.length !== 20) return false;
  for (const entry of guests(h)) {
    const view = new DataView(entry.buffer, entry.byteOffset);
    if (guestNumber(entry) !== number) continue;
    h.occupants--;
    entry.fill(0, 0, 13);
    entry[13] = view.getUint8(13) & 127;
    entry.fill(0, 14, 26);
    entry.set(equipment, 26);
    entry[46] = 4;
    entry[47] = view.getUint8(47) & 0xf0;
    view.setUint16(48, 0x36b7, true);
    view.setUint32(50, 0x10001000, true);
    entry.fill(0, 56, 108);
    view.setUint32(108, 0x40000000 | 2000 | (1 << 12) | (1 << 16), true);
    view.setUint32(112, (view.getUint32(112, true) & 0x80000000) | 511 | (300 << 9) | (706 << 19), true);
    entry[116] = 0;
    return true;
  }
  return false;
}
