import type { Paint } from "@dqix/wire/art";
import { REGIONS } from "@dqix/wire/picture";
import type { Textures } from "@dqix/wire/textures";

/** Memory is watched for changes in pieces of 1 KB. */
const PIECE = 10;

/** One stretch of the DS's memory, with when each piece of it last changed. */
export class Region {
  readonly art = new Map<number, { sheet: string; offset: number; base?: Uint32Array }>();
  readonly tiles = new Map<number, Uint32Array>();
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
    const end = offset + data.length;
    if (this.art.size) for (let i = offset & ~31; i < end; i += 32) this.art.delete(i);
    if (this.tiles.size) for (let i = offset & ~31; i < end; i += 32) this.tiles.delete(i);
    this.changed.fill(now, offset >> PIECE, ((offset + data.length - 1) >> PIECE) + 1);
  }

  /** When something in these bytes last changed (see Memory.now). */
  changedAt(offset: number, length: number): number {
    let last = 0;
    const end = Math.min(this.size, offset + length);
    for (let i = offset >> PIECE; i << PIECE < end; i++) last = Math.max(last, this.changed[i] ?? 0);
    return last;
  }

  // Empty tiles carry no visible ink. They may ride in a merged transfer
  // between two changed tiles, or be absent altogether on a fresh connection.
  emptyTile(at: number) {
    const first = (at & ~31) >> 2;
    for (let i = first; i < first + 8; i++) if (this.words[i]) return false;
    return true;
  }
}

/** Where each extended palette bank (E to I) starts in `Memory.banks`. */
const BANK_START = { 4: 0, 5: 0x10000, 6: 0x14000, 7: 0x18000, 8: 0x20000 } as const;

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
  readonly banks = this.at(0x06880000);
  textures: Textures = [];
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

  /** A local menu page, like the first server picture, starts on blank chips. */
  clear() {
    this.now++;
    for (const { region } of this.regions) {
      region.art.clear();
      region.tiles.clear();
      region.bytes.fill(0);
      region.write(0, region.bytes, this.now);
    }
  }

  /** Bytes the game wrote at an address since the last picture. */
  write(address: number, data: Uint8Array, paint?: readonly Paint[]) {
    const found = this.regions.find((r) => address >= r.address && address < r.address + r.region.size);
    if (!found) return;
    found.region.write(address - found.address, data, this.now);
    if (paint) for (const piece of paint) this.paint(found.region, piece, piece.address - found.address);
  }

  private paint(region: Region, piece: Paint, offset: number) {
    if ("sheet" in piece) {
      for (let i = -offset & 31; i + 32 <= piece.length; i += 32) {
        if (region.emptyTile(offset + i)) continue;
        region.art.set(offset + i, {
          sheet: piece.sheet,
          offset: piece.offset + i,
          ...(piece.base && { base: piece.base }),
        });
      }
      return;
    }
    const { writers } = piece;
    if (writers.length === 64 && !(offset & 31)) {
      if (!region.emptyTile(offset)) region.tiles.set(offset, writers);
      return;
    }
    // Clipped uploads can split one tile into several ordered pieces.
    for (let i = 0; i < writers.length; i++) {
      const dot = offset * 2 + i;
      const at = (dot >> 6) * 32;
      let tile = region.tiles.get(at);
      if (!tile) {
        if (region.emptyTile(at)) continue;
        tile = new Uint32Array(64);
        region.tiles.set(at, tile);
      }
      tile[dot & 63] = writers[i] ?? 0;
    }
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
