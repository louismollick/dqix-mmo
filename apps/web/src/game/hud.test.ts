import { expect, test } from "vitest";
import { type EngineHud, hudShown, mapScale, overlaps, placePlate, readParty } from "./hud";

/** Main RAM as a sparse map of bytes, read like game/ram.ts. */
function fakeRam() {
  const bytes = new Map<number, number>();
  const u8 = (a: number) => bytes.get(a) ?? 0;
  const u16 = (a: number) => u8(a) | (u8(a + 1) << 8);
  return {
    u8,
    u16,
    u32: (a: number) => (u16(a) | (u16(a + 2) << 16)) >>> 0,
    set(a: number, v: number, n: number) {
      for (let i = 0; i < n; i++) bytes.set(a + i, (v >>> (8 * i)) & 0xff);
    },
    text(a: number, s: string) {
      for (const [i, c] of [...s].entries()) bytes.set(a + i, c.charCodeAt(0));
    },
  };
}

const NAMES = 0x020fb258;
const RECORDS = 0x020f3888;

test("the party: names in the menus' order, each record found by its name", () => {
  const r = fakeRam();
  const member = (slot: number, rec: number, name: string, lv: number, hp: number, hpMax: number) => {
    r.text(NAMES + 0x34 * slot, name);
    r.set(NAMES + 0x34 * slot + 0x32, lv, 2);
    const at = RECORDS + 0x964 * rec;
    r.text(at, name);
    r.set(at - 0x20, hp, 2);
    r.set(at - 0x1e, 5, 2);
    r.set(at + 0x30, hpMax, 2);
    r.set(at + 0x32, 9, 2);
  };
  member(0, 1, "Adenine", 91, 481, 500);
  member(1, 0, "Emmett", 78, 0, 327);
  expect(readParty(r)).toEqual([
    { name: "Adenine", level: 91, hp: 481, hpMax: 500, mp: 5, mpMax: 9 },
    { name: "Emmett", level: 78, hp: 0, hpMax: 327, mp: 5, mpMax: 9 },
  ]);
  // in a battle: the battle's own numbers (the record's wait for its end)
  r.set(RECORDS + 0x964 + 0x58, 300, 2);
  r.set(RECORDS + 0x964 + 0x5a, 4, 2);
  r.set(RECORDS + 0x964 + 0x5c, 500, 2);
  r.set(RECORDS + 0x964 + 0x5e, 9, 2);
  expect(readParty(r, true)[0]).toEqual({ name: "Adenine", level: 91, hp: 300, hpMax: 500, mp: 4, mpMax: 9 });
  expect(readParty(r, true)[1]).toEqual({ name: "Emmett", level: 78, hp: 0, hpMax: 327, mp: 5, mpMax: 9 }); // its battle numbers not set: the record's
  r.set(RECORDS + 0x964 - 0x20, 999, 2); // more HP than its max: not the game's party yet
  expect(readParty(r)).toEqual([]);
  expect(readParty(fakeRam())).toEqual([]);
});

test("the map's scale: pixels per world unit from the picture's descriptor", () => {
  const r = fakeRam();
  expect(mapScale(r)).toBe(0);
  r.set(0x020fdc5c, 0x02100000, 4);
  r.set(0x02100000 + 0x38, 0x1800, 4);
  expect(mapScale(r)).toBe(1.5);
});

const field: EngineHud = {
  map: true,
  topBlank: false,
  battle: false,
  dialogue: false,
  menuPage: false,
  story: false,
  nameKeys: false,
  scene: false,
  heroMark: { x: 120, y: 90 },
  active: -1,
  windows: [],
};

test("what the HUD shows when", () => {
  const all = { party: true, minimap: true, who: true, chat: true };
  const none = { party: false, minimap: false, who: false, chat: false };
  expect(hudShown(field, true)).toEqual(all);
  expect(hudShown(field, false)).toEqual({ ...none, chat: true, party: true }); // title screen: chat and our Party
  expect(hudShown({ ...field, dialogue: true }, true)).toEqual({ ...none, minimap: true });
  expect(hudShown({ ...field, map: false, topBlank: true }, true)).toEqual(none); // cutscene
  expect(hudShown({ ...field, menuPage: true }, true)).toEqual(none);
  expect(hudShown({ ...field, story: true }, true)).toEqual(none); // a movie
  expect(hudShown({ ...field, scene: true }, true)).toEqual(none); // the starry sky's narration
  expect(hudShown({ ...field, map: false }, true)).toEqual({ ...all, minimap: false }); // an item's card
  // battles: no map; the battle's own message box isn't someone talking
  expect(hudShown({ ...field, map: false, battle: true, dialogue: true }, true)).toEqual({
    ...all,
    minimap: false,
    who: false,
  });
});

test("the place name's plate", () => {
  const top = new Uint32Array(256 * 192);
  expect(placePlate(top)).toBeNull();
  for (let x = 197; x < 253; x++) top[256 + x] = 0xd39230; // (its rim at 253-255)
  expect(placePlate(top)).toEqual({ x: 196, w: 60 });
});

test("overlaps", () => {
  const box = { x: 10, y: 10, w: 10, h: 10 };
  expect(overlaps(box, [])).toBe(false);
  expect(overlaps(box, [{ x: 20, y: 10, w: 5, h: 5 }])).toBe(false); // touching
  expect(
    overlaps(box, [
      { x: 0, y: 0, w: 5, h: 5 },
      { x: 19, y: 19, w: 5, h: 5 },
    ]),
  ).toBe(true);
});
