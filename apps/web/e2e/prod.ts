/**
 * Checks the live site works for a player, after a deploy: the real site,
 * signed out, in a kept browser profile. Its first visit gives the ROM and
 * waits while the game builds (or relinks, after an engine change); then a
 * reload, a returning player's visit, runs it from what the browser kept.
 * Each must reach the title screen with the engine drawing frames that move
 * (the #dqix-gl canvas changes), with no page error and no WebGL error. No
 * stack, no secrets, no account: nothing is written to the server.
 *
 *   bun e2e/prod.ts <rom.nds> [--site URL] [--headed] [--fresh]
 *
 * --site: another deploy (default https://dqix-mmo.louismollick.com/).
 * --headed: a real window (takes the owner's focus; default headless, on the real GPU too).
 * --fresh: an empty profile, as a new player (the full build: minutes).
 * The profile is ~/.cache/dqix-mmo-e2e/prod (it holds the ROM: outside the
 * repo). Screenshots: e2e/prod-*.png (gitignored). Exits 1 on a failure.
 */
import { rmSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { parseArgs } from "node:util";
import { chromium, type Page } from "playwright-core";
import { CHROME } from "./chrome";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: {
    site: { type: "string", default: "https://dqix-mmo.louismollick.com/" },
    headed: { type: "boolean", default: false },
    fresh: { type: "boolean", default: false },
  },
});
const [rom] = positionals;
if (!rom) throw new Error("usage: bun e2e/prod.ts <rom.nds> [--site URL] [--headed] [--fresh]");

const dir = join(process.env.E2E_PROFILES ?? join(homedir(), ".cache", "dqix-mmo-e2e"), "prod");
if (opt.fresh) rmSync(dir, { recursive: true, force: true });
const ctx = await chromium.launchPersistentContext(dir, {
  channel: CHROME,
  headless: !opt.headed,
  args: ["--mute-audio"],
  viewport: { width: 1280, height: 720 },
});
const errors: string[] = [];
const page = ctx.pages()[0] ?? (await ctx.newPage());
page.on("pageerror", (e) => errors.push(`page error: ${e.message}`));
page.on("console", (m) => {
  if (/GL_INVALID_|GL_OUT_OF_MEMORY|WebGL: INVALID_/.test(m.text())) errors.push(`WebGL: ${m.text()}`);
});
/** The toolchain the page loaded (its engine): the version in /toolchain/<version>/ requests. */
let toolchain = "";
page.on("request", (r) => {
  toolchain ||= r.url().match(/\/toolchain\/([0-9a-f]{16})\//)?.[1] ?? "";
});

/** Until the game's canvas shows frames that move (the title's logos and movie), or a failure shows. */
async function running(p: Page, what: string, minutes: number) {
  const t0 = Date.now();
  let last: Buffer | null = null;
  for (;;) {
    if (errors.length) throw new Error(`${what}: ${errors[0]}`);
    const failed = await p
      .getByText(/couldn't|can't run|failed|try again/i)
      .first()
      .isVisible()
      .catch(() => false);
    if (failed)
      throw new Error(
        `${what}: the page shows "${await p
          .getByText(/couldn't|can't run|failed|try again/i)
          .first()
          .innerText()}"`,
      );
    const canvas = p.locator("#dqix-gl");
    if (await canvas.isVisible().catch(() => false)) {
      const shot = await canvas.screenshot().catch(() => null);
      if (shot && last && !shot.equals(last)) return (Date.now() - t0) / 1000;
      last = shot;
    }
    if (Date.now() - t0 > minutes * 60_000) throw new Error(`${what}: the game never ran (${minutes} min)`);
    await p.waitForTimeout(1000);
  }
}

let ok = false;
try {
  await page.goto(opt.site);
  const picker = page.locator('input[type="file"]');
  if (
    await picker.waitFor({ timeout: 20_000 }).then(
      () => true,
      () => false,
    )
  )
    await picker.setInputFiles(rom);
  const first = await running(page, "first visit", 20);
  await page.waitForTimeout(3000);
  await page.screenshot({ path: "e2e/prod-first.png" });
  console.log(`first visit: the game runs after ${first.toFixed(1)} s (toolchain ${toolchain || "?"})`);

  toolchain = "";
  await page.reload();
  const again = await running(page, "returning visit", 5);
  await page.waitForTimeout(3000);
  await page.screenshot({ path: "e2e/prod-returning.png" });
  console.log(`returning visit: the game runs after ${again.toFixed(1)} s (toolchain ${toolchain || "?"})`);
  ok = true;
} catch (e) {
  await page.screenshot({ path: "e2e/prod-failed.png" }).catch(() => {});
  console.log(`FAIL ${e instanceof Error ? e.message : e} (screenshot: e2e/prod-failed.png)`);
} finally {
  await ctx.close();
}
console.log(ok ? `OK ${opt.site}` : "");
process.exit(ok ? 0 : 1);
