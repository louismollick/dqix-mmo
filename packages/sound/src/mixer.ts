/** The DS's sound hardware: plays the driver's channels, 32728 samples a second. */
import type { Wave } from "./archive.ts";
import { type Assets, type Channel, CLOCKS_PER_UPDATE, Driver } from "./driver.ts";
import type { SoundMessage } from "./messages.ts";

export const SAMPLE_RATE = 33513982 / 1024;
const CLOCKS_PER_SAMPLE = 512;

/** Streams come in parts: this many samples each. */
export const STREAM_PART = 1 << 16;
/** A part of a stream by the stream's name, the part's number and the side. */
export const partName = (stream: string, part: number, side: number) => `${stream}#${part}.${side}`;

export type StreamPart = { stream: string; part: number };

export type MixerAssets = Assets & { parts: Map<string, Int8Array> };
export const noAssets = (): MixerAssets => ({
  sequences: new Map(),
  banks: new Map<string, never>(),
  waves: new Map<string, Wave>(),
  streams: new Map(),
  parts: new Map(),
});

export class Mixer {
  readonly driver: Driver;
  readonly #assets: MixerAssets;
  /** Clocks until the driver's next update. */
  #untilUpdate = 0;
  #noise = 0x7fff;
  /** Parts of streams that were asked for. */
  readonly #asked = new Set<string>();

  constructor(assets: MixerAssets) {
    this.#assets = assets;
    this.driver = new Driver(assets);
  }

  receive(message: SoundMessage) {
    this.driver.receive(message);
  }

  /** Writes the next samples, from -1 to 1. */
  render(left: Float32Array, right: Float32Array) {
    left.fill(0);
    right.fill(0);
    let at = 0;
    while (at < left.length) {
      if (this.#untilUpdate <= 0) {
        this.driver.update();
        this.#untilUpdate += CLOCKS_PER_UPDATE;
      }
      const count = Math.min(left.length - at, Math.ceil(this.#untilUpdate / CLOCKS_PER_SAMPLE));
      for (const channel of this.driver.state.channels)
        if (channel.isPlaying) this.#play(channel, left, right, at, count);
      at += count;
      this.#untilUpdate -= count * CLOCKS_PER_SAMPLE;
    }
    for (const side of [left, right])
      for (let i = 0; i < side.length; i++) side[i] = Math.min(Math.max(side[i] ?? 0, -1), 1);
  }

  /** The parts of streams that play soon and weren't asked for yet. Forgets those that have played. */
  missingParts(): StreamPart[] {
    const missing: StreamPart[] = [];
    const near = new Set<string>();
    for (const { sound, position } of this.driver.state.channels) {
      if (sound.type !== "stream") continue;
      const { length } = this.#assets.streams.get(sound.name) ?? { length: 0 };
      const now = Math.floor(position / STREAM_PART);
      for (let part = now; part <= now + 1 && part * STREAM_PART < length; part++) {
        const name = partName(sound.name, part, sound.side);
        near.add(name);
        if (this.#assets.parts.has(name) || this.#asked.has(name)) continue;
        // (a part comes with both its sides)
        for (const side of [0, 1]) this.#asked.add(partName(sound.name, part, side));
        missing.push({ stream: sound.name, part });
      }
    }
    for (const name of this.#assets.parts.keys()) if (!near.has(name)) this.#assets.parts.delete(name);
    for (const name of this.#asked)
      if (!near.has(name) || this.#assets.parts.has(name)) this.#asked.delete(name);
    return missing;
  }

  /** Adds `count` samples of a channel. */
  #play(channel: Channel, left: Float32Array, right: Float32Array, from: number, count: number) {
    const { volume, shift, pan, timer } = channel.output;
    // (127 counts as 128 everywhere)
    const full = (n: number) => (n === 127 ? 128 : n) / 128;
    const gain = (full(volume) * full(this.driver.state.masterVolume)) / (1 << shift);
    const { sound } = channel;
    if (gain === 0) {
      const passed = channel.clocks + count * CLOCKS_PER_SAMPLE;
      channel.position += Math.floor(passed / timer);
      channel.clocks = passed % timer;
      return this.driver.keepInside(channel);
    }
    if (sound.type === "square" || sound.type === "noise")
      return this.#generate(channel, left, right, from, count, gain);

    let samples: Int8Array | Int16Array | undefined;
    let first = 0; // the position samples[0] is for
    let { position, clocks } = channel;
    if (sound.type === "stream") {
      const part = Math.floor(position / STREAM_PART);
      samples = this.#assets.parts.get(partName(sound.name, part, sound.side));
      first = part * STREAM_PART;
    } else samples = this.#assets.waves.get(sound.name)?.samples;
    const wave = sound.type === "wave" ? this.#assets.waves.get(sound.name) : undefined;
    const end = wave ? wave.length : first + STREAM_PART;
    const loop = wave ? wave.loop : -1;
    const scale = gain / (samples instanceof Int8Array ? 128 : 32768);
    const toLeft = scale * (1 - full(pan));
    const toRight = scale * full(pan);
    for (let i = from; i < from + count; i++) {
      if (position >= end) {
        if (loop >= 0 && loop < end) position = loop + ((position - loop) % (end - loop));
        else if (sound.type === "stream") {
          // The part ended: the rest is in the next one.
          channel.position = position;
          channel.clocks = clocks;
          this.driver.keepInside(channel);
          if (channel.isPlaying) this.#play(channel, left, right, i, from + count - i);
          return;
        } else break;
      }
      const sample = samples?.[position - first];
      if (sample !== undefined) {
        left[i] = (left[i] ?? 0) + sample * toLeft;
        right[i] = (right[i] ?? 0) + sample * toRight;
      }
      clocks += CLOCKS_PER_SAMPLE;
      if (clocks >= timer) {
        const steps = Math.floor(clocks / timer);
        position += steps;
        clocks -= steps * timer;
      }
    }
    channel.position = position;
    channel.clocks = clocks;
    this.driver.keepInside(channel);
  }

  /** The channels that make their own sound: square waves and noise. */
  #generate(
    channel: Channel,
    left: Float32Array,
    right: Float32Array,
    from: number,
    count: number,
    gain: number,
  ) {
    const { pan, timer } = channel.output;
    const toRight = gain * ((pan === 127 ? 128 : pan) / 128);
    const toLeft = gain - toRight;
    const { sound } = channel;
    for (let i = from; i < from + count; i++) {
      const isHigh =
        sound.type === "square"
          ? sound.duty < 7 && (channel.position & 7) >= 7 - sound.duty
          : !(this.#noise & 0x8000);
      left[i] = (left[i] ?? 0) + (isHigh ? toLeft : -toLeft);
      right[i] = (right[i] ?? 0) + (isHigh ? toRight : -toRight);
      channel.clocks += CLOCKS_PER_SAMPLE;
      for (; channel.clocks >= timer; channel.clocks -= timer) {
        channel.position++;
        // A 15-bit shift register; bit 15 keeps what fell out.
        const out = this.#noise & 1;
        if (sound.type === "noise") this.#noise = ((this.#noise & 0x7fff) >> 1) ^ (out ? 0xe000 : 0);
      }
    }
  }
}
