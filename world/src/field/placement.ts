import { floorHeight, type Point, Q, sub } from "@dqix/rom/contact";
import type { Terrain } from "@dqix/rom/walk";

// GetGroundHeight_02018fbc probes each block at the height returned by
// the previous one. Unlike movement, placement uses unrotated coordinates.
export function placementHeight(terrain: Terrain, point: Point) {
  let y = point.y;
  const tile = terrain.tiles?.get(
    Math.trunc((point.x + 4 * Q) / (8 * Q)) + 16 * Math.trunc((point.z + 4 * Q) / (8 * Q)),
  );
  for (const block of terrain.tiles ? (tile ? [tile] : []) : terrain.blocks) {
    const local = sub({ ...point, y }, block);
    let top = -Infinity;
    for (const t of block.query(local.x, local.z)) {
      if (t.n.y <= Q / 2) continue;
      const hit = floorHeight(t, local, "placement");
      if (hit !== undefined) top = Math.max(top, hit);
    }
    if (top !== -Infinity) y = top;
  }
  return y;
}
