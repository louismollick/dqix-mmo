import type { Score, Song } from "@dqix/sound/score";
import { FRAME_MS } from "@dqix/wire/messages";
import type { Area, Places } from "@dqix/world/field/trip";
import { jingleDelay, music, playing } from "@dqix/world/music";
import type { Seat } from "@dqix/world/room";

const setting = (n = 0) => (n >= 1 && n <= 5 ? n : 3);

export class Soundtrack {
  #last: Song | undefined;
  #doors = 0;
  #map = -1;
  constructor(private data: Places) {}

  update(seat: Seat, area: Area, visiting: boolean, now: number, listen = false): Score | undefined {
    const state = seat.music ?? music(this.data, seat, visiting, false, now, false);
    const { battle, jingle, tick, scene } = state;
    const level = setting(seat.slot[0x2ce0]);
    const fieldLevel = Math.trunc((127 * (level - 1)) / 4);
    const song: Song = {
      id: battle ? 23 : (jingle?.id ?? state.song),
      kind: battle ? "battle" : jingle ? "jingle" : "field",
      tick: battle ? tick + Math.max(0, Math.floor((now - battle.at) / FRAME_MS)) : tick,
      from: battle ? tick : (jingle?.from ?? state.from),
      level: jingle ? this.data.volume(level, false) : fieldLevel,
      ...(scene?.prepared && { prepared: true }),
      effects: this.data.volume(setting(seat.slot[0x2ce1]), true),
      ...(jingle?.queued && { delay: 2 * (2 + jingleDelay(playing(state))) }),
      ...(playing(state) &&
        (battle?.resume || jingle?.queued) && {
          backing: { id: state.song, from: state.from, level: fieldLevel },
        }),
    };
    const last = this.#last;
    this.#last = song;
    const score: Score = {};
    if (
      listen ||
      !last ||
      last.kind !== song.kind ||
      last.id !== song.id ||
      last.from !== song.from ||
      last.prepared !== song.prepared ||
      last.level !== song.level ||
      last.effects !== song.effects
    )
      score.song = song;

    if (listen || !last) {
      if (scene?.stopped) song.id = 0;
      if (scene?.volume !== undefined) song.level = Math.trunc((scene.volume * (level - 1)) / 4);
    } else if (last.tick !== tick && state.effects) score.effects = [...state.effects];
    if (state.stream && (!last || listen || (state.stream.from === tick && last.tick !== tick))) {
      score.effects ??= [];
      score.effects.push({ stream: state.stream.id, elapsed: tick - state.stream.from });
    }
    const opened = seat.trip?.doors.opened ?? [];
    if (!listen && this.#map === seat.map) {
      for (const { group, entry } of opened.slice(this.#doors)) {
        const door = area.layout.features.find(
          ({ data: d }) => d.type === "door" && d.group === group && d.entry === entry,
        )?.data;
        if (door?.type !== "door") continue;
        const id = this.data.doorSound(door.sound);
        if (id > 0) {
          score.effects ??= [];
          score.effects.push({ id, group: 100 });
        }
      }
    }
    this.#map = seat.map;
    this.#doors = opened.length;
    return score.song || score.effects ? score : undefined;
  }
}
