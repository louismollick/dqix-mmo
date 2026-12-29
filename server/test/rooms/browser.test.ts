import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { validField } from "@dqix/wire/field";
import { importCard } from "@dqix/world/save";
import { BUTTONS, Console, loadProgram } from "../../src/console.ts";
import { readField } from "../../src/field-view.ts";
import { FieldProjection, vitals } from "../../src/next/field.ts";
import { loadWorld } from "../../src/next/load.ts";
import { readVitals } from "../../src/vitals.ts";

const { DQIX_ROM = "", DQIX_STORY_TRIAL = "", DQIX_PARTY_SAVES = "", DQIX_BASE_SAVE = "" } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_PARTY_SAVES || !DQIX_BASE_SAVE);

compare(
  "the browser receives the same initial party, map and visible scenery from a saved room",
  () => {
    const program = loadProgram(DQIX_ROM);
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const projection = new FieldProjection(world.places);
    for (const name of ["t0", "f0", "2", "base"]) {
      const save = readFileSync(name === "base" ? DQIX_BASE_SAVE : join(DQIX_PARTY_SAVES, `${name}.sav`));
      const c = new Console(program, { bootTime: 1760000000, save });
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
      const old = readField(c, 0, 0);
      const { hero } = importCard(save);
      const trip = world.room.field.open(hero, { seed: 1, hi: 2, lo: 3 });
      if (!old || !trip) throw Error("Missing field");
      const facts = projection.project(hero, trip, 0, true);
      expect(validField(facts)).toBe(true);
      // Compare booleans so failures never dump names or the contents of a save.
      expect(Bun.deepEquals(vitals(hero), readVitals(c)?.members)).toBe(true);
      expect(
        Bun.deepEquals(
          facts.actors.find((a) => a.id === facts.leader)?.body,
          old.actors.find((a) => a.id === old.leader)?.body,
        ),
      ).toBe(true);
      expect(
        facts.place.id === old.place.id &&
          facts.place.map === old.place.map &&
          facts.place.sky === old.place.sky,
      ).toBe(true);
      const transforms = (f: typeof facts) => f.place.props.map(({ alpha: _, ...p }) => p);
      expect(Bun.deepEquals(transforms(facts), transforms(old))).toBe(true);
      expect(facts.steering === old.steering && facts.place.shadowAlpha === old.place.shadowAlpha).toBe(true);
    }
  },
  30000,
);
