/**
 * Overlays share memory: only one of those at an address is loaded at a time.
 * The original calls an address and gets whichever is there; here a call
 * names one function, so naming the wrong overlay's would run the wrong code.
 */
import type { ModuleConfig, Pointer } from "./config.ts";
import type { FuncSym } from "./wasmobj.ts";

type Place = { module: ModuleConfig; addr: number; size: number };

const rangeOf = (m: ModuleConfig) =>
  [Math.min(...m.sections.map((s) => s.start)), Math.max(...m.sections.map((s) => s.end))] as const;

/**
 * Compares every call between modules with the original's. Throws for one that
 * can't be right. Returns those the original's code leaves open ("source:name"
 * to the overlay the name says), which the build then checks as they happen.
 */
export function overlayCalls(symbolsOf: Map<string, FuncSym[]>, config: ModuleConfig[]): Map<string, number> {
  const ranges = new Map(config.map((m) => [m.name, rangeOf(m)]));
  const shareMemory = (a: string, b: string) => {
    const [x, y] = [ranges.get(a), ranges.get(b)];
    return a !== b && x !== undefined && y !== undefined && x[0] < y[1] && y[0] < x[1];
  };
  const places = new Map<string, Place>();
  const functionAt = new Set<string>();
  const calls = new Map<string, Pointer[]>(); // by module and target
  for (const module of config) {
    for (const s of module.symbols)
      if (s.kind === "function") {
        places.set(s.name, { module, addr: s.addr, size: s.size });
        functionAt.add(`${module.name}:${s.addr}`);
      }
    for (const p of module.pointers) {
      const key = `${module.name}:${p.to}`;
      const list = calls.get(key);
      if (list) list.push(p);
      else calls.set(key, [p]);
    }
  }
  const wrong: string[] = [];
  const doubtful = new Map<string, number>();
  for (const [source, functions] of symbolsOf) {
    const own = functions.flatMap((f) => (f.defined ? (places.get(f.name) ?? []) : []));
    for (const f of functions) {
      const callee = f.defined ? undefined : places.get(f.name);
      if (!callee?.module.name.startsWith("ov")) continue;
      const id = callee.module.name;
      for (const caller of own) {
        const inCaller = (p: Pointer) => p.from >= caller.addr && p.from < caller.addr + caller.size;
        for (const call of calls.get(`${caller.module.name}:${callee.addr}`)?.filter(inCaller) ?? []) {
          const possible = call.module
            .split(",")
            .filter((o) => !shareMemory(o, caller.module.name) && functionAt.has(`${o}:${callee.addr}`));
          if (!possible.includes(id))
            wrong.push(`${source}: calls ${f.name}, the original's is in ${possible}`);
          else if (possible.length > 1) doubtful.set(`${source}:${f.name}`, Number(id.slice(2)));
        }
      }
    }
  }
  if (wrong.length) throw new Error(`calls to the wrong overlay:\n${wrong.join("\n")}`);
  return doubtful;
}
