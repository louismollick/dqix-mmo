import { expect, test } from "bun:test";
import { join } from "node:path";
import { Movies } from "@dqix/wire/movies";
import { Console, type Language, loadProgram } from "../src/console.ts";
import { shownBy } from "../src/picture.ts";

const { DQIX_ROM = "" } = process.env;

test.skipIf(!DQIX_ROM)(
  "both subtitled movies resolve from local numeric cues in every language",
  () => {
    const p = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
    const server = new Movies(p.rom);
    const client = new Movies(p.rom);
    const languages: Language[] = [1, 2, 3, 4, 5];
    for (const language of languages) {
      for (const id of [4, 8]) {
        const c = new Console(p, { bootTime: 1760000000, language });
        let previous = "";
        let count = 0;
        for (let frame = 0; frame < 15000; frame++) {
          c.frame({ buttons: 0 });
          // Substitute the request before the title opens its movie player.
          const request = 0x020f33d8 + 0x63d6;
          if (!count && c.memory[request] === 1) c.memory[request] = id;
          const movie = shownBy(c, frame).movie;
          if (!movie) {
            if (count) break;
            continue;
          }
          const { text } = movie.subtitle;
          if (previous === text) continue;
          previous = text;
          if (!text) continue;
          count++;
          const cue = server.cue(movie);
          expect(cue.subtitle.line).toBeGreaterThan(0);
          expect(cue.subtitle).not.toHaveProperty("text");
          expect(client.resolve(cue)).toEqual(movie);
          expect(() =>
            server.cue({ ...movie, subtitle: { ...movie.subtitle, text: "unknown cue" } }),
          ).toThrow();
        }
        expect(count).toBe(id === 4 ? 5 : 23);
      }
    }
  },
  15000,
);
