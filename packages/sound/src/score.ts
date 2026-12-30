import type { Rom } from "@dqix/rom/rom";
import type { Archive } from "./archive.ts";
import { SoundClock } from "./clock.ts";
import { type Fade, gain } from "./cues.ts";
import { Loader } from "./load.ts";
import type { SoundMessage } from "./messages.ts";
import { DECIBELS } from "./tables.ts";

// A room publishes a new origin only on a change of music or listener.
// Tick and from share the same 60 Hz clock, even across a new connection.
export type Song = {
  id: number;
  kind: "field" | "battle" | "jingle";
  tick: number;
  from: number;
  level: number;
  effects: number;
  backing?: { id: number; from: number; level: number };
};
export type Score = { song?: Song; effects?: number[] };

type Info = ReturnType<Archive["song"]>;

function prepare(archive: Archive, info: Info, player: number, level: number): SoundMessage[] {
  const messages = archive.start(info, player);
  for (const m of messages) {
    if (m.type === "start") messages[0] = { ...m, type: "prepare" };
    if (m.type === "player" && m.parameter === "fade")
      m.value = Math.max(-32768, m.value + (DECIBELS[level] ?? 0));
  }
  messages.push({ type: "startPrepared", player });
  return messages;
}

// The room never allocates a sound player. Keep one slot for field music
// (which can survive a battle) and another for the interrupting song.
export class ScorePlayer {
  readonly #loader: Loader;
  readonly #groups = new Map<number, (Info | undefined)[]>();
  #song?: Song;
  #due: { at: number; message: SoundMessage }[] = [];
  #seek: { clock: SoundClock; at: number } | undefined;
  #next = 2;

  constructor(rom: Rom) {
    this.#loader = new Loader(rom, false);
  }

  get active() {
    return !!this.#song;
  }

  effect(id: number, battle = false, byOffset = false): SoundMessage[] {
    const group = battle ? 101 : 100;
    const archive = this.#loader.archive(battle ? "se_btl" : "se_norm");
    let effects = this.#groups.get(group);
    if (!effects) {
      effects = archive.effects(group);
      this.#groups.set(group, effects);
    }
    const info = byOffset ? effects.find((e) => e?.offset === id) : effects[id];
    if (!info) return [];
    const player = this.#next;
    this.#next = player === 14 ? 2 : player + 1;
    return prepare(archive, info, player, this.#song?.effects ?? 127);
  }

  read(score: Score, now = 0) {
    if (score.song) this.#change(score.song, now);
    const messages = this.advance(now);
    for (const id of score.effects ?? []) messages.push(...this.effect(id));
    return messages;
  }

  #drain(now: number, clock?: SoundClock) {
    const messages: SoundMessage[] = [];
    while (this.#due[0] && this.#due[0].at <= now) {
      const { message } = this.#due[0];
      this.#due.shift();
      if (clock) clock.receive(message);
      else messages.push(message);
    }
    return messages;
  }

  advance(now: number): SoundMessage[] {
    const seek = this.#seek;
    if (seek) {
      // Share a long seek across animation frames so an old save cannot
      // block controls. No samples are read while advancing the silent clock.
      const end = Math.min(now, seek.at + 256);
      for (; seek.at < end; seek.at++) {
        this.#drain(seek.at, seek.clock);
        seek.clock.frame();
      }
      if (seek.at < now) return [];
      this.#seek = undefined;
      this.#drain(now, seek.clock);
      return [{ type: "state", state: seek.clock.state.driver }];
    }
    return this.#drain(now);
  }

  #change(song: Song, now: number) {
    const previous = this.#song;
    this.#song = song;
    const { id, level, backing, kind } = song;
    const archive = this.#loader.archive("bgm");
    const at = now - (song.tick - song.from);
    const queue = (at: number, ...messages: SoundMessage[]) => {
      for (const message of messages) this.#due.push({ at, message });
    };
    const start = (id: number, player: number, level: number) =>
      prepare(archive, archive.song(id), player, level);
    const unload = (id: number, wavesOnly = false) => {
      const { bank, sequence } = archive.song(id);
      const waves = archive.bank(bank).waveArchives.filter((file) => file !== undefined);
      const files = wavesOnly ? waves : [sequence, ...waves, bank];
      return files.map((file): SoundMessage => ({ type: "unload", archive: "bgm", file }));
    };
    const fade = (id: number, from: number, start: number, target: number, duration: number) => {
      const base = DECIBELS[archive.song(id).volume] ?? 0;
      const fade: Fade = {
        kind: "fade",
        id: 0,
        from,
        start: start << 8,
        target: target << 8,
        duration,
        step: 2,
        base,
      };
      let old = gain(fade, from);
      for (let i = 1; i <= duration; i++) {
        const tick = from + 2 * i;
        const value = gain(fade, tick);
        if (value !== old) queue(tick, { type: "player", player: 0, parameter: "fade", value });
        old = value;
      }
    };
    this.#due = [];
    const resume = !this.#seek && previous?.backing?.id === id && kind === "field";
    const live = previous && !this.#seek && previous.kind !== kind;
    this.#seek = undefined;
    if (resume && previous) {
      if (previous.kind === "battle") queue(now, { type: "stop", player: 1 });
      queue(now, ...unload(previous.id), { type: "pause", player: 0, paused: false });
      if (previous.kind === "jingle") fade(id, now - 2, 0, level, 30);
      return;
    }
    if (!live && (at < now || backing)) {
      const origin = backing ? at - (song.from - backing.from) : at;
      this.#seek = { clock: new SoundClock(this.#loader), at: origin };
      if (backing) queue(origin, ...start(backing.id, 0, backing.level));
    } else if (previous?.id && !backing) {
      queue(now, { type: "stop", player: previous.kind === "field" ? 0 : 1 }, ...unload(previous.id));
    }
    if (!id) return;
    const interrupted = kind !== "field";
    const messages = start(id, interrupted ? 1 : 0, level);
    if (!backing) return queue(at, ...messages);
    // QueueJingle fades for 20 field updates and waits for the 800 ms
    // delay before releasing its prepared player. Battles pause immediately.
    const queued = kind === "jingle";
    const release = at + (queued ? 52 : 0);
    if (queued) {
      fade(backing.id, at, backing.level, 0, 20);
      const base = DECIBELS[archive.song(backing.id).volume] ?? 0;
      messages.splice(-2, 0, {
        type: "player",
        player: 0,
        parameter: "fade",
        value: Math.max(-32768, base + (DECIBELS[backing.level] ?? 0)),
      });
    }
    queue(release, { type: "pause", player: 0, paused: true }, ...unload(backing.id, true), ...messages);
  }
}
