import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { mul } from "@dqix/rom/contact";
import { unfold } from "@dqix/rom/unfold";
import {
  appear,
  bias,
  moveMonster,
  reach,
  react,
  readSpecies,
  search,
  touching,
  updateMonster,
} from "../../src/field/monsters.ts";
import { graph } from "../../src/field/spawn.ts";
import { program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "monster vision, reaction, collision radius and surprise direction",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      c = ready(p, readFileSync(save)),
      g = c.game as typeof c.game & {
        _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
        RunFieldMonsterDataScript_0206ee80(
          list: number,
          heap: number,
          input: number,
          length: number,
          ids: number,
          count: number,
        ): void;
        func_0206f01c(table: number, heap: number, input: number, size: number): void;
        FindMonsterData_0206f4f0(table: number, id: number): number;
        FindFieldMonsterData_0206ef18(list: number, id: number): number;
        _ZNK8Object3D17GetInheritedAlphaEv(at: number): number;
        _ZN8Object3D11MakeVisibleEv(at: number): void;
        _ZNK8Object3D9IsVisibleEv(at: number): number;
        UpdateFieldMonster_02076b58(at: number): void;
        _ZNK9GameState12GetTickCountEv(state: number): number;
        _ZNK9GameState21GetEffectiveDeltaTimeEv(state: number): number;
        func_020795e8(m: number, data: number): void;
        UpdateFieldMonsterSearch_020790ac(m: number): void;
        UpdateFieldMonsterAlertState_02078998(m: number): void;
        AreObjectsTouching_ov017_02196fc8(a: number, b: number, margin: number): number;
        GetAbsoluteAngleToTarget_ov017_021a4754(a: number, yaw: number, b: number): number;
      };
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const heap = 0x800000,
      list = heap + 0x100,
      input = heap + 0x1000,
      seed = 0x20eef30;
    const v = c.view,
      h = (a: number) => v.getUint16(a, true),
      w = (a: number) => v.getInt32(a, true),
      set = (a: number, x: number) => v.setInt32(a, x, true),
      half = (a: number, x: number) => v.setInt16(a, x, true);
    const raw = p.rom.file("data/prm/fld_mondata.bin");
    c.memory.fill(0, heap, input);
    c.memory.set(raw, input);
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x50000, 0x50000);
    g.RunFieldMonsterDataScript_0206ee80(list, heap, input, raw.length, 0, 0);
    const bodies = list + 0x100;
    const definitions = unfold(p.rom.file("data/prm/mon_data.gp2"))[1]?.()[0];
    if (!definitions) throw Error("Missing monster table");
    c.memory.set(definitions, input + 0x20000);
    g.func_0206f01c(bodies, heap, input + 0x20000, definitions.length);
    const hero = w(state + 8 + 4 * w(state + 0x3ac)),
      at = w(state + 8 + 4 * 112),
      stats = w(hero + 0x134);
    half(at + 6, h(hero + 6));
    half(at, h(at) | 32);
    const point = { x: 1644, y: 256, z: -2534 };
    set(at + 68, point.x);
    set(at + 72, point.y);
    set(at + 76, point.z);
    const path = graph(),
      ticks = g._ZNK9GameState12GetTickCountEv(state),
      ms = g._ZNK9GameState21GetEffectiveDeltaTimeEv(state);
    const initial = c.memory.slice(at, at + 0x18c);
    let seen = 0,
      fled = 0;
    for (const [id, s] of readSpecies(p.rom)) {
      const body = g.FindMonsterData_0206f4f0(bodies, id);
      expect(body).not.toBe(0);
      expect(s.body).toEqual({
        radius: v.getInt16(body + 12, true) << 2,
        height: v.getInt16(body + 14, true),
      });
      c.memory.set(initial, at);
      const data = g.FindFieldMonsterData_0206ef18(list, id);
      expect(data).not.toBe(0);
      set(at + 0x184, data);
      g.func_020795e8(at, data);
      expect([
        s.move,
        s.speed,
        s.sight,
        s.strong,
        s.weak,
        s.level,
        s.effect,
        s.size,
        s.attack,
        s.defense,
      ]).toEqual([
        ...c.memory.slice(at + 0x138, at + 0x13d),
        w(at + 0x140),
        w(at + 0x144),
        h(data + 8),
        h(data + 10),
        h(data + 12),
      ]);
      const slot = c.memory.slice(at, at + 0x18c);
      for (let i = 0; i < 24; i++) {
        c.memory.set(slot, at);
        const yaw = i < 12 ? 0 : (id * 821 + i * 73) % 25736,
          scale = i % 2 ? 3750 : 4620;
        let m = appear({ point, yaw, monster: id, group: 0, node: 0, scale });
        m.state = 1;
        m.turn = 808;
        set(at + 68, point.x);
        set(at + 72, point.y);
        set(at + 76, point.z);
        set(at + 84, yaw);
        v.setUint8(at + 0x17d, 0);
        v.setUint8(at + 0xe0, 0);
        half(at + 0xac, 0);
        m.search = i === 3 ? 1999 : 2000;
        const z =
          [reach(m, s), reach(m, s) + 1, 0x3800, 1000, 1100, 1200, 1300, 1400, 0x7800, 0x77ff, 1000, 999][
            i
          ] ?? 9567;
        const power = 3 * (s.attack + s.defense) + (i % 2);
        const target = {
          ...point,
          moving: i !== 4,
          cooldown: Number(i === 5),
          hidden: i === 6,
          fallen: i === 7,
          climbing: i === 10,
          power,
          yaw: (i * 5127) % 25736,
          x: point.x + (i >= 12 ? i * 850 - 14000 : 0),
          y: point.y + (i >= 12 ? 200 : 0),
          z: point.z + z,
        };
        set(hero + 68, target.x);
        set(hero + 72, target.y);
        set(hero + 76, target.z);
        set(w(hero + 0x130), Number(target.fallen));
        v.setUint8(hero + 0xbe, Number(target.moving));
        v.setUint8(hero + 0xc0, target.climbing ? 6 : 1);
        v.setUint8(hero + 0xc3, target.cooldown);
        v.setUint8(w(hero + 0x150) + 0x56c, Number(target.hidden));
        half(stats + 0x34, power);
        half(stats + 0x36, 0);
        set(at + 0x130, 1);
        set(at + 0x154, m.search);
        set(at + 0x14c, 500);
        half(at + 0xae, yaw);
        half(at + 0xb0, 808);
        half(at + 0x5c, mul(scale, 266));
        v.setUint8(at + 0x17b, 0);
        v.setUint8(at + 0xbe, 0);
        const key = `${id} ${i}`;
        expect(touching(m, s, target), key).toBe(!!g.AreObjectsTouching_ov017_02196fc8(hero, at, 0));
        expect(bias(m, target), key).toBe(
          g.GetAbsoluteAngleToTarget_ov017_021a4754(at + 68, yaw, hero + 68) > 9007
            ? 1
            : g.GetAbsoluteAngleToTarget_ov017_021a4754(hero + 68, target.yaw, at + 68) > 9007
              ? 2
              : 0,
        );
        g.UpdateFieldMonsterSearch_020790ac(at);
        search(m, s, target);
        expect([m.state, m.facing], key).toEqual([w(at + 0x130), h(at + 0xae)]);
        if (m.state !== 10) continue;
        seen++;
        const random = { seed: 0x234567 + id * 197 + i };
        set(seed, random.seed);
        for (const time of [225, 226]) {
          set(at + 0x14c, time);
          m.time = time;
          g.UpdateFieldMonsterAlertState_02078998(at);
          react(m, s, target, random);
          expect([m.state, m.time, m.facing, m.speed, m.turn, random.seed], key).toEqual([
            w(at + 0x130),
            w(at + 0x14c),
            h(at + 0xae),
            h(at + 0xb2),
            h(at + 0xb0),
            v.getUint32(seed, true),
          ]);
          if ([5, 6, 7].includes(m.state))
            expect([m.goal.x, m.goal.y, m.goal.z], key).toEqual([
              w(at + 0x158),
              w(at + 0x15c),
              w(at + 0x160),
            ]);
        }
        g._ZN8Object3D11MakeVisibleEv(at);
        for (let t = 0; t < 70 && m.state !== 1; t++) {
          if (t === 3) m = JSON.parse(JSON.stringify(m));
          target.x += 87;
          set(hero + 68, target.x);
          g.UpdateFieldMonster_02076b58(at);
          moveMonster(m, ticks);
          if (!updateMonster(m, s, target, path, 0, [], random, ms)) {
            expect([w(at + 0x130), h(at + 0x164), h(at + 0x168), g._ZNK8Object3D9IsVisibleEv(at)]).toEqual([
              1, 0, 0, 0,
            ]);
            fled++;
            break;
          }
          if (m.state === 7) expect(g._ZNK8Object3D9IsVisibleEv(at)).toBeTruthy();
          expect(m.alpha).toBe(g._ZNK8Object3D17GetInheritedAlphaEv(at));
          expect(
            [m.state, m.time, m.facing, m.yaw, m.speed, m.point.x, m.point.y, m.point.z, m.lost, m.search],
            `${key} ${t}`,
          ).toEqual([
            w(at + 0x130),
            w(at + 0x14c),
            h(at + 0xae),
            w(at + 84),
            h(at + 0xb2),
            w(at + 68),
            w(at + 72),
            w(at + 76),
            !!v.getUint8(at + 0x17b),
            w(at + 0x154),
          ]);
        }
      }
    }
    expect(seen).toBeGreaterThan(100);
    expect(fled).toBeGreaterThan(0);
  },
  120000,
);
