/**
 * Files kept in the browser's private storage (OPFS): the player's ROM, the
 * game built from it, and saves. Never uploaded; ROM-derived files must not be.
 */
export type StoredFile = "rom.nds" | "dqix.sav";

async function root() {
  return navigator.storage.getDirectory();
}

export async function readFile(name: StoredFile): Promise<Uint8Array | null> {
  try {
    const h = await (await root()).getFileHandle(name);
    return new Uint8Array(await (await h.getFile()).arrayBuffer());
  } catch {
    return null;
  }
}

export async function writeFile(name: StoredFile, data: Uint8Array<ArrayBuffer>): Promise<void> {
  const h = await (await root()).getFileHandle(name, { create: true });
  const w = await h.createWritable();
  await w.write(data);
  await w.close();
}

/** Asks the browser not to evict our storage under pressure (the ROM is big). */
export async function persist(): Promise<void> {
  await navigator.storage.persist?.();
}
