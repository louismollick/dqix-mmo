import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { SoundClock } from "@dqix/sound/clock";
import { Loader } from "@dqix/sound/load";
import type { SoundMessage } from "@dqix/sound/messages";
import { ScorePlayer } from "@dqix/sound/score";
import { area } from "@dqix/world/field/trip";
import { required } from "@dqix/world/records";
import { alone, step } from "@dqix/world/room";
import { importCard } from "@dqix/world/save";
import { BUTTONS, Console, loadProgram } from "../../src/console.ts";
import { Soundtrack } from "../../src/next/music.ts";
import { bootTime } from "../replay.ts";
import { loadRules } from "./strides.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "", DQIX_STORY_TRIAL } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES || !DQIX_STORY_TRIAL);

// The console allocates in round-robin order starting at the title screen.
// The room begins on the field. Compare all references to the allocated
// player within each start, including the final release of the prepared sound.
function start(messages: SoundMessage[]) {
  const first = messages[0];
  if (first?.type !== "prepare") throw Error("Missing prepared sound");
  return messages.map((m) => {
    if (!("player" in m) || m.player !== first.player) throw Error("Changed player during a start");
    return { ...m, player: 0 };
  });
}

compare(
  "town, field and menu use the original ordered starts and gains",
  () => {
    const program = loadProgram(DQIX_ROM);
    const { data, loaded } = loadRules(DQIX_ROM);
    for (const name of ["f0", "t0", "2", "1"]) {
      const save = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
      const c = new Console(program, { bootTime, save });
      let field: SoundMessage[] = [];
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) {
        c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
        const m = c.sound.messages[0];
        if (m?.type === "prepare" && m.archive === "bgm") field = c.sound.messages.slice();
      }
      expect(c.game.party_ready(0)).toBe(1);
      const { hero } = importCard(save);
      const trip = required(loaded.field.open(hero, { seed: 1, hi: 2, lo: 3 }) ?? undefined);
      let room = alone("a", hero.seal(), trip);
      const areaData = area(data, hero.map);
      const presentation = new Soundtrack(data);
      const browser = new ScorePlayer(program.rom);
      const initial = required(presentation.update(required(room.seats[0]), areaData, false, 0));
      const messages = browser.read(initial);
      expect(start(messages)).toEqual(start(field));
      const clock = new SoundClock(new Loader(program.rom, false));
      for (const m of messages) clock.receive(m);
      for (let i = 1; i <= 60; i++) {
        c.frame({ buttons: 0 });
        clock.frame();
        if (i % 2) continue;
        room = step(room, [], Math.round((i * 1000) / 60), loaded.field).room;
        expect(presentation.update(required(room.seats[0]), areaData, false, 0)).toBeUndefined();
      }
      const restored = structuredClone(required(room.seats[0]));
      const fresh = new Soundtrack(data);
      const cue = required(fresh.update(restored, areaData, false, 0));
      const seek = new ScorePlayer(program.rom).read(cue);
      expect(Bun.deepEquals(seek, [{ type: "state", state: clock.state.driver }])).toBeTrue();
      expect(presentation.update(required(room.seats[0]), areaData, false, 0, true)).toEqual(cue);

      for (const buttons of [BUTTONS.x, BUTTONS.right, BUTTONS.a, BUTTONS.b, BUTTONS.b]) {
        for (let i = 1; i <= 40; i++) {
          c.frame({ buttons: i <= 3 ? buttons : 0 });
          if (i === 2 && (buttons === BUTTONS.x || buttons === BUTTONS.a)) {
            const confirmation = buttons === BUTTONS.x ? browser.effect(1) : browser.effect(324, false, true);
            expect(start(confirmation)).toEqual(start(c.sound.messages));
          } else expect(c.sound.messages.length).toBe(0);
        }
      }
    }
  },
  30000,
);
