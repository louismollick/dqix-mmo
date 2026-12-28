import { mul, type Point, Q } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import { namedArchive } from "@dqix/rom/unfold";
import type { Field } from "@dqix/wire/field";
import { commands } from "./field-map.ts";

type Image = {
  width: number;
  height: number;
  colours: DataView;
  tiles: Uint8Array;
  screen: Uint16Array;
  bits: number;
};

function background(bytes: Uint8Array): Image {
  const d = view(bytes);
  const width = d.getUint8(0),
    height = d.getUint8(1);
  const bits = d.getUint8(2) === 0 ? 4 : 8;
  const start = 8 + 2 * (1 << bits);
  const end = start + d.getUint16(4, true) * 8 * bits;
  return {
    width,
    height,
    bits,
    colours: view(bytes.subarray(8, start)),
    tiles: bytes.subarray(start, end),
    screen: Uint16Array.from({ length: width * height }, (_, i) => d.getUint16(end + 2 * i, true)),
  };
}

function paint(image: Image, pixels: Uint16Array, width: number, x: number, y: number) {
  const { bits, tiles, screen, colours } = image;
  for (let i = 0; i < screen.length; i++) {
    const tile = screen[i] ?? 0;
    const left = x + 8 * (i % image.width),
      top = y + 8 * Math.floor(i / image.width);
    for (let n = 0; n < 64; n++) {
      const index = (tile & 1023) * 64 + n;
      const colour = bits === 4 ? ((tiles[index >> 1] ?? 0) >> ((n & 1) * 4)) & 15 : (tiles[index] ?? 0);
      if (!colour) continue;
      const u = left + (tile & 1024 ? 7 - (n & 7) : n & 7),
        v = top + (tile & 2048 ? 7 - (n >> 3) : n >> 3);
      if (u >= 0 && u < width && v >= 0 && v * width < pixels.length)
        pixels[v * width + u] = 0x8000 | colours.getUint16(2 * colour, true);
    }
  }
}

type Surface = {
  pixels: Uint16Array;
  width: number;
  height: number;
  scale: number;
  left: number;
  top: number;
  pin?: Point;
};

// The minimap is separate from the visible set of 3D terrain. Keep the
// bitmap while walking, and update the moving marker independently.
export class Minimap {
  readonly #open;
  #key = "";
  #surface: Surface | undefined;
  constructor(rom: Rom) {
    this.#open = namedArchive(rom.file("data/pack_lv5/minimap.gp2"));
  }
  show(place: Field["place"], leader: Point) {
    const floor = place.floor;
    const key = [place.id, place.minimap, floor?.environment, JSON.stringify(floor?.revealed)].join("/");
    if (this.#key !== key) {
      this.#surface = floor ? this.floor(floor) : this.map(place);
      this.#key = key;
    }
    const surface = this.#surface;
    if (!surface) return;
    const { pin, scale, left, top } = surface;
    const at = pin ?? leader;
    return {
      ...surface,
      marker: { x: Math.trunc(mul(at.x, scale) / Q) - left, y: Math.trunc(mul(at.z, scale) / Q) - top },
    };
  }
  private floor(floor: NonNullable<Field["place"]["floor"]>): Surface | undefined {
    const stem = `z0${floor.environment}`;
    const graphic = this.#open(`${stem}.bncg`),
      inks = this.#open(`${stem}.bncl`);
    if (!graphic || !inks) return;
    const screen = new Uint16Array(1024);
    for (const { index, variant } of floor.revealed) {
      const offset = (index >> 4) * 64 + 2 * (index & 15);
      const base = (variant >> 4) * 64 + 2 * (variant & 15);
      screen.set([base, base + 1], offset);
      screen.set([base + 32, base + 33], offset + 32);
    }
    const pixels = new Uint16Array(256 * 256);
    paint(
      {
        width: 32,
        height: 32,
        bits: 4,
        screen,
        tiles: graphic.subarray(16),
        colours: view(inks.subarray(12)),
      },
      pixels,
      256,
      0,
      0,
    );
    return { pixels, width: 256, height: 256, scale: 2 * Q, left: -8, top: -8 };
  }
  private map(place: Field["place"]): Surface | undefined {
    const file = this.#open(`${place.minimap}.bmmp`);
    if (!file) return;
    let left = 0,
      top = 0,
      scale = Q;
    const images = new Map<number, Image>();
    const layers: { image: Image; x: number; y: number }[] = [];
    let pin: Point | undefined;
    commands(file, (op, arg, text, n) => {
      if (op === 105) scale = Math.trunc(Q * arg(0));
      if (op === 100) {
        left = arg(0) * 8;
        top = arg(1) * 8;
      }
      if (op === 102) {
        const bytes = this.#open(`${text(1)}.obg`);
        if (bytes) images.set(arg(0), background(bytes));
      }
      if (op === 104) {
        const image = images.get(arg(1));
        if (image) layers.push({ image, x: arg(2) * 8, y: arg(3) * 8 });
      }
      // An interior can share a town map. Its marker is at the door.
      if (op === 108)
        for (let i = 2; i < n; i++)
          if (arg(i) === place.id) pin = { x: Math.trunc(arg(0) * Q), y: 0, z: Math.trunc(arg(1) * Q) };
    });
    if (!layers.length) return;
    const width = Math.max(...layers.map((l) => l.x + l.image.width * 8));
    const height = Math.max(...layers.map((l) => l.y + l.image.height * 8));
    const pixels = new Uint16Array(width * height);
    for (const { image, x, y } of layers) paint(image, pixels, width, x, y);
    return { pixels, width, height, scale, left, top, ...(pin && { pin }) };
  }
}
