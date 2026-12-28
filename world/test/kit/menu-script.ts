import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { view } from "@dqix/rom/rom";
import { menuCommands } from "../../src/menu-script.ts";
import type { Call, Machine } from "../../src/script.ts";
import { observe } from "./instrument.ts";
import { probe, ready } from "./reference.ts";

// Compare at the native dispatch boundary. A string argument points
// inside the loaded code. Scripts in world keep the relative offset.
export function menuTrace(c: ReturnType<typeof ready>, script: Uint8Array, live = false) {
  const file = view(script);
  const read = (at: number) => c.view.getInt32(at, true);
  const calls: Call[] = [];
  const responses: { id: number; value: number }[] = [];
  function query(id: number) {
    const response = responses.shift();
    assert(response);
    assert.equal(response.id, id);
    return response.value;
  }
  let state: Machine = { frames: [], globals: [] };
  const counts = { entries: 0, commands: 0, waits: 0 };
  let vm = 0;
  function step(name: string, a: number, b: number, n: number, kind: number) {
    if (name.includes("$")) return;
    const start = name.startsWith("StartScriptEntry_");
    const resume = name.startsWith("ResumeScript_");
    if (start && kind === -2) {
      const header = read(a + 0x44);
      if (!header || Buffer.compare(script.subarray(0, 32), c.memory.subarray(header, header + 32))) return;
      vm = a;
    }
    if (!vm || a !== vm) return;
    const code = read(vm + 0x48);
    if (kind === -2 && name.startsWith("CallScriptNative_")) {
      const args = [];
      for (let j = 1; j < n; j++) {
        const at = b + j * 8,
          tag = read(at),
          value = read(at + 4);
        assert(tag >= 0 && tag <= 3);
        let bits = value;
        if (tag === 2) bits -= code;
        if (tag === 3)
          bits = value < read(vm + 0x10) ? -1 - (value - read(vm + 0x1c)) / 8 : (value - read(vm + 0x30)) / 8;
        args.push({ tag, bits });
      }
      calls.push({ id: read(b + 4), args });
    }
    if (live && kind === -3 && name.startsWith("CallScriptNative_") && n >= 2 && read(b + 8) === 3) {
      const ref = read(b + 12);
      assert.equal(read(ref), 0);
      responses.push({ id: read(b + 4), value: read(ref + 4) });
    }
    if (kind === -3 && (start || resume)) {
      const result = menuCommands(file, state, start ? b : undefined, live ? query : undefined);
      assert.equal(responses.length, 0);
      assert.deepEqual(result, calls);
      counts.commands += calls.length;
      calls.length = 0;
      if (start) counts.entries++;
      const frame = state.frames.at(-1);
      assert.equal(!frame, !!read(vm + 0x3c));
      if (frame) {
        assert.equal(frame.pc, read(vm + 0x38) - code);
        counts.waits++;
        state = structuredClone(state);
      } else vm = 0;
    }
  }
  return { step, counts };
}
if (import.meta.main) {
  const directory = process.env.DQIX_CARTRIDGE;
  assert(directory);
  const source = probe(/^CallScriptNative_|^StartScriptEntry_|^ResumeScript_/);
  const c = ready(source.p, readFileSync(join(directory, "field/shop/input.sav")));
  const g = c.game as typeof c.game & {
    InitScriptVM_ov017_021d4c04(
      vm: number,
      file: number,
      values: number,
      count: number,
      frames: number,
      limit: number,
    ): void;
    StartScriptEntry_ov017_021d4ce4(vm: number, id: number): number;
    ResumeScript_ov017_021d4ccc(vm: number): void;
    trace: WebAssembly.Global;
    observer: WebAssembly.Table;
  };
  const vm = 0x810000,
    bytes = 0x820000;
  const read = (at: number) => c.view.getInt32(at, true);
  // Standalone VM. Capture dispatch before the call into the UI, with
  // zero registered handlers. The separate journey runs the real handlers.
  c.memory.fill(0, vm, bytes);
  const script = source.p.rom.file("data/menu/auction.stb");
  const file = view(script);
  c.memory.set(script, bytes);
  g.InitScriptVM_ov017_021d4c04(vm, bytes, vm + 0x1000, 1024, vm + 0x9000, 512);
  const { step, counts } = menuTrace(c, script);
  observe(g.observer, (i, a, b, n, kind) => {
    if (kind === -2 || kind === -3) step(source.names[i] ?? "", a, b, n, kind);
  });
  g.trace.value = 1;
  for (let i = -1; i < file.getUint32(16, true); i++) {
    const id = i < 0 ? -1 : file.getInt32(file.getUint32(12, true) + i * 8, true);
    assert.notEqual(g.StartScriptEntry_ov017_021d4ce4(vm, id), -1);
    for (let budget = 1000; !read(vm + 0x3c) && budget > 0; budget--) g.ResumeScript_ov017_021d4ccc(vm);
    assert(read(vm + 0x3c));
  }
  assert.equal(counts.entries, 108);
  console.log(counts);
}
