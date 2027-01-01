import { characterColours } from "@dqix/rom/palettes";
import { type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import type { Look } from "@dqix/wire/appearance";
import { formatOf, PALETTES } from "@dqix/wire/ghost";
import { dictionary, name, textureSet } from "@dqix/wire/model/materials";
import { model } from "@dqix/wire/model/model";
import type { Textures } from "@dqix/wire/textures";

import { commands } from "./bcfg.ts";

const digits = (value: number, length: number) => String(value).padStart(length, "0");

// Only the visual fields of the same item directory used for menu icons.
function catalogue(rom: Rom) {
  const file = unfold(rom.file("data/prm/itemdt.gp2"))[0]?.()[0];
  if (!file) throw Error("Missing item directory");
  const data = view(file);
  const count = data.getUint16(0, true);
  const offsets = new Map<number, number>();
  for (let i = 0; i < count; i++) {
    const at = 12 + i * 32;
    offsets.set(data.getUint16(at + 24, true), at);
  }
  return (id: number, gender: number) => {
    const at = offsets.get(id);
    if (at === undefined) throw Error("Unknown outfit part");
    const graphic = data.getUint32(at + 16, true);
    const variant = (gender: number) => (graphic >>> (gender * 10)) & 1023;
    const index = data.getInt32(at, true);
    const extra = 12 + 32 * (count + index);
    const kind = String.fromCharCode((graphic >>> 20) & 255);
    return {
      kind,
      number: variant(gender) === 999 ? variant(1 - gender) : variant(gender),
      skin: index < 0 ? 0 : (data.getUint32(extra, true) >>> (11 + 8 * gender)) & 15,
      fieldSkin: index < 0 ? 0 : (data.getUint32(extra, true) >>> (15 + 8 * gender)) & 15,
      motion: index < 0 ? 0 : (data.getUint32(extra + 4, true) >>> 12) & 255,
      category: (data.getUint8(at + 8) >>> 4) & 15,
      paired: ((data.getUint8(at + 8) >>> 4) & 15) === 6,
    };
  };
}

export function firstEntry(file: Uint8Array) {
  const d = view(file);
  const section = d.getUint32(16, true);
  const offset = dictionary(d, section + 8, (q) => d.getUint32(q, true))[0];
  if (!offset) throw Error("Missing model entry");
  return file.subarray(section + offset);
}

// A material dictionary maps a name to a list of material indices. Hair
// gets its colour from a separate texture file with the same names.
export function bindMaterials(
  bytes: Uint8Array,
  texture: Uint8Array,
  imageBase: number,
  paletteBase: number,
  shared = false,
) {
  const d = view(bytes),
    set = textureSet(texture);
  const at = d.getUint32(8, true);
  const materials = dictionary(d, at + 4, (q) => at + d.getUint32(q, true));
  for (const palette of [false, true]) {
    const dict = at + d.getUint16(at + (palette ? 2 : 0), true);
    const table = dict + d.getUint16(dict + 6, true);
    let next = table + d.getUint16(table + 2, true);
    dictionary(d, dict, (q) => {
      const key = name(d, next);
      next += 16;
      const start = at + d.getUint16(q, true);
      for (let i = 0; i < d.getUint8(q + 2); i++) {
        const m = materials[d.getUint8(start + i)];
        if (m === undefined) throw Error("Invalid outfit material");
        if (palette) {
          const offset = set.palettes.get(key);
          if (offset === undefined && shared) continue;
          if (offset === undefined) throw Error("Missing outfit palette");
          d.setUint8(q + 3, 1);
          d.setUint16(
            m + 28,
            ((paletteBase >> 3) + (offset & 65535)) >>> (formatOf(d.getUint32(m + 20, true)) === 2 ? 0 : 1),
            true,
          );
        } else {
          const image = set.images.get(key);
          if (!image && shared) continue;
          if (!image) throw Error("Missing outfit texture");
          d.setUint8(q + 3, 1);
          // A shared image can be smaller or larger than the material's
          // authored dimensions. Nitro updates both texture scales on bind.
          const width = d.getUint16(m + 32, true);
          const height = d.getUint16(m + 34, true);
          if (width) d.setInt32(m + 36, Math.round(((image.size & 65535) * 4096) / width), true);
          if (height) d.setInt32(m + 40, Math.round(((image.size >>> 16) * 4096) / height), true);
          d.setUint32(
            m + 20,
            (image.params + (imageBase >> 3)) | (d.getUint32(m + 20, true) & 0xc00f0000),
            true,
          );
        }
      }
    });
  }
}

export function attachments(bytes: Uint8Array) {
  const d = view(bytes),
    table = 64 + d.getUint16(70, true);
  const names = table + d.getUint16(table + 2, true);
  const slots = new Map<string, number>();
  for (const cmd of model(bytes).commands) {
    if (cmd.kind === 6 && cmd.store >= 0)
      slots.set(name(d, names + 16 * cmd.index).replace(/\0+$/, ""), cmd.store);
  }
  return slots;
}

// A helmet's hundreds digit selects the hair mesh that fits underneath it.
function hairCut(helmet: number | undefined, look: Look) {
  if (helmet === undefined) return "a";
  switch (Math.floor(helmet / 100)) {
    case 0:
    case 1:
      return "b";
    case 2:
      return "d";
    case 3:
      return !look.gender && look.hair === 9001 ? "f" : "c";
    case 4:
    case 6:
      return "c";
    case 7:
      return "e";
    case 8:
      return "a";
    default:
      return undefined;
  }
}

export type Rig = ReturnType<Appearances["resolve"]>;

export class Appearances {
  readonly #item;
  readonly #rom;
  readonly #archive;
  readonly #colours;
  readonly #motions;
  constructor(rom: Rom, field = false) {
    this.#rom = rom;
    this.#item = catalogue(rom);
    this.#archive = namedArchive(
      rom.file(field ? "data/pack_lv5/chara_pc.gp2" : "data/pack_lv5/chara_pd.gp2"),
    );
    this.#motions = field ? namedArchive(rom.file("data/pack_lv5/chara_mp.gp2")) : undefined;
    this.#colours = characterColours(rom);
  }
  resolve(
    look: Look,
    action: string | number | Uint8Array = "stand",
    imageBase = 0,
    paletteBase = 0,
    motionIndex = 0,
  ) {
    const prefix = this.#motions ? "p" : "d";
    const { worn, gender, skin, eyes, hairColour } = look;
    const item = (id: number) => this.#item(id, gender);
    const body = item(worn.torso ?? 1000);
    if (worn.torso === undefined) body.number += look.colour;
    const helmet = worn.head === undefined ? undefined : item(worn.head);
    const weapon = worn.weapon === undefined ? undefined : item(worn.weapon);
    const sleeves = item(worn.arms ?? (look.arms < 0 ? 8010 : look.arms));
    if (worn.arms === undefined || worn.arms === 8010) sleeves.number = item(worn.torso ?? 1000).number;
    const textures: Textures[number][] = [];
    const add = (start: number, bytes: Uint8Array, name: string) => {
      textures.push({
        start,
        end: start + bytes.length,
        bytes,
        offset: 0,
        size: bytes.length,
        name,
        glyphs: [],
      });
    };
    const part = (piece: ReturnType<typeof item>, suffix = "") => {
      const { kind, number } = piece;
      const key = `${prefix}_${kind}${digits(number, 3)}`;
      const file = this.#archive(`${key + suffix}.nsbmd`);
      if (!file) return;
      const hair = kind === "h";
      const colour = hair ? `${prefix}_h${digits(number + hairColour, 3)}a` : key;
      const source = hair ? this.#archive(`${colour}.nsbtx`) : file;
      if (!source) throw Error("Missing outfit texture file");
      const tex = source.subarray(view(source).getUint32(hair ? 16 : 20, true));
      const d = view(tex);
      const pixels = d.getUint32(20, true),
        inks = d.getUint32(56, true);
      const image = tex.subarray(pixels, pixels + 8 * d.getUint16(12, true));
      const palette = Uint8Array.from(tex.subarray(inks, inks + 8 * d.getUint16(48, true)));
      const entry = firstEntry(file);
      const bytes = Uint8Array.from(entry.subarray(0, view(entry).getUint32(0, true)));
      bindMaterials(bytes, tex, imageBase, paletteBase);
      if (this.#motions) {
        // Field outfits have this material flag cleared after binding.
        const data = view(bytes),
          at = data.getUint32(8, true);
        dictionary(data, at + 4, (q) => {
          const flags = at + data.getUint32(q, true) + 30;
          data.setUint16(flags, data.getUint16(flags, true) & ~0x40, true);
        });
      }
      const ramp = (start: number, size: number, index: number) =>
        this.#colours.subarray(start + size * index, start + size * (index + 1));
      const skinRamp = (palette: Uint8Array, pairs: number, offset: number) => {
        if (pairs !== 1 && pairs !== 2 && pairs !== 4) return;
        const start = pairs === 1 ? 40 : pairs === 2 ? 72 : 136;
        palette.set(ramp(start, pairs * 4, skin), offset);
      };
      if (kind === "f") {
        palette.set(ramp(0, 4, hairColour), 4);
        palette.set(ramp(264, 4, eyes), 8);
        palette.set(ramp(136, 16, skin), 16);
      } else if (piece !== weapon && kind !== "s") {
        if (this.#motions)
          skinRamp(palette, piece.fieldSkin, 4 + (palette.length > 32 ? palette.length & 31 : 0));
        else skinRamp(palette, piece.skin, 16);
      }
      add(imageBase, image, colour);
      add(PALETTES + paletteBase, palette, [colour, skin, eyes, hairColour].join("/"));
      imageBase += image.length;
      paletteBase += (palette.length + 31) & ~31;
      // Field sleeves and shoes replace named materials on the body
      // and trousers. Their portrait equivalents have their own meshes.
      if (this.#motions && (kind === "b" || kind === "p")) {
        const overlay = kind === "b" ? sleeves : item(worn.feet ?? 994);
        const name = `p_${overlay.kind}${digits(overlay.number, 3)}`;
        const data = this.#archive(`${name}.nsbtx`);
        if (data) {
          const tex = data.subarray(view(data).getUint32(16, true)),
            d = view(tex);
          const pixels = d.getUint32(20, true),
            inks = d.getUint32(56, true);
          const image = tex.subarray(pixels, pixels + 8 * d.getUint16(12, true));
          const palette = Uint8Array.from(tex.subarray(inks, inks + 8 * d.getUint16(48, true)));
          skinRamp(palette, overlay.fieldSkin, 4);
          bindMaterials(bytes, tex, imageBase, paletteBase, true);
          add(imageBase, image, name);
          add(PALETTES + paletteBase, palette, `${name}/${skin}`);
          imageBase += image.length;
          paletteBase += (palette.length + 31) & ~31;
        }
      }
      return bytes;
    };
    const torso = part(body);
    if (!torso) throw Error("Missing body");
    const variant = digits(weapon?.motion ?? 0, 2);
    const genderCode = gender ? "w" : "m";
    const field =
      this.#motions && typeof action === "string"
        ? fieldMotion(this.#motions, genderCode, variant, action)
        : undefined;
    const motion =
      action instanceof Uint8Array
        ? action
        : this.#motions
          ? typeof action === "number"
            ? unfold(this.#rom.file(`data/chara/sg${digits(action, 2)}${genderCode}.chr`))
                .flatMap((entry) => entry())
                .filter((bytes) => view(bytes).getUint32(0, true) === 0x30414342)[motionIndex]
            : field?.bytes
          : this.#archive(`md${digits(body.motion, 2)}${variant}${genderCode}.nsbca`);
    if (!motion) throw Error("Missing outfit motion");
    const cut = hairCut(helmet?.number, look);
    const parts = {
      torso,
      face: part(item(look.face)),
      hair: cut && part(item(look.hair), cut),
      helmet: helmet && part(helmet),
      weapon: weapon && part(weapon),
      shield: worn.shield === undefined ? undefined : part(item(worn.shield)),
      feet: this.#motions ? undefined : part(item(worn.feet ?? 994)),
      legs: part(item(worn.legs ?? 8001)),
      arms: this.#motions ? undefined : part(sleeves),
    };
    textures.sort((a, b) => a.start - b.start);
    return {
      parts,
      textures,
      slots: attachments(torso),
      motion: action instanceof Uint8Array ? action : firstEntry(motion),
      rate: field?.rate,
      category: weapon?.category,
      paired: weapon?.paired,
      width: Math.round((look.width * look.height) / 4096),
      height: look.height,
    };
  }
}

// A field motion pack contains a BCFG and separately named joint animations.
// Archive order differs between outfits and genders.
function fieldMotion(
  archive: ReturnType<typeof namedArchive>,
  gender: string,
  weapon: string,
  action: string,
) {
  const pack = action === "stand" || action === "run" ? "n" : "ne";
  // Secondary actions use a shared rig for both body types.
  const variant = pack === "ne" ? "m" : gender;
  const file = archive(`${variant}p02${weapon}${pack}.chr`) ?? archive(`${variant}p0200${pack}.chr`);
  if (!file) return;
  let rate: number | undefined, clip: Uint8Array | undefined;
  for (const entry of unfold(file)) {
    const bytes = entry()[0];
    if (!bytes) continue;
    const d = view(bytes);
    if (d.getUint32(0, true) !== 0x30414342) {
      if (bytes.length > 18 && d.getUint16(16, true) === 100)
        commands(bytes, (op, arg, text) => {
          if (op === 102 && text(0) === action) rate = Math.trunc(4096 * arg(3));
        });
      continue;
    }
    const dict = d.getUint32(16, true) + 8;
    const table = dict + d.getUint16(dict + 6, true);
    if (name(d, table + d.getUint16(table + 2, true)).replace(/\0+$/, "") === action) clip = bytes;
  }
  if (clip) return { bytes: clip, rate };
}
