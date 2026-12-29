import { type Rom, readNames, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { SKY } from "@dqix/wire/commands";
import { get, normalize } from "@dqix/wire/model/joints";
import { Matrices } from "@dqix/wire/model/matrices";
import type { DisplayGhost } from "@dqix/wire/stream";
import { instructions } from "./bact.ts";

// Nitro archives use the same directory table as the ROM itself.
export function* archive(file: Uint8Array) {
  const d = view(file);
  const fat = d.getUint16(12, true);
  const root = fat + d.getUint32(fat + 4, true) + 8;
  const files = unfold(file);
  for (const [path, index] of readNames(file.subarray(root))) {
    const open = files[index];
    if (!open) throw Error("Missing battle archive member");
    yield { name: path.slice(path.lastIndexOf("/") + 1), open };
  }
}

// The placement script selects and orders models independently of the archive.
export function layers(script: Uint8Array, period: number) {
  const names = new Map<number, string>();
  const visible = [];
  for (const { op, args } of instructions(script)) {
    const [id, resource] = args;
    if (op === 108 && typeof id === "number" && typeof resource === "string")
      names.set(id, resource.replace(/\.imd$/, ""));
    if (op !== 111 || typeof resource !== "number" || typeof id !== "number") continue;
    const mask = Number(args[13] ?? 31);
    if (!(mask & 16) || !(mask & (1 << period))) continue;
    const name = names.get(resource < 0 ? id : resource);
    if (!name) throw Error("Missing stage placement");
    visible.push(name);
  }
  return visible;
}

function direction(row: number[], start: number) {
  const xyz = Int32Array.from(row.slice(start, start + 3), (n) => n * 4096 + (n > 0 ? 0.5 : -0.5));
  normalize(xyz, 0);
  return xyz.reduce((word, n, i) => word | (((Math.min(n, 4095 - 8) >> 3) & 1023) << (10 * i)), 0);
}

export function lighting(rom: Rom, map: string, period: number) {
  const zone = instructions(rom.file("data/map/maplist9.bin")).find((i) => i.op === 103 && i.args[4] === map);
  if (!zone) throw Error("Missing stage");
  const file = rom.file(`data/map/ats_${map[0]}.ambl`);
  const script = Array.from(archive(file))
    .find((f) => f.name === `${zone.args[11]}.bats`)
    ?.open()[0];
  // A zone with no .bats entry disables fog and uses the reset colours.
  if (!script)
    return {
      sky: false,
      offset: 0,
      outer: 0,
      inner: 0,
      ambient: 0,
      diffuse: 0x7fff,
      edge: 6 | (4 << 5) | (4 << 10),
      lights: [0, 0x40000000, 0x800001ff, 0xc0080000, 0, 0x40000000, 0x800003e0, 0xc0007c00],
      fog: { control: 0, color: 0, offset: 0x5800, density: new Uint32Array(8) },
    };
  const program = instructions(script);
  const advanced = program[0]?.op === 100;
  const offset = Math.trunc(4096 * Number(program[0]?.args[0] ?? 0));
  // Each light and fog independently inherits the previous enabled period.
  const row = (op: number, enabled?: number) => {
    const rows = program.filter((i) => i.op === op);
    let last: number[] = [];
    for (let i = 0; i < 4; i++) {
      const entry = rows.find((r) => r.args[0] === ((period - i) & 3));
      if (!entry) continue;
      last = entry.args.map(Number);
      if (enabled === undefined || last[enabled]) break;
    }
    return last;
  };
  const main = advanced ? row(106, 6) : row(104);
  const fill = row(106, 1);
  const fog = row(105, 1);
  const outer = Number(main[advanced ? 11 : 4]);
  const inner = Number(main[advanced ? 12 : 5]);
  return {
    sky: !!zone.args[20],
    offset,
    outer,
    inner,
    ambient: advanced ? Number(main[13]) : 0,
    diffuse: Number(main[advanced ? 16 : 10]),
    edge: Number(main[advanced ? 17 : 11]),
    lights: [
      advanced ? direction(main, 7) : 0,
      0x40000000 | (advanced ? direction(fill, 2) : 0),
      0x800001ff,
      0xc0080000,
      advanced ? Number(main[10]) : 0,
      0x40000000 | (advanced ? Number(fill[5]) : 0),
      0x800003e0,
      0xc0007c00,
    ],
    fog: {
      control: 0x80 | (Number(fog[3]) << 6) | (Number(fog[4]) << 8),
      color: Number(fog[2]) | (Number(fog[14]) << 16),
      offset: Number(fog[5]),
      density: Uint32Array.from(fog.slice(6, 14)),
    },
  };
}

export type Lighting = ReturnType<typeof lighting>;

// Only the two map lights follow LightingManager's RGB transition.
// Keep the two high selector bits of each packed light command.
export function dim(light: Lighting, scale: number): Lighting {
  if (scale === 4096) return light;
  const lights = light.lights.map((word, i) => {
    if (i !== 4 && i !== 5) return word;
    const channel = (shift: number) => Math.trunc((((word >>> shift) & 31) * scale) / 4096) << shift;
    return (word & 0xc0000000) | channel(0) | channel(5) | channel(10);
  });
  return { ...light, lights };
}

// The host tests the eight corners before applying materials. Map layers
// have an identity placement. The horizontal clip extent is twice the DS
// extent so the wider field of view can retain scenery at the sides.
export function visibleModel(model: Uint8Array, camera: number[], placement?: Uint32Array) {
  let basis: ArrayLike<number> = camera.slice(16);
  if (placement) {
    // The configuration is followed by the root transform and body scale.
    const matrices = new Matrices();
    matrices.current.position.set(basis);
    matrices.command(placement, 38);
    matrices.command(placement, 51);
    basis = matrices.current.position;
  }
  const d = view(model);
  const scale = d.getInt32(56, true);
  const clip: number[] = [];
  for (let row = 0; row < 4; row++) {
    const component = (column: number) => {
      const n = get(basis, 3 * row + column);
      return row === 3 ? n : Math.floor((scale * n) / 4096);
    };
    const x = component(0),
      y = component(1),
      z = component(2);
    clip.push(
      Math.floor((x * get(camera, 0)) / 4096),
      Math.floor((y * get(camera, 5)) / 4096),
      Math.floor((z * get(camera, 10)) / 4096) + (row === 3 ? get(camera, 14) : 0),
      -z,
    );
  }
  let outside = 63;
  for (let corner = 0; corner < 8 && outside; corner++) {
    const coordinate = (i: number) => {
      let value = get(clip, 12 + i);
      for (let axis = 0; axis < 3; axis++) {
        const base = d.getInt16(44 + axis * 2, true);
        const size = corner & (1 << axis) ? d.getInt16(50 + axis * 2, true) : 0;
        value += Math.floor(((base + size) * get(clip, axis * 4 + i)) / 4096);
      }
      return value;
    };
    const x = coordinate(0),
      y = coordinate(1),
      z = coordinate(2),
      w = coordinate(3);
    const sides = (p: number, limit: number) => Number(p < -limit) | (Number(p > limit) << 1);
    outside &= sides(x, 2 * w) | (sides(y, w) << 2) | (sides(z, w) << 4);
  }
  return !outside;
}

// The DS projects onto the inclusive 0..255 and 0..191 viewport.
export function screenPoint(camera: number[], x: number, y: number, z: number) {
  const component = (i: number) =>
    Math.floor((x * get(camera, 16 + i) + y * get(camera, 19 + i) + z * get(camera, 22 + i)) / 4096) +
    get(camera, 25 + i);
  const depth = -component(2);
  const reciprocal = depth ? Math.trunc(2 ** 44 / depth) : 0;
  const axis = (i: number, span: number) => {
    const value = Math.floor((component(i) * get(camera, i * 5)) / 4096);
    const normalized = Math.trunc((Math.round((reciprocal * value) / 2 ** 32) + 4096) / 2);
    return Math.round((normalized * span) / 4096);
  };
  return { x: axis(0, 255), y: 191 - axis(1, 191) };
}

// Project a point 2048 units down the camera's horizontal ray. The gradient
// centre is quantized to a screen row before the map's offset is added.
export function sky(light: Lighting, camera: number[], scale = 4096): DisplayGhost {
  const ray = Int32Array.of(-Number(camera[18]), 0, -Number(camera[24]));
  normalize(ray, 0);
  const { y: row } = screenPoint(camera, get(ray, 0) * 2048, 0, get(ray, 2) * 2048);
  const center =
    (row > 0 && row < 192 ? Math.round((row * 4096) / 191) : Number(camera[21]) <= 0 ? 4096 : 0) +
    light.offset;
  return screenDrawing([], SKY, light.outer | (light.inner << 16), scale, center);
}

/** Map DS screen coordinates to the same depth plane for every overlay. */
export function screenDrawing(textures: DisplayGhost["textures"], ...entries: number[]): DisplayGhost {
  const w = 1024 * 4096;
  return {
    drawing: Uint32Array.of(
      0x110,
      0,
      0x1016,
      (2 * w) / 256,
      0,
      0,
      0,
      0,
      Math.round((-2 * w) / 192),
      0,
      0,
      0,
      0,
      -4096,
      0,
      -w,
      w,
      0,
      w,
      0x110,
      2,
      0x15, // Reset the model matrix when this drawing slot previously held an actor.
      ...entries,
    ),
    models: new Map(),
    textures,
  };
}
