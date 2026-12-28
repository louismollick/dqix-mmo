import { type Point, Q } from "@dqix/rom/contact";
import { view } from "@dqix/rom/rom";
import { Matrices } from "@dqix/wire/model/matrices";
import { project } from "../render/geometry.ts";

// Model3D::TestVisible tests the model's own box after the object scale.
// The extra vertical margin is a separate pass for static scenery.
export function fieldVisibility(config: number[]) {
  const projection = Int32Array.from(config.slice(1, 17)),
    camera = Int32Array.from(config.slice(17, 29));
  const matrices = new Matrices(),
    clip = new Int32Array(16),
    point = new Float64Array(4);
  return (data: Uint8Array | number, transform: Int32Array, scale: Point) => {
    const d = typeof data === "number" ? undefined : view(data);
    const spriteHeight = typeof data === "number" ? data : 0;
    matrices.current.position.set(camera);
    matrices.multiply(transform, true, true);
    matrices.scale(scale.x, scale.y, scale.z);
    if (d) matrices.scale(d.getInt32(56, true));
    project(clip, matrices.current.position, projection);
    let outside = 63,
      vertical = 3;
    for (let corner = 0; corner < 8 && outside; corner++) {
      point.set(clip.subarray(12));
      for (let axis = 0; axis < 3; axis++) {
        // The NPC billboard box extends down from the sprite's top.
        const end = corner & (1 << axis);
        const n = d
          ? d.getInt16(44 + 2 * axis, true) + (end ? d.getInt16(50 + 2 * axis, true) : 0)
          : axis === 1
            ? end
              ? 0
              : -spriteHeight
            : end
              ? Q / 2
              : -Q / 2;
        for (let i = 0; i < 4; i++)
          point[i] = (point[i] ?? 0) + Math.floor((n * (clip[4 * axis + i] ?? 0)) / Q);
      }
      const [x = 0, y = 0, z = 0, w = 0] = point;
      const side = 2 * w,
        height = Math.trunc((3 * w) / 2);
      vertical &= Number(y < -height) | (Number(y > height) << 1);
      outside &=
        Number(x < -side) |
        (Number(x > side) << 1) |
        (Number(y < -w) << 2) |
        (Number(y > w) << 3) |
        (Number(z < -w) << 4) |
        (Number(z > w) << 5);
    }
    return !outside ? "inside" : !(outside & ~12) && !vertical ? "margin" : "outside";
  };
}
