/**
 * A runtime-only engine change relinks the game a browser kept instead of
 * building it again (game/build.ts relink), into the wasm a full build makes:
 *
 *   1. the bundle as it is: the page builds the game from the ROM (keeping its
 *      objects) and runs it
 *   1b. an edit to the page's build code that leaves its commands as they are (a
 *      comment in build.ts: game/objects-recipe.ts): the page relinks, into 1's wasm
 *   2. a change to a runtime .c file (report.c's text) and a new bundle: the
 *      page relinks (clang never fetched), runs it, and its wasm differs from 1's
 *   3. its builds removed and its kept objects broken: the relink fails, so the
 *      page builds the same bundle from the ROM, into the same wasm as 2's relink
 *
 * Then restore the original source and bundle. Run this when the build or
 * relink code changes.
 *
 *   bun e2e/run.ts relink rom.nds
 */
import { execFileSync } from "node:child_process";
import { cpSync, mkdtempSync, readdirSync, readFileSync, renameSync, rmSync, writeFileSync } from "node:fs";
import { join } from "node:path";
import type { BrowserContext, Page } from "playwright-core";
import { APP, DEV_PARAMS, profiles } from "./player";

const ROM = process.argv[2];
if (!ROM) throw new Error("usage: bun e2e/run.ts relink rom.nds");
const rom: string = ROM;
const ROOT = join(import.meta.dirname, "../../..");
const REPORT = join(ROOT, "engine/runtime/report.c");
const BUILD_TS = join(ROOT, "apps/web/src/game/build.ts");
const bundle = join(ROOT, "build/toolchain");
const bundleVersion = () => readFileSync(join(bundle, "version"), "utf8").trim();

/** Builds the toolchain bundle (its output only when it fails). */
function buildBundle(previous: string) {
  try {
    execFileSync(join(ROOT, "scripts/build-toolchain-bundle.sh"), {
      // NO_COLOR used to change cc1.txt and break the full build on the first generated file.
      env: { ...process.env, NO_COLOR: "1", RELINK_FROM: previous },
      stdio: "pipe",
      maxBuffer: 1 << 28,
    });
  } catch (e) {
    console.log(String((e as { stderr?: Buffer }).stderr ?? e).slice(-4000));
    throw new Error("the toolchain bundle didn't build");
  }
}

/** Builds the toolchain bundle and waits until the dev server (which restarts for it) gives the page its version. */
async function newBundle(previous: string) {
  buildBundle(previous);
  const v = bundleVersion();
  for (let i = 0; ; i++) {
    const code = await fetch(new URL("src/game/build.ts", APP)).then(
      (r) => (r.ok ? r.text() : ""),
      () => "",
    );
    if (code.includes(v)) return;
    if (i > 240) throw new Error(`the dev server never served bundle ${v}`);
    await new Promise((r) => setTimeout(r, 500));
  }
}

process.env.FRESH = "1";
const browser = profiles(["--mute-audio"]);
const context: BrowserContext = await browser.context("relink");
delete process.env.FRESH;
// the time the engine first publishes a frame (dev.ts __dqix): the game runs
await context.addInitScript(() => {
  let first = false;
  let value: unknown;
  Object.defineProperty(window, "__dqix", {
    configurable: true,
    get: () => value,
    set: (v) => {
      first = true;
      value = v;
    },
  });
  Object.defineProperty(window, "__running", { get: () => first });
});
const page: Page = context.pages()[0] ?? (await context.newPage());
page.on("pageerror", (e) => console.log("pageerror:", e.message));
let builds: string[] = [];
page.on("console", (m) => {
  if (m.text().startsWith("[build]")) builds.push(m.text());
});
let clang = 0;
page.on("request", (r) => {
  if (r.url().endsWith("/clang.wasm")) clang++;
});

/** The build code's version the dev server gives the page (vite.config.ts BUILD_CODE_VERSION). */
async function buildCodeVersion(): Promise<string> {
  const code = await fetch(new URL("src/game/build.ts", APP)).then(
    (r) => (r.ok ? r.text() : ""),
    () => "",
  );
  return code.match(/"VITE_BUILD_CODE_VERSION":\s*"(\w+)"/)?.[1] ?? "";
}

/** Opens the app (picking the ROM when `pick`) and waits until the game runs; returns how it was made and its wasm's hash. */
async function play(pick: boolean): Promise<{ how: "built" | "relinked"; wasm: string }> {
  builds = [];
  clang = 0;
  await page.goto(`${APP}?${new URLSearchParams(DEV_PARAMS)}`);
  if (pick) await page.locator('input[type="file"]').setInputFiles(rom);
  await page.waitForFunction(() => (window as unknown as { __running: boolean }).__running, null, {
    timeout: 10 * 60_000,
  });
  const line = builds.find((b) => b.startsWith("[build] {")) ?? "";
  const how = line.includes('"relink"') ? "relinked" : line.includes('"linked"') ? "built" : null;
  if (!how) throw new Error(`the page didn't say how it made the game: ${builds.join(" | ")}`);
  if (how === "relinked" && clang) throw new Error("a relink fetched clang");
  const wasm = await page.evaluate(async () => {
    const dir = await (await navigator.storage.getDirectory()).getDirectoryHandle("builds");
    const names: string[] = [];
    for await (const n of dir.keys()) names.push(n);
    if (names.length !== 1) throw new Error(`builds kept: ${names.join(", ")}`);
    const f = await (
      await (await dir.getDirectoryHandle(names[0] as string)).getFileHandle("dqix.wasm")
    ).getFile();
    const h = new Uint8Array(await crypto.subtle.digest("SHA-256", await f.arrayBuffer()));
    return [...h].map((b) => b.toString(16).padStart(2, "0")).join("");
  });
  console.log(`${how}: ${line.slice(0, 160)}  wasm ${wasm.slice(0, 16)}`);
  return { how, wasm };
}

const original = readFileSync(REPORT, "utf8");
const buildTs = readFileSync(BUILD_TS, "utf8");
// run.ts already checked this bundle and its recipe. Keep both across the test build.
const backup = mkdtempSync(join(ROOT, "build/relink-"));
try {
  const first = await play(true);
  if (first.how !== "built") throw new Error("a fresh profile didn't build the game");
  // the build keeps its objects for a relink (written while the game starts)
  await page.waitForFunction(
    async () => {
      const root = await navigator.storage.getDirectory();
      const dir = await root.getDirectoryHandle("objects").catch(() => null);
      if (!dir) return false;
      for await (const name of dir.keys())
        if ((await (await dir.getFileHandle(name)).getFile()).size > 1e6) return true;
      return false;
    },
    null,
    { timeout: 60_000, polling: 500 },
  );

  const before = await buildCodeVersion();
  if (!before) throw new Error("the dev server's build.ts has no VITE_BUILD_CODE_VERSION");
  writeFileSync(BUILD_TS, `${buildTs}// (relink e2e: an edit to the build code alone)\n`);
  console.log("an edit to the build code alone...");
  // (a fetch while the dev server restarts answers "": not the edited version yet)
  for (let i = 0; [before, ""].includes(await buildCodeVersion()); i++) {
    if (i > 240) throw new Error("the dev server never served the edited build code");
    await new Promise((r) => setTimeout(r, 500));
  }
  const edited = await play(false);
  writeFileSync(BUILD_TS, buildTs);
  if (edited.how !== "relinked") throw new Error("an edit to the build code alone built the game again");
  if (edited.wasm !== first.wasm) throw new Error("relinking the same objects and runtime made another wasm");

  if (!original.includes('"built: %s %s\\n"'))
    throw new Error("report.c's line changed: pick another runtime change");
  cpSync(bundle, backup, { recursive: true });
  writeFileSync(REPORT, original.replace('"built: %s %s\\n"', '"built (relink e2e): %s %s\\n"'));
  console.log("bundle with a runtime change...");
  await newBundle(join(backup, bundleVersion()));
  const relinked = await play(false);
  if (relinked.how !== "relinked")
    throw new Error("a runtime-only change built the game instead of relinking it");
  if (relinked.wasm === first.wasm)
    throw new Error("the runtime change didn't change the wasm: pick another");

  await page.evaluate(async () => {
    const root = await navigator.storage.getDirectory();
    await root.removeEntry("builds", { recursive: true });
    const objects = await root.getDirectoryHandle("objects");
    let broken = 0;
    for await (const name of objects.keys()) {
      const w = await (await objects.getFileHandle(name)).createWritable();
      await w.write(new TextEncoder().encode("not a zip"));
      await w.close();
      broken++;
    }
    if (broken !== 1) throw new Error(`objects kept: ${broken}`);
  });
  const full = await play(false);
  if (full.how !== "built") throw new Error("with broken objects, the page didn't build the game");
  if (full.wasm !== relinked.wasm) throw new Error("the relinked game isn't the one a full build makes");
  console.log(
    "ok: an edit to the build code alone and a runtime change relinked without clang, into the full build's wasm; broken objects fall back to a build",
  );
} finally {
  if (readFileSync(BUILD_TS, "utf8") !== buildTs) writeFileSync(BUILD_TS, buildTs);
  const changed = readFileSync(REPORT, "utf8") !== original;
  if (changed) writeFileSync(REPORT, original);
  await browser.close().catch(() => {});
  if (changed) {
    // Keep the directory Vite watches on Linux. Publish version last, as the builder does.
    for (const file of readdirSync(bundle)) rmSync(join(bundle, file), { recursive: true });
    for (const file of readdirSync(backup))
      if (file !== "version") renameSync(join(backup, file), join(bundle, file));
    renameSync(join(backup, "version"), join(bundle, "version"));
  }
  rmSync(backup, { recursive: true });
}
