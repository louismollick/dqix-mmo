import { checkNds, type RomOut, SUPPORTED_ROM } from "./rom-check";

/** Only validated files are saved as rom.nds. Some browsers can leave an empty file. */
export async function storedRom(): Promise<Blob | null> {
  try {
    const root = await navigator.storage.getDirectory();
    const rom = await (await root.getFileHandle("rom.nds")).getFile();
    return rom.size === SUPPORTED_ROM.size ? rom : null;
  } catch {
    return null;
  }
}

async function store(file: File) {
  const root = await navigator.storage.getDirectory();
  // Recover the space left by a ZIP interrupted on a previous visit.
  await root.removeEntry("rom.part").catch(() => {});
  const handle = await root.getFileHandle("rom.nds", { create: true });
  const writable = await handle.createWritable();
  await writable.write(file);
  await writable.close();
}

type RomCheck = { ok: true; rom: Blob } | { ok: false; reason: string };

/** Check a local file piece by piece. Only a ZIP needs a worker to unpack it into private storage. */
export async function readRom(file: File): Promise<RomCheck> {
  const magic = new Uint8Array(await file.slice(0, 2).arrayBuffer());
  if (magic[0] !== 0x50 || magic[1] !== 0x4b) {
    const out = await checkNds(file);
    if (!out.ok) return out;
    // The original file is playable even when the browser can't keep a copy for next time.
    await store(file).catch(() => {});
    return { ok: true, rom: file };
  }

  const worker = new Worker(new URL("./rom-worker.ts", import.meta.url), { type: "module" });
  try {
    const out = await new Promise<RomOut>((resolve, reject) => {
      worker.onmessage = (e: MessageEvent<RomOut>) => resolve(e.data);
      worker.onerror = (e) => reject(new Error(e.message));
      worker.postMessage(file);
    });
    if (!out.ok) return out;
    const rom = await storedRom();
    if (!rom) return { ok: false, reason: "The browser couldn't keep the ROM. Pick the .nds unzipped." };
    return { ok: true, rom };
  } finally {
    worker.terminate();
  }
}
