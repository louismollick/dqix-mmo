/** Reads the decompilation's map of the original program (game/config): symbols and pointers, per module. */
import { existsSync, readdirSync, readFileSync } from "node:fs";
import { join } from "node:path";

export type Sym = {
  name: string;
  kind: "function" | "data" | "bss" | "label";
  addr: number;
  size: number;
  thumb: boolean;
};
/** A word at `from` that points to `to`, or (isCall) a call there. */
export type Pointer = { from: number; to: number; module: string; isCall: boolean };
export type Section = { name: string; start: number; end: number; code: boolean };
export type ModuleConfig = { name: string; symbols: Sym[]; pointers: Pointer[]; sections: Section[] };

const DIR = join(import.meta.dir, "..", "config");
const overlayName = (id: number | string) => `ov${String(id).padStart(3, "0")}`;

function lines(path: string): string[] {
  return existsSync(path) ? readFileSync(path, "utf8").split("\n") : [];
}

function readModule(name: string, dir: string): ModuleConfig {
  const symbols: Sym[] = [];
  for (const l of lines(join(dir, "symbols.txt"))) {
    const m = /^(\S+) kind:(\w+)(?:\((.*?)\))? addr:0x(\w+)/.exec(l);
    if (!m) continue;
    const size = /size=0x(\w+)/.exec(m[3] ?? "")?.[1] ?? "0";
    symbols.push({
      name: m[1] ?? "",
      kind: m[2] as Sym["kind"],
      addr: Number.parseInt(m[4] ?? "", 16),
      size: Number.parseInt(size, 16),
      thumb: m[3]?.startsWith("thumb,") ?? false,
    });
  }
  const pointers: Pointer[] = [];
  for (const l of lines(join(dir, "relocs.txt"))) {
    const m = /^from:0x(\w+) kind:(load|arm_call\w*|arm_branch) to:0x(\w+) (?:add:\S+ )?module:(\S+)/.exec(l);
    if (!m) continue;
    const id = /^overlays?\((.*)\)/.exec(m[4] ?? "")?.[1];
    pointers.push({
      from: Number.parseInt(m[1] ?? "", 16),
      to: Number.parseInt(m[3] ?? "", 16),
      module: id === undefined ? (m[4] ?? "") : id.split(",").map(overlayName).join(","),
      isCall: m[2] !== "load",
    });
  }
  const sections: Section[] = [];
  for (const l of lines(join(dir, "delinks.txt"))) {
    if (/^\S.*:$/.test(l)) break;
    const m = /^ +(\.\w+)\s+start:0x(\w+) end:0x(\w+) kind:/.exec(l);
    if (m)
      sections.push({
        name: m[1] ?? "",
        start: Number.parseInt(m[2] ?? "", 16),
        end: Number.parseInt(m[3] ?? "", 16),
        code: l.includes("kind:code"),
      });
  }
  return { name, symbols, pointers, sections };
}

export function readConfig(): ModuleConfig[] {
  return [
    readModule("main", DIR),
    readModule("itcm", join(DIR, "itcm")),
    readModule("dtcm", join(DIR, "dtcm")),
    ...readdirSync(join(DIR, "overlays"))
      .sort()
      .map((o) => readModule(o, join(DIR, "overlays", o))),
  ];
}
