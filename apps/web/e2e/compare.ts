/**
 * Before and after screenshots side by side, for a change players can see:
 * every PNG in <after> next to the one of the same name in <before>, and what
 * differs between them in red (a pixel whose colour moved by more than 24 of
 * 255 in any channel: less is rendering noise), the changed ones first; a
 * picture of another size counts as changed. Writes <out>.html and a
 * picture of all of it, <out>.png (gitignored), to look at or show in a report.
 *
 *   bun e2e/compare.ts <before dir> <after dir> [out] [--max P]    (out: e2e/compare)
 *
 *   --max P   fail (exit 1) when a picture has more than P% of its pixels
 *             changed, is of another size, or is on one side only (or there
 *             are none): pictures.ts's rule
 *
 * e.g. with layout.ts's screenshots, taken before the change and after it
 * (an engine change needs scripts/build-toolchain-bundle.sh first):
 *
 *   bun e2e/run.ts layout <rom> <saves...> --runs battle && mkdir -p /tmp/before && cp e2e/layout-*.png /tmp/before/
 *   (the change)
 *   bun e2e/run.ts layout <rom> <saves...> --runs battle && bun e2e/compare.ts /tmp/before e2e
 */
import { readdirSync, readFileSync, writeFileSync } from "node:fs";
import { join, resolve } from "node:path";
import { parseArgs } from "node:util";
import { chromium } from "playwright-core";
import { CHROME } from "./chrome";

const { values: opt, positionals } = parseArgs({
  allowPositionals: true,
  options: { max: { type: "string" } },
});
const [before, after, out = "e2e/compare"] = positionals;
if (!before || !after) throw new Error("usage: bun e2e/compare.ts <before dir> <after dir> [out] [--max P]");
/** The share of a picture's pixels (%) that may change, or null: no fail rule. */
const max = opt.max === undefined ? null : opt.max.trim() ? Number(opt.max) : Number.NaN;
if (max !== null && !(max >= 0 && max <= 100)) throw new Error(`--max: a percentage, not ${opt.max}`);

const pngs = (dir: string) =>
  new Set(readdirSync(dir).filter((f) => f.endsWith(".png") && !f.startsWith("compare")));
const [was, now] = [pngs(before), pngs(after)];
const both = [...now].filter((f) => was.has(f)).sort();
const only = (a: Set<string>, b: Set<string>) => [...a].filter((f) => !b.has(f)).sort();
const data = (dir: string, f: string) =>
  `data:image/png;base64,${readFileSync(join(dir, f)).toString("base64")}`;
const pairs = both.map((name) => ({ name, before: data(before, name), after: data(after, name) }));

// The page: each pair and its difference, worked out in the page (canvas), changed ones first.
const html = `<!doctype html><meta charset="utf-8"><title>Before and after</title>
<style>
  body { background: #000; color: #fff; font: 13px/1.4 system-ui, sans-serif; margin: 12px; }
  .row { display: grid; grid-template-columns: repeat(3, 1fr); gap: 6px; margin: 0 0 14px; }
  .row h2 { grid-column: 1 / -1; font-size: 13px; margin: 0; font-weight: 600; }
  .row.same h2 { color: #888; }
  .row.over h2 { color: #f44; }
  img, canvas { width: 100%; display: block; }
  p { margin: 0 0 12px; }
</style>
<p id="sum"></p>
<p>${only(was, now).length ? `Gone: ${only(was, now).join(", ")}. ` : ""}${only(now, was).length ? `New: ${only(now, was).join(", ")}.` : ""}</p>
<div id="rows"></div>
<script>
const pairs = ${JSON.stringify(pairs)};
const max = ${JSON.stringify(max)};
const load = (src) => new Promise((ok, no) => { const i = new Image(); i.onload = () => ok(i); i.onerror = () => no(new Error("an image that does not decode")); i.src = src; });
window.done = (async () => {
  const rows = [];
  for (const p of pairs) {
    const [a, b] = await Promise.all([load(p.before), load(p.after)]).catch((e) => { throw new Error(p.name + ": " + e.message); });
    const w = b.width, h = b.height;
    const px = (img) => { const c = new OffscreenCanvas(w, h).getContext("2d"); c.drawImage(img, 0, 0, w, h); return c.getImageData(0, 0, w, h); };
    const [da, db] = [px(a), px(b)];
    const diff = new ImageData(w, h);
    let n = 0;
    for (let i = 0; i < db.data.length; i += 4) {
      const d = Math.max(...[0, 1, 2].map((k) => Math.abs(da.data[i + k] - db.data[i + k])));
      const g = (db.data[i] + db.data[i + 1] + db.data[i + 2]) / 12;
      if (d > 24) n++;
      diff.data.set(d > 24 ? [255, 0, 0, 255] : [g, g, g, 255], i);
    }
    const c = document.createElement("canvas");
    c.width = w; c.height = h; c.getContext("2d").putImageData(diff, 0, 0);
    const resized = a.width !== w || a.height !== h;
    const changed = resized ? 1 : n / (w * h);
    rows.push({ p, c, a, b, changed, resized, over: max !== null && (resized || changed * 100 > max) });
  }
  rows.sort((x, y) => y.changed - x.changed);
  for (const r of rows) {
    const row = document.createElement("div");
    row.className = "row" + (r.over ? " over" : r.changed ? "" : " same");
    const h = document.createElement("h2");
    h.textContent = r.p.name + ": " + (r.resized ? "another size" : r.changed ? (r.changed * 100).toFixed(3) + "% changed" : "same") + (r.over ? ", over " + max + "%" : "");
    row.append(h, r.a, r.b, r.c);
    document.getElementById("rows").append(row);
  }
  const changed = rows.filter((r) => r.changed).length;
  const over = rows.filter((r) => r.over);
  document.getElementById("sum").textContent = changed + " of " + rows.length + " changed" + (max === null ? "" : ", " + over.length + " over " + max + "%") + ". Before, after, and what differs (red).";
  return { changed, over: over.map((r) => r.p.name + " (" + (r.resized ? "another size" : (r.changed * 100).toFixed(3) + "%") + ")"), most: Math.max(0, ...rows.filter((r) => !r.resized).map((r) => r.changed * 100)) };
})();
</script>`;
writeFileSync(`${out}.html`, html);

const browser = await chromium.launch({ channel: CHROME, headless: true });
try {
  const page = await browser.newPage({ viewport: { width: 1800, height: 900 } });
  await page.goto(`file://${resolve(`${out}.html`)}`);
  const { changed, over, most } = await page.evaluate(
    () => (window as unknown as { done: Promise<{ changed: number; over: string[]; most: number }> }).done,
  );
  await page.screenshot({ path: `${out}.png`, fullPage: true });
  console.log(
    `${changed} of ${both.length} changed (at most ${most.toFixed(3)}% of a picture): ${out}.html, ${out}.png`,
  );
  if (max !== null) {
    const fails = [
      ...over.map((o) => `${o} over ${max}%`),
      ...only(was, now).map((f) => `${f} only in ${before}`),
      ...only(now, was).map((f) => `${f} only in ${after}`),
      ...(both.length ? [] : ["no pictures in both"]),
    ];
    for (const f of fails) console.log(`FAIL ${f}`);
    if (fails.length) process.exitCode = 1;
  }
} finally {
  await browser.close();
}
