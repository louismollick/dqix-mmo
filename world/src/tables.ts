import { type Rom, view } from "@dqix/rom/rom";
import { namedArchive } from "@dqix/rom/unfold";

// GP2 member order varies with the file name, even for the same language.
export function localized(rom: Rom, stem: string, language: number, extension = "bin") {
  const code = ["en", "fr", "de", "it", "es"][language - 1];
  if (!code) throw RangeError("Invalid language");
  const name = stem.slice(stem.lastIndexOf("/") + 1);
  const bytes = namedArchive(rom.file(`${stem}.gp2`))(`${name}_${code}.${extension}`);
  if (!bytes) throw Error(`Missing localized table ${stem}`);
  return bytes;
}

// Static parameter scripts have four two-bit type tags per byte and
// word-aligned, 32-bit literal arguments. No script VM or on-disk cache.
export function* rows(bytes: Uint8Array) {
  const script = view(bytes);
  let at = 16;
  for (let left = script.getUint32(0, true); left > 0; left--) {
    const op = script.getUint16(at, true),
      n = script.getUint8(at + 2);
    at += (6 + Math.ceil(n / 4)) & ~3;
    const args = Array.from({ length: n }, (_, i) => script.getInt32(at + i * 4, true));
    at += n * 4;
    function arg(index: number) {
      const value = args[index];
      if (value === undefined) throw new Error("Missing script argument");
      return value;
    }
    yield { op, args, arg };
  }
}
