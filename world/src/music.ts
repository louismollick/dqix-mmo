import type { Effect } from "@dqix/wire/stream";
import type { Cue } from "./cue.ts";
import type { Places } from "./field/trip.ts";
import type { Seat } from "./room.ts";

// Time in 60 Hz ticks of the attended room. A battle can wait indefinitely
// for input, so it has its own origin in the server's millisecond clock.
export type Music = {
  tick: number;
  song: number;
  from: number;
  scene?: {
    step: number;
    extra?: number;
    ambient?: number;
    prepared?: boolean;
    stopped?: boolean;
    volume?: number;
  };
  effects?: Effect[];
  stream?: { id: number; from: number };
  battle?: { at: number; resume: boolean };
  jingle?: { id: number; from: number; queued: boolean; inn?: true };
};

// CountPlayingSequences counts paused slots too. A prepared then stopped
// song has no slot. The additional 800 ms span 24 two-frame updates.
export function playing(m: Music) {
  return m.song > 0 && !m.scene?.prepared && !m.scene?.stopped;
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
) {
  const prior = seat.music;
  const tick = (prior?.tick ?? 0) + (frame && !prior?.battle ? 2 : 0);
  const t = seat.trip;
  const song = data.song(seat.map, (t?.place.time ?? 0) < data.cycle.morning, visiting, seat.slot);
  const next: Music = { tick, song, from: prior?.from ?? 0 };
  if (prior && prior.song !== song) next.from = tick;
  if (fight) next.battle = prior?.battle ?? { at: ms, resume: data.resumeAfterBattle(song) };
  else if (prior?.battle && !prior.battle.resume) next.from = tick;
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
  }
  if (speaker.trip?.scene.type === "event" && !fight) {
    const event = speaker.showing?.state;
    const scene = { ...prior?.scene, step: event?.tick ?? 0 };
    next.scene = scene;
    if (prior?.stream) next.stream = prior.stream;
    if (prior?.scene || !prior) {
      next.song = prior?.song ?? 0;
      next.from = prior?.from ?? 0;
      if (prior?.jingle && event?.jingleTicks) next.jingle = prior.jingle;
    }
    if (event?.sounds && prior?.scene?.step !== scene.step)
      for (const cue of event.sounds) command(next, scene, cue, song);
  } else if (prior?.scene?.prepared) next.from = tick;
  return next;
}

// Only presentation values cross this boundary. Script references and
// participants stay with the suspended event.
function command(m: Music, scene: NonNullable<Music["scene"]>, cue: Cue, zone: number) {
  const { command, args } = cue;
  const [a = 0, b = 0] = args;
  if (typeof a !== "number" || typeof b !== "number") return;
  const send = (effect: Effect) => {
    m.effects ??= [];
    m.effects.push(effect);
  };
  switch (command) {
    case 710:
      m.stream = { id: a, from: m.tick };
      break;
    case 711:
      delete m.stream;
      send({ endStream: true, fade: a });
      break;
    case 713:
    case 714:
    case 736:
      m.song = command === 713 ? (args.length === 2 ? b : a) : command === 736 ? zone : m.song;
      m.from = m.tick;
      scene.prepared = command === 713;
      scene.stopped = false;
      delete scene.volume;
      delete m.jingle;
      break;
    case 715:
      scene.volume = Math.max(0, Math.min(127, a));
      send({ volume: scene.volume, fade: b });
      break;
    case 720:
    case 737:
      m.jingle = { id: a, from: m.tick, queued: command === 720 };
      if (command === 737) m.song = 0;
      break;
    case 721:
      send({ stop: -1, fade: a });
      scene.stopped = true;
      break;
    case 738:
      m.song = 0;
      delete m.jingle;
      break;
    case 726:
    case 727:
      if (scene.extra !== undefined) send({ release: scene.extra });
      if (command === 726) scene.extra = args.length === 2 ? b : a;
      else delete scene.extra;
      break;
    case 730:
    case 731:
      if (scene.ambient !== undefined) send({ release: scene.ambient });
      if (command === 730) scene.ambient = a;
      else delete scene.ambient;
      break;
    case 712:
    case 728:
    case 732: {
      const group =
        command === 732 ? scene.ambient : command === 712 && args.length === 1 ? 100 : scene.extra;
      if (group !== undefined) send({ group, id: a, ...(args.length > 1 && { handle: b }) });
      break;
    }
    case 723:
    case 729:
    case 733:
      send({ stop: a, fade: b });
      break;
  }
}
