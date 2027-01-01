import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { isDeepStrictEqual } from "node:util";
import { view } from "@dqix/rom/rom";
import { ArtReader } from "@dqix/wire/art";
import { GLYPH, MODEL_CONFIG, NPC_PIECE, SKY, SPRITE, WINDOW } from "@dqix/wire/commands";
import type { Field } from "@dqix/wire/facts";
import { applyField, fieldChange } from "@dqix/wire/field";
import { BITS, COLOURS, formatOf, heightOf, PALETTES, widthOf } from "@dqix/wire/ghost";
import { drawingRange, type ModelDraw } from "@dqix/wire/model/drawing";
import { dictionary } from "@dqix/wire/model/materials";
import { Decoder, type DisplayGhost, Encoder } from "@dqix/wire/stream";
import { textureBytes, textureGlyph } from "@dqix/wire/textures";
import { FieldPlayback } from "../../client/src/game/field-playback.ts";
import { FieldView } from "../../client/src/game/field-view.ts";
import { FlatChip, WIDTH } from "../../client/src/render/flat.ts";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { Geometry } from "../../client/src/render/geometry.ts";
import { Fonts } from "../../client/src/render/letters.ts";
import { DIAMETER, PLATE_HEIGHT, terrainColour } from "../../client/src/render/map-image.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, Console, loadProgram } from "../src/console.ts";
import { fieldGhosts, readField } from "../src/field-view.ts";
import { Game } from "../src/game.ts";
import { shownBy } from "../src/picture.ts";
import { fieldFrame, type Player } from "../src/player.ts";
import { Visit } from "../src/visit.ts";
import { meshes } from "./drawn-meshes.ts";
import { warp } from "./grotto.ts";
import { bootTime } from "./replay.ts";

import { boarding, hold, startTravel } from "./travel.ts";

const {
  DQIX_STORY_SAVES = "",
  DQIX_ROM = "",
  DQIX_BASE_SAVE = "",
  DQIX_CARTRIDGE = "",
  DQIX_PARTY_SAVES = "",
} = process.env;

function sprites({ drawing, textures }: DisplayGhost) {
  const result = [];
  let root = 0;
  for (let i = 0; i < drawing.length; i += 1 + ((drawing[i] ?? 0) >>> 8)) {
    if (drawing[i] === MODEL_CONFIG) root = i;
    if (drawing[i] !== NPC_PIECE) continue;
    const image = drawing[i + 1] ?? 0,
      palette = drawing[i + 2] ?? 0;
    const bytes = (widthOf(image) * heightOf(image) * (BITS[formatOf(image)] ?? 0)) / 8;
    result.push({
      position: drawing.slice(root + 48, root + 51),
      style: image >>> 16,
      piece: drawing.slice(i + 3, i + 8),
      pixels: textureBytes(textures, (image & 65535) << 3, bytes),
      inks: textureBytes(textures, PALETTES + (palette << 4), 32),
    });
  }
  return result;
}

function part({ resources, record }: ModelDraw) {
  const bytes = resources.get(record.model);
  if (!bytes) throw Error("Missing model");
  const model = Uint8Array.from(bytes);
  // Only the addresses change. Compare the pixels and palettes those
  // addresses point at separately on each submitted mesh.
  const d = view(model),
    at = d.getUint32(8, true);
  dictionary(d, at + 4, (q) => {
    const m = at + d.getUint32(q, true);
    d.setUint16(m + 20, 0, true);
    d.setUint16(m + 28, 0, true);
  });
  const clips = [...record.joints.clips, ...record.materials.clips].map(({ handle, texture, ...clip }) => ({
    ...clip,
    texture: !!texture,
    bytes: Uint8Array.from(resources.get(handle) ?? []),
  }));
  return { model, clips, flags: record.flags, hook: record.hook };
}

// DrawZone submits a model only after the fixed-point box test. Compare
// that list before the extra static models for the taller phone viewport.
function zone(pic: DisplayGhost) {
  const result = [];
  let root = 0;
  for (let i = 0; i < pic.drawing.length; i += 1 + ((pic.drawing[i] ?? 0) >>> 8)) {
    if (pic.drawing[i] === 0x150) break;
    if (pic.drawing[i] === MODEL_CONFIG) root = i;
    const m = pic.models.get(i);
    if (m?.record.hook === 8) result.push({ part: part(m), config: pic.drawing.slice(root, root + 55) });
  }
  return result;
}

// MODEL packets inline resources in one implementation and use local
// handles in the other. Compare the resolved submissions in order, and
// compare their resulting geometry independently of matrix stack traffic.
function submissions(pic: DisplayGhost) {
  const { drawing, textures } = pic;
  const ordered = [];
  let root = 0,
    translation = 0,
    end = drawing.length;
  for (let i = 0; i < drawing.length; i += 1 + ((drawing[i] ?? 0) >>> 8)) {
    const cmd = drawing[i] ?? 0;
    if (cmd === 0x150) {
      end = i;
      break;
    }
    if (cmd === MODEL_CONFIG) root = i;
    else if (cmd === 0x31c) translation = i;
    else if (cmd === SPRITE) {
      const size = drawing[i + 3] ?? 0,
        format = (drawing[i + 4] ?? 0) & 255;
      const pixels = (8 << (size & 15)) * (8 << ((size >>> 4) & 15));
      ordered.push({
        cmd,
        // Screen icons append SCALE to TRANSLATE. A world-space sprite
        // has already scaled its root, so the next words are art handles.
        transform: drawing.slice(translation, translation + (drawing[translation + 4] === 0x31b ? 8 : 4)),
        piece: drawing.slice(i + 3, i + 8),
        pixels: Uint8Array.from(
          textureBytes(textures, drawing[i + 1] ?? 0, (pixels * (BITS[format] ?? 0)) / 8),
        ),
        inks: Uint8Array.from(
          textureBytes(textures, PALETTES + (drawing[i + 2] ?? 0), 2 * (COLOURS[format] ?? 0)),
        ),
      });
    } else if (cmd === GLYPH || cmd === WINDOW) {
      const glyph = cmd === GLYPH;
      const art = Array.from({ length: glyph ? 1 : 8 }, (_, j) => {
        const at = i + (glyph ? 4 : 7 + 2 * j);
        const letter = glyph && textureGlyph(textures, drawing[at] ?? 0);
        return {
          letter: letter && [letter.font, letter.glyph, letter.style],
          pixels: Uint8Array.from(textureBytes(textures, drawing[at] ?? 0, glyph ? 128 : 32)),
          inks: Uint8Array.from(textureBytes(textures, PALETTES + (drawing[at + 1] ?? 0), 32)),
        };
      });
      ordered.push({ words: drawing.slice(i, i + 1 + (cmd >>> 8)), art });
    } else if (cmd === NPC_PIECE) {
      ordered.push({ cmd, config: drawing.slice(root, root + 55), piece: drawing.slice(i + 3, i + 8) });
    } else {
      const m = pic.models.get(i);
      if (m) {
        const {
          single,
          materials: { diffuse, specular, polygon },
        } = m.record;
        ordered.push({
          part: part(m),
          single,
          diffuse,
          specular,
          polygon,
          config: drawing.slice(root, root + 55),
        });
      } else if ((cmd & 255) >= 0xf1) ordered.push(drawing.slice(i, i + 1 + (cmd >>> 8)));
    }
  }
  const main = { ...drawingRange(pic, 0, end), textures };
  // Sprite vertices use additional fixed-point matrix commands after
  // MODEL_CONFIG. Equal texture data alone cannot detect a shifted quad.
  const polygons = new Geometry().run(main);
  const { count, vertexCount } = polygons;
  ordered.push({
    positions: polygons.positions.slice(0, 4 * vertexCount),
    colours: polygons.colours.slice(0, 4 * vertexCount),
    uv: polygons.coordinates.slice(0, 2 * vertexCount),
    corners: polygons.corners.slice(0, 4 * count),
    attributes: polygons.attributes.slice(0, count),
    places: polygons.places.slice(0, count),
    viewports: polygons.viewports,
  });
  const geometry = meshes(main, polygons).map(({ pixels, inks, ...mesh }) => ({
    ...mesh,
    pixels: Uint8Array.from(pixels),
    inks: Uint8Array.from(inks),
  }));
  return { ordered, geometry };
}

function atmosphere(pic: DisplayGhost, memory: Memory) {
  const sky = [];
  for (let i = 0; i < pic.drawing.length; i += 1 + ((pic.drawing[i] ?? 0) >>> 8)) {
    if (pic.drawing[i] === SKY) sky.push(pic.drawing.slice(i, i + 4));
  }
  // DISP3DCNT bits 6..11 control fog. Bits 12 and 13 are FIFO status.
  const mode = (memory.main.registers.halves[0x30] ?? 0) & 0xfc0;
  const { words, halves } = memory.tables;
  return { sky, fog: mode & 128 ? [mode, words[10], halves[22], words.slice(12, 20)] : [] };
}

function outfit(pic: DisplayGhost, [from, to]: [number, number]) {
  // Shadows are separate single-mesh instances, outside the outfit.
  const shadow = Array.from(pic.models).find(([i, m]) => i >= from && i < to && m.record.single);
  const body = drawingRange(pic, from, shadow?.[0] ?? to);
  const parts = Array.from(body.models.values(), part);
  return { parts, meshes: meshes({ ...body, textures: pic.textures }) };
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a checkpoint after the first field step replays byte for byte",
  () => {
    const c = new Console(loadProgram(DQIX_ROM), { bootTime, save: readFileSync(DQIX_BASE_SAVE) });
    for (let i = 0; i < 2400 && !c.fieldHistory.zone?.last; i++)
      c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
    const first = c.fieldHistory.zone?.last;
    expect(first).toBeDefined();
    expect(c.fieldHistory.zone?.focus).toBeUndefined();
    const restored = c.copy();
    for (let i = 0; i < 60 && !c.fieldHistory.zone?.focus; i++) {
      c.frame({ buttons: 0 });
      restored.frame({ buttons: 0 });
    }
    expect(c.fieldHistory.zone?.focus).toEqual(first);
    expect(Buffer.compare(restored.state(), c.state())).toBe(0);
  },
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE || !DQIX_PARTY_SAVES)(
  "local field camera, lights, clothing and action match the next displayed step",
  () => {
    const program = loadProgram(DQIX_ROM),
      art = new ArtReader(program.rom);
    // Buffer.slice aliases the ROM in the server tests. Material binding
    // must not change the bytes a later reference frame will read.
    const icons = program.rom.file("data/bin/icon.nsarc");
    const before = Bun.hash(icons);
    const font = {
      family: "Test",
      weight: 600,
      glyphs: readGlyphs(
        program.rom.file("data/pack_lv5/fi_s7.bin"),
        program.rom.file("data/pack_lv5/fd_s7.bin"),
      ),
    };
    let joined = false;
    for (const name of ["base", "2", "f0", "t0"]) {
      const c = new Console(program, {
        bootTime: 1760000000,
        save: readFileSync(name === "base" ? DQIX_BASE_SAVE : join(DQIX_PARTY_SAVES, `${name}.sav`)),
      });
      const advance = (buttons: number) => {
        c.frame({ buttons });
      };
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) advance(i % 24 < 4 ? BUTTONS.a : 0);
      for (let i = 0; i < 60; i++) advance(0);
      const scene = new FieldView(program.rom),
        control = new FieldView(program.rom);
      let previous: Field | undefined;
      for (let tick = 0; tick < 50; tick++) {
        const state = readField(c, tick, 0);
        const buttons = tick < 5 ? 0 : tick < 26 ? BUTTONS.left : tick < 40 ? BUTTONS.up : 0;
        if (!state) throw Error(`Missing view for ${name} at ${tick}`);
        const cold = !joined && tick > 0 ? readField(c, 0, 0) : undefined;
        const restored = tick === 14 ? c.copy() : undefined;
        advance(buttons);
        if (restored) {
          restored.frame({ buttons });
          expect(readField(restored, tick + 1, 0)).toEqual(readField(c, tick + 1, 0));
        }

        const original = new Decoder(art).decode(new Encoder(program.art).encode(shownBy(c, 1), [], 0));
        if (!original.scene.hero) throw Error("Missing original Hero");
        const expected = outfit(original, original.scene.hero);
        const memory = new Memory(),
          reference = new Memory();
        for (const { address, data, paint } of original.memory) reference.write(address, data, paint);
        const packet = JSON.parse(JSON.stringify(fieldChange(state, previous)));
        const decoded = applyField(packet, previous);
        expect(decoded).toEqual(state);
        if (tick === 1) {
          expect(() => applyField(packet)).toThrow();
          expect(() => applyField(packet, decoded)).toThrow();
        }
        const pic = scene.render(decoded, memory, previous);
        if (cold?.place.focus) {
          const view = new FieldView(program.rom);
          const camera = (state: Field) => view.render(state).drawing.slice(26, 29);
          const position = pic.drawing.slice(26, 29);
          expect(camera(cold)).toEqual(position);
          delete cold.place.focus;
          expect(camera(cold)).not.toEqual(position);
          joined = true;
        }
        const submitted = submissions(pic);
        const wanted = submissions(original);
        expect(isDeepStrictEqual(submitted.ordered, wanted.ordered), `draws ${name} tick ${tick}`).toBe(true);
        expect(isDeepStrictEqual(submitted.geometry, wanted.geometry), `meshes ${name} tick ${tick}`).toBe(
          true,
        );
        {
          // Compare the round map against the reference background at the
          // sprite anchor, including the offset of a shared door marker.
          const map = pic.minimap?.image;
          if (!map?.plate) throw Error("Missing local map or location label");
          const chip = new FlatChip(reference, reference.second, new Fonts([font]));
          chip.draw();
          const anchor = (reference.second.half >> 1) + 88 * 4;
          const x = (reference.spriteLists.halves[anchor + 1] ?? 0) + 4;
          const y = (reference.spriteLists.halves[anchor] ?? 0) + 4;
          const match = (offset: number) =>
            map.terrain.every((pixel, i) => {
              const dx = (i % DIAMETER) - DIAMETER / 2;
              const dy = Math.floor(i / DIAMETER) - DIAMETER / 2;
              if (Math.hypot(dx + 0.5, dy + 0.5) > DIAMETER / 2) return true;
              const col = x + dx + offset;
              return (
                pixel ===
                terrainColour(col < 0 || col >= WIDTH ? 0 : (chip.mapLayer[(y + dy) * WIDTH + col] ?? 0))
              );
            });
          expect(match(0)).toBe(true);
          expect(match(1)).toBe(false);
          if ([0, 28, 40, 49].includes(tick)) {
            // Y shows the whole map beside the summary before the game responds.
            const party = original.scene.vitals;
            const page = party && pic.minimap?.preview(font, party);
            if (!page) throw Error("Missing summary map");
            chip.prepareLetters();
            expect(
              isDeepStrictEqual(page.bareFront, chip.picture.bareFront),
              `map ${name} tick ${tick}`,
            ).toBe(true);
            const labels = (picture: typeof page) => picture.letters.map(({ glyph, x, y }) => [glyph, x, y]);
            expect(isDeepStrictEqual(labels(page), labels(chip.picture))).toBe(true);
            const wrong = pic.minimap?.preview(font, { ...party, members: [] });
            expect(isDeepStrictEqual(wrong?.bareFront, chip.picture.bareFront)).toBe(false);
          }
          const width = map.plate.length / PLATE_HEIGHT;
          // Two transparent corners show whatever lies under the strip.
          expect(
            map.plate.every((pixel, i) => {
              const at = (1 + Math.floor(i / width)) * WIDTH - width + (i % width);
              const rgb = chip.picture.front[at] ?? 0;
              return !pixel || pixel === (0xff000000 | (rgb << 2) | ((rgb >>> 4) & 0x030303)) >>> 0;
            }),
          ).toBe(true);
        }
        if (!tick) {
          expect(isDeepStrictEqual(submitted.ordered.toReversed(), wanted.ordered)).toBe(false);
          const pixels = submitted.geometry.find((m) => m.pixels.length)?.pixels;
          if (!pixels) throw Error("Missing field texture");
          pixels[0] = (pixels[0] ?? 0) ^ 1;
          expect(isDeepStrictEqual(submitted.geometry, wanted.geometry)).toBe(false);
        }
        const light = atmosphere(original, reference);
        expect(atmosphere(pic, memory)).toEqual(light);
        if (!tick && light.fog.length) {
          memory.tables.words[12] = (memory.tables.words[12] ?? 0) ^ 1;
          expect(atmosphere(pic, memory)).not.toEqual(light);
        }
        if (!tick && light.sky.length) {
          const indoor = control.render({ ...state, place: { ...state.place, sky: false } });
          expect(atmosphere(indoor, reference)).not.toEqual(light);
        }
        const terrain = zone(original);
        expect(terrain.length).toBeGreaterThan(0);
        expect(isDeepStrictEqual(zone(pic), terrain), `zone ${name} tick ${tick}`).toBe(true);
        if (!tick) {
          expect(Bun.hash(icons)).toBe(before);
          const shifted = structuredClone(state);
          shifted.place.elapsed += 4096;
          expect(isDeepStrictEqual(zone(control.render(shifted)), terrain)).toBe(false);
          shifted.place.props = [];
          expect(zone(control.render(shifted))).toHaveLength(0);
        }
        expect(expected.meshes.length).toBeGreaterThan(0);
        expect(isDeepStrictEqual(outfit(pic, pic.hero), expected), `${name} at step ${tick}`).toBe(true);
        if (name === "base" && !tick) {
          const swapped = structuredClone(state);
          const [a, b] = swapped.actors.filter((a) => a.body.kind === "npc");
          if (!a || !b) throw Error("Need two actors");
          const hidden = structuredClone(state);
          delete hidden.prompt;
          const withoutPrompt = control.render(hidden);
          expect(isDeepStrictEqual(submissions(withoutPrompt).ordered, wanted.ordered)).toBe(false);
          const reference = sprites(original);
          expect(sprites(scene.render(state))).toEqual(reference);
          [a.body, b.body] = [b.body, a.body];
          expect(sprites(scene.render(swapped))).not.toEqual(reference);
        }
        if (tick <= 20) {
          const shifted = structuredClone(state);
          const change = tick === 0 || tick === 20;
          if (change) for (const actor of shifted.actors) actor.activity.start -= 2;
          const broken = control.render(shifted, undefined, previous);
          expect(isDeepStrictEqual(outfit(broken, broken.hero), expected)).toBe(!change);
        }
        previous = decoded;
        advance(buttons);
      }
    }
    expect(joined).toBe(true);
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a field keeps nineteen public Heroes and replaces just the departing slot",
  () => {
    const program = loadProgram(DQIX_ROM);
    function arrive() {
      const c = new Console(program, {
        bootTime: 1760000000,
        save: readFileSync(join(DQIX_PARTY_SAVES, "t0.sav")),
      });
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
      return c;
    }
    const viewer = arrive(),
      other = arrive();
    const state = readField(viewer, 60, 0);
    if (!state) throw Error("Missing town");
    // All candidates wear the same clothes. Identity must survive assigning
    // textures and replacing a single departed neighbour.
    const candidates = Array.from({ length: 21 }, (_, i) => ({ console: other, hero: String(i) }));
    const first = fieldGhosts(viewer, state, candidates);
    const ids = first.map((a) => a.id);
    expect(ids).toHaveLength(19);
    const second = fieldGhosts(viewer, state, candidates.filter((a) => a.hero !== "7").reverse(), ids);
    expect(second.map((a) => a.id)).toEqual(ids.with(7, "ghost/20"));
    const start = { ...state, actors: [...state.actors, ...first] };
    const next = { ...state, tick: state.tick + 1, actors: [...state.actors, ...second] };
    const decoded = applyField(JSON.parse(JSON.stringify(fieldChange(next, start))), start);
    expect(decoded).toEqual(next);
    const scene = new FieldView(program.rom).render(decoded);
    expect(scene.ghosts.map((g) => g.id)).toEqual(second.map((a) => a.id));
    const local = outfit(scene, scene.hero);
    for (const ghost of scene.ghosts) {
      expect(ghost.drawing[0]).toBe(MODEL_CONFIG);
      expect(isDeepStrictEqual(outfit(ghost, [0, ghost.drawing.length]), local)).toBe(true);
    }
    const empty = new FieldView(program.rom).render({ ...state, tick: next.tick });
    expect(isDeepStrictEqual(submissions(scene), submissions(empty))).toBe(true);
    other.memory[0x02109da4] = 0;
    expect(fieldGhosts(viewer, state, candidates)).toEqual([]);
  },
  15000,
);

// Start a new view on an already running action. No previous renderer
// can supply a held pose, a blend source or the pickup's font sheet.
test.skipIf(!DQIX_ROM || !DQIX_CARTRIDGE)(
  "a cold field view restores the chest, pickup, stairs, door transition and landing",
  () => {
    const program = loadProgram(DQIX_ROM),
      art = new ArtReader(program.rom);
    for (const [route, checkpoints] of [
      ["chest", [270, 500]],
      ["stairs", [200, 413, 630]],
    ] as const) {
      const dir = join(DQIX_CARTRIDGE, "field", route);
      const c = new Console(program, { bootTime, save: readFileSync(join(dir, "input.sav")) });
      const advance = (buttons: number) => {
        c.frame({ buttons });
      };
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) advance(i % 24 < 4 ? BUTTONS.a : 0);
      const keys = readFileSync(join(dir, "controls"), "utf8")
        .trim()
        .split("\n")
        .map((line) => Number.parseInt(line, 10));
      let i = 0;
      for (const at of checkpoints) {
        while (i < at - 2) advance(keys[i++] ?? 0);
        const previous = readField(c, at - 1, 0);
        while (i < at) advance(keys[i++] ?? 0);
        const state = readField(c, at, 0);
        if (!state) throw Error(`Missing view for ${route} at ${at}`);
        advance(keys[i++] ?? 0);
        const original = new Decoder(art).decode(new Encoder(program.art).encode(shownBy(c, 1), [], 0));
        const view = new FieldView(program.rom);
        const actual = submissions(view.render(state, undefined, previous));
        const expected = submissions(original);
        expect(isDeepStrictEqual(actual, expected), `${route} at ${at}`).toBe(true);
        if (state.notice) state.notice.text += "!";
        else if (state.actors[0]?.activity.transition) delete state.actors[0].activity.transition;
        else state.steering += 1024;
        expect(isDeepStrictEqual(submissions(view.render(state, undefined, previous)), expected)).toBe(false);
      }
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_STORY_SAVES)(
  "a sailing view preserves wake origins and primes newly visible scenery just once",
  () => {
    const program = loadProgram(DQIX_ROM),
      art = new ArtReader(program.rom);
    const { c, advance } = startTravel(
      program,
      join(DQIX_STORY_SAVES, `${boarding.save}.sav`),
      boarding.seed,
    );
    const route = [...boarding.route, ...hold(180, 0), ...hold(150, BUTTONS.up)];
    const scene = new FieldView(program.rom);
    let previous: Field | undefined;
    // Use the movement replay's 24-frame lead-in. Join at sea, then
    // follow the coast until a previously clipped model enters view.
    for (let i = -24; i < 1320; i += 2) {
      advance(route[i] ?? 0);
      const state = readField(c, i / 2, 0);
      advance(route[i + 1] ?? 0);
      if (i >= 1200) {
        const wake = state?.ship?.wake[0];
        if (!state || !wake) throw Error(`Missing wake at ${i}`);
        const original = new Decoder(art).decode(new Encoder(program.art).encode(shownBy(c, 1), [], 0));
        const reference = new Memory(),
          memory = new Memory();
        for (const { address, data, paint } of original.memory) reference.write(address, data, paint);
        const pic = scene.render(state, memory, previous);
        const expected = submissions(original);
        expect(isDeepStrictEqual(submissions(pic), expected), `sailing at ${i}`).toBe(true);
        expect(atmosphere(pic, memory)).toEqual(atmosphere(original, reference));
        wake.start--;
        expect(isDeepStrictEqual(submissions(scene.render(state, undefined, previous)), expected)).toBe(
          false,
        );
        wake.start++;
      }
      previous = state;
    }
  },
  30000,
);

function fieldAt(id: number) {
  const program = loadProgram(DQIX_ROM);
  const c = new Console(program, {
    save: warp(readFileSync(DQIX_BASE_SAVE), id, 0, 0, 0),
    bootTime: 1760000000,
  });
  const advance = (buttons = 0) => {
    c.frame({ buttons });
  };
  for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) advance(i % 24 < 4 ? BUTTONS.a : 0);
  for (let i = 0; i < 60; i++) advance();
  const state = readField(c, 0, 0);
  if (!state) throw Error("Missing field");
  advance();
  const original = new Decoder(new ArtReader(program.rom)).decode(
    new Encoder(program.art).encode(shownBy(c, 1), [], 0),
  );
  const expected = submissions(original);
  const scene = new FieldView(program.rom);
  const draw = () => submissions(scene.render(state));
  return { state, expected, draw };
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("NPCs keep their placement motion and palette", () => {
  const motion = fieldAt(1204);
  const scripted = motion.state.actors.find((a) => a.activity.motionSet);
  if (!scripted) throw Error("Missing scripted NPC");
  expect(isDeepStrictEqual(motion.draw(), motion.expected)).toBe(true);
  delete scripted.activity.motionSet;
  expect(isDeepStrictEqual(motion.draw(), motion.expected)).toBe(false);

  const palette = fieldAt(2311);
  const tinted = palette.state.actors.find((a) => a.body.kind === "npc" && a.body.tint);
  if (tinted?.body.kind !== "npc") throw Error("Missing tinted NPC");
  expect(isDeepStrictEqual(palette.draw(), palette.expected)).toBe(true);
  delete tinted.body.tint;
  expect(isDeepStrictEqual(palette.draw(), palette.expected)).toBe(false);
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("scrolling weather uses its activation tick", () => {
  const { state, expected, draw } = fieldAt(7402);
  if (!state.place.weather) throw Error("Missing weather");
  expect(isDeepStrictEqual(draw(), expected)).toBe(true);
  state.place.weather.start--;
  expect(isDeepStrictEqual(draw(), expected)).toBe(false);
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("flight follows the engine and draws both shadow passes", () => {
  const { state, expected, draw } = fieldAt(10100);
  if (!state.flight) throw Error("Missing flight");
  expect(isDeepStrictEqual(draw(), expected)).toBe(true);
  state.flight.canLand = !state.flight.canLand;
  expect(isDeepStrictEqual(draw(), expected)).toBe(false);
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("ship interior sway includes loading steps", () => {
  const { state, expected, draw } = fieldAt(5900);
  expect(isDeepStrictEqual(draw(), expected)).toBe(true);
  delete state.place.swayTicks;
  expect(isDeepStrictEqual(draw(), expected)).toBe(false);
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("field camera blends across the feature plane", () => {
  const { state, expected, draw } = fieldAt(4400);
  expect(isDeepStrictEqual(draw(), expected)).toBe(true);
  const leader = state.actors.find((a) => a.id === state.leader);
  if (!leader) throw Error("Missing leader");
  const camera = () => {
    const first = draw().ordered.find((entry) => "config" in entry);
    if (!first || !("config" in first)) throw Error("Missing view");
    return first.config.slice(17, 26);
  };
  const middle = camera();
  leader.z -= 4096;
  expect(camera()).not.toEqual(middle);
  leader.z += 8192;
  expect(camera()).not.toEqual(middle);
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a world-space barrel uses its own palette, tint and projected position",
  () => {
    const { state, expected, draw } = fieldAt(120);
    if (!state?.place.containers?.length) throw Error("Missing field containers");
    expect(isDeepStrictEqual(draw(), expected)).toBe(true);
    for (const item of state.place.containers) item.x += 4096;
    expect(isDeepStrictEqual(draw(), expected)).toBe(false);
    for (const item of state.place.containers) {
      item.x -= 4096;
      item.barrel = false;
    }
    expect(isDeepStrictEqual(draw(), expected)).toBe(false);
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a moving Visit keeps each viewer’s map centred and uses the guest’s monster shadow size",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const program = loadProgram(DQIX_ROM),
        art = new ArtReader(program.rom);
      async function arrive(slot: number) {
        const save = readFileSync(join(DQIX_PARTY_SAVES, `f${slot}.sav`));
        const { id } = accounts.provision(save);
        const hero = accounts.list(id)[0]?.id;
        if (!hero) throw Error("Missing Hero");
        const game = await Game.open(db, program, hero, save);
        for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++) {
          game.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
        }
        return { game, slot, view: new FieldView(program.rom), previous: undefined as Field | undefined };
      }
      const host = await arrive(0),
        guest = await arrive(1);
      const visit = Visit.start(host.game, guest.game);
      const players = [host, guest],
        seats = new Set(players.map((p) => p.slot));
      function advance(first = 0, second = 0) {
        visit.advance([{ buttons: first }, { buttons: second }]);
      }
      for (let i = 0; i < 800; i++) advance();
      const scales = ({ drawing, models }: DisplayGhost) => {
        let root = 0;
        const values = [];
        for (let i = 0; i < drawing.length; i += 1 + ((drawing[i] ?? 0) >>> 8)) {
          if (drawing[i] === MODEL_CONFIG) root = i;
          if (models.get(i)?.record.single) values.push(drawing[root + 52]);
        }
        return values;
      };
      let compared = 0,
        changed = false;
      for (let i = 0; i < 100; i++) {
        const states = players.map((p) => readField(p.game.console, i >> 1, 0, seats));
        advance(i < 35 ? BUTTONS.down : 0, i >= 40 && i < 56 ? BUTTONS.left : 0);
        for (const p of players) {
          const c = p.game.console;
          if (c.fieldStep) continue;
          const state = states[p.slot];
          if (!state) throw Error("Missing Visit field");
          const field = applyField(JSON.parse(JSON.stringify(fieldChange(state, p.previous))), p.previous);
          const pic = p.view.render(field, undefined, p.previous);
          p.previous = field;
          const original = new Decoder(art).decode(new Encoder(program.art).encode(shownBy(c, 1), [], 0));
          const memory = new Memory();
          for (const { address, data, paint } of original.memory) memory.write(address, data, paint);
          if (compared < 2) {
            // The wire keys labels by seat. The renderer looks them up by body.
            const peer = p === host ? guest : host;
            const body = pic.visitors.get(peer.slot);
            if (body === undefined) throw Error("Missing visitor");
            const local = {
              ...original,
              scene: { ...original.scene, visitors: { [peer.slot]: peer.game.hero } },
              field: {
                facts: field,
                step: false,
                language: 1,
                hud: true,
                map: true,
                locked: false,
                fade: 0,
                accepted: 0,
              },
            };
            new FieldPlayback(program.rom).prepare(local, new Memory());
            expect(local.scene.visitors).toEqual({ [body]: peer.game.hero });
          }
          // Host and first visitor have distinct sprite slots on both consoles.
          const words = memory.spriteLists.halves;
          const base = memory.second.half >> 1;
          const at = (p === host ? 88 : 92) * 4 + base;
          const other = (p === host ? 92 : 88) * 4 + base;
          expect(pic.minimap?.image.others).toEqual([
            {
              x: (words[other + 1] ?? 0) - (words[at + 1] ?? 0),
              y: (words[other] ?? 0) - (words[at] ?? 0),
            },
          ]);
          expect(scales(pic)).toEqual(scales(original));
          if (p === guest && !changed) {
            const wrong = structuredClone(field);
            for (const a of wrong.actors) if (a.body.kind === "monster") delete a.body.missingData;
            changed = !isDeepStrictEqual(scales(new FieldView(program.rom).render(wrong)), scales(original));
          }
          compared++;
        }
      }
      let gesturing = 0,
        selector = false,
        zooming = 0,
        rejected = false;
      for (let i = 0; i < 160; i++) {
        const states = players.map((p) => readField(p.game.console, 50 + (i >> 1), 0, seats));
        advance(i < 24 ? BUTTONS.b : i < 37 ? BUTTONS.b | BUTTONS.up : i < 46 ? BUTTONS.b : 0);
        for (const p of players) {
          const c = p.game.console;
          if (c.fieldStep) continue;
          const state = states[p.slot];
          if (!state) throw Error("Missing gesture field");
          const field = applyField(JSON.parse(JSON.stringify(fieldChange(state, p.previous))), p.previous);
          const pic = p.view.render(field, undefined, p.previous);
          p.previous = field;
          if (field.closeup) zooming++;
          if (field.actors.some((a) => a.activity.kind === "gesture")) gesturing++;
          const original = new Decoder(art).decode(new Encoder(program.art).encode(shownBy(c, 1), [], 0));
          const expected = submissions(original).ordered;
          if (field.tricks && !selector) {
            const reference = new Memory(),
              local = new Memory();
            for (const { address, data, paint } of original.memory) reference.write(address, data, paint);
            pic.install(local);
            const overlay = (memory: Memory) => new FlatChip(memory, memory.main).draw().front;
            const wanted = overlay(reference);
            expect(isDeepStrictEqual(overlay(local), wanted)).toBe(true);
            p.view.gestures(local);
            expect(isDeepStrictEqual(overlay(local), wanted)).toBe(false);
            selector = true;
          }
          expect(
            isDeepStrictEqual(submissions(pic).ordered, expected),
            `gesture seat ${p.slot} at ${i}`,
          ).toBe(true);
          if (!rejected && field.closeup) {
            const wrong = structuredClone(field);
            delete wrong.closeup;
            rejected = !isDeepStrictEqual(
              submissions(new FieldView(program.rom).render(wrong)).ordered,
              expected,
            );
          }
        }
      }
      expect(gesturing).toBeGreaterThan(0);
      expect(selector).toBe(true);
      expect(zooming).toBeGreaterThan(0);
      expect(rejected).toBe(true);
      expect(compared).toBe(100);
      expect(changed).toBe(true);
    } finally {
      db.close();
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE || !DQIX_PARTY_SAVES)(
  "field updates stay bounded after thirty minutes of prompt exits and camera reversals",
  () => {
    const program = loadProgram(DQIX_ROM);
    for (const zoom of [false, true]) {
      const c = new Console(program, {
        bootTime: 1760000000,
        save: readFileSync(zoom ? join(DQIX_PARTY_SAVES, "t0.sav") : DQIX_BASE_SAVE),
      });
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 100; i++) c.frame({ buttons: 0 });
      let peak = 0,
        first = 0,
        changes = 0;
      let previous: Field | undefined;
      // Run every frame and measure the update that adds the cue once a second.
      for (let i = 0; i < 30 * 60 * 60; i++) {
        const t = i % 120;
        const buttons = zoom
          ? (i + 1) % 32 < 16
            ? BUTTONS.b
            : 0
          : t < 15
            ? BUTTONS.left
            : t >= 60 && t < 75
              ? BUTTONS.right
              : 0;
        c.frame({ buttons });
        if (i % 60 !== 0) continue;
        const next = readField(c, i >> 1, 0);
        if (!next) throw Error("Missing field");
        const cue = zoom ? next.closeup : next.prompt;
        const old = zoom ? previous?.closeup : previous?.prompt;
        if (!isDeepStrictEqual(cue, old)) changes++;
        if (cue) {
          const last = { ...next, tick: next.tick - 1 };
          delete last.closeup;
          delete last.prompt;
          const size = JSON.stringify(fieldChange(next, last)).length;
          if (i < 3600) first = Math.max(first, size);
          peak = Math.max(peak, size);
        }
        previous = next;
      }
      expect(changes).toBeGreaterThan(800);
      expect(first).toBeGreaterThan(0);
      // Later timestamps have a few more digits, but no additional cues.
      expect(peak).toBeLessThanOrEqual(first + 12);
    }
  },
  120000,
);

test.skipIf(!DQIX_ROM || !process.env.DQIX_QUESTS)(
  "a moving join preserves the preceding camera, prompt and fading follower until the next draw",
  () => {
    const program = loadProgram(DQIX_ROM);
    const c = new Console(program, {
      bootTime,
      language: 1,
      save: readFileSync(join(process.env.DQIX_QUESTS ?? "", "travel/start.sav")),
    });
    for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
    for (const buttons of [...hold(48, 0), ...hold(18, BUTTONS.up)]) c.frame({ buttons });
    const player: Pick<Player, "field" | "visit"> = {};
    const playback = new FieldPlayback(program.rom),
      memory = new Memory();
    const art = new ArtReader(program.rom);
    const native = new Encoder(program.art),
      local = new Encoder(program.art);
    const reference = new Decoder(art),
      client = new Decoder(art);
    for (let frame = 1; frame <= 4; frame++) {
      c.frame({ buttons: 0 });
      const original = reference.decode(native.encode(shownBy(c, frame), [], 0));
      const shown = shownBy(c, frame, {
        dialogue: undefined,
        field: (scene) => fieldFrame({ console: c, frame, skippable: undefined }, player, scene, [], 0),
      });
      const packet = client.decode(local.encode(shown, [], 0));
      if (!packet.field) throw Error("Missing local field");
      if (frame === 1) expect(packet.field.facts.place.displayed?.arriving?.length).toBeGreaterThan(0);
      playback.prepare(packet, memory);
      const expected = submissions(original),
        actual = submissions(packet);
      expect(isDeepStrictEqual(actual.ordered, expected.ordered), `draws ${frame}`).toBe(true);
      expect(isDeepStrictEqual(actual.geometry, expected.geometry), `meshes ${frame}`).toBe(true);
    }
  },
);
