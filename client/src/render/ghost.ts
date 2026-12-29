import type { Point } from "@dqix/rom/walk";
import type { DisplayGhost as Ghost } from "@dqix/wire/stream";
import { Geometry } from "./geometry.ts";
import type { Gl } from "./gl.ts";
import type { Ink } from "./ink.ts";
import { JOINT_WORDS } from "./mesh.ts";

import { Textures } from "./textures.ts";

/** Replacing field actors never changes a queued actor's bindings. */
export class GhostModel {
  private readonly geometry = new Geometry();
  readonly polygons = this.geometry.polygons;
  readonly textures: Textures;
  private previous?: Ghost;
  constructor(gl: Gl, ink?: Ink) {
    this.textures = new Textures(gl, ink);
  }

  private readonly shift = new Int32Array(4);

  // The committed model already has posed joints. Translation in world
  // space adds one common vector to every homogeneous clip position.
  move(offset?: Point) {
    const d = this.previous?.drawing;
    if (!d) return;
    const axis = (j: number) =>
      offset
        ? Math.round(
            (offset.x * ((d[j + 17] ?? 0) | 0) +
              offset.y * ((d[j + 20] ?? 0) | 0) +
              offset.z * ((d[j + 23] ?? 0) | 0)) /
              4096,
          )
        : 0;
    const x = axis(0),
      y = axis(1),
      z = axis(2);
    const { meshes, positions, vertexCount } = this.polygons;
    for (let i = 0; i < 4; i++) {
      const target = Math.round(
        (x * ((d[i + 1] ?? 0) | 0) + y * ((d[i + 5] ?? 0) | 0) + z * ((d[i + 9] ?? 0) | 0)) / 4096,
      );
      const change = target - (this.shift[i] ?? 0);
      if (!change) continue;
      this.shift[i] = target;
      for (const draw of meshes) {
        if (!draw) continue;
        const m = draw.matrices;
        for (let j = 12 + i; j < m.length; j += JOINT_WORDS) m[j] = (m[j] ?? 0) + change;
      }
      for (let j = i; j < 4 * vertexCount; j += 4) positions[j] = (positions[j] ?? 0) + change;
    }
  }

  show(ghost: Ghost) {
    if (ghost.drawing === this.previous?.drawing) this.move();
    else this.shift.fill(0);
    if (ghost === this.previous) return false;
    if (ghost.drawing !== this.previous?.drawing) this.geometry.run(ghost);
    this.textures.bind(ghost.textures);
    this.previous = ghost;
    return true;
  }
}
