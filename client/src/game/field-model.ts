import { mul, Q } from "@dqix/rom/contact";
import { latin1, type Rom, view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import type { Field } from "@dqix/wire/facts";
import type { SceneModel } from "@dqix/wire/scene-actor";
import { attachments, firstEntry } from "./appearance.ts";
import { commands } from "./bcfg.ts";
import { type FieldClip, fieldClip } from "./field-clips.ts";
import type { FieldTextures } from "./field-map.ts";

// Field and battle models can differ. The local monster directory supplies
// the resource stem for a species, independent of the language of its name.
function speciesNames(rom: Rom) {
  const bytes = unfold(rom.file("data/prm/mon_data.gp2"))[0]?.()[0];
  if (!bytes) throw Error("Missing monster directory");
  const d = view(bytes),
    pool = 4 + (d.getUint16(0, true) & 4095) * 28;
  const names = new Map<number, { name: string; shadow: number }>();
  for (let i = 4; i < pool; i += 28) {
    const p = pool + d.getUint32(i + 4, true);
    names.set(d.getUint16(i + 8, true), {
      name: latin1(bytes.subarray(p, bytes.indexOf(0, p))),
      shadow: d.getInt16(i + 18, true),
    });
  }
  return names;
}

function readModel(
  map: FieldTextures,
  key: string,
  file: Uint8Array | Uint8Array[],
  tint = 0,
  base?: Uint8Array,
) {
  let body = base;
  const actions: { name: string; start: number; end: number; rate: number }[] = [];
  let root = "waist";
  const motions = new Map<string, Uint8Array>();
  const materials: { name: string; bytes: Uint8Array }[] = [];
  for (const data of Array.isArray(file) ? file : unfold(file).flatMap((open) => open())) {
    const type = latin1(data.subarray(0, 4));
    // BCFG declares the motion order and the shadow joint. BCA
    // resources in the same archive can be in a different order.
    if (
      data.length >= 20 &&
      view(data).getUint16(16, true) === 100 &&
      view(data).getUint32(4, true) <= data.length
    ) {
      commands(data, (op, arg, text) => {
        if (op === 102)
          actions.push({
            name: text(0),
            start: Math.trunc(arg(1) * 4096),
            end: Math.trunc(arg(2) * 4096),
            rate: Math.trunc(arg(3) * 4096),
          });
        if (op === 113) root = text(0);
      });
    }
    if (!base && type === "BMD0") body = map.embedded(key, data, tint);
    if (type === "BCA0" || type === "BTA0" || type === "BMA0" || type === "BTP0") {
      const d = view(data),
        dict = d.getUint32(16, true) + 8;
      const table = dict + d.getUint16(dict + 6, true);
      const p = table + d.getUint16(table + 2, true);
      const name = latin1(data.subarray(p, p + 16)).split("\0")[0] ?? "";
      if (type === "BCA0") motions.set(name, firstEntry(data));
      else materials.push({ name, bytes: firstEntry(data) });
    }
  }
  if (!body) throw Error("Missing field model");
  const clips = new Map<string, FieldClip[]>();
  for (const { name, bytes } of materials) {
    const group = clips.get(name) ?? [];
    group.push(fieldClip(body, bytes, map.textureFor(body)));
    clips.set(name, group);
  }
  return { body, motions, actions, clips, slot: attachments(body).get(root), base };
}

export class FieldModels {
  private models = new Map<string, ReturnType<typeof readModel>>();
  private previous = this.models;
  private monsters?: ReturnType<typeof speciesNames>;
  private enemy?: ReturnType<typeof namedArchive>;
  constructor(
    private rom: Rom,
    private map: FieldTextures,
  ) {}
  // Repack only the models requested for this picture. Keep the decoded body
  // and pattern clips together while their absolute addresses still match.
  begin(map: FieldTextures) {
    this.previous = this.models;
    this.models = new Map();
    this.map = map;
  }
  private cached(key: string, base?: Uint8Array) {
    const model = this.models.get(key) ?? this.previous.get(key);
    if (!model || model.base !== base) return;
    if (!base && !this.map.reuse(model.body)) return;
    this.models.set(key, model);
    return model;
  }
  gathering(icons: ReturnType<typeof unfold>) {
    const model = this.cached("glint") ?? readModel(this.map, "glint", icons[11]?.() ?? []);
    this.models.set("glint", model);
    return model;
  }
  private waves?: Uint8Array[][];
  wake() {
    if (!this.waves) {
      // The GP1 contains the attached water and the detached trail.
      // Each nested character starts with its own motion configuration.
      const groups: Uint8Array[][] = [];
      for (const open of unfold(this.rom.file("data/effect/ev99_ship.gp1"))) {
        for (const data of open()) {
          if (data.length >= 20 && view(data).getUint16(16, true) === 100) groups.push([]);
          groups.at(-1)?.push(data);
        }
      }
      this.waves = groups;
    }
    return this.waves.map((group, i) => {
      const key = `wave/${i}`;
      const model = this.cached(key) ?? readModel(this.map, key, group);
      this.models.set(key, model);
      return model;
    });
  }
  monster(id: number) {
    this.monsters ??= speciesNames(this.rom);
    const species = this.monsters.get(id);
    if (!species) return;
    const { name, shadow } = species;
    const model = this.enemyModel(name, true);
    if (model) return { ...model, shadow };
  }
  enemyModel(name: string, field = false) {
    // NPCs use the regular archive even when the roaming version exists.
    const key = field ? `${name}_f` : name;
    const cached = this.cached(key);
    if (cached) return cached;
    this.enemy ??= namedArchive(this.rom.file("data/pack_lv5/enemy.gp2"));
    const file = this.enemy(`${key}.mon`) ?? this.enemy(`${name}.mon`);
    if (!file) return;
    const model = readModel(this.map, key, file);
    this.models.set(key, model);
    return model;
  }
  scene({ path, archives }: SceneModel, base?: Uint8Array, tint = 0) {
    if (!path && !base) return;
    const files = [...(path ? [path] : []), ...(archives ?? [])];
    const key = `scene/${tint}/${files.join("/")}`;
    const cached = this.cached(key, base);
    if (cached) return cached;
    const parts: Uint8Array[] = [];
    for (const file of files) {
      const name = `data/${file}`;
      let bytes = this.rom.paths.has(name) ? this.rom.file(name) : undefined;
      if (!bytes && file.startsWith("enemy/")) {
        this.enemy ??= namedArchive(this.rom.file("data/pack_lv5/enemy.gp2"));
        bytes = this.enemy(file.slice(6));
      }
      if (bytes) for (const open of unfold(bytes)) parts.push(...open());
    }
    if (!base && !parts.some((b) => latin1(b.subarray(0, 4)) === "BMD0")) return;
    const model = readModel(this.map, path ? `${path}/${tint}` : key, parts, tint, base);
    this.models.set(key, model);
    return model;
  }
  // A borrowed resident uses the same lookup as npc(), with the scene's
  // extra motion archives layered over its regular (not roaming) model.
  npcPath(name: string) {
    const path = `chara_sub/${name}.chr`;
    return this.rom.paths.has(`data/${path}`) ? path : `enemy/${name}.mon`;
  }
  npc(name: string, tint = 0, motionSet?: string) {
    const base = this.object(name, tint) ?? this.enemyModel(name);
    if (!motionSet || !base) return base;
    const key = `${name}/${tint}/${motionSet}`;
    const cached = this.cached(key, base.body);
    if (cached) return cached;
    const file = this.rom.file(`data/event_lv5/${motionSet}.chr`);
    const model = readModel(this.map, key, file, tint, base.body);
    this.models.set(key, model);
    return model;
  }
  object(name: string, tint = 0) {
    const key = tint ? `${name}/${tint}` : name;
    const cached = this.cached(key);
    if (cached) return cached;
    const path = `data/chara_sub/${name}.chr`;
    if (!this.rom.paths.has(path)) return;
    const model = readModel(this.map, key, this.rom.file(path), tint);
    this.models.set(key, model);
    return model;
  }
}

// Spawn order includes offscreen spots. Replay only presentation randomness,
// independently of the field generator and the contents of a pickup.
export function* gatheringTimes(
  { spots, updates, irregular }: NonNullable<Field["place"]["gathering"]>,
  model: ReturnType<typeof readModel>,
  seed: number,
) {
  const action = model.actions[0];
  if (!action || action.end <= action.start) return;
  const { start, end, rate } = action;
  const step = (ms: number) => mul(Math.trunc(Math.fround(ms / Math.fround(16.666666)) * Q), rate);
  const usual = step(33);
  const period = Math.floor((end - start) / usual) + 1;
  const durations = [...irregular, [updates, 0] as const];
  let next = 0;
  for (const point of spots) {
    while (next <= point.order) {
      seed = (Math.imul(seed, 0x41c64e6d) + 0x3039) | 0;
      next++;
    }
    let time = start + (((seed >>> 16) & 32767) % (end - start));
    // Crossing the end discards the overshoot, even on a long update.
    // Skip complete ordinary cycles after the first reset.
    let at = 0;
    for (const [index, ms] of durations) {
      const remaining = Math.floor((end - time) / usual) + 1;
      const count = index - at;
      time = count < remaining ? time + count * usual : start + ((count - remaining) % period) * usual;
      time += step(ms);
      if (time > end) time = start;
      at = index + 1;
    }
    yield { point, time };
  }
}
