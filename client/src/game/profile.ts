import { greetingKeys } from "@dqix/rom/greeting";
import type { Rom } from "@dqix/rom/rom";
import { labels, member, strings } from "@dqix/rom/strings";
import { localized } from "@dqix/rom/tables";
import { type Birthday, days, type Profile, type ProfileOffer } from "@dqix/wire/profile";
import type { Panel } from "../render/panel.ts";
import type { Point } from "./field-menu.ts";
import { wrap } from "./menu-choice.ts";

type Field = "location" | "title" | "style";
type Editor =
  | { field: Field; ids: number[]; index: number }
  | { field: "birthday"; date: Birthday; index: number }
  | { field: "greeting"; ids: number[]; index: number };

export class ProfileMenu {
  #label;
  #accolade;
  #keys;
  #letters;
  #row = 0;
  #changes: Partial<Profile> = {};
  #editor: Editor | undefined;
  constructor(
    rom: Rom,
    language: number,
    private offer: ProfileOffer,
    private close: (changes?: Partial<Profile>) => void,
  ) {
    this.#label = labels(member(rom, "data/bin/profstr.gp2", [4, 3, 0, 2, 1], language));
    this.#accolade = strings(localized(rom, `data/bin/ttlname${+offer.female}`, language, "nat"));
    this.#keys = greetingKeys(rom);
    this.#letters = [...this.#keys.keys()];
  }
  #name(field: Field, id: number) {
    if (field === "title") return id < 700 ? this.#accolade(id) : this.#label(20000 + id);
    return this.#label((field === "style" ? 30000 : 10000) + id);
  }
  #open() {
    const v = { ...this.offer.current, ...this.#changes };
    if (this.#row === 5) return this.close(Object.keys(this.#changes).length ? this.#changes : undefined);
    if (this.#row === 1) this.#editor = { field: "birthday", date: { ...v.birthday }, index: 0 };
    else if (this.#row === 4) {
      this.#keyPage = 0;
      this.#editor = { field: "greeting", ids: [...v.greeting], index: 0 };
    } else {
      const field = this.#row === 0 ? "location" : this.#row === 2 ? "title" : "style";
      const range = (start: number, length: number) => Array.from({ length }, (_, i) => start + i);
      const ids =
        field === "location"
          ? [300, ...range(0, 18), ...range(200, 8), ...range(310, 192)]
          : field === "title"
            ? [this.offer.vocation, ...range(this.offer.female ? 900 : 800, 59), ...this.offer.titles]
            : range(0, 16);
      this.#editor = { field, ids, index: Math.max(0, ids.indexOf(v[field])) };
    }
  }
  press(key: number, point?: Point) {
    const e = this.#editor;
    if (key & 2) {
      if (!e) return this.close();
      this.#editor = undefined;
      return;
    }
    let ok = !!(key & 0x601);
    let dx = key & 16 ? 1 : key & 32 ? -1 : 0;
    const dy = key & 128 ? 1 : key & 64 ? -1 : 0;
    if (!e) {
      if (point && point.y >= 32 && point.y < 152) this.#row = Math.floor((point.y - 32) / 20);
      else this.#row = wrap(this.#row + dy, 6);
      if (ok || (point && point.y >= 32 && point.y < 152)) this.#open();
    } else if (e.field === "birthday") {
      if (point && point.y >= 50 && point.y < 150) {
        e.index = Math.floor((point.y - 50) / 20);
        dx = point.x < 120 ? -1 : 1;
        ok = e.index === 4;
      } else e.index = wrap(e.index + dy, 5);
      const d = e.date;
      if (e.index === 0) d.year = Math.min(4095, Math.max(1, d.year + dx));
      if (e.index === 1) d.month = 1 + wrap(d.month - 1 + dx, 12);
      const max = days(d.year, d.month);
      d.day = e.index === 2 ? 1 + wrap(d.day - 1 + dx, max) : Math.min(d.day, max);
      if (e.index === 3 && dx) d.shown = !d.shown;
      if (ok) {
        if (e.index < 4) e.index++;
        else {
          this.#changes.birthday = d;
          this.#editor = undefined;
        }
      }
    } else if (e.field === "greeting") {
      const n = this.#letters.length;
      const start = Math.floor(e.index / 50) * 50;
      if (point) {
        if (point.y >= 54 && point.y < 144 && point.x >= 18 && point.x < 238) {
          const i = start + Math.floor((point.y - 54) / 18) * 10 + Math.floor((point.x - 18) / 22);
          if (i >= n) return;
          e.index = i;
          ok = true;
        } else if (point.y >= 148) {
          e.index = n + Math.floor(point.x / 64);
          ok = true;
        }
      } else if (e.index < n) {
        if (dy < 0 && e.index < start + 10) e.index = n + 3;
        else if (dy > 0 && e.index + 10 >= Math.min(n, start + 50)) e.index = n + 3;
        else if (dx || dy) e.index = wrap(e.index + dx + 10 * dy, n);
      } else if (dy) e.index = this.#keyPage * 50;
      else e.index = n + wrap(e.index - n + dx, 4);
      if (e.index < n) this.#keyPage = Math.floor(e.index / 50);
      if (!ok) return;
      const id = this.#letters[e.index];
      if (id !== undefined) {
        if (e.ids.length < 57) e.ids.push(id);
      } else if (e.index < n + 2) {
        this.#keyPage = wrap(this.#keyPage + (e.index === n ? -1 : 1), Math.ceil(n / 50));
        e.index = this.#keyPage * 50;
      } else if (e.index === n + 2) e.ids.pop();
      else {
        this.#changes.greeting = e.ids;
        this.#editor = undefined;
      }
    } else {
      const start = Math.floor(e.index / 8) * 8;
      if (point && point.y >= 32 && point.y < 160) {
        const index = start + Math.floor((point.y - 32) / 16);
        if (index >= e.ids.length) return;
        e.index = index;
        ok = true;
      } else if (point && point.y >= 160) dx = point.x < 128 ? -1 : 1;
      if (dx)
        e.index = Math.min(
          e.ids.length - 1,
          wrap(start / 8 + dx, Math.ceil(e.ids.length / 8)) * 8 + (e.index % 8),
        );
      if (dy) e.index = wrap(e.index + dy, e.ids.length);
      const id = e.ids[e.index];
      if (ok && id !== undefined) {
        this.#changes[e.field] = id;
        this.#editor = undefined;
      }
    }
  }
  #keyPage = 0;
  draw(p: Panel) {
    p.clear();
    const label = this.#label,
      e = this.#editor;
    p.window(4, 4, 248, 184);
    const v = { ...this.offer.current, ...this.#changes };
    const date = v.birthday;
    const heading = e ? { location: 2, birthday: 3, title: 4, style: 5, greeting: 6 }[e.field] : 1;
    if (e?.field !== "greeting") p.text(16, 12, label(heading), 224);
    if (!e) {
      const values = [
        this.#name("location", v.location),
        date.shown ? `${date.day} ${label(19 + date.month)} ${date.year}` : label(120),
        this.#name("title", v.title),
        this.#name("style", v.style),
        label(v.greeting.length ? 19 : 18),
        "",
      ];
      values.forEach((value, i) => {
        const y = 34 + i * 20;
        p.text(24, y, label(i === 5 ? 12 : i + 2), 78);
        p.text(110, y, value, 130);
      });
      p.cursor(8, 34 + 20 * this.#row);
      p.text(16, 162, v.greeting.map((id) => this.#keys.get(id)).join(""), 224);
    } else if (e.field === "birthday") {
      const d = e.date;
      p.text(20, 32, label(15), 214);
      [String(d.year), label(19 + d.month), String(d.day), label(d.shown ? 17 : 16), label(12)].forEach(
        (value, i) => {
          const y = 52 + 20 * i;
          p.text(102, y, value, 88);
          if (i !== 4) {
            p.text(55, y, "<");
            p.text(195, y, ">");
          }
        },
      );
      p.cursor(22, 52 + e.index * 20);
    } else if (e.field === "greeting") {
      for (let i = 0; i < 3; i++)
        p.text(
          17,
          12 + 13 * i,
          e.ids
            .slice(i * 19, i * 19 + 19)
            .map((id) => this.#keys.get(id))
            .join(""),
          218,
        );
      const n = this.#letters.length,
        start = 50 * this.#keyPage;
      this.#letters.slice(start, start + 50).forEach((id, i) => {
        const x = 22 + 22 * (i % 10),
          y = 56 + 18 * Math.floor(i / 10);
        p.text(x, y, id === 255 ? "_" : (this.#keys.get(id) ?? ""), 16);
        if (e.index === start + i) p.cursor(x - 14, y);
      });
      ["<", ">", "<-", label(12)].forEach((s, i) => {
        p.text(20 + i * 64, 152, s, 42);
        if (e.index === n + i) p.cursor(5 + 64 * i, 152);
      });
      p.text(100, 170, `${e.ids.length} / 57`);
    } else {
      const start = Math.floor(e.index / 8) * 8;
      e.ids.slice(start, start + 8).forEach((id, i) => {
        p.text(24, 34 + i * 16, this.#name(e.field, id), 216);
      });
      p.cursor(8, 34 + (e.index % 8) * 16);
      p.text(28, 166, "<");
      p.text(220, 166, ">");
      p.text(104, 166, `${1 + start / 8} / ${Math.ceil(e.ids.length / 8)}`);
    }
  }
}
