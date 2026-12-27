import { parseArgs } from "node:util";
import { FRAME_MS } from "../../packages/wire/src/messages.ts";
import { mash } from "./mash.ts";
import { pace, routes, start as startRoute } from "./pace.ts";
import { field } from "./session.ts";

const { values } = parseArgs({
  options: {
    route: { type: "string" },
    seed: { type: "string" },
    seeds: { type: "string" },
    rtt: { type: "string" },
    jitter: { type: "string" },
  },
});
const first = Number(values.seed ?? 1),
  count = Number(values.seeds ?? (values.seed ? 1 : values.route ? 0 : 3));
const rtt = Number(values.rtt ?? 112),
  jitter = Number(values.jitter ?? 12);
if (![first, count, rtt, jitter].every((n) => Number.isSafeInteger(n) && n >= 0) || !first)
  throw Error("Invalid parameters");
let ticks = 0,
  failures = 0;
const start = Bun.nanoseconds();
const paced = values.route ? [values.route] : values.seed || values.seeds ? [] : routes;
for (const name of paced) {
  const frames = await pace(name, rtt);
  console.log(name, frames);
  ticks += frames;
}
if (count) {
  const c = field();
  let battle: typeof c | undefined;
  for (let i = first; i < first + count; i++) {
    try {
      if (i % 10 === 0) battle ??= await startRoute("battle");
      const result = await mash(i % 10 === 0 ? (battle ?? c) : c, i, rtt, jitter);
      ticks += result.ticks;
      console.log("seed", i, result.ticks, result.hash, result.actions);
    } catch (error) {
      console.log(String(error));
      failures++;
    }
    if (i % 10 === 0) Bun.gc(true);
  }
}
const elapsed = (Bun.nanoseconds() - start) / 1e9;
console.error(
  `${ticks} ticks, ${elapsed.toFixed(2)}s, ${((ticks * FRAME_MS) / 1000 / elapsed).toFixed(1)}x, ${failures} failures`,
);
process.exitCode = Number(failures > 0);
