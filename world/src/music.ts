import type { Places } from "./field/trip.ts";
import type { Seat } from "./room.ts";

// Time in 60 Hz ticks of the attended room. A battle can wait indefinitely
// for input, so it has its own origin in the server's millisecond clock.
export type Music = {
  tick: number;
  song: number;
  from: number;
  battle?: { at: number; resume: boolean };
  jingle?: { id: number; from: number; queued: boolean };
};

export function music(
  data: Places,
  seat: Seat,
  visiting: boolean,
  fight: boolean,
  ms: number,
  frame: boolean,
) {
  const prior = seat.music;
  const tick = (prior?.tick ?? 0) + (frame && !prior?.battle ? 2 : 0);
  const t = seat.trip;
  const song = data.song(seat.map, (t?.place.time ?? 0) < data.cycle.morning, visiting);
  const next: Music = { tick, song, from: prior?.from ?? 0 };
  if (prior && prior.song !== song) next.from = tick;
  if (fight) next.battle = prior?.battle ?? { at: ms, resume: data.resumeAfterBattle(song) };
  else if (prior?.battle && !prior.battle.resume) next.from = tick;
  const wait = seat.serviceWait;
  if (wait && !("mix" in wait)) {
    const queued = "jingle" in wait;
    const id = queued ? wait.jingle : wait.cue;
    next.jingle = prior?.jingle?.id === id ? prior.jingle : { id, from: tick, queued };
  } else if (prior?.jingle) {
    // At a staffed counter the music continues during the initial fade,
    // then holds while the jingle plays. The inn starts afresh on waking.
    const { from, queued } = prior.jingle;
    next.from = queued && prior.song === song ? prior.from + Math.max(0, tick - from - 52) : tick;
  }
  return next;
}
