import type { Places } from "./field/trip.ts";
import type { Seat } from "./room.ts";

// Time in 60 Hz ticks of the attended room. A battle can wait indefinitely
// for input, so it has its own origin in the server's millisecond clock.
export type Music = {
  tick: number;
  song: number;
  from: number;
  battle?: { at: number; resume: boolean };
  jingle?: { id: number; from: number };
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
  const from = !prior
    ? 0
    : prior.song === song && !prior.jingle && (!prior.battle || prior.battle.resume)
      ? prior.from
      : tick;
  const next: Music = { tick, song, from };
  if (fight) next.battle = prior?.battle ?? { at: ms, resume: data.resumeAfterBattle(song) };
  const wait = seat.serviceWait;
  const id = wait && ("jingle" in wait ? wait.jingle : "cue" in wait ? wait.cue : undefined);
  if (id !== undefined) next.jingle = prior?.jingle?.id === id ? prior.jingle : { id, from: tick };
  return next;
}
