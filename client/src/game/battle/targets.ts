import type { Polygons } from "../../render/geometry.ts";
import { meshBounds } from "../../render/mesh.ts";
import { fit } from "../../render/present.ts";
import { extraWidth, worldScale } from "../../render/screens.ts";
import type { Fighter } from "./player.ts";

export type Target = { id: number; slot: number; x: number; y: number; width: number; height: number };

export function battleViewport(width: number, height: number, mostScale = 4) {
  const side = extraWidth(width, height);
  const columns = 256 + 2 * side;
  const { x, y, zoom } = fit({ width: columns, height: 192 }, width, height);
  return { x, y, side, zoom, columns, scale: worldScale(zoom, mostScale) };
}

export function projectTarget(
  polygons: Polygons,
  actor: Fighter,
  viewport: ReturnType<typeof battleViewport>,
): Target | undefined {
  const bounds = meshBounds(polygons.meshes, true);
  if (!bounds || !Number.isFinite(bounds.left)) return;
  const { left, right, top, bottom } = bounds;
  const { x, y, side, zoom, columns } = viewport;
  if (right < -side || left > columns - side || bottom < 0 || top > 192) return;
  return {
    slot: actor.slot,
    id: actor.id,
    x: x + ((left + right) / 2 + side) * zoom,
    y: y + ((top + bottom) / 2) * zoom,
    width: (right - left) * zoom,
    height: (bottom - top) * zoom,
  };
}

/** Use the exact same projected bounds for pointing and the target arrow.
 * Return the offered combatant ID, never the cursor row in the target list. */
export function pick(targets: readonly Target[], x: number, y: number, offered: readonly number[]) {
  let nearest = Infinity,
    slot: number | undefined;
  for (const target of targets) {
    if (!offered.includes(target.slot)) continue;
    const dx = Math.abs(target.x - x) / Math.max(14, target.width / 2);
    const dy = Math.abs(target.y - y) / Math.max(14, target.height / 2);
    const distance = dx * dx + dy * dy;
    if (dx <= 1 && dy <= 1 && distance < nearest) {
      slot = target.slot;
      nearest = distance;
    }
  }
  return slot;
}
