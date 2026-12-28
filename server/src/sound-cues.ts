import type { SoundState } from "@dqix/sound/clock";
import { type AudioCue, type Fade, fadeChanges, gain, seek } from "@dqix/sound/cues";
import type { SoundMessage } from "@dqix/sound/messages";
import { DECIBELS } from "@dqix/sound/tables";

// Read the envelope that UpdateSound actually applied. An instantaneous
// change (including the final cut before a stop) has no future steps.
function fadeOf(view: DataView, id: number, value: number, tick: number, step: number): Fade | undefined {
  const at = 0x0210f3e4 + id * 0x44 + 0x1c;
  const start = view.getInt32(at, true),
    target = view.getInt32(at + 4, true);
  const elapsed = view.getInt32(at + 8, true),
    duration = view.getInt32(at + 12, true);
  if (elapsed <= 0 || elapsed >= duration || value === -32768) return;
  const current = (start + Math.trunc((elapsed * (target - start)) / duration)) >> 8;
  const db = DECIBELS[current];
  if (db === undefined) return;
  return { kind: "fade", id, from: tick - elapsed * step, start, target, duration, step, base: value - db };
}

function bus(mask: number) {
  switch (mask) {
    case 0xfff0:
      return "music";
    case 0xfffc:
      return "wide";
    case 0xffff:
      return "all";
    case 15:
      return "effect";
    default:
      throw Error("Unknown sound bus");
  }
}

function side(mask: number) {
  if (mask === 64) return 0;
  if (mask === 128) return 1;
  throw Error("Unknown stream side");
}

/** Published after commit. No listener state feeds the game's wait clock. */
export class SoundCues {
  #fades: Fade[] = [];

  reset() {
    this.#fades = [];
  }

  seek(state: SoundState, tick: number): AudioCue[] {
    this.reset();
    return [seek(state, tick)];
  }

  send(messages: SoundMessage[], tick: number, view: DataView): AudioCue[] {
    // Some scenes advance sound every other VBlank. Only elide a whole
    // batch if the browser will generate the very same changes, in order.
    if (!messages.length && !this.#fades.length) return [];
    const expected = fadeChanges(this.#fades, tick);
    if (
      expected.length === messages.length &&
      expected.every((m, i) => {
        const actual = messages[i];
        return (
          m.type === "player" &&
          actual?.type === "player" &&
          actual.parameter === "fade" &&
          actual.player === m.player &&
          actual.value === m.value
        );
      })
    ) {
      this.#fades = this.#fades.filter((f) => f.from + f.duration * f.step > tick);
      return [];
    }
    const cues: AudioCue[] = [];
    for (let i = 0; i < messages.length; i++) {
      const m = messages[i];
      if (!m) continue;
      switch (m.type) {
        case "prepare":
        case "start": {
          const { player: id, archive, sequence, offset, bank } = m;
          const cue: Extract<AudioCue, { kind: "prepare" | "play" }> = {
            kind: m.type === "start" ? "play" : "prepare",
            id,
            from: tick,
            archive,
            sequence,
            offset,
            bank,
          };
          const route = messages[i + 1];
          if (route?.type === "trackChannels" && route.player === id && route.tracks === 0xffff) {
            cue.bus = bus(route.channels);
            i++;
          }
          const priority = messages[i + 1];
          if (priority?.type === "player" && priority.parameter === "priority" && priority.player === id) {
            cue.priority = priority.value;
            i++;
          }
          const level = messages[i + 1];
          if (
            level?.type === "player" &&
            level.parameter === "fade" &&
            level.player === id &&
            !fadeOf(view, id, level.value, tick, 1)
          ) {
            cue.gain = level.value;
            i++;
          }
          const begin = messages[i + 1];
          if (begin?.type === "startPrepared" && begin.player === id) {
            cue.begin = true;
            i++;
          }
          cues.push(cue);
          break;
        }
        case "player": {
          const { player: id, value } = m;
          if (m.parameter === "fade") {
            const old = this.#fades.find((f) => f.id === id);
            const step = old && gain(old, tick) !== value ? 1 : (old?.step ?? 2);
            const fade = fadeOf(view, id, value, tick, step);
            cues.push(fade ?? { kind: "gain", id, value });
          } else cues.push({ kind: "priority", id, value });
          break;
        }
        case "pause":
          cues.push({ kind: m.paused ? "pause" : "resume", id: m.player });
          break;
        case "stop":
          cues.push({ kind: "stop", id: m.player });
          break;
        case "startPrepared":
          cues.push({ kind: "begin", id: m.player });
          break;
        case "trackPitch":
          cues.push({ kind: "pitch", id: m.player, tracks: m.tracks, pitch: m.pitch });
          break;
        case "masterVolume":
          cues.push({ kind: "master", volume: m.volume });
          break;
        case "unload":
          cues.push({ kind: "forget", archive: m.archive, file: m.file });
          break;
        case "lock": {
          const [l, r, a, b] = messages.slice(i + 1, i + 5);
          if (
            m.channels !== 192 ||
            l?.type !== "channelPan" ||
            r?.type !== "channelPan" ||
            l.channels !== 64 ||
            r.channels !== 128 ||
            a?.type !== "stream" ||
            b?.type !== "stream" ||
            a.channel !== 6 ||
            b.channel !== 7 ||
            a.side !== 0 ||
            b.side !== 1 ||
            a.stream !== b.stream ||
            a.at !== b.at ||
            a.timer !== b.timer ||
            a.volume !== b.volume ||
            a.shift !== b.shift ||
            a.pan !== l.pan ||
            b.pan !== r.pan
          )
            throw Error("Invalid stereo start");
          cues.push({
            kind: "stream",
            from: tick,
            file: a.stream,
            at: a.at,
            timer: a.timer,
            volume: a.volume,
            shift: a.shift,
            left: l.pan,
            right: r.pan,
          });
          i += 4;
          break;
        }
        case "stopChannels": {
          const next = messages[++i];
          if (m.channels !== 192 || next?.type !== "unlock" || next.channels !== 192)
            throw Error("Invalid stereo stop");
          cues.push({ kind: "endStream" });
          break;
        }
        case "channelVolume":
          cues.push({ kind: "level", side: side(m.channels), volume: m.volume, shift: m.shift });
          break;
        case "channelPan":
          cues.push({ kind: "balance", side: side(m.channels), pan: m.pan });
          break;
        // The game can unload a prepared file before the batch flushes.
        // Its setup is then absent, but its routing request still runs.
        case "trackChannels":
          cues.push({ kind: "route", id: m.player, tracks: m.tracks, bus: bus(m.channels) });
          break;
        case "state":
        case "stream":
        case "unlock":
          throw Error("Incomplete sound cue");
      }
    }
    this.#fades = cues.filter((c) => c.kind === "fade");
    return cues.length ? cues : [{ kind: "hold" }];
  }
}
