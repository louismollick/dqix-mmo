import { labels, member } from "@dqix/rom/strings";
import type { MapList } from "@dqix/wire/facts";
import type { MapBook, MapChoice } from "@dqix/wire/menu";
import type { MenuWindows } from "../render/menu-windows.ts";
import type { Panel } from "../render/panel.ts";
import type { Point } from "./field-menu.ts";
import { wrap } from "./menu-choice.ts";
import type { MenuData } from "./menu-data.ts";

export class MapMenu {
  readonly page: MapList;
  #row = 0;
  #action = 0;
  #confirm: number | undefined;
  #touched = -1;
  #states: number[] = [];
  #read;
  constructor(
    private windows: MenuWindows,
    language: number,
    private book: MapBook,
    private data: MenuData,
    private close: (action: MapChoice) => void,
  ) {
    this.#read = labels(member(windows.rom, "data/bin/menu/tm_st.gp2", [3, 4, 1, 2, 0], language));
    this.page = { language, sort: 0, page: 0, pages: Math.ceil(book.rows.length / 8), maps: [] };
    this.#refresh();
  }
  #refresh() {
    const v = this.page;
    const start = v.page * 8;
    this.#states = [];
    v.maps = [];
    for (const i of this.book.orders[v.sort]?.slice(start, start + 8) ?? []) {
      const row = this.book.rows[i];
      if (!row) continue;
      this.#states.push(row.state);
      v.maps.push({ name: row.name, level: row.level });
    }
    this.#row = Math.min(this.#row, v.maps.length - 1);
    this.#touched = -1;
  }
  #finish(choice: MapChoice["choice"]) {
    this.close({ kind: "mapChoice", choice, sort: this.page.sort, index: this.page.page * 8 + this.#row });
  }
  press(key: number, point?: Point) {
    const v = this.page;
    const back = !!(key & 2);
    let ok = !!(key & 0x601);
    const dy = key & 128 ? 1 : key & 64 ? -1 : 0;
    if (!point) this.#touched = -1;
    if (this.#confirm !== undefined) {
      if (point && point.x >= 200 && point.y >= 152) {
        this.#confirm = Number(point.y >= 172);
        ok = true;
      }
      if (dy) this.#confirm = 1 - this.#confirm;
      if (ok && !this.#confirm) return this.#finish(this.#action ? "discard" : "follow");
      if (back || ok) this.#confirm = undefined;
      return;
    }
    if (v.actions) {
      if (back) {
        delete v.actions;
        delete v.inactive;
        this.#touched = -1;
        return;
      }
      if (point && point.x >= 56 && point.x < 200 && point.y >= 72 && point.y < 112) {
        this.#action = Number(point.y >= 92);
        ok = this.#touched === this.#action;
        this.#touched = this.#action;
      }
      if (dy) this.#action = 1 - this.#action;
      if (ok) this.#confirm = 0;
      return;
    }
    if (back) return this.#finish("keep");
    if (key & 2052 || (point && point.x >= 172 && point.y < 40)) {
      v.sort = (v.sort + 1) % 3;
      return this.#refresh();
    }
    const dx =
      key & 16
        ? 1
        : key & 32
          ? -1
          : point && point.y >= 150 && point.y < 170
            ? point.x >= 216
              ? 1
              : point.x < 40
                ? -1
                : 0
            : 0;
    if (dx) {
      v.page = wrap(v.page + dx, v.pages);
      return this.#refresh();
    }
    this.#row = wrap(this.#row + dy, v.maps.length);
    if (point) {
      const row = Math.floor((point.y - 43) / 13);
      if (row < 0 || row >= v.maps.length) return;
      ok = this.#touched === row;
      this.#row = this.#touched = row;
    }
    if (ok) {
      const index = this.book.orders[v.sort]?.[v.page * 8 + this.#row];
      if (index === undefined || this.book.rows[index]?.following) return;
      this.#action = 0;
      this.#touched = -1;
      v.inactive = true;
      v.actions = "active";
    }
  }
  draw(p: Panel, phase: number) {
    const v = this.page;
    if (this.#confirm === undefined) v.arrow = { row: v.actions ? this.#action : this.#row, phase };
    else delete v.arrow;
    this.windows.overlay(p, v, undefined, this.#states);
    if (this.#confirm !== undefined) {
      p.window(2, 120, 252, 70);
      p.wrap(12, 130, 226, 2, this.#read(this.#action ? 8 : 7));
      p.window(200, 152, 54, 38);
      p.text(212, 159, this.#read(9));
      p.text(212, 175, this.#read(10));
      p.cursor(196, 161 + 16 * this.#confirm);
    }
    const row = this.book.rows[this.book.orders[v.sort]?.[v.page * 8 + this.#row] ?? -1];
    if (!row) return;
    const { unknown, hiddenRate } = this.book;
    const treasure = row.treasure.map((t) => {
      if (!t) return { name: unknown, rate: hiddenRate };
      const name =
        t.item >= 1000 && t.item < 1014
          ? this.#read(69 + t.item - 1000)
          : this.data.shopNoun(t.item, false, undefined, "").word;
      return { name: name.replace(/^(?:<.([a-z])>|[a-z])/, (s) => s.toUpperCase()), rate: String(t.rate) };
    });
    return this.windows.mapDetail(row.image, {
      language: v.language,
      name: row.name,
      level: row.level,
      treasure,
      discovered: row.discovered ?? unknown,
      cleared: row.cleared ?? unknown,
      ...(row.turns !== undefined && { turns: String(row.turns) }),
    });
  }
}
