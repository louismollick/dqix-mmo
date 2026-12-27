import { Movie } from "@dqix/movie/movie";
import { Rom } from "@dqix/rom/rom";
import { treasureTables } from "@dqix/rom/treasure";
import { feed } from "@dqix/sound/feed";

export type Playback = { first: number; last: number; fps: number };

declare class FileReaderSync {
  readAsArrayBuffer(blob: Blob): ArrayBuffer;
}

/** Play only the local title movie. A game starts on the server when a Hero is picked. */
globalThis.onmessage = ({
  data,
}: MessageEvent<{ file: Blob; canvas: OffscreenCanvas; sound: MessagePort }>) => {
  const { file, canvas, sound } = data;
  const reader = new FileReaderSync();
  const rom = new Rom((at, n) => new Uint8Array(reader.readAsArrayBuffer(file.slice(at, at + n))));
  (self as unknown as Worker).postMessage(treasureTables(rom));
  const entry = rom.files[rom.paths.get("data/movie/TD_nouhin_DS_form.mods") ?? -1];
  const ctx = canvas.getContext("2d", { alpha: false });
  if (!entry || !ctx) return;
  const film = new Movie((at, n) => rom.read(entry.start + at, n), entry.end - entry.start);
  // The legacy player's tick 1665 is inside the fade before the music.
  // This player can seek straight to the movie frame at the sound cue.
  const first = 160;
  const draw = (frame: number) =>
    ctx.putImageData(new ImageData(film.frame(frame), film.width, film.height), 0, 0);
  draw(first);
  const play = feed(rom, sound);
  play([
    { type: "start", player: 0, archive: "bgm", sequence: 0, offset: 0, bank: 64 },
    { type: "player", player: 0, parameter: "fade", value: -21 },
  ]);
  globalThis.onmessage = ({ data: frame }: MessageEvent<number>) => draw(frame);
  (self as unknown as Worker).postMessage({
    first,
    last: film.frameCount - 1,
    fps: film.framesPerSecond,
  } satisfies Playback);
};
