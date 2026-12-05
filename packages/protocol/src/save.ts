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
const PLAY_TIME = 16024;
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

/** The game's version string in a slot's header (+24). */
const VERSION = "save013";
/** The card's own name, at its very start. */
const CARD_NAME = "DRAGON QUEST IX";

/**
 * The card as the game sets it up the first time it starts with nothing on
 * it: its name, and in both slots an empty header (no adventure log) with
 * the version string, sealed (+16 over +20..+36, +36 over the 80 bytes it
 * writes after it), the rest left erased. What the title screen boots with
 * before a Hero is picked, and what a new Hero's game starts from: a blank
 * card the game would set up itself as it boots, leaving its memory unlike
 * the server's copy's (docs/adr/0006).
 */
export function emptyCard(): Uint8Array<ArrayBuffer> {
  const card = new Uint8Array(SAVE_SIZE).fill(0xff);
  const text = (s: string) => Uint8Array.from(s, (c) => c.charCodeAt(0));
  card.set([...text(CARD_NAME), 0], 0);
  const v = view(card);
  for (const o of [0, SLOT]) {
    card.fill(0, o + 20, o + 120);
    card.set(text(VERSION), o + 24);
    v.setUint32(o + 16, crc32(card.subarray(o + 20, o + 36)), true);
    v.setUint32(o + 36, crc32(card.subarray(o + 40, o + 120)), true);
  }
  return card;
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
 * Slot 0 holds an adventure log (a church save). Not yet in the prologue,
 * where a Hero's only save is the auto-save's quick save (engine/runtime/
 * autosave.c). A Visit needs one: it boots the Quester's Rest, far beyond
 * the prologue's story.
 */
export function hasAdventureLog(save: Uint8Array): boolean {
  return save.length === SAVE_SIZE && save[EXISTS] === 1 && sealed(save, 0);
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
  return {
    name,
    vocation,
    level: save[hero + 2 + vocation] ?? 0,
    map: savedMap(save, o),
  };
}

/** Play time in seconds of the slot at `o` (u16 hours, u8 minutes, u8 seconds). */
export function playTime(save: Uint8Array, o: number): number {
  const v = view(save);
  return (
    v.getUint16(o + PLAY_TIME, true) * 3600 +
    v.getUint8(o + PLAY_TIME + 2) * 60 +
    v.getUint8(o + PLAY_TIME + 3)
  );
}

/**
 * No slot is half-written: every slot the game marked as existing is
 * sealed (a save mid-write isn't), and a quick save isn't older than the
 * adventure log (a church save writes slot 0, then slot 1 over the quick
 * save: in between the card has both, which the game never leaves).
 */
export function complete(save: Uint8Array): boolean {
  if (save.length !== SAVE_SIZE) return false;
  if (![0, SLOT].every((o) => save[o + EXISTS] !== 1 || sealed(save, o))) return false;
  return !hasQuickSave(save) || save[EXISTS] !== 1 || playTime(save, SLOT) >= playTime(save, 0);
}

/**
 * Whether a save the game wrote is one to store, after `latest` (the newest
 * stored or on its way): one the title can resume, no slot half-written, and
 * not the title's "Creating backup" copy of `latest` (when the title loads a
 * quick save it writes slot 0 as it was, the quick save gone, and the
 * auto-save writes a new quick save moments later; storing that copy would
 * replace the newer quick save). The shadow host stores by this rule; the
 * page (net/shadow.ts) tracks the save it expects stored by it too.
 */
export function storable(save: Uint8Array, latest: Uint8Array | null): boolean {
  if (resumeSlot(save) === null || !complete(save)) return false;
  if (!latest || !hasQuickSave(latest) || hasQuickSave(save)) return true;
  return !latest.subarray(0, SLOT).every((b, i) => b === save[i]);
}

const SUSPEND = 28112;
const SUSPEND_BYTES = 532;

/**
 * The save with its quick save made the adventure log: slot 0 = the quick
 * save's state as a normal save (its intermission byte cleared, its map the
 * quick save's, the normal log's own Suspend block kept: a normal save reads
 * that block differently), and slot 1 its mirror, as a normal save leaves the
 * card. What a Visit boots, so nothing since the last church is lost.
 * Unchanged without a quick save.
 */
export function promote(save: Uint8Array): Uint8Array<ArrayBuffer> {
  const out = new Uint8Array(save);
  if (!hasQuickSave(save)) return out;
  const v = view(out);
  out.set(save.subarray(SLOT + 16, SLOT + SLOT), 16);
  out[INTERMISSION] = 0;
  if (sealed(save, 0)) out.set(save.subarray(SUSPEND, SUSPEND + SUSPEND_BYTES), SUSPEND);
  else out.fill(0, SUSPEND, SUSPEND + SUSPEND_BYTES); // no list
  v.setUint16(MAP, v.getUint16(SLOT + WARP, true), true);
  seal(out, 0);
  out.set(out.subarray(16, SLOT), SLOT + 16);
  return out;
}

/** A spot on a map: the map id and the position in fx32 world units (4096 = 1). */
export interface Spot {
  map: number;
  x: number;
  y: number;
  z: number;
}

/** Where a save's quick save resumes (its Warp block), or null without one. */
export function quickSpot(save: Uint8Array): Spot | null {
  if (!hasQuickSave(save)) return null;
  const v = view(save);
  const w = SLOT + WARP;
  return {
    map: v.getUint16(w, true),
    x: v.getInt32(w + 4, true),
    y: v.getInt32(w + 8, true),
    z: v.getInt32(w + 12, true),
  };
}

/**
 * Towns and fields (the ROM's map list: C and M towns, H and F regions), where
 * a Visit's party may meet on the Host's spot. Not dungeons, grottos, the
 * Observatory, the sea or the Quester's Rest's own maps: some places act
 * differently in multiplayer, and a warp there would skip that.
 */
export function meetable(map: number): boolean {
  return (
    (map >= 100 && map <= 410) ||
    (map >= 1100 && map <= 2399) ||
    (map >= 15100 && map <= 17000) ||
    (map >= 20000 && map <= 20341)
  );
}

/** Grottos (the ROM's Z maps), generated from treasure maps. */
export const isGrotto = (map: number) => map >= 40000 && map < 42000;

const STORY = 11568; // chapter, step, substep (u32 each)

/** The story's chapter, step and substep words of the slot at `o` are the same in both saves. */
export function sameStory(a: Uint8Array, b: Uint8Array, o = 0): boolean {
  return a.subarray(o + STORY, o + STORY + 12).every((x, i) => x === b[o + STORY + i]);
}

const MAIN_SAVE_FLAG = 11562; // 1 only for some normal saves (Save_Serialize); 0 in a quick save

/**
 * Back where you were: `after` (a save written in the Quester's Rest, its
 * adventure log in slot 0) as a quick save on `before`'s quick-save spot, as
 * if the player had quick-saved there with everything `after` holds. Slot 1
 * gets slot 0's image with `before`'s Warp block (the spot), Suspend block
 * (the field's own state there) and map word, the intermission byte set,
 * sealed. `after` unchanged when `before` has no quick save.
 */
export function synthesize(after: Uint8Array, before: Uint8Array): Uint8Array<ArrayBuffer> {
  const out = new Uint8Array(after);
  if (!hasQuickSave(before) || !sealed(after, 0)) return out;
  out.set(after.subarray(16, SLOT), SLOT + 16);
  out.set(before.subarray(SLOT + WARP, SLOT + WARP + 28), SLOT + WARP);
  out.set(before.subarray(SLOT + SUSPEND, SLOT + SUSPEND + SUSPEND_BYTES), SLOT + SUSPEND);
  out.set(before.subarray(SLOT + MAP, SLOT + MAP + 2), SLOT + MAP);
  out[SLOT + MAIN_SAVE_FLAG] = 0;
  out[SLOT + INTERMISSION] = 1;
  out[SLOT + EXISTS] = 1;
  seal(out, SLOT);
  return out;
}
