import type { Rom } from "@dqix/rom/rom";
import type { Archive } from "./archive.ts";
import { SoundClock } from "./clock.ts";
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
  resume?: true;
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
  #paused = false;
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

  read(score: Score) {
    const messages = score.song ? this.#change(score.song) : [];
    for (const id of score.effects ?? []) messages.push(...this.effect(id));
    return messages;
  }

  #change(song: Song): SoundMessage[] {
    const previous = this.#song;
    this.#song = song;
    const player = song.kind === "field" ? 0 : 1;
    const messages: SoundMessage[] = [];
    if (previous?.id) {
      if (previous.kind === "field" && song.kind === "battle" && song.resume) {
        this.#paused = true;
        messages.push({ type: "pause", player: 0, paused: true });
      } else messages.push({ type: "stop", player: previous.kind === "field" ? 0 : 1 });
    }
    const elapsed = song.tick - song.from;
    if (this.#paused && song.kind === "field") {
      this.#paused = false;
      if (song.resume) return [...messages, { type: "pause", player: 0, paused: false }];
      messages.push({ type: "stop", player: 0 });
    }
    if (!song.id) return messages;
    const archive = this.#loader.archive("bgm");
    const start = prepare(archive, archive.song(song.id), player, song.level);
    if (!elapsed) return [...messages, ...start];
    // Reconstruct the musical cursor with sample-free assets. No historical
    // clicks or steps are replayed into the worklet after waking a tab.
    const clock = new SoundClock(this.#loader);
    for (const message of start) clock.receive(message);
    for (let i = 0; i < elapsed; i++) clock.frame();
    this.#paused = false;
    return [{ type: "state", state: clock.state.driver }];
  }
}
