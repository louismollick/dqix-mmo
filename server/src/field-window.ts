import type { FieldWindow, SkillPoints } from "@dqix/wire/facts";
import type { Cover } from "@dqix/wire/stream";
import type { Console } from "./console.ts";
import { readVitals } from "./vitals.ts";

type Window = { map: number; offset: number; width: number; height: number };
const previous = new WeakMap<
  Console,
  { points: SkillPoints; name: Window; balance: Window; rows: number[] }
>();

export function readFieldWindow(c: Console, covers: Cover[]): FieldWindow | undefined {
  const { view, memory } = c;
  const word = (at: number) => view.getUint32(at, true);
  const half = (at: number) => view.getUint16(at, true);
  if (c.game.field_root() !== -2 || word(0x0400000c) !== 0x1f081e01) return;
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
  function cover(w: Window) {
    covers.push({ at: 0x06000000 + w.offset, size: w.width * w.height * 32 });
    if (!visible(w)) return false;
    for (let i = 0; i < w.height; i++) covers.push({ at: w.map + 64 * i, size: w.width * 2 });
    return true;
  }
  // The animated arrow trails a movement by two frames.
  function arrow(x: number, rows: number[]) {
    covers.push({ at: 0x07000000, size: 8 * 8, objects: true });
    for (let i = 0; i < 8; i++) {
      const at = 0x07000000 + i * 8;
      const row = rows.indexOf(half(at));
      if (row >= 0 && half(at + 2) === 0x4000 + x) return { row, phase: i };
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
      points: { members, selected, language },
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
    music: view.getUint8(menu + 0x1c2c),
    effects: view.getUint8(menu + 0x1c2d),
    ...(cursor && { arrow: cursor }),
  };
}
