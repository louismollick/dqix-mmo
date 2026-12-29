import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { readDay } from "../../src/clock.ts";
import { encounterGroups, readEncounters } from "../../src/field/encounters.ts";
import { mapList } from "../../src/field/map.ts";
import { appear, moveMonster, readSpecies, updateMonster } from "../../src/field/monsters.ts";
import { graph, nearest, readPaths, spawn, trackNode } from "../../src/field/spawn.ts";
import { observe } from "../kit/instrument.ts";
import { flags, probe, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "node links and monster spawn requests at every authored field node",
  () => {
    if (!save) throw Error("Missing field save");
    const { p, names } = probe(/SpawnFieldMonster_ov017_021a2128/, true),
      c = ready(p, readFileSync(save)),
      data = readEncounters(p.rom);
    const g = c.game as typeof c.game & {
      trace: WebAssembly.Global;
      observer: WebAssembly.Table;
      RunFieldEncounterScript_0209bc98(
        groups: number,
        input: number,
        length: number,
        allocator: number,
        zone: number,
        chapter: number,
        step: number,
      ): void;
      _ZN9GameState11SetDayTimerEf(state: number, t: number): void;
      _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
      _ZN13SafeAllocator5ResetEv(heap: number): void;
      ResetNodeGraph_020280b0(graph: number): void;
      LoadNodeGraph_02028104(graph: number, heap: number, input: number, length: number): void;
      func_02028214(graph: number, heap: number): void;
      func_020339c8(object: number): void;
      FindNearestNodeGraphNodeIndex_02028460(graph: number, point: number): number;
      _ZNK9GameState12GetTickCountEv(state: number): number;
      _ZNK9GameState21GetEffectiveDeltaTimeEv(state: number): number;
      _ZNK8Object3D17GetInheritedAlphaEv(at: number): number;
      _ZN8Object3D17SetInheritedAlphaEi(at: number, alpha: number): void;
      UpdateFieldMonster_02076b58(obj: number): void;
      InitFieldMonster_02076a8c(obj: number): void;
      UpdateFieldMonsterSpawn_020733d8(zone: number, arg: number): void;
    };
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const heap = 0x800000,
      zone = heap + 0x100,
      nodes = zone + 24,
      groups = zone + 96,
      input = heap + 0x1000,
      field = heap + 0x20000,
      seed = 0x20eef30;
    const cycle = readDay(p.rom, p.modules),
      f = p.rom.file("data/prm/encfld.bin"),
      paths = readPaths(p.rom);
    c.memory.set(f, field);
    const v = c.view,
      byte = (a: number) => v.getUint8(a),
      w = (a: number) => v.getInt32(a, true),
      set = (a: number, x: number) => v.setInt32(a, x, true);
    const hero = w(state + 8 + 4 * w(state + 0x3ac));
    v.setUint8(flags + 0x8c + (0x79a >> 3), byte(flags + 0x8c + (0x79a >> 3)) & ~4);
    for (let i = 112; i < 124; i++) {
      const obj = w(state + 8 + 4 * i);
      if (obj) set(obj + 108, w(obj + 108) | 1);
    }
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x50000, 0x50000);
    let spawns = 0,
      probes = 0;
    let actual: number[] | undefined;
    // Observe the request before the model loader looks for a live copy of
    // this zone. It is intentionally absent: this is a disposable node graph.
    observe(g.observer, (i, a, b, d, kind) => {
      if (names[i] !== "SpawnFieldMonster_ov017_021a2128") return;
      if (kind === -2) {
        actual = [d];
        spawns++;
      }
      if (kind === -4) actual?.push(a, w(b), w(b + 4), w(b + 8), d);
      if (kind === -5) actual?.push(a);
    });
    const ms = g._ZNK9GameState21GetEffectiveDeltaTimeEv(state),
      ticks = g._ZNK9GameState12GetTickCountEv(state);
    const species = readSpecies(p.rom);
    for (const [map, id] of mapList(p.rom).authored) {
      const raw = paths(map);
      if (!raw) continue;
      const path = graph(raw);
      c.memory.fill(0, zone, input);
      c.memory.set(raw, input);
      g._ZN13SafeAllocator5ResetEv(heap);
      g.ResetNodeGraph_020280b0(nodes);
      g.LoadNodeGraph_02028104(nodes, heap, input, raw.length);
      g.func_02028214(nodes, heap);
      expect(path.nodes.length, map).toBe(byte(nodes + 2));
      g.RunFieldEncounterScript_0209bc98(groups, field, f.length, 0, id, 19, 1);
      const list = encounterGroups(data, id, { chapter: 19, step: 1 });
      v.setUint16(zone, id, true);
      v.setUint16(hero + 6, id, true);
      v.setUint8(zone + 12, 1);
      for (const [index, n] of path.nodes.entries()) {
        const at = w(nodes + 4) + index * 16;
        expect([n.id, n.area, n.flags, n.point.x, n.point.y, n.point.z, ...n.links], map).toEqual([
          byte(at),
          byte(at + 1),
          byte(at + 3),
          v.getInt16(at + 4, true) << 12,
          v.getInt16(at + 6, true) << 12,
          v.getInt16(at + 8, true) << 12,
          ...Array.from({ length: byte(at + 2) }, (_, i) => byte(w(w(at + 12) + 4 * i))),
        ]);
        if (!list.length) continue;
        for (const [sample, yaw] of [0, 6434, 12868, 19302, 3200, 17500, 18699, 9876, 9810, 1600].entries()) {
          const leader = { ...n.point, yaw, x: n.point.x + 1000, z: n.point.z - (sample >= 8 ? 24576 : 600) };
          const night = yaw > 10000;
          g._ZN9GameState11SetDayTimerEf(state, night ? 0 : cycle.day);
          set(hero + 68, leader.x);
          set(hero + 72, leader.y);
          set(hero + 76, leader.z);
          set(hero + 84, yaw);
          v.setUint16(hero + 184, index, true);
          v.setUint8(hero + 194, byte(hero + 194) | 64);
          const visible = [];
          for (let j = 0; j < 3; j++) {
            const at = w(state + 8 + (112 + j) * 4);
            if (!at) throw Error("Missing monster");
            set(at + 108, w(at + 108) | 1);
            if ((sample === 4 && j === 0) || sample === 5) {
              const other = path.nodes[(index + j + 1) % path.nodes.length];
              if (!other) throw Error("Missing node");
              const point = sample === 5 ? leader : other.point;
              set(at + 108, w(at + 108) & ~1);
              v.setUint16(at, v.getUint16(at, true) | 2, true);
              set(at + 68, point.x);
              set(at + 72, point.y);
              set(at + 76, point.z);
              v.setUint16(at + 184, (index + j + 1) % path.nodes.length, true);
              visible.push({ node: other.id, point });
            }
          }
          const initial = {
            spawnMs: sample === 6 ? 500 : sample === 7 ? 2500 : 10000,
            random: { seed: id + index + yaw },
          };
          set(zone + 8, initial.spawnMs);
          set(seed, initial.random.seed);
          actual = undefined;
          g.trace.value = 1;
          g.UpdateFieldMonsterSpawn_020733d8(zone, 0);
          g.trace.value = 0;
          const expected = spawn(initial, 0, path, list, night, leader, index, [leader], visible, true);
          const key = `${map} ${index} ${yaw}`;
          expect(
            expected
              ? [
                  expected.monster,
                  expected.group,
                  expected.point.x,
                  expected.point.y,
                  expected.point.z,
                  expected.yaw,
                  expected.node,
                ]
              : undefined,
            key,
          ).toEqual(actual);
          expect(initial.random.seed, key).toBe(v.getUint32(seed, true));
          probes++;
        }
      }
      const group = list[0],
        node = path.nodes.find((n) => n.links.length);
      if (!group || !node) continue;
      // Give the original an active zone and the same graph with no live mesh.
      // Ground collision is compared separately. No Hero is visible to search.
      const active = 0x20fdd44,
        at = w(state + 8 + 4 * 112);
      c.memory.set(c.memory.slice(zone, zone + 0x124), active);
      set(active + 0x34, 1);
      for (const [index, n] of path.nodes.entries()) {
        for (const target of path.nodes) {
          const pt = {
            x: ((n.point.x + target.point.x) >> 1) - 1,
            y: ((n.point.y + target.point.y) >> 1) + 101,
            z: ((n.point.z + target.point.z) >> 1) + 2049,
          };
          set(hero + 68, pt.x);
          set(hero + 72, pt.y);
          set(hero + 76, pt.z);
          if (index === 0)
            expect(nearest(path, pt)).toBe(g.FindNearestNodeGraphNodeIndex_02028460(nodes, hero + 68));
          v.setUint16(hero + 0xb8, index, true);
          g.func_020339c8(hero);
          expect(trackNode(path, pt), `${map} ${n.id} -> ${target.id}`).toBe(v.getUint16(hero + 0xb8, true));
        }
      }
      set(active + 0x34, 0);
      v.setUint8(hero + 0xbe, 0);
      for (let j = 112; j < 124; j++) {
        const obj = w(state + 8 + 4 * j);
        set(obj + 108, w(obj + 108) | 1);
      }
      const target = {
        ...node.point,
        yaw: 0,
        moving: false,
        hidden: false,
        cooldown: 0,
        climbing: false,
        fallen: false,
        power: 0,
      };
      for (const move of [1, 2, 3]) {
        const s = [...species.values()].find((s) => s.move === move);
        if (!s) throw Error("No patrol type");
        const random = { seed: id + move };
        set(seed, random.seed);
        g.InitFieldMonster_02076a8c(at);
        g._ZN8Object3D17SetInheritedAlphaEi(at, 31);
        v.setUint16(at + 4, 112, true);
        v.setUint16(at + 6, id, true);
        v.setUint8(at + 0x138, move);
        v.setUint8(at + 0x139, s.speed);
        v.setUint8(at + 0x13a, 0);
        v.setUint16(at + 0x164, node.id, true);
        v.setUint16(at + 0xb8, path.nodes.indexOf(node), true);
        v.setUint16(at + 0x168, group.id, true);
        set(at + 0x14c, 3980);
        let m = appear({
          point: { ...node.point, z: node.point.z - 10000 },
          yaw: 0,
          monster: 1,
          group: group.id,
          node: node.id,
          scale: 4096,
        });
        m.state = 1;
        m.time = 3980;
        set(at + 68, m.point.x);
        set(at + 72, m.point.y);
        set(at + 76, m.point.z);
        for (let i = 0; i < 320; i++) {
          g.UpdateFieldMonster_02076b58(at);
          moveMonster(m, ticks);
          updateMonster(m, s, target, path, (group.settings >>> 13) & 255, [], random, ms);
          expect(
            [
              m.state,
              m.time,
              m.facing,
              m.yaw,
              m.speed,
              m.point.x,
              m.point.y,
              m.point.z,
              m.node,
              m.alpha,
              random.seed,
            ],
            `${map} ${move} ${i}`,
          ).toEqual([
            w(at + 0x130),
            w(at + 0x14c),
            v.getUint16(at + 0xae, true),
            w(at + 84),
            v.getUint16(at + 0xb2, true),
            w(at + 68),
            w(at + 72),
            w(at + 76),
            v.getUint16(at + 0x164, true),
            g._ZNK8Object3D17GetInheritedAlphaEv(at),
            v.getUint32(seed, true),
          ]);
          if (i % 71 === 0) m = JSON.parse(JSON.stringify(m));
        }
      }
      c.memory.fill(0, active, active + 0x124);
    }
    expect(probes).toBeGreaterThan(spawns);
    expect(spawns).toBeGreaterThan(0);
  },
  120000,
);
