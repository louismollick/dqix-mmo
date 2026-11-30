/**
 * A DQIX save as the site and the server read it: the game's whole 64 KiB
 * card image, two 0x8000-byte slots. Slot 0 is the adventure log (the
 * church's save); slot 1 is its mirror, or a quick save (its "intermission"
 * byte set) when the player made one since.
 *
 * Each slot is sealed by three CRC-32s: at +16 over +20..+36, at +36 over
 * +40..+132, at +132 over +136..+28644. In a slot (FabLrc/dq9-rust
 * docs/re/save.md): the intermission byte at +20, the "exists" byte at +21,
 * the character records (572 bytes each, by character number) at +136, the
 * characters waiting at Patty's (their count) at +7572, the party order (4
 * character numbers) at +7573 and its size at +7577, the map (u16) at
 * +11476, and in a quick save the spot it resumes on (the Warp block: map
 * u16, facing s16, x, y, z fx32) at +27104.
 */

/** The size of a save. */
export const SAVE_SIZE = 0x10000;
export const SLOT = 0x8000;
const SEALS: readonly [at: number, from: number, to: number][] = [
  [16, 20, 36],
  [36, 40, 132],
  [132, 136, 28644],
];
const INTERMISSION = 20;
const EXISTS = 21;
const CHARACTERS = 136;
const CHARACTER = 572;
const CHARACTER_COUNT = 13;
const VOCATIONS = 13;
const STANDBY = 7572;
const MAP = 11476;
const WARP = 27104;

let table: Uint32Array | null = null;
/** CRC-32 (zlib's). */
export function crc32(bytes: Uint8Array): number {
  if (!table) {
    table = new Uint32Array(256);
    for (let n = 0; n < 256; n++) {
      let c = n;
      for (let k = 0; k < 8; k++) c = c & 1 ? 0xedb88320 ^ (c >>> 1) : c >>> 1;
      table[n] = c >>> 0;
    }
  }
  let c = 0xffffffff;
  for (const b of bytes) c = (table[(c ^ b) & 0xff] as number) ^ (c >>> 8);
  return (c ^ 0xffffffff) >>> 0;
}

const view = (save: Uint8Array) => new DataView(save.buffer, save.byteOffset, save.byteLength);

/** The slot at `o` has all three CRCs right. */
export function sealed(save: Uint8Array, o: number): boolean {
  if (o + SLOT > save.length) return false;
  const v = view(save);
  return SEALS.every(
    ([at, from, to]) => v.getUint32(o + at, true) === crc32(save.subarray(o + from, o + to)),
  );
}

/** Seals the slot at `o` again after a change. */
export function seal(save: Uint8Array, o: number): void {
  const v = view(save);
  for (const [at, from, to] of SEALS) v.setUint32(o + at, crc32(save.subarray(o + from, o + to)), true);
}

/** A copy of `save` with `edit` applied to each sealed slot (others the game ignores, so do we), sealed again. */
export function eachSlot(
  save: Uint8Array,
  edit: (out: Uint8Array<ArrayBuffer>, o: number) => void,
): Uint8Array<ArrayBuffer> {
  const out = new Uint8Array(save);
  for (let o = 0; o + SLOT <= out.length; o += SLOT) {
    if (!sealed(out, o)) continue;
    edit(out, o);
    seal(out, o);
  }
  return out;
}

/** Slot 1 holds a quick save the title offers ("Load quick save data"). */
export function hasQuickSave(save: Uint8Array): boolean {
  return (
    save.length === SAVE_SIZE &&
    save[SLOT + INTERMISSION] === 1 &&
    save[SLOT + EXISTS] === 1 &&
    sealed(save, SLOT)
  );
}

/**
 * The slot the game resumes from its title: a quick save first, then the
 * adventure log (slot 0, or its mirror in slot 1), or null for a save with
 * nothing to resume (a new game that never saved, or a broken file).
 */
export function resumeSlot(save: Uint8Array): number | null {
  if (save.length !== SAVE_SIZE) return null;
  if (hasQuickSave(save)) return SLOT;
  for (const o of [0, SLOT]) if (save[o + EXISTS] === 1 && sealed(save, o)) return o;
  return null;
}

/** The map a slot resumes on: a quick save's spot, else the map it was saved on. */
export function savedMap(save: Uint8Array, o = 0): number {
  const v = view(save);
  return save[o + INTERMISSION] === 1 ? v.getUint16(o + WARP, true) : v.getUint16(o + MAP, true);
}

/** What the Hero list shows of a save. */
export interface HeroSummary {
  name: string;
  /** The game's vocation number (vocationName in the site). */
  vocation: number;
  level: number;
  map: number;
}

/** The Hero of the slot the title resumes, or null when there is none. */
export function summarize(save: Uint8Array): HeroSummary | null {
  const o = resumeSlot(save);
  if (o === null) return null;
  const v = view(save);
  // The Hero is the first character after those waiting at Patty's.
  const n = save[o + STANDBY] ?? 0;
  if (n >= CHARACTER_COUNT) return null;
  const hero = o + CHARACTERS + CHARACTER * n;
  const vocation = v.getUint32(hero + 80, true);
  if (vocation >= VOCATIONS) return null;
  let name = "";
  for (const c of save.subarray(hero + 320, hero + 330)) {
    if (c === 0) break;
    // The game's charset: 0-9 from 8, A-Z from 18, a-z from 44.
    name +=
      c >= 44 && c < 70
        ? String.fromCharCode(97 + c - 44)
        : c >= 18 && c < 44
          ? String.fromCharCode(65 + c - 18)
          : c >= 8 && c < 18
            ? String(c - 8)
            : "?";
  }
  return { name, vocation, level: save[hero + 2 + vocation] ?? 0, map: savedMap(save, o) };
}
