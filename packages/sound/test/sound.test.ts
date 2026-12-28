import { expect, test } from "bun:test";
import { decode } from "../src/archive.ts";
import { CLOCKS_PER_UPDATE, type DriverState } from "../src/driver.ts";
import type { SoundMessage } from "../src/messages.ts";
import { Mixer, noAssets, partName, STREAM_PART } from "../src/mixer.ts";

/** A bank with one instrument: a looped square of 8 samples, at its own pitch on key 60. */
function assets(events: number[]) {
  const made = noAssets();
  const bank = new DataView(new ArrayBuffer(0x50));
  bank.setUint32(0x38, 1, true);
  bank.setUint32(0x3c, 1 | (0x40 << 8), true);
  for (const [i, byte] of [0, 0, 0, 0, 60, 127, 127, 127, 100, 64].entries()) bank.setUint8(0x40 + i, byte);
  made.sequences.set("bgm/1", new Uint8Array(events));
  made.banks.set("bgm/2", {
    bytes: new Uint8Array(bank.buffer),
    waveArchives: [3, undefined, undefined, undefined],
  });
  const samples = Int8Array.of(100, 100, 100, 100, -100, -100, -100, -100);
  made.waves.set("bgm/3/0", { samples, wide: false, length: 8, loop: 0, timer: 512, delay: 3 });
  return made;
}
const start: SoundMessage = { type: "start", player: 0, archive: "bgm", sequence: 1, offset: 0, bank: 2 };

function play(mixer: Mixer, samples: number) {
  const left = new Float32Array(samples);
  mixer.render(left, new Float32Array(samples));
  return left;
}
const loudest = (samples: Float32Array) => samples.reduce((max, s) => Math.max(max, Math.abs(s)), 0);
const risesIn = (samples: Float32Array) =>
  samples.filter((s, i) => s > 0 && (samples[i - 1] ?? 0) < 0).length;

test("a note plays at its pitch, dies away, and the sequence ends", () => {
  // Tempo 120 is a beat of 48 ticks in half a second: a note of 48 ticks, then the end.
  const mixer = new Mixer(assets([0xe1, 120, 0, 60, 127, 48, 0xff]));
  mixer.receive(start);
  expect(mixer.driver.playing).toBe(1);
  play(mixer, 1000);
  const note = new Float32Array(8000);
  const right = new Float32Array(note.length);
  mixer.render(note, right);
  expect(right).toEqual(note);
  expect(loudest(note)).toBeCloseTo(100 / 128 / 2, 2);
  expect(risesIn(note)).toBe(1000);
  play(mixer, 8000);
  expect(mixer.driver.playing).toBe(0);
  play(mixer, 60000); // (a release of 100 takes 1.6 seconds)
  expect(loudest(play(mixer, 1000))).toBe(0);
});

test("an octave up is twice as fast; pan goes to one side", () => {
  const mixer = new Mixer(assets([0xc0, 0, 72, 127, 48, 0xff]));
  mixer.receive(start);
  play(mixer, 1000);
  expect(risesIn(play(mixer, 8000))).toBe(2000);
  const right = new Float32Array(100);
  mixer.render(new Float32Array(100), right);
  expect(loudest(right)).toBe(0);
});

test("a paused player is silent and carries on; a stopped one is over", () => {
  // The same note again and again.
  const mixer = new Mixer(assets([60, 127, 6, 0x94, 0, 0, 0]));
  mixer.receive(start);
  expect(loudest(play(mixer, 5000))).toBeGreaterThan(0.3);
  mixer.receive({ type: "pause", player: 0, paused: true });
  play(mixer, 5000);
  expect(loudest(play(mixer, 5000))).toBe(0);
  expect(mixer.driver.playing).toBe(1);
  mixer.receive({ type: "pause", player: 0, paused: false });
  play(mixer, 1000);
  expect(loudest(play(mixer, 5000))).toBeGreaterThan(0.3);
  mixer.receive({ type: "unload", archive: "bgm", file: 1 });
  expect(mixer.driver.playing).toBe(0);
});

test("who joins late hears the same from then on", () => {
  const made = assets([0xca, 40, 0xcb, 30, 60, 100, 30, 64, 90, 20, 0x94, 0, 0, 0]);
  const first = new Mixer(made);
  first.receive(start);
  play(first, 341 * 40); // (341 samples are two updates)
  const sent: DriverState = JSON.parse(JSON.stringify(first.driver.state));
  const late = new Mixer(made);
  late.receive({ type: "state", state: sent });
  const heard = play(first, 50000);
  expect(loudest(heard)).toBeGreaterThan(0.1);
  expect(play(late, 50000)).toEqual(heard);
});

test("the server's silent driver ends when the sounding one does", () => {
  const made = assets([60, 127, 30, 62, 127, 30, 0xff]);
  const mixer = new Mixer(made);
  const silent = new Mixer(made).driver;
  mixer.receive(start);
  silent.receive(start);
  for (let i = 0; i < 400; i++) {
    play(mixer, 341);
    for (let update = 0; update < 2; update++) {
      silent.update();
      silent.advance(CLOCKS_PER_UPDATE);
    }
    expect(silent.playing).toBe(mixer.driver.playing);
  }
  expect(silent.playing).toBe(0);
});

test("a stream asks for its parts ahead of time, forgets them, and stops at its end", () => {
  const made = noAssets();
  const length = STREAM_PART * 2 + 500;
  made.streams.set("bgm/9", { length, timer: 512, channels: 2 });
  const mixer = new Mixer(made);
  mixer.receive({
    type: "stream",
    channel: 6,
    archive: "bgm",
    stream: 9,
    side: 0,
    at: 0,
    timer: 512,
    volume: 127,
    shift: 0,
    pan: 0,
  });
  const asked: number[] = [];
  const heard: Float32Array[] = [];
  for (let at = 0; at < length + 1000; at += 100) {
    for (const { part } of mixer.missingParts()) {
      asked.push(part);
      const size = Math.min(STREAM_PART, length - part * STREAM_PART);
      made.parts.set(partName("bgm/9", part, 0), new Int8Array(size).fill(64));
    }
    expect(made.parts.size).toBeLessThanOrEqual(2);
    heard.push(play(mixer, 100));
  }
  expect(asked).toEqual([0, 1, 2]);
  expect(heard.flatMap((h) => [...h]).filter((s) => s === 0.5).length).toBe(length);
});

test("compressed recordings", () => {
  // From GBATEK's recipe: a first value of 0 and step 7, then steps up and down.
  expect([...decode(Uint8Array.of(0, 0, 0, 0, 0x07, 0x0f), 2)]).toEqual([11, 13, -12, -9]);
  expect([...decode(Uint8Array.of(1, 0, 255, 255), 1)]).toEqual([1, -1]);
});
