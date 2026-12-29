import { type Point, Q } from "@dqix/rom/contact";
import type { ModelDraw } from "@dqix/wire/model/drawing";
import { ModelPlayer } from "@dqix/wire/model/player";

// Mat4x3_Invert rounds the first column of cofactors, then truncates
// the others. Inverting with floating-point math shifts a shadow by
// several world units after the camera translation.
function inverse(view: Int32Array) {
  const [a = 0, b = 0, c = 0, d = 0, e = 0, f = 0, g = 0, h = 0, i = 0] = view;
  const x = Math.round((e * i - f * h) / Q),
    y = Math.round((d * i - f * g) / Q),
    z = Math.round((d * h - e * g) / Q);
  const det = Math.round((a * x - b * y + c * z) / Q);
  const inv = Math.round((Q * Q) / det);
  const times = (v: number) => Math.floor((inv * v) / Q);
  const cofactor = (v: number) => times(Math.floor(v / Q));
  return [
    times(x),
    -cofactor(b * i - c * h),
    cofactor(b * f - c * e),
    -times(y),
    cofactor(a * i - c * g),
    -cofactor(a * f - c * d),
    times(z),
    -cofactor(a * h - b * g),
    cofactor(a * e - b * d),
  ];
}

export function fieldShadows(config: number[]) {
  const camera = Int32Array.from(config.slice(17, 29)),
    rotation = inverse(camera);
  const axis = (m: Int32Array, i: number) =>
    Math.floor(
      ((m[9] ?? 0) * (rotation[i] ?? 0) +
        (m[10] ?? 0) * (rotation[i + 3] ?? 0) +
        (m[11] ?? 0) * (rotation[i + 6] ?? 0)) /
        Q,
    );
  const x = axis(camera, 0),
    z = axis(camera, 2);
  // ComputeShadowPosition projects the animated waist back to the world
  // while keeping the actor's ground height.
  let source: ModelDraw | undefined;
  const player = new ModelPlayer((id) => source?.resources.get(id));
  const sourcePoint = (
    body: ModelDraw | undefined,
    slot: number | undefined,
    transform: Int32Array,
    scale: Point,
    ground: Point,
  ) => {
    if (!body || slot === undefined) return ground;
    source = body;
    const m = player.matrices;
    m.current.position.set(camera);
    m.current.normal.set(camera);
    m.multiply(transform, true, true);
    m.scale(scale.x, scale.y, scale.z);
    player.draw(body.record);
    const p = m.slots[slot]?.position;
    return p ? { x: axis(p, 0) - x, y: ground.y, z: axis(p, 2) - z } : ground;
  };
  return { rotation, sourcePoint };
}
