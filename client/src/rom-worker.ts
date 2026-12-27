/**
 * Unpacks and checks a zip the player picked (rom.ts) off the page's thread,
 * reading it as a stream: the page never holds it or its ROM (256 MB), and a
 * wrong ROM is turned away at its header, before the rest is read.
 *
 *   in:  File                       a .zip with a .nds inside
 *   out: { ok: true }               the supported dump, now OPFS's rom.nds (the page
 *                                   reads it from there)
 *        { ok: false, reason }      what to tell the player
 */
import { Inflate } from "fflate";
import { headerProblem, NOT_CLEAN, Pieces, type RomOut, SUPPORTED_ROM, WRONG_SIZE } from "./rom-check";

const ZIP_ERROR = "Couldn’t open that ZIP. Unzip it and choose the .nds file.";
const worker = self as unknown as Worker;

worker.onmessage = async ({ data: file }: MessageEvent<File>) => {
  const reply = (out: RomOut) => worker.postMessage(out);
  try {
    reply(await fromZip(file));
  } catch (e) {
    reply({
      ok: false,
      reason:
        e instanceof DOMException && e.name === "QuotaExceededError"
          ? "Storage is full. Free some space or choose the unzipped .nds file."
          : ZIP_ERROR,
    });
  }
};

/** A stored file's handle in a worker (TypeScript's DOM types leave these out: workers' only, and move). */
type WorkerFileHandle = FileSystemFileHandle & {
  move(directory: FileSystemDirectoryHandle, name: string): Promise<void>;
  createSyncAccessHandle(): Promise<{
    write(data: Uint8Array, at: { at: number }): number;
    truncate(size: number): void;
    flush(): void;
    close(): void;
  }>;
};

/** Where a zip's ROM is (its first .nds, not macOS's ._ copies), from the zip's central directory. */
interface Entry {
  /** 0 stored, 8 deflated. */
  method: number;
  /** Its packed bytes: file.slice(start, start + size). */
  start: number;
  size: number;
  originalSize: number;
}

/**
 * The zip's ROM entry, by its central directory: the recorded sizes and
 * offset, not a scan of the packed bytes (a streaming reader finds the end
 * of an entry written with a data descriptor, as macOS's Compress writes
 * them, by its signature, which packed bytes can hold by chance).
 */
async function romEntry(file: File): Promise<Entry | null> {
  const read = async (from: number, to: number) => {
    const b = new Uint8Array(await file.slice(from, to).arrayBuffer());
    return { b, v: new DataView(b.buffer) };
  };
  // its end: 22 bytes, then a comment of up to 64 KiB
  const tail = await read(Math.max(0, file.size - 22 - 0xffff), file.size);
  let e = tail.b.length - 22;
  while (e >= 0 && tail.v.getUint32(e, true) !== 0x06054b50) e--;
  if (e < 0) throw new Error("not a zip");
  let count = tail.v.getUint16(e + 10, true);
  let cdSize = tail.v.getUint32(e + 12, true);
  let cdOffset = tail.v.getUint32(e + 16, true);
  // zip64: its own end record, which a locator just before this one points to
  if (e >= 20 && tail.v.getUint32(e - 20, true) === 0x07064b50) {
    const at = Number(tail.v.getBigUint64(e - 12, true));
    const z = await read(at, at + 56);
    if (z.v.getUint32(0, true) !== 0x06064b50) throw new Error("a damaged zip");
    count = Number(z.v.getBigUint64(32, true));
    cdSize = Number(z.v.getBigUint64(40, true));
    cdOffset = Number(z.v.getBigUint64(48, true));
  }
  // Keep the directory read bounded even if the ZIP declares a bogus size.
  if (cdSize > 16 << 20 || cdOffset + cdSize > file.size) throw new Error("invalid zip directory");
  const { b, v } = await read(cdOffset, cdOffset + cdSize);
  for (let p = 0, i = 0; i < count; i++) {
    if (v.getUint32(p, true) !== 0x02014b50) throw new Error("a damaged zip");
    const method = v.getUint16(p + 10, true);
    const nameLength = v.getUint16(p + 28, true);
    const extraLength = v.getUint16(p + 30, true);
    const name = new TextDecoder().decode(b.subarray(p + 46, p + 46 + nameLength));
    // original size, packed size, local header's offset; zip64 puts each one marked
    // 0xffffffff in the extra field 0x0001, in this order
    const sizes = [v.getUint32(p + 24, true), v.getUint32(p + 20, true), v.getUint32(p + 42, true)];
    for (let x = p + 46 + nameLength, end = x + extraLength; x + 4 <= end; x += 4 + v.getUint16(x + 2, true))
      if (v.getUint16(x, true) === 1)
        for (let k = 0, at = x + 4; k < 3; k++)
          if (sizes[k] === 0xffffffff) {
            sizes[k] = Number(v.getBigUint64(at, true));
            at += 8;
          }
    p += 46 + nameLength + extraLength + v.getUint16(p + 32, true);
    const base = name.split("/").pop() ?? "";
    if (!base.toLowerCase().endsWith(".nds") || base.startsWith("._")) continue;
    const [originalSize = 0, size = 0, local = 0] = sizes;
    const header = await read(local, local + 30);
    if (header.v.getUint32(0, true) !== 0x04034b50) throw new Error("a damaged zip");
    const start = local + 30 + header.v.getUint16(26, true) + header.v.getUint16(28, true);
    return { method, start, size, originalSize };
  }
  return null;
}

/**
 * A zip's ROM, unpacked as it's read (its packed bytes only) and checked
 * piece by piece, into OPFS's rom.part: it becomes rom.nds only once the
 * check passed, so a ROM stored before stays until then, and a tab closed
 * partway leaves no unchecked rom.nds for a later visit to use.
 */
async function fromZip(file: File): Promise<RomOut> {
  const entry = await romEntry(file);
  if (!entry) return { ok: false, reason: "That zip has no .nds file inside." };
  if (entry.originalSize !== SUPPORTED_ROM.size) return { ok: false, reason: WRONG_SIZE };
  if (entry.method !== 0 && entry.method !== 8) return { ok: false, reason: ZIP_ERROR };
  const root = await navigator.storage.getDirectory();
  const handle = (await root.getFileHandle("rom.part", { create: true })) as WorkerFileHandle;
  const out = await handle.createSyncAccessHandle();
  let answer: RomOut | null = null;
  let open = true;
  try {
    out.truncate(0);
    const pieces = new Pieces();
    const head = new Uint8Array(16);
    let at = 0;
    /** The ROM's next bytes. */
    const take = (chunk: Uint8Array) => {
      if (answer) return;
      if (at < 16) {
        head.set(chunk.subarray(0, 16 - at), at);
        const problem = at + chunk.length >= 16 && headerProblem(head);
        if (problem) answer = { ok: false, reason: problem };
      }
      if (at + chunk.length > SUPPORTED_ROM.size) answer = { ok: false, reason: NOT_CLEAN };
      if (answer) return;
      pieces.add(chunk);
      if (out.write(chunk, { at }) !== chunk.length) throw new Error("a short write");
      at += chunk.length;
    };
    const inflate = entry.method === 8 ? new Inflate((chunk) => take(chunk)) : null;
    const reader = file
      .slice(entry.start, entry.start + entry.size)
      .stream()
      .getReader();
    for (;;) {
      await pieces.behind(1); // (reading and hashing side by side, a piece of each)
      const r = await reader.read();
      if (inflate) inflate.push(r.value ?? new Uint8Array(), r.done);
      else if (r.value) take(r.value);
      if (answer || r.done) {
        if (!r.done) await reader.cancel();
        break;
      }
    }
    answer ??=
      at === SUPPORTED_ROM.size && (await pieces.clean()) ? { ok: true } : { ok: false, reason: NOT_CLEAN };
    if (answer.ok) {
      out.flush();
      out.close();
      open = false;
      // (over a ROM stored before; where a browser won't move onto a file, that one goes first)
      await handle
        .move(root, "rom.nds")
        .catch(() => root.removeEntry("rom.nds").then(() => handle.move(root, "rom.nds")))
        .catch(() => {
          answer = {
            ok: false,
            reason: "The browser couldn't keep the ROM: try again, or pick the .nds unzipped.",
          };
        });
    }
    return answer;
  } finally {
    if (open) out.close();
    if (open || !answer?.ok) await root.removeEntry("rom.part").catch(() => {});
  }
}
