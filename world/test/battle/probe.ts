import { B, type Observe } from "../../src/battle/arena.ts";
import type { BattleAction } from "../../src/battle/events.ts";
import { initializedData, instrument, observe } from "../kit/instrument.ts";

// The recordings have the intended slot and every result, but predate
// recipient IDs and caster MP. Check both against the compiled action lists
// separately, then compare every field present in the original recordings.
export function recordedEvents(events: BattleAction[], mem: Buffer) {
  return events.map((event, i) => {
    const action = B + 0x821c + 40 * i;
    let at = mem.readUInt32LE(action + 16);
    const actors = event.actors.map(({ mp, ...actor }) => {
      if (mp !== (actor.id < 4 ? mem.readUInt16LE(at + 36) : null)) throw Error("Wrong action MP");
      at = mem.readUInt32LE(at + 48);
      return actor;
    });
    at = mem.readUInt32LE(action + 20);
    const targets = event.targets.map(({ recipient, ...target }) => {
      const slots = [14, 16, 18].map((offset) => mem.readUInt16LE(at + offset));
      const last = slots.slice(0, mem.readUInt8(at + 23)).at(-1) ?? slots[0];
      if (recipient !== last) throw Error("Wrong recipient for recorded action");
      at = mem.readUInt32LE(at + 32);
      return target;
    });
    return { ...event, actors, targets };
  });
}

export function next(seed: string) {
  return BigInt.asUintN(64, BigInt(`0x${seed}`) * 0x5d588b656c078965n + 0x269ec3n).toString(16);
}
export function probe(wasm: Buffer, coverage = false) {
  const { names, code, sites } = instrument(wasm, coverage ? /.*/ : /^ProcessCombatTurn$/);
  const hits = new Set<number>(),
    calls = new Set<number>(),
    stack: number[] = [];

  const data = initializedData(wasm);
  const draws: [string, string][] = [];
  const writes = new Uint8Array(0x8e98);
  let memory: Buffer;
  let gameState = 0;
  const attach: Observe = (g, mem) => {
    if (!g.observer || !g.trace) throw Error("Missing observer");
    memory = mem;
    gameState = g._ZN9GameState11GetInstanceEv();
    const filled = new Uint8Array(mem.length);
    function mark(a: number, n: number) {
      filled.fill(1, a, a + n);
    }
    for (const { at, size } of data) mark(at, size);
    stack.length = 0;
    draws.length = 0;
    writes.fill(0);
    let prior = "";
    observe(g.observer, (i, x, n, d, f) => {
      if (f === -1) {
        if (coverage) hits.add(x + Math.min(n >>> 0, d));
        return;
      }
      if (f < 0) {
        if (coverage) {
          if (f === -2) {
            calls.add(i);
            stack.push(i);
          } else stack.pop();
        }
        if (f === -2 && names[i] === "ProcessCombatTurn") writes.fill(0);
        if (names[i]?.includes("NextRandom")) {
          const seed = mem.readBigUInt64LE(x).toString(16);
          if (f === -2) prior = seed;
          else if (seed !== prior) {
            if (seed !== next(prior)) throw Error("Unexpected random step");
            draws.push([seed, names[d] ?? ""]);
            prior = seed;
          }
        }
        return;
      }
      if (d) {
        mark(x, n);
        if (x >= B && x < B + writes.length) writes.fill(1, x - B, x - B + n);
        return;
      }
      for (let j = x; j < x + n; j++)
        if (!filled[j]) throw Error(`Missing rule input at ${j.toString(16)} in ${names[i]}`);
    });
    g.trace.value = 1;
    return mark;
  };
  return {
    code,
    coverage: { names, sites, hits, calls, stack },
    draws,
    writes,
    attach,
    get mem() {
      return memory;
    },
    get records() {
      return memory.subarray(gameState + 0x7540, gameState + 0x75f0);
    },
  };
}
