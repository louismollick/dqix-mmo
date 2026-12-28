import { type Film, type FilmStart, filmFrame, filmHeader, filmUntil } from "@dqix/rom/film";
import { kerning, readFont } from "@dqix/rom/glyph";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Movie } from "./picture.ts";

export type MovieCue = FilmStart & {
  upper: number;
  lower: number;
  script: "str_jop" | "str_jvs" | null;
  language: number;
};

export type MovieStart = Omit<MovieCue, "upper" | "lower"> & { upper: string; lower: string };

type Line = { first: number; end: number; isLower: boolean; text: string };

/** The subtitle scripts have only a count and rows of four arguments. */
function subtitles(rom: Rom, script: string, language: number) {
  const member = (script === "str_jop" ? [1, 2, 4, 0, 3] : [3, 4, 1, 2, 0])[language - 1];
  const bytes =
    member === undefined ? undefined : unfold(rom.file(`data/bin/menu/${script}.gp2`))[member]?.()[0];
  if (!bytes) throw Error("Missing subtitles");
  const data = view(bytes);
  const word = (at: number) => data.getUint32(at, true);
  const strings = word(4);
  const count = word(36);
  if (40 + count * 20 > strings || strings + word(8) > bytes.length) throw Error("Invalid subtitles");
  const wrap = wrapper(rom);
  return Array.from({ length: count }, (_, i): Line => {
    const at = 40 + i * 20;
    const start = strings + word(at + 16);
    const end = bytes.indexOf(0, start);
    if (word(at) !== 0x15040067 || end < start || end >= strings + word(8)) throw Error("Invalid subtitle");
    return {
      first: word(at + 4),
      end: word(at + 8),
      isLower: !!word(at + 12),
      text: wrap(latin1(bytes.subarray(start, end))),
    };
  });
}

// WrapMessageText measures the ink before adding the trailing pixel. A
// literal backslash-n is authored and counts as two bytes during reveal.
function wrapper(rom: Rom) {
  const table = rom.file("data/pack_lv5/fi_me.bin");
  const glyphs = readFont(table, rom.file("data/pack_lv5/fd_me.bin"));
  const kern = kerning(table);
  return (input: string) => {
    let output = "",
      previous = 255,
      width = 0,
      split = 0,
      used = 0;
    for (const code of input.match(/\\n|<[^>]+>|./g) ?? []) {
      if (code === "\\n") {
        output += code;
        previous = 255;
        split = output.length;
        width = used = 0;
        continue;
      }
      const index = glyphs.findIndex((g) => g.code === code);
      const glyph = glyphs[index];
      if (glyph) {
        const advance = glyph.width + (kern.get(previous | (index << 8)) ?? 0);
        if (split && width + advance > 227) {
          output = `${output.slice(0, split)}\n${output.slice(split)}`;
          width -= used;
        }
        previous = index;
        width += advance + 1;
      } else width += 4;
      output += code;
      if (!glyph || code === "-") {
        split = output.length;
        used = width;
      }
    }
    return output;
  };
}

export class Movies {
  readonly #paths = [""];
  readonly #films = new Map<string, Film>();
  readonly #lines = new Map<string, Line[]>();

  constructor(private readonly rom: Rom) {
    for (const path of rom.paths.keys()) if (path.endsWith(".mods")) this.#paths.push(path);
  }

  cue(start: MovieStart): MovieCue {
    return { ...start, upper: this.id(start.upper), lower: this.id(start.lower) };
  }

  private id(path: string) {
    const id = this.#paths.indexOf(path);
    if (id < 0) throw Error("Unknown movie");
    return id;
  }

  resolve(cue: MovieCue, tick: number): Movie | null {
    const { script, language } = cue;
    const upper = this.#paths[cue.upper],
      lower = this.#paths[cue.lower];
    if (
      upper === undefined ||
      lower === undefined ||
      !(upper || lower) ||
      (script !== null && script !== "str_jop" && script !== "str_jvs") ||
      !Number.isSafeInteger(cue.from) ||
      cue.from > tick ||
      !Number.isInteger(cue.delay) ||
      cue.delay < 0 ||
      cue.delay >= 560190 ||
      !Number.isInteger(cue.phase) ||
      cue.phase < 0 ||
      cue.phase >= 64 ||
      !Number.isInteger(language) ||
      language < 1 ||
      language > 5
    )
      throw Error("Invalid movie cue");
    const path = upper || lower;
    const film = this.#films.get(path) ?? filmHeader(this.rom, path);
    this.#films.set(path, film);
    const frame = filmFrame(film, cue, tick);
    if (frame >= film.frames) return null;
    let line: Line | undefined;
    if (script) {
      const key = script + language;
      const lines = this.#lines.get(key) ?? subtitles(this.rom, script, language);
      this.#lines.set(key, lines);
      line = lines.find((row) => row.first <= frame && frame < row.end);
    }
    const text = line?.text ?? "";
    const visible = line
      ? Math.min(text.length, 4 * (tick - filmUntil({ ...film, frames: line.first }, cue)))
      : 0;
    return { upper, lower, frame, subtitle: { text, visible, isLower: line?.isLower ?? false } };
  }
}
