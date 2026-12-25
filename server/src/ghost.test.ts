import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtIndex, ArtReader } from "@dqix/wire/art";
import { BITS, COLOURS, formatOf, heightOf, PALETTES, widthOf } from "@dqix/wire/ghost";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { Geometry } from "../../client/src/render/geometry.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { BUTTONS, Console, loadProgram } from "./console.ts";
import { ghostsFor } from "./ghost.ts";
import { shownBy, takePicture } from "./picture.ts";
import { crc32, SLOT } from "./save.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
const withSaves = test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES);

withSaves("a Ghost keeps the moving Hero's gear and projects every vertex into the viewer's camera", () => {
  const program = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
  function open(name: string, changeGear = false) {
    const save = readFileSync(join(DQIX_PARTY_SAVES, name));
    // The two field fixtures wear the same gear. Change only this copy.
    if (changeGear)
      for (const at of [0, SLOT]) {
        save.writeUInt16LE(16256, at + 490);
        save.writeUInt16LE(15291, at + 496);
        save.writeUInt16LE(0xffff, at + 500);
        save.writeUInt16LE(0xffff, at + 504);
        save.writeUInt32LE(crc32(save.subarray(at + 136, at + 28644)), at + 132);
      }
    const c = new Console(program, { save, bootTime: 1760000000 });
    for (let i = 0; i < 1500; i++) c.frame({ buttons: i >= 600 && i % 200 < 5 ? BUTTONS.a : 0 });
    return c;
  }
  const viewer = open("f0.sav"),
    other = open("f1.sav", true);
  const player = (console: Console, hero = "other") => ({ console, hero });
  const openElsewhere = open("1.sav");
  expect(ghostsFor(viewer, [player(viewer), player(openElsewhere)])).toEqual([]);
  const encoder = new Encoder(new ArtIndex(program.rom));
  const decoder = new Decoder(new ArtReader(program.rom));
  const view = shownBy(viewer, 1);
  decoder.decode(encoder.encode(view, [], 0));
  function draw() {
    const sent = ghostsFor(viewer, [player(openElsewhere, "elsewhere"), player(other)]);
    expect(sent.map((g) => g.hero)).toEqual(["other"]);
    const packet = encoder.encode(view, [], 0, sent);
    // Includes the full pose on arrival, but no bulk mesh or texture dump.
    expect(packet.length).toBeLessThan(6000);
    const update = decoder.decode(packet);
    expect(update.memory).toEqual([]);
    // Physical addresses and source spans are private to the encoder.
    expect(sent[0]?.source?.addresses.size).toBeGreaterThan(0);
    expect(update.ghosts).toEqual(sent.map(({ drawing, lists, textures }) => ({ drawing, lists, textures })));
    const [ghost] = update.ghosts;
    if (!ghost) throw new Error("Missing field Hero");
    const polygons = new Geometry().run(ghost.drawing, ghost.lists);
    const memory = new Memory();
    memory.load(takePicture(other).memory);
    const seen = new Set<number>();
    for (let i = 0; i < polygons.count; i++) {
      const image = polygons.textures[i] ?? 0;
      const format = formatOf(image);
      if (!format || seen.has(image)) continue;
      seen.add(image);
      const at = (image & 0xffff) << 3;
      const length = (widthOf(image) * heightOf(image) * (BITS[format] ?? 0)) >> 3;
      const start = (memory.textureSlots()[at >> 17] ?? -1) + (at & 0x1ffff);
      expect(ghost.textures.get(at)).toEqual(memory.banks.bytes.subarray(start, start + length));
      const palette = (polygons.palettes[i] ?? 0) << (format === 2 ? 3 : 4);
      const colours = (memory.texturePaletteSlots()[palette >> 14] ?? -1) + (palette & 0x3fff);
      expect(ghost.textures.get(PALETTES + palette)).toEqual(
        memory.banks.bytes.subarray(colours, colours + (COLOURS[format] ?? 0) * 2),
      );
    }
    expect(seen.size).toBe(8);
    return polygons;
  }
  const idle = draw();
  for (let i = 0; i < 40; i++) other.frame({ buttons: BUTTONS.left });
  const source = takePicture(other);
  const moving = draw();
  expect(moving.vertexCount).toBeGreaterThan(500);
  // Moving horizontally alone would leave every vertex at the same height.
  const heights = (p: typeof moving) =>
    p.positions.subarray(0, p.vertexCount * 4).filter((_, i) => i % 4 === 1);
  expect(heights(moving)).not.toEqual(heights(idle));
  expect(takePicture(other).drawing).toEqual(source.drawing);

  // The field camera tracks horizontal movement without turning. Predict
  // the clip-space displacement from the two views, including blended bones.
  const span = other.game.DrawnHero();
  const begin = other.view.getUint32(span, true),
    end = other.view.getUint32(span + 4, true);
  const original = source.drawing.subarray(begin, end);
  const native = new Geometry().run(original, source.lists);
  const [reverse] = ghostsFor(other, [player(viewer)]);
  if (!reverse) throw new Error("Missing viewer");
  expect(native.vertexCount).not.toBe(new Geometry().run(reverse.drawing, reverse.lists).vertexCount);
  expect(moving.vertexCount).toBe(native.vertexCount);
  expect(moving.coordinates).toEqual(native.coordinates);
  const localStart = viewer.view.getUint32(viewer.game.DrawnHero(), true);
  const local = takePicture(viewer).drawing.subarray(localStart);
  const dx = ((((local[31] ?? 0) | 0) - ((original[31] ?? 0) | 0)) * (original[3] ?? 0)) / 4096;
  expect(Math.abs(dx)).toBeGreaterThan(10000);
  let worst = 0;
  for (let i = 0; i < native.vertexCount * 4; i += 4) {
    const error = (moving.positions[i] ?? 0) - (native.positions[i] ?? 0) - dx;
    worst = Math.max(worst, Math.abs((128 * error) / (native.positions[i + 3] ?? 0)));
  }
  expect(worst).toBeLessThan(0.1);
});
