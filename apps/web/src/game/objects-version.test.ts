import { mkdirSync, mkdtempSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { dirname, join } from "node:path";
import { describe, expect, it } from "vitest";
import { objectsVersion } from "./objects-version";

/** A staged bundle with these files (path -> content). */
function stage(files: Record<string, string>): string {
  const dir = mkdtempSync(join(tmpdir(), "objects-version-"));
  for (const [p, c] of Object.entries(files)) {
    mkdirSync(dirname(join(dir, p)), { recursive: true });
    writeFileSync(join(dir, p), c);
  }
  return dir;
}

const base = {
  "clang.wasm.br": "clang",
  "lld.wasm.br": "lld",
  "dqix.js.br": "glue",
  "engine-version": "e1",
  "fonts/main.ttf": "font",
  "pyodide/pyodide.asm.wasm.br": "python",
  "sdk/cc1.txt": "-O1",
  "sdk/sysroot/runtime/cpu.h": "struct cpu;",
  "sdk/recomp/recomp/build.py": "recompiler",
  "sdk/link/runtime.o": "runtime 1",
  "sdk/link.rsp": "-o /out/dqix.wasm",
};

describe("objectsVersion", () => {
  const v = objectsVersion(stage(base));

  it("stays when only what the link reads changes (a runtime-only engine change)", () => {
    const changed = {
      ...base,
      "sdk/link/runtime.o": "runtime 2",
      "sdk/link.rsp": "other",
      "dqix.js.br": "glue 2",
      "lld.wasm.br": "lld 2",
      "engine-version": "e2",
      "fonts/main.ttf": "font 2",
    };
    expect(objectsVersion(stage(changed))).toBe(v);
  });

  it.each([
    ["a header the generated C includes", "sdk/sysroot/runtime/cpu.h"],
    ["the recompiler", "sdk/recomp/recomp/build.py"],
    ["the compile line", "sdk/cc1.txt"],
    ["clang", "clang.wasm.br"],
    ["Pyodide", "pyodide/pyodide.asm.wasm.br"],
  ])("changes with %s", (_, path) => {
    expect(objectsVersion(stage({ ...base, [path]: "changed" }))).not.toBe(v);
  });

  it("changes when the bundle gains a file nobody listed", () => {
    expect(objectsVersion(stage({ ...base, "sdk/new.txt": "x" }))).not.toBe(v);
  });
});
