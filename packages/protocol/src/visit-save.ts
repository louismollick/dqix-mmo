/**
 * A save as a Visit boots it, and back, the same in every player's browser
 * (apps/web/src/visit/runner.ts) and on the shadow host (apps/shadow), which
 * runs the same consoles from the same saves:
 *
 *   - moved to the Quester's Rest 1F, so the Visit bot (engine/runtime/
 *     visit_bot.c) always starts at Erinn's counter, a few steps from Pavo,
 *     wherever the player last saved. A normal save keeps the map it was
 *     made on and the game stands the party on that map's start point
 *     (FabLrc/dq9-rust docs/re/save.md, "Position on resume"), so changing
 *     the map is all it takes.
 *   - room in the party: Pavo opens no Rapportal for a Host whose party
 *     has none ("You have a sufficiency of companions already"), so the
 *     Host keeps as many companions as the Guests leave room for, and each
 *     Guest comes alone, as in the original. The game then only knows those:
 *     the save it writes on the Visit has the others' character records
 *     zeroed. The saves the player
 *     keeps get them back from the save before the Visit (withParty).
 *
 * Every copy patches every save the same way before booting it, so the
 * consoles stay in lockstep.
 *
 * Layout (the seals and more: save.ts): in each slot,
 * the character records (572 bytes each, by character number) at +136, the
 * party order (4 character numbers) at +7573, the party size at +7577, each
 * party place's held items (18 bytes) at +7578, the map id (u16) at +11476.
 */
import {
  eachSlot,
  isGrotto,
  meetable,
  promote,
  quickSpot,
  SLOT,
  type Spot,
  sameStory,
  sealed,
  synthesize,
} from "./save";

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

/**
 * A copy of `save` whose slots (the valid ones) resume in the Quester's Rest
 * 1F with only its first `keep` party members (the Host keeps companions in
 * the places the Guests leave free; a Guest comes alone).
 */
export function forVisit(save: Uint8Array, keep = 1): Uint8Array<ArrayBuffer> {
  return eachSlot(save, (out, o) => {
    new DataView(out.buffer).setUint16(o + MAP, QUESTERS_REST_1F, true);
    out[o + PARTY_SIZE] = Math.max(1, Math.min(out[o + PARTY_SIZE] ?? 1, keep));
  });
}

/** The party size a save resumes with (its slot 0). */
export const partySize = (save: Uint8Array) => save[PARTY_SIZE] ?? 1;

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

/**
 * The save console k boots on a Visit of n (with the Visit bot), from its
 * player's save as the Visit started: from the quick save made before it
 * (promote), in the Quester's Rest, the Host with the companions the Guests
 * leave room for, a Guest alone (forVisit).
 */
export const visitBoot = (start: Uint8Array, k: number, n: number) =>
  forVisit(promote(start), k === 0 ? 5 - n : 1);

/**
 * What every console's bot knows of the Host, from its save as the Visit
 * started (the same on every copy): its party size on the Visit, and its
 * spot from before the Visit when the party can meet there (a town or a
 * field); `meet`: a restart's, where the Host stood. The Visit bot's
 * environment (DQIX_VISIT_HOST_PARTY, DQIX_VISIT_MEET).
 */
export function visitHostEnv(host: Uint8Array, n: number, meet?: Spot): Record<string, string> {
  const spot = meet ?? quickSpot(host);
  return {
    DQIX_VISIT_HOST_PARTY: String(partySize(visitBoot(host, 0, n))),
    ...(spot && meetable(spot.map) && { DQIX_VISIT_MEET: `${spot.map},${spot.x},${spot.y},${spot.z}` }),
  };
}

/**
 * The save console k's player keeps after the Visit, from the save the
 * Visit wrote at home and the one it started from: the companions who
 * stayed behind back (withParty), as a quick save on their spot from before
 * the Visit (synthesize). Not into a grotto, and not for a Host (k 0) whose
 * story moved on the Visit (that spot may not be there any more): those stay
 * in the Quester's Rest.
 */
export function visitKept(save: Uint8Array, start: Uint8Array, k: number): Uint8Array<ArrayBuffer> {
  const after = withParty(save, promote(start));
  const spot = quickSpot(start);
  if (!spot || isGrotto(spot.map) || (k === 0 && !sameStory(after, promote(start)))) return after;
  return synthesize(after, start);
}
