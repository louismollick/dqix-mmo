import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import type { Hero } from "./hero.ts";

export function readDay(rom: Rom, modules = readProgram(rom)) {
  const main = modules.find((m) => m.name === "main");
  if (!main) throw Error("Missing day cycle");
  const data = view(main.bytes),
    at = 0x020ef07c - main.base;
  const time = (i: number) => data.getFloat32(at + 4 * i, true);
  const morning = time(1),
    day = f(morning + time(2)),
    evening = f(day + time(0));
  return { length: f(evening + time(3)), evening, day, morning, night: 0 };
}
type Cycle = ReturnType<typeof readDay>;
type Period = Exclude<keyof Cycle, "length">;
const f = Math.fround;
export function period(h: Pick<Hero, "dayTimer">, cycle: Cycle): Period {
  const t = h.dayTimer;
  return t >= cycle.evening ? "evening" : t >= cycle.day ? "day" : t >= cycle.morning ? "morning" : "night";
}
type Step = { kind: "setTime"; time: Period | number } | { kind: "tick"; ticks: number; running: boolean };
export function day(h: Hero, cycle: Cycle, a: Step) {
  const before = period(h, cycle);
  let t = h.dayTimer;
  if (a.kind === "tick") {
    if (!Number.isSafeInteger(a.ticks) || a.ticks < 0) throw RangeError("Invalid ticks");
    if (!a.running) return [];
    t = f(t + f(Math.min(3, a.ticks) * f(1 / 60)));
  } else t = typeof a.time === "number" ? f(a.time) : cycle[a.time];
  if (!Number.isFinite(t) || t < 0) throw RangeError("Invalid day timer");
  if (t >= cycle.length) t = f(t - f(Math.trunc(f(t / cycle.length)) * cycle.length));
  if (t >= cycle.length) t = f(t - cycle.length);
  h.dayTimer = t;
  const after = period(h, cycle);
  return after === before ? [] : [{ kind: "period" as const, period: after }];
}

// The two sets of counters track lifetime play and play since the last
// record reset. Only time spent in a Visit advances the multiplayer pair.
export function addPlayTime(h: Hero, seconds: number, multiplayer = false) {
  if (!Number.isSafeInteger(seconds) || seconds < 0) throw RangeError("Invalid elapsed time");
  const records = view(h.records);
  for (const offset of [0x3c, 0xa4]) {
    const at = multiplayer ? offset + 4 : offset;
    const old = records.getUint16(at, true) * 3600 + records.getUint8(at + 2) * 60 + records.getUint8(at + 3);
    const total = Math.min(10000 * 3600 - 1, old + seconds);
    records.setUint16(at, Math.floor(total / 3600), true);
    records.setUint8(at + 2, Math.floor(total / 60) % 60);
    records.setUint8(at + 3, total % 60);
  }
}
