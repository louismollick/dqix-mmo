import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { type Pose, STEP, step, terrain } from "@dqix/rom/walk";
import { Console, loadProgram } from "./console.ts";
import { shownBy } from "./picture.ts";
import { walking } from "./walk.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "replay six movement updates from the picture on town and field routes",
  () => {
    const program = loadProgram(DQIX_ROM);
    for (const save of ["t0", "f0"]) {
      const c = new Console(program, {
        save: readFileSync(join(DQIX_PARTY_SAVES, `${save}.sav`)),
        bootTime: 1760000000,
        language: 1,
      });
      for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
      for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
      const start = c.state();
      const picture = () => {
        const { scene, drawing } = shownBy(c, 1);
        if (!scene.hero) return;
        return walking(c, scene.map, 0, drawing);
      };
      const initial = picture();
      if (!initial) throw Error("Missing field pose");
      const map = shownBy(c, 1).scene.map;
      const geom = terrain(program.rom, map, initial.pieces);
      let contacts = 0,
        stops = 0;
      for (const direction of [16, 32, 64, 128, 0]) {
        c.restore(start);
        const errors: number[] = [];
        for (let i = 0; i < 12; i++) {
          const a = picture();
          if (!a || shownBy(c, 1).scene.map !== map) break;
          const [x, y, z, yaw, target, speed, moving] = a.pose;
          let pose: Pose = { x, y, z, yaw, target, speed, moving: !!moving };
          const actors = a.blockers.map(([x, y, z, radius]) => ({ x, y, z, radius }));
          if (actors.length) {
            contacts++;
            expect(walking(c, map, 0, new Uint32Array())?.blockers).toEqual([]);
          }
          for (let j = 0; j < 6; j++) {
            const buttons = direction || ((i * 6 + j) % 10 < 5 ? 16 : 32);
            pose = step(pose, buttons, geom, actors);
            c.frame({ buttons });
            expect(c.fieldStep).toBeFalse();
            c.frame({ buttons });
            expect(c.fieldStep).toBeTrue();
            if (!c.game.party_field_ready()) break;
          }
          if (pose.stopped) stops++;
          const b = picture();
          if (!b || pose.stopped || shownBy(c, 1).scene.map !== map) break;
          if (direction === 16 && x === b.pose[0] && z === b.pose[2])
            expect([pose.x, pose.z]).toEqual([x, z]);
          errors.push(Math.hypot(pose.x - b.pose[0], pose.z - b.pose[2]) / STEP);
        }
        expect(errors.length).toBeGreaterThan(2);
        expect(Math.max(...errors)).toBeLessThan(0.5);
      }
      if (save === "t0") {
        expect(contacts).toBeGreaterThan(0);
        expect(stops).toBeGreaterThan(0);
      }
    }
  },
);
