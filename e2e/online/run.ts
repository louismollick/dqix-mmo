import { parseArgs } from "node:util";
import { FRAME_MS } from "../../packages/wire/src/messages.ts";
import type { Console } from "../../server/src/console.ts";
import { mash, wideStarts } from "./mash.ts";
import { network } from "./network.ts";
import { pace, routes, start as startRoute, wider } from "./pace.ts";

const { values } = parseArgs({
  options: {
    story: { type: "boolean" },
    part: { type: "string" },
    frame: { type: "string" },
    route: { type: "string" },
    network: { type: "boolean" },
    wide: { type: "boolean" },
    seed: { type: "string" },
    seeds: { type: "string" },
    rtt: { type: "string" },
    jitter: { type: "string" },
  },
});
const first = Number(values.seed ?? 1),
  count = Number(values.seeds ?? (values.seed ? 1 : values.route || values.network ? 0 : 3));
const rtt = Number(values.rtt ?? 112),
  jitter = Number(values.jitter ?? 12);
if (![first, count, rtt, jitter].every((n) => Number.isSafeInteger(n) && n >= 0) || !first)
  throw Error("Invalid parameters");
if (values.story) {
  const { story } = await import("./story.ts");
  await story(values.part, values.frame, rtt, jitter, values.route);
  process.exit();
}
let ticks = 0,
  failures = 0;
const start = Bun.nanoseconds();
const paced = values.route
  ? [values.route]
  : values.network || values.seed || values.seeds
    ? []
    : values.wide
      ? [...routes, ...wider]
      : routes;
for (const name of paced) {
  const frames = await pace(name, rtt);
  console.log(name, frames);
  ticks += frames;
}
if (values.network) ticks += await network();
if (count) {
  const starts = new Map<string, Console>();
  const places = Object.keys(wideStarts);
  for (let i = first; i < first + count; i++) {
    const name = values.wide
      ? (places[(i - 1) % places.length] ?? "field")
      : (["battle", "field", "field", "shop", "dialogue", "companion"][i % 10] ?? "field");
    try {
      const c = starts.get(name) ?? (await startRoute(name));
      starts.set(name, c);
      const result = await mash(c, i, rtt, jitter, values.wide ? wideStarts[name] : undefined);
      ticks += result.ticks;
      console.log("seed", i, name, result.ticks, result.hash, result.actions);
    } catch (error) {
      console.log(values.wide ? `--wide ${name} ${error}` : String(error));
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
