import { Console, type Program } from "../src/console.ts";
import { bootTime } from "./replay.ts";

export const ram = 0x02000000;

export function restoreCall(program: Program, before: Buffer) {
  const c = new Console(program, { bootTime });
  // The loader singleton lives in a C++ static outside DS RAM. Bind it
  // before restoring the captured queue and its loaded experience table.
  const loader = c.game as typeof c.game & { _ZN16BackgroundLoader17InitializeOrResetEv(at: number): void };
  loader._ZN16BackgroundLoader17InitializeOrResetEv(before.readUInt32LE(0x104308));
  c.memory.set(before, ram);
  c.memory[0x01ffd364] = 0;
  c.view.setUint32(c.game.gHost.value + 812, 17, true);
  return c;
}

export function relocate(program: Program, c: Console, overlays: string[]) {
  const fixed = new Set<number>();
  const word = (at: number) => c.view.getUint32(at, true);
  // Keep pointers the game has already changed. Only rebind original
  // function references from the overlays live at this call.
  for (const id of ["main", "ov017", ...overlays]) {
    const module = program.modules.find((m) => m.name === id);
    if (!module) throw Error(id);
    const rom = new DataView(module.bytes.buffer, module.bytes.byteOffset, module.bytes.byteLength);
    for (const [at, index] of program.build.fixups[id] ?? []) {
      if (word(at) === rom.getUint32(at - module.base, true)) {
        fixed.add(at);
        c.view.setUint32(at, index < 0 ? 0 : word(c.game.ds_functions.value + 4 * index), true);
      }
    }
  }
  return fixed;
}
