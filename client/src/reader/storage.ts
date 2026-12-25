// Only the dictionary worker reads the local Anki configuration.
export async function readBlob(name: "anki.json") {
  const root = await navigator.storage.getDirectory();
  try {
    return await (await root.getFileHandle(name)).getFile();
  } catch (error) {
    if (error instanceof DOMException && error.name === "NotFoundError") return null;
    throw error;
  }
}
export async function writeFile(name: "anki.json", file: Blob) {
  const root = await navigator.storage.getDirectory();
  const stream = await (await root.getFileHandle(name, { create: true })).createWritable();
  await file.stream().pipeTo(stream);
}
export async function removeFile(name: "anki.json") {
  await (await navigator.storage.getDirectory()).removeEntry(name);
}
