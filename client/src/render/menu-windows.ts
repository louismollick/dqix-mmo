import { type Rom, view } from "@dqix/rom/rom";
import { member } from "@dqix/rom/strings";
import { indexedArchive } from "@dqix/rom/unfold";
import type { FieldWindow, MapDetail, MapList, RecordStats, RecordsMenu, SkillPanel } from "@dqix/wire/facts";
import { WINDOW_TILES } from "@dqix/wire/tiles";
import { cellParts, FieldWindowArt } from "./field-window.ts";
import { FlatChip, ON_TOP } from "./flat.ts";
import type { GameFont } from "./fonts.ts";
import { Fonts } from "./letters.ts";
import { Memory } from "./memory.ts";
import { type Panel, pac } from "./panel.ts";

// The same tiles and cursor sprites as the field overlay. On a room
// connection there is no underlying console, so load the two sheets here.
export class MenuWindows {
  readonly art;
  #memory = new Memory();
  #lower;
  #upper;
  #colours;
  #jobs;
  #maps?: ReturnType<typeof mapScreen>;
  #records?: ReturnType<typeof recordScreen>;
  constructor(
    readonly rom: Rom,
    private font: GameFont,
    language: number,
  ) {
    this.art = new FieldWindowArt(rom, font);
    const memory = this.#memory;
    const fonts = new Fonts([font]);
    this.#lower = new FlatChip(memory, memory.main, fonts);
    this.#upper = new FlatChip(memory, memory.second, fonts);
    const { main, second, palettes } = memory;
    const [masks, palette] = pac(rom.file("data/ani/bg_tm.pac"));
    const [, paper] = pac(rom.file("data/ani/bg_skn.pac"));
    const [icons, iconInk] = pac(rom.file("data/ani/obj_sklup_i.pac"));
    if (!masks || !palette || !paper || !icons || !iconInk) throw Error("Missing field menu art");
    this.#jobs = rom.file(WINDOW_TILES);
    this.#colours = rom.file("data/bin/percol.bin");
    const parts = pac(member(rom, "data/ani/obj_tm.gp2", [4, 3, 0, 2, 1], language));
    const sprites = parts.find((b) => b[0] === 82 && b[1] === 71);
    const colours = parts.find((b) => b[0] === 82 && b[1] === 76);
    if (!sprites || !colours) throw Error("Missing field menu sprites");
    memory.write(0x04000304, Uint8Array.of(2, 2));
    memory.spriteLists.halves.fill(512);
    main.registers.words[0] = 0x11f18;
    main.registers.words[2] = 0x1d020003;
    main.registers.words[3] = 0x1f081e01;
    main.registers.words[20] = 0x060a0142;
    main.backgrounds.bytes.set(masks.subarray(16));
    main.sprites.bytes.set(sprites.subarray(48));
    palettes.bytes.set(palette.subarray(12));
    palettes.bytes.set(colours.subarray(40, 552), 512);
    second.registers.words[0] = 0x11110;
    second.registers.halves[4] = 0xf00;
    second.sprites.bytes.set(icons.subarray(48));
    palettes.bytes.set(iconInk.subarray(40), 1536);
    palettes.bytes.set(paper.subarray(12), 1024);
  }
  skill(panel: SkillPanel, colour: number) {
    const at = 36 + 76 * colour + 15 * 4;
    this.#memory.palettes.bytes.set(this.#colours.subarray(at, at + 2), 1024 + 32 * panel.member + 26);
    this.#upper.speech = this.art.skillPanel(panel);
    const picture = this.#upper.draw();
    this.#upper.prepareLetters();
    return picture;
  }
  recordStats(stats: RecordStats) {
    this.#records ??= recordScreen(this.rom, this.font, stats.language);
    return this.#records.upper(this.art, stats);
  }
  mapDetail(image: string, detail: MapDetail) {
    this.#maps ??= mapScreen(this.rom, this.font, detail.language);
    return this.#maps.upper(this.art, image, detail);
  }
  overlay(p: Panel, v: FieldWindow, vocation?: number, states: number[] = []) {
    if ("records" in v) {
      this.#records ??= recordScreen(this.rom, this.font, v.language);
      p.clear(false);
      this.#copy(p, this.#records.draw(this.art, v), true);
      return;
    }
    if ("maps" in v) {
      this.#maps ??= mapScreen(this.rom, this.font, v.language);
      p.clear(false);
      this.#copy(p, this.#maps.draw(this.art, v, states), true);
      return;
    }
    this.#memory.now++;
    const canvas = this.art.show(v);
    this.#memory.main.registers.words[3] = "skills" in v ? 0x1f081e00 : 0x1f081e01;
    // BG1 darkens the scene only under the two text planes. Rebuild the
    // rounded mask from their occupied tiles, keeping transparent corners.
    const split =
      "skills" in v ? 13 : "members" in v ? 10 + 2 * v.members.length + Number(v.members.length === 1) : -1;
    const filled = (i: number) => canvas.window?.halves[0x7800 + i] || canvas.popup?.halves[0x7c00 + i];
    const mask = new Uint16Array(32 * 24);
    for (let i = 0; i < mask.length; i++)
      if (filled(i)) {
        const left = i % 32 === 0 || !filled(i - 1),
          right = i % 32 === 31 || !filled(i + 1);
        const top = i < 32 || i >> 5 === split || !filled(i - 32),
          bottom = i >= 32 * 23 || (i >> 5) + 1 === split || !filled(i + 32);
        mask[i] = (left || right) && (top || bottom) ? 2 | (right ? 1024 : 0) | (bottom ? 2048 : 0) : 1;
      }
    this.#memory.write(0x0600e800, new Uint8Array(mask.buffer));
    if ("skills" in v && vocation && v.status) {
      const offset = 16 + 32 * (40 + 4 * vocation);
      this.#memory.main.sprites.bytes.set(this.#jobs.subarray(offset, offset + 128), 0x2400);
      this.#lower.speech = {
        ...canvas,
        sprites: [
          ...canvas.sprites,
          { list: Uint16Array.of(107, 0x4000 + this.art.vocationX, 0x7400 + 288) },
        ],
      };
    } else this.#lower.speech = canvas;
    const layer = this.#lower.draw();
    this.#lower.prepareLetters();
    this.#copy(p, layer);
  }
  #copy(p: Panel, layer: ReturnType<FlatChip["draw"]>, full = false) {
    const picture = p.picture;
    const covered = (i: number) => ((layer.layers[i] ?? 0) & 15) < ON_TOP.BACKDROP;
    picture.letters = picture.letters.filter((l) => !covered(l.y * 256 + l.x));
    picture.letters.push(...layer.letters);
    for (let i = 0; i < layer.layers.length; i++)
      if (full || covered(i)) {
        picture.front[i] = layer.bareFront[i] ?? 0;
        picture.back[i] = layer.bareBack[i] ?? 0;
        picture.order[i] = layer.order[i] ?? 0;
        picture.layers[i] = layer.layers[i] ?? 0;
        picture.brushes[i] = layer.brushes[i] ?? 0;
      }
  }
}

// This menu replaces both the field and the bag. The page labels and map
// names use BG1, with a rounded mask over the paper on BG2 and BG3.
function mapScreen(rom: Rom, font: GameFont, language: number) {
  const memory = new Memory();
  const { main, palettes } = memory;
  const lower = new FlatChip(memory, main, new Fonts([font]));
  const [paper, palette, map, ...localized] = pac(rom.file("data/menu/bg_tmap.pac"));
  const [masks] = pac(rom.file("data/ani/bg_tm.pac"));
  const buttons = member(rom, "data/menu/otm.gp2", [1, 0, 3, 2, 4], language);
  const cells = view(buttons);
  const [, , icons, ink] = pac(buttons);
  if (!paper || !palette || !map || !masks || !icons || !ink) throw Error("Missing map art");
  memory.write(0x04000304, Uint8Array.of(2, 2));
  memory.spriteLists.halves.fill(512);
  main.registers.words[0] = 0x11f18;
  main.registers.words[2] = 0x1d010000;
  main.registers.words[3] = 0x1f0b1e02;
  main.registers.words[20] = 0x060a0844;
  main.backgrounds.bytes.set(masks.subarray(16));
  main.backgrounds.bytes.set(paper.subarray(16), 0x8000);
  main.backgrounds.bytes.set(map.subarray(16), 0xf800);
  const hint = localized[[0, 2, 1, 3][language - 2] ?? -1];
  if (hint)
    for (let y = 0; y < 3; y++)
      main.backgrounds.bytes.set(hint.subarray(16 + 18 * y, 34 + 18 * y), 0xf800 + 64 * (2 + y) + 44);
  palettes.bytes.set(palette.subarray(12));
  palettes.bytes.set(ink.subarray(40), 512);
  main.sprites.bytes.set(icons.subarray(48));
  for (const [region, offset, size] of [
    [main.sprites, 0, icons.length - 48],
    [main.backgrounds, 0x8000, paper.length - 16],
  ] as const)
    for (let i = 0; i < size; i += 32)
      if (!region.emptyTile(offset + i))
        region.art.set(offset + i, { sheet: `maps-${language}-${offset}`, offset: i });
  for (let y = 5; y < 21; y++)
    for (let x = 1; x < 31; x++) {
      const corner = (x === 1 || x === 30) && (y === 5 || y === 20);
      main.backgrounds.halves[0x7800 + y * 32 + x] = corner
        ? 2 | (x === 30 ? 1024 : 0) | (y === 20 ? 2048 : 0)
        : 1;
    }
  function draw(art: FieldWindowArt, v: MapList, states: number[]) {
    memory.now++;
    const canvas = art.show(v);
    const sprites = [...canvas.sprites];
    function group(id: number, x: number, y: number) {
      for (const [a, b, c] of cellParts(cells, id))
        sprites.push({ list: Uint16Array.of(a + y, b + x, id >= 9 ? c | 1024 : c) });
    }
    group(7, 8, 171);
    group(8, 198, 171);
    for (const [i, s] of states.entries()) group(s === 1 ? 10 : s === 2 ? 9 : 11, 23, 46 + 13 * i);
    lower.speech = { ...canvas, sprites };
    const layer = lower.draw();
    lower.prepareLetters();
    return layer;
  }
  const { second } = memory;
  const top = new FlatChip(memory, second, new Fonts([font]));
  const archive = indexedArchive(rom.file("data/pack_lv5/minimapt.gp2"));
  const [base, baseInk, baseMap] = pac(rom.file("data/menu/tmap_base.pac"));
  const upperInk = pac(member(rom, "data/ani/tmuo.gp2", [3, 2, 0, 4, 1], language))[3];
  if (!base || !baseInk || !baseMap || !upperInk) throw Error("Missing treasure map background");
  second.registers.words[0] = 0x11310;
  second.registers.words[2] = 0xf030e02;
  second.backgrounds.bytes.set(base.subarray(16), 0x6000);
  const index = view(baseMap);
  for (let i = 0; i < 768; i++)
    second.backgrounds.halves[0x3c00 + i] = index.getUint16(16 + 2 * i, true) + 768;
  palettes.bytes.set(baseInk.subarray(12), 1024);
  for (const [i, bank] of [0, 2, 4, 5, 6, 7].entries())
    palettes.bytes.set(upperInk.subarray(40 + 32 * i, 72 + 32 * i), 1536 + 32 * bank);
  let current = "";
  function upper(art: FieldWindowArt, image: string, detail: MapDetail) {
    if (image !== current) {
      const file = archive.open(`${image}.pac`);
      if (!file) throw Error("Missing treasure map");
      const [ink, map, tiles] = pac(file);
      if (!ink || !map || !tiles) throw Error("Invalid treasure map");
      memory.now++;
      memory.write(0x06200000, tiles.subarray(16));
      memory.write(0x06207000, map.subarray(16));
      memory.write(0x05000400, ink.subarray(12, 44));
      current = image;
    }
    top.speech = art.mapDetail(detail);
    const picture = top.draw();
    top.prepareLetters();
    return picture;
  }
  return { draw, upper };
}

function recordScreen(rom: Rom, font: GameFont, language: number) {
  const memory = new Memory();
  const { main, second, palettes } = memory;
  const fonts = new Fonts([font]);
  const lower = new FlatChip(memory, main, fonts),
    top = new FlatChip(memory, second, fonts);
  const [paper, palette, map] = pac(rom.file("data/ani/bg_jr_ms.pac"));
  const [sprites, , ink] = pac(member(rom, "data/ani/cell_jrm.gp2", [2, 3, 1, 4, 0], language));
  const [, upperInk] = pac(member(rom, "data/ani/bg_jrs.gp2", [4, 3, 0, 2, 1], language));
  if (!paper || !palette || !map || !sprites || !ink || !upperInk) throw Error("Missing record art");
  memory.write(0x04000304, Uint8Array.of(2, 2));
  memory.spriteLists.halves.fill(512);
  main.registers.words[0] = 0x11318;
  main.registers.words[2] = 0x1e030001;
  main.registers.words[3] = 3;
  main.registers.words[20] = 0x1f0f0241;
  main.backgrounds.bytes.set(paper.subarray(16));
  main.backgrounds.bytes.set(map.subarray(16), 0xf000);
  main.sprites.bytes.set(sprites.subarray(48));
  for (let i = 0; i < sprites.length - 48; i += 32)
    if (!main.sprites.emptyTile(i))
      main.sprites.art.set(i, { sheet: `records-buttons-${language}`, offset: i });
  palettes.bytes.set(palette.subarray(12));
  palettes.bytes.set(ink.subarray(40), 512);
  palettes.bytes.set(upperInk.subarray(12), 1024);
  second.registers.words[0] = 0x11310;
  second.registers.words[2] = 0xf080e01;
  return {
    draw(art: FieldWindowArt, v: RecordsMenu) {
      memory.now++;
      lower.speech = art.show(v);
      const layer = lower.draw();
      lower.prepareLetters();
      return layer;
    },
    upper(art: FieldWindowArt, v: RecordStats) {
      top.speech = art.recordStats(v);
      const layer = top.draw();
      top.prepareLetters();
      return layer;
    },
  };
}
