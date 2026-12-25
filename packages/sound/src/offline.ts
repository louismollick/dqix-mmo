/**
 * Plays one thing of the ROM by its number, without a browser:
 *   bun src/offline.ts <rom> <bgm|se_btl|se_norm> <song 1 | effect 100.3 | stream 154> <seconds> <out.wav>
 */
import { readFileSync, writeFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { Loader } from "./load.ts";
import type { ArchiveName, SoundMessage } from "./messages.ts";
import { Mixer, SAMPLE_RATE } from "./mixer.ts";

/** What the server would send to play something, by the numbers the game has for it. */
export function messagesFor(
  loader: Loader,
  name: ArchiveName,
  kind: "song" | "effect" | "stream",
  id: number,
  index = 0,
): SoundMessage[] {
  const archive = loader.archive(name);
  if (kind === "song") return archive.start(archive.song(id), 0);
  if (kind === "effect") {
    const effect = archive.effects(id)[index];
    if (!effect) throw new Error(`no effect ${index} in group ${id}`);
    return archive.start(effect, 0);
  }
  const stream = archive.streamFile(id);
  const { channels, timer } = archive.streamInfo(stream);
  const start = { type: "stream", archive: name, stream, at: 0, timer, volume: 127, shift: 0 } as const;
  if (channels === 1)
    return [
      { type: "lock", channels: 1 },
      { ...start, channel: 0, side: 0, pan: 64 },
    ];
  return [
    { type: "lock", channels: 3 },
    { ...start, channel: 0, side: 0, pan: 0 },
    { ...start, channel: 1, side: 1, pan: 127 },
  ];
}

/** The first seconds of what the messages start, as the worklet plays it. */
export function render(loader: Loader, messages: SoundMessage[], seconds: number) {
  const mixer = new Mixer(loader.assets);
  for (const message of messages) {
    loader.load(message);
    mixer.receive(message);
  }
  const left = new Float32Array(Math.round(seconds * SAMPLE_RATE));
  const right = new Float32Array(left.length);
  // (in the worklet's own pieces, as streams get their next parts in between)
  for (let at = 0; at < left.length; at += 128) {
    mixer.render(left.subarray(at, at + 128), right.subarray(at, at + 128));
    for (const part of mixer.missingParts()) loader.loadPart(part);
  }
  return { left, right };
}

function wav(left: Float32Array, right: Float32Array): Uint8Array {
  const out = new DataView(new ArrayBuffer(44 + left.length * 4));
  const text = (at: number, s: string) => {
    for (let i = 0; i < 4; i++) out.setUint8(at + i, s.charCodeAt(i));
  };
  text(0, "RIFF");
  out.setUint32(4, out.byteLength - 8, true);
  text(8, "WAVE");
  text(12, "fmt ");
  out.setUint32(16, 16, true);
  out.setUint16(20, 1, true);
  out.setUint16(22, 2, true);
  out.setUint32(24, Math.round(SAMPLE_RATE), true);
  out.setUint32(28, Math.round(SAMPLE_RATE) * 4, true);
  out.setUint16(32, 4, true);
  out.setUint16(34, 16, true);
  text(36, "data");
  out.setUint32(40, left.length * 4, true);
  for (let i = 0; i < left.length; i++) {
    out.setInt16(44 + i * 4, (left[i] ?? 0) * 32767, true);
    out.setInt16(46 + i * 4, (right[i] ?? 0) * 32767, true);
  }
  return new Uint8Array(out.buffer);
}

if (import.meta.main) {
  const [path = "", archive, kind, id = "", seconds, to = ""] = process.argv.slice(2);
  const bytes = readFileSync(path);
  const loader = new Loader(new Rom((offset, length) => bytes.subarray(offset, offset + length)), true);
  const [first = 0, index] = id.split(".").map(Number);
  const messages = messagesFor(
    loader,
    archive as ArchiveName,
    kind as "song" | "effect" | "stream",
    first,
    index,
  );
  const { left, right } = render(loader, messages, Number(seconds));
  writeFileSync(to, wav(left, right));
}
