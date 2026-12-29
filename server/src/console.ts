/**
 * One running game: the compiled C++ (game/build/game.wasm) with the program
 * data of the operator's ROM. The game's own threads ("contexts") each get a
 * stack here; `frame()` runs all of them until the game waits for the next
 * frame, 60 times a second.
 */
import { createHash } from "node:crypto";
import { readdirSync, readFileSync } from "node:fs";
import { join } from "node:path";
import { faces, GLYPH_SIZE, glyphOrigin, glyphTextures, ROWS, readFont, SMALL_GLYPHS } from "@dqix/rom/glyph";
import { LOADED_PALETTES, MENU_INKS, PALETTE_ORIGIN, SPRITE_TEXT } from "@dqix/rom/palettes";
import { type Module, readProgram } from "@dqix/rom/program";
import { Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { stickYaw } from "@dqix/rom/walk";
import { Loader } from "@dqix/sound/load";
import { ArtIndex } from "@dqix/wire/art";
import type { Ghost } from "@dqix/wire/ghost";
import type { DialogueAction, MenuAnswer, PickRow } from "@dqix/wire/messages";
import type { VideoWrites } from "@dqix/wire/stream";
import { border, letter, smallLetter, WINDOW_TILES } from "@dqix/wire/tiles";
import { type BattleInput, forgetBattle } from "./battle.ts";
import { readMap } from "./collection.ts";
import { type FieldHistory, observeActivity, observeField, observePrompt } from "./field-view.ts";
import { modelOf } from "./ghost.ts";
import { advanceMenu, type MenuCommand, type MenuRefusal, type MenuSession } from "./menu.ts";
import { Models } from "./models.ts";
import { Origins } from "./origins.ts";
import { hasQuickSave, keepsRoster, resumeSlot, SAVE_SIZE, SLOT, storable, summarize } from "./save.ts";
import { readSales, type Sales, SHOP, shopDay, stock } from "./shop.ts";
import { Sound } from "./sound.ts";
import { TextureSets } from "./textures.ts";
import { readVitals } from "./vitals.ts";

/** The build's list of where the original data points at functions: [address, index in ds_functions]. */
type Build = { fixups: Record<string, [number, number][]> };

/** What all games share: the compiled code and the ROM. */
export type Program = {
  checkpointVersion: string;
  /** Checkpoint plus the exact build required to replay later frames. */
  version: string;
  sales: Sales | null;
  letters: string[];
  code: WebAssembly.Module;
  writeQuickSave(memory: Uint8Array): Uint8Array | undefined;
  build: Build;
  rom: Rom;
  readonly art: ArtIndex;
  missingArt: number;
  readonly missingModels: Set<number>;
  modules: Module[];
  /** The sequences and instruments that games played so far. */
  sounds: Loader;
};

// Bump for incompatible changes to the checkpoint or its meaning, including
// the field menu, dialogue, guest drawings and the saved background picture.
export const CHECKPOINT_FORMAT = 3;

/** The compiled game (game/tools/build.ts). DQIX_BUILD picks another, such as the checked one. */
const BUILD = process.env.DQIX_BUILD ?? join(import.meta.dir, "../../game/build");

function sources(dir: string) {
  const source = join(import.meta.dir, "../..", dir);
  return readdirSync(source, { recursive: true, encoding: "utf8" })
    .filter((f) => f.endsWith(".ts") && !f.endsWith(".test.ts"))
    .sort()
    .map((file) => ({ file, path: join(source, file) }));
}

export function checkpointPackages() {
  // Browser playback and the offline renderer never run the server's silent driver.
  const playback = ["feed.ts", "offline.ts", "output.ts", "worklet.ts"];
  const sound = sources("packages/sound/src").filter(({ file }) => !playback.includes(file));
  return [...sound, ...sources("packages/rom/src")];
}

export function loadProgram(romPath: string, shopPath = process.env.DQIX_SHOP, build = BUILD): Program {
  const bytes = readFileSync(romPath);
  const rom = new Rom((offset, length) => bytes.subarray(offset, offset + length));
  let art: ArtIndex | undefined;
  const code = readFileSync(join(build, "game.wasm"));
  const shop = shopPath ? readFileSync(shopPath, "utf8") : null;
  const manifest = readFileSync(join(build, "game.json"));
  // A checkpoint also contains suspended calls, pointers and the silent sound driver.
  const hash = createHash("sha256")
    .update(`checkpoint-${CHECKPOINT_FORMAT}`)
    .update(bytes)
    .update(code)
    .update(manifest);
  if (shop !== null) hash.update("shop").update(shop);
  for (const { file, path } of checkpointPackages()) hash.update(file).update(readFileSync(path));
  // These files interpret the saved ROM offsets, bindings and sound state.
  for (const file of ["origins.ts", "models.ts", "textures.ts", "sound.ts"])
    hash.update(file).update(readFileSync(join(import.meta.dir, file)));
  const checkpointVersion = hash.copy().digest("hex");
  for (const { file, path } of [...sources("server/src"), ...sources("packages/wire/src")])
    hash.update(file).update(readFileSync(path));
  const module = new WebAssembly.Module(code);
  return {
    missingArt: 0,
    missingModels: new Set(),
    get art() {
      art ??= new ArtIndex(rom);
      return art;
    },
    sales: shop === null ? null : readSales(shop),
    letters: readFont(rom.file("data/pack_lv5/fi_me.bin"), rom.file("data/pack_lv5/fd_me.bin")).map(
      (g) => g.code,
    ),
    checkpointVersion,
    version: `${checkpointVersion}:${hash.digest("hex")}`,
    code: module,
    writeQuickSave: quickSaveWriter(module),
    build: JSON.parse(manifest.toString("utf8")),
    rom,
    modules: readProgram(rom),
    sounds: new Loader(rom, false),
  };
}

export type Guest = { player: Console; greeting: boolean };

type Exports = {
  memory: WebAssembly.Memory;
  __stack_pointer: WebAssembly.Global<"i32">;
  ds_functions: WebAssembly.Global<"i32">;
  gList: WebAssembly.Global<"i32">;
  gInput: WebAssembly.Global<"i32">;
  gLeaveVisit: WebAssembly.Global<"i32">;
  gHost: WebAssembly.Global<"i32">;
  gSaveMemory: WebAssembly.Global<"i32">;
  gDrawn: WebAssembly.Global<"i32">;
  gDrawnCount: WebAssembly.Global<"i32">;
  gMovie: WebAssembly.Global<"i32">;
  DisplayPages(): number;
  DrawnHero(): number;
  party_field_ready(): number;
  write_portable(): number;
  inn_book(): number;
  inn_card(outgoing: number): number;
  inn_receive(): number;
  inn_credit(): void;
  battle_choosing(): number;
  battle_prompt(): number;
  battle_open(generation: number, command: number): number;
  battle_submit(
    generation: number,
    flee: number,
    a: number,
    b: number,
    c: number,
    d: number,
    joint: number,
  ): number;
  party_ready(joining: number): number;
  party_join(slot: number, mask: number, joining: number): number;
  party_pending(players: number): bigint;
  party_recap(advance: number): number;
  party_suspend(pending: number, owner: number): void;
  party_record(): number;
  shop_greeting(): number;
  shop_root(): number;
  shop_item(item: number): number;
  shop_price(entry: number): number;
  shop_capacity(entry: number): number;
  shop_award(member: number, entry: number): number;
  shop_buy(item: number, count: number, recipient: number, wear: number): number;
  shop_sell(item: number, count: number, owner: number, index: number): void;
  shop_leave(): void;
  field_menu(): number;
  field_root(): number;
  field_pick(page: number, row: number): number;
  field_actions(member: number): number;
  field_effect(item: number): number;
  field_use(holder: number, target: number, id: number, index: number): number;
  field_lock(command: number): number;

  field_vocations(item: number): number;
  field_item_flags(item: number): number;
  field_transfer(from: number, index: number, item: number, to: number, target: number): number;
  field_restrictions(member: number, item: number): number;
  field_preview(member: number, item: number, includeShieldSkill: number): number;
  field_equip(member: number, slot: number, category: number, item: number): number;
  field_tactics(member: number, tactic: number): void;
  party_progress(leaving: boolean): number;
  party_progress_current(): number;
  party_progress_size(): number;
  party_return(): void;
  run_context(context: number): void;
  asyncify_start_unwind(buffer: number): void;
  asyncify_stop_unwind(): void;
  asyncify_start_rewind(buffer: number): void;
  asyncify_stop_rewind(): void;
};

export const BUTTONS = {
  a: 1,
  b: 2,
  select: 4,
  start: 8,
  right: 16,
  left: 32,
  up: 64,
  down: 128,
  r: 256,
  l: 512,
  x: 1024,
  y: 2048,
};

/** One journaled tick. A turn is a one-shot server selection, never a held button. */
export type Input = {
  buttons: number;
  angle?: number | undefined;
  pick?: { action: PickRow; revision: number; index: number };
  dialogue?: { action: DialogueAction; page: number; command: number };
  menu?: MenuCommand;
  menuId?: string;
  /** Runs inside Game.record. JSON omits functions from the replay journal. */
  commit?: () => boolean | undefined;
  turn?: BattleInput;
  battleMenu?: { generation: number; page: "misc" | "examine" };
  day?: number;
  touch?: { x: number; y: number } | undefined;
};

/** Firmware order: English, French, German, Italian, Spanish. */
export type Language = 1 | 2 | 3 | 4 | 5;

/** The game's main thread, as the SDK keeps it. */
const MAIN_CONTEXT = 0x021113d4;

// Stacks live above the DS's memory, a slot each: the context's address, its
// stack pointer, where its calls are written down while it waits, and the stack.
const SLOTS = 0x03000000;
const SLOT_SIZE = 0x40000;
const SLOT_COUNT = 60;
const SLOT_CALLS = 0x20;
const SLOT_STACK = 0x10000;

// A state is the memory that isn't all zeros, in pieces of this size. Only
// these ranges are ever used; the system never has to find memory for the rest.
const PIECE = 0x4000;
// On ARM Linux comparing two untouched zero pages can stall a checkpoint.
// Back the one shared comparison buffer instead of every console's empty pages.
const EMPTY_PIECE = new Uint8Array(PIECE).fill(0);
const GAME_RAM = [0x01f00000, 0x02c00000] as const;
const REGISTERS = [0x04000000, 0x04004000] as const;
const USED = [
  [0x00000000, 0x00200000], // the program's own stack and tables
  GAME_RAM, // the original's memory, then the program's own variables
  [SLOTS, SLOTS + SLOT_COUNT * SLOT_SIZE],
  REGISTERS,
  [0x05000000, 0x05004000], // palettes
  // Only the four 2D banks in REGIONS can hold tiles and maps.
  [0x06000000, 0x06080000], // main backgrounds
  [0x06200000, 0x06220000], // sub backgrounds
  [0x06400000, 0x06440000], // main sprites
  [0x06600000, 0x06620000], // sub sprites
  [0x06880000, 0x068a4000], // extended palettes
  [0x07000000, 0x07004000], // sprite lists
] as const;
const STATE_HEADER = 48;

// Starting a whole game for every scheduled export stalls all the other
// players. Give each build one synchronous writer. It runs no threads and
// cannot call the host, except for discardable graphics copy notifications.
function quickSaveWriter(code: WebAssembly.Module) {
  const env = Object.fromEntries(
    WebAssembly.Module.imports(code).map(({ name }) => [
      name,
      () => {
        if (name !== "host_copy") throw Error(`Unexpected Quick Save import: ${name}`);
      },
    ]),
  );
  const create = () => new WebAssembly.Instance(code, { env }).exports as Exports;
  let spare: Exports | undefined = create();
  return (source: Uint8Array) => {
    if (source.length < GAME_RAM[1]) throw Error("Incomplete Quick Save memory");
    const writer = spare ?? create();
    spare = undefined; // Never reuse a trapped instance.
    const memory = new Uint8Array(writer.memory.buffer);
    // Reset all writable state used by write_portable, including the
    // registers and the stack. The chip and heap are both inside GAME_RAM.
    memory.fill(0, 0, writer.__stack_pointer.value);
    memory.fill(0, ...REGISTERS);
    memory.set(source.subarray(...GAME_RAM), GAME_RAM[0]);
    const ok = writer.write_portable();
    const at = writer.gSaveMemory.value;
    const save = ok ? memory.slice(at, at + SAVE_SIZE) : undefined;
    spare = writer;
    return save;
  };
}

/** Why the running context stopped: the frame is done, or another context goes on. */
type Next = "frame" | { slot: number; isNew: boolean };

/** The game stopped itself: one of its own checks failed, or it asked for a restart. */
class Halted extends Error {
  readonly reason: number;
  constructor(reason: number) {
    super(`the game halted (${reason})`);
    this.reason = reason;
  }
}

export class Console {
  fieldMenu: MenuSession | null = null;
  fieldTables = 0;
  readonly manuals = new Map<number, number>();
  menuResult: MenuRefusal | null | undefined;
  readonly menuResults: { id: string; reason: MenuRefusal | null }[] = [];
  receiveParty?: (to: number) => number;
  readonly memory: Uint8Array;
  readonly video: VideoWrites;
  readonly view: DataView;
  readonly #program: Program;
  readonly game: Exports;
  /** The game polls the silent clock. Only committed frames publish cues. */
  readonly sound: Sound;
  /** Bus clock when PlayMovie read the current file header. */
  movieClock = 0;
  readonly models: Models;
  readonly origins = new Origins();
  readonly textures = new TextureSets(this);
  /** The inn's guests. Each is captured once, before the game frees its temporary model and textures. */
  guests: readonly Ghost[] = [];
  /** The slot that runs, or ran when the frame ended. */
  #slot = 0;
  #day: number | undefined;
  #isRewinding = false;
  #next: Next | undefined;

  constructor(program: Program, options: { save?: Uint8Array; bootTime: number; language?: Language }) {
    this.#program = program;
    this.models = new Models(this, program);
    this.sound = new Sound(program.sounds);
    const paletteId = program.rom.paths.get("data/ani/bg_def.bncl");
    const canvasPalette = paletteId === undefined ? undefined : program.rom.files[paletteId];
    const windowTiles = Math.min(256, (program.rom.file(WINDOW_TILES).length - 16) / 32);
    const instance = new WebAssembly.Instance(program.code, {
      env: {
        host_sprite_update: (sprite: number, tick: number) => observePrompt(this, sprite, tick),
        host_activity: (actor: number, delta: number) => observeActivity(this, actor, delta),
        host_model: this.models.begin.bind(this.models),
        host_switch: (from: number, to: number, isNew: number) =>
          this.#leave({ slot: this.#slotOf(to), isNew: isNew !== 0 }, from),
        host_frame: () => this.#leave("frame"),
        host_shop: (block: number) => {
          if (!program.sales) return;
          // During a Visit the host's shop is part of the shared world.
          if (!this.receiveParty)
            stock(
              this.view,
              block,
              program.sales,
              this.#day ?? shopDay(Number(this.view.getBigUint64(this.game.gInput.value, true)) * 1000),
              this.playerId,
            );
          this.view.setUint8(block + 0x10c, this.view.getUint8(block + 0x10c) | 0x20);
        },
        host_field_items: (
          to: number,
          capacity: number,
          language: number,
          slots: number,
          spells: number,
          skills: number,
          sizes: number,
        ) => {
          // Archive order by firmware language in the USA ROM.
          const index = [0, 1, 4, 2, 3][language - 1];
          const overlay = program.modules.find((m) => m.name === "ov005");
          if (index === undefined || !overlay) return 0;
          const file = unfold(program.rom.file("data/prm/itemdt.gp2"))[index]?.()[0];
          if (!file || file.length > capacity) return 0;
          const at = 0x0215cc0c - overlay.base;
          this.memory.set(overlay.bytes.subarray(at, at + 8), slots);
          const spell = program.rom.file("data/prm/spelltable.bin");
          const skill = program.rom.file("data/prm/skilltable.bin");
          if (spell.length > 0x1000 || skill.length > 0x4000) return 0;
          this.memory.set(spell, spells);
          this.memory.set(skill, skills);
          this.view.setUint32(sizes, spell.length, true);
          this.view.setUint32(sizes + 4, skill.length, true);
          this.memory.set(file, to);
          // Catalogue::tables follows its two script sizes. Overlay 4
          // recognises the 26 manuals by item ID, each grants one skill.
          this.fieldTables = sizes + 8;
          this.manuals.clear();
          for (let i = 0; i < this.view.getUint16(to, true); i++) {
            const row = to + 12 + 32 * i,
              id = this.view.getUint16(row + 24, true);
            if (id >= 0x56f9 && id <= 0x5712) this.manuals.set(this.view.getUint16(row + 20, true), id);
          }
          return file.length;
        },
        host_party: (to: number) => this.receiveParty?.(to) ?? 0,
        host_read_rom: (offset: number, to: number, length: number) => {
          this.memory.set(program.rom.read(offset, length), to);
          if (length === 24 && this.view.getUint32(to, false) === 0x4d4f4453)
            this.movieClock = Number(this.view.getBigUint64(this.game.gHost.value, true));
          // ROM reads bypass the compiled memory instructions.
          if (length) this.video.pages.fill(1, to >>> 16, ((to + length - 1) >>> 16) + 1);
          this.origins.read(to, length, offset);
        },
        host_unpack: (offset: number, to: number, length: number) => this.origins.read(to, length, 0, offset),
        host_lz: (src: number, dst: number, length: number) => this.origins.decompress(src, dst, length),
        host_letter: (canvas: number, glyph: number, x: number, y: number, colour: number, font: number) => {
          const index = this.#glyph(glyph, font);
          if (index !== undefined && index < 256)
            this.origins.paint(
              this.view,
              canvas,
              x,
              y,
              letter(font, index, colour),
              this.view.getInt8(glyph + 4),
              ROWS,
            );
        },
        host_rect: (
          canvas: number,
          colour: number,
          x: number,
          y: number,
          right: number,
          bottom: number,
          textWindow: number,
        ) => this.origins.paint(this.view, canvas, x, y, { colour }, right - x, bottom - y, !!textWindow),
        host_window_tile: (canvas: number, tile: number, x: number, y: number, textWindow: number) => {
          const index = (tile - this.view.getUint32(0x02107804, true)) / 32;
          if (Number.isInteger(index) && index >= 0 && index < windowTiles)
            this.origins.paint(this.view, canvas, x, y, border(index), 8, 8, !!textWindow);
        },
        host_small_glyph: (dst: number, src: number) => {
          const index = this.#smallGlyph(src);
          if (index !== undefined) this.origins.read(dst, 32, index * 32, SMALL_GLYPHS);
        },
        host_small_letter: (canvas: number, src: number, x: number, y: number) => {
          const index = this.#smallGlyph(src);
          if (index !== undefined)
            this.origins.paint(this.view, canvas, x, y, smallLetter(index), 8, 8, true);
        },
        host_glyph: (dst: number, glyph: number, font: number, style: number) => {
          const index = this.#glyph(glyph, font);
          const face = faces[font];
          const sheet = face && glyphTextures(program.rom, face)[style];
          if (index === undefined || !sheet || (index + 1) * GLYPH_SIZE > sheet.length)
            throw Error("Invalid message glyph");
          const offset = index * GLYPH_SIZE;
          this.memory.set(sheet.subarray(offset, offset + GLYPH_SIZE), dst);
          this.origins.read(dst, GLYPH_SIZE, offset, glyphOrigin(font, style));
        },
        host_guest: (reset: number) => {
          if (reset) {
            this.guests = [];
            return -1;
          }
          if (this.guests.length >= 30) return -1;
          const at = this.view.getUint32(this.game.gDrawn.value, true);
          const size = this.view.getUint32(at, true);
          if (!size || size > 0x20000) return -1;
          const model = modelOf(new Uint32Array(this.memory.buffer, at + 4, size), this);
          if (!model) return -1;
          this.guests = [...this.guests, model];
          return this.guests.length - 1;
        },
        host_sprite_text_palette: (src: number) =>
          this.origins.read(src, SPRITE_TEXT.size, SPRITE_TEXT.offset, PALETTE_ORIGIN),
        host_menu_ink: (src: number, slot: number) =>
          this.origins.read(src, 2, MENU_INKS.offset + slot * 2, PALETTE_ORIGIN),
        host_canvas_palette: (src: number, colour: number) => {
          // The Yes/No cursor and HP panels use inks from the default window palette.
          // The encoder verifies these candidates against the actual upload.
          if (!canvasPalette) return;
          const index = Math.max(0, colour);
          this.origins.read(
            src,
            colour === -2 ? 512 : colour < 0 ? 32 : 2,
            canvasPalette.start + 12 + index * 2,
          );
        },
        host_tint: (src: number, dst: number, length: number, tint: number, scale: number) =>
          this.origins.tint(src, dst, length, tint, !!scale),
        host_tile_run: (dst: number, tiles: number, first: number, step: number) =>
          this.origins.tileRun(dst, tiles, first, !!step),
        host_blit: (src: number, dst: number, length: number, palette: number) =>
          this.origins.copy(src, dst, length, palette),
        host_map_row: (src: number, dst: number, bytes: number, base: number) => {
          if (dst >= 0x06800000) this.textures.clear(dst, bytes);
          if (!this.#grottoRow(src, dst, bytes, base)) this.origins.mapRow(src, dst, bytes, base);
        },
        host_texture: this.textures.upload.bind(this.textures),
        host_copy: (src: number, dst: number, length: number) => {
          if (dst >= 0x06800000) this.textures.clear(dst, length);
          this.origins.copy(src, dst, length);
        },
        host_module_loaded: (overlay: number) => this.#fixPointers(`ov${String(overlay).padStart(3, "0")}`),
        host_sound: (id: number, values: number) => {
          if (id >= 0) this.sound.command(id, new Int32Array(this.memory.buffer, values, 8));
          return this.sound.playing;
        },
        host_halt: (reason: number) => {
          throw new Halted(reason);
        },
      },
    });
    this.game = instance.exports as Exports;
    this.memory = new Uint8Array(this.game.memory.buffer);
    const start = this.game.DisplayPages();
    this.video = {
      repainted: this.origins.repainted,
      pages: this.memory.subarray(start, start + (this.memory.length >>> 16)),
    };
    this.view = new DataView(this.game.memory.buffer);
    this.view.setBigUint64(this.game.gInput.value, BigInt(options.bootTime), true);
    this.view.setUint32(this.game.gInput.value + 28, options.language ?? 1, true);
    this.save.set(options.save ?? new Uint8Array(SAVE_SIZE).fill(0xff));
    for (const name of ["main", "itcm", "dtcm"]) {
      const module = program.modules.find((m) => m.name === name);
      if (!module) throw new Error(`the ROM has no ${name} module`);
      this.memory.set(module.bytes, module.base);
      this.#fixPointers(name);
      if (name === "main")
        for (const { offset, size } of LOADED_PALETTES)
          this.origins.read(module.base + offset, size, offset, PALETTE_ORIGIN);
    }
    this.#next = { slot: this.#slotOf(MAIN_CONTEXT), isNew: true };
  }

  get saveWrites() {
    return this.view.getUint32(this.game.gHost.value + 796, true);
  }

  /** The save chip's memory. */
  get save(): Uint8Array {
    const at = this.game.gSaveMemory.value;
    return this.memory.subarray(at, at + SAVE_SIZE);
  }

  /**
   * All of the game between two frames, to carry on from later with `restore`:
   * in this process or another, but only with the same build of the game.
   */
  state(): Uint8Array {
    const pieces = this.#pieces();
    const metadata = new TextEncoder().encode(
      JSON.stringify({
        answer: this.answer,
        fieldMenu: this.fieldMenu,
        fieldHistory: this.fieldHistory,
        sound: this.sound.state,
        movieClock: this.movieClock,
        origins: this.origins.ranges,
        modelSources: [...this.models.sources],
        textures: this.textures.physical,
        guests: this.guests.map((guest) => ({ ...guest, drawing: [...guest.drawing] })),
      }),
    );
    const metadataAt = STATE_HEADER + pieces.length * (4 + PIECE);
    const out = new Uint8Array(metadataAt + metadata.length);
    const view = new DataView(out.buffer);
    out.set(Buffer.from(this.#program.checkpointVersion, "hex"), 16);
    view.setUint32(4, this.#slot, true);
    view.setUint32(8, pieces.length, true);
    view.setUint32(12, metadata.length, true);
    out.set(metadata, metadataAt);
    for (const [i, at] of pieces.entries()) {
      const to = STATE_HEADER + i * (4 + PIECE);
      view.setUint32(to, at, true);
      out.set(this.memory.subarray(at, at + PIECE), to + 4);
    }
    return out;
  }

  restore(state: Uint8Array) {
    forgetBattle(this);
    const view = new DataView(state.buffer, state.byteOffset, state.byteLength);
    if (Buffer.from(state.subarray(16, 48)).toString("hex") !== this.#program.checkpointVersion)
      throw new Error("a state of another build of the game");
    delete this.video.reader;
    for (const at of this.#pieces()) this.memory.fill(0, at, at + PIECE);
    const count = view.getUint32(8, true);
    const metadataAt = STATE_HEADER + count * (4 + PIECE);
    const { sound, movieClock, origins, modelSources, guests, textures, answer, fieldMenu, fieldHistory } =
      JSON.parse(new TextDecoder().decode(state.subarray(metadataAt, metadataAt + view.getUint32(12, true))));
    this.answer = answer;
    this.fieldMenu = fieldMenu;
    this.fieldHistory = fieldHistory;
    this.menuResult = undefined;
    this.sound.state = sound;
    this.movieClock = movieClock;
    this.origins.ranges = origins;
    this.textures.restore(textures);
    this.models.margin.clear();
    this.models.sources = new Map(modelSources);
    this.guests = guests.map((guest: Ghost) => ({ ...guest, drawing: Uint32Array.from(guest.drawing) }));
    for (let i = 0; i < count; i++) {
      const from = STATE_HEADER + i * (4 + PIECE);
      this.memory.set(state.subarray(from + 4, from + 4 + PIECE), view.getUint32(from, true));
    }
    this.#slot = view.getUint32(4, true);
    // A snapshot taken before the very first frame has no suspended call.
    this.#next = this.#slot ? "frame" : { slot: this.#slotOf(MAIN_CONTEXT), isNew: true };
  }

  /** Where the pieces of memory are that aren't all zeros. */
  #pieces(): number[] {
    const pieces: number[] = [];
    for (const [from, to] of USED)
      for (let at = from; at < to; at += PIECE) {
        if (Buffer.compare(this.memory.subarray(at, at + PIECE), EMPTY_PIECE)) pieces.push(at);
      }
    return pieces;
  }

  copy() {
    const copy = new Console(this.#program, { bootTime: 0 });
    copy.restore(this.state());
    return copy;
  }

  // Synchronous helpers use the game's heap and clock on a fresh stack.
  // Never run the scheduler or render a frame on this partial copy.
  #scratch() {
    const copy = new Console(this.#program, { bootTime: 0 });
    copy.memory.set(this.memory.subarray(...GAME_RAM), GAME_RAM[0]);
    return copy;
  }

  get guestbook() {
    return this.receiveParty ? 0 : this.game.inn_book();
  }

  get playerId() {
    const id = 0x020f33d8 + 0x74fe;
    return this.memory.subarray(id, id + 6);
  }

  get greeting() {
    const start = 0x020f33d8 + 0x569c + 8;
    let text = "";
    for (const id of this.memory.subarray(start, start + 57)) {
      if (!id) break;
      text += id === 255 ? " " : (this.#program.letters[id] ?? " ");
    }
    return text;
  }

  /** Prepare a card on the server. Never automatically evict a guest. */
  canvass({ player: other, greeting }: Guest) {
    const book = this.guestbook;
    if (!book || !other.guestbook || this.view.getUint32(book + 0x1b38, true) >= 30) return false;
    if (this.view.getUint16(book - 0x840, true) !== other.view.getUint16(book - 0x840, true)) return false;
    const sender = other.playerId;
    if (!Buffer.compare(sender, this.playerId) || !sender.some(Boolean)) return false;

    // Preparing the summary updates play time. Isolate that write and
    // finish insertion on a copy before touching the live book.
    let copy: Console;
    try {
      const source = other.#scratch();
      const card = source.game.inn_card(1);
      // Validate the live list with the Registry rules before sharing
      // anything from an imported save. Skip malformed or unnamed maps.
      const list = 0x020f33d8 + 0x64f4;
      const count = Math.min(99, source.view.getUint8(list));
      for (let i = 0; i < count; i++) {
        const at = list + 2 + i * 28;
        const bytes = source.memory.subarray(at, at + 28);
        const map = readMap(bytes);
        if (map?.state !== "cleared" || !map.discoveredBy || !map.clearedBy) continue;
        source.memory[card + 13] = 1;
        source.memory.set(bytes, card + 0xc4);
        break;
      }
      if (!greeting) source.memory.fill(0, card + 0x1c, card + 0x90);
      copy = this.#scratch();
      copy.memory.set(source.memory.subarray(card, card + 224), copy.game.inn_card(0));
      if (!copy.game.inn_receive()) return false;
    } catch {
      console.warn("Could not prepare an inn guest. Keeping the current book.");
      return false;
    }
    this.memory.set(copy.memory.subarray(book, book + 30 * 232), book);
    // Lifetime guests and current occupancy. The next lobby entry
    // evaluates expansion normally. Keep the active room untouched.
    this.memory.set(copy.memory.subarray(book + 0x1b34, book + 0x1b3c), book + 0x1b34);
    this.game.inn_credit();
    return true;
  }

  /** Make a Quick Save without changing the running Hero or its save chip.
   * The writer runs synchronously on a fresh stack. It needs the game heap
   * and globals, but no suspended threads, graphics or sound. */
  portable(latest: Uint8Array | null) {
    const overlay = this.memory[0x01ffd364];
    if (this.receiveParty || (overlay !== 0 && overlay !== 3)) return;
    const vitals = readVitals(this);
    if (!vitals || vitals.battle || !this.game.party_ready(0)) return;

    // A solo-only map hides companions from the field order and the
    // save writer. The party still knows everyone who should be present.
    const party = 0x020f33d8 + 0x2a04;
    const active = this.view.getUint8(party + 0xf7c);
    const standby = this.view.getUint8(party + 0x2c8c);
    if (active !== vitals.members.length || active + standby > 13) return;
    // Slot 1 may be the only readable mirror of a damaged church log.
    if (latest && resumeSlot(latest) === SLOT && !hasQuickSave(latest)) return;

    const save = this.#program.writeQuickSave(this.memory);
    if (!save || !hasQuickSave(save) || !storable(save, latest)) return;
    if (!keepsRoster(save, active, standby)) return;
    if (summarize(save)?.map !== this.view.getUint16(0x020fb3f0, true)) return;
    if (latest && Buffer.compare(save.subarray(0, SLOT), latest.subarray(0, SLOT))) return;
    return save;
  }

  // A generated grotto floor has 16x16 cells. Each names a 2x2 group of
  // local map tiles. A screen block can clip either end of a cell's row.
  #grottoRow(src: number, dst: number, bytes: number, base: number) {
    if (!src || dst < 0x021065d8 || dst + bytes > 0x021075d8) return false;
    const zone = this.view.getUint16(0x020fb3f0, true);
    if (zone < 40001 || zone > 40096) return false;
    const display = this.view.getUint32(0x020fdc5c, true);
    if (!display || base !== this.view.getUint32(display + 0x70, true)) return false;
    const floor = this.view.getUint32(display + 0x6c, true);
    if (!floor || src < floor || src + bytes > floor + 0x800) return false;
    // In a 32-wide sheet, bits 0 and 5 select the column and row within a cell.
    const withinCell = 1 | 32;
    for (let i = 0; i < bytes / 2; ) {
      const tile = (src - floor) / 2 + i;
      const first = this.view.getUint16(floor + (tile & ~withinCell) * 2, true);
      if (first > 1023 || first & withinCell) return false;
      const count = Math.min(2 - (tile & 1), bytes / 2 - i);
      this.origins.tileRun(dst + i * 2, count, base + first + (tile & withinCell), true);
      i += count;
    }
    return true;
  }

  #smallGlyph(src: number) {
    const table = 0x01ff9740;
    const index = (src - this.view.getUint32(table + 12, true)) / 8;
    if (Number.isInteger(index) && index >= 0 && index <= 255 && index < this.view.getUint16(table + 6, true))
      return index;
  }

  #glyph(glyph: number, font: number) {
    if (!faces[font]) return;
    const table = this.view.getUint32(0x0210782c + font * 4, true);
    const index = (glyph - this.view.getUint32(table + 16, true)) / 8;
    if (Number.isInteger(index) && index >= 0 && index < this.view.getUint32(table + 4, true)) return index;
  }

  /** The initial world exchange includes the host’s shop, even before anyone has visited it. */
  stockVisit(day: number) {
    return !!this.#program.sales && stock(this.view, SHOP, this.#program.sales, day, this.playerId);
  }

  // Only one answer can be outstanding. The journal reproduces the receipt
  // on the tick the handler actually accepts it, including in a Visit.
  answer: MenuAnswer | undefined;
  get messagePage() {
    return this.view.getUint32(this.game.gInput.value + 36, true);
  }

  set messagePage(value: number) {
    this.view.setUint32(this.game.gInput.value + 36, value, true);
  }

  // Field simulation and publishing the resulting drawing alternate.
  fieldHistory: FieldHistory = { clocks: {} };
  fieldStep = false;

  /** Runs the game until it waits for the next frame. */
  frame(input: Input, advanceDialogue = false) {
    const drawing = this.view.getUint32(this.game.gDrawnCount.value, true);
    const at = this.game.gInput.value;
    this.#day = input.day;
    this.menuResult = undefined;
    this.menuResults.length = 0;
    if (this.fieldMenu || input.menu) input = { buttons: advanceMenu(this, input.menu, input.menuId) };
    this.view.setUint32(at + 8, input.buttons, true);
    this.view.setUint32(at + 56, input.angle === undefined ? 0 : stickYaw(input.angle) + 1, true);
    this.view.setUint32(at + 12, input.touch ? 1 : 0, true);
    this.view.setUint32(at + 16, input.touch?.x ?? 0, true);
    this.view.setUint32(at + 20, input.touch?.y ?? 0, true);
    this.view.setUint32(at + 32, input.dialogue?.command ?? Number(advanceDialogue), true);
    this.view.setUint32(at + 40, input.dialogue?.page ?? 0, true);
    const list = this.game.gList.value;
    this.view.setUint32(list + 32, input.pick?.revision ?? 0, true);
    this.view.setInt32(list + 36, input.pick?.index ?? 0, true);
    this.sound.frame();
    this.view.setUint32(at + 24, this.sound.playing, true);
    if (
      input.battleMenu &&
      !this.game.battle_open(input.battleMenu.generation, input.battleMenu.page === "misc" ? 1 : 2)
    )
      throw Error("Stale battle window");
    if (input.turn) {
      const { generation, flee, picks, joint } = input.turn;
      if (!this.game.battle_submit(generation, Number(flee), ...picks, joint))
        throw Error("Stale battle input");
    }
    let isNew = false;
    do {
      if (typeof this.#next === "object") {
        this.#slot = this.#next.slot;
        isNew = this.#next.isNew;
      }
      this.#next = undefined;
      this.#enter(isNew);
      isNew = false;
    } while (this.#next !== "frame");
    if (input.pick && !this.view.getUint32(list + 32, true)) this.answer = input.pick.action;
    if (input.dialogue && !this.view.getUint32(at + 32, true)) this.answer = input.dialogue.action;
    this.fieldStep = drawing === this.view.getUint32(this.game.gDrawnCount.value, true);
    this.models.prune();
    observeField(this);
  }

  /** Starts or carries on the current slot's context, until it stops again. */
  #enter(isNew: boolean) {
    const slot = this.#slot;
    const calls = slot + SLOT_CALLS;
    this.game.__stack_pointer.value = isNew ? slot + SLOT_SIZE : this.view.getUint32(slot + 4, true);
    if (!isNew) {
      this.#isRewinding = true;
      this.game.asyncify_start_rewind(calls);
    }
    this.game.run_context(this.view.getUint32(slot, true));
    this.game.asyncify_stop_unwind();
  }

  /** Called from inside the game: writes the running calls down and returns out of them all. */
  #leave(next: Next, from?: number) {
    if (this.#isRewinding) {
      this.game.asyncify_stop_rewind();
      this.#isRewinding = false;
      return;
    }
    const slot = this.#slot;
    if (from !== undefined && from !== this.view.getUint32(slot, true))
      throw new Error("a context left that wasn't running");
    this.#next = next;
    this.view.setUint32(slot + 4, this.game.__stack_pointer.value, true);
    const calls = slot + SLOT_CALLS;
    this.view.setUint32(calls, calls + 8, true);
    this.view.setUint32(calls + 4, slot + SLOT_STACK, true);
    this.game.asyncify_start_unwind(calls);
  }

  /** The slot of a context, or a free one. */
  #slotOf(context: number): number {
    let free = 0;
    for (let i = 0; i < SLOT_COUNT; i++) {
      const slot = SLOTS + i * SLOT_SIZE;
      const owner = this.view.getUint32(slot, true);
      if (owner === context) return slot;
      if (owner === 0 && !free) free = slot;
    }
    if (!free) throw new Error("too many contexts");
    this.view.setUint32(free, context, true);
    return free;
  }

  /** Function pointers in a module's data become table indexes. */
  #fixPointers(module: string) {
    const functions = this.game.ds_functions.value;
    for (const [at, index] of this.#program.build.fixups[module] ?? [])
      this.view.setUint32(at, index < 0 ? 0 : this.view.getUint32(functions + 4 * index, true), true);
  }
}
