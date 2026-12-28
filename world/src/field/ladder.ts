import { add, normalize, type Point, Q } from "@dqix/rom/contact";
import type { Pose } from "@dqix/rom/walk";
import { contains, rotate, type Zone } from "./map.ts";

const unit = (yaw: number) => {
  const d = rotate({ x: 0, y: 0, z: Q }, yaw);
  return normalize(d.x, 0, d.z);
};
const dot = (a: Point, b: Point) => Math.round((a.x * b.x + a.z * b.z) / Q);

// Two aligned strides arm a climb. The third matching approach starts
// it, using the entry feature's axis for both of the exit offsets.
export function ladder(zone: Zone, leader: Pose, input: number | null, state: { pushes: number }) {
  if (!leader.moving) return;
  const facing = unit(leader.target),
    stick = input === null ? { x: 0, y: 0, z: 0 } : rotate({ x: 0, y: 0, z: Q }, input);
  for (let i = zone.features.length - 1; i >= 0; i--) {
    const f = zone.features[i];
    if (f?.data.type !== "ladder" || !contains(f, leader)) continue;
    const dir = unit(f.facing),
      alignment = dot(dir, facing),
      top = !!(f.data.flags & 1);
    if (top ? alignment >= 0 : alignment <= 0) continue;
    if (state.pushes <= 1) {
      state.pushes = Math.abs(alignment) > 3276 || Math.abs(dot(dir, stick)) > 3276 ? state.pushes + 1 : 0;
      continue;
    }
    state.pushes = 0;
    const id = f.data.entry;
    const other = zone.features.findLast((t) => t.data.type === "ladder" && t.data.group === id);
    if (!other) return;
    const low = top ? other : f,
      high = top ? f : other;
    let yaw = low.facing - 12867;
    if (yaw < 0) yaw += 25735;
    return {
      top,
      facing: f.facing,
      bottom: low.center,
      upper: { ...high.center, y: high.center.y - Q },
      down: { ...add(low.center, { x: -dir.x >> 2, y: 0, z: -dir.z >> 2 }), yaw },
      up: { ...add(high.center, dir), yaw: high.facing },
      low: zone.features.indexOf(low),
      high: zone.features.indexOf(high),
    };
  }
}
