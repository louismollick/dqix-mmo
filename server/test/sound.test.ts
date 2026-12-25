/** With the ROM only: DQIX_ROM=<path> bun test */
import { describe, expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { Loader } from "@dqix/sound/load";
import { Sound } from "../src/sound.ts";

const path = process.env.DQIX_ROM;

describe.skipIf(!path)("the game's sound on the server", () => {
  const bytes = path ? readFileSync(path) : new Uint8Array();
  const loader = path && new Loader(new Rom((at, length) => bytes.subarray(at, at + length)), false);

  /** What the game sends to play a jingle on player 3. */
  function playJingle() {
    if (!loader) throw new Error("no ROM");
    const sound = new Sound(loader);
    const { sequence, offset, bank } = loader.archive("bgm").song(51);
    sound.frame();
    sound.command(0x02, Int32Array.of(3, 0, sequence, offset, bank));
    sound.command(0x06, Int32Array.of(3, 6, -50, 2));
    sound.command(0x03, Int32Array.of(3));
    expect(sound.messages).toEqual([
      { type: "prepare", player: 3, archive: "bgm", sequence, offset, bank },
      { type: "player", player: 3, parameter: "fade", value: -50 },
      { type: "startPrepared", player: 3 },
    ]);
    return { sound, loader };
  }
  function framesLeft(sound: Sound) {
    let frames = 0;
    for (; sound.playing !== 0 && frames < 1000; frames++) sound.frame();
    return frames;
  }

  test("the game learns when a jingle is over", () => {
    const { sound } = playJingle();
    expect(sound.playing).toBe(1 << 3);
    expect(framesLeft(sound)).toBe(339); // 5.67 seconds
    expect(sound.messages).toEqual([]);
  });

  test("a restored game goes on at the same place", () => {
    const { sound, loader } = playJingle();
    for (let i = 0; i < 100; i++) sound.frame();
    const restored = new Sound(loader);
    restored.state = JSON.parse(JSON.stringify(sound.state));
    expect(restored.messages.map((m) => m.type)).toEqual(["state"]);
    expect(framesLeft(restored)).toBe(framesLeft(sound));
  });
});
