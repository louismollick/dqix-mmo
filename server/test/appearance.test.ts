import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { isDeepStrictEqual } from "node:util";
import { ArtReader } from "@dqix/wire/art";
import { BITS, COLOURS, formatOf, heightOf, PALETTES, widthOf } from "@dqix/wire/ghost";
import { choices } from "@dqix/wire/messages";
import { name } from "@dqix/wire/model/materials";
import { Decoder, type DisplayGhost, Encoder } from "@dqix/wire/stream";
import { textureBytes } from "@dqix/wire/textures";
import { Appearances } from "../../client/src/game/appearance.ts";
import { keyboard } from "../../client/src/game/creation-keyboard.ts";
import { creationLook } from "../../client/src/game/creation-model.ts";
import { CreationPage, grid } from "../../client/src/game/creation-page.ts";
import { MenuLooks } from "../../client/src/game/menu-look.ts";
import { portrait } from "../../client/src/game/portrait.ts";
import { Geometry } from "../../client/src/render/geometry.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { Console, loadProgram } from "../src/console.ts";
import { Creation, fields } from "../src/creation.ts";
import { creationScreen } from "../src/creation-screen.ts";
import { boot } from "../src/game.ts";
import { mayOpen, openMenu, readMenu } from "../src/menu.ts";
import { shownBy } from "../src/picture.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
function reference(c: Console) {
  const program = c.models.program;
  const art = new ArtReader(program.rom);
  return () => new Decoder(art).decode(new Encoder(program.art).encode(shownBy(c, 1), [], 0));
}

// Compare what the GPU receives. The two allocators choose different texture
// addresses, so dereference them before comparing every mesh and material.
function meshes(actor: DisplayGhost) {
  return new Geometry()
    .run(actor)
    .meshes.filter((m) => m !== undefined)
    .map(({ image, palette, ...draw }) => {
      const f = formatOf(image);
      const size = (widthOf(image) * heightOf(image) * (BITS[f] ?? 0)) / 8;
      return {
        ...draw,
        image: image >>> 16,
        pixels: textureBytes(actor.textures, (image & 65535) << 3, size),
        inks: textureBytes(actor.textures, PALETTES + (palette << (f === 2 ? 3 : 4)), 2 * (COLOURS[f] ?? 0)),
      };
    });
}

test.skipIf(!DQIX_ROM)("the creator and confirmation arrows animate without changing the page", () => {
  const { rom } = loadProgram(DQIX_ROM);
  const page = new CreationPage(rom, 1);
  const memory = new Memory();
  const key = keyboard(rom, []).keys[0];
  if (!key) throw Error("Missing keyboard");
  for (const step of [0, 8]) {
    page.draw(memory, { step, gender: 0, index: 0, furthest: 7, tab: -1, key, layout: 1, no: false });
    const first = memory.spriteLists.halves.slice();
    expect(page.animate(7)).toBe(false);
    expect(page.animate(8)).toBe(true);
    expect(memory.spriteLists.halves.filter((word, i) => word !== first[i])).toHaveLength(1);
    expect(page.animate(48)).toBe(true);
    expect(memory.spriteLists.halves).toEqual(first);
  }
});

test.skipIf(!DQIX_ROM)(
  "local choices match the creator's settled drawing and the confirmed reveal",
  async () => {
    const program = loadProgram(DQIX_ROM),
      c = new Console(program, { bootTime: 0 });
    const pause = async () => {};
    await boot(c, pause);
    const screen = creationScreen(c, "test"),
      menu = new Creation(c, pause),
      reader = new Appearances(program.rom);
    const frame = reference(c);
    await menu.press(0, 70);
    const initial = c.state();
    let checked = 0;
    function compare() {
      const original = frame();
      const time = original.models.values().next().value?.record.joints.clips[0]?.time;
      if (time === undefined) throw Error("Missing creator pose");
      const choice = menu.appearance;
      const look = creationLook(screen, choice);
      const camera = menu.step === 5 || menu.step === 7 ? "face" : "body";
      const render = (hairColour: number) =>
        meshes(portrait(reader.resolve({ ...look, hairColour }), camera, undefined, time));
      const expected = meshes(original);
      expect(expected.length).toBeGreaterThan(0);
      if (!checked) expect(isDeepStrictEqual(render(1), expected)).toBe(false);
      const actual = render(look.hairColour);
      if (menu.step === 10) {
        // The reveal is already panning and turning. All geometry, textures,
        // inks and lighting must survive that change of pose.
        const unposed = (draw: typeof actual) => draw.map(({ matrices, ...mesh }) => mesh);
        expect(isDeepStrictEqual(unposed(actual), unposed(expected))).toBe(true);
      } else expect(isDeepStrictEqual(actual, expected), JSON.stringify(choice)).toBe(true);
      checked++;
    }
    for (let gender = 0; gender < choices.gender; gender++) {
      c.restore(initial);
      if (gender) await menu.pick(gender);
      expect(screen.defaults[gender]?.initial).toEqual(menu.appearance);
      for (const [step, field] of fields.entries()) {
        expect(grid(step)).toEqual(menu.grid);
        const selected = menu.appearance[field];
        if (field === "gender") compare();
        else
          for (let i = 0; i < choices[field]; i++) {
            await menu.pick(i);
            compare();
          }
        if (field === "hair") {
          for (let hair = 0; hair < choices.hair; hair++) {
            await menu.pick(hair);
            await menu.press(1, 16);
            for (let ink = 0; ink < choices.hairColour; ink++) {
              await menu.pick(ink);
              compare();
            }
            await menu.press(2, 16);
          }
        }
        await menu.pick(selected);
        // Wait out the camera pan between full-body and face views.
        await menu.press(1, 190);
      }
      expect(await menu.type([6])).toBe(true);
      await menu.press(8, 10);
      await menu.press(1, 4);
      expect(menu.step).toBe(10);
      compare();
    }
    expect(checked).toBe(306);
  },
  120000,
);

// Field models use a different mesh family and omit some separate garments.
// Match visible part and variant IDs from the actual material dictionaries.
function parts(frame: DisplayGhost, begin = 0, end = frame.drawing.length) {
  const ids: string[] = [];
  for (const [at, { resources, record }] of frame.models) {
    if (at < begin || at >= end) continue;
    const bytes = resources.get(record.model);
    if (!bytes) throw Error("Missing model");
    const d = new DataView(bytes.buffer, bytes.byteOffset, bytes.byteLength);
    const materials = d.getUint32(8, true);
    const dict = materials + d.getUint16(materials, true);
    const table = dict + d.getUint16(dict + 6, true);
    const part = name(d, table + d.getUint16(table + 2, true)).split("_")[1];
    if (part) ids.push(part);
  }
  return ids;
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "the fitting room matches the equipped Hero on the field and the original equipment view",
  () => {
    const program = loadProgram(DQIX_ROM);
    const c = new Console(program, { bootTime: 0, save: readFileSync(DQIX_BASE_SAVE) });
    for (let i = 0; i < 2400 && !mayOpen(c); i++) c.frame({ buttons: i % 24 < 4 ? 1 : 0 });
    const frame = reference(c),
      field = frame();
    c.frame(openMenu);
    for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) c.frame({ buttons: 0 });
    const menu = readMenu(c);
    const hero = menu?.members[0];
    if (!menu || !hero || !field.scene.hero) throw Error("Missing equipped Hero");
    const local = new MenuLooks(program.rom);
    const preview = local.show(hero, null);
    const visible = parts(field, ...field.scene.hero);
    expect(visible.length).toBeGreaterThan(2);
    expect(parts(preview)).toEqual(expect.arrayContaining(visible));
    c.fieldMenu = {
      ready: true,
      closing: false,
      ticks: 0,
      route: {
        ticks: 0,
        path:
          menu.members.length === 1
            ? [[1, 1]]
            : [
                [1, 1],
                [2, 0],
              ],
      },
    };
    for (let i = 0; i < 135; i++) {
      c.frame({ buttons: 0 });
      if (c.memory[0x01ffd364] !== 5) continue;
      const original = frame();
      if (!original.models.size) continue;
      expect(isDeepStrictEqual(meshes(preview), meshes(original))).toBe(true);
      return;
    }
    throw Error("Missing equipment preview");
  },
);

test.skipIf(!DQIX_ROM)(
  "the name fits the same glyphs as the original at each of the eight positions",
  async () => {
    const program = loadProgram(DQIX_ROM),
      c = new Console(program, { bootTime: 0 });
    const pause = async () => {};
    await boot(c, pause);
    const menu = new Creation(c, pause);
    await menu.press(0, 70);
    for (const _ of fields) await menu.press(1, 60);
    const font = menu.font,
      local = keyboard(program.rom, font);
    const glyphs = new Set(local.keys.flatMap((k) => [k.glyph, k.upper]).filter((id) => id >= 0));
    const start = () => menu.word(menu.keyboard + 8);
    for (const id of glyphs) {
      let letters: number[] = [];
      for (let i = 0; i < 8; i++) {
        await menu.type([id]);
        letters = local.type(letters, id) ?? letters;
        const at = start();
        const text = Buffer.from(c.memory.subarray(at, c.memory.indexOf(0, at))).toString("latin1");
        expect(letters.map((j) => font[j]?.code).join("")).toBe(text);
      }
      for (let i = 0; i < 8 && c.memory[start()]; i++) await menu.press(2, 8);
    }
  },
  60000,
);
