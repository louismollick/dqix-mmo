import { expect, test } from "bun:test";
import { debug, debugGame } from "./debug-game.ts";

test.skipIf(!debug)("a large monster with more than twelve outer cells keeps the ARM destination", () => {
  const game = debugGame() as {
    memory: WebAssembly.Memory;
    PlanCombatantDestination_ov025_021e16c8(...args: number[]): void;
  };
  const ram = new Uint8Array(game.memory.buffer);
  const view = new DataView(ram.buffer);
  const word = (at: number, value: number) => view.setUint32(at, value, true);
  const fighter = 0x02300000,
    target = fighter + 12,
    map = fighter + 0x20,
    action = fighter + 0x80;
  function member(entry: number, object: number, id: number, mark: number, cell: number) {
    ram.set([id, mark], entry);
    word(entry + 8, object);
    word(object + 4, id);
    const state = object + 0x150;
    word(object + 0x13c, state);
    ram.set([cell, 255, 255], state + 0x1c); // current, destination, reservation
    ram[map + cell] = mark;
    return state;
  }
  const state = member(fighter, fighter + 0x100, 0, 0xf2, 0);
  const monster = fighter + 0x300,
    data = fighter + 0x500;
  member(target, monster, 192, 0xf3, 40);
  word(monster, 0x400);
  word(monster + 0x148, data);
  word(data + 0x10, 1 << 29); // One extra ring puts more than twelve cells in reach.

  // The fighter is waiting its turn, so the action has no matching actor.
  game.PlanCombatantDestination_ov025_021e16c8(fighter, target, map, action, 0, 0, 0);
  expect(ram[state + 0x1d]).toBe(19); // Original ARM result for this formation.
});
