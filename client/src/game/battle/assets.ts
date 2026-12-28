import { latin1, type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import type { BattleRig } from "@dqix/wire/battle-events";
import { formatOf, PALETTES } from "@dqix/wire/ghost";
import { dictionary, name, textureSet } from "@dqix/wire/model/materials";
import type { Textures } from "@dqix/wire/textures";
import { Appearances, type Rig } from "../appearance.ts";
import { type Instruction, instructions } from "./bact.ts";

const magic = (bytes: Uint8Array) => latin1(bytes.subarray(0, 4));

function first(file: Uint8Array) {
  const d = view(file),
    section = d.getUint32(16, true),
    dict = section + 8;
  const table = dict + d.getUint16(dict + 6, true);
  const offset = dictionary(d, dict, (q) => d.getUint32(q, true))[0];
  if (offset === undefined) throw Error("Missing model or clip");
  return {
    key: name(d, table + d.getUint16(table + 2, true)).replace(/\0+$/, ""),
    data: file.subarray(section + offset),
  };
}

// Each stage piece or creature has its own texture bank, so offsets in
// the image and palette dictionaries are relative to zero.
function bind(file: Uint8Array, texture: Uint8Array, key: string, parts: Uint8Array[] = []) {
  const tex = texture.subarray(view(texture).getUint32(texture === file ? 20 : 16, true));
  const set = textureSet(tex);
  const entry = first(file).data;
  const bytes = entry.slice(0, view(entry).getUint32(0, true));
  const d = view(bytes),
    at = d.getUint32(8, true);
  const materials = dictionary(d, at + 4, (q) => at + d.getUint32(q, true));
  for (const palette of [false, true]) {
    const dict = at + d.getUint16(at + (palette ? 2 : 0), true);
    const table = dict + d.getUint16(dict + 6, true);
    let next = table + d.getUint16(table + 2, true);
    dictionary(d, dict, (q) => {
      const id = name(d, next);
      next += 16;
      const start = at + d.getUint16(q, true);
      for (let i = 0; i < d.getUint8(q + 2); i++) {
        const m = materials[d.getUint8(start + i)];
        if (m === undefined) throw Error("Invalid battle material");
        const params = d.getUint32(m + 20, true);
        if (palette) {
          const offset = set.palettes.get(id);
          if (offset === undefined) throw Error(`Missing battle palette ${key}:${id}`);
          d.setUint16(m + 28, (offset & 65535) >>> (formatOf(params) === 2 ? 0 : 1), true);
        } else {
          const image = set.images.get(id);
          if (!image) throw Error(`Missing battle texture ${key}:${id}`);
          d.setUint32(m + 20, image.params | params, true);
        }
      }
    });
  }
  const header = view(tex);
  const bank = (start: number, offset: number, size: number): Textures[number] => {
    const from = header.getUint32(offset, true),
      length = 8 * header.getUint16(size, true);
    return {
      start,
      end: start + length,
      bytes: tex.subarray(from, from + length),
      offset: 0,
      size: length,
      name: `${key}/${start}`,
      glyphs: [],
    };
  };
  // Unlike joint clips, material tracks are indexed by material name.
  const names = (d: DataView, dict: number) => {
    const table = dict + d.getUint16(dict + 6, true);
    let at = table + d.getUint16(table + 2, true);
    return dictionary(d, dict, () => {
      const key = name(d, at);
      at += 16;
      return key;
    });
  };
  const ids = names(d, at + 4);
  const layers = parts.flatMap((part) => {
    const format = magic(part);
    if (!["BMA0", "BTP0", "BTA0"].includes(format)) return [];
    const { key, data } = first(part);
    const header = view(data);
    const tracks = names(header, format === "BTP0" ? 12 : 8);
    const indices = Uint16Array.from(ids, (id) => {
      const index = tracks.indexOf(id);
      return index < 0 ? 0 : 256 + index;
    });
    if (!indices.some((i) => i > 0)) return [];
    return [
      { key, bytes: data, frames: header.getUint16(4, true), tracks: indices, pattern: format === "BTP0" },
    ];
  });
  return { model: bytes, tex, layers, textures: [bank(0, 20, 12), bank(PALETTES, 56, 48)] };
}

type Clip = { bytes: Uint8Array; speed: number };
export type Kit = {
  body: Rig | ReturnType<typeof bind>;
  clips: Map<string, Clip>;
  actions: Instruction[];
};

function clips(parts: Uint8Array[]) {
  const result = new Map<string, Clip>();
  const speeds = new Map<string, number>();
  for (const file of parts) {
    if (magic(file) === "BCA0") {
      const { key, data } = first(file);
      if (!result.has(key)) result.set(key, { bytes: data, speed: 0.25 });
    } else if (file.length >= 18 && view(file).getUint16(16, true) === 100) {
      for (const { op, args } of instructions(file))
        if (op === 102 && typeof args[0] === "string" && typeof args[3] === "number")
          speeds.set(args[0], args[3]);
    }
  }
  for (const [key, clip] of result) clip.speed = speeds.get(key) ?? clip.speed;
  return result;
}

function section(code: Instruction[], id: number) {
  const start = code.findIndex((line) => line.op === 1 && line.args.includes(id));
  if (start < 0) return;
  const end = code.findIndex((line, i) => i > start && line.op === 2);
  return code.slice(start + 1, end < 0 ? undefined : end);
}

// Costume previews carry a different idle clip. Battle movement uses the
// weapon's motion class from the visible part directory.
function weaponMotions(rom: Rom) {
  const file = unfold(rom.file("data/prm/itemdt.gp2"))[0]?.()[0];
  if (!file) throw Error("Missing item directory");
  const d = view(file),
    count = d.getUint16(0, true);
  const motions = new Map<number, number>();
  for (let i = 0; i < count; i++) {
    const at = 12 + i * 32,
      index = d.getInt32(at, true);
    if (index >= 0)
      motions.set(d.getUint16(at + 24, true), (d.getUint32(16 + 32 * (count + index), true) >>> 12) & 255);
  }
  return motions;
}

function attack(parts: Uint8Array[]) {
  const script = parts.find((b) => b.length >= 18 && b[0] !== 66 && view(b).getUint16(16, true) === 16);
  return script ? instructions(script) : [];
}

export class BattleAssets {
  readonly #looks;
  readonly #party;
  readonly #motions;
  readonly #defaults: Instruction[];
  readonly #skills = new Map<number, () => Uint8Array[]>();
  readonly #bodies = new Map<string, Kit>();
  readonly #effects = new Map<string, Kit | null>();
  constructor(private readonly rom: Rom) {
    this.#looks = new Appearances(rom);
    this.#party = namedArchive(rom.file("data/pack_lv5/chara_mp.gp2"));
    this.#motions = weaponMotions(rom);
    const common = unfold(rom.file("data/bin/actdef.nsarc"))[0]?.()[0];
    this.#defaults = [
      ...(common ? instructions(common) : []),
      ...instructions(rom.file("data/bin/defaultaction.bact")),
    ];
    for (const archive of ["actspl", "actskl", "actetc"]) {
      const file = rom.file(`data/skill/${archive}.nsarc`),
        d = view(file);
      const fat = d.getUint16(12, true),
        root = fat + d.getUint32(fat + 4, true) + 8;
      let at = root + d.getUint32(root, true);
      for (const open of unfold(file)) {
        const length = d.getUint8(at++);
        const name = latin1(file.subarray(at, at + length));
        at += length;
        const id = /^sp(\d+)\.bact$/.exec(name)?.[1];
        if (id) this.#skills.set(Number(id), open);
      }
    }
  }
  action(kit: Kit, entry: number) {
    const local = section(kit.actions, entry);
    if (local) return local;
    const file = this.#skills.get(entry)?.()[0];
    if (file) return instructions(file);
    if (entry === 1 && kit.actions[0]?.op === 16) {
      const end = kit.actions.findIndex((i) => i.op === 2);
      return kit.actions.slice(1, end < 0 ? undefined : end);
    }
    return section(this.#defaults, entry) ?? [];
  }
  actor(rig: BattleRig) {
    const key = JSON.stringify(rig);
    const cached = this.#bodies.get(key);
    if (cached) return cached;
    let kit: Kit;
    if ("look" in rig) {
      const weapon = this.#motions.get(rig.look.worn.weapon ?? -1) ?? 0;
      const prefix = `mp02${String(weapon).padStart(2, "0")}`;
      const files = ["b", "be", rig.look.gender ? "bw" : "bm", "f", "s"].flatMap((suffix) => {
        const file = this.#party(`${prefix + suffix}.chr`);
        return file ? unfold(file).flatMap((open) => open()) : [];
      });
      kit = { body: this.#looks.resolve(rig.look), clips: clips(files), actions: attack(files) };
    } else {
      const dir = unfold(this.rom.file(rig.file));
      const parts = dir[rig.member]?.();
      const model = parts?.[rig.part];
      if (!model || !parts) throw Error("Missing combatant");
      const files = parts.length === 1 ? dir.flatMap((open) => open()) : parts;

      kit = {
        body: bind(model, model, key, files),
        clips: clips(files),
        actions: attack(files),
      };
    }
    this.#bodies.set(key, kit);
    return kit;
  }
  stage(map: string, night = false) {
    const path = `data/map/${map}`;
    const texture = unfold(this.rom.file(`${path}.ambl`))
      .flatMap((open) => open())
      .find((b) => magic(b) === "BTX0");
    if (!texture) throw Error("Missing stage textures");
    const parts = unfold(this.rom.file(`${path}.amdj`)).flatMap((open) => open());
    const pieces: Kit[] = [];
    const images = textureSet(texture.subarray(view(texture).getUint32(16, true))).images;
    for (const file of parts) {
      if (magic(file) !== "BMD0") continue;
      const key = first(file).key;
      if (key.at(-2) === (night ? "L" : "N")) continue;
      // Some optional scenery belongs to another texture set.
      const d = view(first(file).data),
        at = d.getUint32(8, true);
      const dict = at + d.getUint16(at, true),
        table = dict + d.getUint16(dict + 6, true);
      const start = table + d.getUint16(table + 2, true);
      if (!dictionary(d, dict, () => true).every((_, i) => images.has(name(d, start + 16 * i)))) continue;
      pieces.push({
        body: bind(
          file,
          texture,
          `${map}/${key}`,
          parts.filter((p) => magic(p) === "BTA0" && first(p).key === key),
        ),
        clips: new Map(),
        actions: [],
      });
    }
    return pieces;
  }
  effect(path: string) {
    if (!this.#effects.has(path)) {
      const file = this.rom.paths.get(`data/${path}`);
      const parts = file === undefined ? [] : unfold(this.rom.file(file)).flatMap((open) => open());
      const model = parts.find((b) => magic(b) === "BMD0" && view(b).getUint16(14, true) > 1);
      this.#effects.set(
        path,
        model ? { body: bind(model, model, path, parts), clips: clips(parts), actions: [] } : null,
      );
    }
    return this.#effects.get(path);
  }
}
