import { expect, test } from "bun:test";
import { spawnSync } from "node:child_process";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { armShifts } from "./shifts.ts";

const { LLVM_BIN = "" } = process.env;

/** Compiles one shift the way build.ts does, and runs it. */
function shift(expression: string) {
  const dir = mkdtempSync(join(tmpdir(), "shift-"));
  const clang = (args: string[], input: string) => {
    const options = ["--target=wasm32", "-O2", ...args, "-"];
    const r = spawnSync(join(LLVM_BIN, "clang"), options, { input, encoding: "utf8" });
    if (r.status !== 0) throw new Error(r.stderr);
    return r.stdout;
  };
  try {
    const ir = clang(
      ["-x", "c", "-Xclang", "-disable-llvm-passes", "-emit-llvm", "-S", "-o", "-"],
      `__attribute__((export_name("shift"))) int shift(int x, int n) { return ${expression}; }`,
    );
    const file = join(dir, "shift.wasm");
    clang(["-nostdlib", "-Wl,--no-entry", "-o", file, "-x", "ir"], armShifts(ir));
    const { shift } = new WebAssembly.Instance(new WebAssembly.Module(readFileSync(file))).exports;
    if (typeof shift !== "function") throw new Error("no shift");
    return (x: number, n: number): number => shift(x, n);
  } finally {
    rmSync(dir, { recursive: true });
  }
}

test.skipIf(!LLVM_BIN)("shifts by 32 or more empty the register, by its low byte, as on the DS", () => {
  const left = shift("x << n");
  const right = shift("(int)((unsigned)x >> n)");
  const signed = shift("x >> n");
  for (const [n, l, r, s] of [
    [0, -8, -8, -8],
    [4, -128, 0x0fffffff, -1],
    [31, 0, 1, -1],
    [32, 0, 0, -1],
    [37, 0, 0, -1],
    [255, 0, 0, -1],
    [-1, 0, 0, -1],
    [256, -8, -8, -8],
  ] as const) {
    expect([n, left(-8, n), right(-8, n), signed(-8, n)]).toEqual([n, l, r, s]);
  }
  // A mask in the source stays what it says.
  expect(shift("1 << (n & 31)")(0, 33)).toBe(2);
});
