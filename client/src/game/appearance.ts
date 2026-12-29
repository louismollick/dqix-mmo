import { characterColours } from "@dqix/rom/palettes";
import { type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import type { Look } from "@dqix/wire/appearance";
import { formatOf, PALETTES } from "@dqix/wire/ghost";
import { dictionary, name, textureSet } from "@dqix/wire/model/materials";
import { model } from "@dqix/wire/model/model";
import type { Textures } from "@dqix/wire/textures";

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
  return (id: number, gender: number, field: boolean) => {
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
      skin: index < 0 ? 0 : (data.getUint32(extra, true) >>> (11 + 8 * gender + (field ? 4 : 0))) & 15,
      motion: index < 0 ? 0 : (data.getUint32(extra + 4, true) >>> 12) & 255,
      paired: ((data.getUint8(at + 8) >>> 4) & 15) === 6,
    };
  };
}

function firstEntry(file: Uint8Array) {
  const d = view(file);
  const section = d.getUint32(16, true);
  const offset = dictionary(d, section + 8, (q) => d.getUint32(q, true))[0];
  if (!offset) throw Error("Missing model entry");
  return file.subarray(section + offset);
}

function texture(source: Uint8Array, external: boolean) {
  const tex = source.subarray(view(source).getUint32(external ? 16 : 20, true));
  const d = view(tex);
  const pixels = d.getUint32(20, true),
    inks = d.getUint32(56, true);
  const image = tex.subarray(pixels, pixels + 8 * d.getUint16(12, true));
  const palette = tex.slice(inks, inks + 8 * d.getUint16(48, true));
  return { tex, image, palette };
}

// A material dictionary maps a name to a list of material indices. Hair
// gets its colour from a separate texture file with the same names.
function bindMaterials(
  bytes: Uint8Array,
  set: ReturnType<typeof textureSet>,
  imageBase: number,
  paletteBase: number,
) {
  const d = view(bytes);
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
          if (offset === undefined) throw Error("Missing outfit palette");
          d.setUint16(
            m + 28,
            ((paletteBase >> 3) + (offset & 65535)) >>> (formatOf(d.getUint32(m + 20, true)) === 2 ? 0 : 1),
            true,
          );
        } else {
          const image = set.images.get(key);
          if (!image) throw Error("Missing outfit texture");
          d.setUint32(m + 20, (image.params + (imageBase >> 3)) | d.getUint32(m + 20, true), true);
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
  readonly #archive;
  readonly #colours;
  constructor(rom: Rom) {
    this.#item = catalogue(rom);
    this.#archive = namedArchive(rom.file("data/pack_lv5/chara_pd.gp2"));
    this.#colours = characterColours(rom);
  }
  resolve(look: Look, field?: { archive: ReturnType<typeof namedArchive>; motion: Uint8Array }) {
    const archive = field?.archive ?? this.#archive;
    const prefix = field ? "p" : "d";
    const { worn, gender, skin, eyes, hairColour } = look;
    const item = (id: number) => this.#item(id, gender, !!field);
    const body = item(worn.torso ?? 1000);
    if (worn.torso === undefined) body.number += look.colour;
    const helmet = worn.head === undefined ? undefined : item(worn.head);
    const weapon = worn.weapon === undefined ? undefined : item(worn.weapon);
    const sleeves = item(worn.arms ?? (look.arms < 0 ? 8010 : look.arms));
    if (worn.arms === undefined || worn.arms === 8010) sleeves.number = item(worn.torso ?? 1000).number;
    const textures: Textures[number][] = [];
    let imageBase = 0,
      paletteBase = 0;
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
    const ramp = (start: number, size: number, index: number) =>
      this.#colours.subarray(start + size * index, start + size * (index + 1));
    const tint = (palette: Uint8Array, pairs: number, at: number) => {
      if (!pairs) return;
      const size = pairs * 4;
      const start = size === 4 ? 40 : size === 8 ? 72 : 136;
      palette.set(ramp(start, size, skin), at);
    };
    const part = (piece: ReturnType<typeof item>, suffix = "") => {
      const { kind, number } = piece;
      const key = `${prefix}_${kind}${digits(number, 3)}`;
      const file = archive(`${key + suffix}.nsbmd`);
      if (!file) return;
      const hair = kind === "h";
      const colour = hair ? `${prefix}_h${digits(number + hairColour, 3)}a` : key;
      const source = hair ? archive(`${colour}.nsbtx`) : file;
      if (!source) throw Error("Missing outfit texture file");
      const { tex, image: original, palette } = texture(source, hair);
      let image = original;
      const entry = firstEntry(file);
      const bytes = entry.slice(0, view(entry).getUint32(0, true));
      const set = textureSet(tex);
      if (kind === "f") {
        palette.set(ramp(0, 4, hairColour), 4);
        palette.set(ramp(264, 4, eyes), 8);
        palette.set(ramp(136, 16, skin), 16);
      } else if (piece !== weapon && kind !== "s") tint(palette, piece.skin, field && !hair ? 4 : 16);
      // On the field the gloves and shoes replace the last texture and
      // palette in the torso and trousers, sharing their mesh.
      let binding = colour;
      if (field && (kind === "b" || kind === "p")) {
        const detail = kind === "b" ? sleeves : item(worn.feet ?? 994);
        const name = `p_${detail.kind}${digits(detail.number, 3)}`;
        const file = archive(`${name}.nsbtx`);
        if (file) {
          const { tex: detailTex, image: dots, palette: colours } = texture(file, true);
          // Keep the shared mesh's address, but use the replacement's
          // texture format (in particular, whether colour zero is opaque).
          for (const [key, detail] of textureSet(detailTex).images) {
            const base = set.images.get(key);
            if (base) base.params = (base.params & 65535) | (detail.params & ~65535);
          }
          tint(colours, detail.skin, 4);
          image = Uint8Array.from(original);
          image.set(dots, image.length - dots.length);
          palette.set(colours, palette.length - colours.length);
          binding += `/${name}`;
        }
      }
      bindMaterials(bytes, set, imageBase, paletteBase);
      add(imageBase, image, binding);
      add(PALETTES + paletteBase, palette, [binding, skin, eyes, hairColour].join("/"));
      imageBase += image.length;
      paletteBase += (palette.length + 31) & ~31;
      return bytes;
    };
    const torso = part(body);
    if (!torso) throw Error("Missing body");
    const motion = field
      ? undefined
      : this.#archive(
          `md${digits(body.motion, 2)}${digits(weapon?.motion ?? 0, 2)}${gender ? "w" : "m"}.nsbca`,
        );
    const pose = field?.motion ?? (motion && firstEntry(motion));
    if (!pose) throw Error("Missing outfit motion");
    const cut = hairCut(helmet?.number, look);
    const parts = {
      torso,
      // The field rig hides the face under a closed helmet.
      face: field && helmet && Math.floor(helmet.number / 100) === 5 ? undefined : part(item(look.face)),
      hair: cut && part(item(look.hair), cut),
      helmet: helmet && part(helmet),
      weapon: weapon && part(weapon),
      shield: worn.shield === undefined ? undefined : part(item(worn.shield)),
      feet: part(item(worn.feet ?? 994)),
      legs: part(item(worn.legs ?? 8001)),
      arms: part(sleeves),
    };
    textures.sort((a, b) => a.start - b.start);
    return {
      parts,
      textures,
      slots: attachments(torso),
      motion: pose,
      paired: weapon?.paired,
      width: Math.round((look.width * look.height) / 4096),
      height: look.height,
    };
  }
}
