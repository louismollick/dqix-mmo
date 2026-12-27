/** The fonts that stand for the game's at high resolution. */

import type { Rom } from "@dqix/rom/rom";
import merriweather from "@fontsource/merriweather/files/merriweather-latin-500-normal.woff2?url";
import nunito from "@fontsource/nunito/files/nunito-latin-600-normal.woff2?url";
import japanese from "@fontsource/zen-maru-gothic/files/zen-maru-gothic-japanese-500-normal.woff2?url";
import type { Dictionary } from "../language";
import { type GameFont, readGlyphs } from "./fonts.ts";

/** First for the small one of menus, then for the one people speak in. */
const FACES = [
  { file: "s7", family: "Nunito", weight: 600, url: nunito },
  { file: "me", family: "Merriweather", weight: 500, url: merriweather },
];

/** The fonts for a Renderer. `faces`: document.fonts, or a worker's own `fonts`. */
export async function loadFonts(rom: Rom, faces: FontFaceSet, labels?: Dictionary): Promise<GameFont[]> {
  if (labels?.japanese) {
    const face = new FontFace("Zen Maru Gothic", `url(${japanese})`, { weight: "500" });
    try {
      faces.add(await face.load());
    } catch {
      // A missing optional font can still fall back to the device's Japanese font.
    }
  }
  return Promise.all(
    FACES.map(async ({ file, family, weight, url }) => {
      faces.add(await new FontFace(family, `url(${url})`, { weight: String(weight) }).load());
      const [table, sheet] = [
        rom.file(`data/pack_lv5/fi_${file}.bin`),
        rom.file(`data/pack_lv5/fd_${file}.bin`),
      ];
      return { glyphs: readGlyphs(table, sheet), family, weight };
    }),
  );
}
