import { existsSync, readFileSync } from "node:fs";
import { join } from "node:path";

const path = join(process.env.DQIX_BUILD ?? join(import.meta.dir, "../../game/build"), "game.wasm");
const code = existsSync(path) && new WebAssembly.Module(readFileSync(path));
export const debug = code && WebAssembly.Module.exports(code).some(({ name }) => name === "func_020d05ec");

// Call individual debug exports without loading a ROM or starting the scheduler.
export function debugGame() {
  if (!code) throw Error("Missing debug build");
  const env = Object.fromEntries(
    WebAssembly.Module.imports(code).map(({ name }) => [
      name,
      () => {
        if (name !== "host_copy") throw Error(`Unexpected import ${name}`);
      },
    ]),
  );
  return new WebAssembly.Instance(code, { env }).exports;
}
