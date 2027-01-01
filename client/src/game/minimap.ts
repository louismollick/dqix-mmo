import { mul, type Point, Q } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import { namedArchive } from "@dqix/rom/unfold";
import type { Field, FieldActor } from "@dqix/wire/facts";
import type { PartyVitals } from "@dqix/wire/vitals";
import type { GameFont } from "../render/fonts.ts";
import { Fonts } from "../render/letters.ts";
import { DIAMETER, type MapImage, terrainColour } from "../render/map-image.ts";
import { Panel, tint } from "../render/panel.ts";
import { commands } from "./bcfg.ts";
import { mapLabel } from "./map-label.ts";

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
  mode?: number;
  pin?: Point;
  paper?: string;
};

function marker(surface: Surface, actor: FieldActor, place: Field["place"]) {
  const { pin, left, top, scale, mode } = surface;
  if (place.id === 10000 || place.id === 10100)
    return {
      x: Math.max(5, Math.min(251, 128 + Math.round(actor.x / Q))),
      y: Math.max(5, Math.min(187, 96 + Math.round(actor.z / Q))),
    };
  const at = pin ?? actor;
  const pixels = (v: number) => Math.trunc(mul(v, scale) / Q);
  let x = pixels(at.x) - left;
  let y = (mode === 4 ? -pixels(at.y) : pixels(at.z)) - top;
  if (pin && place.atDoor) {
    const n = place.atDoor.length;
    const i = place.atDoor.findIndex((slot) => actor.id === `party/${slot}`);
    if (i >= 0 && n === 3) {
      x += i === 0 ? 0 : i === 1 ? -4 : 4;
      y += i === 0 ? -4 : 4;
    } else if (i >= 0 && n > 1) {
      x += i & 1 ? 4 : -4;
      if (n === 4) y += i < 2 ? -4 : 4;
    }
  }
  return { x, y };
}

function terrain(surface: Surface, col: number, row: number) {
  const { pixels, width, height, mode } = surface;
  if (col < 0 || col >= width) return 0;
  // The vertically scrolling background fills uncovered rows with tile zero.
  if (row < 0 || row >= height) return mode === 3 ? (pixels[(row & 7) * width + (col & 7)] ?? 0) : 0;
  return pixels[row * width + col] ?? 0;
}

function disc(surface: Surface, at: { x: number; y: number }) {
  const pixels = new Uint32Array(DIAMETER * DIAMETER);
  for (let y = 0, i = 0; y < DIAMETER; y++) {
    for (let x = 0; x < DIAMETER; x++) {
      pixels[i++] = terrainColour(terrain(surface, at.x + x - DIAMETER / 2, at.y + y - DIAMETER / 2));
    }
  }
  return pixels;
}

// The minimap is separate from the visible set of 3D terrain. Keep the
// bitmap while walking, and update the moving marker independently.
export class Minimap {
  readonly #open;
  #key = "";
  #surface: Surface | undefined;
  #label?: ReturnType<typeof mapLabel>;
  #plate: MapImage["plate"] = null;
  #terrain: MapImage["terrain"] | undefined;
  #image?: MapImage;
  #x = 0;
  #y = 0;
  constructor(private rom: Rom) {
    this.#open = namedArchive(rom.file("data/pack_lv5/minimap.gp2"));
  }
  show({ place, actors }: Field, leader: FieldActor, name: string, cold = false) {
    const floor = place.floor;
    const key = [place.id, place.minimap, floor?.environment, JSON.stringify(floor?.revealed)].join("/");
    if (this.#key !== key) {
      this.#surface = floor ? this.floor(floor) : this.map(place);
      const labelled =
        name && !(place.id >= 40001 && place.id <= 41505) && place.id !== 10000 && place.id !== 10100;
      this.#plate = null;
      if (labelled) {
        this.#label ??= mapLabel(this.rom);
        this.#plate = this.#label(name);
      }
      this.#terrain = undefined;
      this.#key = key;
    }
    const surface = this.#surface;
    if (!surface) return;
    // A cold stream can begin mid-stride. Until the first pair of poses,
    // use the displayed dot relative to the scrolling chart's centre.
    const chart = place.chart;
    const at =
      cold && chart?.initial && surface.mode === 0 && !surface.pin
        ? {
            x: chart.x - surface.left - 128 + chart.initial.x,
            y: chart.y - surface.top - 96 + chart.initial.y,
          }
        : marker(surface, leader, place);
    const markers = actors.flatMap((actor) =>
      actor.body.kind === "guest" && actor.opacity !== 0 ? [marker(surface, actor, place)] : [],
    );
    const imageAt = (dx = 0, dy = 0): MapImage => {
      const x = at.x + dx,
        y = at.y + dy;
      if (!this.#terrain || x !== this.#x || y !== this.#y) {
        this.#terrain = disc(surface, { x, y });
        this.#x = x;
        this.#y = y;
      }
      const others = markers
        .map((m) => ({ x: m.x - x, y: m.y - y }))
        .filter((m) => Math.hypot(m.x, m.y) < DIAMETER / 2);
      if (
        this.#image?.terrain === this.#terrain &&
        this.#image.others.length === others.length &&
        this.#image.others.every((m, i) => m.x === others[i]?.x && m.y === others[i]?.y)
      )
        return this.#image;
      this.#image = { terrain: this.#terrain, plate: this.#plate, others };
      return this.#image;
    };
    // Y opens before the server has started the page transition. Only
    // compose the companion page when the player actually asks for it.
    const preview = (font: GameFont, party: PartyVitals) => {
      if (!chart) return;
      const panel = new Panel(this.rom, font);
      panel.clear(false);
      const { mode, scale, left, top } = surface;
      const x = mode === 4 ? -left - 128 : !mode ? chart.x - left - 128 : 0;
      const y = mode === 1 ? 0 : (mode === 4 ? -chart.y : chart.y) - top - 96;
      const paper = this.paper(surface.paper);
      for (let j = 0, i = 0; j < 192; j++)
        for (let u = 0; u < 256; u++, i++)
          panel.picture.front[i] = tint(terrain(surface, x + u, y + j) || paper?.[i] || 0);
      const sheet = "data/ani/obj_mm.pac";
      if (chart.dock) {
        const u = Math.trunc((chart.dock.x * scale) / Q) - left - x;
        const v = Math.trunc((chart.dock.z * scale) / Q) - top - y;
        panel.obj(sheet, 0, 391, 7, u - 4, v - 4, 8, 8);
      }
      for (const [i, member] of party.members.entries()) {
        const { id, name } = member;
        const colour = chart.colours[id];
        const slot = `party/${id}`;
        const actor = actors.find((a) => a.id === slot);
        if (actor || place.atDoor?.includes(id)) {
          const dot = slot === leader.id ? at : marker(surface, actor ?? { ...leader, id: slot }, place);
          panel.obj(sheet, 0, 320, 4 + id, dot.x - x - 4, dot.y - y - 4, 8, 8, colour, 3);
        }
        panel.obj(sheet, 0, 0, id, 64 * i, 176, 64, 16, colour, 2);
        panel.text(64 * i + 32 - (panel.width(name) >> 1), 179, name);
      }
      if (this.#plate) {
        const middle = this.#plate.length / 16 - 15;
        panel.obj(sheet, 0, 351, 8, 240 - middle, 0, 8, 16);
        for (let i = 0; i < middle; i += 8) panel.obj(sheet, 0, 353, 8, 248 - middle + i, 0, 8, 16);
        panel.obj(sheet, 0, 389, 8, 248, 0, 8, 16);
        panel.text(248 - middle + ((middle - panel.width(name) + 1) >> 1), 3, name);
      }
      // Match the flat renderer's background under sharp lettering. Every
      // stroke inherits the neighbouring ink to its left before scaling.
      const fonts = new Fonts([font]);
      panel.picture.letters.sort((a, b) => a.y - b.y || a.x - b.x);
      for (const letter of panel.picture.letters) {
        const { front } = panel.picture;
        fonts.eachDot(letter, 256, 192, (at) => {
          front[at] = front[at - 1] ?? 0;
        });
        letter.place = 0;
        letter.isSprite = true;
      }
      return panel.finish();
    };
    return { image: imageAt(), imageAt, marker: at, scale: surface.pin ? 0 : surface.scale, name, preview };
  }

  private paper(name?: string) {
    const file = name && this.#open(name);
    if (!file) return;
    const sheet = background(file);
    if (!sheet.width || !sheet.height) return;
    const paper = new Uint16Array(256 * 192);
    for (let y = 0; y < 192; y += sheet.height * 8)
      for (let x = 0; x < 256; x += sheet.width * 8) paint(sheet, paper, 256, x, y);
    return paper;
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
    // A district key can inherit the map archive's casing instead of the minimap's.
    const file = this.#open(`${place.minimap}.bmmp`) ?? this.#open(`${place.minimap.toUpperCase()}.bmmp`);
    if (!file) return;
    let left = 0,
      top = 0,
      mode = 0,
      scale = Q;
    const images = new Map<number, Image>();
    const layers: { image: Image; x: number; y: number }[] = [];
    let pin: Point | undefined;
    let paper: string | undefined;
    commands(file, (op, arg, text, n) => {
      if (op === 109) mode = arg(0);
      if (op === 106) paper = `${text(0)}.obg`;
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
    return { pixels, width, height, scale, left, top, mode, ...(paper && { paper }), ...(pin && { pin }) };
  }
}
