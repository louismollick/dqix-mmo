import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { readDay } from "../../src/clock.ts";
import { idle, person } from "../../src/field/idle.ts";
import { mapList } from "../../src/field/map.ts";
import { peopleFiles, placements, readPeople, residents, roster } from "../../src/field/people.ts";
import { talkPrompt, talkTarget } from "../../src/field/prompts.ts";
import { importCard } from "../../src/save.ts";
import { flags, program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "the reference places townspeople by room, time, chapter, flags and quests",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      card = readFileSync(save),
      c = ready(p, card),
      hero = importCard(card).hero;
    const g = c.game as typeof c.game & {
      _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
      _ZN13SafeAllocator5ResetEv(heap: number): void;
      _ZN9GameState11SetDayTimerEf(state: number, t: number): void;
      func_02064e2c(data: number, list: number, heap: number, input: number, length: number): void;
      GetZone3D_02012fe4(): number;
      ResetInteractionPrompt_ov017_0219a674(prompt: number): void;
      UpdateInteractionTarget_ov017_021a476c(resources: number): void;
      FindTalkTargetNPC_ov017_021a4e88(optional: number, key: number): number;
      InitNPC_020404c0(n: number): void;
      InitNPCSprite_0203c794(s: number): void;
      func_02040540(n: number): void;
      func_0204085c(n: number, x: number, y: number, z: number): void;
      func_02040c2c(n: number, camera: number, ms: number, ticks: number): void;
      ParseNPCPlacementFile_0206da80(
        list: number,
        chapter: number,
        step: number,
        sub: number,
        id: number,
        heap: number,
        input: number,
        size: number,
      ): number;
    };
    const w = (p: number) => c.view.getInt32(p, true),
      byte = (a: number) => c.view.getUint8(a),
      u = (a: number) => c.view.getUint16(a, true);
    const heap = 0x800000,
      list = heap + 0x100,
      input = heap + 0x200,
      cycle = readDay(p.rom, p.modules);
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x40000, 0x50000);
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const seen = new Set<string>();
    let signs = 0,
      rooms = 0,
      total = 0;
    const { names, authored } = mapList(p.rom);
    const shortNames = new Map(Array.from(names, ([name, id]) => [id, name]));
    for (const [map, id] of authored) {
      // The reference uses the map table's short name, even when the asset
      // on disk has different casing. Don't skip a missing district silently.
      const shortName = shortNames.get(id);
      if (!shortName) throw Error(`Missing map ${id}`);
      const district = peopleFiles(p.rom, shortName);
      const files = district.filter((f) => f.name.endsWith("place.bin")).map((f) => f.read());
      if (!files.length) continue;
      const rows = readPeople(p.rom, map),
        locals = residents(p.rom, map),
        defs = district.filter((f) => f.name.endsWith("npc.bin")).map((f) => f.read());
      c.view.setUint16(g.GetZone3D_02012fe4(), id, true);
      for (const [stage, chapter, step, subStep] of [
        [0, 1, 1, 1],
        [1, 3, 6, 3],
        [0, 4, 6, 1],
        [2, 12, 1, 1],
        [3, 19, 1, 1],
      ] as const)
        for (const night of [true, false]) {
          hero.story = { chapter, step, subStep, progress: 0 };
          g._ZN9GameState11SetDayTimerEf(state, night ? 0 : cycle.day);
          hero.flags.bytes.fill(stage % 2 ? 255 : 0);
          c.memory.set(hero.flags.bytes, flags + 0x8c);
          const quests = stage * 17 + 0x88;
          for (let i = 0; i < 204; i++) hero.setQuest(i, { stage, cancelled: false, unlocked: true });
          c.memory.fill(quests, flags + 0x2cc, flags + 0x2cc + 102);
          g._ZN13SafeAllocator5ResetEv(heap);
          for (const file of files) {
            c.memory.set(file, input);
            g.ParseNPCPlacementFile_0206da80(list, chapter, step, subStep, id, heap, input, file.length);
          }
          const people = placements(hero, rows, id, night),
            key = `${map} ${stage} ${night}`;
          const slots = new Map<number, number>();
          let at = w(list);
          for (const a of people) {
            slots.set(a.npc, at);
            const label = `${key} npc ${a.npc}`;
            expect(
              [a.npc, a.order, a.quest, a.animation, a.point.x, a.point.y, a.point.z, a.yaw & 65535],
              label,
            ).toEqual([
              byte(at),
              u(at + 68),
              c.view.getInt16(at + 70, true),
              byte(at + 30),
              w(at + 16),
              w(at + 20),
              w(at + 24),
              u(at + 28),
            ]);
            expect(
              [a.flags, a.speed, a.angleOffset, a.mode, a.range, a.movement, ...a.bounds],
              label,
            ).toEqual([
              w(at + 12),
              w(at + 56),
              w(at + 60),
              (byte(at + 10) >> 3) & 7,
              w(at + 96),
              byte(at + 31),
              w(at + 36),
              w(at + 40),
              w(at + 44),
              w(at + 48),
            ]);
            at = w(at + 104);
          }
          expect(at, key).toBe(0);
          const data = list + 4;
          c.view.setUint32(data, 0, true);
          for (const file of defs) {
            c.memory.set(file, input);
            g.func_02064e2c(data, list, heap, input, file.length);
          }
          let row = w(data);
          const actors = roster(people, locals, id).map((local) => ({
            ...local,
            actor: person(local, { seed: 1 }),
          }));
          const manager = 0x21075f4,
            leader = w(state + 8 + 4 * w(state + 0x3ac)),
            scriptKey = heap + 0x180;
          const set = (a: number, v: number) => c.view.setInt32(a, v, true);
          c.memory.fill(0, manager + 12, manager + 12 + 32 * 4);
          for (const [index, npc] of actors.entries()) {
            if (index < 32) {
              const slot = heap + 0xb0000 + index * 512,
                body = slot + 128;
              c.memory.fill(0, slot, slot + 512);
              set(manager + 12 + index * 4, slot);
              set(slot, npc.actor.flags);
              set(slot + 8, row);
              set(slot + 12, slots.get(npc.npc) ?? 0);
              set(slot + 20, body);
              const { x, y, z } = npc.actor.point;
              set(body + 4, x);
              set(body + 8, y);
              set(body + 12, z);
            }
            expect([npc.npc, npc.type, npc.option], key).toEqual([u(row), byte(row + 2), byte(row + 3)]);
            const p = npc.placement,
              tag = `${map}.${p.order}`;
            if (p.movement && !seen.has(tag)) {
              seen.add(tag);
              const n = heap + 0xa0000,
                sprite = n + 0x100,
                seed = 0x20eef30;
              const set = (a: number, v: number) => c.view.setInt32(a, v, true);
              const random = { seed: 0x1234 + p.order };
              set(seed, random.seed);
              c.memory.fill(0, n, n + 0x300);
              g.InitNPC_020404c0(n);
              const model = npc.type === 2 || npc.type === 5;
              if (!model) g.InitNPCSprite_0203c794(sprite);
              set(n + 8, row);
              set(n + 12, slots.get(p.npc) ?? 0);
              set(n + (model ? 24 : 20), sprite);
              const pos = sprite + (model ? 68 : 4);
              set(pos + 0, p.point.x);
              set(pos + 4, p.point.y);
              set(pos + 8, p.point.z);
              set(sprite + (model ? 200 : 140), p.speed);
              g.func_0204085c(n, 0, p.yaw, 0);
              g.func_02040540(n);
              let a = person(npc, random);
              for (let i = 0; i < 360; i++) {
                g.func_02040c2c(n, 0, 33, 2);
                if (i % 37 === 0) a = JSON.parse(JSON.stringify(a));
                idle(a, npc, random, 33, 2);
                expect(
                  [
                    a.point.x,
                    a.point.y,
                    a.point.z,
                    a.yaw,
                    a.facing,
                    a.wait,
                    a.idle,
                    +!!a.target,
                    random.seed,
                  ],
                  `${tag} step ${i}`,
                ).toEqual([
                  w(pos + 0),
                  w(pos + 4),
                  w(pos + 8),
                  w(sprite + (model ? 84 : 96)),
                  w(sprite + (model ? 176 : 100)),
                  w(n + 4),
                  w(sprite + (model ? 192 : 136)),
                  w(sprite + (model ? 172 : 92)) & 1,
                  c.view.getUint32(seed, true),
                ]);
              }
            }
            row = w(row + 16);
          }
          expect(row, key).toBe(0);
          for (const local of actors) {
            const samples = [
              ...local.placement.trigger.map(([x = 0, z = 0, u = 0, v = 0]) => ({
                x: (x + u) >> 1,
                z: (z + v) >> 1,
              })),
              ...[4096, 6144, 6145].map((d) => ({ x: local.actor.point.x, z: local.actor.point.z - d })),
            ];
            for (const pt of samples)
              for (const yaw of [0, 9530]) {
                const at = { ...pt, y: local.actor.point.y, yaw };
                set(leader + 68, at.x);
                set(leader + 72, at.y);
                set(leader + 76, at.z);
                set(leader + 84, yaw);
                const choice = talkTarget(actors, at);
                const actual = g.FindTalkTargetNPC_ov017_021a4e88(1, scriptKey);
                expect(
                  actors.slice(0, 32).map((a) => a.actor.flags),
                  key,
                ).toEqual(actors.slice(0, 32).map((_, i) => w(w(manager + 12 + i * 4))));
                expect([choice?.index ?? -1, choice?.key ?? 0], `${key} ${local.npc} ${yaw}`).toEqual([
                  actual,
                  actual < 0 ? 0 : u(scriptKey),
                ]);
                const target = talkPrompt(actors, id, choice);
                if (target?.icon === "read" || target?.icon === "inspect") {
                  const resources = w(state),
                    prompt = resources + 0x36b4;
                  g.ResetInteractionPrompt_ov017_0219a674(prompt);
                  g.UpdateInteractionTarget_ov017_021a476c(resources);
                  expect(byte(prompt)).toBe(0);
                  expect(byte(prompt + 1)).toBe(target.icon === "read" ? 3 : 4);
                  expect(u(prompt + 2)).toBe(255);
                  signs++;
                }
              }
          }
          // A prior interaction can suppress collision until the Hero walks away.
          if (actors.length) {
            const away = { x: 1000 * 4096, y: 0, z: 1000 * 4096, yaw: 0 };
            const active = actors.slice(0, 32);
            for (const [i, a] of active.entries()) {
              a.actor.flags |= 0x40001;
              set(w(manager + 12 + i * 4), a.actor.flags);
            }
            set(leader + 68, away.x);
            set(leader + 72, away.y);
            set(leader + 76, away.z);
            set(leader + 84, away.yaw);
            expect(talkTarget(actors, away), key).toBeUndefined();
            expect(g.FindTalkTargetNPC_ov017_021a4e88(1, scriptKey), key).toBe(-1);
            expect(
              active.map((a) => a.actor.flags),
              key,
            ).toEqual(active.map((_, i) => w(w(manager + 12 + i * 4))));
          }
          rooms++;
          total += people.length;
        }
    }
    expect(signs).toBeGreaterThan(0);
    expect(seen.size).toBeGreaterThan(0);
    expect(rooms).toBeGreaterThan(0);
    expect(total).toBeGreaterThan(0);
  },
  60000,
);
