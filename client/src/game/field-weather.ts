import { div, mul, Q } from "@dqix/rom/contact";
import type { Rom } from "@dqix/rom/rom";
import { commands } from "./bcfg.ts";
import { archive, daylight, type FieldMap, materials } from "./field-map.ts";
import { fieldVisibility } from "./field-visibility.ts";

function layer(model: Uint8Array) {
  return {
    model,
    scale: Q,
    alpha: 31,
    flags: 0,
    x: 0,
    z: 0,
    dx: 0,
    dz: 0,
    width: 64 * Q,
    height: 64 * Q,
  };
}

// Each MSE contains one model. Its script can reuse that model in
// several independently scrolling layers.
export function weatherLayers(rom: Rom, map: FieldMap, name: string) {
  const files = archive(rom.file(`data/map/${name}.mse`));
  const layers = new Map<string, ReturnType<typeof layer>>();
  let script: Uint8Array | undefined;
  let hidden = 0;
  for (const [file, open] of files) {
    if (file.endsWith(".bmed")) script = open();
    if (!file.endsWith(".cmed")) continue;
    const bytes = open();
    if (!bytes) continue;
    const model = map.embedded(file, bytes);
    materials(model, (d, at) => d.setUint8(at + 19, d.getUint8(at + 19) & 0xc0));
    layers.set(`${file.slice(0, -5)}.chr`, layer(model));
  }
  let item: ReturnType<typeof layer> | undefined;
  if (script)
    commands(script, (op, arg, text, count) => {
      const first = Math.trunc(arg(0) * Q);
      const second = count > 1 ? Math.trunc(arg(1) * Q) : first;
      if (op === 102) item = layers.get(text(0));
      if (op === 105) {
        const source = layers.get(text(0));
        if (source) layers.set(text(1), layer(source.model));
      }
      if (op === 109) for (let i = 0; i < count; i++) hidden |= arg(i);
      if (!item) return;
      if (op === 100) [item.dx, item.dz] = [first, second];
      if (op === 101 || op === 103) for (let i = 0; i < count; i++) item.flags |= arg(i);
      if (op === 104) [item.x, item.z] = [first, second];
      if (op === 106) item.scale = first;
      if (op === 107) item.alpha = arg(0);
      if (op === 108) [item.width, item.height] = [first, second];
    });
  return { layers: Array.from(layers.values()), hidden };
}

function axis(screen: number, tile: number, origin: number, speed: number, flags: number, age: number) {
  const ratio = div(screen, tile);
  const moving = !!(flags & 3);
  const n = Math.floor(ratio / Q) + 1 + Number(moving);
  const start = mul(div(screen, 100 * Q), flags & 16 ? origin : flags & 32 ? -origin : 0);
  const offset = moving ? (age * mul(ratio, speed)) % tile : 0;
  const centre = Math.max(0, (screen - tile) >> 1);
  return Array.from({ length: n }, (_, i) => (flags & 1 ? -1 : 1) * (start + i * tile - centre - offset));
}

export function* weatherTiles(
  weather: ReturnType<typeof weatherLayers>,
  lights: number[],
  age: number,
  time: number,
  sheltered: boolean,
) {
  if (sheltered || weather.hidden & (1 << daylight(time))) return;
  for (const [i, layer] of weather.layers.entries()) {
    if (layer.scale <= 0 || !layer.width || !layer.height) continue;
    const width = div(256 * Q, layer.scale),
      height = div(192 * Q, layer.scale);
    // The atmospheric camera looks straight down with +Z up. Its
    // projection scales the entire screen instead of individual tiles.
    const config = lights.slice();
    config.fill(0, 1, 29);
    config[1] = div(2 * Q, width);
    config[6] = div(2 * Q, height);
    config[11] = div(-2 * Q, 99 * Q);
    config[15] = div(-101 * Q, 99 * Q);
    config[16] = Q;
    config[17] = -Q;
    config[22] = config[24] = Q;
    config[28] = -10 * Q;
    const visible = fieldVisibility(config);
    const xs = axis(width, layer.width, layer.x, layer.dx, layer.flags >> 2, age);
    const zs = axis(height, layer.height, layer.z, layer.dz, layer.flags, age);
    for (const x of xs)
      for (const z of zs) {
        const matrix = Int32Array.of(Q, 0, 0, 0, Q, 0, 0, 0, Q, x, -45 * Q, z);
        if (visible(layer.model, matrix, { x: Q, y: Q, z: Q }) === "inside")
          yield { config, matrix, layer, polygon: ((55 + i) << 24) | 0x1f00c0 };
      }
  }
}
