import { kerning } from "@dqix/rom/glyph";
import { latin1, type Rom, view } from "@dqix/rom/rom";

export function keyboard(rom: Rom, font: readonly { code: string; width: number }[]) {
  const bytes = rom.file("data/bin/keyboard_cm.bin"),
    d = view(bytes);
  const word = (at: number) => d.getInt32(at, true);
  const pool = word(4);
  function glyph(offset: number) {
    if (offset < 0) return -1;
    const at = pool + offset;
    const code = latin1(bytes.subarray(at, bytes.indexOf(0, at)));
    return font.findIndex((g) => g.code === code);
  }
  const ids = new Map<number, number>();
  const keys = Array.from({ length: word(20) }, (_, i) => {
    const at = 24 + 40 * i;
    ids.set(word(at + 8), i);
    const size = word(at + 36);
    return {
      x: word(at + 12),
      y: word(at + 16),
      width: size === 3 ? 88 : 16 + size * 8,
      glyph: glyph(word(at + 20)),
      upper: glyph(word(at + 24)),
      layout: word(at + 28),
      action: word(at + 32),
    };
  });
  // Each cursor grid is a variable-length command. Its argument types
  // occupy two bits each, rounded up to whole words. Negative IDs are gaps.
  let at = 24 + 40 * keys.length + 8;
  const read = () => {
    at += 4;
    return word(at - 4);
  };
  const keyboards = Array.from({ length: word(at - 4) }, () => {
    at += 4 + 4 * Math.ceil((d.getUint8(at + 2) - 4) / 16);
    const layout = read(),
      cols = read(),
      height = read();
    const rows = Array.from({ length: height }, () =>
      Array.from({ length: cols }, () => {
        const id = read();
        return id < 0 ? id : (ids.get(id) ?? -1);
      }),
    );
    return { layout, rows };
  });
  const kern = kerning(rom.file("data/pack_lv5/fi_s7.bin"));
  const spacing = (ids: number[], i: number) => kern.get((ids[i - 1] ?? 255) + 256 * (ids[i] ?? 0)) ?? 0;
  function advance(id: number) {
    const glyph = font[id];
    if (!glyph) throw Error("Missing name glyph");
    return glyph.width + 1;
  }
  function width(ids: number[]) {
    return ids.reduce((n, id, i) => n + spacing(ids, i) + advance(id), -1);
  }
  function type(name: number[], id: number) {
    const next = [...name.slice(0, 7), id];
    // Before the last slot the original checks the new glyph separately.
    // The eighth slot measures the entire name, including the last pair.
    const size = next.length === 8 ? width(next) : width(name) + advance(id);
    return size < 48 ? next : undefined;
  }
  return { keys, keyboards, spacing, width, type };
}
export type Key = ReturnType<typeof keyboard>["keys"][number];
