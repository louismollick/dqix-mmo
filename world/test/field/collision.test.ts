import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { type Point, type Pose, resolve, STEP, step, stickYaw, terrain } from "@dqix/rom/walk";
import { collision, ledges, pieces, snap } from "../../src/field/collision.ts";
import { companion, walkCompanion } from "../../src/field/follow.ts";
import { mapList, zone } from "../../src/field/map.ts";
import { readSpecies } from "../../src/field/monsters.ts";
import { graph, readPaths } from "../../src/field/spawn.ts";
import { program, ready, state } from "../kit/reference.ts";

import { live, reference } from "./terrain.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "all map meshes at all times and single steps at spawns, exits, doors and cupboards",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      ref = reference(ready(p, readFileSync(save)), p.rom),
      list = mapList(p.rom),
      paths = readPaths(p.rom);
    const species = [...readSpecies(p.rom).values()];
    let probe = 0;
    const offsets = ledges(p.rom, p.modules);
    const result = (hit: ReturnType<typeof resolve>) => {
      if (!hit) throw Error("No contact");
      const n = hit.wallNormal;
      return [
        hit.x,
        hit.y,
        hit.z,
        ...(hit.surface ?? [0, 0]),
        hit.drop ? 81 : 0,
        ...(n ? [n.x, n.y, n.z] : []),
      ];
    };
    for (const [map, id] of list.authored) {
      const z = zone(p.rom, list, map),
        meshes = collision(p.rom, z);
      for (let phase = 3; phase >= 0; phase--)
        expect(pieces(meshes, phase), `${map} phase ${phase}`).toEqual(ref.load(map, id, phase));
      if (!meshes.length) continue;
      const geom = { ...terrain(p.rom, map, pieces(meshes, 0)), ledges: offsets };
      const points = [
        z.start.point,
        ...z.exits.map((e) => e.center),
        ...z.features
          .filter((f) => f.data.type === "door" || f.data.type === "cupboard")
          .map((f) => f.center),
      ];
      for (const pt of [...points, ...graph(paths(map)).nodes.map((n) => n.point)]) {
        expect(snap(geom, pt), `${map} ${JSON.stringify(pt)}`).toBe(ref.height(pt));
      }
      for (const point of points) {
        const previous = { ...point, yaw: 0, target: 0, moving: false, speed: 0 };
        for (const [dx, dz] of [
          [0, 0],
          [0, STEP],
          [0, -STEP],
          [STEP, 0],
          [-STEP, 0],
        ] as const) {
          const next = { x: point.x + dx, y: point.y, z: point.z + dz };
          const actual = resolve(geom, next, [], previous, 0, undefined);
          expect(result(actual), `${map} at ${JSON.stringify(next)}`).toEqual(ref.contact(previous, next));
          const monster = species[probe++ % species.length];
          if (!monster) throw Error("Missing monster");
          // Roaming monsters don't supply a fallback. Also probe the
          // same shape with a previous position to exercise corner stops.
          for (const prior of [null, previous]) {
            const hit = resolve(geom, next, [], prior, 0, undefined, next.y, true, monster.body);
            expect(
              result(hit),
              `${map} ${probe} ${JSON.stringify(monster.body)} at ${JSON.stringify(next)}`,
            ).toEqual(ref.contact(prior, next, monster.body));
          }
        }
      }
    }
  },
  30000,
);

type Route = Point & { frame: number; id: number; stick: number; inputs: number[] };

const party = process.env.DQIX_PARTY_SAVES;
test.skipIf(!party || !process.env.DQIX_ROM)(
  "continuous terrain walks from both recordings match MoveFieldPartyMember every update",
  () => {
    if (!party) throw Error("Missing field save");
    const p = program(),
      c = ready(p, readFileSync(join(party, "p1.sav"))),
      g = c.game as typeof c.game & {
        g_keyManager: WebAssembly.Global<"i32">;
        ResetFollowTrail_02039d24(member: number): void;
        MoveFieldPartyMember_ov017_0218e210(index: number, collision: number): void;
      };
    for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
    if (!c.fieldStep) c.frame({ buttons: 0 });
    const ref = reference(c, p.rom),
      list = mapList(p.rom),
      offsets = ledges(p.rom, p.modules);
    const { view: v, memory: m } = c,
      w = (at: number) => v.getInt32(at, true),
      h = (at: number) => v.getInt16(at, true),
      set = (at: number, n: number) => v.setInt32(at, n, true);
    const leader = w(state + 8 + 4 * w(state + 0x3ac)),
      resources = w(state),
      follower = w(state + 20),
      clean = m.slice(leader, leader + 0x300),
      other = m.slice(follower, follower + 0x300);
    expect(m[follower + 0x1c8]).toBe(h(leader + 4));
    // Compare the movement phase in isolation. No NPCs, pots, chests or prompt
    // phase on either side. Directions from the two movies are already world-relative.
    m[live + 0x476] = 0;
    set(w(state + 0x3b0) + 112, 0);
    set(resources, w(resources) | 0x100);
    set(g.g_keyManager.value, 128);
    for (const movie of [1, 2]) {
      const file = join(homedir(), ".local/share/dqix-mmo-next/fixtures/field", `walk${movie}.json`);
      const routes: Route[] = JSON.parse(readFileSync(file, "utf8"));
      let updates = 0;
      for (const { frame, id, x, y, z, stick, inputs } of routes) {
        const map = list.maps.get(id);
        if (!map) throw Error("Missing route map");
        const meshes = pieces(collision(p.rom, zone(p.rom, list, map)), 0);
        expect(meshes).toEqual(ref.load(map, id, 0));
        const geom = { ...terrain(p.rom, map, meshes), exits: [], prompts: [], ledges: offsets };
        const yaw = stickYaw(stick);
        let pose: Pose = { x, y, z, yaw, target: yaw, moving: true, speed: STEP / 2 };
        let member = companion({ ...pose, moving: false, speed: 0 });
        for (const [object, body, position] of [
          [leader, clean, pose],
          [follower, other, member.pose],
        ] as const) {
          m.set(body, object);
          set(object + 68, x);
          set(object + 72, y);
          set(object + 76, z);
          set(object + 84, yaw);
          v.setInt16(object + 174, yaw, true);
          v.setInt16(object + 178, position.speed, true);
          m[object + 190] = m[object + 192] = Number(position.moving);
        }
        g.ResetFollowTrail_02039d24(follower);
        for (const [tick, input] of inputs.entries()) {
          set(g.gInput.value + 56, stickYaw(input) + 1);
          // Enabling control on landing is deferred until the next movement phase.
          if (m[leader + 0x253]) m[leader + 0x252] = 1;
          g.MoveFieldPartyMember_ov017_0218e210(h(leader + 4), 1);
          pose = step(pose, 128, geom, [], 0, input);
          g.MoveFieldPartyMember_ov017_0218e210(h(follower + 4), 1);
          walkCompanion(member, pose, geom, false);
          for (const [body, at] of [
            [pose, leader],
            [member.pose, follower],
          ] as const)
            expect(
              [
                body.x,
                body.y,
                body.z,
                body.yaw,
                body.target,
                body.speed,
                Number(body.moving),
                body.fall ?? 0,
              ],
              `${map} movie ${movie} from ${frame} + ${tick} object ${h(at + 4)}`,
            ).toEqual([
              w(at + 68),
              w(at + 72),
              w(at + 76),
              w(at + 84),
              h(at + 174),
              h(at + 178),
              v.getUint8(at + 190),
              h(at + 172),
            ]);
          if (tick % 67 === 0) member = JSON.parse(JSON.stringify(member));
          updates++;
        }
      }
      expect(updates).toBe(movie === 1 ? 106194 : 107785);
    }
  },
  60000,
);
