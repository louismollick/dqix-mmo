import { MODEL_CONFIG } from "@dqix/wire/commands";
import { type Appearance, type CreationScreen, FRAME_MS } from "@dqix/wire/messages";
import type { Update } from "@dqix/wire/stream";
import { select, type TextureReader, type Textures } from "@dqix/wire/textures";

type Page = CreationScreen["pages"][number];
export type Options = Update[][];

function option(steps: Options, step: number, index: number) {
  const found = steps[step]?.[index];
  if (!found) throw Error("Missing creation option");
  return found;
}

// Each part has its own slots in one of two model buffers. The face has
// separate palette entries for brows, irises and skin. Keep the rest of the
// clothing and texture bindings exactly as supplied by the body model.
export function preview(
  page: Page,
  steps: Options,
  choice: Appearance,
  screen: Update,
  reader: TextureReader,
) {
  const body = option(steps, 1, choice.body);
  const hair = option(steps, 2, choice.hair);
  const colour = option(steps, 3, choice.hairColour);
  const face = option(steps, 4, choice.face);
  const skin = option(steps, 5, choice.skin);
  const eyes = option(steps, 6, choice.eyes);
  const style = page.hair[choice.hair]?.[choice.hairColour];
  if (!style) throw Error("Missing hair colour");
  const { image, palette } = style;
  const imageOffset = choice.gender * 39936;
  const base = 538912 + choice.gender * 1056;
  let textures = body.textures;
  function replace(start: number, size: number, source: Textures) {
    textures = [
      ...select(textures, 0, start),
      ...select(source, start, start + size),
      ...select(textures, start + size, Infinity),
    ];
  }
  const start = 63488 + imageOffset;
  replace(start, 2048, [
    reader.resolve({ ...image, start: start + 2048 - (image.end - image.start), end: start + 2048 }),
  ]);
  replace(67584 + imageOffset, 2048, face.textures);
  replace(base, 32, hair.textures);
  replace(base, palette.end - palette.start, [
    reader.resolve({ ...palette, start: base, end: base + palette.end - palette.start }),
  ]);
  replace(base + 64, 16, face.textures);
  replace(base + 68, 4, colour.textures);
  replace(base + 72, 4, eyes.textures);
  for (const offset of [-48, 80, 208]) replace(base + offset, 16, skin.textures);
  if (palette.end - palette.start === 16)
    replace(base + 16, 16, select(skin.textures, base + 80, base + 96, -64));

  // The head and hair follow the body skeleton. Reuse its transforms and
  // substitute just the two model bindings. The current page sets the camera.
  const models = new Map(body.models);
  for (const [index, part] of [
    [1, face],
    [2, hair],
  ] as const) {
    const at = [...models.keys()][index];
    const model = [...part.models.values()][index];
    if (at !== undefined && model) models.set(at, model);
  }
  const drawing = body.drawing.slice();
  const roots: number[] = [];
  for (let i = 0; i < drawing.length; ) {
    const header = drawing[i] ?? 0;
    if (header === MODEL_CONFIG) drawing.set(screen.drawing.subarray(14, 52), i);
    if (header === 0xc19) roots.push(i + 1);
    i += 1 + (header >>> 8);
  }
  return (now: number, angle: number): Update => {
    const cos = Math.round(4096 * Math.cos(angle)),
      sin = Math.round(4096 * Math.sin(angle));
    for (const root of roots) drawing.set([cos, 0, -sin, 0, 4096, 0, sin, 0, cos], root);
    const time = 4096 + (Math.floor((now / FRAME_MS) * 655) % (12 * 4096));
    for (const { record } of models.values()) for (const clip of record.joints.clips) clip.time = time;
    return { ...screen, drawing: drawing.slice(), models, textures };
  };
}
