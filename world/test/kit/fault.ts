import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";

// Run each gate in a clean process. The preload changes one expression in
// memory, leaving the checkout alone even when a test crashes.
const faults = [
  {
    name: "omit the collection increment",
    file: "items.ts",
    gate: "shop.ts",
    from: "hero.itemCount = Math.min(500, hero.itemCount + 1);",
    to: "{}",
    caught: /unexplained byte 0x20fa92d in memcpy/,
  },
  {
    name: "read and write the bank as the wallet",
    file: "hero.ts",
    gate: "saves.ts",
    from: /0x2cb8/g,
    to: "0x2cbc",
    caught: /loaded gold/,
  },
];
if (import.meta.main) {
  for (const [id, fault] of faults.entries()) {
    const gate = join(import.meta.dir, fault.gate);
    const clean = Bun.spawnSync([process.execPath, gate]);
    assert.equal(clean.exitCode, 0, clean.stderr.toString());
    const mutant = Bun.spawnSync([process.execPath, "--preload", import.meta.path, gate], {
      env: { ...process.env, DQIX_FAULT: String(id) },
    });
    assert.notEqual(mutant.exitCode, 0, fault.name);
    assert.match(mutant.stderr.toString(), fault.caught);
    console.log("Caught", fault.name);
  }
} else {
  const fault = faults[Number(process.env.DQIX_FAULT)];
  if (!fault) throw Error("Unknown fault");
  Bun.plugin({
    name: fault.name,
    setup(build) {
      build.onLoad({ filter: new RegExp(`/world/src/${fault.file}$`) }, ({ path }) => {
        assert.equal(path, join(import.meta.dir, "../../src", fault.file));
        const source = readFileSync(path, "utf8");
        const contents = source.replace(fault.from, fault.to);
        assert.notEqual(contents, source, "Fault no longer matched");
        return { contents, loader: "ts" };
      });
    },
  });
}
