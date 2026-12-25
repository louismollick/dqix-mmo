import { type Dictionary, dialogue, lookup } from "../language";
import type { ShownLetter } from "./flat.ts";
import type { Polygons } from "./geometry.ts";
import type { Letter, LetterFinder } from "./letters.ts";

export type DisplayLetter = ShownLetter & { label?: string; width?: number };

/** A row can contain several columns. Match whole labels only. The original
 * ink remains in charge of colour, layering, masking and touch targets. */
export function localize(
  letters: ShownLetter[],
  finder: Pick<LetterFinder, "glyphOf">,
  labels: ReadonlyMap<string, string>,
  names: ReadonlySet<string>,
): DisplayLetter[] {
  const sorted = letters.slice().sort((a, b) => a.place - b.place || a.y - b.y || a.x - b.x);
  const out: DisplayLetter[] = [];
  let i = 0;
  while (i < sorted.length) {
    const start = i;
    const first = sorted[i];
    if (!first) break;
    let end = first.x;
    let key = "";
    while (i < sorted.length) {
      const current = sorted[i];
      if (
        !current ||
        current.y !== first.y ||
        current.place !== first.place ||
        current.font !== first.font ||
        current.isSprite !== first.isSprite ||
        current.x - end >= 8
      )
        break;
      const shape = finder.glyphOf(current);
      if (current.x - end > 2) key += " ";
      key += shape.text || "\0";
      end = current.x + shape.columns.length;
      i++;
    }
    const label = lookup(labels, key);
    const chars = label && Array.from(label);
    const width = Math.min(256, end + 4) - first.x;
    const step = chars ? Math.min(11, width / chars.length) : 0;
    if (
      !chars ||
      names.has(key) ||
      step < 3 ||
      first.font !== 0 ||
      sorted.slice(start, i).some((letter) => letter.shown !== first.shown)
    ) {
      for (let j = start; j < i; j++) {
        const original = sorted[j];
        if (original) out.push(original);
      }
      continue;
    }
    chars.forEach((value, j) => {
      if (value.trim())
        out.push({ ...first, x: first.x + Math.round(j * step), label: value, width: Math.floor(step) });
    });
  }
  return out;
}

export type Caption = { text: string; width: number; height: number; colour: number };
type Quad = { index: number; text: string; x: number; y: number; end: number; font: number; colour: number };

/** Text in 3D windows is a row of square textured quads. Only replace
 * complete, upright runs. Leave every other model and command untouched. */
export function captions(
  p: Polygons,
  glyphAt: (image: number, palette: number) => Letter | undefined,
  finder: Pick<LetterFinder, "glyphOf">,
  book: Dictionary,
  names: ReadonlySet<string>,
) {
  const replaced = new Map<number, Caption | null>();
  const rows: Quad[][] = [];
  for (let i = 0; i < p.count; i++) {
    const image = p.textures[i] ?? 0;
    if ((image & 0x1ff00000) !== 0x0c900000) continue;
    const palette = p.palettes[i] ?? 0;
    if (palette >= 0x1f00) continue;
    const letter = glyphAt(image, palette);
    if (!letter) continue;
    const [a = 0, b = 0, c = 0, d = 0] = p.corners.subarray(i * 4, i * 4 + 4);
    const viewport = p.viewports[p.places[i] ?? 0];
    if (viewport?.[2] !== 256 || viewport[3] !== 192) continue;
    const xOf = (v: number) =>
      Math.round(128 + (128 * (p.positions[v * 4] ?? 0)) / (p.positions[v * 4 + 3] ?? 0));
    const yOf = (v: number) =>
      Math.round(96 - (96 * (p.positions[v * 4 + 1] ?? 0)) / (p.positions[v * 4 + 3] ?? 0));
    const x = xOf(a),
      y = yOf(a);
    if (
      p.coordinates[2 * a] !== 0 ||
      p.coordinates[2 * a + 1] !== 0 ||
      p.coordinates[2 * b] !== 256 ||
      p.coordinates[2 * b + 1] !== 0 ||
      p.coordinates[2 * c] !== 256 ||
      p.coordinates[2 * c + 1] !== 256 ||
      p.coordinates[2 * d] !== 0 ||
      p.coordinates[2 * d + 1] !== 256 ||
      xOf(b) !== x + 16 ||
      yOf(b) !== y ||
      xOf(c) !== x + 16 ||
      yOf(c) !== y + 16 ||
      xOf(d) !== x ||
      yOf(d) !== y + 16
    )
      continue;
    const shape = finder.glyphOf(letter);
    const item = {
      index: i,
      x,
      y,
      end: x + letter.x + shape.columns.length,
      font: letter.font,
      text: shape.text || "\0",
      colour: letter.colour,
    };
    const row = rows.at(-1),
      prev = row?.at(-1);
    if (
      row &&
      prev &&
      prev.index === i - 1 &&
      prev.font === item.font &&
      prev.y === y &&
      x >= prev.x &&
      x - prev.end < 8
    ) {
      if (x + letter.x - prev.end > 2) item.text = ` ${item.text}`;
      row.push(item);
    } else rows.push([item]);
  }
  function replace(parts: Quad[], text: string, width: number, height = 16) {
    const first = parts[0];
    if (!first || !text || width < 4 || width > 256) return;
    for (const part of parts) replaced.set(part.index, null);
    replaced.set(first.index, { text, width, height, colour: first.colour });
  }
  const speech: Quad[] = [];
  for (const row of rows) {
    const first = row[0],
      last = row.at(-1);
    if (!first || !last) continue;
    if (first.font === 1 && first.y >= 122 && first.x < 24) {
      speech.push(...row);
      continue;
    }
    const key = row.map((q) => q.text).join("");
    const label = lookup(book.labels, key);
    if (label && !names.has(key) && last.end - first.x >= 3 * Array.from(label).length)
      replace(row, label, last.end - first.x + 1);
  }
  const first = speech[0];
  if (first) {
    const text = dialogue(book, speech.map((q) => q.text).join(""), names);
    if (text) {
      const n = text.split("\n").length;
      const height = 16 + 20 * (n - 1);
      if (first.y + height <= 190) replace(speech, text, 240 - first.x, height);
    }
  }
  return replaced;
}
