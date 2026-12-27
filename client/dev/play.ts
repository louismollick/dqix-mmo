/**
 * Plays the game from the command line, without the DS's speed limit, and shows what it looks like:
 *
 *   bun client/dev/play.ts <from> <to> [step...]
 *
 * <from> is "new", a .sav file, or a state a run before this one left; <to> is where the state goes, and the
 * pictures (<to>.png, <to>-1.png...). Steps: a button's name presses it, "ax20" 20 times with pauses,
 * "up:90" holds it for 90 frames, "60" waits, "128,96" touches there, "shot" takes a picture. The last
 * moment is always a picture.
 */
import { readFileSync, writeFileSync } from "node:fs";
import { Encoder } from "@dqix/wire/stream";
import { chromium } from "playwright-core";
import { createServer } from "vite";
import { BUTTONS, Console, type Input, loadProgram } from "../../server/src/console.ts";
import { shownBy } from "../../server/src/picture.ts";

const [from = "new", to = "/tmp/play", ...steps] = process.argv.slice(2);
const root = `${import.meta.dirname}/../..`;
process.env.DQIX_ROM ??= `${root}/rom/dqix.nds`;
const program = loadProgram(process.env.DQIX_ROM);
const start = from === "new" ? undefined : readFileSync(from);
const isSave = start?.length === 0x10000;
const game = new Console(program, { bootTime: 1760000000, ...(isSave && { save: start }) });
if (start && !isSave) game.restore(start);

const encoder = new Encoder(program.art, () => console.log("missing art"));
/** The last pictures: the client looks at several to decide on a layout. */
const shots: Uint8Array[][] = [];
let frames = 0;

function run(count: number, input: Input) {
  for (let i = 0; i < count; i++, frames++) game.frame(input);
}

function shoot() {
  const last: Uint8Array[] = [];
  for (let i = 0; i < 8; i++) {
    run(1, { buttons: 0 });
    last.push(encoder.encode(shownBy(game, frames), [], 0).slice());
  }
  shots.push(last);
}

const isButton = (name: string): name is keyof typeof BUTTONS => name in BUTTONS;
for (const step of steps) {
  const [, name = "", times] = /^([a-z+]+?)(?:x(\d+))?(?=:|$)/.exec(step) ?? [];
  const hold = Number(/:(\d+)/.exec(step)?.[1] ?? 6);
  const touch = /^(\d+),(\d+)/.exec(step);
  if (step === "shot") shoot();
  else if (touch) {
    run(6, { buttons: 0, touch: { x: Number(touch[1]), y: Number(touch[2]) } });
    run(14, { buttons: 0 });
  } else if (/^\d+$/.test(step)) run(Number(step), { buttons: 0 });
  else {
    const buttons = name.split("+").reduce((sum, one) => sum + (isButton(one) ? BUTTONS[one] : 0), 0);
    if (!buttons) throw new Error(`what is ${step}?`);
    for (let i = 0; i < Number(times ?? 1); i++) {
      run(hold, { buttons });
      run(14, { buttons: 0 });
    }
  }
}
shoot();
writeFileSync(to, game.state());
const { place, map } = shownBy(game, frames).scene;
const overlays = [...game.memory.subarray(0x01ffd364, 0x01ffd36a)].filter((id) => id < 0x40);
console.log(`${frames} frames; place ${place.toString(16)} ${map}, overlays ${overlays}`);
await paint();

async function paint() {
  const site = await createServer({ configFile: `${import.meta.dirname}/vite.config.ts`, logLevel: "error" });
  try {
    await site.listen(0);
    const browser = await chromium.launch({ args: ["--use-angle=metal", "--enable-gpu"] });
    try {
      const page = await browser.newPage({ viewport: { width: 1280, height: 720 } });
      page.on("pageerror", (error) => console.log(error.message));
      await page.route("**/pictures/*", (route) => {
        const [shot = 0, i = 0] = (route.request().url().split("/").at(-1) ?? "").split("-").map(Number);
        return route.fulfill({ body: Buffer.from(shots[shot]?.[i] ?? []) });
      });
      await page.goto(site.resolvedUrls?.local[0] ?? "");
      await page.waitForFunction(() => "dev" in window);
      for (const [i, pictures] of shots.entries()) {
        await page.evaluate(
          (files) => window.dev.show(files),
          pictures.map((_, k) => `${i}-${k}`),
        );
        await page.screenshot({ path: i === shots.length - 1 ? `${to}.png` : `${to}-${i + 1}.png` });
      }
    } finally {
      await browser.close();
    }
  } finally {
    await site.close();
  }
}
