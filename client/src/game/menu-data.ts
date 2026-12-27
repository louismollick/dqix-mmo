import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";

// Each localized archive has its own member order, independent of
// firmware order. Resolve names in the worker from the player's ROM.
function member(rom: Rom, file: string, order: number[], language: number) {
  const part = unfold(rom.file(file))[order[language - 1] ?? 0]?.()[0];
  if (!part) throw Error("Missing menu resource");
  return part;
}
function string(bytes: Uint8Array, start: number) {
  return latin1(bytes.subarray(start, bytes.indexOf(0, start)));
}
function strings(bytes: Uint8Array) {
  const v = view(bytes),
    n = v.getUint32(0, true) & 4095;
  const entries = new Map<number, number>();
  for (let i = 0; i < n; i++)
    entries.set(v.getUint32(4 + 8 * i, true), 4 + 8 * n + v.getUint32(8 + 8 * i, true));
  return (id: number) => {
    const at = entries.get(id);
    return at === undefined ? "" : string(bytes, at);
  };
}
export function menuData(rom: Rom, language: number) {
  const read = (name: string, order: number[]) => member(rom, `data/${name}.gp2`, order, language);
  const status = read("bin/menu/str_sta", [0, 1, 4, 2, 3]);
  const attributes = latin1(status.subarray(view(status).getUint32(4, true))).split("\0");
  const standard = strings(read("bin/strstd", [4, 3, 0, 2, 1]));
  const text = strings(read("bin/menu/str_tm", [3, 2, 0, 4, 1]));
  const equip = strings(read("bin/menu/str_eq", [1, 0, 3, 2, 4]));
  const label = strings(read("bin/menu/str_ii", [2, 1, 3, 0, 4]));
  const itemDescription = strings(read("prm/itemexpl", [2, 3, 1, 4, 0]));
  const actionDescription = strings(read("prm/actexp", [2, 3, 1, 4, 0]));
  const skills = new Map<number, string>();
  for (const bytes of [read("prm/actdt_a", [3, 2, 4, 1, 5]), read("prm/actdt_b", [5, 4, 1, 3, 2])]) {
    const v = view(bytes),
      n = v.getUint32(0, true) & 4095;
    for (let i = 0; i < n; i++) {
      const at = 4 + 60 * i;
      skills.set(v.getUint16(at + 4, true) & 4095, string(bytes, 4 + n * 60 + v.getUint32(at, true)));
    }
  }
  const bytes = read("prm/itemdt", [0, 1, 4, 2, 3]),
    v = view(bytes);
  const count = v.getUint16(0, true),
    extra = v.getUint16(2, true);
  const names = 12 + (count + (extra & 32767)) * 32 + (extra & 32768 ? 88 : 0);
  const items = new Map<number, number>();
  for (let i = 0; i < count; i++) items.set(v.getUint16(12 + 32 * i + 24, true), 12 + 32 * i);
  const item = (id: number | null) => {
    const at = id === null ? undefined : items.get(id);
    if (at === undefined) return "--------";
    const offset = v.getInt32(at + 4, true);
    if (offset < 0) return "--------";
    return string(bytes, names + offset).replace(/^(?:<.([a-z])>|[a-z])/, (s) => s.toUpperCase());
  };
  const prices = (id: number) => {
    const at = items.get(id);
    if (!at) return { buy: 0, sell: 0 };
    const sell = v.getUint16(at + 26, true);
    const buy = v.getUint16(at + 28, true);
    const derived = [sell * 2, sell * 2 + 1, sell * 2 - 1, sell * 10, sell * 100];
    return { buy: derived[65535 - buy] ?? buy, sell };
  };
  const icon = (id: number) => {
    const at = items.get(id);
    if (!at) return;
    const letter = String.fromCharCode((v.getUint16(at + 18, true) >> 4) & 255);
    const index = v.getUint16(at + 16, true) & 1023;
    return `data/ani/d_${letter}${String(index).padStart(3, "0")}.spr`;
  };
  return {
    equipmentBackground: [4, 3, 0, 2, 1][language - 1] ?? 0,
    gearInfo: [2, 1, 3, 0, 4][language - 1] ?? 0,
    itemInfo: [4, 3, 0, 2, 1][language - 1] ?? 0,
    attribute: (id: number) => attributes[id] ?? "",
    prices,
    standard,
    text,
    equip,
    label,
    item,
    icon,
    itemDescription,
    actionDescription,
    skill: (id: number) => skills.get(id) ?? "",
  };
}
export type MenuData = ReturnType<typeof menuData>;
