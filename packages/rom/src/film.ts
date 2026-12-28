import { type Rom, view } from "./rom.ts";

const CYCLES = 560190;
export type Film = { frames: number; rate: number };
export type FilmStart = { from: number; phase: number; delay: number };

export function filmHeader(rom: Rom, path: string): Film {
  const file = rom.files[rom.paths.get(path) ?? -1];
  if (!file || file.end - file.start < 24) throw Error("Missing movie");
  const header = view(rom.read(file.start, 24));
  const frames = header.getUint32(8, true);
  const rate = header.getUint32(20, true) / 2 ** 24;
  if (!frames || !rate) throw Error("Invalid movie");
  return { frames, rate };
}

/** The header read precedes PlayMovie's first timestamp. Subsequent reads
 * of the timer are on VBlank. Both timestamps truncate to 64 bus cycles. */
export function filmStart(tick: number, blank: number, clock: number): FilmStart {
  const first = Math.floor(clock / CYCLES) * CYCLES;
  return { from: tick - (blank - first) / CYCLES, phase: first % 64, delay: clock - first };
}

export function filmFrame({ rate }: Film, { from, phase, delay }: FilmStart, tick: number) {
  const elapsed = Math.floor((phase + (tick - from) * CYCLES) / 64) - Math.floor((phase + delay) / 64);
  const micros = Math.floor((Math.max(0, elapsed) * 64000) / 33514);
  return Math.floor((micros * rate) / 1000000);
}

/** First tick on which the film is no longer visible (or a subtitle begins). */
export function filmUntil({ rate, frames }: Film, { from, phase, delay }: FilmStart) {
  const micros = Math.ceil((frames * 1000000) / rate);
  const end = Math.ceil((micros * 33514) / 64000) + Math.floor((phase + delay) / 64);
  return from + Math.ceil((end * 64 - phase) / CYCLES);
}
