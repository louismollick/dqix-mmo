import { crc32, eachSlot, savedMap, sealed } from "@dqix-mmo/protocol/save";
import { describe, expect, test } from "vitest";
import { BotPhase, type BotStatus, startingText } from "./bot";
import { forVisit, QUESTERS_REST_1F, withParty } from "./save";

const bot = (phase: BotPhase): BotStatus => ({ phase, party: 1, tries: 0, frame: 0 });

describe("startingText", () => {
  const names = ["Ann", "Bobbo", "Cid"];
  test("names the others not there yet", () => {
    expect(startingText(names, [bot(BotPhase.waiting), bot(BotPhase.pavo), bot(BotPhase.title)], 0)).toBe(
      "Starting Visit: waiting for Bobbo, Cid",
    );
    expect(startingText(names, [bot(BotPhase.pavo), bot(BotPhase.pavo), bot(BotPhase.waiting)], 1)).toBe(
      "Starting Visit: waiting for Ann",
    );
  });
  test("then this player's own arrival, then the last moments, then nothing", () => {
    expect(startingText(names, [bot(BotPhase.waiting), bot(BotPhase.pavo), bot(BotPhase.waiting)], 1)).toBe(
      "Starting Visit: arriving",
    );
    expect(startingText(names, [bot(BotPhase.done), bot(BotPhase.waiting), bot(BotPhase.done)], 0)).toBe(
      "Starting Visit: almost there",
    );
    expect(startingText(names, [bot(BotPhase.done), bot(BotPhase.done), bot(BotPhase.done)], 0)).toBeNull();
    // asked to end, some already back in the Quester's Rest: still playing, no loading screen
    expect(startingText(names, [bot(BotPhase.ready), bot(BotPhase.done), bot(BotPhase.ready)], 0)).toBeNull();
  });
});

describe("forVisit and withParty", () => {
  test("crc32 is zlib's", () => {
    expect(crc32(new TextEncoder().encode("123456789"))).toBe(0xcbf43926);
  });

  /** A save with slot 0 sealed at map 109 and slot 1 empty. */
  function fakeSave() {
    const s = new Uint8Array(0x10000);
    const v = new DataView(s.buffer);
    for (let i = 136; i < 28644; i++) s[i] = (i * 7) & 0xff;
    v.setUint16(11476, 109, true);
    s.set([0, 3, 2, 1, 4], 7573); // a party of four
    for (const [at, from, to] of [
      [16, 20, 36],
      [36, 40, 132],
      [132, 136, 28644],
    ] as const)
      v.setUint32(at, crc32(s.subarray(from, to)), true);
    return s;
  }

  test("moves sealed slots to the Quester's Rest 1F with the Hero alone, sealed again", () => {
    const s = fakeSave();
    expect(sealed(s, 0)).toBe(true);
    const out = forVisit(s);
    expect(savedMap(out, 0)).toBe(QUESTERS_REST_1F);
    expect(out[7577]).toBe(1);
    expect(sealed(out, 0)).toBe(true);
    expect(savedMap(s, 0)).toBe(109); // the input is left alone
  });

  test("the Host keeps the companions the Guests leave room for", () => {
    expect(forVisit(fakeSave(), 3)[7577]).toBe(3); // 2 players: the Hero and 2 companions
    expect(forVisit(fakeSave(), 1)[7577]).toBe(1);
    const two = eachSlot(fakeSave(), (out) => {
      out[7577] = 2;
    });
    expect(forVisit(two, 3)[7577]).toBe(2); // no more than it has
  });

  test("gives the kept save its party back", () => {
    const before = fakeSave();
    const back = withParty(forVisit(before), before);
    expect([...back.subarray(7573, 7578)]).toEqual([0, 3, 2, 1, 4]);
    expect(savedMap(back, 0)).toBe(QUESTERS_REST_1F);
    expect(sealed(back, 0)).toBe(true);
  });

  test("brings back the companions the game zeroed, and keeps what the Hero earned", () => {
    const before = fakeSave();
    const record = (s: Uint8Array, n: number) => s.subarray(136 + 572 * n, 136 + 572 * (n + 1));
    // The save the Visit wrote: only the Hero (character 0) known, its record changed, the others zeroed.
    const after = eachSlot(forVisit(before), (out) => {
      record(out, 0).fill(7);
      for (const n of [1, 2, 3]) record(out, n).fill(0);
      out.fill(0, 7578 + 18, 7578 + 18 * 4); // the companions' places held nothing
    });
    const back = withParty(after, before);
    expect([...record(back, 0)]).toEqual(new Array(572).fill(7));
    for (const n of [1, 2, 3]) expect(record(back, n)).toEqual(record(before, n));
    expect(back.subarray(7578, 7578 + 18)).toEqual(after.subarray(7578, 7578 + 18)); // the Hero's own
    expect(back.subarray(7578 + 18, 7578 + 18 * 4)).toEqual(before.subarray(7578 + 18, 7578 + 18 * 4));
    expect(sealed(back, 0)).toBe(true);
  });

  test("leaves a slot that isn't sealed as it is", () => {
    const out = forVisit(fakeSave());
    expect(out.subarray(0x8000)).toEqual(new Uint8Array(0x8000));
  });
});
