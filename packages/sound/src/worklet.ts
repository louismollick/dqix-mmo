/** The audio worklet's module: plays what `feed` sends. */
import type { Delivery } from "./feed.ts";
import { Mixer, noAssets } from "./mixer.ts";

// (TypeScript doesn't know what a worklet has)
declare class AudioWorkletProcessor {
  readonly port: MessagePort;
}
declare function registerProcessor(name: string, processor: new () => AudioWorkletProcessor): void;

registerProcessor(
  "dqix-sound",
  class extends AudioWorkletProcessor {
    readonly #assets = noAssets();
    readonly #mixer = new Mixer(this.#assets);
    #feed: MessagePort | null | undefined;

    constructor() {
      super();
      // The page sends the feed port on startup and null on shutdown.
      this.port.onmessage = ({ data }: MessageEvent<MessagePort | null>) => {
        this.#feed?.close();
        this.#feed = data;
        if (!data) return;
        data.onmessage = (event: MessageEvent<Delivery>) => this.#receive(event.data);
      };
    }

    #receive({ added, dropped, messages }: Delivery) {
      const put = <T>(from: Map<string, T>, to: Map<string, T>) => {
        for (const [name, asset] of from) to.set(name, asset);
      };
      put(added.sequences, this.#assets.sequences);
      put(added.banks, this.#assets.banks);
      put(added.waves, this.#assets.waves);
      put(added.streams, this.#assets.streams);
      put(added.parts, this.#assets.parts);
      for (const name of dropped) this.#assets.waves.delete(name);
      for (const message of messages) this.#mixer.receive(message);
    }

    process(_: Float32Array[][], [output]: Float32Array[][]) {
      if (this.#feed === null) {
        this.port.postMessage(null);
        return false;
      }
      const [left, right] = output ?? [];
      if (left && right) this.#mixer.render(left, right);
      for (const part of this.#mixer.missingParts()) this.#feed?.postMessage(part);
      return true;
    }
  },
);
