/**
 * Files kept in the browser's private storage (OPFS): the player's ROM, the
 * game built from it (builds/<key>/, see game/build.ts) and the language
 * files they loaded (lang/<name>, language.ts). Never uploaded; ROM-derived
 * files must not be. Saves live on the server (net/heroes.ts).
 */
export type StoredFile = "rom.nds" | `builds/${string}/${string}` | `lang/${string}`;

/** The directory a stored file lives in (made on the way when `create`), and its name there. */
async function locate(path: StoredFile, create: boolean) {
  const parts = path.split("/");
  const name = parts.pop() ?? path;
  let dir = await navigator.storage.getDirectory();
  for (const part of parts) dir = await dir.getDirectoryHandle(part, { create });
  return { dir, name };
}

/** The file without reading it: a Blob that workers can read in place, with no copy. */
export async function readBlob(path: StoredFile): Promise<File | null> {
  try {
    const { dir, name } = await locate(path, false);
    return await (await dir.getFileHandle(name)).getFile();
  } catch {
    return null;
  }
}

export async function readFile(path: StoredFile): Promise<Uint8Array<ArrayBuffer> | null> {
  const blob = await readBlob(path);
  return blob && new Uint8Array(await blob.arrayBuffer());
}

export async function writeFile(path: StoredFile, data: Uint8Array<ArrayBuffer> | Blob): Promise<void> {
  const { dir, name } = await locate(path, true);
  const w = await (await dir.getFileHandle(name, { create: true })).createWritable();
  await w.write(data);
  await w.close();
}

/** The names of the files in a directory of ours (none when it isn't there yet). */
export async function listFiles(dir: "lang"): Promise<string[]> {
  try {
    const d = await (await navigator.storage.getDirectory()).getDirectoryHandle(dir);
    const names: string[] = [];
    for await (const name of d.keys()) names.push(name);
    return names.sort();
  } catch {
    return [];
  }
}

/** Deletes every build but `keep` (ones for an older toolchain): they're big. */
export async function removeBuildsExcept(keep: string): Promise<void> {
  const root = await navigator.storage.getDirectory();
  const builds = await root.getDirectoryHandle("builds", { create: true });
  for await (const name of builds.keys())
    if (name !== keep) await builds.removeEntry(name, { recursive: true });
}

/** Asks the browser not to evict our storage under pressure (the ROM is big). */
export async function persist(): Promise<void> {
  await navigator.storage.persist?.();
}
