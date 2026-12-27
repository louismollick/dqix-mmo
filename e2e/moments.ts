import { Database } from "bun:sqlite";
import { existsSync } from "node:fs";
import { writeFile } from "node:fs/promises";
import { join } from "node:path";
import { Encoder } from "../packages/wire/src/stream.ts";
import { loadProgram } from "../server/src/console.ts";
import { Creation } from "../server/src/creation.ts";
import { Game } from "../server/src/game.ts";
import { reports } from "../server/src/moments.ts";
import { shownBy } from "../server/src/picture.ts";
import { hostOf, Visit } from "../server/src/visit.ts";
import { DQIX_ROM, launch } from "./harness.ts";

const dir = `${process.env.DQIX_DB ?? "local/preview.sqlite"}.moments`;
const id = process.argv[2];
const names = existsSync(dir) ? await reports(dir) : [];
if (id && !names.includes(`${id}.sqlite`)) throw Error("Unknown report");
for (const name of names) {
  if (id && name !== `${id}.sqlite`) continue;
  using db = new Database(join(dir, name), { readonly: true });
  const report = db.query<{ info: string }, []>("SELECT info FROM report").get();
  if (!report) throw Error("Missing report");
  console.log(report.info);
  if (!id) continue;
  const row = db
    .query<{ hero: string; picture: Uint8Array }, []>(
      "SELECT json_extract(info,'$.hero') AS hero,picture FROM report",
    )
    .get();
  if (!row) throw Error("Missing image");
  const { hero, picture } = row;
  const program = loadProgram(DQIX_ROM);
  const host = hostOf(db, hero);
  const game = host
    ? [...(await Visit.open(db, program, host)).seats.values()].find((g) => g.hero === hero)
    : await Game.open(db, program, hero, null);
  if (!game) throw Error("Missing seat");
  if (game.creationRevision) {
    console.log("Rendering the first creation page. See the JPEG for unconfirmed choices.");
    // Match the initial page prepared by creationScreen.
    await new Creation(game.console).press(0, 70);
  }
  // A held menu normally sends an empty delta over the previous field.
  // A new renderer needs the full picture.
  const packet = new Encoder(program.art, () => {}).encode(
    { ...shownBy(game.console, game.frame), hold: false },
    [],
    0,
  );
  const prefix = join(dir, id);
  await writeFile(`${prefix}.jpg`, picture);
  await writeFile(`${prefix}.packet`, packet);
  const bundle = await Bun.build({ entrypoints: [join(import.meta.dir, "draw-moment.ts")], format: "iife" });
  const script = bundle.outputs[0];
  if (!script) throw Error("Could not build renderer");
  const browser = await launch();
  try {
    const page = await browser.newPage({ offline: true });
    const { width, height } = await new Bun.Image(picture).metadata();
    await page.setContent(`<input type=file multiple><canvas width="${width}" height="${height}"></canvas>`);
    await page.locator("input").setInputFiles([DQIX_ROM, `${prefix}.packet`]);
    await page.addScriptTag({ content: await script.text() });
    const url = await page.evaluate<string>("draw()");
    await writeFile(`${prefix}.png`, Buffer.from(url.slice(url.indexOf(",") + 1), "base64"));
  } finally {
    await browser.close();
  }
}
