import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import type { FieldActor } from "@dqix/wire/facts";
import { mapDirectory } from "./field-map.ts";
import { FieldView } from "./field-view.ts";

const path = process.env.DQIX_ROM;

test.skipIf(!path)("a field accepts the archive and table spellings of its own map", () => {
  if (!path) throw Error("Missing ROM");
  const bytes = readFileSync(path);
  const rom = new Rom((at, length) => bytes.subarray(at, at + length));
  const view = new FieldView(rom);
  const render = (id: number, map: string) =>
    view.render({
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
    });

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
