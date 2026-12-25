/** The fonts that stand for the game's at high resolution. */

import type { Rom } from "@dqix/rom/rom";
import merriweather from "@fontsource/merriweather/files/merriweather-latin-500-normal.woff2?url";
import nunito from "@fontsource/nunito/files/nunito-latin-600-normal.woff2?url";
import { type GameFont, readGlyphs } from "./fonts.ts";

/** First for the small one of menus, then for the one people speak in. */
const FACES = [
  { file: "s7", family: "Nunito", weight: 600, url: nunito },
  { file: "me", family: "Merriweather", weight: 500, url: merriweather },
];

/** The fonts for a Renderer. `faces`: document.fonts, or a worker's own `fonts`. */
export function loadFonts(rom: Rom, faces: FontFaceSet): Promise<GameFont[]> {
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
