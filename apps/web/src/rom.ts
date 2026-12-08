import { SUPPORTED_ROM } from "@dqix-mmo/protocol/rom";
import { reloadForNewSite } from "./game/stale";
import { checkNds, type RomOut } from "./rom-check";
import { readBlob } from "./storage";

export { SUPPORTED_ROM };

/** stored: the ROM is OPFS's rom.nds already (a zip's, unpacked there), so the page needn't store it. */
export type RomCheck = { ok: true; rom: Blob; stored: boolean } | { ok: false; reason: string };

/**
 * Reads a ROM the player picked (.nds, or a .zip with one inside) and checks
 * it is exactly the supported dump a piece at a time (rom-check.ts), a zip
 * unpacked in a worker as it's read (rom-worker.ts): the page never holds
 * the ROM, and phones don't have the memory for copies of it. Nothing leaves
 * the browser. Returns it as a Blob: a .nds stays the file on disk, a zip's
 * is the file it was unpacked to.
 */
export async function readRom(file: File): Promise<RomCheck> {
  const magic = new Uint8Array(await file.slice(0, 2).arrayBuffer());
  if (magic[0] !== 0x50 || magic[1] !== 0x4b) {
    // (a zip's unpacking that a closed tab left: room for the game on a phone)
    void navigator.storage
      .getDirectory()
      .then((root) => root.removeEntry("rom.part"))
      .catch(() => {});
    const out = await checkNds(file);
    return out.ok ? { ok: true, rom: file, stored: false } : out;
  }
  const worker = new Worker(new URL("./rom-worker.ts", import.meta.url), { type: "module" });
  try {
    const out = await new Promise<RomOut>((resolve, reject) => {
      worker.onmessage = (e: MessageEvent<RomOut>) => resolve(e.data);
      // (its script not loading: a deploy since the tab opened)
      worker.onerror = (e) => reloadForNewSite(e) || reject(new Error(e.message));
      worker.postMessage(file);
    });
    if (!out.ok) return out;
    const rom = await readBlob("rom.nds");
    return rom?.size === SUPPORTED_ROM.size
      ? { ok: true, rom, stored: true }
      : { ok: false, reason: "The browser couldn't keep the ROM: try again, or pick the .nds unzipped." };
  } finally {
    worker.terminate();
  }
}
