import { BattlePrograms, section } from "@dqix/rom/battle-motion";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import type { BattleRig } from "@dqix/wire/battle-events";
import { formatOf, PALETTES } from "@dqix/wire/ghost";
import { type Clip, clips, first } from "@dqix/wire/model/clips";
import { dictionary, name, textureSet } from "@dqix/wire/model/materials";
import { model as readModel } from "@dqix/wire/model/model";
import type { Textures } from "@dqix/wire/textures";
import { Appearances, attachments, bindMaterials, type Rig } from "../appearance.ts";
import { type Instruction, instructions } from "./bact.ts";
import { battleData } from "./lineup.ts";
import { Poison } from "./particles.ts";
import { archive, layers, lighting } from "./stage.ts";

const magic = (bytes: Uint8Array) => latin1(bytes.subarray(0, 4));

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

export type { Clip } from "@dqix/wire/model/clips";
export type Kit = {
  body: Rig | ReturnType<typeof bind>;
  clips: Map<string, Clip>;
  actions: Instruction[];
  shadowSlot?: number | undefined;
  offsetBillboard?: boolean;
  ornaments?: { halo: Uint8Array; wings: Uint8Array; motion: Clip };
};

export class BattleAssets {
  readonly #looks;
  readonly #party;
  readonly #programs;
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
    this.#looks = new Appearances(rom, true);
    this.#party = namedArchive(rom.file("data/pack_lv5/chara_mp.gp2"));
    this.#programs = new BattlePrograms(rom, this.#party);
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
      // The default attack ends at 17. Waiting for 2 includes the next skill's camera cues.
      const end = kit.actions.findIndex((i) => i.op === 17);
      return kit.actions.slice(1, end < 0 ? undefined : end);
    }
    return section(this.#defaults, entry) ?? [];
  }
  // The halo and wings share the outfit's texture bank. Bind them after
  // the last item, keeping palette and image addresses independent.
  private ornaments(body: Rig) {
    const load = (name: string) => {
      const files = unfold(this.rom.file(`data/chara_sub/${name}.chr`)).flatMap((open) => open());
      const file = files.find((b) => magic(b) === "BMD0");
      if (!file) throw Error("Missing battle accessory");
      const { tex, textures } = bind(file, file, name);
      const data = first(file).data;
      const model = new Uint8Array(data.subarray(0, view(data).getUint32(0, true)));
      const image = Math.max(0, ...body.textures.filter((t) => t.start < PALETTES).map((t) => t.end));
      const palette = (Math.max(0, ...body.textures.map((t) => t.end - PALETTES)) + 31) & ~31;
      bindMaterials(model, tex, image, palette);
      for (const texture of textures) {
        const base = texture.start >= PALETTES ? palette : image;
        body.textures.push({ ...texture, start: texture.start + base, end: texture.end + base });
      }
      return { model, files };
    };
    const halo = load("s069").model;
    const wings = load("s023n2");
    const motion = clips(wings.files).get("run");
    if (!motion) throw Error("Missing wing motion");
    body.textures.sort((a, b) => a.start - b.start);
    return { halo, wings: wings.model, motion };
  }
  actor(rig: BattleRig) {
    const key = JSON.stringify(rig);
    const cached = this.#bodies.get(key);
    if (cached) return cached;
    let kit: Kit;
    if ("look" in rig) {
      const { gender, worn } = rig.look;
      const { files, actions, prefix } = this.#programs.party(gender, worn.torso, worn.weapon);
      const motions = clips(files);
      // Some weapon classes share the male cast even with the female stance.
      if (gender && !motions.has("magic")) {
        const shared = this.#party(`m${prefix}bm.chr`);
        const cast = shared && clips(unfold(shared).flatMap((open) => open())).get("magic");
        if (cast) motions.set("magic", cast);
      }
      const stand = motions.get("stand");
      if (!stand) throw Error("Missing party stance");
      const body = this.#looks.resolve(rig.look, stand.bytes);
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
        ...(rig.winged && { ornaments: this.ornaments(body) }),
        clips: motions,
        actions,
      };
    } else {
      const { files, model, actions } = this.#programs.actor(rig);
      const body = bind(model, model, key, files);
      const config = files.find((b) => b.length >= 18 && view(b).getUint16(16, true) === 100);
      const bone = config && instructions(config).find((i) => i.op === 113)?.args[0];
      kit = {
        body,
        shadowSlot: attachments(body.model).get(typeof bone === "string" ? bone : "waist"),
        clips: clips(files),
        actions,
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
