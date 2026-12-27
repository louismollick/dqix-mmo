import { readFont } from "@dqix/rom/glyph";
import { type Appearance, type CreateHero, type CreationKey, choices } from "@dqix/wire/messages";
import { Console, type Program } from "./console.ts";

// Only overlay 21 owns a new Hero. Its menu is shared with the inn, which
// must never accept this action. The original party record owns every field.
const STATE = 0x020f33d8;
export function creating(c: Console) {
  return c.memory[0x01ffd366] === 21 && !c.memory[STATE + 0x63d4] && !c.receiveParty;
}

export const fields = Object.keys(choices) as (keyof Appearance)[];
// Yield between frames so hidden scene playback shares the event loop
// with live games. Leave room in the 2 ms budget for the next frame.
export function slices(active = () => true) {
  let until = performance.now() + 1.1;
  return async (force = false) => {
    if (!force && performance.now() < until) return;
    await new Promise<void>((resume) => setImmediate(resume));
    if (!active()) throw Error("cancelled");
    until = performance.now() + 1.1;
  };
}

export class Creation {
  readonly menu: number;
  readonly member: number;
  constructor(
    readonly c: Console,
    readonly pause = slices(),
  ) {
    const scene = this.word(STATE);
    this.menu = this.word(scene + 0x40);
    this.member = this.word(scene + 0xb4);
  }
  word(at: number) {
    return this.c.view.getUint32(at, true);
  }
  get step() {
    return this.c.memory[this.menu + 0xc58];
  }
  get gender() {
    return this.c.memory[this.menu + 0xda3] ?? 0;
  }
  get appearance() {
    const gender = this.gender;
    const at = this.menu + 0xda4 + gender;
    const get = (offset: number) => this.c.view.getUint8(at + offset);
    return {
      gender,
      body: get(0),
      face: get(2),
      eyes: get(4),
      skin: get(6),
      hair: get(8),
      hairColour: get(10),
    };
  }
  get grid() {
    const get = (i: number) => this.word(this.menu + 0xc2c + 4 * i);
    return { x: get(0), y: get(1), width: get(2), height: get(3), dx: get(4), dy: get(5), cols: get(6) };
  }
  get keyboard() {
    return this.word(this.menu + 0xc0);
  }
  get font() {
    const { rom } = this.c.models.program;
    return readFont(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  }
  keys() {
    const list = this.word(this.keyboard + 4);
    const font = this.font;
    const { view, memory } = this.c;
    const glyph = (at: number) => {
      const start = this.word(at);
      if (!start) return -1;
      const code = String.fromCharCode(...memory.subarray(start, memory.indexOf(0, start)));
      return font.findIndex((g) => g.code === code);
    };
    return Array.from({ length: view.getUint16(list + 6, true) }, (_, i): CreationKey => {
      const key = this.word(list) + 20 * i;
      return {
        x: view.getInt16(key, true),
        y: view.getInt16(key + 2, true),
        width: view.getUint16(0x0217f3b2 + 4 * view.getUint8(key + 14), true),
        layout: view.getUint8(key + 12),
        action: view.getUint8(key + 13),
        glyph: glyph(key + 4),
        upper: glyph(key + 8),
      };
    });
  }
  // The keyboard has a separate cursor grid for each layout. Use indices
  // into the same list of keys that touch input uses.
  keyboards() {
    const list = this.word(this.keyboard + 4);
    const { view } = this.c;
    const ids = new Map<number, number>();
    for (let i = 0; i < view.getUint16(list + 6, true); i++)
      ids.set(view.getInt16(this.word(list) + 20 * i + 16, true), i);
    return Array.from({ length: view.getUint16(list + 14, true) }, (_, i) => {
      const grid = this.word(list + 8) + 8 * i;
      const cols = view.getUint8(grid + 1);
      const rows = Array.from({ length: view.getUint8(grid + 2) }, (_, y) =>
        Array.from({ length: cols }, (_, x) => {
          const id = view.getInt16(this.word(grid + 4) + 2 * (y * cols + x), true);
          return id < 0 ? id : (ids.get(id) ?? -1);
        }),
      );
      return { layout: view.getUint8(grid), rows };
    });
  }
  async press(buttons: number, frames: number, touch?: { x: number; y: number }) {
    for (let i = 0; i < frames; i++) {
      await this.pause();
      this.c.frame(i < 2 ? { buttons, touch } : { buttons: 0 });
    }
  }
  async pick(index: number) {
    const { x, y, dx, dy, cols } = this.grid;
    await this.press(0, 8, { x: x + 4 + (index % cols) * dx, y: y + 4 + Math.floor(index / cols) * dy });
  }
  // Activate real keyboard keys, including the original width check.
  async type(name: number[]) {
    const keys = this.keys();
    for (const id of name) {
      const key = keys.find((k) => !k.action && (k.glyph === id || k.upper === id));
      if (!key) return false;
      const layout = key.layout === 3 ? (key.glyph === id ? 1 : 2) : key.layout;
      // Caps lock is only present on the alphabet page.
      if (layout === 2 && this.c.view.getUint8(this.keyboard + 30) > 2)
        await this.press(
          0,
          6,
          keys.find((k) => k.action === 3),
        );
      if (this.c.memory[this.keyboard + 30] !== layout) {
        const tab = keys.find(
          (k) => k.action === (layout === 1 ? 3 : layout === 2 ? 1 : layout === 4 ? 4 : 7),
        );
        if (!tab) return false;
        await this.press(0, 6, tab);
      }
      await this.press(0, 6, key);
    }
    return true;
  }
}

// Instantiating WebAssembly takes longer than a game tick on some hosts.
// Reserve a single private console at startup and queue confirmations on it.
// Discard a trapped instance instead of trying to restore it.
const spares = new WeakMap<Program, Promise<Console | undefined>>();
export function prepareCreation(program: Program) {
  if (!spares.has(program)) spares.set(program, Promise.resolve(new Console(program, { bootTime: 0 })));
}

export async function finishCreation(source: Console, action: CreateHero, active: () => boolean) {
  if (!creating(source)) return;
  const program = source.models.program;
  const previous = spares.get(program);
  const next = Promise.withResolvers<Console | undefined>();
  spares.set(program, next.promise);
  const c = await previous;
  try {
    if (!active()) {
      next.resolve(c);
      return;
    }
    const copy = c ?? new Console(program, { bootTime: 0 });
    const result = await complete(source, copy, action, active);
    next.resolve(copy);
    return result;
  } catch (e) {
    next.resolve(undefined);
    throw e;
  }
}

// Stop at the start of the reveal so the player still sees the animation.
async function complete(source: Console, c: Console, action: CreateHero, active: () => boolean) {
  const state = source.state();
  const pause = slices();
  await pause(true);
  c.restore(state);
  await pause(true);
  const menu = new Creation(c, pause);
  await menu.press(0, 60);
  for (const [i, field] of fields.entries()) {
    if (!active() || menu.step !== i + 1) return;
    await menu.pick(action[field]);
    await menu.press(1, 36);
  }
  if (menu.step !== 8) return;
  if (!(await menu.type(action.name))) return "name";
  await menu.press(8, 10);
  const { gender, body, face, hair, hairColour, skin, eyes } = action;
  const at = menu.member + 0x488;
  const packed = Buffer.from(c.memory.slice(at, at + 28));
  // The default face (and female hairstyle) is listed first, with
  // the preceding styles shifted right one position.
  function style(index: number, first: number) {
    return index === 0 ? first : index <= first ? index - 1 : index;
  }
  if (
    Number(menu.step) !== 9 ||
    fields.some((field) => menu.appearance[field] !== action[field]) ||
    packed[20] !== gender + 2 * skin + 16 * eyes ||
    ((packed[21] ?? 0) & 15) !== hairColour ||
    packed.readUInt32LE(24) !== menu.word(0x0218aa70 + 4 * (gender * 5 + body)) ||
    packed.readUInt16LE(4) !== 0x233c + style(face, gender ? 1 : 4) ||
    packed.readUInt16LE(6) !== 0x2328 + style(hair, gender ? 6 : 0)
  )
    return;
  const font = menu.font;
  const text = action.name.map((id) => font[id]?.code).join("");
  const name = Buffer.from(`${text}\0`, "latin1");
  const matches = () => name.equals(c.memory.subarray(menu.member + 0x3c, menu.member + 0x3c + name.length));
  if (!matches()) return "name";
  await menu.press(1, 4);
  if (!matches()) return "name";
  if (
    !c.memory[STATE + 0x63d4] ||
    !packed.equals(c.memory.subarray(at, at + 28)) ||
    c.saveWrites !== source.saveWrites
  )
    return;
  await menu.pause(true);
  return { state: c.state(), name: text };
}
