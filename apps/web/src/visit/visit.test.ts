import { describe, expect, test } from "vitest";
import { BotPhase, type BotStatus, startingText } from "./bot";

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
    // a Guest leaving alone, or home: the others still play
    expect(
      startingText(names, [bot(BotPhase.done), bot(BotPhase.done), bot(BotPhase.leaving)], 0),
    ).toBeNull();
    expect(startingText(names, [bot(BotPhase.done), bot(BotPhase.done), bot(BotPhase.home)], 1)).toBeNull();
  });
});
