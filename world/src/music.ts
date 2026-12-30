import type { Effect } from "@dqix/wire/stream";
import type { Places } from "./field/trip.ts";
import type { Seat } from "./room.ts";

// Time in 60 Hz ticks of the attended room. A battle can wait indefinitely
// for input, so it has its own origin in the server's millisecond clock.
export type Music = {
  tick: number;
  song: number;
  from: number;
  occupied?: boolean;
  fadeIn?: { tick: number; at: number; paused: number };
  scene?: {
    paused?: true;
    prepared?: boolean;
    stopped?: boolean;
  };
  effects?: Effect[];
  battle?: { at: number; resume: boolean; victory?: number };
  jingle?: { id: number; from: number; queued: boolean; inn?: true };
};

// CountPlayingSequences counts paused slots too. A prepared then stopped
// song has no slot. The additional 800 ms span 24 two-frame updates.
export function playing(m: Music) {
  return m.occupied ?? m.song > 0;
}

export function jingleDelay(playing: boolean) {
  return playing ? 24 : 0;
}

export function music(
  data: Places,
  seat: Seat,
  visiting: boolean,
  fight: boolean,
  ms: number,
  frame: boolean,
  speaker = seat,
  victory?: number,
) {
  const prior = seat.music;
  const tick = (prior?.tick ?? 0) + (frame && !prior?.battle ? 2 : 0);
  const t = seat.trip;
  const song = data.song(seat.map, (t?.place.time ?? 0) < data.cycle.morning, visiting, seat.slot);
  const next: Music = { tick, song, from: prior?.from ?? 0 };
  if (prior && prior.song !== song) next.from = tick;
  if (prior?.fadeIn !== undefined && prior.song === song && tick - prior.fadeIn.tick < 60)
    next.fadeIn = prior.fadeIn;
  if (fight) {
    const battle = prior?.battle ?? { at: ms, resume: data.resumeAfterBattle(song) };
    next.battle = victory === undefined ? battle : { ...battle, victory };
  } else if (prior?.battle && !prior.battle.resume) next.from = tick;
  const wait = seat.serviceWait;
  if (wait && !("mix" in wait) && (!("cue" in wait) || wait.reload)) {
    const queued = "jingle" in wait;
    const id = queued ? wait.jingle : wait.cue;
    next.jingle =
      prior?.jingle?.id === id
        ? prior.jingle
        : { id, from: tick, queued, ...(!queued && { inn: true as const }) };
    // Keep the old track as the fade source across the change of day.
    if (!queued && prior) {
      next.song = prior.song;
      next.from = prior.from;
    }
  } else if (prior?.jingle) {
    // At a staffed counter the music continues during the initial fade,
    // then holds while the jingle plays. The inn starts afresh on waking.
    const { from, queued } = prior.jingle;

    next.from =
      queued && prior.song === song
        ? prior.from + Math.max(0, tick - from - 2 * (2 + jingleDelay(playing(prior))))
        : tick;
    if (queued && prior.song === song && playing(prior))
      next.fadeIn = { tick, at: ms, paused: next.from - prior.from };
  }
  if (speaker.trip?.scene.type === "event" && !fight) {
    const stage = speaker.showing?.stage;
    const audio = stage?.sound;
    next.scene = {};
    next.occupied = speaker.showing?.state.musicSlot ?? (!!prior && playing(prior));
    if (prior?.scene || !prior) {
      next.song = prior?.song ?? 0;
      next.from = prior?.from ?? 0;
    }
    // The folded stage is for listeners only. Script waits use musicSlot above.
    if (stage && audio) {
      if (audio.pausedAt !== undefined) next.scene.paused = true;
      const current = audio.song;
      if (current) {
        next.song = current.id ?? song;
        if (current.tick === stage.tick) next.from = tick;
        if (current.prepared) next.scene.prepared = true;
      }
      if (audio.fade?.stop && stage.tick + 1 >= audio.fade.tick + audio.fade.duration)
        next.scene.stopped = true;
      const jingle = audio.jingle;
      if (jingle && speaker.showing?.state.jingleTicks) {
        if (!jingle.queued) next.song = 0;
        next.jingle = {
          id: jingle.id,
          queued: jingle.queued,
          from: Math.max(0, tick - 2 * (stage.tick - jingle.tick)),
        };
      }
    }
  } else if (prior?.scene?.prepared || prior?.scene?.stopped) next.from = tick;
  return next;
}
