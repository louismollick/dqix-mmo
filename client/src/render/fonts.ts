/**
 * The game's two fonts, from the player's ROM: letters of one bit a dot, 12 rows high. They are what the
 * letters in a picture are recognised by (letters.ts).
 */
import type { Rom } from "@dqix/rom/rom";

export const ROWS = 12;

export type Glyph = {
  /** The character it stands for, or "" for one no other font has (the game's own signs). */
  text: string;
  /** Its columns, from the first with ink to the last: bit 0 is the top row. */
  columns: number[];
  /** Where the first of those is, from where the game puts the letter. */
  left: number;
  /** How many dots have ink. */
  ink: number;
};

export type GameFont = {
  glyphs: Glyph[];
  /** The page's font its letters are drawn with, as CSS has it. */
  weight: number;
  family: string;
};

/** The game's fonts, and what stands for them. First the small one of menus, then the one people speak in. */
const FONTS = [
  { file: "s7", family: "Nunito", weight: 600 },
  { file: "me", family: "Merriweather", weight: 500 },
];

/** The fonts for a Renderer. The page's stylesheets must have the families (@fontsource). */
export async function loadFonts(rom: Rom): Promise<GameFont[]> {
  const fonts = FONTS.map(({ file, ...style }) => {
    const [table, sheet] = [
      rom.file(`data/pack_lv5/fi_${file}.bin`),
      rom.file(`data/pack_lv5/fd_${file}.bin`),
    ];
    return { glyphs: readGlyphs(table, sheet), ...style };
  });
  for (const { glyphs, family, weight } of fonts)
    await document.fonts.load(`${weight} 16px "${family}"`, glyphs.map((glyph) => glyph.text).join(""));
  return fonts;
}

/** Reads one font's letters from its two files. */
export function readGlyphs(table: Uint8Array, sheet: Uint8Array): Glyph[] {
  const t = new DataView(table.buffer, table.byteOffset, table.byteLength);
  const s = new DataView(sheet.buffer, sheet.byteOffset, sheet.byteLength);
  const count = t.getUint32(4, true);
  const list = t.getUint32(16, true);
  const stride = s.getUint16(4, true) >> 3;
  const dots = s.getUint32(12, true);
  return Array.from({ length: count }, (_, i): Glyph => {
    const at = list + i * 8;
    const nameAt = t.getUint32(at, true);
    const name = String.fromCharCode(...table.subarray(nameAt, nameAt + (t.getUint8(at + 5) & 0x3f)));
    const width = t.getInt8(at + 4);
    const from = t.getInt16(at + 6, true);
    const columns: number[] = [];
    let ink = 0;
    for (let x = from; x < from + width; x++) {
      let column = 0;
      for (let y = 0; y < ROWS; y++)
        if (((sheet[dots + y * stride + (x >> 3)] ?? 0) >> (7 - (x & 7))) & 1) {
          column |= 1 << y;
          ink++;
        }
      columns.push(column);
    }
    const left = Math.max(0, columns.findIndex(Boolean));
    while (columns.length && !columns[columns.length - 1]) columns.pop();
    return { text: characterOf(name), columns: columns.slice(left), left, ink };
  });
}

/** The game's names for characters that have no letter of their own in it: "<'e>" is é, "<99>" is ”. */
const NAMED: Record<string, string> = {
  tilde: "˜", "C=": "€", ",": ",", ",,": "„", OE: "Œ", oe: "œ", 6: "‘", 9: "’", 66: "“", 99: "”", "--": "—",
  "^!": "¡", "^?": "¿", po: "£", c: "©", femord: "ª", fem: "ª", "<<": "«", ">>": "»", R: "®", degree: "°",
  deg: "°", "+-": "±", 11: '"', "%": "%", 1: "’", "-": "-", "/": "/", "<": "<", ">": ">", "]": "[", x: "×",
  ss: "ß", AE: "Æ", ae: "æ", "c/": "¢", wave: "~", "!": "!", "?": "?", ":": ":", ";": ";", "...": "…",
  DE66: "„", DE99: "“",
}; // biome-ignore format: a table
/** The marks its accented letters are named with, as Unicode adds them to a letter. */
const ACCENTS: Record<string, string> = {
  "`": "\u0300", "'": "\u0301", "^": "\u0302", "~": "\u0303", ":": "\u0308", ",": "\u0327",
}; // biome-ignore format: a table

function characterOf(name: string): string {
  if (name === "'") return "’";
  if (name.length < 3 || !name.startsWith("<") || !name.endsWith(">")) return name.length === 1 ? name : "";
  const inside = name.slice(1, -1);
  // "_" only says on which side of a wide cell the sign stands
  const known = NAMED[inside] ?? NAMED[inside.replaceAll("_", "")];
  if (known !== undefined) return known;
  const accent = ACCENTS[inside[0] ?? ""];
  return accent && /^.[A-Za-z]$/.test(inside) ? ((inside[1] ?? "") + accent).normalize("NFC") : "";
}
