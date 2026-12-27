import type { Member, Menu, MenuAction, MenuLook, Slot } from "@dqix/wire/menu";
import type { Panel } from "../render/panel.ts";
import type { Page, Point } from "./field-menu.ts";
import { stepRow, wrap } from "./menu-choice.ts";
import type { MenuData } from "./menu-data.ts";
import { description, slots } from "./menu-details.ts";

type Press = (keys: number, point?: Point, repeat?: boolean) => void;
type Controls = {
  readonly page: Page | undefined;
  row(page: Page): number;
  rows: Partial<Record<Page, number>>;
  push(page: Page): void;
  pop(): void;
  sound(offset: number): void;
  submit(action: MenuAction): void;
  portrait(member: Member, piece: MenuLook["piece"]): void;
  message(text: string): void;
  rotate(step: number): void;
  stopRepeat(): void;
};

export class Equipment {
  #gearSort = new Map<string, number>();
  #moving = 0;
  #start = 0;

  draw(menu: Menu, own: Member[], d: MenuData, p: Panel, other: Panel, ui: Controls) {
    const m = own[ui.row("equip")];
    if (!m) return;
    const slot = slots[ui.row("slots")];
    const equipped = m.equipment.find((e) => e.slot === slot);
    if (!equipped || !slot) return;
    const category = menu.wardrobe.find((w) => w.slot === slot);
    if (!category) return;
    const occupied = category.stacks.filter((s) => s.count);
    const pages = 1 + Math.floor(Math.max(0, ...occupied.map((s) => s.cell)) / 16);
    const stacks = Array.from<(typeof occupied)[number] | undefined>({
      length: Math.min(category.capacity, pages * 16),
    });
    for (const entry of occupied) stacks[entry.cell] = entry;
    const index = Math.min(ui.row("grid"), stacks.length);
    const stack = ui.page === "slots" ? undefined : stacks[index - 1];
    const choice = stack?.choices.find((c) => c.member === m.id);
    const info = description(
      other,
      d,
      index <= 0 || ui.page === "slots" ? equipped.item : (stack?.item ?? null),
      m,
      choice,
      index <= 0 || ui.page === "slots" ? equipped.vocations : (stack?.vocations ?? 0),
    );
    p.background("data/ani/bg_eq.gp2", d.equipmentBackground);
    // Try on the highlighted piece here. The original waits for confirmation.
    ui.portrait(m, stack && !choice?.refusal ? { slot, item: stack.item } : null);
    if (ui.page === "slots") this.#start = 0;
    else if (index > 0) this.#start = Math.floor((index - 1) / 16) * 16;
    const start = Math.min(this.#start, (pages - 1) * 16);
    const order = this.#gearSort.get(slot) ?? 0;
    wardrobe(p, d, m, slot, equipped, stacks, ui.page, index, this.#moving, start, order);
    const discard = ui.page === "gearDiscard" || ui.page === "gearAgain";
    if (ui.page === "wear" || discard) {
      const page = ui.page;
      const labels = (discard ? [10, 11] : stack ? [0, 1, 2, 3] : [4, 3]).map(d.equip);
      const x = discard ? 184 : 94,
        y = discard ? 96 : 72,
        w = discard ? 64 : 80;
      p.dimText();
      if (discard && stack) {
        p.window(8, 136, 240, 48);
        p.wrap(16, 144, 224, 3, d.prompt(d.equip(page === "gearDiscard" ? 11000 : 11001), stack.item));
      }
      p.list(x, y, w, labels, ui.row(page));
      const press: Press = (keys, point, repeat = false) => {
        const i = ui.row(page);
        if (point) {
          if (point.x < x || point.x >= x + w || point.y < y + 3) return;
          const row = Math.floor((point.y - y - 3) / 14);
          if (row >= labels.length) return;
          if (row !== i) {
            ui.rows[page] = row;
            return;
          }
        } else if (keys & 192) {
          ui.rows[page] = stepRow(i, keys & 128 ? 1 : -1, labels.length, repeat);
          return;
        } else if (!(keys & 0x401)) return;
        ui.sound(324);
        if (discard && stack) {
          if (!i && stack.discard === 2 && page === "gearDiscard") {
            ui.push("gearAgain");
            return;
          }
          if (page === "gearAgain") ui.pop();
          ui.pop();
          ui.pop();
          if (!i) ui.submit({ kind: "discardGear", slot, item: stack.item });
          return;
        }
        if (i === 2 && stack) {
          if (stack.discard === 1 || stack.discard === 2) ui.push("gearDiscard");
          else ui.message(d.prompt(d.text(9064), stack.item));
          return;
        }
        ui.pop();
        if (i === 1 && stack) {
          this.#moving = stack.item;
          ui.push("move");
          return;
        }
        if (i) return;
        if (choice?.refusal) {
          ui.message(d.label(33));
          return;
        }
        ui.submit(
          stack
            ? { kind: "equip", member: m.id, slot, item: stack.item }
            : { kind: "unequip", member: m.id, slot },
        );
        ui.pop();
      };
      return { info, press };
    }
    const press: Press = (keys, point, repeat = false) => {
      const dx = keys & 16 ? 1 : keys & 32 ? -1 : 0,
        dy = keys & 128 ? 1 : keys & 64 ? -1 : 0;
      if (point && point.y >= 176 && point.x < 128) {
        if (point.x < 40) {
          if (ui.page === "grid") ui.sound(624);
          ui.pop();
          return;
        }
        return press(2048);
      }
      if (ui.page === "grid" && (keys & 4 || (point && point.y >= 176 && point.x >= 128))) {
        ui.sound(324);
        this.#gearSort.set(slot, order + 1);
        const by = (["name", "type", "equippable"] as const)[order % 3] ?? "name";
        ui.submit({ kind: "sortGear", member: m.id, slot, by });
        return;
      }
      if (keys & 768 || (point && point.x < 124)) {
        ui.rotate(keys & 512 || (point && point.x < 64) ? -1 : 1);
        return;
      }
      if (keys & 2048) {
        ui.sound(324);
        ui.rows.equip = wrap(ui.row("equip") + 1, own.length);
        return;
      }
      if (ui.page === "slots") {
        if (point && point.x >= 124) {
          const next = Math.floor(point.y / 24);
          if (next !== ui.row("slots")) {
            ui.rows.slots = next;
            return;
          }
        } else if (dy) {
          ui.rows.slots = stepRow(ui.row("slots"), dy, slots.length, repeat);
          return;
        } else if (!(keys & 0x401)) return;
        ui.sound(324);
        ui.push("grid");
      } else if (point && point.x >= 128) {
        if (point.y < 18 && ui.page !== "move") {
          ui.sound(324);
          this.#start = 0;
          ui.rows.slots = Math.floor((point.x - 128) / 16);
          ui.rows.grid = 0;
          return;
        }
        if (point.y >= 154 && stacks.length > 16) {
          ui.sound(324);
          ui.rows.grid = 16 * wrap(start / 16 + (point.x < 192 ? -1 : 1), Math.ceil(stacks.length / 16)) + 1;
          return;
        }
        const next =
          point.y < 44
            ? 0
            : 1 +
              start +
              Math.floor((point.y - 44) / 27) * 4 +
              Math.min(3, Math.max(0, Math.floor((point.x - 132) / 29)));
        if (next < 0 || next > stacks.length) return;
        if (next !== index) {
          if (next) ui.sound(428);
          ui.rows.grid = next;
          return;
        }
        press(1);
      } else if (dy || dx) {
        // Category tabs (-1), worn piece (0) and four-column grid (1+)
        // are separate selectors. Crossing between them takes a new press.
        if (index <= 0 && dx) {
          if (ui.page === "move") return;
          const tab = stepRow(ui.row("slots"), dx, slots.length, repeat);
          if (tab !== ui.row("slots")) {
            ui.sound(324);
            this.#start = 0;
          }
          ui.rows.slots = tab;
          return;
        }
        let next = index;
        if (index <= 0 || (index <= start + 4 && dy < 0)) {
          if (repeat || ui.page === "move") return;
          next = index > 0 ? 0 : Math.max(-1, index + dy);
          if (next === 1) next += start;
          ui.stopRepeat();
        } else if (dx) {
          const col = (index - 1) % 4;
          const to = stepRow(col, dx, 4, repeat);
          const turn = Math.abs(to - col) === 3 ? dx : 0;
          next = 1 + wrap(start / 16 + turn, pages) * 16 + (index - 1 - start - col) + to;
        } else if (index + 4 * dy <= start + 16) next += 4 * dy;
        if (next === index || next > stacks.length) return;
        ui.rows.grid = next;
        if (next || index < 0) ui.sound(428);
      } else if (keys & 0x401) {
        if (index < 0) return;
        ui.sound(324);
        if (ui.page === "move") {
          if (!index) return;
          ui.pop();
          if (this.#moving !== stack?.item)
            ui.submit({
              kind: "moveGear",
              slot,
              item: this.#moving,
              cell: index - 1,
              to: stack?.item ?? null,
            });
          return;
        }
        if (index && !stack) return;
        if (!stack && equipped.item === null) {
          ui.rows.grid = start + 1;
          return;
        }
        ui.push("wear");
      }
    };
    return { info, press };
  }
}

function wardrobe(
  p: Panel,
  d: MenuData,
  m: Member,
  slot: Slot,
  equipped: Member["equipment"][number],
  stacks: (Menu["wardrobe"][number]["stacks"][number] | undefined)[],
  page: string | undefined,
  index: number,
  moving: number,
  start: number,
  order: number,
) {
  const worn = (item: number, x: number, y: number) => {
    p.icon(d.icon(item), x, y, 0.78);
    p.icon("data/ani/spr_eq.pac", x + 5, y + 2, 1, d.equippedMark, (c) => c && 0x063014);
  };
  if (page === "slots") {
    slots.forEach((s, i) => {
      const item = m.equipment.find((e) => e.slot === s)?.item ?? null;
      const y = i * 24;
      p.window(128, y, 128, 24, 0x0b0b0b);
      if (item !== null) worn(item, 145, y + 12);
      p.text(160, y + 7, d.item(item), 90, i === slots.indexOf(slot) ? 0x133623 : undefined);
      if (i === slots.indexOf(slot)) p.cursor(118, y + 7);
    });
  } else {
    slots.forEach((s, i) => {
      p.rect(128 + i * 16, 0, 16, 18, s === slot ? 0x1d2831 : 0x121212);
      p.rect(129 + i * 16, 1, 14, 16, s === slot ? 0x141d2a : 0x070707);
      p.icon("data/ani/spr_eq.pac", 136 + 16 * i, 9, 0.8, (s === slot ? 18 : 7) + i, (colour) => {
        const selected = s === slot;
        if (colour === 0x121212) return selected ? 0x3e3e3e : 0x282828;
        if (colour === 0x0c0c0c) return selected ? 0x141d2a : 0x070707;
        return selected ? 0x1d2831 : 0x0e0e0e;
      });
    });
    p.window(128, 18, 128, 26, 0x080808);
    p.window(128, 43, 128, 133, 0x111a22);
    p.rect(131, 43, 122, 115, 0x0d1924);
    if (equipped.item !== null) worn(equipped.item, 142, 32);
    p.text(155, 27, d.item(equipped.item), 94, index ? undefined : 0x133623);
    stacks.slice(start, start + 16).forEach((s, i) => {
      const x = 147 + (i % 4) * 29,
        y = 58 + Math.floor(i / 4) * 27;
      const selected = i + 1 + start === index;
      p.rect(
        x - 13,
        y - 13,
        26,
        26,
        selected ? 0x0b283c : page === "move" && s?.item === moving ? 0x15210d : 0x050910,
      );
      if (s) {
        const refusal = s.choices.find((c) => c.member === m.id)?.refusal;
        const unavailable = refusal && refusal !== "unchanged" && refusal !== "cursed";
        p.icon(d.icon(s.item), x, y, 0.9, undefined, unavailable ? (c) => (c >>> 1) & 0x1f1f1f : undefined);
        p.number(x + 12, y + 2, s.count);
      }
      if (selected) {
        const ink = page === "grid" || page === "move" ? 0x25360b : 0x222222;
        for (const dx of [-13, 11])
          for (const dy of [-13, 11]) {
            p.rect(x + dx - (dx > 0 ? 5 : 0), y + dy, 7, 2, ink);
            p.rect(x + dx, y + dy - (dy > 0 ? 5 : 0), 2, 7, ink);
          }
      }
    });
    if (index < 0) p.cursor(122 + 16 * slots.indexOf(slot), 2);
    if (!index) p.cursor(126, 26);
    if (stacks.length > 16) p.pageArrows(141, 239, 166);
    p.text(180, 161, `${1 + start / 16} / ${Math.max(1, Math.ceil(stacks.length / 16))}`);
  }
  const hint = (tile: number, x: number, w = 32, h = 16) =>
    p.obj("data/ani/clmm.gp2", d.infoSprites, tile, 1, x, 176, w, h);
  hint(28, 0);
  hint(24, 32, 16);
  hint(8, 40);
  hint(16, 72);
  hint(0, 96);
  if (page !== "slots") {
    // Background maps in the ROM are ordered by type, name, usability, unsorted.
    p.sortLabel(d.equipmentBackground, order ? 7 - (order % 3) : 8);
    hint(50, 128);
    hint(58, 160);
    hint(66, 192, 8);
  }
}
