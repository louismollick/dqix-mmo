import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { signed, step, stickYaw, terrain } from "@dqix/rom/walk";
import { stickButtons } from "@dqix/wire/messages";
import { walking } from "../test/native-walk.ts";
import { Console, loadProgram } from "./console.ts";
import { shownBy } from "./picture.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "stick replay matches a full circle, stopping, wall slides, NPC pushes and both camera buttons",
  () => {
    const program = loadProgram(DQIX_ROM);
    for (const save of ["f0", "t0"]) {
      const c = new Console(program, {
        save: readFileSync(join(DQIX_PARTY_SAVES, `${save}.sav`)),
        bootTime: 1760000000,
        language: 1,
      });
      for (let i = 0; i < 2000 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 60 < 4 ? 1 : 0 });
      for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
      if (!c.fieldStep) c.frame({ buttons: 0 });
      const start = c.state();
      const picture = () => {
        const { scene, drawing } = shownBy(c, 1);
        const walk = walking(c, scene.map, 0, drawing);
        if (!walk) throw Error("Missing field pose");
        return walk;
      };
      const ground = terrain(program.rom, shownBy(c, 1).scene.map, picture().pieces);
      function move(angle?: number, shoulder = 0) {
        const before = picture();
        const [x, y, z, yaw, target, speed, moving] = before.pose;
        const prior = { x, y, z, yaw, target, speed, moving: !!moving };
        const buttons = angle === undefined ? 0 : stickButtons(angle) | shoulder;
        c.frame({ buttons, angle });
        c.frame({ buttons, angle });
        const after = picture();
        // L and R move the camera before the game samples the direction.
        const next = step(prior, buttons, ground, before.blockers, after.camera, angle);
        expect(after.pose.slice(0, 7)).toEqual([
          next.x,
          next.y,
          next.z,
          next.yaw,
          next.target,
          next.speed,
          Number(next.moving),
        ]);
        const clear = step(prior, buttons, ground, [], after.camera, angle);
        return { next, pushed: clear.x !== next.x || clear.z !== next.z, camera: after.camera };
      }
      if (save === "f0") {
        for (let i = 0; i < 128; i++) {
          const angle = (96 + i) % 128;
          const { next } = move(angle);
          expect(next.target).toBe(stickYaw(angle));
          if (i >= 6) expect(next.speed).toBe(393);
        }
        for (let i = 0; i < 8; i++) move();
        expect(picture().pose[5]).toBe(0);
        continue;
      }
      for (const shoulder of [256, 512]) {
        c.restore(start);
        for (let i = 0; i < 20; i++) {
          const { next, camera } = move(61, shoulder);
          expect(signed(next.target - camera - stickYaw(61))).toBe(0);
          expect(Math.sign(signed(camera))).toBe(shoulder === 256 ? -1 : 1);
        }
      }
      c.restore(start);
      let pushes = 0;
      for (let i = 0; i < 78; i++) if (move(63).pushed) pushes++;
      expect(pushes).toBeGreaterThan(0);
      c.restore(start);
      for (let i = 0; i < 70; i++) move(30);
      c.restore(start);
      // Approach the door off-axis and continue through the transition.
      for (let i = 0; i < 145; i++) {
        const angle = i >= 48 && i < 93 ? 31 : 63;
        const input = { buttons: stickButtons(angle), angle };
        c.frame(input);
        c.frame(input);
      }
      expect(shownBy(c, 1).scene.place).toBe(103);
    }
  },
);
