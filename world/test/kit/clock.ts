import assert from "node:assert/strict";
import { addPlayTime, day, period, readDay } from "../../src/clock.ts";
import { field } from "./items.ts";
import { state } from "./reference.ts";

const { p, c, h } = field(),
  cycle = readDay(p.rom, p.modules);
const g = c.game as typeof c.game & {
  _ZN9GameState18CalculateDeltaTimeEy(state: number, us: bigint): void;
  _ZN9GameState15AdvanceDayTimerEv(state: number): void;
  _ZN9GameState11SetDayTimerEf(state: number, t: number): void;
  _ZNK9GameState11GetDayTimerEv(state: number): number;
  _ZNK9GameState12GetTimeOfDayEv(state: number): number;
  _ZN9GameState18SetDayTimerRunningEi(state: number, running: number): void;
  AddPlayTimeHours_020ac614(ptr: number, hours: number): void;
  AddPlayTimeMinutes_020ac644(ptr: number, minutes: number): void;
  AddPlayTimeSeconds_020ac6b8(ptr: number, seconds: number): void;
};
let ticks = 0,
  steps = 0;
for (const time of [...Object.values(cycle), 0, 1.5 * cycle.length, 3 * cycle.length]) {
  g._ZN9GameState11SetDayTimerEf(state, time);
  day(h, cycle, { kind: "setTime", time });
  for (let i = 0; i < 10000; i++) {
    assert.equal(g._ZNK9GameState11GetDayTimerEv(state), h.dayTimer);
    assert.equal(
      g._ZNK9GameState12GetTimeOfDayEv(state),
      ["night", "morning", "day", "evening"].indexOf(period(h, cycle)),
    );
    const running = i % 5 !== 0;
    g._ZN9GameState18SetDayTimerRunningEi(state, +running);
    c.view.setUint32(state + 0x3c8, i % 8, true);
    g._ZN9GameState18CalculateDeltaTimeEy(state, 16666n);
    g._ZN9GameState15AdvanceDayTimerEv(state);
    day(h, cycle, { kind: "tick", ticks: i % 8, running });
    ticks++;
  }
}
const at = 0x810000;
c.memory.set(h.records, at);
for (const seconds of [0, 1, 59, 60, 3599, 3600, 1234567, 9999 * 3600, 1])
  for (const multi of [false, true]) {
    for (const base of [0x3c, 0xa4]) {
      const ptr = at + base + (multi ? 4 : 0);
      g.AddPlayTimeHours_020ac614(ptr, Math.floor(seconds / 3600));
      g.AddPlayTimeMinutes_020ac644(ptr, Math.floor(seconds / 60) % 60);
      g.AddPlayTimeSeconds_020ac6b8(ptr, seconds % 60);
    }
    addPlayTime(h, seconds, multi);
    assert.equal(Buffer.compare(c.memory.subarray(at, at + h.records.length), h.records), 0);
    steps++;
  }
for (const seconds of [0, 1, 65536 * 3600 - 1]) {
  h.playTime = seconds;
  assert.equal(h.playTime, seconds);
}
for (const seconds of [-1, 0.5, 65536 * 3600])
  assert.throws(() => {
    h.playTime = seconds;
  }, RangeError);
console.log({ ticks, steps });
