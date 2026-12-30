import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { SoundClock } from "@dqix/sound/clock";
import { Loader } from "@dqix/sound/load";
import type { SoundMessage } from "@dqix/sound/messages";
import { foldSound, type SceneSound, type Score, ScorePlayer } from "@dqix/sound/score";
import { FRAME_MS } from "@dqix/wire/messages";
import { applyStage, type SceneStage, stageChange } from "@dqix/wire/stage";
import { chapters } from "@dqix/world/chapters";
import { commands } from "@dqix/world/field/archive";
import { area } from "@dqix/world/field/trip";
import { Hero } from "@dqix/world/hero";
import { jingleClock } from "@dqix/world/jingles";
import { music, playing } from "@dqix/world/music";
import { playerId, readOpening, startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { alone, type Seat, step } from "@dqix/world/room";
import { importCard } from "@dqix/world/save";
import { bookRoom, checkIn } from "@dqix/world/services";
import { GameSound } from "../../../client/src/game/game-sound.ts";
import { readGlyphs } from "../../../client/src/render/fonts.ts";
import { BUTTONS, Console, loadProgram } from "../../src/console.ts";
import { loadWorld } from "../../src/next/load.ts";
import { menu } from "../../src/next/menu.ts";
import { Soundtrack } from "../../src/next/music.ts";
import { Talk } from "../../src/next/talk.ts";
import { field, hold } from "../encounter.ts";
import { bootTime, referenceMovie } from "../replay.ts";
import { touch } from "./sound-fight.ts";
import { loadRules } from "./strides.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "", DQIX_STORY_TRIAL } = process.env;
function font(rom: Rom, name: string) {
  return {
    family: "Test",
    weight: 600,
    glyphs: readGlyphs(rom.file(`data/pack_lv5/fi_${name}.bin`), rom.file(`data/pack_lv5/fd_${name}.bin`)),
  };
}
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
    const world = loadWorld(DQIX_ROM, required(DQIX_STORY_TRIAL));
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

      const requests: SoundMessage[] = [];
      const sound = new GameSound(program.rom, (m) => requests.push(...m));
      sound.leaveCreation();
      expect(requests).toEqual([]);
      sound.leaveCreation(initial);
      expect(requests.splice(0)).toEqual([{ type: "stop", player: 0 }]);
      sound.frame(0, initial);
      expect(requests.splice(0)).toEqual(messages);
      const ui = sound.menu(font(program.rom, "s7"), font(program.rom, "me"), () => {});
      ui.receive({
        type: "menuState",
        state: {
          revision: "room",
          language: 1,
          open: false,
          menu: menu(world, hero, required(room.seats[0])),
        },
      });
      for (const buttons of [BUTTONS.x, BUTTONS.right, BUTTONS.a, BUTTONS.b, BUTTONS.b]) {
        for (let i = 1; i <= 40; i++) {
          c.frame({ buttons: i <= 3 ? buttons : 0 });
          ui.buttons.change(i >= 2 && i <= 4 ? buttons : 0);
          ui.input();
          const confirmation = requests.splice(0);
          expect(confirmation).toHaveLength(c.sound.messages.length);
          if (c.sound.messages.length) expect(start(confirmation)).toEqual(start(c.sound.messages));
          else expect(confirmation).toEqual([]);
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
    for (let tick = 1; tick <= 580; tick++) {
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
      if ([444, 464, 500, 580].includes(tick)) {
        const late = new ScorePlayer(program.rom);
        const cue = required(
          new Soundtrack(data).update(
            structuredClone(seat),
            here,
            false,
            444 * 17 + (tick - 444 + 0.1) * FRAME_MS,
          ),
        );
        expect(cue.song?.tick).toBe(tick);
        const seek = late.read(cue, tick);
        for (let i = 0; !seek.length && i < 3; i++) seek.push(...late.advance(tick));
        const restored = required(seek.find((m) => m.type === "state")).state;
        expect({ tick, field: restored.players[0] }).toEqual({ tick, field: heard.state.driver.players[0] });
      }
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

const movie = process.env.DQIX_MOVIE_INPUT;
test.skipIf(!movie || !DQIX_ROM || !DQIX_STORY_TRIAL)(
  "the first opening scene runs the original ambient loop, fade, release and music start in order",
  async () => {
    const { data, loaded } = loadRules(DQIX_ROM);
    const opening = startGame(
      readOpening(data.rom),
      { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
      { id: playerId(1, 2, 3), random: { seed: 13579 }, field: { hi: 11, lo: 123 }, loading: [], seconds: 1 },
    );
    let room = alone("a", opening.hero.seal(), opening.trip);
    const projection = new Soundtrack(data);
    const player = new ScorePlayer(data.rom);
    const here = area(data, opening.hero.map);
    let last: SceneStage | undefined, decoded: SceneStage | undefined;
    const heard = new SoundClock(new Loader(data.rom, false));
    function run(tick: number) {
      if (tick && !(tick % 2)) {
        const show = room.seats[0]?.showing;
        if (show && show.state.message !== null && !show.state.closing && !show.dismiss)
          room = step(
            room,
            [{ kind: "field", hero: "a", action: { kind: "reply", choice: "continue" } }],
            tick * 17,
            loaded.field,
          ).room;
        room = step(room, [], tick * 17, loaded.field).room;
      }
      const seat = required(room.seats[0]);
      const stage = seat.showing?.stage;
      const score: Score = projection.update(seat, here, false, tick * 17) ?? {};
      decoded = applyStage(decoded, stageChange(stage, last), (effect) => {
        score.effects ??= [];
        score.effects.push(effect);
      });
      last = stage;
      const messages = player.read(score, tick, decoded);
      if (tick) heard.frame();
      for (const m of messages) heard.receive(m);
      // Reconstruct from the serialized stage with no prior updates, both
      // while the ambient loop is running and partway through its fade.
      if ([1200, 2640].includes(tick)) {
        const seatCopy = structuredClone(seat);
        const first = required(new Soundtrack(data).update(seatCopy, here, false, tick * 17));
        const late = new ScorePlayer(data.rom);
        const seek = late.read(first, tick, seatCopy.showing?.stage);
        for (let i = 0; !seek.length && i < 12; i++) seek.push(...late.advance(tick));
        const restored = seek.find((m) => m.type === "state")?.state;
        expect({ tick, players: restored?.players }).toEqual({ tick, players: heard.state.driver.players });
        expect(Bun.deepEquals(restored, heard.state.driver)).toBeTrue();
        if (tick === 1200) {
          const skipped = step(
            structuredClone(room),
            [{ kind: "field", hero: "a", action: { kind: "skip", stage: "before" } }],
            tick * 17,
            loaded.field,
          ).room;
          expect(skipped.fights[0]).toBeDefined();
          const after = required(skipped.seats[0]);
          const score = required(new Soundtrack(data).update(after, here, false, tick * 17));
          applyStage(decoded, stageChange(after.showing?.stage, last), (e) => {
            score.effects ??= [];
            score.effects.push(e);
          });
          const clock = new SoundClock(new Loader(data.rom, false));
          for (const m of [...seek, ...late.read(score, tick)]) clock.receive(m);
          for (let i = 1; i <= 1200; i++) {
            clock.frame();
            for (const m of late.advance(tick + i)) clock.receive(m);
          }
          expect(clock.playing & ~3).toBe(0);
        }
      }
      return messages;
    }
    const original = new Console(loadProgram(DQIX_ROM), { bootTime, language: 1 });
    let tick = 0,
      requests = 0,
      frame = 0,
      loadedAt = 0,
      preload = -1,
      origin = -1;
    const ids = new Map<number, number>();
    for await (const input of referenceMovie(required(movie))) {
      original.frame(input);
      frame++;
      const reference = original.sound.messages;
      const first = reference[0];
      if (preload < 0) {
        if (first?.type !== "prepare" || first.archive !== "bgm" || reference.at(-1)?.type !== "stop")
          continue;
        for (; tick < 30; tick++) {
          const messages = run(tick);
          if (!messages.length) continue;
          expect(start(messages)).toEqual(start(reference));
          preload = tick;
          loadedAt = frame;
          requests += messages.length;
          break;
        }
        expect(preload).toBeGreaterThan(0);
        continue;
      }
      // Silent preload happens on a two-tick world boundary. Allow the
      // intervening half-step only here. From the first audible request
      // on, compare every tick, including silence, with no further alignment.
      if (origin < 0 && !first) continue;
      let messages = run(++tick);
      if (origin < 0) {
        while (!messages.length && tick - preload < 16) messages = run(++tick);
        expect(Math.abs(frame - loadedAt - (tick - preload))).toBeLessThanOrEqual(1);
        origin = tick;
      }
      if (first?.type === "prepare" && messages[0]?.type === "prepare")
        ids.set(first.player, messages[0].player);
      const expected = reference.map((m) =>
        "player" in m ? { ...m, player: required(ids.get(m.player)) } : m,
      );
      expect({ tick, messages }).toEqual({ tick, messages: expected });
      requests += messages.length;
      if (first?.type === "prepare" && first.archive === "se_norm" && first.sequence === 0) break;
      if (tick - origin > 5000) throw Error("Missing music");
    }
    expect(requests).toBeGreaterThan(40);
    expect(tick - origin).toBeGreaterThan(2000);
    // The final script update releases its extra set and drops the stage
    // together. The live listener gets the release, a new one does not.
    let releases = 0;
    for (let i = 0; room.seats[0]?.showing && i < 3000; i++) {
      const messages = run(++tick);
      releases = messages.filter((m) => m.type === "unload" && m.archive === "se_norm").length;
    }
    const after = required(room.seats[0]);
    expect(after.showing).toBeUndefined();
    expect(releases).toBe(2);
    expect(projection.update(after, here, false, tick * 17, true)?.effects).toBeUndefined();
  },
  30000,
);

compare(
  "the film stream comes from the listener archive and starts on both original channels",
  () => {
    const program = loadProgram(DQIX_ROM);
    const list = required(unfold(program.rom.file("data/movie/movielist.bin"))[0]?.()[0]);
    const films = [...commands(list)];
    for (const id of [4, 8]) {
      const c = new Console(program, { bootTime: 1760000000, language: 1 });
      const request = 0x020f33d8 + 0x63d6;
      for (let i = 0; i < 2000; i++) {
        c.frame({ buttons: 0 });
        if (c.memory[request] === 1) c.memory[request] = id;
        if (c.sound.messages.some((m) => m.type === "stream")) break;
      }
      const stream = required(films.find((entry) => entry.op === 100 && entry.number(0) === id)).number(5);
      const player = new ScorePlayer(program.rom);
      expect(player.read({ effects: [{ stream, elapsed: 0 }] })).toEqual(c.sound.messages);
      const position = player.read({ effects: [{ stream, elapsed: 90 }] }).filter((m) => m.type === "stream");
      expect(position.length).toBe(2);
      const native = required(c.sound.messages.find((m) => m.type === "stream"));
      expect(position[0]?.at).toBe(Math.floor((90 * 280095) / native.timer));
      expect(position[0]?.at).toBe(position[1]?.at);
      const stopped: SoundMessage[] = [];
      applyStage({ tick: 45, sound: { stream: { id: stream, tick: 0 } } }, null, (e) =>
        stopped.push(...player.read({ effects: [e] })),
      );
      expect(stopped.some((m) => m.type === "stopChannels")).toBeTrue();
      expect(stopped.some((m) => m.type === "unlock")).toBeTrue();
    }
  },
  30000,
);

const quests = process.env.DQIX_QUESTS;
test.skipIf(!quests || !DQIX_ROM || !DQIX_STORY_TRIAL)(
  "a walk into an ordinary fight pauses the field and starts battle music on contact",
  () => {
    const program = loadProgram(DQIX_ROM);
    const { data, loaded } = loadRules(DQIX_ROM);
    const save = readFileSync(join(required(quests), "battle-item", "start.sav"));
    const c = field(program, save);
    hold(c, 60);
    const { hero } = importCard(save);
    const trip = required(loaded.field.open(hero, { seed: 1, hi: 2, lo: 3 }) ?? undefined);
    let seat = required(alone("a", hero.seal(), trip).seats[0]);
    const here = area(data, hero.map);
    const projection = new Soundtrack(data);
    const player = new ScorePlayer(program.rom);
    const clock = new SoundClock(new Loader(program.rom, false));
    const read = (now: number) => {
      const cue = required(projection.update(seat, here, false, now));
      const messages = player.read(cue);
      for (const m of messages) clock.receive(m);
      return messages;
    };
    read(0);
    const fieldPlayer = c.view.getUint8(c.view.getUint32(0x02109bf4 + 0xbc, true) + 0x3c);
    let ticks = 0;
    for (; ticks < 750; ticks++) {
      hold(c, 1, BUTTONS.up | BUTTONS.right);
      if (c.sound.messages.length) break;
      clock.frame();
      if (ticks % 2 && ticks > 1)
        seat = required(step({ seats: [seat], fights: [] }, [], ticks * 17, loaded.field).room.seats[0]);
    }
    expect(ticks).toBeGreaterThan(0);
    expect(ticks).toBeLessThan(750);
    const battle = c.sound.messages.find((m) => m.type === "prepare");
    expect(battle?.archive).toEqual("bgm");
    const reference = c.sound.messages.map((m) =>
      "player" in m
        ? { ...m, player: m.player === fieldPlayer ? 0 : m.player === battle?.player ? 1 : -1 }
        : m,
    );
    const contact = touch({ seats: [seat], fights: [] }, data, loaded.field);
    expect(contact.fights[0]).toBeDefined();
    seat = required(contact.seats[0]);
    expect(read(1000)).toEqual(reference);
    const fresh = new Soundtrack(data);
    const cue = required(fresh.update(structuredClone(seat), here, false, 2000));
    const elapsed = required(cue.song).tick - required(seat.music).tick;
    expect(elapsed).toBe(59);
    for (let i = 0; i < elapsed; i++) clock.frame();
    const reconnect = new ScorePlayer(program.rom);
    const seek = reconnect.read(cue);
    if (!seek.length) seek.push(...reconnect.advance(0));
    expect(Bun.deepEquals(seek, [{ type: "state", state: clock.state.driver }])).toBeTrue();
  },
  30000,
);

const cartridge = process.env.DQIX_CARTRIDGE;
for (const until of ["day", "night"] as const)
  test.skipIf(!cartridge || !DQIX_ROM || !DQIX_STORY_TRIAL)(
    `inn speech and each request from blackout to waking at ${until} match the original`,
    () => {
      const program = loadProgram(DQIX_ROM);
      const { data, loaded } = loadRules(DQIX_ROM);
      const dir = join(required(cartridge), "field/inn");
      const save = readFileSync(join(dir, "input.sav"));
      const c = field(program, save);
      c.view.setBigUint64(0x02108ddc, 2n, true);
      const { hero } = importCard(save);
      const trip = required(loaded.field.open(hero, { seed: 1, hi: 2, lo: 3 }) ?? undefined);
      trip.scene = { type: "service", name: "inn", args: [1] };
      let room = alone("a", hero.seal(), trip);
      const seat = required(room.seats[0]);
      const here = area(data, hero.map);
      const projection = new Soundtrack(data);
      const player = new ScorePlayer(program.rom);
      player.read(required(projection.update(seat, here, false, 0)));
      const speech: SoundMessage[] = [];
      const sound = new GameSound(program.rom, (m) => speech.push(...m));
      sound.frame(0, required(new Soundtrack(data).update(seat, here, false, 0)));
      speech.length = 0;
      const dialogue = sound.dialogue(
        font(program.rom, "me"),
        [],
        () => {},
        () => {},
      );
      const talk = new Talk(loadWorld(DQIX_ROM, required(DQIX_STORY_TRIAL)), 1);
      const idle = structuredClone(seat);
      required(idle.trip ?? undefined).scene = { type: "field" };
      talk.show(hero, idle, here, 1, 0);
      const offer = required(talk.show(hero, seat, here, 1, 1));
      expect(offer.limit).toBeGreaterThan(12);
      dialogue.show(offer, 1, 0);
      const stay = bookRoom(hero, data.cycle, 1, until);
      if (stay.kind !== "sleep") throw Error("No booking");
      seat.serviceWait = checkIn(stay);
      seat.music = music(data, seat, false, false, 0, false);
      let muted = structuredClone(room);
      let first = -1,
        fade = -1,
        slept = -1,
        woke = -1;
      const ids = new Map<number, number>();
      ids.set(c.view.getUint8(c.view.getUint32(0x02109bf4 + 0xbc, true) + 0x3c), 0);
      const controls = readFileSync(join(dir, "controls"), "utf8").trim().split("\n");
      for (const [tick, input] of controls.entries()) {
        // Same choice as the cartridge inn route, with the alternate row
        // selected for the second run.
        c.frame({
          buttons: until === "night" && tick >= 420 && tick < 424 ? BUTTONS.down : Number.parseInt(input, 10),
        });
        const messages = c.sound.messages;
        const prepared = messages.find((m) => m.type === "prepare");
        if (first < 0 && prepared?.archive === "se_norm" && prepared.offset === 410) first = tick;
        if (first >= 0 && tick - first < Math.min(36, offer.limit - 4)) {
          const expected = messages.map((m) => ("player" in m ? { ...m, player: 15 } : m));
          dialogue.tick((tick - first + 4.1) * FRAME_MS);
          expect(speech.splice(0)).toEqual(expected);
        }
        if (fade < 0 && messages[0]?.type === "player" && messages[0].parameter === "fade") fade = tick;
        if (fade < 0) continue;
        const elapsed = tick - fade;
        if (elapsed && elapsed % 2 === 0) {
          room = step(room, [], elapsed * 17, loaded.field).room;
          muted = step(muted, [], elapsed * 17, loaded.field).room;
        }
        const current = required(room.seats[0]);
        const cue = projection.update(current, here, false, elapsed * 17);
        const actual = cue ? player.read(cue, elapsed) : player.advance(elapsed);
        if (prepared?.archive === "bgm") {
          if (slept < 0) slept = elapsed;
          else woke = elapsed;
          ids.set(prepared.player, woke < 0 ? 1 : 0);
        }
        const expected = messages.map((m) =>
          "player" in m ? { ...m, player: required(ids.get(m.player)) } : m,
        );
        expect({ elapsed, actual }).toEqual({ elapsed, actual: expected });
        if (!current.serviceWait) break;
      }
      expect(first).toBeGreaterThan(0);
      expect(fade).toBeGreaterThan(first);
      expect(slept).toBeGreaterThan(0);
      expect(woke - slept).toBeGreaterThan(180);
      expect(Bun.deepEquals(muted, room)).toBeTrue();
      expect(room.seats[0]?.serviceWait).toBeUndefined();
    },
    30000,
  );

test.skipIf(!cartridge || !DQIX_ROM || !DQIX_STORY_TRIAL)(
  "a pair of door leaves survives the change of map and plays a single entry step",
  () => {
    const program = loadProgram(DQIX_ROM);
    const { data, loaded } = loadRules(DQIX_ROM);
    const dir = join(required(cartridge), "field/stairs");
    const save = readFileSync(join(dir, "input.sav"));
    const c = field(program, save);
    c.view.setBigUint64(0x02108ddc, 2n, true);
    const { hero } = importCard(save);
    const trip = required(loaded.field.open(hero, { seed: 1, hi: 2, lo: 3 }) ?? undefined);
    const here = area(data, hero.map);
    const projection = new Soundtrack(data);
    const player = new ScorePlayer(program.rom);
    const room = alone("a", hero.seal(), trip);
    const seat = required(room.seats[0]);
    player.read(required(projection.update(seat, here, false, 0)));
    const door = required(here.layout.features.find((f) => f.data.type === "door" && f.data.destination));
    Object.assign(trip.leader, door.center, { yaw: (door.facing + 12868) % 25736 });
    trip.promptDelay = 0;
    seat.examine = true;
    const after = required(step(room, [], 33, loaded.field).room.seats[0]);
    expect(after.map).not.toBe(here.id);
    const destination = area(data, after.map);
    const cue = required(projection.update(after, destination, false, 33));
    expect(cue.effects).toHaveLength(2);
    expect(projection.update(after, destination, false, 33, true)?.effects).toBeUndefined();
    const controls = readFileSync(join(dir, "controls"), "utf8").trim().split("\n");
    let origin = -1,
      requests = 0;
    const ids = new Map<number, number>();
    for (const [frame, input] of controls.entries()) {
      c.frame({ buttons: Number.parseInt(input, 10) });
      if (origin < 0 && !c.sound.messages.length) continue;
      if (origin < 0) origin = frame;
      const tick = frame - origin;
      const messages = tick ? player.advance(tick) : player.read(cue);
      const reference = c.sound.messages.map((m) => {
        if (!("player" in m)) return m;
        if (m.type === "prepare") ids.set(m.player, 2 + ids.size);
        return { ...m, player: required(ids.get(m.player)) };
      });
      expect({ tick, messages }).toEqual({ tick, messages: reference });
      requests += messages.length;
      if (tick === 60) break;
    }
    expect(requests).toBeGreaterThan(10);
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL)(
  "watched opening jingles retain the live sequence and remaining wait on a new listener",
  () => {
    const { data, loaded, lib } = loadRules(DQIX_ROM);
    const { hero, trip } = startGame(
      readOpening(data.rom),
      { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
      { id: playerId(1, 2, 3), random: { seed: 13579 }, field: { hi: 11, lo: 123 }, loading: [], seconds: 1 },
    );
    // The watched route through the first Quick Save has one jingle.
    const id = 21507;
    trip.scene = { type: "event", id };
    const seat = required(alone("a", hero.seal(), trip).seats[0]);
    const here = area(data, hero.map);
    const controls = required(loaded.field.desks).script(here, seat, { size: 1, visiting: false }).controls;
    const script = chapters(data.rom, 1, controls, data.cycle);
    const length = jingleClock(data.rom);
    let sampled = 0;
    const live = new Soundtrack(data);
    let start: Score | undefined;
    for (let i = 0; i < 600; i++) {
      if (seat.showing?.page) seat.showing.dismiss = true;
      const showing = script.play(
        id,
        seat.showing,
        hero,
        lib.hero,
        "solo",
        trip,
        !!seat.music && playing(seat.music),
      );
      seat.showing = showing;
      seat.music = music(data, seat, false, false, 33 * i, true);
      const schedule = live.update(seat, here, false, 33 * i);
      if (schedule?.song?.kind === "jingle") start = schedule;
      const remaining = showing.state.jingleTicks;
      if (!remaining || ![110, 80, 40, 5].includes(remaining)) continue;
      const original = required(start?.song);
      expect(original.id).toBe(67);
      const elapsed = seat.music.tick - original.from;
      expect(length(original.id, false) - elapsed / 2).toBe(remaining);
      for (const mode of ["occupied", "muted", "stopped", "prepared"] as const) {
        const copy = structuredClone(seat);
        const saved = required(copy.music);
        saved.song = 1;
        saved.scene = mode === "stopped" ? { stopped: true } : mode === "prepared" ? { prepared: true } : {};
        if (mode === "muted") copy.slot[0x2ce0] = 1;
        const listener = new Soundtrack(data);
        const first = required(listener.update(copy, here, false, i * 33));
        const cue = required(listener.update(copy, here, false, i * 33, true));
        expect(cue).toEqual(first);
        const song = required(cue.song);
        expect(song).toEqual({
          ...original,
          tick: saved.tick,
          ...(mode === "muted" && { level: data.volume(1, false) }),
        });
        expect(required(copy.showing).state.jingleTicks).toBe(remaining);
        const late = new ScorePlayer(data.rom);
        const updates = late.read(cue, 0, copy.showing?.stage);
        for (let n = 0; !updates.length && n < 8; n++) updates.push(...late.advance(0));
        const state = required(updates.find((m) => m.type === "state")).state;
        const driver = new SoundClock(new Loader(data.rom, false));
        driver.receive({ type: "state", state });
        expect(driver.playing & 2).toBe(2);
        let left = 0;
        while (driver.playing & 2 && left < 200) {
          driver.frame();
          driver.frame();
          left++;
        }
        expect({ mode, left }).toEqual({ mode, left: remaining });
        sampled++;
      }
    }
    expect(sampled).toBe(16);
  },
);

compare("attaching to a paused or resumed chapter retains the field sequence position", () => {
  const { data } = loadRules(DQIX_ROM);
  const player = new ScorePlayer(data.rom);
  const heard = new SoundClock(new Loader(data.rom, false));
  const song = { kind: "field" as const, id: 1, tick: 2, from: 2, level: 95, effects: 127 };
  let sound: SceneSound | undefined;
  for (let tick = 0; tick < 200; tick++) {
    if (tick) heard.frame();
    if (tick % 2 || tick < 2) continue;
    const frame = tick / 2 - 1;
    const score: Score = tick === 2 ? { song } : {};
    if ([34, 38, 118, 148].includes(tick))
      sound = foldSound(sound, { command: 735, args: [Number(tick === 38 || tick === 148)] }, frame, (e) => {
        score.effects ??= [];
        score.effects.push(e);
      });
    for (const m of player.read(score, tick)) heard.receive(m);
    if (!sound || ![36, 76, 132, 148, 166].includes(tick)) continue;
    const late = new ScorePlayer(data.rom);
    const restored = required(
      late
        .read({ attach: true, song: { ...song, tick } }, tick, { tick: frame, sound: structuredClone(sound) })
        .find((m) => m.type === "state"),
    ).state;
    expect({ tick, player: restored.players[0] }).toEqual({ tick, player: heard.state.driver.players[0] });
    expect(restored.tracks).toEqual(heard.state.driver.tracks);
  }
});
