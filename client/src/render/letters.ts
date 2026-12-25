/**
 * Finds the letters in the game's 2D pictures and textures. The game draws its text dot by dot into them;
 * here each letter is recognised by its exact shape, and taken out, so that it can be drawn again smooth and
 * sharp (ink.ts). What isn't recognised stays as the game drew it.
 */
import { type GameFont, type Glyph, ROWS } from "./fonts.ts";

export type Letter = {
  font: number;
  /** In GameFont.glyphs. */
  glyph: number;
  /** Where its first column with ink is, and its top row (of 12). */
  x: number;
  y: number;
  /** Its colour, as in the picture. */
  colour: number;
  /** If it has an outline, where in the picture one of the outline's dots is (set by `remove`). */
  outlineAt?: number;
};

/** A step along the columns of the glyphs that start alike. */
type Node = { next: Map<number, Node>; font: number; glyph: number; pair?: { glyph: number; at: number } };
const newNode = (): Node => ({ next: new Map(), font: -1, glyph: -1 });

/** Letters the game puts so close together that no empty column is between them. */
const PAIRS = ["Lv", "r,"];

/** The dots of a picture, 0 where there is nothing. */
export type Dots = Uint16Array | Uint32Array;

/** The ink letters and digits need together to be believed; a dot or a dash may be anything. */
const SURE = 7;
/** Whether a shape is rather a letter than a part of some picture. */
const isSure = (glyph: Glyph) =>
  glyph.columns.length > 1 && (glyph.text ? /[\p{L}\p{N}?]/u.test(glyph.text) : glyph.ink > 20);
/** How far apart letters of one text may be: a space, and what is between words that are spread out. */
const GAP = 12;

/** Knows the fonts' shapes. One serves everything. */
export class LetterFinder {
  /** By the first column's dots from its first one down: how far that is below the letter's top, and the rest. */
  private readonly starts: { below: number; node: Node }[][] = Array.from({ length: 1 << ROWS }, () => []);

  constructor(readonly fonts: readonly GameFont[]) {
    const roots = new Map<number, Node>();
    const add = (columns: readonly number[]): Node | undefined => {
      const [first, ...rest] = columns;
      if (!first) return undefined;
      let node: Node = roots.get(first) ?? newNode();
      roots.set(first, node);
      for (const column of rest) {
        const next: Node = node.next.get(column) ?? newNode();
        node.next.set(column, next);
        node = next;
      }
      return node;
    };
    fonts.forEach(({ glyphs }, font) => {
      glyphs.forEach(({ columns }, glyph) => {
        const node = add(columns);
        // two fonts can share a shape, a full stop: either will do
        if (node && node.glyph < 0) Object.assign(node, { font, glyph });
      });
      for (const pair of PAIRS) {
        const [glyph = -1, then = -1] = [...pair].map((text) => glyphs.findIndex((g) => g.text === text));
        const [a, b] = [glyphs[glyph], glyphs[then]];
        const node = a && b && add([...a.columns, ...b.columns]);
        if (node && node.glyph < 0)
          Object.assign(node, { font, glyph, pair: { glyph: then, at: a.columns.length } });
      }
    });
    for (const [first, node] of roots) {
      const below = 31 - Math.clz32(first & -first);
      const wanted = first >> below;
      const seen = (1 << (ROWS - below)) - 1;
      for (let dots = 0; dots < this.starts.length; dots++)
        if ((dots & seen) === wanted) this.starts[dots]?.push({ below, node });
    }
  }

  glyphOf(letter: Letter): Glyph {
    const glyph = this.fonts[letter.font]?.glyphs[letter.glyph];
    if (!glyph) throw new Error("no such glyph");
    return glyph;
  }

  /** The text in a picture: the letters whose top row lies from `from` to before `to`. */
  find(picture: Dots, width: number, height: number, { from = 1 - ROWS, to = height } = {}): Letter[] {
    const dots = withoutLines(picture, width);
    const letters = this.choose(this.shapes(dots, width, height, from, to), dots, width, height);
    if (letters.length === 0) return letters;
    // where lines overlap, some of a line's letters are only seen once the others' are gone
    for (const letter of letters) this.eachDot(letter, width, height, (i) => (dots[i] = 0));
    const lineOf = ({ y, colour }: Letter) => `${y} ${colour}`;
    const lines = new Set(letters.map(lineOf));
    for (const letter of this.shapes(dots, width, height, from, to))
      if (lines.has(lineOf(letter)) && isSure(this.glyphOf(letter))) letters.push(letter);
    return letters;
  }

  /** The letter that is all there is in its colour: the game's texture for one letter of a text in 3D. */
  findAlone(picture: Dots, width: number, height: number): Letter | undefined {
    return this.shapes(picture, width, height, 1, 2).find((letter) => {
      let ink = 0;
      for (const dot of picture) if (dot === letter.colour) ink++;
      return ink === this.glyphOf(letter).ink;
    });
  }

  /** Everything shaped like a letter. */
  private shapes(dots: Dots, width: number, height: number, from: number, to: number): Letter[] {
    /** The dots of one colour in a column, `rows` from `top` down. */
    const column = (x: number, top: number, rows: number, colour: number) => {
      if (x < 0 || x >= width) return 0;
      let out = 0;
      const last = Math.min(rows, height - top);
      for (let row = Math.max(0, -top), i = (top + row) * width + x; row < last; row++, i += width)
        if (dots[i] === colour) out |= 1 << row;
      return out;
    };
    const found: Letter[] = [];
    const ALL = (1 << ROWS) - 1;
    for (let y = Math.max(0, from); y < Math.min(height, to + ROWS); y++)
      for (let x = 0, i = y * width; x < width; x++, i++) {
        const colour = dots[i];
        if (!colour || (x > 0 && dots[i - 1] === colour) || (y > 0 && dots[i - width] === colour)) continue;
        // The letter's top may be up to 11 rows higher: the columns are read once for all of these.
        const high = y - ROWS + 1;
        const own = column(x, high, 2 * ROWS - 1, colour);
        const starts = this.starts[own >> (ROWS - 1)] ?? [];
        if (starts.length === 0) continue;
        const before = column(x - 1, high, 2 * ROWS - 1, colour);
        const second = column(x + 1, high, 2 * ROWS - 1, colour);
        for (const { below, node } of starts) {
          const top = y - below;
          const shift = ROWS - 1 - below;
          if (top < from || top >= to) continue;
          if ((before >> shift) & ALL || (own >> shift) & ((1 << below) - 1)) continue;
          let best: Node | undefined;
          let at: Node | undefined = node;
          for (let k = 1; at; k++) {
            const next = k === 1 ? (second >> shift) & ALL : column(x + k, top, ROWS, colour);
            if (!next && at.glyph >= 0) best = at;
            at = at.next.get(next);
          }
          if (!best) continue;
          const { font, glyph, pair } = best;
          found.push({ font, glyph, x, y: top, colour });
          if (pair) found.push({ font, glyph: pair.glyph, x: x + pair.at, y: top, colour });
        }
      }
    return found;
  }

  /**
   * Of all shapes found, those that are text. There must be real letters among them, and not much else of
   * their colour in between (or it is a picture of text, with some shapes alike). Where two claim the same
   * dots, the longer text wins.
   */
  private choose(found: Letter[], dots: Dots, width: number, height: number): Letter[] {
    const lines = new Map<string, Letter[]>();
    for (const letter of found) {
      const key = `${letter.y} ${letter.colour}`;
      const line = lines.get(key);
      if (line) line.push(letter);
      else lines.set(key, [letter]);
    }
    const texts: { letters: Letter[]; sure: number; ink: number; end: number }[] = [];
    for (const line of lines.values()) {
      line.sort((a, b) => a.x - b.x);
      let text: (typeof texts)[number] | undefined;
      for (const letter of line) {
        const glyph = this.glyphOf(letter);
        if (!text || letter.x - text.end > GAP) {
          text = { letters: [], sure: 0, ink: 0, end: 0 };
          texts.push(text);
        }
        text.letters.push(letter);
        text.ink += glyph.ink;
        if (isSure(glyph)) text.sure += glyph.ink;
        text.end = Math.max(text.end, letter.x + glyph.columns.length);
      }
    }
    texts.sort((a, b) => b.sure - a.sure);
    const chosen: Letter[] = [];
    const taken = new Set<number>();
    for (const { letters, sure, ink, end } of texts) {
      const [first] = letters;
      if (sure < SURE || !first) continue;
      let all = 0;
      for (let y = Math.max(0, first.y); y < Math.min(height, first.y + ROWS); y++)
        for (let x = Math.max(0, first.x - 2); x < Math.min(width, end + 2); x++)
          if (dots[y * width + x] === first.colour) all++;
      if (ink < all * 0.85) continue;
      for (const letter of letters) {
        let isTaken = false;
        this.eachDot(letter, width, height, (i) => {
          isTaken ||= taken.has(i);
        });
        if (isTaken) continue;
        this.eachDot(letter, width, height, (i) => taken.add(i));
        chosen.push(letter);
      }
    }
    return chosen;
  }

  /**
   * Takes letters out of a picture: their dots, and those of a shadow or outline right beside them, get the
   * colour next to them. `out` is the picture, a copy of `dots`.
   */
  remove(letters: Letter[], dots: Dots, out: Dots, width: number, height: number) {
    const gone = new Set<number>();
    for (const letter of letters) this.eachDot(letter, width, height, (i) => gone.add(i));
    const ink = new Set(gone);
    for (const letter of letters)
      for (const colour of this.shadowOf(letter, ink, dots, width, height)) {
        let above = 0;
        let below = 0;
        this.eachDot(letter, width, height, (i) => {
          for (const by of [-width - 1, -width, 1 - width, -1, 1, width - 1, width, width + 1]) {
            if (ink.has(i + by) || dots[i + by] !== colour) continue;
            gone.add(i + by);
            if (by === -width) above++;
            if (by === width) below++;
            letter.outlineAt = i + by;
          }
        });
        // a shadow lies only below
        if (above < below * 0.7) delete letter.outlineAt;
      }
    for (const i of [...gone].sort((a, b) => a - b)) {
      // from the left, which is done already; at a picture's left edge from the right
      let from = i - 1;
      if (i % width === 0) for (from = i + 1; gone.has(from) && from % width; from++);
      out[i] = (from > i ? dots : out)[from] ?? 0;
    }
  }

  /** The colour of a letter's shadow or outline: one that its neighbours have and what is around it hasn't. */
  private shadowOf(letter: Letter, ink: Set<number>, dots: Dots, width: number, height: number): number[] {
    const near = new Map<number, number>();
    let beside = 0;
    this.eachDot(letter, width, height, (i) => {
      for (const by of [1, width, width + 1]) {
        if (ink.has(i + by)) continue;
        beside++;
        const colour = dots[i + by] ?? 0;
        near.set(colour, (near.get(colour) ?? 0) + 1);
      }
    });
    const { columns } = this.glyphOf(letter);
    // the frame two dots around it is what it stands on
    const around = new Set<number>();
    for (let x = letter.x - 1; x <= letter.x + columns.length; x++)
      for (const y of [letter.y - 1, letter.y + ROWS])
        if (x >= 0 && x < width && y >= 0 && y < height) around.add(dots[y * width + x] ?? 0);
    return [...near].filter(([colour, n]) => colour && n * 2 > beside && !around.has(colour)).map(([c]) => c);
  }

  /** Calls `visit` with the place of each of a letter's dots in a picture. */
  eachDot(letter: Letter, width: number, height: number, visit: (i: number) => void) {
    this.glyphOf(letter).columns.forEach((column, x) => {
      for (let row = 0; row < ROWS; row++)
        if ((column >> row) & 1 && letter.y + row >= 0 && letter.y + row < height && letter.x + x < width)
          visit((letter.y + row) * width + letter.x + x);
    });
  }
}

/** A copy without the dots that are in a row of one colour longer than any in a letter: edges, plain areas. */
function withoutLines(picture: Dots, width: number): Dots {
  const dots = picture.slice();
  for (let from = 0, i = 1; i <= dots.length; i++) {
    if (i % width && picture[i] === picture[from]) continue;
    if (i - from > GAP) dots.fill(0, from, i);
    from = i;
  }
  return dots;
}
