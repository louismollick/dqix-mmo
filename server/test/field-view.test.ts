import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { isDeepStrictEqual } from "node:util";
import { ArtReader } from "@dqix/wire/art";
import { MODEL_CONFIG, NPC_PIECE } from "@dqix/wire/commands";
import type { Field } from "@dqix/wire/field";
import { BITS, formatOf, heightOf, PALETTES, widthOf } from "@dqix/wire/ghost";
import { drawingRange } from "@dqix/wire/model/drawing";
import { Decoder, type DisplayGhost, Encoder } from "@dqix/wire/stream";
import { textureBytes } from "@dqix/wire/textures";
import { FieldView } from "../../client/src/game/field-view.ts";
import { BUTTONS, Console, loadProgram } from "../src/console.ts";
import { fieldGhosts, readField } from "../src/field-view.ts";
import { shownBy } from "../src/picture.ts";
import { meshes } from "./drawn-meshes.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "", DQIX_PARTY_SAVES = "" } = process.env;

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

function outfit(pic: DisplayGhost, [from, to]: [number, number]) {
  // Shadows are separate single-mesh instances, outside the outfit.
  const shadow = Array.from(pic.models).find(([i, m]) => i >= from && i < to && m.record.single);
  return meshes({ ...drawingRange(pic, from, shadow?.[0] ?? to), textures: pic.textures });
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE || !DQIX_PARTY_SAVES)(
  "local field camera, lights, clothing and action match the next displayed step",
  () => {
    const program = loadProgram(DQIX_ROM),
      art = new ArtReader(program.rom);
    const scene = new FieldView(program.rom);
    for (const name of ["base", "2", "f0", "t0"]) {
      const c = new Console(program, {
        bootTime: 1760000000,
        save: readFileSync(name === "base" ? DQIX_BASE_SAVE : join(DQIX_PARTY_SAVES, `${name}.sav`)),
      });
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
      let previous: Field | undefined;
      for (let tick = 0; tick <= 20; tick++) {
        const state = readField(c, tick, 0);
        if (!state) throw Error(`Missing view for ${name} at ${tick}`);
        c.frame({ buttons: BUTTONS.left });
        if (tick === 0 || tick === 20) {
          const original = new Decoder(art).decode(new Encoder(program.art).encode(shownBy(c, 1), [], 0));
          if (!original.scene.hero) throw Error("Missing original Hero");
          const expected = outfit(original, original.scene.hero);
          const matches = (value: Field) => {
            const pic = scene.render(structuredClone(value), undefined, previous);
            return isDeepStrictEqual(outfit(pic, pic.hero), expected);
          };
          expect(expected.length).toBeGreaterThan(0);
          expect(matches(state), `${name} at step ${tick}`).toBe(true);
          if (name === "base" && !tick) {
            const swapped = structuredClone(state);
            const [a, b] = swapped.actors.filter((a) => a.body.kind === "npc");
            if (!a || !b) throw Error("Need two actors");
            const reference = sprites(original);
            expect(sprites(scene.render(state))).toEqual(reference);
            [a.body, b.body] = [b.body, a.body];
            expect(sprites(scene.render(swapped))).not.toEqual(reference);
          }
          const shifted = structuredClone(state);
          for (const actor of shifted.actors) actor.activity.start -= 2;
          expect(matches(shifted)).toBe(false);
        }
        previous = state;
        c.frame({ buttons: BUTTONS.left });
      }
    }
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
    const scene = new FieldView(program.rom).render({ ...state, actors: [...state.actors, ...second] });
    for (const a of second) expect(scene.roots.has(a.id)).toBe(true);
    other.memory[0x02109da4] = 0;
    expect(fieldGhosts(viewer, state, candidates)).toEqual([]);
  },
  15000,
);
