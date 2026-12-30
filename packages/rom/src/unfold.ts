/**
 * Takes the ROM's files apart: archives into what is in them, and packed
 * data unpacked, however deep. The server and the client do this alike, so
 * the server can name a piece of art by where it is in the ROM.
 */
import { view } from "./rom.ts";

const GPC1 = 0x31435047;

/**
 * What is in a file, by members: each unpacks itself when called, and gives its parts with nothing packed any
 * more. The order is always the same. A file that isn't an archive is its own only member.
 */
export function unfold(
  file: Uint8Array,
  locate?: (
    member: number,
    part: number,
    packedAt: number | null,
    offset: number,
    decodedOffset?: number,
  ) => void,
): (() => Uint8Array[])[] {
  // GP1 packs the whole archive. Its magic follows the length and first
  // literal flags byte. All nested parts share that one compressed origin.
  const gp1 =
    file.length >= 9 && ((file[0] ?? 0) & 7) === 1 && view(file).getUint32(5, true) === GPC1 && unpack(file);
  const members: Member[] = gp1 ? [{ start: 0, open: () => gp1 }] : (membersOf(file) ?? [file]);
  return members.map((member, index) => () => {
    const parts: Uint8Array[] = [];
    const root = member instanceof Uint8Array ? member : member.open();
    const unpacked = new Map<ArrayBufferLike, Uint8Array>();
    take(root, parts, locate && ((src, dst) => unpacked.set(dst.buffer, src)));
    if (locate)
      parts.forEach((data, part) => {
        // NARC entries are views. For a BIOS-compressed entry, locate the
        // header in its parent and the part in the decoded buffer.
        const packed = unpacked.get(data.buffer);
        const source = packed ?? data;
        const lz = packed && data.byteOffset;
        if (!(member instanceof Uint8Array) && source.buffer === root.buffer)
          locate(index, part, member.start, source.byteOffset - root.byteOffset, lz);
        if (source.buffer === file.buffer) locate(index, part, null, source.byteOffset - file.byteOffset, lz);
      });
    return parts;
  });
}

type Member = Uint8Array | { start: number; open: () => Uint8Array };

function membersOf(data: Uint8Array): Member[] | undefined {
  const tag = data.length < 4 ? 0 : view(data).getUint32(0, true);
  if (tag === 0x4352414e) return narc(data);
  if (tag === GPC1 || tag === 0x32435047) return gpc(data, tag === GPC1);
}

function take(data: Uint8Array, parts: Uint8Array[], decoded?: (src: Uint8Array, dst: Uint8Array) => void) {
  if (data.length < 4) return;
  const inside = membersOf(data);
  if (inside) {
    for (const member of inside) take(member instanceof Uint8Array ? member : member.open(), parts, decoded);
    return;
  }
  const tag = view(data).getUint32(0, true);
  const unpacked =
    (tag & 0xff) === 0x10 && tag >>> 8 >= 4 && tag >>> 8 <= 1 << 21 && unpackBios(data, tag >>> 8);
  if (unpacked) {
    decoded?.(data, unpacked);
    take(unpacked, parts, decoded);
  } else parts.push(data);
}

/** The usual archive of DS games: sections FATB (where each file is), FNTB (names) and FIMG (the files). */
function narc(data: Uint8Array): Uint8Array[] {
  const v = view(data);
  let at = v.getUint16(12, true);
  const table = at;
  for (let i = v.getUint16(14, true); i > 1; i--) at += v.getUint32(at + 4, true);
  return Array.from({ length: v.getUint16(table + 8, true) }, (_, i) =>
    data.subarray(
      at + 8 + v.getUint32(table + 12 + i * 8, true),
      at + 8 + v.getUint32(table + 16 + i * 8, true),
    ),
  );
}

/** GP1 stores the directory and files plain. GP2 packs the directory and optionally each file. */
function gpc(data: Uint8Array, plain: boolean, names?: Map<number, number>): Member[] {
  const v = view(data);
  const count = v.getUint16(4, true) & 0xfff;
  const files = v.getUint16(10, true) * 4;
  const table = data.subarray(20, v.getUint16(8, true) * 4);
  const list = plain ? table : unpack(table);
  if (!list) return [];
  const isPlain = plain || (v.getUint32(16, true) & (1 << 28)) !== 0;
  const l = view(list);
  return Array.from({ length: count }, (_, i) => {
    names?.set(l.getUint32(i * 12, true), i);
    const start = files + (l.getUint32(i * 12 + 4, true) & 0xffffff) * 4;
    const file = data.subarray(start, start + (l.getUint32(i * 12 + 8, true) & 0xffffff));
    return isPlain ? file : { start, open: () => unpack(file) ?? file };
  });
}

/** Unpacks what starts with a word of the way it is packed (3 bits) and its length. */
function unpack(data: Uint8Array): Uint8Array | undefined {
  if (data.length < 4) return undefined;
  const head = view(data).getUint32(0, true);
  const length = head >>> 3;
  if (length > 1 << 24) return;
  const from = data.subarray(4);
  switch (head & 7) {
    case 0:
      return from.subarray(0, length);
    case 1:
      return unpackBios(data, length);
    case 2:
    case 3:
      return unpackHuffman(from, new Uint8Array(length), 1 << (head & 7));
    case 4:
      return unpackRuns(from, new Uint8Array(length));
  }
  return undefined;
}

/** LZ77 as the DS's own BIOS has it; undefined if it isn't that after all. */
function unpackBios(data: Uint8Array, length: number): Uint8Array | undefined {
  if (length > 1 << 24) return undefined;
  const out = new Uint8Array(length);
  let at = 4;
  let to = 0;
  while (to < length) {
    let flags = data[at++] ?? 0;
    for (let i = 0; i < 8 && to < length; i++, flags <<= 1) {
      if (at >= data.length) return undefined;
      if (!(flags & 0x80)) {
        out[to++] = data[at++] ?? 0;
        continue;
      }
      if (at + 2 > data.length) return undefined;
      const [a = 0, b = 0] = [data[at], data[at + 1]];
      at += 2;
      const distance = (((a & 15) << 8) | b) + 1;
      if (distance > to) return undefined;
      for (let left = Math.min((a >> 4) + 3, length - to); left > 0; left--, to++)
        out[to] = out[to - distance] ?? 0;
    }
  }
  return out;
}

/** A tree of symbols of so many bits, then the text in words, their top bits first. */
function unpackHuffman(data: Uint8Array, out: Uint8Array, bits: number): Uint8Array {
  let at = ((data[0] ?? 0) + 1) * 2;
  const v = view(data);
  let node = 1;
  let to = 0;
  let half = 0;
  while (to < out.length && at + 4 <= data.length) {
    const word = v.getUint32(at, true);
    at += 4;
    for (let bit = 31; bit >= 0 && to < out.length; bit--) {
      const branch = (word >>> bit) & 1;
      const value = data[node] ?? 0;
      node = (node & ~1) + ((value & 0x3f) + 1) * 2 + branch;
      if (!((value << branch) & 0x80)) continue;
      const symbol = data[node] ?? 0;
      node = 1;
      if (bits === 8) out[to++] = symbol;
      else {
        out[to] = (out[to] ?? 0) | (symbol << (half * 4));
        to += half;
        half ^= 1;
      }
    }
  }
  return out;
}

function unpackRuns(data: Uint8Array, out: Uint8Array): Uint8Array {
  let to = 0;
  for (let at = 0; to < out.length && at < data.length; ) {
    const flags = data[at++] ?? 0;
    const isRun = (flags & 0x80) !== 0;
    const length = (flags & 0x7f) + (isRun ? 3 : 1);
    if (isRun) out.fill(data[at++] ?? 0, to, to + length);
    else {
      out.set(data.subarray(at, at + Math.min(length, out.length - to)), to);
      at += length;
    }
    to += length;
  }
  return out;
}

/** GP2 directories are sorted by the CRC32 of the ASCII file name. */
export function indexedArchive(file: Uint8Array) {
  const header = view(file);
  if (header.getUint32(0, true) !== 0x32435047) throw Error("Expected GP2");
  const names = new Map<number, number>();
  const entries = gpc(file, false, names);
  function index(name: string) {
    let crc = -1;
    for (let i = 0; i < name.length; i++) {
      crc ^= name.charCodeAt(i);
      for (let bit = 0; bit < 8; bit++) crc = (crc >>> 1) ^ (crc & 1 ? 0xedb88320 : 0);
    }
    return names.get(~crc >>> 0);
  }
  function open(name: string) {
    const i = index(name);
    const entry = i === undefined ? undefined : entries[i];
    return entry instanceof Uint8Array ? entry : entry?.open();
  }
  return { index, open };
}

export function namedArchive(file: Uint8Array) {
  return indexedArchive(file).open;
}
