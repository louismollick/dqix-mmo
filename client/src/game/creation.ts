import { kerning } from "@dqix/rom/glyph";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";

import {
  type Appearance,
  type CreateHero,
  type CreationScreen,
  choices,
  FRAME_MS,
} from "@dqix/wire/messages";
import type { ShownLetter } from "../render/flat.ts";
import type { GameFont } from "../render/fonts.ts";
import { Panel } from "../render/panel.ts";
import type { Renderer } from "../render/renderer.ts";
import { Appearances } from "./appearance.ts";
import { moveCursor } from "./creation-cursor.ts";
import { type Key, keyboard } from "./creation-keyboard.ts";
import { preview } from "./creation-model.ts";
import { CreationPage, grid } from "./creation-page.ts";
import { front } from "./portrait.ts";

function item<T>(values: readonly T[], index: number) {
  const value = values[index];
  if (value === undefined) throw Error("Missing creation choice");
  return value;
}
const fields = Object.keys(choices) as (keyof Appearance)[];
type Point = { x: number; y: number };
const inside = ({ x, y }: Point, left: number, top: number, w: number, h: number) =>
  x >= left && x < left + w && y >= top && y < top + h;

export class Creator {
  #gender = 0;
  #step = 0;
  #tab = -1;
  #no = false;
  #layout = 1;
  #shift = false;
  #key: Key;
  #buttons = 0;
  #touch = false;
  #turn = 0;
  #angle = front;
  #last = performance.now();
  #repeat = 0;
  #pending = false;

  #model: ReturnType<typeof preview> | undefined;
  readonly #kern;
  readonly #appearances;
  readonly #page;
  readonly #labels;
  readonly #keyboard;
  readonly #drafts;
  constructor(
    private sheet: CreationScreen,

    private rom: Rom,
    private font: GameFont,
    private renderer: Renderer,
    private cue: (offset: number) => void,
    private send: (action: CreateHero) => void,
    private exit: () => void,
  ) {
    this.#appearances = new Appearances(rom);
    this.#page = new CreationPage(rom, sheet.language);
    this.#labels = new Panel(rom, font);
    this.#keyboard = keyboard(rom, font.glyphs);
    this.#kern = kerning(rom.file("data/pack_lv5/fi_s7.bin"));
    this.#drafts = sheet.defaults.map((p) => ({
      choice: { ...p.initial },
      name: [] as number[],
      furthest: 0,
    }));
    this.#key = this.firstKey();
    this.refresh();
  }
  private get draft() {
    return item(this.#drafts, this.#gender);
  }
  private get keys() {
    return this.#keyboard.keys.filter((k) => k.layout & this.#layout);
  }
  private firstKey() {
    return this.keys.find((k) => k.x === 32 && k.y === 64) ?? item(this.keys, 0);
  }
  private get grid() {
    return grid(this.#step);
  }
  private go(step: number) {
    if (step === 7 && this.#step !== 8) {
      this.#layout = 1;
      this.#shift = false;
      this.#key = this.firstKey();
    }
    this.#step = step;
    this.#tab = -1;
    this.#no = false;
    this.draft.furthest = Math.max(this.draft.furthest, Math.min(7, step));
    this.#angle = front;
  }
  retry(action: CreateHero) {
    this.#gender = action.gender;
    for (const field of fields) this.draft.choice[field] = action[field];
    this.draft.name = action.name;
    this.go(8);
    this.#pending = true;
    this.refresh();
    this.send(action);
  }
  refused() {
    this.#pending = false;
    this.go(7);
    this.refresh();
  }

  input(buttons: number, point?: Point) {
    const edge = buttons & ~this.#buttons;
    const tap = point && !this.#touch ? point : undefined;
    this.#buttons = buttons;
    this.#touch = !!point;
    this.#turn = buttons & 768;
    if (point && point.y >= 165 && point.y < 185 && point.x < 72) this.#turn = point.x < 40 ? 512 : 256;
    if (this.#pending) return;
    this.#repeat = performance.now() + 330;
    if (edge || tap) this.act(edge, tap);
  }
  frame(now: number) {
    const elapsed = Math.max(0, Math.min(50, now - this.#last));
    this.#last = now;
    if (!this.#pending && this.#buttons & 240 && now >= this.#repeat) {
      this.#repeat = now + 150;
      this.act(this.#buttons & 240);
      return;
    }
    if (this.#turn === 768) this.#angle = front;
    else if (this.#turn) this.#angle += ((this.#turn === 512 ? 1 : -1) * 0.08 * elapsed) / FRAME_MS;
    if (this.#model) this.renderer.show(this.#model(now, this.#angle));
    if (this.#pending) this.renderer.menuPictures().second.fade = -8;
    this.renderer.draw();
  }

  private act(edge: number, tap?: Point) {
    if (edge & 768 && !(edge & 255)) {
      this.#angle = this.#turn === 768 ? front : this.#angle + (this.#turn === 512 ? 0.08 : -0.08);
      this.frame(performance.now());
      return;
    }
    const back = !!(edge & 2) || !!(tap && inside(tap, 196, 165, 55, 20));
    const yes = !!(edge & 1) || !!(tap && inside(tap, 138, 165, 55, 20));
    const dx = edge & 16 ? 1 : edge & 32 ? -1 : 0,
      dy = edge & 128 ? 1 : edge & 64 ? -1 : 0;
    let confirm = yes || back || !!tap;
    if (back && this.#step === 0) return this.exit();
    if (this.#step === 8) {
      if (back) this.go(7);
      else if (tap || yes || edge & 1024) {
        if (tap) {
          if (!inside(tap, 208, 72, 48, 42)) return;
          const no = tap.y >= 94;
          if (no !== this.#no) {
            this.#no = no;
            this.refresh();
            return;
          }
        }
        if (this.#no) this.go(7);
        else {
          this.#pending = true;
          this.send({
            type: "createHero",
            id: crypto.randomUUID(),
            revision: this.sheet.revision,
            ...this.draft.choice,
            name: [...this.draft.name],
          });
        }
      } else if (dy) this.#no = !this.#no;
    } else if (tap && inside(tap, 120, 8, 128, 16)) {
      const tab = Math.floor((tap.x - 120) / 16);
      if (tab <= this.draft.furthest && tab !== this.#step) this.go(tab);
    } else if ((dx || dy) && !tap && !back && !yes) {
      const field = fields[this.#step];
      const grid = field
        ? { cols: this.grid.cols, count: choices[field] }
        : this.#keyboard.keyboards.find((k) => k.layout & this.#layout)?.rows;
      if (!grid) throw Error("Missing cursor grid");
      const key = field ? this.draft.choice[field] : this.#keyboard.keys.indexOf(this.#key);
      const next = moveCursor(grid, key, this.#tab, this.#step, this.draft.furthest, dx, dy);
      this.#tab = next.tab;
      if (!field) this.#key = item(this.#keyboard.keys, next.key);
      else if (field === "gender") this.#gender = next.key;
      else this.draft.choice[field] = next.key;
    } else if (this.#tab >= 0 && !tap) {
      if (back && this.#step === 7 && this.draft.name.length) this.draft.name.pop();
      else if (back) this.go(this.#step - 1);
      else if (yes && this.#step !== this.#tab) this.go(this.#tab);
    } else if (this.#step === 7) {
      if (back) {
        if (!this.draft.name.length || tap) this.go(6);
        else this.draft.name.pop();
      } else if (edge & 4) {
        this.randomName();
        confirm = true;
      } else if (edge & 8 || (yes && tap)) {
        if (this.draft.name.length) this.go(8);
      } else if (yes || tap) {
        const key = tap ? this.keys.find((k) => inside(tap, k.x, k.y, k.width, 16)) : this.#key;
        if (!key) return;
        this.#key = key;
        this.type(key);
      } else return;
    } else {
      if (back) this.go(this.#step - 1);
      else if (yes) this.go(this.#step + 1);
      else if (tap) {
        this.#tab = -1;
        const field = item(fields, this.#step);
        const { x, y, width, height, cols, dx: sx, dy: sy } = this.grid;
        const pick = Array.from({ length: choices[field] }, (_, i) => i).find((i) =>
          inside(tap, x + (i % cols) * sx, y + Math.floor(i / cols) * sy, width, height),
        );
        if (pick === undefined) return;
        if (field === "gender") this.#gender = pick;
        else this.draft.choice[field] = pick;
        confirm = false;
      }
    }
    this.cue(confirm ? 324 : 428);
    this.refresh();
  }

  // Select chooses from the localized name list for this gender.
  private randomName() {
    const data = item(
      unfold(this.rom.file("data/bin/menu/str_cm.gp2")),
      [2, 1, 3, 0, 4][this.sheet.language - 1] ?? 2,
    )()[0];
    if (!data) return;
    const table = view(data);
    const count = table.getUint32(0, true) & 4095;
    const base = 20000 + 1000 * this.#gender;
    const names: number[] = [];
    for (let i = 0; i < count; i++) {
      const id = table.getUint32(4 + 8 * i, true);
      if (id >= base && id < base + 1000) names.push(4 + count * 8 + table.getUint32(8 + 8 * i, true));
    }
    const start = item(names, Math.floor(Math.random() * names.length));
    const text = latin1(data.subarray(start, data.indexOf(0, start)));
    this.draft.name = (text.match(/<[^>]+>|./g) ?? []).map((code) =>
      this.font.glyphs.findIndex((g) => g.code === code),
    );
  }

  private type(key: Key) {
    const name = this.draft.name;
    switch (key.action) {
      case 1:
        this.#layout = this.#layout === 2 ? 1 : 2;
        this.#shift = false;
        break;
      case 2:
        this.#shift = !this.#shift;
        break;
      case 3:
        this.#layout = 1;
        break;
      case 4:
        this.#layout = 4;
        break;
      case 7:
        this.#layout = 8;
        break;
      case 5:
        name.pop();
        break;
      case 6:
        if (name.length) this.go(8);
        break;
      case 0: {
        const glyph = (this.#layout === 2) !== this.#shift && key.upper >= 0 ? key.upper : key.glyph;
        if (glyph < 0) return;
        const next = [...name.slice(0, 7), glyph];
        // The game checks the width of the existing string plus the
        // new glyph, except for the last slot where it measures all eight.
        const width =
          next.length === 8 ? this.width(next) : this.width(name) + item(this.font.glyphs, glyph).width + 1;
        if (width < 48) {
          this.draft.name = next;
          this.#shift = false;
          if (next.length === 8) this.#key = this.keys.find((k) => k.action === 6) ?? key;
        }
      }
    }
  }

  private width(ids: number[]) {
    return ids.reduce(
      (n, id, i) =>
        n + item(this.font.glyphs, id).width + 1 + (this.#kern.get((ids[i - 1] ?? 255) + 256 * id) ?? 0),
      -1,
    );
  }
  private letters(sample: ShownLetter, ids: number[], left: number) {
    return ids.flatMap((glyph, i) => {
      left += this.#kern.get((ids[i - 1] ?? 255) + 256 * glyph) ?? 0;
      const shape = this.font.glyphs[glyph];
      if (!shape) return [];
      const x = left + shape.left;
      left += shape.width + 1;
      return { ...sample, glyph, x };
    });
  }

  private refresh() {
    const { choice, name } = this.draft;
    const field = fields[this.#step];
    const layout = this.#shift && this.#layout <= 2 ? 3 - this.#layout : this.#layout;
    this.#page.draw(this.renderer.memory, {
      step: this.#step,
      gender: this.#gender,
      index: field ? choice[field] : 0,
      furthest: this.draft.furthest,
      tab: this.#tab,
      key: this.#key,
      layout,
      no: this.#no,
    });
    this.#model = preview(this.#appearances, this.sheet, choice, this.#step);
    this.renderer.show(this.#model(performance.now(), this.#angle));
    const { main, second } = this.renderer.menuPictures();
    const right = this.sheet.language === 4 ? 252 : 244;
    const labels = this.#labels;
    labels.picture.letters = [];
    for (let i = 0; i <= Math.min(this.draft.furthest, 6); i++) {
      const value = choice[item(fields, i)];
      const text = this.#page.text(10000 + 1000 * i + (i === 0 ? 100 * value : value));
      labels.text(
        right - labels.width(text),
        46 + 16 * i,
        text,
        undefined,
        i === this.#step ? 0x3e3e : 0x3e3e3e,
      );
    }
    const sample: ShownLetter = {
      font: 0,
      glyph: 0,
      x: 0,
      y: 158,
      colour: 65535,
      shown: 0x3e3e3e,
      outline: -1,
      place: 4,
      isSprite: false,
    };
    main.version++;
    main.letters = main.letters.filter((l) => l.place !== 4);
    main.letters.push(...labels.picture.letters.map((l) => ({ ...l, place: 4 })));
    if (this.draft.furthest === 7)
      main.letters.push(...this.letters(sample, name, right - 1 - this.width(name)));
    if (this.#step >= 7) {
      const placeholder = this.font.glyphs.findIndex((g) => g.code === "*");
      const ids = [...name, ...Array<number>(8 - name.length).fill(placeholder)];
      second.version++;
      second.letters = second.letters.filter((l) => l.place !== 3);
      second.letters.push(
        ...this.letters(
          { ...sample, place: 3, y: 34, shown: this.#step === 8 ? 0x1e1e1e : sample.shown },
          ids,
          Math.round(128 - this.width(ids) / 2),
        ),
      );
    }
    if (this.#pending) second.fade = -8;
    this.renderer.draw();
  }
}
