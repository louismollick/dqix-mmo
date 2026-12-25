import { REGIONS } from "@dqix/wire/picture";

/** Memory is watched for changes in pieces of 1 KB. */
const PIECE = 10;

/** One stretch of the DS's memory, with when each piece of it last changed. */
export class Region {
  readonly bytes: Uint8Array;
  readonly halves: Uint16Array;
  readonly words: Uint32Array;
  private readonly changed: Uint32Array;

  constructor(readonly size: number) {
    const buffer = new ArrayBuffer((size + 7) & ~7);
    this.bytes = new Uint8Array(buffer, 0, size);
    this.halves = new Uint16Array(buffer);
    this.words = new Uint32Array(buffer);
    this.changed = new Uint32Array((size >> PIECE) + 1);
  }

  /** Puts bytes at an offset and marks them as changed at `now`. */
  write(offset: number, data: Uint8Array, now: number) {
    this.bytes.set(data, offset);
    this.changed.fill(now, offset >> PIECE, ((offset + data.length - 1) >> PIECE) + 1);
  }

  /** When something in these bytes last changed (see Memory.now). */
  changedAt(offset: number, length: number): number {
    let last = 0;
    const end = Math.min(this.size, offset + length);
    for (let i = offset >> PIECE; i << PIECE < end; i++) last = Math.max(last, this.changed[i] ?? 0);
    return last;
  }
}

/** Where each video memory bank (A to I) starts in `Memory.banks`. */
export const BANK_START = [
  0, 0x20000, 0x40000, 0x60000, 0x80000, 0x90000, 0x94000, 0x98000, 0xa0000,
] as const;

/** What one of the two 2D chips reads. */
export type Chip = {
  registers: Region;
  backgrounds: Region;
  sprites: Region;
  /** Where its half starts in the palettes and in the sprite lists. */
  half: number;
};

/**
 * The memory a picture is drawn from: kept from frame to frame, and told what changed. Everything drawn from
 * it (layers, textures) is kept until a piece it was drawn from changes.
 *
 * Give it changes with `write`, or a whole new picture's memory with `load`.
 */
export class Memory {
  /** Counts the updates; pieces remember the one that last changed them. */
  now = 1;
  private readonly regions = REGIONS.map(([address, size]) => ({ address, region: new Region(size) }));
  private readonly at = (address: number) => {
    const found = this.regions.find((r) => r.address === address);
    if (!found) throw new Error(`no memory at ${address.toString(16)}`);
    return found.region;
  };
  private readonly bankUse = this.at(0x04000240);
  private readonly power = this.at(0x04000304);
  /** The 3D chip's colours and tables, from address 0x04000330. */
  readonly tables = this.at(0x04000330);
  readonly palettes = this.at(0x05000000);
  readonly banks = this.at(0x06800000);
  readonly spriteLists = this.at(0x07000000);
  readonly main: Chip = {
    registers: this.at(0x04000000),
    backgrounds: this.at(0x06000000),
    sprites: this.at(0x06400000),
    half: 0,
  };
  readonly second: Chip = {
    registers: this.at(0x04001000),
    backgrounds: this.at(0x06200000),
    sprites: this.at(0x06600000),
    half: 0x400,
  };

  /** Bytes the game wrote at an address since the last picture. */
  write(address: number, data: Uint8Array) {
    const found = this.regions.find((r) => address >= r.address && address < r.address + r.region.size);
    found?.region.write(address - found.address, data, this.now);
  }

  /** Takes over a whole picture's memory (in REGIONS' order), noticing by itself what is different. */
  load(memory: readonly Uint8Array[]) {
    this.now++;
    this.regions.forEach(({ region }, i) => {
      const data = memory[i];
      if (!data) return;
      const words =
        data.byteOffset % 4 ? undefined : new Uint32Array(data.buffer, data.byteOffset, data.length >> 2);
      for (let from = 0; from < region.size; from += 1 << PIECE) {
        const end = Math.min(from + (1 << PIECE), region.size);
        let same = words !== undefined;
        for (let w = from >> 2; same && w < end >> 2; w++) same = words?.[w] === region.words[w];
        if (!same) region.write(from, data.subarray(from, end), this.now);
      }
    });
  }

  /** Whether the main chip has the top screen. */
  get mainOnTop(): boolean {
    return ((this.power.halves[0] ?? 0) & 0x8000) !== 0;
  }

  /** Whether a 2D chip is switched on. */
  isOn(chip: Chip): boolean {
    return ((this.power.halves[0] ?? 0) & (chip === this.main ? 2 : 0x200)) !== 0;
  }

  /** How a bank (0 to 8) is used: its purpose and place, or -1 when it is off. */
  private use(bank: number): { purpose: number; place: number } | undefined {
    const control = this.bankUse.bytes[bank < 7 ? bank : bank + 1] ?? 0;
    return control & 0x80 ? { purpose: control & 7, place: (control >> 3) & 3 } : undefined;
  }

  /** Where in `banks` each 128 KB of the texture memory is, or -1. */
  textureSlots(): number[] {
    const slots = [-1, -1, -1, -1];
    for (let bank = 0; bank < 4; bank++) {
      const use = this.use(bank);
      if (use?.purpose === 3) slots[use.place] = BANK_START[bank] ?? -1;
    }
    return slots;
  }

  /** Where in `banks` each 16 KB of the textures' palettes is, or -1. */
  texturePaletteSlots(): number[] {
    const slots = [-1, -1, -1, -1, -1, -1];
    if (this.use(4)?.purpose === 3) for (let i = 0; i < 4; i++) slots[i] = BANK_START[4] + i * 0x4000;
    for (const bank of [5, 6] as const) {
      const use = this.use(bank);
      if (use?.purpose === 3) slots[(use.place & 1) + (use.place >> 1) * 4] = BANK_START[bank];
    }
    return slots;
  }

  /** Where in `banks` a background's extended palettes are (slot 0 to 3), or -1. */
  extendedBackgroundPalette(chip: Chip, slot: number): number {
    if (chip === this.second) return this.use(7)?.purpose === 2 ? BANK_START[7] + slot * 0x2000 : -1;
    if (this.use(4)?.purpose === 4) return BANK_START[4] + slot * 0x2000;
    for (const bank of [5, 6] as const) {
      const use = this.use(bank);
      if (use?.purpose === 4 && slot >> 1 === (use.place & 1)) return BANK_START[bank] + (slot & 1) * 0x2000;
    }
    return -1;
  }

  /** Where in `banks` the sprites' extended palettes are, or -1. */
  extendedSpritePalette(chip: Chip): number {
    if (chip === this.second) return this.use(8)?.purpose === 3 ? BANK_START[8] : -1;
    for (const bank of [5, 6] as const) if (this.use(bank)?.purpose === 5) return BANK_START[bank];
    return -1;
  }
}
