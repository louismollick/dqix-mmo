import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { SoundClock } from "@dqix/sound/clock";
import { Loader } from "@dqix/sound/load";
import type { SoundMessage } from "@dqix/sound/messages";
import { ScorePlayer } from "@dqix/sound/score";
import { area } from "@dqix/world/field/trip";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { alone, type Seat, step } from "@dqix/world/room";
import { importCard } from "@dqix/world/save";
import { BUTTONS, Console, loadProgram } from "../../src/console.ts";
import { Soundtrack } from "../../src/next/music.ts";
import { field, hold } from "../encounter.ts";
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

compare(
  "a queued prayer matches the original fade, pause, jingle and resume on every tick",
  () => {
    const program = loadProgram(DQIX_ROM);
    const { data, loaded } = loadRules(DQIX_ROM);
    const save = readFileSync(join(DQIX_PARTY_SAVES, "f0.sav"));
    const c = field(program, save);
    hold(c, 60);
    // Start at the original QueueJingle boundary, independent of the menu
    // used to reach it. The reference owns every request after this point.
    const manager = 0x02109bf4;
    const fieldPlayer = c.view.getUint8(c.view.getUint32(manager + 0xbc, true) + 0x3c);
    c.view.setInt16(manager + 0xce, 59, true);
    c.view.setUint8(manager + 0xc9, 1);
    let jinglePlayer = -1;

    const { hero } = importCard(save);
    const trip = required(loaded.field.open(hero, { seed: 1, hi: 2, lo: 3 }) ?? undefined);
    const here = area(data, hero.map);
    trip.scene = { type: "service", name: "church", args: [] };
    hero.gold = 125;
    hero.party(0).status.set(1);
    const initial = alone("a", hero.seal(), trip);
    const projection = new Soundtrack(data);
    const player = new ScorePlayer(program.rom);
    const heard = new SoundClock(new Loader(program.rom, false));
    const read = (seat: Seat, tick: number) => {
      const score = projection.update(seat, here, false, 0);
      const messages = score ? player.read(score, tick) : player.advance(tick);
      for (const m of messages) heard.receive(m);
      return messages;
    };
    read(required(initial.seats[0]), 0);
    let room = step(
      initial,
      [
        {
          kind: "field",
          hero: "a",
          action: { kind: "prayer", treatment: "purify", member: required(hero.order[0]) },
        },
      ],
      0,
      loaded.field,
    ).room;
    let muted = structuredClone(room);
    expect(read(required(room.seats[0]), 0)).toEqual([]);
    let requests = 0;
    for (let tick = 1; tick <= 504; tick++) {
      c.frame({ buttons: 0 });
      heard.frame();
      if (tick % 2 === 0 && room.seats[0]?.serviceWait) {
        room = step(room, [], tick * 17, loaded.field).room;
        muted = step(muted, [], tick * 17, loaded.field).room;
      }
      const seat = required(room.seats[0]);
      const messages = read(seat, tick);
      const reference = c.sound.messages.map((m) => {
        if (!("player" in m)) return m;
        if (m.type === "prepare") jinglePlayer = m.player;
        return { ...m, player: m.player === fieldPlayer ? 0 : m.player === jinglePlayer ? 1 : -1 };
      });
      expect({ tick, messages }).toEqual({ tick, messages: reference });
      requests += messages.length;
      expect(!!seat.serviceWait).toBe(tick < 444);
      if ([20, 104, 354].includes(tick)) {
        const late = new ScorePlayer(program.rom);
        const cue = required(new Soundtrack(data).update(structuredClone(seat), here, false, 0));
        const seek = late.read(cue, tick);
        if (!seek.length) seek.push(...late.advance(tick));
        expect(Bun.deepEquals(seek, [{ type: "state", state: heard.state.driver }])).toBeTrue();
      }
    }
    expect(requests).toBeGreaterThan(55);
    expect(Hero.read(required(room.seats[0]).slot).party(0).status.has(1)).toBeFalse();
    expect(Bun.deepEquals(muted, room)).toBeTrue();
  },
  30000,
);
