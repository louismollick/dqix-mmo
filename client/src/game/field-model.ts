import { latin1, type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { firstEntry } from "./appearance.ts";
import type { FieldMap } from "./field-map.ts";

// Field and battle models can differ. The local monster directory supplies
// the resource stem for a species, independent of the language of its name.
function speciesNames(rom: Rom) {
  const bytes = unfold(rom.file("data/prm/mon_data.gp2"))[0]?.()[0];
  if (!bytes) throw Error("Missing monster directory");
  const d = view(bytes),
    pool = 4 + (d.getUint16(0, true) & 4095) * 28;
  const names = new Map<number, string>();
  for (let i = 4; i < pool; i += 28) {
    const p = pool + d.getUint32(i + 4, true);
    names.set(d.getUint16(i + 8, true), latin1(bytes.subarray(p, bytes.indexOf(0, p))));
  }
  return names;
}

function readModel(map: FieldMap, key: string, file: Uint8Array) {
  let body: Uint8Array | undefined;
  const motions = new Map<string, Uint8Array>();
  for (const entry of unfold(file)) {
    for (const data of entry()) {
      const type = latin1(data.subarray(0, 4));
      if (type === "BMD0") body = map.embedded(key, data);
      if (type === "BCA0") {
        const d = view(data),
          dict = d.getUint32(16, true) + 8;
        const table = dict + d.getUint16(dict + 6, true);
        const p = table + d.getUint16(table + 2, true);
        motions.set(latin1(data.subarray(p, p + 16)).split("\0")[0] ?? "", firstEntry(data));
      }
    }
  }
  if (!body) throw Error("Missing field model");
  return { body, motions };
}

export class FieldModels {
  private models = new Map<string, ReturnType<typeof readModel>>();
  private monsters?: Map<number, string>;
  private enemy?: ReturnType<typeof namedArchive>;
  constructor(
    private rom: Rom,
    private map: FieldMap,
  ) {}
  monster(id: number) {
    this.monsters ??= speciesNames(this.rom);
    const name = this.monsters.get(id);
    if (!name) return;
    const cached = this.models.get(name);
    if (cached) return cached;
    this.enemy ??= namedArchive(this.rom.file("data/pack_lv5/enemy.gp2"));
    const file = this.enemy(`${name}_f.mon`) ?? this.enemy(`${name}.mon`);
    if (!file) return;
    const model = readModel(this.map, name, file);
    this.models.set(name, model);
    return model;
  }
  object(name: string) {
    const cached = this.models.get(name);
    if (cached) return cached;
    const path = `data/chara_sub/${name}.chr`;
    if (!this.rom.paths.has(path)) return;
    const model = readModel(this.map, name, this.rom.file(path));
    this.models.set(name, model);
    return model;
  }
}
