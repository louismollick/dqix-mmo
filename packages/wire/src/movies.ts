import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import type { Movie } from "./picture.ts";

export type MovieCue = {
  upper: number;
  lower: number;
  frame: number;
  subtitle: { line: number; breaks: number[]; visible: number; isLower: boolean };
};

/** Both peers have the same ROM. Number the movies and lines locally, reserving zero for none. */
export class Movies {
  readonly #paths = [""];
  readonly #lines = [""];
  #loaded = false;

  constructor(private readonly rom: Rom) {
    for (const path of rom.paths.keys()) if (path.endsWith(".mods")) this.#paths.push(path);
  }

  #subtitles() {
    if (!this.#loaded) {
      for (const archive of ["str_jop", "str_jvs"]) {
        for (const read of unfold(this.rom.file(`data/bin/menu/${archive}.gp2`))) {
          const script = read()[0];
          if (!script) throw new Error("Missing subtitle script");
          const table = view(script);
          const start = table.getUint32(4, true);
          const size = table.getUint32(8, true);
          if (start + size > script.length) throw new Error("Invalid subtitle table");
          this.#lines.push(
            ...latin1(script.subarray(start, start + size))
              .split("\0")
              .filter(Boolean),
          );
        }
      }
      this.#loaded = true;
    }
    return this.#lines;
  }

  cue({ upper, lower, frame, subtitle: { text, visible, isLower } }: Movie): MovieCue {
    // The game inserts line breaks after measuring the text. Preserve the author's literal \n escapes.
    const breaks = Array.from(text.matchAll(/\n/g), (m) => m.index);
    const line = text ? this.#subtitles().indexOf(text.replaceAll("\n", "")) : 0;
    const top = this.#paths.indexOf(upper);
    const bottom = this.#paths.indexOf(lower);
    if (line < 0 || top < 0 || bottom < 0) throw new Error("Unrecognized movie or subtitle");
    return { upper: top, lower: bottom, frame, subtitle: { line, breaks, visible, isLower } };
  }

  resolve({ upper, lower, frame, subtitle: { line, breaks, visible, isLower } }: MovieCue): Movie {
    const top = this.#paths[upper];
    const bottom = this.#paths[lower];
    let text = line ? this.#subtitles()[line] : "";
    if (text === undefined || top === undefined || bottom === undefined) throw new Error("Invalid movie cue");
    for (const at of breaks) text = `${text.slice(0, at)}\n${text.slice(at)}`;
    return { upper: top, lower: bottom, frame, subtitle: { text, visible, isLower } };
  }
}
