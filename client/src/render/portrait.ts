import type { Update } from "@dqix/wire/stream";
import { Geometry, type Polygons } from "./geometry.ts";
import type { Plan } from "./layout.ts";
import { fit } from "./present.ts";

/** Project only the player's field model, then crop the same part of
 * the completed picture in Enhanced or Classic, including letterboxing. */
export function portraitBox({ positions, vertexCount }: Polygons, plan: Plan, width: number, height: number) {
  const main = plan.pieces.find((p) => p.from === "main");
  if (!main || !vertexCount) return;
  let left = Infinity,
    right = -Infinity,
    head = Infinity,
    feet = -Infinity;
  for (let i = 0; i < vertexCount * 4; i += 4) {
    const w = positions[i + 3] ?? 0;
    if (w <= 0) return;
    const x = 128 * (1 + (positions[i] ?? 0) / w);
    const y = 96 * (1 - (positions[i + 1] ?? 0) / w);
    left = Math.min(left, x);
    right = Math.max(right, x);
    head = Math.min(head, y);
    feet = Math.max(feet, y);
  }
  const tall = feet - head;
  if (tall < 16) return;
  const h = tall * 1.08,
    w = h * 0.75;
  const { part, to } = main;
  const u = (left + right - w) / 2 - part.x,
    v = head - tall * 0.02 - part.y;
  if (u < 0 || v < 0 || u + w > part.w || v + h > part.h) return;
  const { x, y, zoom } = fit(plan, width, height);
  const sx = (zoom * to.w) / part.w,
    sy = (zoom * to.h) / part.h;
  return { x: x + zoom * to.x + u * sx, y: y + zoom * to.y + v * sy, w: w * sx, h: h * sy };
}

export async function portrait(canvas: OffscreenCanvas, plan: Plan, { scene, drawing, lists }: Update) {
  if (!scene.hero) return;
  const model = new Geometry().run(drawing.subarray(...scene.hero), lists);
  const box = portraitBox(model, plan, canvas.width, canvas.height);
  if (!box) return;
  const photo = new OffscreenCanvas(96, 128);
  const ctx = photo.getContext("2d");
  if (!ctx) return;
  ctx.imageSmoothingQuality = "high";
  ctx.drawImage(canvas, box.x, box.y, box.w, box.h, 0, 0, 96, 128);
  const { data } = ctx.getImageData(0, 0, 96, 128);
  let brightness = 0;
  for (let i = 0; i < data.length; i += 4)
    brightness += (data[i] ?? 0) + (data[i + 1] ?? 0) + (data[i + 2] ?? 0);
  if (brightness < 12 * 96 * 128 * 3) return;
  return photo.convertToBlob({ type: "image/jpeg", quality: 0.9 });
}
