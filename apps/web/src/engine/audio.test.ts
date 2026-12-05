import { expect, test } from "vitest";
import { WORKLET } from "./audio";

/** The worklet's Player, run here: its messages in, its output out (128 frames a call, as an AudioWorklet's). */
function player(rate: number) {
  let Player: new () => {
    port: { onmessage: (e: { data: unknown }) => void };
    process(i: unknown, o: Float32Array[][]): boolean;
  } = class {} as never;
  new Function("AudioWorkletProcessor", "registerProcessor", "sampleRate", WORKLET)(
    class {
      port = { postMessage() {} };
    },
    (_: string, c: typeof Player) => {
      Player = c;
    },
    rate,
  );
  const p = new Player();
  return {
    push: (v: number, frames: number) =>
      p.port.onmessage({ data: { f: new Float32Array(frames * 2).fill(v), n: frames * 2 } }),
    play(frames: number) {
      const l: number[] = [];
      for (let k = 0; k < frames / 128; k++) {
        const out = [[new Float32Array(128), new Float32Array(128)]];
        p.process([], out);
        l.push(...(out[0]?.[0] ?? []));
      }
      return l;
    },
  };
}

test("sound that starts mid-note fades in over 10 ms (no click), then plays as it is", () => {
  const p = player(32768);
  p.push(0.5, 4096); // 125 ms of a loud note: more than it waits for
  const l = p.play(1024);
  expect(l[0]).toBe(0);
  expect(l[100]).toBeGreaterThan(0);
  expect(l[100]).toBeLessThan(0.25);
  expect(l[400]).toBe(0.5);
  // run dry, then again: it fades in again
  p.play(4096);
  p.push(0.5, 4096);
  expect(p.play(128)[0]).toBe(0);
});
