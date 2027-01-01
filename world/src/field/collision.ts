import { add, floorContact, type Point, Q, sub } from "@dqix/rom/contact";
import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { type Piece, resolve, type Terrain } from "@dqix/rom/walk";
import { archive, commands } from "./archive.ts";
import { reduce, rotate, type Zone } from "./map.ts";

type Placement = { id: number; resource: number; parent: number; point: Point; yaw: number; mask: number };
export type Collision = {
  group: number;
  entry: number;
  hinge: number;
  point: Point;
  yaw: number;
  member: number;
  file: number | undefined;
  mask: number;
};

// FinishZoneAMDJLoad prepends model groups in archive order. Each group can
// have several instances and a mesh can be attached to a moving parent.
export function collision(rom: Rom, zone: Zone) {
  const path = `data/map/${zone.map}.amdj`;
  const paths = rom.paths.has(path) ? [path] : zone.groups.map((g) => `data/map/${g.name}.amdj`);
  const groups: Collision[][] = [];
  for (const key of paths) {
    const files = archive(rom, key),
      file = key === path ? undefined : rom.paths.get(key);
    const members = new Map(files.map((f) => [f.name, f.index]));
    for (const f of files) {
      if (!f.name.endsWith(".bmdj")) continue;
      const resources = new Map<number, number>(),
        entries: Placement[] = [];
      for (const row of commands(f.read())) {
        if (row.op === 108) {
          const name = row.text(1);
          if (name[3] !== "A") continue;
          const index = members.get(`${name.replace(/\.[^.]*$/, "")}.col2`);
          if (index !== undefined) resources.set(row.number(0), index);
        } else if (row.op === 111) {
          const count = row.args.length;
          entries.push({
            id: row.number(0),
            resource: row.number(1),
            point: row.point(2),
            parent: row.number(5),
            yaw: count > 7 ? row.fixed(count > 10 ? 11 : 8) : 0,
            mask: count > 13 ? (row.number(13) ^ 48) & 255 : 15,
          });
        }
      }
      const pieces: Omit<Collision, "group">[] = [];
      for (const e of entries) {
        const member = resources.get(e.resource);
        if (member === undefined) continue;
        let point = e.point,
          yaw = e.yaw,
          mask = e.mask,
          entry = e.id,
          parent = e.parent;
        for (let i = 0; parent >= 0; i++) {
          if (i >= entries.length) throw Error("Circular map placement");
          const p = entries.find((x) => x.id === parent);
          if (!p) break;
          point = add(p.point, rotate(point, p.yaw));
          yaw += p.yaw;
          mask = (mask & p.mask & 15) | ((mask | p.mask) & 16);
          entry = p.id;
          parent = p.parent;
        }
        // Visibility follows the root, but a door moves just the collision
        // attached to its own placement. Both leaves can share a root.
        const hinge = e.parent < 0 ? e.id : e.parent;
        pieces.push({ entry, hinge, member, point, yaw: reduce(yaw), mask, file });
      }
      for (const group of zone.groups)
        if (f.name.includes(group.name)) groups.unshift(pieces.map((p) => ({ ...p, group: group.id })));
    }
  }
  return groups.flat();
}

export function pieces(meshes: Collision[], phase: number): Piece[] {
  return meshes.map(({ point: { x, y, z }, yaw, mask, member, file }) => {
    const flags = mask & 16 || !(mask & (1 << phase)) ? 4 : 0;
    const piece: Piece = [member, 0, x, y, z, yaw, flags];
    if (file !== undefined) piece.push(file);
    return piece;
  });
}

// A floor well below the leader only causes a fall if the eight surrounding
// probes find no ledge. Prediction stops at this boundary without the probes.
export function ledges(rom: Rom, modules = readProgram(rom)) {
  const field = modules.find((m) => m.name === "ov017");
  if (!field) throw Error("Missing field overlay");
  const data = view(field.bytes),
    start = 0x021d62d8 - field.base;
  return Array.from({ length: 8 }, (_, i) => ({
    x: data.getInt32(start + i * 4, true),
    z: data.getInt32(start + 32 + i * 4, true),
  }));
}

// Zone placement snaps to the floor and resolves walls without a
// preceding stride to discard small pushes (0219e384, 021c4854).
export function placeLeader(geom: Terrain, point: Point, yaw: number) {
  const hit = resolve({ ...geom, snapToGround: true }, point, [], null, yaw, undefined);
  if (!hit) return;
  const { x, y, z } = hit;
  return { x, y, z };
}

// Spawns use a shorter ray than a moving object. Each placement starts from
// the previous one's hit. Unlike a walking step, this query ignores rotation.
export function snap(geom: Terrain, p: Point) {
  let y = p.y;
  for (const block of geom.blocks) {
    const local = sub({ ...p, y }, block);
    const faces = block.query(local.x, local.z).filter((t) => t.n.y > Q / 2);
    const floor = floorContact(faces, local, 0, 0, Q);
    if (floor) y = floor.height;
  }
  return y;
}

// The field loader leaves these actors at their placed or saved height (021a2c14).
export function snapNpc(geom: Terrain, p: Point, flags: number) {
  return flags & 0x1800 ? p.y : snap(geom, p);
}
