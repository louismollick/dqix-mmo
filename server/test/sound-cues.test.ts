import { describe, expect, test } from "bun:test";
import { SoundClock } from "@dqix/sound/clock";
import { type AudioCue, cursor, Playback } from "@dqix/sound/cues";
import { Loader } from "@dqix/sound/load";
import type { SoundMessage } from "@dqix/sound/messages";
import { Mixer } from "@dqix/sound/mixer";
import { Console, loadProgram } from "../src/console.ts";
import { Sound } from "../src/sound.ts";
import { bootTime, referenceMovie } from "./replay.ts";

const { DQIX_ROM = "", DQIX_MOVIE_INPUT = "" } = process.env;

describe.skipIf(!DQIX_ROM)("sound cues", () => {
  const program = DQIX_ROM ? loadProgram(DQIX_ROM, "") : undefined;
  if (!program) return;
  const { rom, sounds } = program;

  test.skipIf(!DQIX_MOVIE_INPUT)(
    "the recorded opening produces the same ordered sound requests, including simultaneous fades",
    async () => {
      const c = new Console(program, { bootTime });
      const playback = new Playback();
      let tick = 0,
        changes = 0,
        interpolated = 0;
      for await (const input of referenceMovie(DQIX_MOVIE_INPUT)) {
        c.frame(input);
        tick++;
        const cues = c.sound.publish(tick, c.view);
        const wire = JSON.stringify(cues);
        const requests = playback.read(JSON.parse(wire), tick);
        if (!Bun.deepEquals(requests, c.sound.messages)) throw Error(`Different sound at tick ${tick}`);
        if (cues.some((cue) => "type" in cue)) throw Error("Raw driver request");
        changes += requests.length;
        if (!cues.length) interpolated += requests.length;
        if (tick === 17000) break;
      }
      expect(tick).toBe(17000);
      expect(changes).toBeGreaterThan(2000);
      expect(interpolated).toBeGreaterThan(150);
    },
    30000,
  );

  test("a restore between published frames cancels a fade the listener still expects", () => {
    const { view, sound } = new Console(program, { bootTime });
    const saved = sound.state;
    const listener = new Playback();
    // The first step of a four-step fade on player zero.
    const at = 0x0210f3e4 + 0x1c;
    for (const [i, value] of [127 << 8, 0, 1, 4].entries()) view.setInt32(at + i * 4, value, true);
    sound.command(6, Int32Array.of(0, 6, -100));
    const start = sound.publish(10, view);
    expect(start[0]?.kind).toBe("fade");
    listener.read(start, 10);
    sound.state = saved;
    for (let tick = 11; tick <= 18; tick++) {
      sound.frame();
      expect(listener.read(sound.publish(tick, view), tick)).toEqual([]);
    }
  });

  // Render into local arrays only. Nothing here opens an output device.
  function samples(messages: SoundMessage[]) {
    const loader = new Loader(rom, true);
    const mixer = new Mixer(loader.assets);
    for (const message of messages) {
      loader.load(message);
      mixer.receive(message);
    }
    const left = new Float32Array(4096),
      right = new Float32Array(left.length);
    mixer.render(left, right);
    return { left, right };
  }

  test("late listeners seek into overlapping effects and music, including interrupted and paused notes", () => {
    const c = new Console(program, { bootTime });
    const s = c.sound;
    const music = sounds.archive("bgm").song(2);
    const playback = new Playback();
    let audible = 0;
    for (let tick = 1; tick <= 210; tick++) {
      s.frame();
      if (tick === 1) s.command(2, Int32Array.of(3, 0, music.sequence, music.offset, music.bank));
      if (tick === 12) s.command(3, Int32Array.of(3));
      if (tick === 50 || tick === 59) {
        const id = tick === 50 ? 8 : 9;
        for (const m of cursor(tick === 50 ? 355 : 324, false, id)) {
          if (m.type === "prepare") s.command(2, Int32Array.of(id, 2, m.sequence, m.offset, m.bank));
          if (m.type === "trackChannels") s.command(9, Int32Array.of(id, m.tracks, m.channels));
          if (m.type === "player") s.command(6, Int32Array.of(id, m.parameter === "fade" ? 6 : 4, m.value));
          if (m.type === "startPrepared") s.command(3, Int32Array.of(id));
        }
      }
      if (tick === 63) s.command(1, Int32Array.of(8));
      if (tick === 75) s.command(7, Int32Array.of(3, 65535, 12, 100));
      if (tick === 80 || tick === 110) s.command(4, Int32Array.of(3, Number(tick === 80)));
      if (tick === 201) s.command(0x101, Int32Array.of(0, music.sequence, -1));
      const cues = s.publish(tick, c.view);
      expect(playback.read(JSON.parse(JSON.stringify(cues)), tick)).toEqual(s.messages);
      if (![9, 47, 62, 64, 76, 82, 167, 202].includes(tick)) continue;
      const seek = s.publish(tick, c.view, true);
      const after = new Playback().read(JSON.parse(JSON.stringify(seek)), tick);
      const fresh = samples(after);
      const reference = samples([{ type: "state", state: s.state.driver }]);
      expect(Bun.deepEquals(fresh, reference)).toBe(true);
      if (fresh.left.some((x) => x !== 0)) audible++;
      expect(JSON.stringify(seek)).not.toContain('"channels":');
    }
    expect(audible).toBeGreaterThanOrEqual(4);
    expect(s.playing & (1 << 3)).toBe(0);
  });

  test("a muted, sleeping, dropped or reconnected listener cannot change a jingle wait", () => {
    const { sequence, offset, bank } = sounds.archive("bgm").song(51);
    const view = new Console(program, { bootTime }).view;
    for (const mode of ["muted", "asleep", "dropped", "reconnected"]) {
      const s = new Sound(sounds);
      let clock = new SoundClock(new Loader(rom, false));
      let listener = new Playback();
      const model = new Playback();
      let ended = 0;
      for (let tick = 1; tick <= 420; tick++) {
        s.frame();
        clock.frame();
        if (tick === 1 || tick === 33) s.command(2, Int32Array.of(3, 0, sequence, offset, bank));
        if (tick === 3 || tick === 36) s.command(3, Int32Array.of(3));
        if (tick === 22) s.command(1, Int32Array.of(3));
        if (tick === 51 || tick === 65) s.command(4, Int32Array.of(3, Number(tick === 51)));
        const events: AudioCue[] = s.publish(tick, view);
        for (const request of model.read(events, tick)) clock.receive(request);
        if (tick === 180) {
          const saved = JSON.parse(JSON.stringify(clock.state));
          clock = new SoundClock(new Loader(rom, false));
          clock.state = saved;
        }
        if (mode !== "muted" && (tick < 100 || tick >= 280)) {
          if (tick === 280 && mode === "reconnected") listener = new Playback();
          const packet = tick === 280 ? s.publish(tick, view, true) : events;
          listener.read(JSON.parse(JSON.stringify(packet)), tick);
        }
        expect(clock.playing).toBe(s.playing);
        if (tick >= 36 && !s.playing) {
          ended = tick;
          break;
        }
      }
      expect(ended).toBe(389);
    }
  });
});
