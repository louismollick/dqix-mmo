import type { Access, Trace } from "./reference.ts";

type Exception = { reason: string; matches: (address: number, access: Access) => boolean };

function exceptions(list: Exception[]) {
  const counts = new Map(list.map((rule) => [rule, 0]));
  return {
    allow(address: number, access: Access) {
      const rule = list.find((r) => r.matches(address, access));
      if (!rule) throw Error(`unexplained byte 0x${address.toString(16)} in ${access.caller}`);
      counts.set(rule, (counts.get(rule) ?? 0) + 1);
    },
    finish() {
      for (const [rule, n] of counts) if (!n) throw Error(`unused exception: ${rule.reason}`);
      return Object.fromEntries(Array.from(counts, ([rule, n]) => [rule.reason, n]));
    },
  };
}

export function account(inputs: Trace["inputs"], modeled: (address: number) => boolean, list: Exception[]) {
  const skips = exceptions(list);
  for (const [at, read] of inputs) if (!modeled(at)) skips.allow(at, read);
  return skips.finish();
}

// Compare the entire memory, including host writes the Wasm trace cannot see.
// Never waive a byte touched by the prediction or changed outside the trace.
export function compare(
  trace: Pick<Trace, "before" | "writes">,
  after: Uint8Array,
  project: (before: Uint8Array) => void,
  list: Exception[],
) {
  const expected = new Uint8Array(trace.before);
  project(expected);
  const skips = exceptions(list);
  let changed = 0;
  if (expected.length !== after.length) throw Error("Memory size changed");
  for (let start = 0; start < after.length; start += 65536) {
    const end = Math.min(start + 65536, after.length);
    const original = trace.before.subarray(start, end);
    if (
      !Buffer.compare(original, after.subarray(start, end)) &&
      !Buffer.compare(original, expected.subarray(start, end))
    )
      continue;
    for (let at = start; at < end; at++) {
      if (trace.before[at] !== after[at]) changed++;
      if (expected[at] === after[at]) continue;
      const writer = trace.writes.get(at);
      if (!writer || expected[at] !== trace.before[at]) throw Error(`mismatch at 0x${at.toString(16)}`);
      skips.allow(at, writer);
    }
  }
  return { changed, excluded: skips.finish() };
}
