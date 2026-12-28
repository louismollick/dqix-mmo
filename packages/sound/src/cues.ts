import type { SoundState } from "./clock.ts";
import { type Channel, emptyDriver, idleChannel, newTrack } from "./driver.ts";
import type { ArchiveName, SoundMessage } from "./messages.ts";
import { DECIBELS } from "./tables.ts";

type Bus = "music" | "effect" | "wide" | "all";

type Sequence = {
  kind: "play" | "prepare";
  id: number;
  from: number;
  archive: ArchiveName;
  sequence: number;
  offset: number;
  bank: number;
  bus?: Bus;
  priority?: number;
  gain?: number;
  begin?: true;
};

export type Fade = {
  kind: "fade";
  id: number;
  from: number;
  start: number;
  target: number;
  duration: number;
  step: number;
  base: number;
};

export type AudioCue =
  | Sequence
  | Fade
  | ReturnType<typeof seek>
  | { kind: "begin" | "pause" | "resume" | "stop"; id: number }
  | { kind: "priority" | "gain"; id: number; value: number }
  | { kind: "pitch"; id: number; tracks: number; pitch: number }
  | { kind: "route"; id: number; bus: Bus; tracks: number }
  | { kind: "master"; volume: number }
  | { kind: "forget"; archive: ArchiveName; file: number }
  | {
      kind: "stream";
      from: number;
      file: number;
      at: number;
      timer: number;
      volume: number;
      shift: number;
      left: number;
      right: number;
    }
  | { kind: "endStream" }
  | { kind: "balance"; side: 0 | 1; pan: number }
  | { kind: "level"; side: 0 | 1; volume: number; shift: number }
  | { kind: "hold" };

// Keep only differences from a fresh instrument or track. Defaults (including
// unused envelope, slide and control fields) live on the receiving side.
function changed<T extends object>(value: T, defaults: T) {
  const delta: Partial<T> = {};
  for (const key in defaults) {
    if (value[key] !== defaults[key]) delta[key] = value[key];
  }
  return delta;
}

// A cue can be hours old. Seek straight to the live musical cursors, including
// release tails and notes about to start, without replaying the entire session.
export function seek({ driver, starts, tick }: SoundState, now: number) {
  const { players, tracks, channels, globals, locked, masterVolume, random } = driver;
  const from = (id: number) => now - tick + (starts[id] ?? 0);
  const playing = players.flatMap((p, id) => {
    if (!p) return [];
    const { tracks: indices, ...song } = p;
    const parts = indices.flatMap((slot, part) => {
      const cursor = tracks[slot];
      return cursor ? [{ part, slot, cursor: changed(cursor, newTrack(0)) }] : [];
    });
    return [{ id, from: from(id), ...song, parts }];
  });
  const notes = channels.flatMap<{ id: number; from?: number; note: Partial<Channel> }>((note, id) => {
    if (!note.isPlaying && !note.isActive && note.change === "none" && !note.next.volume) return [];
    if (!note.isActive && note.change === "none") {
      // A stream needs only its sample cursor and mix. A stopped voice's
      // previous loudness can still break a tie when allocating the next note.
      const { isPlaying, sound, output, position, clocks, next } = note;
      return [
        {
          id,
          ...(sound.type === "stream" && { from: from(16 + sound.side) }),
          note: {
            next,
            ...(isPlaying && { isPlaying, sound, output, position, clocks }),
          },
        },
      ];
    }
    return [{ id, note: changed(note, idleChannel()) }];
  });
  return { kind: "seek" as const, playing, notes, globals, locked, masterVolume, random };
}

function position(cue: ReturnType<typeof seek>) {
  const { globals, locked, masterVolume, random } = cue;
  const state = { ...emptyDriver(), globals, locked, masterVolume, random };
  for (const { id, from, parts, ...song } of cue.playing) {
    const tracks = Array<number>(16).fill(-1);
    for (const { part, slot, cursor } of parts) {
      tracks[part] = slot;
      state.tracks[slot] = { ...newTrack(0), ...cursor };
    }
    state.players[id] = { ...song, tracks };
  }
  for (const { id, note } of cue.notes) state.channels[id] = { ...idleChannel(), ...note };
  return state;
}

export function gain(fade: Fade, tick: number) {
  const n = Math.min(fade.duration, Math.floor((tick - fade.from) / fade.step));
  const volume = fade.start + Math.trunc((n * (fade.target - fade.start)) / fade.duration);
  return Math.max(-32768, fade.base + (DECIBELS[volume >> 8] ?? 0));
}

function volume(player: number, value: number): SoundMessage {
  return { type: "player", player, parameter: "fade", value };
}

/** Predict only actual gain changes. Rounding can hold a level across several updates. */
export function fadeChanges(fades: Fade[], tick: number) {
  const messages: SoundMessage[] = [];
  for (const fade of fades) {
    const value = gain(fade, tick);
    if (value !== gain(fade, tick - 1)) messages.push(volume(fade.id, value));
  }
  return messages;
}

const routes = { music: 0xfff0, effect: 15, wide: 0xfffc, all: 0xffff };
const stereo = 0xc0;

export function requests(cue: AudioCue, tick: number): SoundMessage[] {
  switch (cue.kind) {
    case "play":
    case "prepare": {
      const { id: player, archive, sequence, offset, bank, bus, priority, gain } = cue;
      const out: SoundMessage[] = [
        { type: cue.kind === "play" ? "start" : "prepare", player, archive, sequence, offset, bank },
      ];
      if (bus) out.push({ type: "trackChannels", player, tracks: 65535, channels: routes[bus] });
      if (priority !== undefined)
        out.push({ type: "player", player, parameter: "priority", value: priority });
      if (gain !== undefined) out.push(volume(player, gain));
      if (cue.begin) out.push({ type: "startPrepared", player });
      return out;
    }
    case "seek":
      return [{ type: "state", state: position(cue) }];
    case "begin":
      return [{ type: "startPrepared", player: cue.id }];
    case "stop":
      return [{ type: "stop", player: cue.id }];
    case "pause":
    case "resume":
      return [{ type: "pause", player: cue.id, paused: cue.kind === "pause" }];
    case "fade":
      return [volume(cue.id, gain(cue, tick))];
    case "gain":
      return [volume(cue.id, cue.value)];
    case "priority":
      return [{ type: "player", player: cue.id, parameter: "priority", value: cue.value }];
    case "route":
      return [{ type: "trackChannels", player: cue.id, tracks: cue.tracks, channels: routes[cue.bus] }];
    case "pitch":
      return [{ type: "trackPitch", player: cue.id, tracks: cue.tracks, pitch: cue.pitch }];
    case "forget":
      return [{ type: "unload", archive: cue.archive, file: cue.file }];
    case "master":
      return [{ type: "masterVolume", volume: cue.volume }];
    case "stream": {
      const { file: stream, at, timer, volume, shift, left, right } = cue;
      const common = { type: "stream", archive: "bgm", stream, at, timer, volume, shift } as const;
      return [
        { type: "lock", channels: stereo },
        { type: "channelPan", channels: 64, pan: left },
        { type: "channelPan", channels: 128, pan: right },
        { ...common, channel: 6, side: 0, pan: left },
        { ...common, channel: 7, side: 1, pan: right },
      ];
    }
    case "endStream":
      return [
        { type: "stopChannels", channels: stereo },
        { type: "unlock", channels: stereo },
      ];
    case "balance":
      return [{ type: "channelPan", channels: 64 << cue.side, pan: cue.pan }];
    case "level":
      return [{ type: "channelVolume", channels: 64 << cue.side, volume: cue.volume, shift: cue.shift }];
    case "hold":
      return [];
    default:
      throw Error("Unknown audio cue");
  }
}

/** On a nonempty tick the sender supplies the entire ordered change, including
 * any simultaneous fade steps. An empty tick advances the current fades. */
export class Playback {
  #fades: Fade[] = [];
  read(cues: AudioCue[], tick: number) {
    for (const cue of cues) {
      if (
        ("id" in cue && (!Number.isInteger(cue.id) || cue.id < 0 || cue.id > 15)) ||
        ("from" in cue && (!Number.isSafeInteger(cue.from) || cue.from > tick)) ||
        (cue.kind === "seek" && cues.length !== 1) ||
        (cue.kind === "fade" && (!(cue.duration > 0) || (cue.step !== 1 && cue.step !== 2)))
      )
        throw Error("Invalid audio cue");
    }
    this.#fades = this.#fades.filter((f) => f.from + f.duration * f.step >= tick);
    if (!cues.length) return fadeChanges(this.#fades, tick);
    this.#fades = cues.filter((c) => c.kind === "fade");
    return cues.flatMap((cue) => requests(cue, tick));
  }
}

export function cursor(offset: number, battle = false, id = offset === 355 ? 8 : 9) {
  return requests(
    {
      kind: "prepare",
      id,
      archive: battle ? "se_btl" : "se_norm",
      sequence: 0,
      offset,
      bank: battle ? 481 : 279,
      bus: "effect",
      priority: 96,
      gain: -99,
      begin: true,
      from: 0,
    },
    0,
  );
}
