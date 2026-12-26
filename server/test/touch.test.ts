import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { BUTTONS, Console, loadProgram } from "../src/console.ts";
import { bootTime } from "./replay.ts";

const { DQIX_ROM, DQIX_BASE_SAVE } = process.env;

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "touch sampling keeps both edges and the release through a restore",
  () => {
    if (!DQIX_ROM || !DQIX_BASE_SAVE) throw Error("Missing fixtures");
    const program = loadProgram(DQIX_ROM, "");
    const game = new Console(program, { bootTime, save: readFileSync(DQIX_BASE_SAVE) });
    for (let i = 0; i < 2400 && !game.game.party_ready(0); i++)
      game.frame({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
    expect(game.game.party_ready(0)).toBe(1);

    const pointer = 0x02114e54; // TouchInput
    const reading = () => [...new Uint16Array(game.memory.buffer, pointer + 32, 4)];
    const pair = (touch?: { x: number; y: number }, buttons = 0) => {
      game.frame({ buttons, touch });
      game.frame({ buttons, touch });
    };
    pair();
    pair({ x: 255, y: 191 }, BUTTONS.y);
    expect(reading()).toEqual([255, 191, 1, 0]);
    const held = game.state();
    const drag = () => {
      pair({ x: 0, y: 0 });
      expect(reading()).toEqual([0, 0, 1, 0]);
      pair();
      expect(reading()).toEqual([0, 0, 0, 3]);
      expect(game.memory[pointer + 0x54]).toBe(1);
    };
    drag();
    const released = game.state();
    game.restore(held);
    drag();
    expect(Buffer.compare(game.state(), released)).toBe(0);
  },
  20000,
);
