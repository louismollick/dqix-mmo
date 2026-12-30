import { type Rom, view } from "@dqix/rom/rom";
import { string, strings } from "@dqix/rom/strings";
import { localized, rows } from "@dqix/rom/tables";
import type { RecordBook, RecordIndex } from "@dqix/wire/menu";
import type { MenuWindows } from "../render/menu-windows.ts";
import type { Panel } from "../render/panel.ts";
import type { Point } from "./field-menu.ts";
import { wrap } from "./menu-choice.ts";
import type { MenuData } from "./menu-data.ts";
import { description } from "./menu-details.ts";

type Entry = { name: string; count?: string; text?: string; item?: number };

// Names and descriptions come from the viewer's language. Only discoveries
// and unlocked text are selected by the room.
function entries(rom: Rom, book: RecordBook, index: RecordIndex, kind: number, data: MenuData): Entry[] {
  const { language, details } = book.stats;
  const file = (path: string, ext = "nat") => localized(rom, `data/${path}`, language, ext);
  if (kind === 0) {
    const names = file("prm/mon_list"),
      v = view(names);
    const pool = 4 + 32 * (v.getUint16(0, true) & 4095);
    const first = strings(file("prm/mon_trv1")),
      second = strings(file("prm/mon_trv2"));
    return index.monsters.map(([id, n, complete]) => ({
      name: string(names, pool + v.getUint32(4 + 32 * id + 8, true)),
      count: String(n),
      text: first(id) + (complete ? ` ${second(id)}` : ""),
    }));
  }
  if (kind === 1 || kind === 2)
    return (kind === 1 ? index.wardrobe : index.inventory).map((item) => ({ name: data.item(item), item }));
  if (kind === 3)
    return index.recipes.map(({ result, ingredients }) => ({
      name: data.item(result),
      item: result,
      text: ingredients.map(({ item, count }) => `${data.item(item)} × ${count}`).join("  "),
    }));
  if (kind === 4) {
    const titles = strings(file(`bin/ttlname${Number(!!details?.female)}`));
    const scripts = file("bin/ttldata", "bin"),
      pool = view(scripts).getUint32(4, true);
    const descriptions = new Map<number, string>();
    for (const { op, arg } of rows(scripts))
      if (op === 103) descriptions.set(arg(0), string(scripts, pool + arg(5)));
    return index.titles.map((id) => ({ name: titles(id), text: descriptions.get(id) ?? "" }));
  }
  if (kind === 5) {
    const messages = file("scenario/questmsg", "bin"),
      base = view(messages).getUint32(4, true);
    const active = new Map(index.quests);
    const quests: Entry[] = [];
    for (const { op, arg } of rows(messages)) {
      if (op !== 103 || !active.has(arg(0))) continue;
      const stage = active.get(arg(0));
      const at = arg(stage === 3 && arg(3) >= 0 ? 3 : 2);
      quests.push({
        name: string(messages, base + arg(1)),
        count: String(arg(0)).padStart(3, "0"),
        text: at >= 0 ? string(messages, base + at) : "",
      });
    }
    return quests;
  }
  if (kind === 6)
    return index.pals.map(([name, time]) => ({
      name,
      count: `${Math.floor(time / 60)}:${String(time % 60).padStart(2, "0")}`,
    }));
  return [];
}

export class RecordList {
  #entries: Entry[];
  #index = 0;
  #expanded = false;
  constructor(
    private windows: MenuWindows,
    private other: Panel,
    private data: MenuData,
    private book: RecordBook,
    private kind: number,
  ) {
    this.#entries = book.index ? entries(windows.rom, book, book.index, kind, data) : [];
  }
  // Returns true on leaving this list.
  press(key: number, point?: Point) {
    if (key & 2) {
      if (!this.#expanded) return true;
      this.#expanded = false;
      return false;
    }
    const length = this.#entries.length;
    if (!length) return false;
    let ok = !!(key & 0x601);
    const page = Math.floor(this.#index / 8);
    const dx =
      key & 16
        ? 1
        : key & 32
          ? -1
          : point && point.y >= 112 && point.y < 136
            ? point.x > 178
              ? 1
              : point.x < 78
                ? -1
                : 0
            : 0;
    if (dx)
      this.#index = Math.min(length - 1, wrap(page + dx, Math.ceil(length / 8)) * 8 + (this.#index % 8));
    else if (key & 192) this.#index = wrap(this.#index + (key & 128 ? 1 : -1), length);
    else if (point) {
      const i = page * 8 + Math.floor((point.y - 9) / 13);
      if (point.y >= 9 && point.y < 113 && i < length) {
        ok = i === this.#index;
        this.#index = i;
      }
    }
    if (ok && this.#entries[this.#index]?.text) this.#expanded = !this.#expanded;
    return false;
  }
  draw(p: Panel) {
    const clear = this.book.index?.clear;
    if (this.kind === 7 && clear) return this.windows.recordStats(clear);
    const page = Math.floor(this.#index / 8),
      start = page * 8;
    const active = this.#entries[this.#index];
    p.background("data/ani/bg_jr_ms.pac", 0);
    p.window(8, 4, 240, 128);
    this.#entries.slice(start, start + 8).forEach(({ name, count }, i) => {
      const y = 9 + 13 * i;
      p.text(24, y, name, count ? 168 : 216);
      if (count) p.number(240, y, count);
    });
    if (active) p.cursor(8, 9 + 13 * (this.#index - start));
    if (this.#entries.length > 8)
      p.text(102, 115, `< ${page + 1} / ${Math.ceil(this.#entries.length / 8)} >`, 84);
    if (!active) p.text(113, 64, "---");
    if (active?.text) {
      const y = this.#expanded ? 8 : 132;
      p.window(8, y, 240, 188 - y);
      p.wrap(16, y + 5, 222, this.#expanded ? 14 : 4, active.text.replace(/\s+/g, " "));
    }
    return active?.item
      ? description(this.other, this.data, active.item)
      : this.windows.recordStats(this.book.stats);
  }
}
