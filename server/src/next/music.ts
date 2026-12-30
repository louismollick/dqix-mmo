import type { Score, Song } from "@dqix/sound/score";
import { FRAME_MS } from "@dqix/wire/messages";
import type { Area, Places } from "@dqix/world/field/trip";
import { jingleDelay, music, playing } from "@dqix/world/music";
import type { Seat } from "@dqix/world/room";
import { innFade } from "@dqix/world/services";

const setting = (n = 0) => (n >= 1 && n <= 5 ? n : 3);

export class Soundtrack {
  #last: Song | undefined;
  #doors = new Set<string>();
  #map = -1;
  constructor(private data: Places) {}

  update(
    seat: Seat,
    area: Area,
    visiting: boolean,
    now: number,
    listen = false,
    speaker = seat,
  ): Score | undefined {
    const state = seat.music ?? music(this.data, seat, visiting, false, now, false);
    const { battle, jingle, tick, scene } = state;
    const level = setting(seat.slot[0x2ce0]);
    const fieldLevel = Math.trunc((127 * (level - 1)) / 4);
    const song: Song = {
      id: battle ? 23 : (jingle?.id ?? state.song),
      kind: battle ? "battle" : jingle?.inn ? "inn" : jingle ? "jingle" : "field",
      tick: battle ? tick + Math.max(0, Math.floor((now - battle.at) / FRAME_MS)) : tick,
      from: battle ? tick : (jingle?.from ?? state.from),
      level: jingle ? this.data.volume(level, false) : fieldLevel,
      ...(!battle && !jingle && scene?.prepared && { prepared: true }),
      effects: this.data.volume(setting(seat.slot[0x2ce1]), true),
      ...(jingle?.inn && { delay: innFade }),
      ...(jingle?.queued && { delay: 2 * (2 + jingleDelay(playing(state))) }),
      ...(playing(state) &&
        (battle?.resume || jingle?.queued || jingle?.inn) && {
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

    if ((listen || !last) && song.kind === "field") {
      if (scene?.stopped) score.song = { ...song, id: 0 };
      else if (scene?.volume !== undefined)
        score.song = { ...song, level: Math.trunc((scene.volume * (level - 1)) / 4) };
    } else if (last && !listen && last.tick !== tick && state.effects) score.effects = [...state.effects];
    if (state.stream && (!last || listen || (state.stream.from === tick && last.tick !== tick))) {
      score.effects ??= [];
      score.effects.push({ stream: state.stream.id, elapsed: tick - state.stream.from });
    }
    const doors = speaker.showing?.state.doors;
    const opened = new Set<string>();
    if (doors)
      for (const [key, state] of Object.entries(doors)) {
        if (!state.open) continue;
        opened.add(key);
        if (state.silent || listen || this.#map !== speaker.map || this.#doors.has(key)) continue;
        const door = area.layout.features.find(
          ({ data: d }) => d.type === "door" && key === `${d.group}/${d.entry}`,
        )?.data;
        if (door?.type === "door") {
          score.effects ??= [];
          score.effects.push({ group: 100, id: this.data.doorSound(door.sound) });
        }
      }
    this.#map = speaker.map;
    this.#doors = opened;
    return score.song || score.effects ? score : undefined;
  }
}
