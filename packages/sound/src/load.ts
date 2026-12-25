/** Gets what a message needs from the ROM: the server for its silent driver, the client for its mixer. */
import type { Rom } from "@dqix/rom/rom";
import { Archive, wavesOf } from "./archive.ts";
import { assetName } from "./driver.ts";
import type { ArchiveName, SoundMessage } from "./messages.ts";
import { type MixerAssets, noAssets, partName, STREAM_PART } from "./mixer.ts";

export class Loader {
  readonly #rom: Rom;
  readonly #withSamples: boolean;
  readonly #archives = new Map<ArchiveName, Archive>();
  /** Everything loaded so far. The recordings used last are at the end. */
  readonly assets: MixerAssets = noAssets();

  constructor(rom: Rom, withSamples: boolean) {
    this.#rom = rom;
    this.#withSamples = withSamples;
  }

  archive(name: ArchiveName): Archive {
    const archive = this.#archives.get(name) ?? new Archive(this.#rom, name);
    this.#archives.set(name, archive);
    return archive;
  }

  /** Loads what a message needs and isn't there yet. */
  load(message: SoundMessage) {
    if (message.type === "start" || message.type === "prepare") this.#sequence(message);
    else if (message.type === "stream") this.#stream(message.archive, message.stream, message.at);
    else if (message.type === "state") {
      for (const player of message.state.players) if (player) this.#sequence(player);
      for (const channel of message.state.channels)
        for (const sound of [channel.sound, channel.nextSound]) {
          if (sound.type !== "wave" && sound.type !== "stream") continue;
          const { archive, file, index } = parseName(sound.name);
          if (sound.type === "stream") this.#stream(archive, file, channel.position);
          else this.#wave(archive, file, index);
        }
    }
  }

  #sequence({ archive, sequence, bank }: { archive: ArchiveName; sequence: number; bank: number }) {
    const { sequences, banks } = this.assets;
    const from = this.archive(archive);
    const name = assetName(archive, sequence);
    if (!sequences.has(name)) sequences.set(name, from.sequence(sequence));
    const bankName = assetName(archive, bank);
    const loaded = banks.get(bankName) ?? from.bank(bank);
    banks.set(bankName, loaded);
    for (const [slot, wave] of wavesOf(loaded)) {
      const file = loaded.waveArchives[slot];
      if (file !== undefined) this.#wave(archive, file, wave);
    }
  }

  #wave(archive: ArchiveName, file: number, index: number) {
    const { waves } = this.assets;
    const name = assetName(archive, file, index);
    const wave = waves.get(name) ?? this.archive(archive).wave(file, index, this.#withSamples);
    if (!wave) return;
    waves.delete(name);
    waves.set(name, wave);
  }

  #stream(archive: ArchiveName, file: number, at: number) {
    const name = assetName(archive, file);
    this.assets.streams.set(name, this.archive(archive).streamInfo(file));
    if (this.#withSamples) this.loadPart({ stream: name, part: Math.floor(at / STREAM_PART) });
  }

  /** Both sides of a part of a stream, by the stream's asset name. */
  loadPart({ stream, part }: { stream: string; part: number }) {
    const { archive, file } = parseName(stream);
    for (const side of [0, 1])
      this.assets.parts.set(
        partName(stream, part, side),
        this.archive(archive).streamPart(file, side, part * STREAM_PART, STREAM_PART),
      );
  }
}

/** The other way round from `assetName`. */
function parseName(name: string) {
  const [archive, file, index] = name.split("/");
  return { archive: archive as ArchiveName, file: Number(file), index: Number(index) };
}
