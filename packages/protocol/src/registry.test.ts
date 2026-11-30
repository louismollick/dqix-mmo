import { expect, test } from "vitest";
import { readMap, type TreasureMap } from "./collection";
import { cardHoldsMap, checkCardMap, mapKey, sightings, tierOf } from "./registry";

/** A map entry as the save keeps it: state bits, kind, location, quality (or legacy boss), level, seed, names. */
function entry(o: {
  state: number;
  kind: number;
  q: number;
  level?: number;
  seed?: number;
  location?: number;
  by?: number[];
}) {
  const m = new Uint8Array(28);
  m[0] = o.state | (o.kind << 3);
  m.set(o.by ?? [18, 57, 57], 1); // discovered by Ann
  m[21] = o.location ?? 5;
  m[23] = o.q;
  m[24] = o.level ?? 0;
  m[26] = (o.seed ?? 0) & 0xff;
  m[27] = (o.seed ?? 0) >> 8;
  return m;
}
const map = (o: Parameters<typeof entry>[0]) => readMap(entry(o)) as TreasureMap;

// Grottos rolled at quality 248 (rollGrotto): Lv 99 (boss 12), Lv 93 (boss 10), Lv 88 (boss 11); then lower.
const LV99 = { kind: 1, q: 248, seed: 165 };
const LV93 = { kind: 1, q: 248, seed: 133 };
const BOSS11 = { kind: 1, q: 248, seed: 141 };
const LV78 = { kind: 1, q: 200, seed: 0 };
const LV33 = { kind: 1, q: 100, seed: 0 };

test("a regular map is its grotto wherever it is buried; a legacy map is its boss at its level", () => {
  const here = map({ ...LV99, state: 4, location: 5 });
  const there = map({ ...LV99, state: 1, location: 77, by: [] });
  expect(here).toMatchObject({ name: "Platinum Maze of Dread", level: 99, boss: 12 });
  expect(mapKey(here)).toBe("g248-165");
  expect(mapKey(there)).toBe(mapKey(here));
  expect(mapKey(map({ ...LV99, seed: 166, state: 4 }))).not.toBe(mapKey(here));

  const baramos = map({ state: 4, kind: 2, q: 3, level: 12, location: 139 });
  expect(mapKey(baramos)).toBe("l3-12");
  expect(mapKey(map({ state: 4, kind: 2, q: 3, level: 13, location: 139 }))).toBe("l3-13");
});

test("tiers: Lv 99, then Lv 90+ or a rarest boss, then Lv 60+", () => {
  const tier = (o: Parameters<typeof entry>[0]) => tierOf(map(o)).id;
  expect(tier({ ...LV99, state: 4 })).toBe("legendary");
  expect(tier({ state: 4, kind: 2, q: 13, level: 99 })).toBe("legendary"); // a legacy boss at 99
  expect(tier({ ...LV93, state: 4 })).toBe("rare");
  expect(tier({ ...BOSS11, state: 4 })).toBe("rare");
  expect(tier({ state: 4, kind: 2, q: 11, level: 90 })).toBe("rare");
  expect(tier({ state: 4, kind: 2, q: 12, level: 60 })).toBe("uncommon"); // legacy bosses 11-13 aren't a grotto's
  expect(tier({ ...LV78, state: 4 })).toBe("uncommon");
  expect(tier({ ...LV33, state: 4 })).toBe("common");
});

test("credit: only a verified Hero's own discovery, never a canvassed or undiscovered copy", () => {
  // Held nameless first (a grotto boss's drop): what makes a later discovery the Hero's own.
  const drop = sightings({ name: "Ann", verified: true }, [map({ ...LV99, state: 1, by: [] })]);
  expect(drop[0]).toMatchObject({ fresh: true, discovers: false, clears: false });
  expect(sightings({ name: "Ann", verified: false }, [map({ ...LV99, state: 1, by: [] })])[0]?.fresh).toBe(
    false,
  );

  const maps = [
    map({ ...LV99, state: 4 }), // found and cleared by Ann
    map({ ...LV93, state: 2 }), // found by Ann
    map({ ...BOSS11, state: 1 }), // carries Ann's name, but not dug up here
    map({ ...LV78, state: 4, by: [18, 18, 18] }), // "AAA" found it: canvassed to Ann, who cleared her copy
  ];
  expect(
    sightings({ name: "Ann", verified: true }, maps).map((s) => [s.fresh, s.discovers, s.clears]),
  ).toEqual([
    [false, true, true],
    [false, true, false],
    [false, false, false],
    [false, false, true],
  ]);
  // Unverified: listed and its clears kept, never credited.
  expect(sightings({ name: "Ann", verified: false }, maps).map((s) => s.discovers)).toEqual([
    false,
    false,
    false,
    false,
  ]);
  // A legacy map is only ever credited by its clears.
  const legacy = sightings({ name: "Ann", verified: true }, [map({ state: 4, kind: 2, q: 3, level: 99 })]);
  expect(legacy[0]).toMatchObject({ discovers: false, clears: true });
  // The same map twice in one save is one sighting.
  const twice = sightings({ name: "Ann", verified: true }, [
    map({ ...LV99, state: 1 }),
    map({ ...LV99, state: 4 }),
  ]);
  expect(twice).toHaveLength(1);
  expect(twice[0]).toMatchObject({ discovers: true, clears: true });
});

test("a guest card keeps its map only when the sender holds it, cleared", () => {
  const held = entry({ ...LV99, state: 4 });
  const card = (m: Uint8Array | null) => {
    const c = new Uint8Array(232);
    c[0] = 18;
    c[11] = 25; // the check-in year's bits stay
    if (m) {
      c.set(m, 80);
      c[80] = ((c[80] ?? 0) & 0xd8) | 1; // as canvass.c shares it
      c[11] = (c[11] ?? 0) | 0x80;
    }
    return c;
  };
  const real = card(held);
  expect(cardHoldsMap(real)).toBe(true);
  expect(checkCardMap(real, [entry({ ...LV33, state: 4 }), held])).toBe(real);

  const forged = card(entry({ ...LV93, state: 4 }));
  const dropped = checkCardMap(forged, [held]);
  expect(cardHoldsMap(dropped)).toBe(false);
  expect(dropped[11]).toBe(25);
  expect(dropped.subarray(80, 108).every((b) => b === 0)).toBe(true);
  expect([...dropped.subarray(0, 11), ...dropped.subarray(12, 80)]).toEqual([
    ...forged.subarray(0, 11),
    ...forged.subarray(12, 80),
  ]);

  expect(cardHoldsMap(checkCardMap(card(held), [entry({ ...LV99, state: 2 })]))).toBe(false); // not cleared
  expect(cardHoldsMap(checkCardMap(card(held), []))).toBe(false); // no save
  const plain = card(null);
  expect(checkCardMap(plain, [])).toBe(plain);
});
