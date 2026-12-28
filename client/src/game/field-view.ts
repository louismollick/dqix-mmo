import { mul, normalize, type Point, Q } from "@dqix/rom/contact";
import { type Rom, view } from "@dqix/rom/rom";
import { MODEL_CONFIG, NPC_PIECE } from "@dqix/wire/commands";
import type { Field, FieldActor } from "@dqix/wire/field";
import { PALETTES } from "@dqix/wire/ghost";
import { MODEL } from "@dqix/wire/model";
import type { ModelDraw } from "@dqix/wire/model/drawing";
import type { DisplayGhost } from "@dqix/wire/stream";
import type { Memory } from "../render/memory.ts";
import { Appearances, type Rig } from "./appearance.ts";
import { daylight, FieldMap, mapDirectory, placeNames } from "./field-map.ts";
import { fieldSprite } from "./field-sprite.ts";

function turn(yaw: number) {
  const angle = (((Math.trunc((yaw << 16) / 0x6488) & 65535) >> 4) * Math.PI) / 2048;
  return { c: Math.round(Math.cos(angle) * Q), s: Math.round(Math.sin(angle) * Q) };
}
const dot = (a: Point, b: Point) => Math.round((a.x * b.x + a.y * b.y + a.z * b.z) / Q);
function camera(leader: FieldActor, steering: number, orbit: number) {
  const height = orbit === 0 ? 0x7999 : orbit === 1 ? 0x6000 : orbit === 2 ? 0x8b33 : 0xc666;
  const distance = orbit === 0 ? 0xe000 : orbit === 1 ? 0xb000 : 0xe666;
  const radius = Math.round(Math.sqrt((mul(distance, distance) - mul(height, height)) * Q));
  const { s, c } = turn(steering);
  const dx = mul(s, radius),
    dz = mul(c, radius);
  const eye = { x: leader.x + dx, y: leader.y + height + (leader.height >> 1), z: leader.z + dz };
  const front = normalize(dx, height, dz),
    right = normalize(front.z, 0, -front.x);
  const up = {
    x: mul(front.y, right.z),
    y: mul(front.z, right.x) - mul(front.x, right.z),
    z: -mul(front.y, right.x),
  };
  const config = [
    MODEL_CONFIG,
    11584,
    0,
    0,
    0,
    0,
    15444,
    0,
    0,
    0,
    0,
    -4117,
    -4096,
    0,
    0,
    -8213,
    0,
    right.x,
    up.x,
    front.x,
    right.y,
    up.y,
    front.y,
    right.z,
    up.z,
    front.z,
    -dot(right, eye),
    -dot(up, eye),
    -dot(front, eye),
    0x2d8b62d8,
    0x40000200,
    0x800001ff,
    0xc0080000,
    0x7fff,
    0x4000001f,
    0x800003e0,
    0xc0007c00,
    0xbfff0000,
  ];
  return { config, right, up, front, eye };
}

const unit = { x: Q, y: Q, z: Q };

export class FieldView {
  readonly #places;
  readonly #names;
  readonly #weapons;
  readonly #looks;
  readonly #sprites = new Map<string, ReturnType<typeof fieldSprite>>();
  readonly #rigs = new Map<string, Rig>();
  #map?: FieldMap;
  #name = "";
  constructor(
    private rom: Rom,
    language = 1,
  ) {
    this.#names = placeNames(rom, language);
    this.#places = mapDirectory(rom);
    this.#weapons = view(rom.file("data/bin/wpnpos.bin"));
    this.#looks = new Appearances(rom, true);
  }
  render(
    field: Field,
    memory?: Memory,
    previous?: Field,
  ): DisplayGhost & { roots: Map<string, number>; hero: [number, number]; name: string } {
    const { actors, place, steering, tick } = field;
    const leader = actors.find((a) => a.id === field.leader);
    if (!leader) throw Error("Missing field leader");
    const zone = this.#places.get(place.id);
    if (!zone || zone.map !== place.map) throw Error("Unknown field location");
    const { floor } = place;
    const source = floor
      ? `Z0${floor.environment}M01`
      : this.rom.paths.has(`data/map/${zone.map}.amdj`)
        ? zone.map
        : zone.environment.slice(0, -2);
    const name = source + daylight(place.time);
    if (!this.#map || this.#name !== name) {
      this.#map = new FieldMap(this.rom, source, floor ? `${source}00` : zone.environment, place.time);
      this.#name = name;
      this.#rigs.clear();
      this.#sprites.clear();
    }
    const map = this.#map;
    // The follow camera samples the leader before the step that moved
    // the party. Never carry the previous view through a warp or a gap.
    const last =
      previous?.place.id === place.id && previous.tick + 1 === tick && previous.leader === leader.id
        ? previous.actors.find((a) => a.id === leader.id)
        : undefined;
    const focus =
      last && Math.hypot(last.x - leader.x, last.y - leader.y, last.z - leader.z) < Q ? last : leader;
    const { config, right, up, front } = camera(focus, steering, zone.orbit);
    const lighting = map.light?.at?.(place.time);
    if (memory) {
      memory.write(0x04000304, Uint8Array.of(2, 0x82));
      memory.main.registers.words[0] = 0x10108;
      memory.tables.halves[0x12] = 0x7fff;
      memory.tables.words[8] = 0x100000 | (lighting?.background ?? map.light?.background ?? 0);
      memory.tables.halves.fill(lighting?.edge ?? map.light?.edge ?? 0, 0, 8);
      const fog = lighting?.fog;
      memory.main.registers.halves[0x30] = 0x3039;
      if (fog?.[1]) {
        memory.main.registers.halves[0x30] |= 0x80 | ((fog[3] ?? 0) << 6) | ((fog[4] ?? 0) << 8);
        memory.tables.words[10] = (fog[2] ?? 0) | ((fog[14] ?? 0) << 16);
        memory.tables.halves[22] = fog[5] ?? 0;
        memory.tables.words.set(fog.slice(6, 14), 12);
      }
    }
    if (lighting) {
      config[29] = lighting.primary.direction;
      config[30] = lighting.secondary.direction | 0x40000000;
      config[33] = lighting.primary.colour;
      config[34] = lighting.secondary.colour | 0x40000000;
    }
    const words: number[] = [],
      models = new Map<number, ModelDraw>(),
      roots = new Map<string, number>();
    const textures = map.textures.slice();
    let image = map.image,
      palette = map.palette;
    const root = (p: Point, yaw: number, scale = unit) => {
      const { c, s } = turn(yaw);
      words.push(
        ...config,
        0xc19,
        c,
        0,
        -s,
        0,
        Q,
        0,
        s,
        0,
        c,
        p.x,
        p.y,
        p.z,
        0x31b,
        scale.x,
        scale.y,
        scale.z,
      );
    };
    let id = 0;
    function draw(data: Uint8Array | undefined, flags: number, hook: number, motion?: Uint8Array, time = 0) {
      if (!data) return;
      const at = words.length,
        resources = new Map([[1, data]]);
      if (motion) resources.set(2, motion);
      words.push(MODEL | 256, ++id);
      models.set(at, {
        resources,
        record: {
          model: 1,
          flags,
          hook,
          refresh: true,
          single: undefined,
          upright: [right.y, up.y, front.y],
          joints: {
            model: 1,
            clips: motion
              ? [
                  {
                    handle: 2,
                    time,
                    weight: Q,
                    texture: 0,
                    tracks: Uint16Array.from({ length: motion[6] ?? 0 }, (_, i) => 256 + i),
                  },
                ]
              : [],
          },
          materials: { model: 1, diffuse: 0x7fff, specular: 0x4210c210, polygon: 0x1f008f, clips: [] },
          end: at + 2,
        },
      });
    }
    if (floor) {
      for (const stair of floor.stairs) {
        root(stair, stair.yaw);
        draw(map.models.get(`${stair.group}/0`), 0, 8);
      }
      for (const tile of floor.cells) {
        root({ x: (tile.index & 15) * 0x8000, y: 0, z: (tile.index >> 4) * 0x8000 }, tile.yaw);
        draw(map.models.get(`${tile.group}/0`), 0, 8);
      }
    }
    for (const prop of place.props) {
      const data = map.models.get(`${prop.group}/${prop.entry}`);
      if (!data) continue;
      root(prop, prop.yaw, prop.scale);
      words.push(0x113, 0);
      draw(data, 0, 8);
    }
    const add = (start: number, bytes: Uint8Array, name: string) =>
      textures.push({
        start,
        end: start + bytes.length,
        offset: 0,
        size: bytes.length,
        name,
        glyphs: [],
        bytes,
      });
    for (const a of actors) {
      if (a.body.kind !== "npc") continue;
      const { style } = a.body;
      const path = `data/ani/${style}.spr`;
      if (!this.rom.paths.has(path)) continue;
      let sprite = this.#sprites.get(style);
      if (!sprite) {
        sprite = fieldSprite(this.rom.file(path));
        this.#sprites.set(style, sprite);
      }
      const moving = a.activity.kind === "walk",
        pose = sprite.pose(a.yaw - steering, moving, 2 * (tick - a.activity.start));
      if (!pose) continue;
      const { width, height, pieces } = pose,
        scale = moving ? 127 : 143;
      roots.set(a.id, words.length);
      root({ ...a, y: a.y + height * scale }, 0);
      const pivot = Math.round(height * scale * (moving ? 0.75 : 0.5));
      words.push(
        0x11,
        0x31c,
        0,
        -pivot,
        0,
        0x91a,
        right.x,
        right.y,
        right.z,
        up.x,
        up.y,
        up.z,
        front.x,
        front.y,
        front.z,
        0x31c,
        0,
        pivot,
        0,
        0x31c,
        (-width * scale) >> 1,
        0,
        0,
        0x31b,
        scale,
        -scale,
        scale,
      );
      add(PALETTES + palette, sprite.palette, path);
      for (const { x, y, w, h, pixels } of pieces) {
        add(image, pixels, `${path}/${pixels.byteOffset}`);
        words.push(
          NPC_PIECE,
          (image >> 3) | (sprite.format << 26) | 0x60000000 | (w << 20) | (h << 23),
          palette >> 4,
          0x3d1f80c0,
          0x7fff,
          x | (y << 16),
          (8 << w) | ((8 << h) << 16),
          width | (height << 16),
        );
        image += pixels.length;
      }
      palette += sprite.palette.length;
      words.push(0x112, 1);
    }
    const hero: [number, number] = [0, 0];
    for (const a of actors) {
      if (!("look" in a.body)) continue;
      const { look } = a.body,
        run = a.activity.kind === "run";
      const key = JSON.stringify([look, run, image, palette]);
      let rig = this.#rigs.get(key);
      if (!rig) {
        rig = this.#looks.resolve(look, run ? "run" : "stand", image, palette);
        if (this.#rigs.size >= 32) this.#rigs.clear();
        this.#rigs.set(key, rig);
      }
      for (const t of rig.textures) {
        textures.push(t);
        if (t.start >= PALETTES) palette = (t.end - PALETTES + 31) & ~31;
        else image = t.end;
      }
      const { parts, slots, motion, width, height } = rig;
      const period = (view(motion).getUint16(4, true) - 1) * Q;
      const time = Math.round((tick - a.activity.start) * mul(7951, run ? 1638 : 409)) % period;
      const scale = {
        x: Math.trunc(width * 0.065),
        y: Math.trunc(height * 0.065),
        z: Math.trunc(width * 0.065),
      };
      if (a === leader) hero[0] = words.length;
      roots.set(a.id, words.length);
      root(a, a.yaw, scale);
      words.push(0x113, 0);
      draw(parts.torso, 1, 0, motion, time);
      const attach = (name: string) => {
        const slot = slots.get(name);
        if (slot === undefined) return false;
        words.push(0x114, slot);
        return true;
      };
      if (attach("head")) {
        const inverse = Math.round((Q * Q) / width),
          vertical = Math.round((Q * Q) / height);
        const head = height - ((height - Q) >> 1);
        words.push(0x31b, mul(inverse, head), mul(vertical, head), mul(inverse, head));
        draw(parts.face, 1, 0);
        draw(parts.hair, 1, 0);
        draw(parts.helmet, 1, 0);
        if (parts.shield && attach("arm1L")) draw(parts.shield, 1, 0);
        const category = rig.category;
        if (parts.weapon && category !== undefined && category < this.#weapons.getUint32(0, true)) {
          // Each weapon family has a resting position and an in-hand pose.
          const row = 24 + 68 * category;
          const part = this.#weapons.getInt32(row + 4, true);
          attach(part === 4 ? "arm1R" : "chest");
          const value = (i: number) => Math.trunc(Q * this.#weapons.getFloat32(row + 8 + 4 * i, true));
          const roll = turn(value(5)),
            yaw = turn(value(4)),
            pitch = turn(value(3));
          words.push(0x31c, value(0), value(1), value(2));
          if (roll.s || roll.c !== Q) words.push(0x91a, roll.c, roll.s, 0, -roll.s, roll.c, 0, 0, 0, Q);
          if (yaw.s || yaw.c !== Q) words.push(0x91a, yaw.c, 0, -yaw.s, 0, Q, 0, yaw.s, 0, yaw.c);
          if (pitch.s || pitch.c !== Q) words.push(0x91a, Q, 0, 0, 0, pitch.c, pitch.s, 0, -pitch.s, pitch.c);
          words.push(0x31b, inverse, vertical, inverse);
          draw(parts.weapon, 1, 0);
        }
      }
      if (parts.legs) {
        root(a, a.yaw, scale);
        draw(parts.legs, 0, 0, motion, time);
      }
      if (a === leader) hero[1] = words.length;
    }
    if (image > PALETTES || palette > 0x20000) throw Error("Field texture memory exhausted");
    textures.sort((a, b) => a.start - b.start);
    words.push(0x150, 1);
    return {
      drawing: Uint32Array.from(words),
      models,
      textures,
      roots,
      hero,
      name: this.#names.get(place.id) ?? "",
    };
  }
}
