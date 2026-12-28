import { SoundClock, type SoundState } from "@dqix/sound/clock";
import type { ArchiveName, SoundMessage } from "@dqix/sound/messages";
import { SoundCues } from "./sound-cues.ts";

const ARCHIVES: readonly ArchiveName[] = ["bgm", "se_btl", "se_norm"];

/** Interpret the game's commands on the silent clock, even without a listener. */
export class Sound extends SoundClock {
  messages: SoundMessage[] = [];
  readonly #cues = new SoundCues();

  publish(tick: number, view: DataView, listen = false) {
    return listen || this.messages[0]?.type === "state"
      ? this.#cues.seek(this.state, tick)
      : this.#cues.send(this.messages, tick, view);
  }

  override get state() {
    return super.state;
  }

  override set state(value: SoundState) {
    super.state = value;
    // The listener's pending fades survive a private restore. Cancel them
    // only when we publish a seek or the next change it cannot predict.
    this.messages = [{ type: "state", state: value.driver }];
  }

  override frame() {
    this.messages = [];
    super.frame();
  }

  /** A command of the game, with its arguments as in sound.cpp. */
  command(id: number, a: Int32Array) {
    const message = this.#messageOf(id, a);
    if (!message) return;
    this.receive(message);
    this.messages.push(message);
  }

  #messageOf(id: number, args: Int32Array): SoundMessage | undefined {
    const [a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0] = args;
    switch (id) {
      case 0x00:
      case 0x02: {
        const type = id === 0 ? "start" : "prepare";
        return { type, player: a, archive: archiveOf(b), sequence: c, offset: d, bank: e };
      }
      case 0x01:
        return { type: "stop", player: a };
      case 0x03:
        return { type: "startPrepared", player: a };
      case 0x04:
        return { type: "pause", player: a, paused: b !== 0 };
      case 0x06:
        if (b === 4) return { type: "player", player: a, parameter: "priority", value: c & 0xff };
        if (b === 6) return { type: "player", player: a, parameter: "fade", value: (c << 16) >> 16 };
        break;
      case 0x07:
        if (c === 0xc) return { type: "trackPitch", player: a & 0xff, tracks: b, pitch: (d << 16) >> 16 };
        break;
      case 0x09:
        return { type: "trackChannels", player: a, tracks: b, channels: c };
      case 0x0d:
        return a ? { type: "stopChannels", channels: a } : undefined;
      case 0x14:
        return { type: "channelVolume", channels: a, volume: b, shift: c };
      case 0x15:
        return { type: "channelPan", channels: a, pan: b };
      case 0x17:
        return { type: "masterVolume", volume: a };
      case 0x19: // where the mixer's output goes: only matters to captures
        return undefined;
      case 0x1a:
        return { type: "lock", channels: a };
      case 0x1b:
        return { type: "unlock", channels: a };
      case 0x100: {
        // All of the game's streams are in the music archive.
        const stream = this.loader.archive("bgm").streamFile(b);
        const side = c === 0 ? 0 : 1;
        return {
          type: "stream",
          channel: a,
          archive: "bgm",
          stream,
          side,
          at: d,
          timer: e,
          volume: f,
          shift: g,
          pan: h,
        };
      }
      case 0x101: {
        const archive = archiveOf(a);
        const file = c < 0 ? b : this.loader.archive(archive).bank(b).waveArchives[c];
        return file === undefined ? undefined : { type: "unload", archive, file };
      }
    }
    console.warn(`a sound command nobody knows: ${id.toString(16)}`, a, b, c, d);
  }
}

function archiveOf(index: number): ArchiveName {
  const name = ARCHIVES[index];
  if (!name) throw new Error(`no sound archive ${index}`);
  return name;
}
