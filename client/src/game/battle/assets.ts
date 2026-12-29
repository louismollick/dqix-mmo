import { latin1, type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import type { BattleRig } from "@dqix/wire/battle-events";
import { formatOf, PALETTES } from "@dqix/wire/ghost";
import { dictionary, name, textureSet } from "@dqix/wire/model/materials";
import { model as readModel } from "@dqix/wire/model/model";
import type { Textures } from "@dqix/wire/textures";
import { Appearances, attachments, type Rig } from "../appearance.ts";
import { type Instruction, instructions } from "./bact.ts";
import { battleData } from "./lineup.ts";
import { Poison } from "./particles.ts";
import { archive, layers, lighting } from "./stage.ts";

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
function bind(
  file: Uint8Array,
  texture: Uint8Array,
  key: string,
  parts: Uint8Array[] = [],
  ambient?: number,
) {
  const tex = texture.subarray(view(texture).getUint32(texture === file ? 20 : 16, true));
  const set = textureSet(tex);
  const entry = first(file).data;
  // The comparison runner reads with Buffer, whose slice aliases the ROM.
  const bytes = new Uint8Array(entry.subarray(0, view(entry).getUint32(0, true)));
  const d = view(bytes),
    at = d.getUint32(8, true);
  const materials = dictionary(d, at + 4, (q) => at + d.getUint32(q, true));
  if (ambient !== undefined) {
    for (const m of materials) d.setUint16(m + 6, ambient | (d.getUint16(m + 6, true) & 0x8000), true);
  }
  // An absent pairing leaves the original material intact. The SDK keeps
  // attaching the other images and palettes in the same texture set.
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
          if (offset === undefined) continue;
          d.setUint16(m + 28, (offset & 65535) >>> (formatOf(params) === 2 ? 0 : 1), true);
        } else {
          const image = set.images.get(id);
          if (!image) continue;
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

// Damage briefly removes the diffuse maps from the dressed character.
// Keep the cached rig and its equipment available for the next update.
export function untextured(bytes: Uint8Array) {
  const copy = new Uint8Array(bytes);
  const d = view(copy);
  const at = d.getUint32(8, true);
  for (const material of dictionary(d, at + 4, (q) => at + d.getUint32(q, true)))
    d.setUint32(material + 20, 0, true);
  return copy;
}

// A defeated enemy and its shadow fade independently of the stage.
// Keep the original material bytes available to other instances.
export function faded(bytes: Uint8Array, alpha: number, particle = false) {
  const copy = new Uint8Array(bytes);
  const d = view(copy);
  const at = d.getUint32(8, true);
  for (const material of dictionary(d, at + 4, (q) => at + d.getUint32(q, true))) {
    // Particles of similar opacity share a polygon ID. This controls
    // whether overlapping translucent pixels blend twice.
    if (particle)
      d.setUint8(material + 15, (d.getUint8(material + 15) & 0xc0) | (alpha > 16 ? alpha + 14 : alpha + 31));
    const value = d.getUint8(material + 14);
    d.setUint8(material + 14, (value & 0xe0) | Math.trunc(((value & 31) * alpha) / 31));
  }
  return copy;
}

function tintedMesh(body: ReturnType<typeof bind>, alpha: number, color?: number): Kit {
  const d = view(body.model);
  const at = d.getUint32(8, true);
  const material = dictionary(d, at + 4, (q) => at + d.getUint32(q, true))[0];
  if (material === undefined) throw Error("Missing battle mesh material");
  if (color !== undefined)
    d.setUint16(material + 4, (d.getUint16(material + 4, true) & 0x8000) | color, true);
  d.setUint8(material + 14, (d.getUint8(material + 14) & 0xe0) | (alpha & 31));
  return { body, clips: new Map(), actions: [] };
}

export type Clip = { bytes: Uint8Array; speed: number; start?: number; end?: number };
export type Kit = {
  body: Rig | ReturnType<typeof bind>;
  clips: Map<string, Clip>;
  actions: Instruction[];
  shadowSlot?: number | undefined;
  offsetBillboard?: boolean;
};

function clips(parts: Uint8Array[], effect = false) {
  const result = new Map<string, Clip>();
  const settings = new Map<string, Omit<Clip, "bytes">>();
  for (const file of parts) {
    if (magic(file) === "BCA0") {
      const { key, data } = first(file);
      if (!result.has(key)) result.set(key, { bytes: data, speed: 0.25 });
    } else if (file.length >= 18 && view(file).getUint16(16, true) === 100) {
      for (const { op, args } of instructions(file))
        if (op === 102 && typeof args[0] === "string" && typeof args[3] === "number")
          settings.set(args[0], { start: Number(args[1]), end: Number(args[2]), speed: args[3] });
    }
  }
  // Effects can name their sole playback range independently of the joint track.
  const range = effect && settings.size === 1 ? settings.values().next().value : undefined;
  for (const [key, clip] of result) Object.assign(clip, settings.get(key) ?? range);
  // One joint track can have distinct playback ranges for a short swing
  // and a lunge. The action names the range when it starts the effect.
  const source = result.size === 1 && result.values().next().value;
  if (source && effect)
    for (const [key, limits] of settings) result.set(key, { bytes: source.bytes, ...limits });
  return result;
}

function section(code: Instruction[], id: number) {
  const start = code.findIndex((line) => line.op === 1 && line.args.includes(id));
  if (start < 0) return;
  const end = code.findIndex((line, i) => i > start && line.op === 2);
  return code.slice(start + 1, end < 0 ? undefined : end);
}

// Battle clip names combine the torso and weapon motion classes.
function motionClasses(rom: Rom) {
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
  readonly #field;
  readonly #party;
  readonly #motions;
  readonly #defaults: Instruction[];
  readonly #skills = new Map<number, () => Uint8Array[]>();
  readonly #bodies = new Map<string, Kit>();
  readonly #effects = new Map<string | number, Kit | null>();
  #shadow?: { key: number; kit: Kit };
  #confusion?: Kit;
  #poison?: Poison;
  #formats?: Uint8Array;
  #coffin?: Kit;
  constructor(private readonly rom: Rom) {
    this.#looks = new Appearances(rom);
    this.#field = namedArchive(rom.file("data/pack_lv5/chara_pc.gp2"));
    this.#party = namedArchive(rom.file("data/pack_lv5/chara_mp.gp2"));
    this.#motions = motionClasses(rom);
    const common = unfold(rom.file("data/bin/actdef.nsarc"))[0]?.()[0];
    this.#defaults = [
      ...(common ? instructions(common) : []),
      ...instructions(rom.file("data/bin/defaultaction.bact")),
    ];
    for (const group of ["actspl", "actskl", "actetc"]) {
      for (const { name, open } of archive(rom.file(`data/skill/${group}.nsarc`))) {
        const id = /^sp(\d+)\.bact$/.exec(name)?.[1];
        if (id) this.#skills.set(Number(id), open);
      }
    }
  }
  opening() {
    const file = this.#party("mp0200sc.chr");
    const formation = this.#party("mp0200sp.chr");
    if (!file || !formation) throw Error("Missing opening camera");
    const positions = unfold(formation)
      .flatMap((open) => open())
      .find((p) => magic(p) === "BMD0");
    const parts = unfold(file).flatMap((open) => open());
    const body = parts.find((p) => magic(p) === "BMD0");
    const clip = parts.find((p) => magic(p) === "BCA0");
    const script = parts.find((p) => view(p).getUint16(16, true) === 100);
    if (!body || !clip || !script || !positions) throw Error("Incomplete opening camera");
    const shots = instructions(script).flatMap(({ op, args }) =>
      op === 102 ? [{ start: Number(args[1]), end: Number(args[2]), speed: Number(args[3]) }] : [],
    );
    return { body: first(body).data, clip: first(clip).data, positions: first(positions).data, shots };
  }
  action(kit: Kit, entry: number) {
    const local = section(kit.actions, entry);
    if (local) return local;
    // Monsters use the common version of a skill when both the
    // character animation and a creature animation are provided.
    if (!("parts" in kit.body)) {
      const common = section(this.#defaults, entry);
      if (common) return common;
    }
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
      const { gender, worn } = rig.look;
      const motion = (id: number) => String(this.#motions.get(id) ?? 0).padStart(2, "0");
      const prefix = `p${motion(worn.torso ?? 1000)}${motion(worn.weapon ?? -1)}`;
      // Only the stand/run package changes its prefix for female rigs.
      const names = [
        `${gender ? "w" : "m"}${prefix}f`,
        ...["b", "be", "bi", gender ? "bw" : "bm", "s"].map((suffix) => `m${prefix}${suffix}`),
      ];
      const files = names.flatMap((name) => {
        const file = this.#party(`${name}.chr`);
        return file ? unfold(file).flatMap((open) => open()) : [];
      });
      const actions = attack(files);
      // A weapon can load an additional swing rather than using either
      // of the ordinary attacks already bundled with its stance.
      for (const { op, args } of actions) {
        if (op !== 33 || args[0] !== 7 || typeof args[1] !== "string") continue;
        const id = this.rom.paths.get(`data/${args[1]}`);
        if (id !== undefined) files.push(...unfold(this.rom.file(id)).flatMap((open) => open()));
      }
      const motions = clips(files);
      // Some weapon classes share the male cast even with the female stance.
      if (gender && !motions.has("magic")) {
        const shared = this.#party(`m${prefix}bm.chr`);
        const cast = shared && clips(unfold(shared).flatMap((open) => open())).get("magic");
        if (cast) motions.set("magic", cast);
      }
      const stand = motions.get("stand");
      if (!stand) throw Error("Missing party stance");
      const body = this.#looks.resolve(rig.look, { archive: this.#field, motion: stand.bytes });
      // Restoring a character's outline applies each part's first polygon
      // ID to all its materials, including those with a different default.
      for (const part of Object.values(body.parts)) {
        if (!part) continue;
        const d = view(part);
        const at = d.getUint32(8, true);
        const [first, ...others] = dictionary(d, at + 4, (q) => at + d.getUint32(q, true));
        if (first === undefined) continue;
        const id = d.getUint8(first + 15) & 63;
        for (const m of others) d.setUint8(m + 15, (d.getUint8(m + 15) & 0xc0) | id);
      }
      kit = {
        body,
        clips: motions,
        actions,
      };
    } else {
      const dir = unfold(this.rom.file(rig.file));
      const parts = dir[rig.member]?.();
      const model = parts?.[rig.part];
      if (!model || !parts) throw Error("Missing combatant");
      const files = parts.length === 1 ? dir.flatMap((open) => open()) : parts;
      // Story companions keep their entrance in a separate archive.
      if (parts.length === 1) {
        for (const [path, id] of this.rom.paths) {
          if (id !== rig.file || !/^data\/chara_sub\/.+f\.chr$/.test(path)) continue;
          const entry = this.rom.paths.get(path.replace(/f\.chr$/, "s.chr"));
          if (entry !== undefined) files.push(...unfold(this.rom.file(entry)).flatMap((open) => open()));
          break;
        }
      }

      const body = bind(model, model, key, files);
      const config = files.find((b) => b.length >= 18 && view(b).getUint16(16, true) === 100);
      const bone = config && instructions(config).find((i) => i.op === 113)?.args[0];
      kit = {
        body,
        shadowSlot: attachments(body.model).get(typeof bone === "string" ? bone : "waist"),
        clips: clips(files),
        actions: attack(files),
      };
    }
    this.#bodies.set(key, kit);
    return kit;
  }
  coffin() {
    if (!this.#coffin) {
      const file = unfold(this.rom.file("data/bin/icon.nsarc"))[24]?.()[0];
      if (!file) throw Error("Missing coffin");
      this.#coffin = { body: bind(file, file, "coffin"), clips: new Map(), actions: [] };
    }
    return this.#coffin;
  }
  poison() {
    this.#poison ??= new Poison(this.rom);
    return this.#poison;
  }
  confusion() {
    if (!this.#confusion) {
      const file = unfold(this.rom.file("data/bin/btarc.nsarc"))[42]?.()[0];
      if (!file) throw Error("Missing confusion marker");
      this.#confusion = { body: bind(file, file, "confusion"), clips: new Map(), actions: [] };
    }
    return this.#confusion;
  }
  shadow(color: number, alpha: number) {
    const key = color | (alpha << 16);
    if (this.#shadow?.key === key) return this.#shadow.kit;
    const file = unfold(this.rom.file("data/bin/icon.nsarc"))[23]?.()[0];
    if (!file) throw Error("Missing ground shadow");
    const body = bind(file, file, "shadow");
    const kit = tintedMesh(body, alpha, color);
    this.#shadow = { key, kit };
    return kit;
  }
  stage(map: string, period: number) {
    const path = `data/map/${map}`;
    const light = lighting(this.rom, map, period);
    const texture = unfold(this.rom.file(`${path}.ambl`))
      .flatMap((open) => open())
      .find((b) => magic(b) === "BTX0");
    if (!texture) throw Error("Missing stage textures");
    const parts = unfold(this.rom.file(`${path}.amdj`)).flatMap((open) => open());
    const script = parts.find((part) => !/^B..0$/.test(magic(part)));
    if (!script) throw Error("Missing stage script");
    const pieces = layers(script, period).map((key) => {
      const file = parts.find((p) => magic(p) === "BMD0" && first(p).key === key);
      if (!file) throw Error("Missing stage model");
      const tracks = parts.filter(
        (p) => ["BCA0", "BTA0", "BMA0", "BTP0"].includes(magic(p)) && first(p).key === key,
      );
      return {
        body: bind(file, texture, `${map}/${key}`, tracks, light.ambient),
        clips: clips(tracks),
        actions: [],
      };
    });
    return { pieces, light };
  }
  trail(alpha: number, enemy: boolean) {
    const key = `trail-${enemy}-${alpha}`;
    const cached = this.#effects.get(key);
    if (cached) return cached;
    const file = unfold(this.rom.file("data/bin/btarc.nsarc"))
      [enemy ? 40 : 39]?.()
      .find((p) => magic(p) === "BMD0");
    if (!file) throw Error("Missing attack direction marker");
    const kit = tintedMesh(bind(file, file, key), alpha);
    this.#effects.set(key, kit);
    return kit;
  }
  // Numeric load commands encode the file family in the millions digit.
  effectPath(id: number) {
    const base = 0x021ef400;
    const family = Math.trunc(id / 1_000_000);
    this.#formats ??= battleData(this.rom, base, 25);
    const data = this.#formats;
    const at = view(data).getUint32(0x021ef520 - base + 4 * family, true) - base;
    if (at < 0 || at >= data.length) return;
    const format = latin1(data.subarray(at, data.indexOf(0, at)));
    return format
      .replace(/^data\//, "")
      .replace(/%0(\d+)d/, (_, width: string) => String(id % 1_000_000).padStart(Number(width), "0"));
  }
  effect(path: string | number) {
    if (!this.#effects.has(path)) {
      const file = this.rom.paths.get(`data/${path}`);
      const parts =
        typeof path === "number"
          ? (unfold(this.rom.file("data/bin/btarc.nsarc"))[path]?.() ?? [])
          : file === undefined
            ? []
            : unfold(this.rom.file(file)).flatMap((open) => open());
      const model = parts.find((b) => magic(b) === "BMD0" && view(b).getUint16(14, true) > 1);
      if (model) {
        const body = bind(model, model, String(path), parts);
        // Only effects with a depth-offset joint move their billboards
        // along the perspective ray when the target is off centre.
        const offsetBillboard = readModel(body.model).billboardOffset !== 0;
        this.#effects.set(path, { body, clips: clips(parts, true), actions: [], offsetBillboard });
      } else this.#effects.set(path, null);
    }
    return this.#effects.get(path);
  }
}
