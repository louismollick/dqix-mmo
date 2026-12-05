/**
 * Test saves: a copy of a base save with the place it resumes at, the party
 * size, the Hero's name, hair colour and the player ID changed, both slots
 * sealed again.
 * Base saves are your own (or DQIX/editor's demo save) and stay out of git;
 * write the results to a gitignored dir (engine/build/saves/ by default in
 * the Visit harness).
 *
 *   bun scripts/make-test-save.ts <base.sav> <out.sav> [options]
 *     --place P    qr (Quester's Rest 1F, at Erinn's counter), stornway-field
 *                  (Western Stornway Region, a field with monsters) or a map id
 *     --party N    party size 1-4 (the first N of the base save's party order)
 *     --player K   player K (0-3): a Hero name, player ID and hair colour of its
 *                  own (Ann, Bobbo, Cid, Dee), so saves made from one base
 *                  differ, and look different as Ghosts
 *     --name S     the Hero's name (A-Z a-z 0-9, 10 at most)
 *     --id HEX     the 48-bit player ID (the game tells players apart by it)
 *
 * A normal save resumes on its map's start point (the game stands the party
 * there), so the place is a map id. The base must be past the point where
 * Pavo opens the Rapportal for Visits; no flag is set for it here: the Visit
 * bot answers Pavo's first-time explanations by itself.
 *
 * Layout (per slot; see packages/protocol/src/visit-save.ts for the seals): characters
 * from +136, 572 bytes each, the Hero first after the ones waiting at Patty's
 * (their count at +7572); a name at +320 in a character, 10 bytes in the
 * game's charset (A-Z 18.., a-z 44.., 0-9 8.., 0 pads); the look at +352 in a
 * character, the game's 28-byte look (engine/runtime/ghost.c: the live one
 * at +0x488), its hair colour in the low 4 bits of its byte 0x15; the player
 * ID at +11520 (low 48 bits of a u64).
 */
import { readFileSync, writeFileSync } from "node:fs";
import { parseArgs } from "node:util";
import { eachSlot, savedMap } from "../packages/protocol/src/save";

const STANDBY = 7572;
const PARTY_SIZE = 7577;
const MAP = 11476;
const PLAYER_ID = 11520;
const CHARACTERS = 136;
const CHARACTER = 572;
const NAME = 320;
const NAME_LENGTH = 10;
const HAIR = 352 + 0x15;

/** Places a test save can resume at, by name. */
export const PLACES = { qr: 50101, "stornway-field": 20002 } as const;
export type Place = keyof typeof PLACES;

/** Distinct players for saves made from one base (the Visit harness's consoles). */
export const PLAYERS = [
  { name: "Ann", id: 0x0a11ce000001n, hair: 3 },
  { name: "Bobbo", id: 0x0b0bb0000002n, hair: 5 },
  { name: "Cid", id: 0x0c1d00000003n, hair: 7 },
  { name: "Dee", id: 0x0dee00000004n, hair: 9 },
] as const;

export type TestSave = {
  place?: Place | number;
  party?: number;
  name?: string;
  hair?: number;
  id?: bigint;
};

/** The game's charset for names: letters and digits only. */
function encodeName(name: string): Uint8Array {
  if (name.length < 1 || name.length > NAME_LENGTH) throw new Error(`name "${name}": 1 to 10 characters`);
  const out = new Uint8Array(NAME_LENGTH);
  [...name].forEach((ch, i) => {
    const c = ch.charCodeAt(0);
    if (c >= 65 && c <= 90) out[i] = c - 65 + 18;
    else if (c >= 97 && c <= 122) out[i] = c - 97 + 44;
    else if (c >= 48 && c <= 57) out[i] = c - 48 + 8;
    else throw new Error(`name "${name}": only A-Z a-z 0-9`);
  });
  return out;
}

/** A copy of `base` with these changes in every valid slot, sealed again. */
export function makeTestSave(base: Uint8Array, t: TestSave): Uint8Array<ArrayBuffer> {
  return eachSlot(base, (out, o) => {
    const v = new DataView(out.buffer);
    if (t.place !== undefined)
      v.setUint16(o + MAP, typeof t.place === "number" ? t.place : PLACES[t.place], true);
    if (t.party !== undefined) {
      const had = out[o + PARTY_SIZE] as number;
      if (t.party < 1 || t.party > 4) throw new Error("party: 1 to 4");
      if (t.party > had) throw new Error(`party: the base save has ${had} in its party`);
      out[o + PARTY_SIZE] = t.party;
    }
    const hero = o + CHARACTERS + CHARACTER * (out[o + STANDBY] as number);
    if (t.name !== undefined) out.set(encodeName(t.name), hero + NAME);
    if (t.hair !== undefined) {
      if (!Number.isInteger(t.hair) || t.hair < 0 || t.hair > 9) throw new Error("hair: 0 to 9");
      out[hero + HAIR] = ((out[hero + HAIR] as number) & 0xf0) | t.hair;
    }
    if (t.id !== undefined) {
      const kept = v.getBigUint64(o + PLAYER_ID, true) & 0xffff000000000000n;
      v.setBigUint64(o + PLAYER_ID, kept | (t.id & 0xffffffffffffn), true);
    }
  });
}

/** The save player k uses in a test made from one base save. */
export function playerSave(base: Uint8Array, k: number, t: TestSave = {}): Uint8Array<ArrayBuffer> {
  const p = PLAYERS[k];
  if (!p) throw new Error(`player ${k}: 0 to ${PLAYERS.length - 1}`);
  return makeTestSave(base, { name: p.name, id: p.id, hair: p.hair, ...t });
}

if (import.meta.main) {
  const { values: o, positionals } = parseArgs({
    allowPositionals: true,
    options: {
      place: { type: "string" },
      party: { type: "string" },
      player: { type: "string" },
      name: { type: "string" },
      id: { type: "string" },
    },
  });
  const [inp, outp] = positionals;
  if (!inp || !outp) throw new Error("usage: bun scripts/make-test-save.ts <base.sav> <out.sav> [options]");
  const t: TestSave = {};
  if (o.place) t.place = /^\d+$/.test(o.place) ? Number(o.place) : (o.place as Place);
  if (t.place !== undefined && typeof t.place !== "number" && !(t.place in PLACES))
    throw new Error(`place: ${Object.keys(PLACES).join(", ")} or a map id`);
  if (o.party) t.party = Number(o.party);
  if (o.name) t.name = o.name;
  if (o.id) t.id = BigInt(`0x${o.id}`);
  const base = readFileSync(inp);
  const save = o.player ? playerSave(base, Number(o.player), t) : makeTestSave(base, t);
  writeFileSync(outp, save);
  console.log(`${outp}: map ${savedMap(save)}`);
}
