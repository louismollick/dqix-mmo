import { expect, test } from "bun:test";
import { filmHeader, filmUntil } from "@dqix/rom/film";
import { latin1 } from "@dqix/rom/rom";
import { ArtReader } from "@dqix/wire/art";
import type { Movie } from "@dqix/wire/picture";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { BUTTONS, Console, type Language, loadProgram } from "../src/console.ts";
import { shownBy } from "../src/picture.ts";

const { DQIX_ROM = "" } = process.env;
const request = 0x020f33d8 + 0x63d6;

// Independent reference. The live server no longer reads these positions or letters.
function original({ memory, game, view }: Console): Movie | null {
  const at = game.gMovie.value;
  const text = (offset: number) => latin1(memory.subarray(at + offset, memory.indexOf(0, at + offset)));
  const upper = text(0),
    lower = text(80);
  if (!upper && !lower) return null;
  return {
    upper,
    lower,
    frame: view.getInt32(at + 160, true),
    subtitle: {
      text: text(172),
      visible: view.getInt32(at + 168, true),
      isLower: !!view.getInt32(at + 164, true),
    },
  };
}

test.skipIf(!DQIX_ROM)(
  "a single movie start drives both screens, line breaks, reveal and completion in every language",
  () => {
    const p = loadProgram(DQIX_ROM);
    const languages: Language[] = [1, 2, 3, 4, 5];
    for (const language of languages) {
      for (const id of [4, 8]) {
        const c = new Console(p, { bootTime: 1760000000, language });
        const encoder = new Encoder(p.art),
          decoder = new Decoder(new ArtReader(p.rom));
        let end = 0,
          lines = 0,
          ended = false;
        for (let frame = 1; frame <= 15000; frame++) {
          c.frame({ buttons: 0 });
          if (!end && c.memory[request] === 1) c.memory[request] = id;
          const before = original(c);
          if (!before && !end) continue;
          const shown = shownBy(c, frame);
          const cues = c.sound.publish(frame, c.view);
          const packet = encoder.encode(shown, cues, 0);
          const { movie, sound } = decoder.decode(packet);
          if (!Bun.deepEquals(sound, c.sound.messages)) throw Error("Different movie sound requests");
          if (!Bun.deepEquals(movie, before)) throw Error(`Movie ${id}, language ${language}, tick ${frame}`);
          if (!before) {
            expect(end).toBe(frame);
            ended = true;
            break;
          }
          if (!end) {
            if (!shown.movie) throw Error("No movie start");
            end = filmUntil(filmHeader(p.rom, before.upper || before.lower), shown.movie);
            expect(shown.movie.from).toBe(frame);
          } else if (Buffer.from(packet).includes('"movie":')) throw Error("Repeated movie cue");
          if (before.subtitle.text && !before.subtitle.visible) lines++;
        }
        expect(ended).toBe(true);
        expect(lines).toBe(id === 4 ? 5 : 23);
      }
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM)(
  "a reconnect seeks into a subtitle, skips delayed frames and clears it on Start",
  () => {
    const p = loadProgram(DQIX_ROM);
    const c = new Console(p, { bootTime: 1760000000, language: 1 });
    for (let frame = 1; frame <= 2000; frame++) {
      c.frame({ buttons: 0 });
      if (c.memory[request] === 1) c.memory[request] = 8;
      if (original(c)?.subtitle.visible !== 4) continue;

      const restored = c.copy();
      const encoder = new Encoder(p.art);
      const decoder = new Decoder(new ArtReader(p.rom));
      for (let i = 0; i <= 30; i++) {
        if (i) {
          const buttons = i === 30 ? BUTTONS.start : 0;
          restored.frame({ buttons });
          c.frame({ buttons });
        }
        if (i > 2 && i < 21) continue;
        const seek = i === 0 || i === 21;
        const cues = restored.sound.publish(frame + i, restored.view, seek);
        const packet = encoder.encode(shownBy(restored, frame + i), cues, 0);
        const update = decoder.decode(packet);
        expect(update.movie).toEqual(original(c));
        if (seek) {
          const first = update.sound[0];
          if (first?.type !== "state") throw Error("Missing stream seek");
          const streams = c.sound.state.driver.channels.filter(
            (note) => note.isPlaying && note.sound.type === "stream",
          );
          expect(streams).toHaveLength(2);
          expect(first.state.channels.filter((note) => note.isPlaying)).toEqual(streams);
        } else expect(update.sound).toEqual(c.sound.messages);
      }
      expect(original(restored)).toBeNull();
      return;
    }
    throw new Error("Missing first subtitle");
  },
);
