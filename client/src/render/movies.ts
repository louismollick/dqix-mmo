/**
 * The game's movies, played from the player's ROM. The game itself only says which files the two screens show
 * and which frame it is at.
 */
import { Movie } from "@dqix/movie/movie";
import type { Rom } from "@dqix/rom/rom";
import type { Movie as Playing } from "@dqix/wire/picture";
import { FlatPicture, HEIGHT, type ShownLetter, WIDTH } from "./flat.ts";
import type { GameFont } from "./fonts.ts";

/** Subtitles stand here, centred; the first of two lines above it. */
const TEXT = { FONT: 1, BOTTOM: 168, LINE: 14 };
const WHITE = 0x3f3f3f;

type Player = { path: string; movie: Movie; picture: FlatPicture; frame: number; subtitle: string };

/** Makes the movie's pictures, in the form of a 2D chip's. One serves both screens. */
export class Movies {
  private upper: Player | undefined;
  private lower: Player | undefined;

  constructor(
    private readonly rom: Rom,
    /** The game's fonts (fonts.ts), for the subtitles. */
    private readonly fonts: readonly GameFont[],
  ) {}

  /** The movie's picture on each screen that has one. */
  show(playing: Playing | null) {
    this.upper = this.play(this.upper, playing?.upper, playing, false);
    this.lower = this.play(this.lower, playing?.lower, playing, true);
    return { upper: this.upper?.picture, lower: this.lower?.picture };
  }

  private play(was: Player | undefined, path: string | undefined, playing: Playing | null, isLower: boolean) {
    if (!path || !playing) return undefined;
    const player = was?.path === path ? was : this.open(path);
    if (!player) return undefined;
    const { movie, picture } = player;
    const frame = Math.max(0, Math.min(playing.frame, movie.frameCount - 1));
    const { text, visible } = playing.subtitle;
    const subtitle = playing.subtitle.isLower === isLower ? `${visible} ${text}` : "";
    if (frame === player.frame && subtitle === player.subtitle) return player;
    if (frame !== player.frame) {
      const pixels = movie.frame(frame);
      for (let i = 0, at = 0; i < WIDTH * HEIGHT; i++, at += 4)
        picture.front[i] =
          ((pixels[at] ?? 0) >> 2) |
          (((pixels[at + 1] ?? 0) >> 2) << 8) |
          (((pixels[at + 2] ?? 0) >> 2) << 16);
    }
    picture.letters = subtitle ? this.lettersOf(text, visible) : [];
    picture.bareFront.set(picture.front);
    picture.version++;
    return Object.assign(player, { frame, subtitle });
  }

  private open(path: string): Player | undefined {
    const file = this.rom.files[this.rom.paths.get(path.replace(/^\//, "")) ?? -1];
    if (!file) return undefined;
    const movie = new Movie(
      (offset, length) => this.rom.read(file.start + offset, length),
      file.end - file.start,
    );
    return { path, movie, picture: new FlatPicture(), frame: -1, subtitle: "" };
  }

  /** The letters of a subtitle that are to be seen yet. */
  private lettersOf(text: string, visible: number): ShownLetter[] {
    const glyphs = this.fonts[TEXT.FONT]?.glyphs ?? [];
    const lines = text.split(/\n|\\n/);
    const letters: ShownLetter[] = [];
    let count = 0;
    lines.forEach((line, i) => {
      // a sign that has no letter is written as its name in brackets
      const signs = (line.match(/<[^>]+>|./g) ?? []).map((code) => glyphs.findIndex((g) => g.code === code));
      const widthOf = (glyph: number) => (glyphs[glyph]?.width ?? 4) + 1;
      let x = (WIDTH - signs.reduce((sum, glyph) => sum + widthOf(glyph), 0)) >> 1;
      const y = TEXT.BOTTOM - (lines.length - 1 - i) * TEXT.LINE;
      for (const glyph of signs) {
        const left = glyphs[glyph]?.left ?? 0;
        if (count++ < visible && glyphs[glyph]?.ink)
          letters.push({
            ...{ font: TEXT.FONT, glyph, x: x + left, y, colour: WHITE },
            ...{ shown: WHITE, outline: 0, through: 0, place: 0, isSprite: false },
          });
        x += widthOf(glyph);
      }
    });
    return letters;
  }
}
