/**
 * Files kept in the browser's private storage (OPFS): the player's ROM, the
 * game built from it (builds/<key>/) and the objects it was linked from
 * (objects/<key>.zip, see game/build.ts), and the language
 * files they loaded (lang/<name>, language.ts). Never uploaded; ROM-derived
 * files must not be. Saves live on the server (net/heroes.ts).
 */
export type StoredFile = "rom.nds" | `builds/${string}/${string}` | `objects/${string}` | `lang/${string}`;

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

export async function removeFile(path: StoredFile): Promise<void> {
  const { dir, name } = await locate(path, true);
  await dir.removeEntry(name);
}

/** Deletes one folder of builds/ (a build not done yet: game/build.ts PARTIAL), if it's there. */
export async function removeBuild(name: string): Promise<void> {
  const builds = await (await navigator.storage.getDirectory()).getDirectoryHandle("builds", {
    create: true,
  });
  await builds.removeEntry(name, { recursive: true }).catch(() => {});
}

/** Deletes everything in `dir` but `keep` (builds or objects for an older toolchain): they're big. */
export async function removeExcept(dir: "builds" | "objects", ...keep: string[]): Promise<void> {
  const root = await navigator.storage.getDirectory();
  const d = await root.getDirectoryHandle(dir, { create: true });
  for await (const name of d.keys()) if (!keep.includes(name)) await d.removeEntry(name, { recursive: true });
}

/** Asks the browser not to evict our storage under pressure (the ROM is big). */
export async function persist(): Promise<void> {
  await navigator.storage.persist?.();
}
