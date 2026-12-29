import { BITS, COLOURS, formatOf, heightOf, PALETTES, widthOf } from "@dqix/wire/ghost";
import type { DisplayGhost } from "@dqix/wire/stream";
import { textureBytes } from "@dqix/wire/textures";
import { Geometry } from "../../client/src/render/geometry.ts";
// Compare what the GPU receives. The two allocators choose different texture
// addresses, so dereference them before comparing every mesh and material.
export function meshes(actor: DisplayGhost, polygons = new Geometry().run(actor)) {
  return polygons.meshes
    .filter((m) => m !== undefined)
    .map(({ image, palette, ...draw }) => {
      const f = formatOf(image);
      const size = (widthOf(image) * heightOf(image) * (BITS[f] ?? 0)) / 8;
      return {
        ...draw,
        image: image >>> 16,
        pixels: textureBytes(actor.textures, (image & 65535) << 3, size),
        inks: textureBytes(actor.textures, PALETTES + (palette << (f === 2 ? 3 : 4)), 2 * (COLOURS[f] ?? 0)),
      };
    });
}
