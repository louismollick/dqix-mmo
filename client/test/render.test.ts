import { describe, expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import type { Dialogue } from "@dqix/wire/facts";
import { letter, stamp } from "@dqix/wire/tiles";
import { DialoguePlayer } from "../src/game/dialogue.ts";
import { FieldPlayback } from "../src/game/field-playback.ts";
import { FlatChip, HOW, ON_TOP, WIDTH } from "../src/render/flat.ts";
import { type GameFont, type Glyph, ROWS, readGlyphs } from "../src/render/fonts.ts";
import { Geometry } from "../src/render/geometry.ts";
import { Fonts, placeStamp } from "../src/render/letters.ts";
import { Memory } from "../src/render/memory.ts";
import { DIAMETER, sameDisc } from "../src/render/minimap.ts";
import { SpeechArt } from "../src/render/speech.ts";

const halves = (...values: number[]) => new Uint8Array(Uint16Array.from(values).buffer);
const words = (...values: number[]) => new Uint8Array(Int32Array.from(values).buffer);
const [RED, GREEN, BLUE] = [31, 31 << 5, 31 << 10];
/** The same colours in the finished picture: 6 bits a channel. */
const SHOWN = { red: 62, green: 62 << 8, blue: 62 << 16 };

/**
 * A chip with background 1 (green tiles, but for a column of holes) over a blue backdrop, and a red sprite of
 * 8 x 8 at 16, 8.
 */
function madeUpChip(finder?: Fonts) {
  const memory = new Memory();
  memory.write(0x04000304, halves(0x8003));
  memory.write(0x04000000, words(0x1_1210)); // backgrounds 1 and sprites, sprites' tiles in a row
  memory.write(0x0400000a, halves(0x0104)); // tiles at 0x4000, map at 0x800
  memory.write(0x05000000, halves(BLUE, GREEN));
  memory.write(0x05000200, halves(0, RED));
  memory.write(0x06004000, new Uint8Array(32).fill(0x11));
  memory.write(0x06004020, new Uint8Array(32)); // tile 1 is empty
  memory.write(0x06000802, halves(1));
  memory.write(0x06400000, new Uint8Array(32).fill(0x11));
  memory.write(
    0x07000000,
    new Uint8Array(0x400).map((_, i) => (i % 8 === 1 ? 2 : 0)),
  ); // all off
  memory.write(0x07000000, halves(8, 16, 0));
  return { memory, chip: new FlatChip(memory, memory.main, finder) };
}

describe("2D", () => {
  test("backgrounds, holes and sprites, by priority", () => {
    const { memory, chip } = madeUpChip();
    const at = (x: number, y: number) => chip.draw().front[y * WIDTH + x];
    expect(at(0, 0)).toBe(SHOWN.green);
    expect(at(8, 0)).toBe(SHOWN.blue);
    expect(at(16, 8)).toBe(SHOWN.red);
    expect(at(24, 8)).toBe(SHOWN.green);
    memory.now++;
    memory.write(0x07000000, halves(8, 16, 0x400)); // behind the background
    expect(at(16, 8)).toBe(SHOWN.green);
  });

  test("a background half over the 3D", () => {
    const { memory, chip } = madeUpChip();
    memory.write(0x04000000, words(0x1_1318)); // background 0 is the 3D
    memory.write(0x04000008, halves(1));
    memory.write(0x04000050, halves(0x0142, 0x0808));
    const { front, back, hasWorld } = chip.draw();
    expect(hasWorld).toBe(true);
    expect((front[0] ?? 0) >>> 24).toBe(HOW.BLENDED | HOW.OVER_WORLD_ONLY);
    expect((back[0] ?? 0) >>> 24).toBe(8);
    expect(((front[8] ?? 0) >>> 24) & HOW.WORLD).toBe(HOW.WORLD);
  });

  test("only what changed is drawn again", () => {
    const { memory, chip } = madeUpChip();
    const { version } = chip.draw();
    memory.now++;
    expect(chip.draw().version).toBe(version);
    memory.write(0x05000002, halves(RED));
    expect(chip.draw().version).toBe(version + 1);
    expect(chip.picture.front[0]).toBe(SHOWN.red);
  });
});

describe("3D", () => {
  test("a triangle through a matrix", () => {
    const [ONE, HALF] = [4096, 2048];
    const drawing = Uint32Array.of(
      ...[0x10 | (1 << 8), 1], // the matrix for places
      0x15, // back to nothing
      ...[0x1b | (3 << 8), HALF, HALF, ONE],
      ...[0xbf2, 0x1f00c0, GREEN, 0, 0, 0, ONE, 0, 0, 0, ONE, 0],
      ...[0x50 | (1 << 8), 0],
    );
    const polygons = new Geometry().run({ drawing, models: new Map() });
    expect(polygons.count).toBe(1);
    expect([...polygons.positions.subarray(0, 12)]).toEqual([0, 0, 0, ONE, HALF, 0, 0, ONE, 0, HALF, 0, ONE]);
    expect([...polygons.colours.subarray(0, 3)]).toEqual([0, 31, 0]);
  });
});

/** Writes text into a picture with the game's own dots. */
function write(
  picture: Uint16Array,
  marks: Uint32Array,
  face: number,
  font: GameFont,
  text: string,
  x: number,
  y: number,
  colour: number,
) {
  for (const letter of text) {
    const glyph = font.glyphs.find((g) => g.text === letter);
    glyph?.columns.forEach((column, i) => {
      for (let row = 0; row < ROWS; row++)
        if ((column >> row) & 1) {
          const at = (y + row) * WIDTH + x + glyph.left + i;
          picture[at] = colour;
          marks[at] = placeStamp(stamp(font.glyphs.indexOf(glyph) | (face << 8), 0, 0), x, y);
        }
    });
    x += (glyph?.width ?? 3) + 1;
  }
}

/** The text found in a picture, line by line. */
function read(finder: Fonts, marks: Uint32Array, picture: Uint16Array): string[] {
  const lines = new Map<number, { x: number; text: string }[]>();
  for (const letter of finder.letters(marks, picture, WIDTH, 192)) {
    const line = lines.get(letter.y) ?? [];
    lines.set(letter.y, line);
    line.push({ x: letter.x, text: finder.glyphOf(letter).text });
  }
  const byPlace = [...lines].sort(([a], [b]) => a - b).map(([, line]) => line.sort((a, b) => a.x - b.x));
  return byPlace.map((line) => line.map(({ text }) => text).join(""));
}

describe("letters", () => {
  const glyph = (text: string, ...rows: string[]): Glyph => {
    const columns = [...(rows[0] ?? "")].map((_, x) =>
      rows.reduce((column, row, y) => column | (row[x] === "#" ? 1 << (y + 2) : 0), 0),
    );
    const ink = rows.join("").replaceAll(".", "").length;
    return { text, code: text, width: columns.length, columns, left: 0, ink };
  };
  const font: GameFont = {
    family: "",
    weight: 400,
    glyphs: [
      glyph("H", "#..#", "#..#", "####", "#..#", "#..#"),
      glyph("O", ".##.", "#..#", "#..#", "#..#", ".##."),
      glyph(".", ".", ".", ".", ".", "#"),
    ],
  };
  const finder = new Fonts([font]);

  test("are removed using their stamps", () => {
    const marks = new Uint32Array(WIDTH * 192);
    const picture = new Uint16Array(WIDTH * 192).fill(0x8001);
    write(picture, marks, 0, font, "OH.", 20, 30, 0x8002);
    expect(read(finder, marks, picture)).toEqual(["OH."]);
    const bare = picture.slice();
    finder.remove(finder.letters(marks, picture, WIDTH, 192), picture, bare, WIDTH, 192);
    expect(bare.every((dot) => dot === 0x8001)).toBe(true);
  });

  test("an identical pixel cannot take the place of a missing stamp", () => {
    const marks = new Uint32Array(WIDTH * 192);
    const picture = new Uint16Array(WIDTH * 192);
    write(picture, marks, 0, font, "H", 40, 30, 0x8002);
    expect(read(finder, marks, picture)).toEqual(["H"]);
    marks[32 * WIDTH + 40] = 0;
    expect(read(finder, marks, picture)).toEqual([]);
  });

  test("a chip hands them over with their colours", () => {
    const { memory, chip } = madeUpChip(finder);
    // the sprite's tile is an H
    memory.write(0x06400000, new Uint8Array(32));
    ["1001", "1001", "1111", "1001", "1001"].forEach((row, y) => {
      memory.write(0x06400000 + y * 4, new Uint8Array(Uint16Array.of(Number.parseInt(row, 16)).buffer));
    });
    memory.main.sprites.tiles.set(0, new Uint32Array(64).fill(stamp(letter(0, 0, 1), 0, -2)));
    const picture = chip.draw();
    chip.prepareLetters();
    expect(picture.letters).toMatchObject([{ glyph: 0, x: 16, y: 6, shown: SHOWN.red, isSprite: true }]);
    expect(picture.front[8 * WIDTH + 16]).toBe(SHOWN.red);
    expect(picture.bareFront[8 * WIDTH + 16]).toBe(SHOWN.green);
  });
});

const path = process.env.DQIX_ROM;
describe.skipIf(!path)("the game's fonts (DQIX_ROM=<path>)", () => {
  test("field choices show every label once and move one visible arrow with local input", () => {
    if (!path) throw Error("Missing ROM");
    const bytes = readFileSync(path);
    const rom = new Rom((at, length) => bytes.subarray(at, at + length));
    const table = rom.file("data/pack_lv5/fi_me.bin");
    const face = { glyphs: readGlyphs(table, rom.file("data/pack_lv5/fd_me.bin")), family: "", weight: 400 };
    const field = new FieldPlayback(rom);
    const art = new SpeechArt(rom, face);
    const memory = new Memory();
    memory.write(0x04000304, halves(2));
    const chip = new FlatChip(memory, memory.main, new Fonts([face, face]));
    const player = new DialoguePlayer(
      table,
      face,
      [],
      () => {},
      () => {},
      () => {},
    );
    const line: Dialogue = {
      page: { revision: "start", text: "Q", end: "choice" },
      ahead: [],
      muted: false,
      layer: "world",
      frame: 1,
      position: 1,
      limit: 1,
      waiting: true,
    };
    const draw = (d: Dialogue) => {
      field.messagePlanes(memory, d);
      chip.speech = art.flat(d, false, undefined, field.localPlanes);
      chip.cursor = player.speech?.cursor;
      const picture = chip.draw();
      chip.prepareLetters();
      return picture;
    };
    for (const { revision, layer, service, labels } of [
      { revision: "field", layer: "world", service: false, labels: ["A", "B"] },
      { revision: "counter", layer: "world", service: true, labels: ["Alpha", "Beta", "C", "D", "E", "F"] },
      { revision: "party", layer: "world", service: true, labels: ["A", "B", "C", "D"] },
      { revision: "price", layer: "world", service: true, labels: ["A", "B"] },
      { revision: "event", layer: "background", service: false, labels: ["A", "B"] },
    ] as const) {
      const offer: Dialogue = {
        ...line,
        layer,
        page: { ...line.page, revision },
        prompt: {
          cursor: 0,
          wrap: true,
          cancel: true,
          options: labels.map((label) => ({ id: label, label })),
          ...(service && { service: true as const }),
        },
      };
      player.show(offer, 1, 0);
      for (let row = 0; row < labels.length; row++) {
        if (row) player.input(128, undefined, row);
        player.tick(row);
        const picture = draw(offer);
        expect(picture.letters.map((l) => face.glyphs[l.glyph]?.text).join("")).toBe(labels.join(""));
        if (layer === "world")
          expect(picture.front.subarray(116 * WIDTH).every((p) => p >>> 24 === HOW.WORLD)).toBeTrue();
        const top = 110 - 16 * (labels.length - row);
        const sprite = (layer: number) => (layer & 15) === ON_TOP.SPRITE;
        const first = picture.layers.findIndex(sprite);
        const last = picture.layers.findLastIndex(sprite);
        expect(first).toBeGreaterThanOrEqual(top * WIDTH);
        expect(last).toBeLessThan((top + 16) * WIDTH);
      }
    }
    const closed = draw(line);
    expect(closed.letters).toHaveLength(0);
    expect(closed.front.every((pixel) => pixel >>> 24 === HOW.WORLD)).toBeTrue();
  });

  test("text of both is read back", () => {
    const bytes = path ? readFileSync(path) : new Uint8Array();
    const rom = new Rom((at, length) => bytes.subarray(at, at + length));
    const fonts = ["s7", "me"].map((file) => {
      const [table, sheet] = [
        rom.file(`data/pack_lv5/fi_${file}.bin`),
        rom.file(`data/pack_lv5/fd_${file}.bin`),
      ];
      return { glyphs: readGlyphs(table, sheet), family: "", weight: 400 };
    });
    const marks = new Uint32Array(WIDTH * 192);
    const picture = new Uint16Array(WIDTH * 192);
    const texts = ["Sphinx of black quartz, judge my vow!", "Été, où? 0123456789"];
    fonts.forEach((font, i) => {
      texts.forEach((text, k) => {
        write(picture, marks, i, font, text, 4, 10 + i * 60 + k * 20, 0x8000 + i + 1);
      });
    });
    const found = read(new Fonts(fonts), marks, picture);
    expect(found).toEqual([...texts, ...texts].map((text) => text.replaceAll(" ", "")));
  });
});

test("the minimap ignores clipped corners and accumulates movement from the last drawn dot", () => {
  const terrain = new Uint32Array(DIAMETER * DIAMETER);
  const drawn = { terrain, plate: null, others: [{ x: 0, y: 1 }] };
  const next = { ...drawn, terrain: terrain.slice(), others: [{ x: 1, y: 1 }] };
  next.terrain[0] = 1;
  expect(sameDisc(drawn, next, 90)).toBe(true);
  expect(sameDisc(drawn, next, 180)).toBe(false);
  expect(sameDisc(drawn, { ...next, others: [{ x: 2, y: 1 }] }, 90)).toBe(false);
  expect(sameDisc(drawn, { ...next, others: [] }, 90)).toBe(false);
  next.terrain[DIAMETER * 40 + 40] = 1;
  expect(sameDisc(drawn, next, 90)).toBe(false);
});
