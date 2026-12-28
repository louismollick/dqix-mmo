/**
 * The end of the sound that has the ROM: runs in the worker that reads it,
 * and sends the audio worklet the local driver's requests, each with the parts of
 * the ROM it needs.
 */
import type { Rom } from "@dqix/rom/rom";
import { Loader } from "./load.ts";
import type { SoundMessage } from "./messages.ts";
import { type MixerAssets, noAssets, type StreamPart } from "./mixer.ts";

/** What the worklet gets: `messages` can be played once `added` is in and `dropped` is out. */
export type Delivery = { added: MixerAssets; dropped: string[]; messages: SoundMessage[] };

/** Decoded recordings kept in the worklet for the next time, in bytes. A song uses 2 MB at most. */
const KEPT = 16 << 20;

/** `port` leads to the worklet. Call the result with the messages of a frame, in order. */
export function feed(rom: Rom, port: MessagePort) {
  const loader = new Loader(rom, true);
  const { assets } = loader;
  const sent = new Set<string>();
  /** What the players started last with: never dropped, as it may be playing. */
  const inUse = new Map<number, SoundMessage>();
  let kept = 0;

  const deliver = (messages: SoundMessage[]) => {
    const added = noAssets();
    const buffers: ArrayBufferLike[] = [];
    const take = <T>(from: Map<string, T>, to: Map<string, T>, isNew: (asset: T) => void = () => {}) => {
      for (const [name, asset] of from) {
        if (sent.has(name)) continue;
        sent.add(name);
        to.set(name, asset);
        isNew(asset);
      }
    };
    take(assets.sequences, added.sequences);
    take(assets.banks, added.banks);
    take(assets.streams, added.streams);
    take(assets.waves, added.waves, ({ samples }) => {
      if (!samples) return;
      kept += samples.byteLength;
      buffers.push(samples.buffer);
    });
    for (const [name, samples] of assets.parts) {
      added.parts.set(name, samples);
      buffers.push(samples.buffer);
    }
    assets.parts.clear();
    const delivery: Delivery = { added, dropped: drop(), messages };
    port.postMessage(delivery, buffers as ArrayBuffer[]);
  };

  /** The recordings that were used longest ago, when there are too many. */
  const drop = () => {
    const dropped: string[] = [];
    if (kept <= KEPT) return dropped;
    for (const message of inUse.values()) loader.load(message);
    for (const [name, { length, wide }] of assets.waves) {
      if (kept <= KEPT) break;
      kept -= wide ? length * 2 : length;
      assets.waves.delete(name);
      sent.delete(name);
      dropped.push(name);
    }
    return dropped;
  };

  port.onmessage = ({ data }: MessageEvent<StreamPart>) => {
    loader.loadPart(data);
    deliver([]);
  };

  return (messages: SoundMessage[]) => {
    for (const message of messages) {
      loader.load(message);
      if (message.type === "state") {
        inUse.clear();
        message.state.players.forEach((current, player) => {
          if (!current) return;
          const { archive, sequence, offset, bank } = current;
          inUse.set(player, { type: "start", player, archive, sequence, offset, bank });
        });
      } else if (message.type === "start" || message.type === "prepare") inUse.set(message.player, message);
    }
    if (messages.length) deliver(messages);
  };
}
