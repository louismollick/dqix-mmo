import { expect, test } from "vitest";
import {
  complete,
  crc32,
  hasQuickSave,
  promote,
  resumeSlot,
  SAVE_SIZE,
  SLOT,
  seal,
  sealed,
  summarize,
  withoutQuickSave,
} from "./save";

/** A card as the game leaves it: slot 0 the church's save (map 109, 100 gold), slot 1 a quick save (map 100, 250 gold) or its mirror. */
function card(quick: boolean): Uint8Array<ArrayBuffer> {
  const s = new Uint8Array(SAVE_SIZE);
  const v = new DataView(s.buffer);
  for (const o of [0, SLOT]) {
    s[o + 21] = 1; // exists
    s.set([18, 57, 57], o + 136 + 320); // "Ann"
    v.setUint16(o + 11476, 109, true);
    v.setUint32(o + 11448, 100, true);
    s.fill(7, o + 28112, o + 28112 + 532); // a normal save's Suspend block
  }
  if (quick) {
    s[SLOT + 20] = 1; // intermission
    v.setUint32(SLOT + 11448, 250, true);
    v.setUint16(SLOT + 27104, 100, true); // the spot: map 100
    s.fill(9, SLOT + 28112, SLOT + 28112 + 532); // a quick save's Suspend block
  }
  seal(s, 0);
  seal(s, SLOT);
  return s;
}
const gold = (s: Uint8Array, o: number) => new DataView(s.buffer).getUint32(o + 11448, true);

test("the title resumes a quick save first, and the summary says so", () => {
  expect(resumeSlot(card(true))).toBe(SLOT);
  expect(resumeSlot(card(false))).toBe(0);
  expect(summarize(card(true))).toEqual({ name: "Ann", vocation: 0, level: 0, map: 100, quick: true });
  expect(summarize(card(false))?.quick).toBe(false);
});

test("a slot the game is still writing isn't complete", () => {
  const s = card(true);
  expect(complete(s)).toBe(true);
  s[SLOT + 5000] = (s[SLOT + 5000] ?? 0) ^ 1;
  expect(complete(s)).toBe(false);
});

test("nor a church save caught between its two slots (a newer log behind an older quick save)", () => {
  const s = card(true);
  new DataView(s.buffer).setUint16(16024, 5, true); // slot 0: 5 hours played, the quick save: 0
  seal(s, 0);
  expect(complete(s)).toBe(false);
});

test("promote makes the quick save the adventure log, with the log's own Suspend block", () => {
  const p = promote(card(true));
  expect(hasQuickSave(p)).toBe(false);
  expect([sealed(p, 0), sealed(p, SLOT)]).toEqual([true, true]);
  expect(gold(p, 0)).toBe(250);
  expect(new DataView(p.buffer).getUint16(11476, true)).toBe(100);
  expect(p[28112]).toBe(7);
  expect(p.subarray(SLOT + 16)).toEqual(p.subarray(16, SLOT)); // slot 1 its mirror
  expect(promote(card(false))).toEqual(card(false)); // nothing to promote
});

test("without the quick save the title offers the church's save, its version string kept", () => {
  const w = withoutQuickSave(card(true));
  expect(resumeSlot(w)).toBe(0);
  expect(w[SLOT + 21]).toBe(0);
  const v = new DataView(w.buffer); // its header sealed again, as the game writes an empty one
  expect(v.getUint32(SLOT + 16, true)).toBe(crc32(w.subarray(SLOT + 20, SLOT + 36)));
  expect(complete(w)).toBe(true);
  expect(withoutQuickSave(card(false))).toEqual(card(false));
});
