import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { ArtReader } from "@dqix/wire/art";
import {
  type Appearance,
  type CreateHero,
  type CreationKey,
  type CreationScreen,
  choices,
  FRAME_MS,
} from "@dqix/wire/messages";
import { Decoder } from "@dqix/wire/stream";
import { TextureReader } from "@dqix/wire/textures";
import type { ShownLetter } from "../render/flat.ts";
import type { GameFont } from "../render/fonts.ts";
import type { Renderer } from "../render/renderer.ts";
import { moveCursor } from "./creation-cursor.ts";
import { type Options, preview } from "./creation-model.ts";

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
  #key: CreationKey;
  #buttons = 0;
  #touch = false;
  #turn = 0;
  #angle = 0.12;
  #last = performance.now();
  #repeat = 0;
  #pending = false;
  #typeLabel: ShownLetter[] = [];
  #model: ReturnType<typeof preview> | undefined;
  readonly #kern = new Map<number, number>();
  readonly #options: Options[];
  readonly #textures: TextureReader;
  readonly #drafts;
  constructor(
    private sheet: CreationScreen,
    art: ArtReader,
    private rom: Rom,
    private font: GameFont,
    private renderer: Renderer,
    private play: (messages: CreationScreen["music"]) => void,
    private send: (action: CreateHero) => void,
    private exit: () => void,
  ) {
    this.#textures = new TextureReader(art);
    const metrics = view(rom.file("data/pack_lv5/fi_s7.bin"));
    for (let i = 0; i < metrics.getUint32(8, true); i++) {
      const at = metrics.getUint32(12, true) + 4 * i;
      this.#kern.set(metrics.getUint16(at, true), metrics.getInt8(at + 2));
    }
    this.#drafts = sheet.pages.map((p) => ({ choice: { ...p.initial }, name: [] as number[], furthest: 0 }));
    this.#options = sheet.pages.map((p) =>
      p.steps.map(({ pictures }) => {
        const decoder = new Decoder(art);
        return pictures.map((packet) =>
          decoder.decode(Uint8Array.from(atob(packet), (ch) => ch.charCodeAt(0))),
        );
      }),
    );
    this.#key = this.firstKey();
    this.play(sheet.music);
    this.refresh();
  }
  private get draft() {
    return item(this.#drafts, this.#gender);
  }
  private get keys() {
    return this.sheet.keys.filter((k) => k.layout & this.#layout);
  }
  private firstKey() {
    return this.keys.find((k) => k.x === 32 && k.y === 64) ?? item(this.keys, 0);
  }
  private get grid() {
    return item(item(this.sheet.pages, this.#gender).steps, this.#step).grid;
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
    this.#angle = 0.12;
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
    if (this.#turn === 768) this.#angle = 0.12;
    else if (this.#turn) this.#angle += ((this.#turn === 512 ? 1 : -1) * 0.08 * elapsed) / FRAME_MS;
    if (this.#model) this.renderer.show(this.#model(now, this.#angle));
    if (this.#pending) this.renderer.menuPictures().second.fade = -8;
    this.renderer.draw();
  }

  private act(edge: number, tap?: Point) {
    if (edge & 768 && !(edge & 255)) {
      this.#angle = this.#turn === 768 ? 0.12 : this.#angle + (this.#turn === 512 ? 0.08 : -0.08);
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
        : this.sheet.keyboards.find((k) => k.layout & this.#layout)?.rows;
      if (!grid) throw Error("Missing cursor grid");
      const key = field ? this.draft.choice[field] : this.sheet.keys.indexOf(this.#key);
      const next = moveCursor(grid, key, this.#tab, this.#step, this.draft.furthest, dx, dy);
      this.#tab = next.tab;
      if (!field) this.#key = item(this.sheet.keys, next.key);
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
    this.play(confirm ? this.sheet.confirm : this.sheet.cursor);
    this.refresh();
  }

  // Select chooses from the localized name list for this gender.
  private randomName() {
    const data = item(unfold(this.rom.file("data/bin/menu/str_cm.gp2")), this.sheet.namesMember)()[0];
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

  private type(key: CreationKey) {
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
        if (width <= this.sheet.limit) {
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
    const index =
      this.#step === 8
        ? Number(this.#no)
        : this.#step === 7
          ? Math.log2(this.#shift && this.#layout <= 2 ? 3 - this.#layout : this.#layout)
          : field && field !== "gender"
            ? choice[field]
            : 0;
    const steps = item(this.#options, this.#gender);
    const pictures = item(steps, this.#step);
    const screen = item(pictures, index);
    const { memory } = this.renderer;
    memory.clear();
    for (const frame of pictures.slice(0, index + 1))
      for (const { address, data, paint } of frame.memory) memory.write(address, data, paint);
    const sprites = memory.spriteLists.halves;
    const move = (slot: number, x: number, y: number) => {
      const at = (1024 + slot) / 2;
      sprites[at] = ((sprites[at] ?? 0) & ~255) | (y & 255);
      sprites[at + 1] = ((sprites[at + 1] ?? 0) & ~511) | (x & 511);
    };
    // Visited tabs keep their white number when going back.
    for (let i = this.#step + 1; i <= this.draft.furthest; i++) {
      const slot = 112 + 8 * i;
      move(slot, 120 + 16 * i, 8);
      const at = (1024 + slot) / 2;
      sprites[at + 1] = 0x4000 | (120 + 16 * i);
      sprites[at + 2] = 0xa040 + 4 * i;
    }
    if (this.#tab >= 0 || this.#step === 7) {
      const { x, y, width } = this.#tab >= 0 ? { x: 120 + 16 * this.#tab, y: 8, width: 16 } : this.#key;
      for (let i = 0; i < 4; i++) move(240 + i * 8, x - 4 + (i % 2) * width, y - 4 + (i >> 1) * 16);
    }
    this.#model = preview(item(this.sheet.pages, this.#gender), steps, choice, screen, this.#textures);
    this.renderer.show(this.#model(performance.now(), this.#angle));
    const { main, second } = this.renderer.menuPictures();
    // The body row gives us the translated label and right alignment
    // for every numbered choice, including rows revisited via the tabs.
    const value = (l: ShownLetter) => l.font === 0 && l.x > 180;
    if (this.#step >= 1 && !this.#typeLabel.length) {
      const white = main.letters.find((l) => value(l) && l.y === 46);
      if (white)
        this.#typeLabel = main.letters
          .filter((l) => value(l) && l.y === 62)
          .map((l) => ({ ...white, x: l.x, glyph: l.glyph }));
    }
    for (let i = 1; i <= Math.min(this.draft.furthest, 6); i++) {
      if (i === this.#step) continue;
      const y = 46 + i * 16;
      const row = this.#typeLabel;
      const digit = row.at(-1);
      if (!digit) continue;
      const number = String(choice[item(fields, i)] + 1);
      const ids = [...number].map((c) => this.font.glyphs.findIndex((g) => g.code === c));
      const shift = this.width(ids) - this.width([digit.glyph]);
      main.letters = main.letters.filter((l) => !value(l) || l.y !== y);
      main.letters.push(
        ...row.slice(0, -1).map((l) => ({ ...l, x: l.x - shift, y })),
        ...this.letters({ ...digit, y }, ids, digit.x - shift),
      );
    }
    const sample = this.#typeLabel[0];
    if (sample && this.draft.furthest === 7) {
      main.version++;
      main.letters = main.letters.filter((l) => !(l.font === 0 && l.y === 158));
      main.letters.push(
        ...this.letters(
          { ...sample, y: 158 },
          name,
          (this.sheet.namesMember === 0 ? 251 : 243) - this.width(name),
        ),
      );
    }
    if (this.#step >= 7) {
      const stars = second.letters.filter((l) => l.y === 34 && l.font === 0);
      if (stars[0]) {
        // The flat chip can reuse its last picture when only the name
        // changes. Clear deleted letters even if the cursor never moved.
        const placeholder = this.font.glyphs.findIndex((g) => g.code === "*");
        const ids = [...name, ...stars.slice(name.length).map(() => placeholder)];
        second.version++;
        second.letters = second.letters
          .filter((l) => !stars.includes(l))
          .concat(this.letters(stars[0], ids, Math.round(128 - this.width(ids) / 2)));
      }
    }
    if (this.#pending) second.fade = -8;
    this.renderer.draw();
  }
}
