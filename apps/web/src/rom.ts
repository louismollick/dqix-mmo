import { unzipSync } from "fflate";

/** The one ROM we support for now: DQIX, USA (En/Fr/Es). */
export const SUPPORTED_ROM = {
  code: "YDQE",
  sha1: "c7c3014c237900c8281289b8bc76a781969b6278",
  size: 256 << 20,
} as const;

export type RomCheck = { ok: true; rom: Blob } | { ok: false; reason: string };

/**
 * Reads a ROM the player picked (.nds, or a .zip with one inside) and checks
 * it is exactly the supported dump. Nothing leaves the browser. Returns it
 * as a Blob (a .nds stays the file on disk), so the page holds at most one
 * copy: phones don't have memory for more.
 */
export async function readRom(file: File): Promise<RomCheck> {
  let rom: Blob = file;
  let bytes = new Uint8Array(await file.arrayBuffer());
  if (bytes[0] === 0x50 && bytes[1] === 0x4b) {
    const nds = Object.entries(unzipSync(bytes, { filter: (f) => f.name.toLowerCase().endsWith(".nds") }))[0];
    if (!nds) return { ok: false, reason: "That zip has no .nds file inside." };
    bytes = nds[1] as Uint8Array<ArrayBuffer>;
    rom = new Blob([bytes]);
  }
  const code = new TextDecoder().decode(bytes.subarray(0x0c, 0x10));
  if (code !== SUPPORTED_ROM.code)
    return {
      ok: false,
      reason: `This ROM is ${code || "unknown"}; only the USA version (YDQE) works for now.`,
    };
  const sha1 = hex(await crypto.subtle.digest("SHA-1", bytes));
  if (sha1 !== SUPPORTED_ROM.sha1)
    return { ok: false, reason: "This USA ROM isn't a clean dump (its checksum doesn't match)." };
  return { ok: true, rom };
}

const hex = (buf: ArrayBuffer) =>
  Array.from(new Uint8Array(buf), (b) => b.toString(16).padStart(2, "0")).join("");
