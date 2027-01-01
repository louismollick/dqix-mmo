/**
 * The game draws for a picture of 256 x 192. In a wider one most things simply go on beyond that; pictures
 * the game made to fill its screen (a sky, a fade, the sepia of a memory) have to be made wider.
 */
import { NO_CORNER, type Polygons } from "./geometry.ts";
import { meshBounds } from "./mesh.ts";
import { formatOf } from "./textures.ts";

// Recognize an uninterrupted backdrop only when every mesh across the top
// spans the native picture. Its layers can end at different columns. Crop
// only if the wider picture would expose an edge on both sides.
export function backdropSide({ meshes }: Polygons) {
  let left = Infinity,
    right = Infinity;
  for (const mesh of meshes) {
    if (!mesh) continue;
    const box = meshBounds([mesh], true);
    if (!box || box.top > 0 || box.bottom <= 0) continue;
    if (box.left > 0 || box.right < 256) return Infinity;
    left = Math.min(left, -box.left);
    right = Math.min(right, box.right - 256);
  }
  return Math.max(left, right);
}

export enum Reach {
  /** Goes where it is. */
  PLAIN,
  /** Its left edge goes to the picture's left edge, its right edge to the right one. */
  STRETCHED,
  /** Only its corners on the DS's left or right edge go out to the picture's. */
  PANEL,
}

export function reachOf(polygons: Polygons, i: number): Reach {
  const { positions, corners, textures } = polygons;
  const viewport = polygons.viewports[polygons.places[i] ?? 0];
  if (viewport?.[0] !== 0 || viewport[2] !== 256) return Reach.PLAIN;
  const image = textures[i] ?? 0;
  const n = corners[i * 4 + 3] === NO_CORNER ? 3 : 4;
  let [left, right] = [0, 0];
  let isOnSides = true;
  let isBeyondCorners = true;
  let isFar = true;
  let isFlat = true;
  let isLevel = true;
  let [x0, x1, y0, y1] = [Infinity, -Infinity, Infinity, -Infinity];
  let [z0, w0] = [0, 0];
  for (let k = 0; k < n; k++) {
    const at = (corners[i * 4 + k] ?? 0) * 4;
    const [x = 0, y = 0, z = 0, w = 0] = [
      positions[at],
      positions[at + 1],
      positions[at + 2],
      positions[at + 3],
    ];
    if (w <= 0) return Reach.PLAIN;
    if (k === 0) [z0, w0] = [z, w];
    const [across, down, deep] = [x / w, y / w, z / w];
    // the first corner decides quickly for nearly everything in the world
    if (Math.abs(across) < 0.97 && w > 8192) return Reach.PLAIN;
    const near = 1 / 256 + 1 / w;
    if (across > 0) right++;
    else left++;
    if (Math.abs(Math.abs(across) - 1) > near) isOnSides = false;
    if (Math.abs(across) < 1 - near || Math.abs(down) < 1 - near) isBeyondCorners = false;
    if (deep < 0.98) isFar = false;
    if (Math.abs(deep - z0 / w0) > 1 / 64) isLevel = false;
    if (Math.abs(w - w0) > w0 / 512 + 1 || Math.abs(z - z0) > w0 / 512 + 1) isFlat = false;
    [x0, x1] = [Math.min(x0, across * 128), Math.max(x1, across * 128)];
    [y0, y1] = [Math.min(y0, down * 96), Math.max(y1, down * 96)];
  }
  if (left && right && isOnSides && (formatOf(image) === 0 || isFar)) return Reach.STRETCHED;
  if (left && right && isBeyondCorners && isLevel) return Reach.STRETCHED;
  // a piece of a veil in front of everything: close, flat, large, and touching a side without passing it
  const touches = Math.max(x1, -x0) >= 126 && x0 >= -130 && x1 <= 130 && y0 >= -98 && y1 <= 98;
  if (w0 <= 8192 && isFlat && touches && x1 - x0 >= 64 && y1 - y0 >= 64) return Reach.PANEL;
  return Reach.PLAIN;
}
