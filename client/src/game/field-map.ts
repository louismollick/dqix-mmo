import { div, mul, normalize, type Point, Q, sub } from "@dqix/rom/contact";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { tinted } from "@dqix/wire/art";
import { PALETTES } from "@dqix/wire/ghost";
import { dictionary } from "@dqix/wire/model/materials";
import type { Textures } from "@dqix/wire/textures";
import { COMMAND_WORDS } from "../render/mesh.ts";
import { bindMaterials, firstEntry } from "./appearance.ts";
import { commands } from "./bcfg.ts";
import { type FieldClip, fieldClip } from "./field-clips.ts";

export function placeNames(rom: Rom, language: number) {
  const index = [3, 2, 0, 4, 1][language - 1] ?? 3;
  const file = unfold(rom.file("data/map/mapname.gp2"))[index]?.()[0];
  const names = new Map<number, string>();
  if (file)
    commands(file, (op, arg, text) => {
      if (op === 103) names.set(arg(0), text(1));
    });
  return names;
}

export function mapDirectory(rom: Rom) {
  const file = unfold(rom.file("data/map/maplist9.bin"))[0]?.()[0];
  if (!file) throw Error("Missing map directory");
  // The filesystem resolves case-insensitively. Some directory records
  // differ from the archive only in case, others alias an environment.
  const archives = new Map<string, string>();
  for (const path of rom.paths.keys())
    if (path.startsWith("data/map/") && path.endsWith(".ambl")) {
      const key = path.slice(9, -5);
      archives.set(key.toLowerCase(), key);
    }
  const places = new Map<
    number,
    { map: string; source: string; orbit: number; environment: string; sky: boolean }
  >();
  commands(file, (op, arg, text) => {
    if (op !== 103) return;
    const map = text(4),
      environment = text(11);
    const source = archives.get(map.slice(0, 6).toLowerCase()) ?? environment.slice(0, -2);
    places.set(arg(0), { map, source, orbit: arg(10), environment, sky: !!(arg(20) & 1) });
  });
  return places;
}

// Map archives use flat NARC directories. Read their filenames because
// models, collision, scripts and animations can occur in any order.
export function archive(bytes: Uint8Array) {
  const d = view(bytes),
    names = 24 + d.getUint32(20, true);
  let at = names + d.getUint32(names, true);
  const files = new Map<string, () => Uint8Array | undefined>();
  for (const open of unfold(bytes)) {
    const n = d.getUint8(at++);
    if (!n || n > 127) throw Error("Invalid map directory");
    const key = latin1(bytes.subarray(at, at + n));
    at += n;
    files.set(key, () => open()[0]);
  }
  return files;
}

// Town lighting modifies vertex colours at map load. Outdoor lighting
// instead interpolates two directional lights as the day advances.
export function daylight(time: number) {
  return time < 180 ? 0 : time < 210 ? 1 : time < 390 ? 2 : 3;
}
function colour(left: number, right: number, ratio: number) {
  let result = 0;
  for (let shift = 0; shift <= 10; shift += 5) {
    const a = (left >> shift) & 31,
      b = (right >> shift) & 31;
    result |= Math.trunc(Math.fround(a + Math.fround((b - a) * ratio))) << shift;
  }
  return result;
}

// FillMissingEntries searches backward through the other three periods.
// It always copies the last row it inspected, even if all four rows
// are disabled. The reference's fallback runs only on a fourth try.
function fill(rows: Map<number, number[]>, enabled: (entry: number[]) => boolean) {
  for (let i = 0; i < 4; i++) {
    const current = rows.get(i);
    if (current && enabled(current)) continue;
    for (let j = 1; j <= 3; j++) {
      const row = rows.get((i - j) & 3);
      if (row && (enabled(row) || j === 3)) {
        rows.set(i, row);
        break;
      }
    }
  }
}

function fogAt(current: number[] | undefined, next: number[] | undefined, ratio: number) {
  if (!current || !next || !ratio) return current;
  const fog = current.slice();
  fog[2] = colour(current[2] ?? 0, next[2] ?? 0, ratio);
  function lerp(a: number, b: number) {
    return Math.trunc(Math.fround(a + Math.fround((b - a) * ratio)));
  }
  for (const i of [5, 14]) fog[i] = lerp(current[i] ?? 0, next[i] ?? 0);
  for (let i = 6; i < 14; i++) {
    let word = 0;
    for (let shift = 0; shift < 32; shift += 8)
      word |= lerp(((current[i] ?? 0) >>> shift) & 255, ((next[i] ?? 0) >>> shift) & 255) << shift;
    fog[i] = word;
  }
  return fog;
}

function lighting(rom: Rom, environment: string, time: number, override?: number) {
  const path = `data/map/ats_${environment[0]}.ambl`;
  const file = rom.paths.has(path) ? archive(rom.file(path)).get(`${environment}.bats`)?.() : undefined;
  const entries = new Map<number, number[]>(),
    fogs = new Map<number, number[]>();
  let outdoor = false,
    offset = 0;
  if (file)
    commands(file, (op, arg, _, count) => {
      if (op === 100 || op === 103) offset = count ? Math.trunc(arg(0) * Q) : 0;
      if (op === 105)
        fogs.set(
          arg(0),
          Array.from({ length: 15 }, (_, i) => arg(i)),
        );
      if (op === 104 || op === 106) {
        outdoor = op === 106;
        entries.set(
          arg(0),
          Array.from({ length: count }, (_, i) => arg(i)),
        );
      }
    });
  fill(fogs, (row) => row[1] === 1);
  if (outdoor) {
    const secondary = new Map(entries);
    fill(secondary, (row) => row[1] === 1);
    fill(entries, (row) => row[6] === 1);
    return {
      offset,
      at: (time: number) => {
        const index = override ?? daylight(time),
          next = (index + 1) & 3;
        const start = entries.get(index);
        if (!start) return;
        const end = entries.get(next) ?? start;
        const t =
          override !== undefined ? 0 : Math.max(0, 1 - (([180, 210, 390, 420][index] ?? 420) - time) / 2);
        const colorAt = (i: number) => colour(start[i] ?? 0, end[i] ?? 0, t);
        function light(i: number, rows: Map<number, number[]>) {
          const a = rows.get(index) ?? [],
            b = rows.get(next) ?? a;
          const v = (j: number) => {
            const left = a[j] ?? 0,
              right = b[j] ?? 0;
            const value = Q * Math.fround(left + Math.fround(Math.fround(right - left) * t));
            return Math.trunc(value + (value > 0 ? 0.5 : -0.5));
          };
          const { x, y, z } = normalize(v(i), v(i + 1), v(i + 2));
          const pack = (n: number) => (Math.min(n, 4087) >> 3) & 1023;
          return {
            direction: pack(x) | (pack(y) << 10) | (pack(z) << 20),
            colour: colour(a[i + 3] ?? 0, b[i + 3] ?? 0, t),
          };
        }
        return {
          primary: light(7, entries),
          secondary: light(2, secondary),
          ambient: colorAt(13),
          container: colorAt(14),
          sprite: colorAt(15),
          diffuse: colorAt(16),
          background: colorAt(11),
          inner: colorAt(12),
          edge: colorAt(17),
          fog: fogAt(fogs.get(index), fogs.get(next), t),
        };
      },
    };
  }
  fill(entries, () => true);
  const index = override ?? daylight(time);
  const row = entries.get(index);
  if (!row) return;
  const a = (i: number) => row[i] ?? 0;
  const f = Math.fround;
  const contrast = f(a(8) * f(a(8) * a(8)));
  const channels = [1, 2, 3].map((i) =>
    Array.from({ length: 32 }, (_, n) => {
      const x = Math.min(31, Math.trunc(f(n * a(i))));
      let y = Math.max(0, Math.min(1, f(f(x / 31) + a(7))));
      y = y > 0.5 ? Math.max(0.5, f(y + contrast)) : Math.min(0.5, f(y - contrast));
      return Math.max(0, Math.min(31, Math.trunc(f(31 * y))));
    }),
  );
  return {
    fog: fogs.get(index),
    offset,
    inner: a(5),
    container: a(6),
    sprite: a(9),
    diffuse: a(10),
    edge: a(11),
    background: a(4),
    tint: (word: number) =>
      channels.reduce((out, c, i) => out | ((c[(word >> (i * 5)) & 31] ?? 0) << (i * 5)), 0),
  };
}
function tintMesh(bytes: Uint8Array, tint: (word: number) => number) {
  const d = view(bytes),
    shapes = d.getUint32(12, true);
  for (const p of dictionary(d, shapes, (q) => shapes + d.getUint32(q, true))) {
    if (!(d.getUint32(p + 4, true) & 2)) continue;
    let at = p + d.getUint32(p + 8, true);
    const end = at + d.getUint32(p + 12, true);
    while (at < end) {
      const packed = d.getUint32(at, true);
      at += 4;
      for (let shift = 0; shift < 32; shift += 8) {
        const op = (packed >>> shift) & 255;
        if (op === 0x20) d.setUint32(at, tint(d.getUint32(at, true)), true);
        at += 4 * (COMMAND_WORDS[op] ?? 0);
      }
    }
  }
}

export function materials(model: Uint8Array, visit: (d: DataView, at: number) => void) {
  const d = view(model),
    at = d.getUint32(8, true);
  dictionary(d, at + 4, (q) => visit(d, at + d.getUint32(q, true)));
}

// Region bounds are in world units. The following command contains the
// local view for that region. A map can contain several overlapping views.
export function turn(yaw: number) {
  const angle = (((Math.trunc((yaw << 16) / 0x6488) & 65535) >> 4) * Math.PI) / 2048;
  return { c: Math.round(Math.cos(angle) * Q), s: Math.round(Math.sin(angle) * Q) };
}

function cameraRegions(file: Uint8Array) {
  const regions: {
    inside: (p: Point) => boolean;
    weight: (p: Point) => number;
    height: number;
    distance: number;
    offset: Point;
  }[] = [];
  let inside: ((p: Point) => boolean) | undefined;
  commands(file, (op, arg) => {
    const fixed = (i: number) => Math.trunc(arg(i) * Q);
    const point = (i: number) => ({ x: fixed(i), y: fixed(i + 1), z: fixed(i + 2) });
    if (op === 115 && arg(0) === 4) {
      const centre = point(1),
        size = point(4);
      const { s, c } = turn((0x6488 - fixed(7)) % 0x6488);
      inside = (p) => {
        const { x, y, z } = sub(p, centre);
        if (size.z <= 0) return y >= 0 && y <= size.y && mul(x, x) + mul(z, z) <= mul(size.x, size.x);
        return (
          Math.abs(y) <= size.y >> 1 &&
          Math.abs(Math.round((x * c + z * s) / Q)) <= size.x >> 1 &&
          Math.abs(Math.round((z * c - x * s) / Q)) <= size.z >> 1
        );
      };
      return;
    }
    if (inside && op === 116 && (arg(0) === 4 || arg(0) === 5)) {
      // The volume selects a view. A separate pair of points defines
      // how far the camera has travelled into that view.
      const start = point(3),
        delta = sub(point(6), start);
      const length = Math.round(Math.hypot(delta.x, delta.y, delta.z));
      const n = normalize(delta.x, delta.y, delta.z);
      const dot = (p: Point) => Math.round((n.x * p.x + n.y * p.y + n.z * p.z) / Q);
      const origin = dot(start);
      // Mode 5 omits yaw. In both modes steering already reflects the
      // effective angle used by movement on this step.
      const index = arg(0) === 4 ? 10 : 9;
      regions.push({
        inside,
        weight: (p) => (length ? Math.min(Q, Math.max(0, div(dot(p) - origin, length))) : 0),
        height: fixed(index),
        distance: fixed(index + 1),
        offset: point(index + 2),
      });
    }
    inside = undefined;
  });
  return regions;
}

// Models and pattern clips contain absolute image and palette addresses.
// Keep their texture ranges with the decoded body, even across pictures.
const bindings = new WeakMap<
  Uint8Array,
  {
    key: string;
    image: number;
    palette: number;
    endImage: number;
    endPalette: number;
    textures: Textures;
    tex: Uint8Array | undefined;
  }
>();

export class FieldTextures {
  readonly textures: Textures[number][] = [];
  readonly models = new Map<string, Uint8Array>();
  constructor(
    public image: number,
    public palette: number,
  ) {}

  textureFor(body: Uint8Array) {
    return bindings.get(body)?.tex;
  }

  reuse(body: Uint8Array) {
    const binding = bindings.get(body);
    if (!binding) return false;
    const used = this.models.get(binding.key);
    if (used) return used === body;
    if (binding.image !== this.image || binding.palette !== this.palette) return false;
    this.models.set(binding.key, body);
    this.textures.push(...binding.textures);
    this.image = binding.endImage;
    this.palette = binding.endPalette;
    return true;
  }

  embedded(key: string, file: Uint8Array, tint = 0) {
    const cached = this.models.get(key);
    if (cached) return cached;
    const start = this.textures.length,
      { image, palette } = this;
    const entry = firstEntry(file);
    const model = Uint8Array.from(entry.subarray(0, view(entry).getUint32(0, true)));
    // Ground silhouettes use only the polygon colour and have no TEX0.
    const set = file[14] === 1 ? undefined : this.texture(key, file, 20);
    if (set && tint) {
      // The texture is a private copy. Its palette range also backs
      // the texture list used by the renderer.
      const d = view(set.tex);
      const start = d.getUint32(56, true);
      const inks = set.tex.subarray(start, start + 8 * d.getUint16(48, true));
      inks.set(tinted(inks, tint, false));
    }
    if (set) bindMaterials(model, set.tex, image, palette);
    bindings.set(model, {
      key,
      image,
      palette,
      endImage: this.image,
      endPalette: this.palette,
      textures: this.textures.slice(start),
      tex: set?.tex,
    });
    this.models.set(key, model);
    return model;
  }
  protected texture(key: string, data: Uint8Array, offset: number, paletteOnly = false) {
    const tex = Uint8Array.from(data.subarray(view(data).getUint32(offset, true))),
      d = view(tex);
    const { image, palette } = this;
    d.setUint16(8, image >> 3, true);
    d.setUint16(44, palette >> 3, true);
    const add = (start: number, pos: number, size: number) => {
      if (!size) return;
      this.textures.push({
        start,
        end: start + size,
        bytes: tex.subarray(pos, pos + size),
        offset: 0,
        size,
        name: `${key}/${pos}`,
        glyphs: [],
      });
    };
    const pixels = paletteOnly ? 0 : 8 * d.getUint16(12, true),
      inks = 8 * d.getUint16(48, true);
    add(image, d.getUint32(20, true), pixels);
    add(palette + PALETTES, d.getUint32(56, true), inks);
    this.image += pixels;
    // A 256-colour lookup can start at the last 16-byte slot, even
    // when the palette set itself ends on a 512-byte boundary.
    if (inks) this.palette += ((inks + 15) & ~15) + 512 - 16;
    return { image, palette, tex };
  }
}

export class FieldMap extends FieldTextures {
  readonly regions: ReturnType<typeof cameraRegions> = [];
  readonly groupOrder: number[];
  readonly hinges = new Map<string, number>();
  readonly objects = new WeakSet<Uint8Array>();
  readonly clips = new Map<Uint8Array, FieldClip[]>();
  readonly light;
  readonly sceneLight;
  constructor(
    rom: Rom,
    map: string,
    environment: string,
    time: number,
    prior?: { environment: string; time: number },
    sceneLight?: number,
  ) {
    // Reserve the fixed field HUD texture and palette banks for messages.
    super(0x17800, 0x3b00);
    this.light = lighting(rom, environment, time);
    this.sceneLight = sceneLight === undefined ? undefined : lighting(rom, environment, time, sceneLight);
    const tint = (this.sceneLight ?? this.light)?.tint;
    // LightingManager begins with zero ambient. Entering a basic-lit
    // room preserves the previous outdoor sample, if there was one.
    const ambient =
      this.light?.at?.(time)?.ambient ??
      (prior && lighting(rom, prior.environment, prior.time)?.at?.(prior.time)?.ambient) ??
      0;
    const path = `data/map/${map}`;
    const files = rom.paths.has(`${path}.amdj`)
      ? archive(rom.file(`${path}.amdj`))
      : new Map([...archive(rom.file(`${path}a.amdj`)), ...archive(rom.file(`${path}b.amdj`))]);
    const assets = new Map(Array.from(files, ([name, open]) => [name.toLowerCase(), open]));
    const features = archive(rom.file(`data/map/${map}.ambl`));
    const groups = new Map<string, number>();
    const sets = new Map<string, ReturnType<FieldMap["texture"]>>();
    for (const [key, open] of features) {
      if (key.endsWith(".bmbl")) {
        const file = open();
        if (file) this.regions.push(...cameraRegions(file));
        if (file) {
          let door = false;
          commands(file, (op, arg, text) => {
            if (op === 101) groups.set(text(4), arg(0));
            if (op === 115) door = arg(0) === 2;
            if (op === 116 && door) {
              door = false;
              const flags = arg(2);
              if (flags & 32) return; // A sliding panel has no hinge.
              const key = `${arg(0) & 255}/${arg(1) & 255}`;
              const angle = flags & 64 ? 0x1922 : 0x141b;
              this.hinges.set(key, flags & 2 ? -angle : angle);
            }
          });
        }
      }
      if (key.endsWith(".nsbtx")) {
        const file = open();
        if (file) sets.set(key.slice(0, -6), this.texture(key, file, 16));
      }
    }
    // FinishZoneAMDJLoad prepends model groups in archive order. Grotto
    // scenery looks up the extra ground models by list index, not by ID.
    this.groupOrder = [];
    for (const key of files.keys()) {
      if (!key.endsWith(".bmdj")) continue;
      const group = groups.get(key.slice(0, -5));
      if (group !== undefined) this.groupOrder.unshift(group);
    }
    for (const [stem, group] of groups) {
      const file = files.get(`${stem}.bmdj`)?.();
      if (!file) continue;
      const resources = new Map<number, string>();
      const flags = new Map<number, number>();
      const masks = new Map<number, number>();
      const textures: string[] = [];
      const shared = Array.from(sets.values());
      const bound = new Map<string, Uint8Array>();
      commands(file, (op, arg, text) => {
        if (op === 112) {
          textures.push(text(0));
          const set = sets.get(text(0));
          if (set && shared.at(-1) !== set) shared.push(set);
        }
        if (op === 108) {
          flags.set(arg(0), arg(2));
          masks.set(arg(0), arg(3));
        }
        if (op === 108) resources.set(arg(0), text(1).replace(/\.imd$/i, ""));
        if (op !== 111) return;
        const key = resources.get(arg(1));
        if (!key) return;
        let model = bound.get(key);
        if (!model) {
          const data = assets.get(`${key.toLowerCase()}.nsbmd`)?.();
          if (!data) return;
          const entry = firstEntry(data);
          model = Uint8Array.from(entry.subarray(0, view(entry).getUint32(0, true)));
          const sources = data[14] === 2 ? [this.texture(key, data, 20)] : shared;
          for (const set of sources) bindMaterials(model, set.tex, set.image, set.palette, true);
          const mode = flags.get(arg(1)) ?? 0;
          if (tint && !(mode & 32)) tintMesh(model, tint);
          // A shallow-cloned Object3D starts without an action. Its
          // animation files are not looping Model3D material tracks.
          if (mode & 16) this.objects.add(model);
          const clips: FieldClip[] = [];
          // LoadBMDJModel loads joint, colour, texture matrix and pattern
          // animations in that order. A resource can have all four.
          const mask = masks.get(arg(1)) ?? 0;
          // The loader prepends texture nodes, so the first archive is
          // the last binding. CreateData falls back to that binding
          // when none of the masked files is present in this zone.
          const source = textures.find((key, i) => mask & (1 << i) && sets.has(key));
          const set = (source && sets.get(source)) || sources[0];
          for (const [bit, ext] of [
            [1, "nsbca"],
            [2, "nsbma"],
            [4, "nsbta"],
            [8, "nsbtp"],
          ] as const) {
            if (mode & 16 || !(mode & bit)) continue;
            const clip = assets.get(`${key.toLowerCase()}.${ext}`)?.();
            if (clip) clips.push(fieldClip(model, firstEntry(clip), set?.tex));
          }
          if (clips.length) this.clips.set(model, clips);
          materials(model, (d, m) => d.setUint16(m + 6, (d.getUint16(m + 6, true) & 0x8000) | ambient, true));
          bound.set(key, model);
        }
        this.models.set(`${group}/${arg(0)}`, model);
      });
    }
  }
  chest(index: number, file: Uint8Array, blue: Uint8Array) {
    // DrawChests swaps only the palette. The other archive's model
    // has different UVs and is discarded after loading its colours.
    const image = this.image;
    const palette = this.palette;
    this.texture(`chest${index + 2}`, blue, 20, true);
    const model = this.embedded(`chest${index}`, file);
    const tex = this.textureFor(model);
    if (!tex) throw Error("Missing chest texture");
    const alternate = model.slice();
    bindMaterials(alternate, tex, image, palette);
    this.models.set(`chest${index + 2}`, alternate);
  }
  shadow(file: Uint8Array) {
    return this.embedded("shadow", file);
  }
}
