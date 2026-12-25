import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Geometry } from "../../client/src/render/geometry.ts";
import { BUTTONS, Console, loadProgram } from "./console.ts";
import { ghostFor } from "./ghost.ts";
import { takePicture } from "./picture.ts";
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
  expect(ghostFor(viewer, viewer)).toBeUndefined();
  expect(ghostFor(viewer, open("1.sav"))).toBeUndefined();
  function draw() {
    const ghost = ghostFor(viewer, other);
    if (!ghost) throw new Error("Missing field Hero");
    return new Geometry().run(ghost.drawing, ghost.lists);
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
  const reverse = ghostFor(other, viewer);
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
