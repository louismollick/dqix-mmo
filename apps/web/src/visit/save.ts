/**
 * A save as a Visit boots it, and back:
 *
 *   - moved to the Quester's Rest 1F, so the Visit bot (engine/runtime/
 *     visit_bot.c) always starts at Erinn's counter, a few steps from Pavo,
 *     wherever the player last saved. A normal save keeps the map it was
 *     made on and the game stands the party on that map's start point
 *     (FabLrc/dq9-rust docs/re/save.md, "Position on resume"), so changing
 *     the map is all it takes.
 *   - the Hero alone in the party: Pavo opens no Rapportal for a Host whose
 *     party has no room ("You have a sufficiency of companions already").
 *     The game then only knows the Hero: the save it writes on the Visit
 *     has the companions' character records zeroed. The saves the player
 *     keeps get them back from the save before the Visit (withParty).
 *
 * Every PC patches every save the same way before booting it, so the
 * consoles stay in lockstep.
 *
 * Layout: two 0x8000-byte slots, each sealed by three CRC-32s (header at
 * +16 over +20..+36, +36 over +40..+132, +132 over +136..+28644); in each,
 * the character records (572 bytes each, by character number) at +136, the
 * party order (4 character numbers) at +7573, the party size at +7577, each
 * party place's held items (18 bytes) at +7578, the map id (u16) at +11476.
 */
const SLOT = 0x8000;
const MAP = 11476;
const CHARACTERS = 136;
const CHARACTER = 572;
const CHARACTER_COUNT = 13;
const PARTY = 7573; // order (4 bytes), then the size
const PARTY_SIZE = PARTY + 4;
const HELD = 7578;
const HELD_BYTES = 18;
/** The Quester's Rest 1F (R01M01). */
export const QUESTERS_REST_1F = 50101;
const SEALS: readonly [at: number, from: number, to: number][] = [
  [16, 20, 36],
  [36, 40, 132],
  [132, 136, 28644],
];

/** A copy of `save` whose slots (the valid ones) resume in the Quester's Rest 1F with the Hero alone. */
export function forVisit(save: Uint8Array): Uint8Array<ArrayBuffer> {
  return eachSlot(save, (out, o) => {
    new DataView(out.buffer).setUint16(o + MAP, QUESTERS_REST_1F, true);
    out[o + PARTY_SIZE] = 1;
  });
}

/**
 * A save the Visit wrote, with the party of the player's own save before
 * the Visit (`before`) put back: what the player keeps. Those who were on
 * the Visit keep what they earned there; the companions who stayed behind
 * come back from `before` (their records, which the game zeroed, and what
 * they held).
 */
export function withParty(save: Uint8Array, before: Uint8Array): Uint8Array<ArrayBuffer> {
  return eachSlot(save, (out, o) => {
    if (o + SLOT > before.length || !sealed(before, o)) return;
    const went = out[o + PARTY_SIZE] ?? 0;
    const size = before[o + PARTY_SIZE] ?? 0;
    for (let i = went; i < size && i < 4; i++) {
      const n = before[o + PARTY + i] ?? 0;
      if (n >= CHARACTER_COUNT) continue;
      const at = o + CHARACTERS + CHARACTER * n;
      out.set(before.subarray(at, at + CHARACTER), at);
      out.set(
        before.subarray(o + HELD + HELD_BYTES * i, o + HELD + HELD_BYTES * (i + 1)),
        o + HELD + HELD_BYTES * i,
      );
    }
    out.set(before.subarray(o + PARTY, o + PARTY_SIZE + 1), o + PARTY);
  });
}

/** A copy of `save` with `edit` applied to each valid slot (empty or broken ones the game ignores, so do we), sealed again. */
export function eachSlot(
  save: Uint8Array,
  edit: (out: Uint8Array<ArrayBuffer>, o: number) => void,
): Uint8Array<ArrayBuffer> {
  const out = new Uint8Array(save);
  const v = new DataView(out.buffer);
  for (let o = 0; o + SLOT <= out.length; o += SLOT) {
    if (!sealed(out, o)) continue;
    edit(out, o);
    for (const [at, from, to] of SEALS) v.setUint32(o + at, crc32(out.subarray(o + from, o + to)), true);
  }
  return out;
}

/** The slot at `o` has all three CRCs right. */
export function sealed(save: Uint8Array, o: number): boolean {
  const v = new DataView(save.buffer, save.byteOffset, save.byteLength);
  return SEALS.every(
    ([at, from, to]) => v.getUint32(o + at, true) === crc32(save.subarray(o + from, o + to)),
  );
}

/** The map a slot resumes on. */
export function savedMap(save: Uint8Array, slot = 0): number {
  return new DataView(save.buffer, save.byteOffset, save.byteLength).getUint16(slot * SLOT + MAP, true);
}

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
