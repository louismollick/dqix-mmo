/** With the player's own ROM only: DQIX_ROM=<path> bun test */
import { describe, expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { type Delivery, feed } from "../src/feed.ts";
import { Loader } from "../src/load.ts";
import { Mixer, SAMPLE_RATE } from "../src/mixer.ts";
import { messagesFor, render } from "../src/offline.ts";

const path = process.env.DQIX_ROM;

describe.skipIf(!path)("the game's own sounds", () => {
  const open = () => {
    const file = readFileSync(path ?? "");
    // Buffer.slice retains the entire ROM in each message sent through the port.
    const bytes = new Uint8Array(file.buffer, file.byteOffset, file.byteLength);
    return new Rom((offset, length) => bytes.subarray(offset, offset + length));
  };
  const isLoud = (samples: Float32Array) => samples.some((s) => Math.abs(s) > 0.01);

  test("every song and stream is heard", () => {
    const loader = new Loader(open(), true);
    const { songs, streams } = loader.archive("bgm");
    expect([songs.length, streams.length]).toEqual([64, 3]);
    for (const id of songs)
      expect(isLoud(render(loader, messagesFor(loader, "bgm", "song", id), 6).left)).toBe(true);
    for (const id of streams)
      expect(isLoud(render(loader, messagesFor(loader, "bgm", "stream", id), 6).left)).toBe(true);
  }, 60000);

  test("a song goes on the same for a client that joins late", () => {
    const loader = new Loader(open(), true);
    const first = new Mixer(loader.assets);
    for (const message of messagesFor(loader, "bgm", "song", 2)) {
      loader.load(message);
      first.receive(message);
    }
    const play = (mixer: Mixer) => {
      const left = new Float32Array(341 * 1000);
      mixer.render(left, new Float32Array(left.length));
      return left;
    };
    play(first);
    const state = JSON.parse(JSON.stringify(first.driver.state));
    const other = new Loader(open(), true);
    other.load({ type: "state", state });
    const late = new Mixer(other.assets);
    late.receive({ type: "state", state });
    expect(play(late)).toEqual(play(first));
  });

  test("a jingle ends, a song doesn't", () => {
    const loader = new Loader(open(), false);
    const endOf = (id: number) => {
      const { driver } = new Mixer(loader.assets);
      for (const message of messagesFor(loader, "bgm", "song", id)) {
        loader.load(message);
        driver.receive(message);
      }
      let updates = 0;
      for (; driver.playing && updates < 192 * 60; updates++) {
        driver.update();
        driver.advance(87296);
      }
      return (updates * 87296) / 512 / SAMPLE_RATE;
    };
    expect(endOf(51)).toBeCloseTo(5.67, 1);
    expect(endOf(1)).toBeGreaterThan(59);
  });

  test("the worklet gets what it needs, and no more than fits", async () => {
    const { port1, port2 } = new MessageChannel();
    const rom = open();
    const send = feed(rom, port1);
    const loader = new Loader(rom, false);
    const waves = new Map<string, number>();
    const deliveries: Delivery[] = [];
    port2.onmessage = ({ data }: MessageEvent<Delivery>) => deliveries.push(data);
    const { songs } = loader.archive("bgm");
    // A reconnect restores a song on another player. Its instruments
    // must survive cache pressure until that player changes songs.
    const { driver } = new Mixer(loader.assets);
    const archive = loader.archive("bgm");
    for (const message of archive.start(archive.song(2), 1)) {
      loader.load(message);
      driver.receive(message);
    }
    const restored = [...loader.assets.waves.keys()];
    send([{ type: "state", state: driver.state }]);
    for (const id of songs) {
      send(messagesFor(loader, "bgm", "song", id));
      await Bun.sleep(1);
    }
    for (let i = 0; i < 100 && deliveries.length < songs.length + 1; i++) await Bun.sleep(10);
    port1.close();
    port2.close();
    expect(deliveries.length).toBe(songs.length + 1);
    for (const { added, dropped, messages } of deliveries) {
      for (const [name, wave] of added.waves) waves.set(name, wave.samples?.byteLength ?? 0);
      for (const name of dropped) waves.delete(name);
      for (const name of restored) expect(waves.has(name)).toBe(true);
      const needs = new Loader(rom, false);
      for (const message of messages) needs.load(message);
      for (const name of needs.assets.waves.keys()) expect(waves.has(name)).toBe(true);
      expect([...waves.values()].reduce((sum, size) => sum + size, 0)).toBeLessThan(19 << 20);
    }
  }, 60000);
});
