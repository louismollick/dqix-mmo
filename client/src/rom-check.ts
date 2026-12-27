/**
 * Checks that a picked ROM is exactly the supported dump, a piece at a time
 * (rom.ts: a .nds on the page, rom-worker.ts: a zip's as it's unpacked).
 */
export const SUPPORTED_ROM = {
  code: "YDQE",
  size: 256 << 20,
  /**
   * The SHA-1 of each 16 MiB of it in turn, so a page checks the ROM a piece
   * at a time as it reads it (rom-worker.ts), never holding all
   * of it: WebCrypto hashes only whole buffers.
   */
  pieceSha1: [
    "09e421cda19acce779c73ca663bba8aac48b632b",
    "34c6ac47b9046f9bb2cc48b348b59f37905657fe",
    "b05988b36541b1ef546c6ecc4e321dd1a9cf2bb9",
    "5878f714b5f3e2ee9400722d6aa938c049743f86",
    "eeb16b93237036134ad24100ddea965ce2c26a79",
    "416a65c04817d6098beda4978cd6f79323c657c2",
    "3d61e9932045322cf8c0f0f1fae1b3302fcddf70",
    "d202bd1b1d05b66c3a4d0a20071af348aaab2e18",
    "2175149871810513099911210c1e119b257a316a",
    "ad1dca0ddd5261b0c5f4e6a1e64251440c1e460f",
    "4c7801f2bb57f15011b395fec0a0d13bcd5616cc",
    "9f4b5d543808702c3ed42a0f92d302184caa633e",
    "f0ee54f7cf615f5959a6428dc45db5dcb288f097",
    "c2493d1b116dd6f57a244966cd326b29a629cd33",
    "322fca08f9e3a96f1b3038dd8dc11b0404c94b49",
    "344bce7e41d597da9d1361452ecf958ff2a996c2",
  ],
  pieceSize: 16 << 20,
} as const;

export type RomOut = { ok: true } | { ok: false; reason: string };

/** Why a ROM whose first 16 bytes are `head` isn't the supported one, or null. */
export function headerProblem(head: Uint8Array): string | null {
  const code = new TextDecoder().decode(head.subarray(0x0c, 0x10)).replace(/\0/g, "");
  return code === SUPPORTED_ROM.code
    ? null
    : `This ROM is ${code || "unknown"}. Only the USA version (YDQE) works for now.`;
}

export const WRONG_SIZE = "Wrong ROM size. Choose a full 256 MiB USA .nds file.";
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
  if (file.size !== SUPPORTED_ROM.size) return { ok: false, reason: WRONG_SIZE };
  const pieces = new Pieces();
  for (let at = 0; at < file.size; at += SUPPORTED_ROM.pieceSize) {
    await pieces.behind(1); // (reading and hashing side by side, a piece of each)
    pieces.add(new Uint8Array(await file.slice(at, at + SUPPORTED_ROM.pieceSize).arrayBuffer()));
  }
  return (await pieces.clean()) ? { ok: true } : { ok: false, reason: NOT_CLEAN };
}
