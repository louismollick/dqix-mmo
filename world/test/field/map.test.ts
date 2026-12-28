import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { add, type Point, sub } from "@dqix/rom/contact";
import { archive } from "../../src/field/archive.ts";
import { doorPrompt, openDoor } from "../../src/field/doors.ts";
import {
  approach,
  beginClimb,
  climb,
  climbOver,
  ladder,
  ladderClips,
  mount,
  resumeClimb,
  stepClimb,
  walkOff,
} from "../../src/field/ladder.ts";
import { contains, type Exit, type Feature, mapList, reduce, rotate, zone } from "../../src/field/map.ts";
import { furniture } from "../../src/field/prompts.ts";
import { program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
const heap = 0x800000,
  context = heap + 0x100,
  point = heap + 0x200,
  script = heap + 0x10000;
const xyz = (p: Point) => [p.x, p.y, p.z];
function exitBytes(e: Exit) {
  const a = e.destination;
  return new Int32Array([
    e.kind,
    ...xyz(add(e.center, e.half)),
    ...xyz(sub(e.center, e.half)),
    a.map,
    ...xyz(a.point),
    ...a.companions.flatMap(xyz),
    (e.angle << 16) | (a.yaw & 65535),
    e.maxDistanceSq,
    ...xyz(e.center),
    a.entry,
    a.option,
    e.option,
  ]);
}
function featureBytes(f: Feature) {
  const d = f.data,
    words = new Int32Array(28),
    v = new DataView(words.buffer);
  const h = (at: number, n: number) => v.setInt16(at, n, true);
  words.set([0, f.kind, ...xyz(f.center), ...xyz(f.size), 0, f.maxDistanceSq]);
  h(32, f.facing);
  h(34, f.angle);
  if (d.type === "marker") {
    h(0, d.id);
    words[11] = +d.alternate;
  }
  if (d.type === "trigger") v.setUint8(44, d.id);
  if (d.type === "cupboard") {
    h(0, d.id);
    h(44, d.group);
    h(46, d.entry);
  }
  if (d.type === "mooring") {
    h(44, d.id);
    h(46, d.yaw);
    words.set([...xyz(d.point), d.distance], 12);
    if (d.landing) {
      words.set(xyz(d.landing.point), 16);
      h(76, d.landing.yaw);
    }
  }
  if (d.type === "door" || d.type === "ladder") {
    const ladder = d.type === "ladder";
    if (ladder) {
      h(44, d.group);
      h(46, d.entry);
      v.setUint8(48, d.direction);
      v.setUint8(49, d.flags);
      h(108, d.facing);
      h(110, d.option);
    } else {
      v.setUint8(44, d.group);
      v.setUint8(45, d.entry);
      h(46, (d.flags << 4) | d.sound);
      words[27] = d.offset;
    }
    const a = d.destination;
    if (a) {
      const offset = ladder ? 50 : 48;
      h(offset, a.map);
      h(offset + 2, a.entry);
      h(offset + 4, a.option);
      words.set([...xyz(a.point), ...a.companions.flatMap(xyz)], 14);
      h(104, a.yaw);
      h(106, d.angle);
    }
  }
  // Other features include camera interpolation. Only compare the common header there.
  return d.type === "other" ? words.subarray(0, 11) : words;
}
function* boundaries(e: Exit | Feature) {
  yield e.center;
  for (const axis of ["x", "y", "z"] as const)
    for (const sign of [-1, 1])
      for (const offset of [-1, 0, 1]) {
        const v = { x: 0, y: 0, z: 0 };
        const cylinder = "data" in e && e.size.z <= 0;
        const edge = cylinder ? (axis === "y" ? (sign > 0 ? e.size.y : 0) : e.size.x) : e.half[axis];
        v[axis] = sign * (edge + offset);
        yield add(e.center, rotate(v, e.angle));
      }
}

test.skipIf(!save || !process.env.DQIX_ROM)(
  "all authored maps agree with the cartridge feature interpreter and exit tests",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      c = ready(p, readFileSync(save)),
      list = mapList(p.rom);
    const g = c.game as typeof c.game & {
      _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
      _ZN13SafeAllocator5ResetEv(heap: number): void;
      _ZN13SafeAllocator8AllocateEj(heap: number, size: number): number;
      func_0201e248(context: number): void;
      RunZoneFeatureScript_0201e1d0(data: number, length: number, context: number, heap: number): void;
      _ZN9GameState20GetUnknownGameObjectEv(state: number): number;
      ResetInteractionPrompt_ov017_0219a674(prompt: number): void;
      func_ov017_021983e0(resources: number): void;
      func_ov017_021984f4(resources: number): void;
      g_keyManager: WebAssembly.Global<"i32">;
      UpdateLadderAction_02038598(leader: number): void;
      UpdateGameObjectTurn_02033710(leader: number): void;
      _ZNK9GameState12GetTickCountEv(state: number): number;
      _ZNK9GameState21GetEffectiveDeltaTimeEv(state: number): number;
      _ZN8Object3D17AdvanceAnimationsEv(leader: number): void;
      MoveGameObjectTowardStepTarget_02033e38(leader: number): void;
      ResetLadderAction_02038508(action: number): void;
      GetZoneEntry_0200fd0c(state: number): number;
      func_020399b0(object: number, id: number, point: number, facing: number): void;
      TryStartLadderClimb_ov017_021975e4(resources: number): void;
      UpdateDoorInteraction_ov017_02197a64(resources: number): void;
      IsInsideZoneFeature_02094b9c(feature: number, position: number): number;
      IsPointInRotatedBoundingBox_020321e0(
        point: number,
        box: number,
        angle: number,
        center: number,
        radius: number,
      ): number;
    };
    const w = (at: number) => c.view.getInt32(at, true),
      h = (at: number) => c.view.getInt16(at, true);
    const words = (at: number, count: number) => new Int32Array(c.memory.buffer as ArrayBuffer, at, count);
    const paths = [...p.rom.paths.keys()].filter((k) => /^data\/map\/(?!ats_)[^/]+\.ambl$/.test(k));
    expect(list.authored.size).toBe(paths.length);
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x30000, 0x50000);
    const begin = g._ZN13SafeAllocator8AllocateEj(heap, 0);
    for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
    const clips = ladderClips(p.rom, p.modules),
      ms = g._ZNK9GameState21GetEffectiveDeltaTimeEv(state),
      ticks = g._ZNK9GameState12GetTickCountEv(state);
    const arrivals = [...list.authored.keys()].flatMap((name) =>
      zone(p.rom, list, name).features.flatMap(({ data }) =>
        data.type === "ladder" && data.destination
          ? [
              {
                ...data.destination,
                group: data.flags & 4 ? data.option : 9999,
                ratio: data.flags & 4 ? data.facing : 0,
              },
            ]
          : [],
      ),
    );
    for (const path of paths) {
      const map = path.slice(9, -5),
        bytes = archive(p.rom, path)
          .find((f) => f.name.endsWith(".bmbl"))
          ?.read();
      if (!bytes || bytes.length > 0x20000) throw Error(path);
      // Each loader run starts with empty storage, including untouched alignment padding.
      g._ZN13SafeAllocator5ResetEv(heap);
      c.memory.fill(0, begin, heap + 0x80000);
      g.func_0201e248(context);
      c.memory.set(bytes, script);
      g.RunZoneFeatureScript_0201e1d0(script, bytes.length, context, heap);
      const z = zone(p.rom, list, map);
      expect(xyz(z.start.point), map).toEqual([...words(context + 112, 3)]);
      expect(z.start.yaw, map).toBe(h(context + 124));
      expect(z.exits.length, map).toBe(w(context + 28));
      expect(z.features.length, map).toBe(w(context + 40));
      for (const [i, e] of z.exits.entries()) {
        const at = w(context + 24) + i * 112;
        expect(exitBytes(e), `${map} exit ${i}`).toEqual(words(at, 28));
        for (const sample of boundaries(e)) {
          words(point, 3).set(xyz(sample));
          const hit = g.IsPointInRotatedBoundingBox_020321e0(point, at + 4, h(at + 82), at + 88, w(at + 84));
          expect(contains(e, sample), `${map} exit ${i} at ${xyz(sample)}`).toBe(!!hit);
        }
      }
      const resources = w(state),
        prompt = resources + 0x36b4;
      c.view.setInt32(0x20fb3f0 + 0x6c + 0x44, w(context + 0x44), true);
      const leader = g._ZN9GameState20GetUnknownGameObjectEv(state);
      for (const kind of [5, 8, 9]) {
        const offset = 0x3c + 4 * kind;
        c.view.setInt32(0x20fb3f0 + 0x6c + offset, w(context + offset), true);
      }
      for (const f of z.features) {
        if (f.kind !== 9) continue;
        const action = leader + 0x26c;
        for (let yaw = 0; yaw < 25736; yaw += 1608) {
          const pose = { ...f.center, yaw, target: yaw, moving: true, speed: 393 };
          words(leader + 68, 3).set(xyz(pose));
          words(leader + 84, 1)[0] = yaw;
          c.view.setInt16(leader + 0xae, yaw, true);
          c.memory[leader + 0xbe] = 1;
          const state = { pushes: 0 };
          c.view.setInt16(resources + 0x42ee, 0, true);
          words(resources + 0x4438, 3).fill(0);
          for (let j = 0; j < 3; j++) {
            const start = ladder(z, pose, null, state);
            g.TryStartLadderClimb_ov017_021975e4(resources);
            expect([state.pushes, !!start], `${map} ${yaw}`).toEqual([
              h(resources + 0x42ee),
              !!c.memory[action],
            ]);
            if (start) {
              expect([
                +start.top,
                start.facing,
                start.down.yaw,
                start.up.yaw,
                ...xyz(start.bottom),
                ...xyz(start.upper),
                ...xyz(start.down),
                ...xyz(start.up),
                start.low,
                start.high,
              ]).toEqual([
                c.view.getUint8(action + 3),
                h(action + 6),
                h(action + 8),
                h(action + 10),
                ...words(action + 12, 6),
                ...words(action + 48, 6),
                (w(action + 88) - w(context + 36)) / 116,
                (w(action + 92) - w(context + 36)) / 116,
              ]);
              // Supply the same clip samples to both interpreters, including
              // a stop before the last frame for the accelerated bottom entry.
              const clip = (progress: number, stopped: boolean) => {
                words(leader + 0x24, 1)[0] = progress;
                words(leader + 0x6c, 1)[0] = w(leader + 0x6c) | 0x1000;
                c.memory[leader + 0x40] = (c.view.getUint8(leader + 0x40) & ~1) | Number(stopped);
                g.UpdateLadderAction_02038598(leader);
              };
              const from = add(f.center, { x: 501, y: -7, z: yaw - 12000 });
              words(leader + 68, 3).set(xyz(from));
              g.UpdateLadderAction_02038598(leader);
              expect([c.view.getUint8(action + 1), h(leader + 0xae)]).toEqual([1, approach(start, from)]);
              for (const progress of [0, 1, 983, 3073, 4095]) {
                const stopped = progress === 4095;
                const m = mount(start, from, progress, stopped);
                clip(progress, stopped);
                expect([...xyz(m.point), m.phase === "mount" ? 1 : 2]).toEqual([
                  ...words(leader + 68, 3),
                  c.view.getUint8(action + 1),
                ]);
              }
              for (const dir of ["up", "down"] as const) {
                let position = dir === "up" ? start.bottom : start.upper;
                words(leader + 68, 3).set(xyz(position));
                c.memory[action + 1] = 2;
                for (let tick = 0; ; tick++) {
                  const input = tick % 11 === 0 ? "hold" : dir;
                  c.view.setInt16(
                    g.g_keyManager.value,
                    input === "hold" ? 0 : input === "up" ? 64 : 128,
                    true,
                  );
                  const next = climb(z, start, position.y, input);
                  g.UpdateLadderAction_02038598(leader);
                  const phase = { climb: 2, over: 4, walk: 5, travel: 6 }[next.phase];
                  expect([...xyz(next.point), phase], `${map} ${input} tick ${tick}`).toEqual([
                    ...words(leader + 68, 3),
                    c.view.getUint8(action + 1),
                  ]);
                  if (next.phase === "travel")
                    expect(next.exit).toBe((w(action + 96) - w(context + 36)) / 116);
                  if (next.phase === "walk" || next.phase === "over") {
                    let end = next.point;
                    if (next.phase === "over") {
                      for (const progress of [0, 0, 17, 1285, 2451, 3939, 4096]) {
                        const stopped = progress === 4096;
                        const m = climbOver(start, end, progress, stopped);
                        clip(progress, stopped);
                        expect([...xyz(m.point), m.phase === "over" ? 4 : 5]).toEqual([
                          ...words(leader + 68, 3),
                          c.view.getUint8(action + 1),
                        ]);
                        end = m.point;
                      }
                    }
                    const target = next.phase === "walk" ? next.target : start.up;
                    expect([...xyz(target), target.yaw]).toEqual([
                      ...words(leader + 0xc8, 3),
                      h(leader + 0xae),
                    ]);
                    const speed = h(leader + 0xc6);
                    if (speed <= 0) throw Error("No ladder exit stride");
                    for (let i = 0; ; i++) {
                      const step = walkOff(end, target, speed);
                      g.MoveGameObjectTowardStepTarget_02033e38(leader);
                      expect([...xyz(step.point), step.done ? 0 : speed]).toEqual([
                        ...words(leader + 68, 3),
                        h(leader + 0xc6),
                      ]);
                      if (step.done) break;
                      end = step.point;
                      if (i > 1000) throw Error("Ladder exit did not terminate");
                    }
                  }
                  if (next.phase !== "climb") break;
                  position = next.point;
                  if (tick > 4000) throw Error("Ladder climb did not terminate");
                }
              }
              c.view.setInt16(g.g_keyManager.value, 0, true);
              // Now traverse continuously with the real model clock from
              // a fresh approach, restoring only the TS record each tick.
              words(leader + 68, 3).set(xyz(from));
              words(leader + 84, 1)[0] = yaw;
              words(leader + 0x38, 1)[0] = 0;
              words(leader + 0x6c, 1)[0] = w(leader + 0x6c) & ~0x1000;
              c.memory[action + 1] = 0;
              c.view.setInt16(leader + 0xc6, 0, true);
              g.UpdateLadderAction_02038598(leader);
              const hero = { ...pose, ...from };
              let active = beginClimb(start, hero);
              for (let tick = 0; ; tick++) {
                active = JSON.parse(JSON.stringify(active));
                const direction = tick % 13 === 0 ? "hold" : start.top ? "down" : "up";
                c.view.setInt16(
                  g.g_keyManager.value,
                  direction === "hold" ? 0 : direction === "up" ? 64 : 128,
                  true,
                );
                g._ZN8Object3D17AdvanceAnimationsEv(leader);
                g.UpdateGameObjectTurn_02033710(leader);
                g.MoveGameObjectTowardStepTarget_02033e38(leader);
                g.UpdateLadderAction_02038598(leader);
                const result = stepClimb(z, clips, active, hero, direction, ms, ticks);
                const phase = result
                  ? 0
                  : { mount: 1, climb: 2, over: 4, walk: 5, travel: 6 }[active.step.phase];
                expect(
                  [...xyz(hero), hero.yaw, hero.target, phase],
                  `${map} ${tick} ${active.step.phase} ${ticks} ${ms}`,
                ).toEqual([
                  ...words(leader + 68, 3),
                  w(leader + 84),
                  h(leader + 0xae),
                  c.view.getUint8(action + 1),
                ]);
                if (result || active.step.phase === "travel") break;
                if (tick > 4000) throw Error("Ladder replay did not terminate");
              }
              c.view.setInt16(g.g_keyManager.value, 0, true);
              g.ResetLadderAction_02038508(action);
              break;
            }
          }
        }
      }
      // Some exits name a group absent from the destination. Compare
      // placement on arrival as well as forced resumes at real ladders.
      for (const to of arrivals) {
        if (list.maps.get(to.map) !== map) continue;
        const entry = g.GetZoneEntry_0200fd0c(state);
        const pose = { ...to.point, yaw: reduce(to.yaw), target: reduce(to.yaw), speed: 0, moving: false };
        words(point, 3).set(xyz(to.point));
        c.view.setInt16(entry + 0x6a, to.ratio, true);
        c.view.setInt16(entry + 0x6c, to.group, true);
        g.ResetLadderAction_02038508(leader + 0x26c);
        g.func_020399b0(leader, to.map, point, to.yaw);
        const active = resumeClimb(z, pose, to);
        expect([...xyz(pose), pose.yaw, pose.target, active ? 2 : 0], map).toEqual([
          ...words(leader + 68, 3),
          w(leader + 84),
          h(leader + 0xae),
          c.view.getUint8(leader + 0x26d),
        ]);
        g.ResetLadderAction_02038508(leader + 0x26c);
        c.view.setInt16(entry + 0x6c, -1, true);
      }
      for (const f of z.features) {
        if (f.data.type !== "ladder") continue;
        const entry = g.GetZoneEntry_0200fd0c(state),
          action = leader + 0x26c;
        for (const ratio of [0, 1, 1234, 2048, 4095, 4096]) {
          const pose = {
            ...add(f.center, { x: 307, y: 29, z: 201 }),
            yaw: 0,
            target: 0,
            speed: 0,
            moving: false,
          };
          words(point, 3).set(xyz(pose));
          c.view.setInt16(entry + 0x6a, ratio, true);
          c.view.setInt16(entry + 0x6c, f.data.group, true);
          g.func_020399b0(leader, 0, point, 0);
          const active = resumeClimb(z, pose, { group: f.data.group, ratio });
          if (!active) throw Error("No resumed ladder");
          const l = active.route;
          expect([...xyz(pose), pose.yaw, pose.target, 2, ...xyz(l.down), ...xyz(l.up)]).toEqual([
            ...words(leader + 68, 3),
            w(leader + 84),
            h(leader + 0xae),
            c.view.getUint8(action + 1),
            ...words(action + 48, 6),
          ]);
          g.ResetLadderAction_02038508(action);
        }
        c.view.setInt16(entry + 0x6c, -1, true);
      }
      for (const f of z.features) {
        if (f.kind !== 5 && f.kind !== 8) continue;
        for (let yaw = 0; yaw < 25736; yaw += 1608) {
          const pose = { ...f.center, x: f.center.x + 1, z: f.center.z - 1, yaw };
          words(leader + 68, 3).set(xyz(pose));
          words(leader + 84, 1)[0] = yaw;
          g.ResetInteractionPrompt_ov017_0219a674(prompt);
          g.func_ov017_021983e0(resources);
          g.func_ov017_021984f4(resources);
          const action = furniture(z, pose);
          expect(
            action ? [z.features.indexOf(action.feature), action.offset] : null,
            `${map} ${yaw}`,
          ).toEqual(
            c.memory[prompt] === 15 ? null : [(w(prompt + 8) - w(context + 36)) / 116, h(prompt + 16)],
          );
        }
      }
      for (const f of z.features) {
        if (f.data.type !== "door") continue;
        for (let yaw = 0; yaw < 25736; yaw += 1608) {
          const pose = {
            ...f.center,
            x: f.center.x + 1,
            z: f.center.z - 1,
            yaw,
            target: yaw,
            moving: true,
            speed: 0,
          };
          words(leader + 68, 3).set(xyz(pose));
          words(leader + 84, 1)[0] = yaw;
          c.memory[leader + 0xbe] = 1;
          c.view.setInt16(resources + 0x42ec, 0, true);
          g.ResetInteractionPrompt_ov017_0219a674(prompt);
          g.UpdateDoorInteraction_ov017_02197a64(resources);
          const doors = { opened: [], pushes: 0 };
          const result = doorPrompt(z, doors, pose, null);
          const found = Array.from(
            { length: c.memory[prompt + 4] ?? 0 },
            (_, i) => (w(prompt + 8 + i * 4) - w(context + 36)) / 116,
          );
          expect(result.targets, `${map} door ${f.data.entry} yaw ${yaw}`).toEqual(found);
          expect(doors.pushes).toBe(h(resources + 0x42ec));
          for (const index of result.targets) {
            expect(openDoor(z, doors, index, "locked")[0]?.kind).toBe("lockedDoor");
            expect(openDoor(z, doors, index, "open")[0]?.kind).toBe("openDoor");
            expect(openDoor(z, doors, index, "open")).toEqual([]);
          }
        }
      }
      for (const [i, f] of z.features.entries()) {
        const record = featureBytes(f);
        const at = w(context + 36) + i * 116;
        expect(record, `${map} ${f.data.type} ${i}`).toEqual(words(at, record.length));
        for (const sample of boundaries(f)) {
          words(point, 3).set(xyz(sample));
          const hit = g.IsInsideZoneFeature_02094b9c(at, point);
          expect(contains(f, sample), `${map} feature ${i} at ${xyz(sample)}`).toBe(!!hit);
        }
      }
    }
  },
  30000,
);
