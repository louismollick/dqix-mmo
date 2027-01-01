import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { isDeepStrictEqual } from "node:util";
import { Rom } from "@dqix/rom/rom";
import type { Field, FieldActor } from "@dqix/wire/facts";
import type { SceneActor } from "@dqix/wire/scene-actor";
import { FieldTextures, mapDirectory } from "./field-map.ts";
import { FieldModels } from "./field-model.ts";
import { FieldView } from "./field-view.ts";
import { sceneModels } from "./scene-model.ts";

const path = process.env.DQIX_ROM;

function cartridge() {
  if (!path) throw Error("Missing ROM");
  const bytes = readFileSync(path);
  return new Rom((at, length) => bytes.subarray(at, at + length));
}

function location(id: number, map: string): Field {
  return {
    tick: 0,
    steering: 0,
    menu: false,
    place: {
      id,
      map,
      minimap: map.slice(0, 3),
      sky: false,
      shadowAlpha: 0,
      time: 0,
      elapsed: 0,
      props: [],
      chests: [],
    },
    leader: "leader",
    actors: [leader],
  };
}

test.skipIf(!path)("a field accepts the archive and table spellings of its own map", () => {
  const rom = cartridge();
  const view = new FieldView(rom);
  const render = (id: number, map: string) => view.render(location(id, map));

  const places = [...mapDirectory(rom)];
  let checked = 0;
  for (const file of rom.paths.keys()) {
    const source = /^data\/map\/(.{6})\.ambl$/.exec(file)?.[1];
    if (!source || source === source.toUpperCase()) continue;
    const match = places.find(([, zone]) => zone.map === source.toUpperCase());
    if (!match) throw Error("Missing map directory entry");
    const [id, zone] = match;
    expect(zone.source).toBe(source);
    const field = render(id, source);
    expect(field.drawing.length).toBeGreaterThan(0);
    expect(field.minimap).toBeDefined();
    expect(render(id, zone.map).drawing.length).toBeGreaterThan(0);
    expect(() => render(id, `${source}x`)).toThrow("Unknown field location");
    expect(() => render(-1, source)).toThrow("Unknown field location");
    checked++;
  }
  // An environment alias can share art with a different map.
  const alias = places.find(([, zone]) => zone.map.slice(0, 6).toLowerCase() !== zone.source.toLowerCase());
  if (!alias) throw Error("Missing map alias");
  expect(() => render(alias[0], alias[1].source)).toThrow("Unknown field location");
  expect(checked).toBeGreaterThan(0);
});

const leader: FieldActor = {
  id: "leader",
  x: 0,
  y: 0,
  z: 0,
  yaw: 0,
  height: 4096,
  activity: { kind: "idle", start: 0, speed: 0 },
  body: { kind: "object", model: 0 },
};

function exampleField(rom: Rom) {
  const place = [...mapDirectory(rom)].find(
    ([, zone]) =>
      rom.paths.has(`data/map/${zone.source}.amdj`) && rom.paths.has(`data/map/${zone.source}.ambl`),
  );
  if (!place) throw Error("Missing field archive");
  return location(place[0], place[1].map);
}

test.skipIf(!path)("only the walking follower's own hidden role removes it from the field", () => {
  const rom = cartridge();
  const field = exampleField(rom);
  const view = new FieldView(rom);
  const body = { kind: "npc", style: "s203", scale: 266 } as const;
  field.actors.push({ ...leader, id: "follower", body }, { ...leader, id: "npc/0", body });
  const scene = (kind: number, object: number, hidden: boolean) => ({
    tick: 1,
    actors: {
      7: {
        kind,
        object,
        hidden,
        npc: null,
        radius: 0,
        alpha: 31,
        position: [0, 0, 0],
        rotation: [0, 0, 0],
        scale: [4096, 4096, 4096],
      },
    },
  });
  const render = (stage?: ReturnType<typeof scene>, renderer = view) =>
    renderer.render(field, undefined, undefined, stage).roots;
  const hidden = scene(10, 0xce, true);
  expect(render(scene(10, 0xce, false)).has("follower")).toBeTrue();
  expect(render(scene(10, 1, true)).has("follower")).toBeTrue();
  expect(render(scene(2, 0xce, true)).has("follower")).toBeTrue();
  const during = render(hidden);
  expect(during.has("npc/0")).toBeTrue();
  expect(during.has("follower")).toBeFalse();
  expect(render().has("follower")).toBeTrue();
  const reconnected = new FieldView(rom);
  expect(render(hidden, reconnected).has("follower")).toBeFalse();
  expect(render(undefined, reconnected).has("follower")).toBeTrue();
});

test.skipIf(!path)(
  "a scene borrows the resident's regular model even when it lives in the enemy archive",
  () => {
    const rom = cartridge();
    const textures = new FieldTextures(0, 0);
    new FieldModels(rom, textures).monster(1);
    const enemy = textures.models.keys().next().value?.replace(/_f$/, "");
    if (!enemy) throw Error("Missing monster");
    const actor = {
      kind: 4,
      object: 163,
      resident: 2,
      npc: null,
      radius: 0,
      alpha: 31,
      position: [1, 2, 3],
      rotation: [0, 0, 0],
      scale: [4096, 4096, 4096],
    };
    const borrow = (style: string, hidden = false) => {
      const models = new FieldModels(rom, new FieldTextures(0, 0));
      return sceneModels({ tick: 3, actors: { 7: { ...actor, hidden } } }, models, [
        { ...leader, id: "npc/2", body: { kind: "npc", style, scale: 266 } },
      ]);
    };
    for (const style of [enemy, "s203"]) {
      const resident = new FieldModels(rom, new FieldTextures(0, 0)).npc(style);
      expect(resident).toBeDefined();
      const cast = borrow(style);
      expect(cast).toHaveLength(1);
      expect(cast[0]?.model.body).toEqual(resident?.body);
      expect(borrow(style, true)).toHaveLength(0);
    }
    expect(borrow("missing")).toHaveLength(0);

    // The borrowed model draws once, with its resident contact shadow.
    const field = exampleField(rom);
    field.actors.push({ ...leader, id: "npc/2", body: { kind: "npc", style: enemy, scale: 266 } });
    const view = new FieldView(rom);
    const masked = (role: SceneActor) =>
      view.render(field, undefined, undefined, {
        tick: 3,
        hideZone: true,
        hideResidents: true,
        actors: { 7: role },
      });
    expect(masked(actor).models.size).toBe(2);
    expect(masked({ ...actor, hidden: true }).models.size).toBe(0);
    expect(masked({ ...actor, kind: 5, npc: 7 }).models.size).toBe(0);
  },
);

test.skipIf(!path)("scene textures follow the current cast without changing previous pictures", () => {
  const rom = cartridge();
  const field = exampleField(rom);
  const render = (view: FieldView, cast: number[], tint = 0) =>
    view.render(field, undefined, undefined, {
      tick: 1,
      hideZone: true,
      models: { 1: { path: "chara_sub/s203.chr" }, 2: { path: "chara_sub/s204.chr" } },
      actors: cast.map((object, i) => ({
        object,
        tint: i * tint,
        kind: 1,
        npc: null,
        radius: 0,
        alpha: 31,
        position: [4096 * i, 0, 0],
        rotation: [0, 0, 0],
        scale: [4096, 4096, 4096],
      })),
    });
  const view = new FieldView(rom);
  const picture = ({ drawing, textures, models }: ReturnType<typeof render>) => ({
    drawing,
    textures,
    models,
  });
  const cold = (cast: number[]) => picture(render(new FieldView(rom), cast));
  const first = render(view, [1]);
  expect(first.models.size).toBe(1);
  const same = render(view, [1, 1]);
  expect(same.textures).toBe(first.textures);
  expect(same.models.size).toBe(2);
  expect(same.models.values().next().value?.resources.get(1)).toBe(
    first.models.values().next().value?.resources.get(1),
  );
  for (const cast of [[1, 2], [2], [2, 1], [], [1]]) {
    const current = render(view, cast);
    expect(current.models.size).toBe(cast.length);
    expect(isDeepStrictEqual(picture(current), cold(cast))).toBeTrue();
  }

  // Distinct palettes require distinct bindings even when the mesh is shared.
  expect(render(view, [1, 1], 1).textures.length).toBeGreaterThan(same.textures.length);
  const crowded = Array.from({ length: 256 }, () => 1);
  expect(() => render(view, crowded, 1)).toThrow("Field texture memory exhausted");
  expect(isDeepStrictEqual(picture(render(view, [1])), cold([1]))).toBeTrue();
  expect(isDeepStrictEqual(picture(first), cold([1]))).toBeTrue();
});

function exampleSprite(rom: Rom) {
  const file = [...rom.paths.keys()].find((name) => /^data\/ani\/n\w{4}\.spr$/.test(name));
  if (!file) throw Error("Missing NPC sprite");
  return file;
}

test.skipIf(!path)("a scene can hide the crowd while directing a resident sprite", () => {
  const rom = cartridge();
  const field = exampleField(rom);
  const file = exampleSprite(rom);
  const body = { kind: "npc", style: file.slice(9, -4) } as const;
  field.actors.push({ ...leader, id: "npc/0", body }, { ...leader, id: "npc/1", body });
  const view = new FieldView(rom);
  const role = {
    kind: 5,
    object: 0,
    npc: 7,
    resident: 0,
    radius: 0,
    alpha: 31,
    position: [900, 0, -900],
    rotation: [0, 0, 0],
    scale: [4096, 4096, 4096],
  };
  const render = (actor: SceneActor, hideResidents = true) =>
    view.render(field, undefined, undefined, {
      tick: 1,
      hideZone: true,
      ...(hideResidents && { hideResidents: true }),
      camera: { target: { x: 0, y: 4096, z: 0 }, orbit: { x: 0, y: 0, z: 40960 } },
      actors: { 3: actor },
    });
  const count = (picture: ReturnType<typeof render>) =>
    picture.textures.filter((t) => t.name === file).length;
  const during = render(role);
  expect(during.roots.has("npc/0")).toBeTrue();
  expect(during.roots.has("npc/1")).toBeFalse();
  expect(count(during)).toBe(1);
  expect(count(render({ ...role, hidden: true }))).toBe(0);
  expect(count(render({ ...role, kind: 2 }))).toBe(0);
  const explicit = render({ ...role, sprite: file.slice(9) });
  expect(explicit.roots.has("npc/0")).toBeFalse();
  expect(count(explicit)).toBe(1);
  expect(count(render({ ...role, position: [409600, 0, 0] }))).toBe(0);
  expect(count(render(role, false))).toBe(2);
  expect(count(view.render(field))).toBe(2);
});

test.skipIf(!path)("an event sprite carries its model in the NPC pass until detached", () => {
  const rom = cartridge();
  const field = exampleField(rom);
  const file = exampleSprite(rom);
  const actor = {
    kind: 2,
    object: 160,
    npc: null,
    radius: 0,
    alpha: 31,
    position: [0, 0, 0],
    rotation: [0, 0, 0],
    scale: [4096, 4096, 4096],
  };
  const sprite = {
    ...actor,
    noShadow: true,
    kind: 3,
    object: 0,
    sprite: file.slice(9),
    attached: 160,
    position: [900, 0, -900],
  };
  const view = new FieldView(rom);
  const render = (role: SceneActor, model: SceneActor = actor, yaw = 0) =>
    view.render(field, undefined, undefined, {
      tick: 1,
      hideZone: true,
      hideResidents: true,
      camera: { target: { x: 0, y: 4096, z: 0 }, orbit: { x: yaw, y: 0, z: 40960 } },
      models: { 160: { path: "chara_sub/s203.chr" } },
      actors: { 7: role, 8: model },
    });
  const origin = (picture: ReturnType<typeof render>) => {
    const at = picture.models.keys().next().value;
    if (at === undefined) throw Error("Missing model");
    return [...picture.drawing.slice(at - 9, at - 6)].map((n) => n | 0);
  };
  const explicit = { ...sprite, kind: 2, npc: 0 };
  const carried = render(explicit);
  expect(carried.textures.some((t) => t.name === file)).toBeTrue();
  expect(carried.models.size).toBe(1);
  expect(origin(carried)).toEqual([870, 4096, -870]);
  const outside = render({ ...explicit, position: [409600, 0, 0] });
  expect(outside.textures.some((t) => t.name === file)).toBeFalse();
  const visible = render(sprite);
  expect(visible.textures.some((t) => t.name === file)).toBeTrue();
  expect(visible.models.size).toBe(1);
  expect(origin(visible)).toEqual([870, 4096, -870]);
  const pixels = (picture: ReturnType<typeof render>) =>
    picture.textures.find((t) => t.name.startsWith(`${file}/`))?.bytes;
  const turned = { ...sprite, rotation: [0, 0x3200, 0] };
  expect(pixels(render(turned))).not.toBe(pixels(visible));
  expect(pixels(render(turned, actor, 0x3200))).toBe(pixels(visible));
  expect(render({ ...sprite, alpha: 0 }).models.size).toBe(0);
  expect(render(sprite, { ...actor, alpha: 0 }).models.size).toBe(0);
  expect(render({ ...sprite, hidden: true }).models.size).toBe(0);
  expect(render(sprite, { ...actor, hidden: true }).models.size).toBe(0);
  const detached: SceneActor = { ...sprite };
  delete detached.attached;
  expect(origin(render(detached))).toEqual(actor.position);
  expect(view.render(field).textures.some((t) => t.name === file)).toBeFalse();
});
