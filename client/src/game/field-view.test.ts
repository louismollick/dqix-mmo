import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { isDeepStrictEqual } from "node:util";
import { Rom } from "@dqix/rom/rom";
import type { Field, FieldActor } from "@dqix/wire/facts";
import { mapDirectory } from "./field-map.ts";
import { FieldView } from "./field-view.ts";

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
