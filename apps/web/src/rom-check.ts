/**
 * Checks that a picked ROM is exactly the supported dump, a piece at a time
 * (rom.ts: a .nds on the page, rom-worker.ts: a zip's as it's unpacked).
 */
import { SUPPORTED_ROM } from "@dqix-mmo/protocol/rom";

export type RomOut = { ok: true } | { ok: false; reason: string };

/** Why a ROM whose first 16 bytes are `head` isn't the supported one, or null. */
export function headerProblem(head: Uint8Array): string | null {
  const code = new TextDecoder().decode(head.subarray(0x0c, 0x10)).replace(/\0/g, "");
  return code === SUPPORTED_ROM.code
    ? null
    : `This ROM is ${code || "unknown"}; only the USA version (YDQE) works for now.`;
}

export const NOT_CLEAN = "This USA ROM isn't a clean dump (its checksum doesn't match).";

/**
 * Checks the ROM's bytes as they come, a piece at a time (WebCrypto's SHA-1
 * of each SUPPORTED_ROM.pieceSize against pieceSha1), holding one piece and
 * the ones still being hashed.
 */
export class Pieces {
  private piece = new Uint8Array(SUPPORTED_ROM.pieceSize);
  private filled = 0;
  private length = 0;
  private readonly checks: Promise<boolean>[] = [];

  add(chunk: Uint8Array) {
    this.length += chunk.length;
    for (let i = 0; i < chunk.length; ) {
      const n = Math.min(chunk.length - i, this.piece.length - this.filled);
      this.piece.set(chunk.subarray(i, i + n), this.filled);
      this.filled += n;
      i += n;
      if (this.filled === this.piece.length) {
        const sha1 = SUPPORTED_ROM.pieceSha1[this.checks.length];
        const piece = this.piece;
        this.checks.push(crypto.subtle.digest("SHA-1", piece).then((h) => hex(h) === sha1));
        this.piece = new Uint8Array(SUPPORTED_ROM.pieceSize);
        this.filled = 0;
      }
    }
  }

  /** Once at most `n` pieces are still being hashed: a reader that waits for it holds that many. */
  async behind(n: number): Promise<void> {
    await Promise.all(this.checks.slice(0, Math.max(0, this.checks.length - n)));
  }

  /** Whether all of it was the supported dump. */
  async clean(): Promise<boolean> {
    if (this.length !== SUPPORTED_ROM.size) return false;
    return (await Promise.all(this.checks)).every(Boolean);
  }
}

const hex = (buf: ArrayBuffer) =>
  Array.from(new Uint8Array(buf), (b) => b.toString(16).padStart(2, "0")).join("");

/**
 * Checks a picked .nds on the page, without a worker (a worker takes the
 * phone longer to start than this takes): a piece at a time, read from the
 * file on disk, so the page holds a piece, never the ROM.
 */
export async function checkNds(file: File): Promise<RomOut> {
  const problem = headerProblem(new Uint8Array(await file.slice(0, 16).arrayBuffer()));
  if (problem) return { ok: false, reason: problem };
  if (file.size !== SUPPORTED_ROM.size) return { ok: false, reason: NOT_CLEAN };
  const pieces = new Pieces();
  for (let at = 0; at < file.size; at += SUPPORTED_ROM.pieceSize) {
    await pieces.behind(1); // (reading and hashing side by side, a piece of each)
    pieces.add(new Uint8Array(await file.slice(at, at + SUPPORTED_ROM.pieceSize).arrayBuffer()));
  }
  return (await pieces.clean()) ? { ok: true } : { ok: false, reason: NOT_CLEAN };
}
