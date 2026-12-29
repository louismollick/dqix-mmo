import { latin1, type Rom } from "@dqix/rom/rom";
import type { Piece, Point } from "@dqix/rom/walk";
import { archive } from "../../src/field/archive.ts";
import type { Species } from "../../src/field/monsters.ts";
import { type ready, state } from "../kit/reference.ts";

const heap = 0x800000,
  scene = heap + 0x100,
  ctx = scene + 0x6c,
  arc = heap + 0x3100,
  slots = heap + 0x4000,
  data = heap + 0x10000,
  raw = 0x1000000;
const live = 0x020fb3f0,
  object = data + 512;

// Use the reference archive, script, placement, mesh and collision routines.
// Only model drawing and the asynchronous file queue are omitted.
export function reference(c: ReturnType<typeof ready>, rom: Rom) {
  const g = c.game as typeof c.game & {
    _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
    _ZN13SafeAllocator5ResetEv(heap: number): void;
    _ZN15LightingManager11GetInstanceEv(): number;
    RunZoneFeatureScript_0201e1d0(data: number, length: number, context: number, heap: number): void;
    _ZN10NarcHandle10InitializeEPKcPKh(handle: number, signature: number, file: number): number;
    _ZNK10NarcHandle14GetFileByIndexEj(handle: number, index: number): number;
    _ZN10NarcHandle7DestroyEv(handle: number): number;
    _ZN6Zone3D13func_02014900EPKvjPN12ZoneFeatures13Opcode64EntryE(
      zone: number,
      script: number,
      size: number,
      placement: number,
    ): number;
    func_0201f144(group: number, i: number): number;
    func_02015134(scene: number, slot: number, entry: number): number;
    func_020177d4(scene: number, group: number, heap: number): void;
    func_020181fc(scene: number): void;
    GetGroundHeight_02018fbc(scene: number, position: number): number;
    UpdateGameObjectCollision_ov017_0219344c(
      obj: number,
      wall: number,
      prev: number,
      steps: number,
      npc: number,
      obstacle: number,
    ): number;
  };
  const { memory: m, view: v } = c;
  const w = (p: number) => v.getInt32(p, true),
    h = (p: number) => v.getInt16(p, true),
    set = (p: number, n: number) => v.setInt32(p, n, true);
  const name = (p: number) => latin1(m.subarray(p, m.indexOf(0, p)));
  const light = g._ZN15LightingManager11GetInstanceEv();
  const hero = w(state + 8 + 4 * w(state + 0x3ac)),
    body = m.slice(hero, hero + 0x200);
  g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x30000, 0x500000);
  function load(map: string, id: number, phase: number) {
    m.fill(0, scene, data);
    g._ZN13SafeAllocator5ResetEv(heap);
    set(scene + 0x68, heap);
    set(light + 0x98, phase);
    const feature = archive(rom, `data/map/${map}.ambl`)
      .find((f) => f.name.endsWith(".bmbl"))
      ?.read();
    if (!feature) throw Error(map);
    m.set(feature, data);
    g.RunZoneFeatureScript_0201e1d0(data, feature.length, ctx, heap);
    let slot = slots;
    const sources = new Map<number, { member: number; path: string }>();
    for (const key of rom.paths.has(`data/map/${map}.amdj`) ? [map] : [`${map}a`, `${map}b`]) {
      const path = `data/map/${key}.amdj`,
        files = archive(rom, path);
      m.set(rom.file(path), raw);
      if (!g._ZN10NarcHandle10InitializeEPKcPKh(arc, 0x20ef13a, raw)) throw Error(path);
      for (const f of files) {
        if (!f.name.endsWith(".bmdj")) continue;
        for (let i = 0; i < w(ctx + 4); i++) {
          const placement = w(ctx) + 88 * i;
          if (!f.name.includes(name(placement + 16))) continue;
          const script = g._ZNK10NarcHandle14GetFileByIndexEj(arc, f.index);
          if (!g._ZN6Zone3D13func_02014900EPKvjPN12ZoneFeatures13Opcode64EntryE(scene, script, 0, placement))
            throw Error(f.name);
          const group = w(scene + 0x41c);
          set(group + 64, slot);
          for (let j = 0; j < w(group + 8); j++, slot += 24) {
            if (slot + 24 > data) throw Error("Resource overflow");
            const entry = g.func_0201f144(group + 4, j),
              file = w(entry + 4);
            if (m[file + 3] !== 65) continue;
            if (!g.func_02015134(scene, slot, entry)) throw Error(name(file));
            if (!w(slot + 4)) continue;
            const member = files.find((f) => f.name === name(file).replace(/\.imd$/i, ".col2"));
            if (!member) throw Error(name(file));
            sources.set(slot, { member: member.index, path });
          }
          g.func_020177d4(scene, group, heap);
        }
      }
      if (!g._ZN10NarcHandle7DestroyEv(arc)) throw Error(path);
    }
    g.func_020181fc(scene);
    // The overlay reads its list from the active zone singleton. Test bare
    // terrain separately from the interactive chests of the boot save.
    set(live + 0x824, w(scene + 0x824));
    set(live + 0x82c, w(scene + 0x82c));
    m[live + 0x477] = 0;
    v.setUint16(live, id, true);
    const result: Piece[] = [];
    for (let i = 0; i < w(scene + 0x82c); i++) {
      const e = w(w(scene + 0x824) + 4 * i),
        source = sources.get(w(e + 36));
      if (!source) throw Error(map);
      let flags = h(e + 2);
      for (let p = w(e + 40); p; p = w(p + 40)) flags |= h(p + 2) & 4;
      const row: Piece = [source.member, 0, w(e + 8), w(e + 12), w(e + 16), h(e + 6), flags];
      const file = rom.paths.get(source.path);
      if (file !== undefined && source.path !== `data/map/${map}.amdj`) row.push(file);
      result.push(row);
    }
    return result;
  }
  function contact(previous: Point | null, next: Point, shape?: Species["body"]) {
    m.set(body, object);
    if (shape) {
      v.setInt16(object, 32, true);
      v.setInt16(object + 4, 112, true);
      set(object + 0x64, shape.radius);
      set(object + 0x68, shape.height);
    }
    for (const [at, p] of [
      [data, previous ?? next],
      [object + 68, next],
    ] as const) {
      set(at, p.x);
      set(at + 4, p.y);
      set(at + 8, p.z);
    }
    m.fill(0, object + 0x114, object + 0x11c);
    g.UpdateGameObjectCollision_ov017_0219344c(object, +!!previous, previous ? data : 0, +!!previous, 0, 0);
    const wall =
      v.getUint8(object + 0xe0) & 64 ? [w(object + 0x108), w(object + 0x10c), w(object + 0x110)] : [];
    return [
      w(object + 68),
      w(object + 72),
      w(object + 76),
      w(object + 0x114) >>> 0,
      w(object + 0x118) >>> 0,
      h(object + 0xac),
      ...wall,
    ];
  }
  function height(p: Point) {
    set(data, p.x);
    set(data + 4, p.y);
    set(data + 8, p.z);
    return g.GetGroundHeight_02018fbc(live, data);
  }
  return { load, contact, height };
}

export { ctx, data, live, object, raw };
