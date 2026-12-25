import { Movie } from "@dqix/movie/movie";
import { Rom } from "@dqix/rom/rom";
import { treasureTables } from "@dqix/rom/treasure";

declare class FileReaderSync {
  readAsArrayBuffer(blob: Blob): ArrayBuffer;
}

/** Play only the local title movie. A game starts on the server when a Hero is picked. */
globalThis.onmessage = ({ data }: MessageEvent<{ file: Blob; canvas: OffscreenCanvas }>) => {
  const { file, canvas } = data;
  const reader = new FileReaderSync();
  const rom = new Rom((at, n) => new Uint8Array(reader.readAsArrayBuffer(file.slice(at, at + n))));
  (self as unknown as Worker).postMessage(treasureTables(rom));
  const entry = rom.files[rom.paths.get("data/movie/TD_nouhin_DS_form.mods") ?? -1];
  const ctx = canvas.getContext("2d", { alpha: false });
  if (!entry || !ctx) return;
  const film = new Movie((at, n) => rom.read(entry.start + at, n), entry.end - entry.start);
  const started = performance.now();
  let shown = -1;
  function paint(now: number) {
    const frame = Math.min(
      film.frameCount - 1,
      Math.floor((Math.max(0, now - started) * film.framesPerSecond) / 1000),
    );
    if (frame !== shown) {
      ctx?.putImageData(new ImageData(film.frame(frame), film.width, film.height), 0, 0);
      shown = frame;
    }
    if (frame < film.frameCount - 1) requestAnimationFrame(paint);
  }
  requestAnimationFrame(paint);
};
