import type { Rom } from "@dqix/rom/rom";
import type { Archive } from "./archive.ts";
import { SoundClock } from "./clock.ts";
import { type Fade, gain, requests } from "./cues.ts";
import { Loader } from "./load.ts";
import type { SoundMessage } from "./messages.ts";
import type { SceneSound } from "./scene.ts";
import { DECIBELS, SILENCE } from "./tables.ts";

// A room publishes a new origin only on a change of music or listener.
// Tick and from share the same 60 Hz clock, even across a new connection.
export type Song = {
  id: number;
  kind: "field" | "battle" | "victory" | "jingle" | "inn";
  tick: number;
  from: number;
  level: number;
  effects: number;
  prepared?: true;
  delay?: number;
  fadeIn?: { tick: number; paused: number };
  backing?: { id: number; from: number; level: number };
};
export type Effect =
  | { group: number; id: number; handle?: number }
  | { door: number; travel: boolean }
  | { paused: boolean }
  | { release: number }
  | { stop: number; fade: number }
  | { volume: number; fade: number }
  | { stream: number; elapsed: number }
  | { endStream: true; fade: number };
type BattleEffect = { group: number; id: number };
export type Impact = { id: number; extra?: BattleEffect } | { id?: never; extra: BattleEffect };
export type Score = { attach?: true; song?: Song; effects?: Effect[] };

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
  #handles = new Map<number, { player: number; group: number; base: number }>();
  #fieldLevel = 0;
  #stream = false;
  #speaking = false;
  #entrance: number | undefined;

  constructor(rom: Rom) {
    this.#loader = new Loader(rom, false);
  }

  get active() {
    return !!this.#song;
  }

  effect(id: number, battle = false, byOffset = false): SoundMessage[] {
    return this.#effect(battle ? 101 : 100, id, { battle, byOffset });
  }

  impact(hit: Impact) {
    const extra = hit.extra ? this.#effect(hit.extra.group, hit.extra.id, { battle: true }) : [];
    if (hit.id === undefined) return extra;
    const response = this.effect(hit.id, true);
    // The manager prepares both layers before releasing either player.
    return [...extra.slice(0, -2), ...response.slice(0, -2), ...extra.slice(-2), ...response.slice(-2)];
  }

  // Message text owns a single handle. Each pulse cuts off the previous one.
  voice(typing: boolean): SoundMessage[] {
    const messages: SoundMessage[] = this.#speaking ? [{ type: "stop", player: 15 }] : [];
    this.#speaking = typing;
    if (typing) messages.push(...this.#effect(100, 10, { fixed: 15 }));
    return messages;
  }

  #effect(
    group: number,
    id: number,
    {
      battle,
      byOffset,
      handle,
      fixed,
    }: { battle?: boolean; byOffset?: boolean; handle?: number; fixed?: number },
  ) {
    const archive = this.#loader.archive(battle ? "se_btl" : "se_norm");
    const key = battle ? -group : group;
    let effects = this.#groups.get(key);
    if (!effects) {
      effects = archive.effects(group);
      this.#groups.set(key, effects);
    }
    const info = byOffset ? effects.find((e) => e?.offset === id) : effects[id];
    if (!info) return [];
    for (let i = 0; i < 13 && [...this.#handles.values()].some((h) => h.player === this.#next); i++)
      this.#next = this.#next === 14 ? 2 : this.#next + 1;
    const player = fixed ?? this.#next;
    if (fixed === undefined) this.#next = player === 14 ? 2 : player + 1;
    this.#due = this.#due.filter(({ message: m }) => !("player" in m && m.player === player));
    for (const [slot, h] of this.#handles) if (h.player === player) this.#handles.delete(slot);
    const level = this.#song?.effects ?? 127;
    if (handle !== undefined)
      this.#handles.set(handle, {
        player,
        group,
        base: (DECIBELS[info.volume] ?? 0) + (DECIBELS[level] ?? 0),
      });
    return prepare(archive, info, player, level);
  }

  #queue(at: number, ...messages: SoundMessage[]) {
    for (const message of messages) this.#due.push({ at, message });
  }

  #fade(
    player: number,
    base: number,
    from: number,
    start: number,
    target: number,
    duration: number,
    stop = false,
  ) {
    this.#due = this.#due.filter(
      ({ message: m }) =>
        !(
          "player" in m &&
          m.player === player &&
          (m.type === "stop" || (m.type === "player" && m.parameter === "fade"))
        ),
    );
    const fade: Fade = {
      kind: "fade",
      id: player,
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
      if (value !== old) this.#queue(tick, { type: "player", player, parameter: "fade", value });
      old = value;
    }
    if (stop) {
      const at = from + 2 * duration;
      this.#queue(
        at,
        { type: "player", player, parameter: "fade", value: SILENCE },
        { type: "stop", player },
      );
    }
    this.#due.sort((a, b) => a.at - b.at);
  }

  #event(e: Effect, now: number): SoundMessage[] {
    if ("door" in e) {
      // Door travel fades for 15 ticks, then completes the walk and queues
      // the zone loader. The loader plays the entry sound once for both leaves.
      if (e.travel) this.#entrance = now + 22;
      return this.effect(e.door);
    }
    if ("paused" in e) return [{ type: "pause", player: 0, paused: e.paused }];
    if ("group" in e) return this.#effect(e.group, e.id, e);
    if ("release" in e) {
      for (const [slot, handle] of this.#handles) if (handle.group === e.release) this.#handles.delete(slot);
      const info = this.#groups.get(e.release)?.find((i) => i);
      if (!info) return [];
      return [info.sequence, info.bank].map((file) => ({ type: "unload", archive: "se_norm", file }));
    }
    const archive = this.#loader.archive("bgm");
    if ("stream" in e) {
      if (!archive.streams.includes(e.stream)) return [];
      const file = archive.streamFile(e.stream);
      const { timer, length } = archive.streamInfo(file);
      const at = Math.floor((e.elapsed * 280095) / timer);
      if (at >= length) return [];
      this.#stream = true;
      return requests(
        {
          kind: "stream",
          from: now,
          file,
          at,
          timer,
          volume: archive.streamVolume(e.stream),
          shift: 0,
          left: 0,
          right: 127,
        },
        now,
      );
    }
    if ("endStream" in e) {
      if (!this.#stream) return [];
      this.#stream = false;
      return requests({ kind: "endStream" }, now);
    }
    const stop = "stop" in e;
    const song = this.#song;
    const field = !stop || e.stop === -1;
    const voice = field
      ? song?.id && { player: 0, base: DECIBELS[archive.song(song.id).volume] ?? 0 }
      : this.#handles.get(e.stop);
    if (!voice) return [];
    if (stop && !e.fade) {
      this.#handles.delete(e.stop);
      if (!field)
        this.#due = this.#due.filter(
          ({ message }) => !("player" in message && message.player === voice.player),
        );
    }
    const { player, base } = voice;
    const start = field ? this.#fieldLevel : 127;
    const target = stop ? 0 : Math.trunc((e.volume * (song?.level ?? 127)) / 127);
    if (field) this.#fieldLevel = target;
    if (!e.fade)
      return stop
        ? [{ type: "stop", player }]
        : [
            {
              type: "player",
              player,
              parameter: "fade",
              value: Math.max(-32768, base + (DECIBELS[target] ?? 0)),
            },
          ];
    this.#fade(player, base, now - 2, start, target, e.fade, stop);
    return [];
  }

  #restore(state: SceneSound, tick: number, now: number) {
    const at = (start: number) => now - 2 * (tick - start);
    // The silent updates before the first sound also advance the driver RNG.
    const origin = at(-1);
    if (!this.#seek) this.#seek = { clock: new SoundClock(this.#loader), at: origin };
    else this.#seek.at = Math.min(this.#seek.at, origin);
    for (const [key, loop] of Object.entries(state.loops ?? {})) {
      const fade = loop.fade;
      if (fade && tick + 1 >= fade.tick + fade.duration) continue;
      const handle = Number(key);
      const start = at(loop.tick);
      const messages = this.#effect(loop.group, loop.id, { handle });
      if (fade) this.#event({ stop: handle, fade: fade.duration }, at(fade.tick));
      this.#queue(start, ...messages);
    }
    const fade = state.fade;
    const song = this.#song;
    if (song?.kind === "field" && song.id && fade) {
      this.#fieldLevel = Math.trunc((fade.start * song.level) / 127);
      const e = fade.stop ? { stop: -1, fade: fade.duration } : { volume: fade.target, fade: fade.duration };
      this.#queue(at(fade.tick), ...this.#event(e, at(fade.tick)));
    }
    if (state.resumedAt !== undefined && state.pausedUpdates)
      this.#seek.clock.holdField(at(state.resumedAt) - this.#seek.at, state.pausedUpdates);
    if (state.pausedAt !== undefined)
      this.#queue(at(state.pausedAt), { type: "pause", player: 0, paused: true });
    if (state.stream)
      this.#queue(
        now,
        ...this.#event({ stream: state.stream.id, elapsed: 2 * (tick - state.stream.tick) }, now),
      );
  }

  read(score: Score, now = 0, stage?: { tick: number; sound?: SceneSound }) {
    if (score.attach) {
      this.#handles.clear();
      this.#due = [];
      this.#next = 2;
    }
    if (score.song) {
      this.#change(score.song, now);
      if (score.attach && stage?.sound) this.#restore(stage.sound, stage.tick, now);
      this.#due.sort((a, b) => a.at - b.at);
    }
    const messages = this.advance(now);
    let hinge: number | undefined;
    for (const e of score.effects ?? []) {
      const current = this.#event(e, now);
      // A repeated sound in the same update replaces the pending start.
      if ("door" in e && e.door === hinge && current.length) {
        const last = messages.at(-1);
        if (last?.type === "startPrepared") messages.splice(-2, 2, { type: "stop", player: last.player });
      }
      hinge = "door" in e ? e.door : undefined;
      messages.push(...current);
    }
    if (score.effects?.length) messages.push(...this.advance(now));
    return messages;
  }

  #drain(now: number, clock?: SoundClock) {
    const messages: SoundMessage[] = [];
    while (this.#due[0] && this.#due[0].at <= now) {
      const { message } = this.#due[0];
      this.#due.shift();
      if (message.type === "stop" && message.player > 1)
        for (const [handle, voice] of this.#handles)
          if (voice.player === message.player) this.#handles.delete(handle);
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
    const messages = this.#drain(now);
    if (this.#entrance !== undefined && now >= this.#entrance) {
      this.#entrance = undefined;
      messages.push(...this.effect(15));
    }
    return messages;
  }

  #change(song: Song, now: number) {
    const previous = this.#song;
    this.#song = song;
    const { id, level, backing, kind } = song;
    const archive = this.#loader.archive("bgm");
    const at = now - (song.tick - song.from) - (song.fadeIn?.paused ?? 0);
    const queue = this.#queue.bind(this);
    const start = (id: number, player: number, level: number) =>
      prepare(archive, archive.song(id), player, level);
    const unload = (id: number, wavesOnly = false) => {
      const { bank, sequence } = archive.song(id);
      const waves = archive.bank(bank).waveArchives.filter((file) => file !== undefined);
      const files = wavesOnly ? waves : [sequence, ...waves, bank];
      return files.map((file): SoundMessage => ({ type: "unload", archive: "bgm", file }));
    };
    const fade = (id: number, from: number, start: number, target: number, duration: number) =>
      this.#fade(0, DECIBELS[archive.song(id).volume] ?? 0, from, start, target, duration);
    this.#due = this.#due.filter(({ message: m }) => "player" in m && m.player > 1);
    const stopped = previous?.kind === "field" && !this.#fieldLevel;
    if (kind === "field") this.#fieldLevel = level;
    const resume =
      !this.#seek && previous?.kind !== "inn" && previous?.backing?.id === id && kind === "field";
    const live = previous && !this.#seek && previous.kind !== kind;
    this.#seek = undefined;
    if (resume && previous) {
      if (previous.kind === "victory") {
        const battle = this.#loader
          .archive("se_btl")
          .effects(101)
          .find((info) => info);
        if (battle)
          for (const file of [battle.sequence, battle.bank])
            queue(now, { type: "unload", archive: "se_btl", file });
        queue(now, ...unload(previous.id));
        queue(now + 4, { type: "pause", player: 0, paused: false });
        return;
      }
      if (previous.kind === "battle") queue(now, { type: "stop", player: 1 });
      queue(now, ...unload(previous.id), { type: "pause", player: 0, paused: false });
      if (previous.kind === "jingle") fade(id, now - 2, 0, level, 30);
      return;
    }
    // Seven battle updates separate stopping the fight song from the
    // victory jingle. The field player stays frozen through both.
    if (kind === "victory" && live && previous.kind === "battle") {
      queue(at, { type: "stop", player: 1 });
      queue(at + 14, ...unload(previous.id), ...start(id, 1, level));
      return;
    }
    if (!live && (at < now || backing)) {
      const origin = backing ? at - (song.from - backing.from) : at;
      this.#seek = { clock: new SoundClock(this.#loader), at: origin };
      if (backing) queue(origin, ...start(backing.id, 0, backing.level));
    } else if (previous?.id && !backing) {
      if (!previous.prepared && !stopped)
        queue(now, { type: "stop", player: previous.kind === "field" ? 0 : 1 });
      if (!previous.prepared || previous.id !== id) queue(now, ...unload(previous.id));
    }
    if (!id) return;
    const interrupted = kind !== "field";
    const messages = start(id, interrupted ? 1 : 0, level);
    if (song.prepared) {
      queue(at, ...messages.slice(0, -2), { type: "stop", player: 0 });
      return;
    }
    if (kind === "victory") {
      if (backing) queue(at, { type: "pause", player: 0, paused: true }, ...unload(backing.id, true));
      queue(at + 14, ...messages);
      return;
    }
    if (!backing) {
      queue(at + (song.delay ?? 0), ...messages);
      if (song.fadeIn) {
        const resume = now - (song.tick - song.fadeIn.tick);
        queue(resume - song.fadeIn.paused, { type: "pause", player: 0, paused: true });
        queue(resume, { type: "pause", player: 0, paused: false });
        fade(id, resume - 2, 0, level, 30);
      }
      return;
    }
    // QueueJingle fades for 20 field updates and waits for the 800 ms
    // delay before releasing its prepared player. Battles pause immediately.
    const queued = kind === "jingle";
    const release = at + (song.delay ?? 0);
    if (kind === "inn") {
      this.#fade(0, DECIBELS[archive.song(backing.id).volume] ?? 0, at - 2, backing.level, 0, 16, true);
      // ResetMusic frees the wave archives before the song and bank.
      const [sequence, ...files] = unload(backing.id);
      if (sequence) files.splice(-1, 0, sequence);
      queue(release, ...files, ...messages);
      return;
    }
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

export { foldSound, type SceneSound } from "./scene.ts";
