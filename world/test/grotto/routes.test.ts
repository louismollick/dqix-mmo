import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { angle } from "@dqix/rom/contact";
import { Rom } from "@dqix/rom/rom";
import { type Pose, step, terrain } from "@dqix/rom/walk";
import { generation, type Reward } from "../../src/grotto/generate.ts";
import {
  atEntrance,
  award,
  bury,
  count,
  discard,
  find,
  follow,
  following,
  protagonist,
  type Registry,
  readMap,
  record,
  register,
  share,
} from "../../src/grotto/maps.ts";
import {
  blockers,
  clear,
  enter,
  leave,
  openChest,
  reveal,
  room,
  stairs,
  type Visit,
  walk,
} from "../../src/grotto/visit.ts";
import { Hero } from "../../src/hero.ts";
import { readItems } from "../../src/items.ts";
import { exportCard, importCard } from "../../src/save.ts";

const dir = process.env.DQIX_GROTTO;
if (dir) {
  const bytes = read(process.env.DQIX_ROM ?? "");
  const rom = new Rom((i, n) => bytes.subarray(i, i + n));
  const code = new WebAssembly.Module(read(new URL("../../build/rules.wasm", import.meta.url)));
  const lib = generation(rom, code),
    items = readItems(rom);
  const initial = read(join(dir, "hero")),
    fresh = () => Hero.read(initial);
  const input = (name: string) => read(join(dir, `${name}.json`), "utf8");
  const victory = { map: null, discovered: [0], turns: 5, offerExperience: false };
  function start(h: Hero, request: Reward) {
    award(lib, h, 2987n, request);
    follow(h, 0);
    const e = lib.entrance(readMap(h, 0).location);
    find(lib, h, e.map, e.point);
    return enter(lib, h, e.map, e.point, 0, 123);
  }
  test("reward levels, revocations and clocks", () => {
    const data: {
      j: number;
      k: number;
      level: number;
      rev: number;
      cycles: string;
      cleared?: number;
      request: Reward;
      expected: ReturnType<typeof lib.reward>;
    }[] = JSON.parse(input("rewards"));
    expect(data.length).toBe(512);
    const m = protagonist(fresh());
    for (const d of data) {
      m.levels.fill(0);
      m.revocations.fill(0);
      m.levels[d.j] = d.level;
      m.revocations[d.k] = d.rev;
      expect(lib.reward(m, BigInt(d.cycles), d.request, d.cleared)).toEqual(d.expected);
    }
  });
  test("all entrances, level labels and legacy variants", () => {
    const entrances: ReturnType<typeof lib.entrance>[] = JSON.parse(input("entrances"));
    expect(entrances.length).toBe(150);
    for (const [i, e] of entrances.entries()) expect(lib.entrance(i + 1)).toEqual(e);
    const bosses: ReturnType<typeof lib.legacy>[] = JSON.parse(input("legacy"));
    expect(bosses.length).toBe(13 * 99);
    for (const b of bosses) expect(lib.legacy(b.id, b.level, b.turns)).toEqual(b);
  });
  test("rotated tiles, stairs, monsters and reseeded loot", () => {
    const cases: [number, number, number, number, string][] = JSON.parse(input("pop"));
    expect(cases.length).toBe(1921);
    for (const [s, q, n, t, hash] of cases) {
      const result = lib.populate(lib.regular(s, q), n, t);
      expect(String(Bun.hash.wyhash(JSON.stringify(result)))).toBe(hash);
    }
  });
  test("completion against the original map list and battle records in a sealed slot", () => {
    const cases: {
      request: Reward;
      location: number;
      prev: number;
      victory: Parameters<typeof clear>[3];
      hash: string;
    }[] = JSON.parse(input("completion"));
    expect(cases.length).toBe(2724);
    for (const { request, location, prev, victory, hash } of cases) {
      const h = fresh();
      award(lib, h, 2987n, request);
      record(h, 0)[21] = location;
      if (request.kind === "legacy") record(h, 0)[26] = prev;
      follow(h, 0);
      const e = lib.entrance(location);
      find(lib, h, e.map, e.point);
      const { visit } = enter(lib, h, e.map, e.point, 0, 123);
      const map = readMap(h, 0);
      visit.number = map.kind === "regular" ? lib.regular(map.seed, map.quality).floors + 1 : 1;
      clear(lib, h, visit, victory, 2987n);
      expect(String(Bun.hash.wyhash(h.seal()))).toBe(hash);
    }
  });
  test("full list, discard, bury and exclusive selection", () => {
    const h = fresh();
    for (let i = 0; i < 99; i++)
      expect(award(lib, h, BigInt(i), { kind: "regular", quality: 42, seed: i + 1 }).kind).toBe(
        "receivedMap",
      );
    follow(h, 4);
    follow(h, 98);
    const full = h.seal();
    expect(award(lib, h, 111n, { kind: "regular" }).kind).toBe("full");
    expect(() => discard(h, 98)).toThrow();
    expect(h.seal()).toEqual(full);
    discard(h, 4);
    expect(following(h)).toBe(97);
    expect(readMap(h, 4).seed).toBe(6);
    expect(h.treasureMaps.slice(-28)).toEqual(new Uint8Array(28));
    bury(h);
    discard(h, 97);
    expect(count(h)).toBe(97);
    expect(following(h)).toBe(-1);
    expect(() => discard(h, 97)).toThrow();
  });
  test("a second location, a copied namesake, and two independent firsts", () => {
    const h = fresh(),
      copy = fresh(),
      registry: Registry = {};
    const reward = { kind: "regular" as const, seed: 636, quality: 122 };
    award(lib, h, 13n, reward);
    expect(register(registry, "a", h)).toEqual([]);
    follow(h, 0);
    const e = lib.entrance(readMap(h, 0).location);
    expect(atEntrance(lib, h, e.map + 1, e.point)).toBe(false);
    for (const [axis, limit] of [
      ["x", 0x2666],
      ["y", 4096],
      ["z", 0x2666],
    ] as const) {
      expect(atEntrance(lib, h, e.map, { ...e.point, [axis]: e.point[axis] + limit })).toBe(false);
      expect(atEntrance(lib, h, e.map, { ...e.point, [axis]: e.point[axis] - limit + 1 })).toBe(true);
    }
    expect(() => enter(lib, h, e.map, e.point, 0, 0)).toThrow();
    find(lib, h, e.map, e.point);
    expect(() => share(h, 0, copy)).toThrow();
    const discovery = register(registry, "a", h);
    expect(discovery).toMatchObject([{ key: "g122-636", owner: { id: "a" }, discovery: true, clear: false }]);
    const { visit } = enter(lib, h, e.map, e.point, 0, 1);
    visit.number = lib.regular(reward.seed, reward.quality).floors + 1;
    clear(lib, h, visit, { ...victory, map: 1000 }, 111n);
    expect(count(h)).toBe(2);
    expect(() => clear(lib, h, visit, victory, 111n)).toThrow();
    expect(register(registry, "a", h)).toMatchObject([{ clear: true, discovery: false }]);
    expect(register(registry, "a", h)).toEqual([]);
    const before = h.seal();
    expect(share(h, 0, copy).kind).toBe("receivedMap");
    expect(h.seal()).toEqual(before);
    expect(readMap(copy, 0)).toMatchObject({
      state: "undiscovered",
      following: false,
      discoveredBy: readMap(h, 0).discoveredBy,
      clearedBy: readMap(h, 0).clearedBy,
    });
    const other: Registry = {};
    register(other, "b", copy);
    follow(copy, 0);
    find(lib, copy, e.map, e.point);
    expect(register(other, "b", copy)).toEqual([]);
    award(lib, copy, 1234567n, reward);
    expect(readMap(copy, 1).location).not.toBe(readMap(copy, 0).location);
    register(registry, "b", copy);
    const second = enter(lib, copy, e.map, e.point, 0, 1);
    second.visit.number = visit.number;
    clear(lib, copy, second.visit, victory, 111n);
    expect(register(registry, "b", copy)).toEqual([]);
    expect(registry["g122-636"]?.clears.map((c) => c.id)).toEqual(["a", "b"]);
  });
  test("descend and return in all five environments with every floor restored", () => {
    const seen = new Set<number>();
    let opened = 0;
    for (let seed = 1; seen.size < 5 && seed < 512; seed++) {
      const map = lib.regular(seed, 221);
      if (seen.has(map.environment)) continue;
      seen.add(map.environment);
      let h = fresh();
      const entry = start(h, { kind: "regular", seed, quality: 221 });
      let v: Visit = entry.visit;
      const route = [
        ...Array.from({ length: map.floors }, (_, i) => i + 1),
        map.floors + 1,
        ...Array.from({ length: map.floors }, (_, i) => map.floors - i),
      ];
      let goingDown = true;
      for (const n of route) {
        expect(v.number).toBe(n);
        const area = room(lib, h, v, 0);
        h = Hero.read(h.seal());
        v = JSON.parse(JSON.stringify(v));
        expect(room(lib, h, v, 0)).toEqual(area);
        if (area.kind === "floor") {
          const { floor } = area;
          expect(area.place.id).toBe(40000 + n);
          expect(area.place.floor).toEqual({ seed, quality: 221, number: n });
          const geom = terrain(rom, floor.asset, floor.pieces);
          const at = goingDown ? floor.up : floor.down;
          const pose = step(
            { ...at.point, yaw: at.yaw, target: at.yaw, speed: 0, moving: false },
            0,
            geom,
            blockers(h, floor),
          );
          reveal(lib, h, floor, pose);
          for (const [i, c] of floor.chests.entries()) {
            const p = { ...c.point, z: c.point.z - 4096, yaw: angle(0, 4096) };
            const before = h.seal();
            if (goingDown) {
              expect(() => openChest(h, floor, i, { ...p, z: p.z - 4096 }, items)).toThrow();
              expect(h.seal()).toEqual(before);
              const events = openChest(h, floor, i, p, items);
              expect(events[0]?.kind).toBe("opened");
              if (c.loot.type === 1) expect(events[1]).toEqual({ kind: "gold", amount: c.loot.value });
              if (c.loot.type === 2) expect(events[1]).toMatchObject({ item: c.loot.value });
              if (c.loot.type === 3) expect(events[1]).toEqual({ kind: "ambush", monster: c.loot.value });
              opened++;
            }
            expect(openChest(h, floor, i, p, items)).toEqual([{ kind: "searched", index: i }]);
            expect(blockers(h, floor)[i]).toMatchObject({ closed: false });
            if (!goingDown) expect(h.seal()).toEqual(before);
          }
        } else {
          expect(area.place.id).toBe(41001 + 100 * map.environment);
          expect(area.monster).toBe(map.monster);
          expect(area.defeated).toBe(false);
          const result = clear(lib, h, v, { ...victory, map: 1001 }, 345n);
          expect(result.reward?.kind).toBe("receivedMap");
          expect(readMap(h, 1)).toMatchObject({ kind: "legacy", boss: 1, level: 1 });
          expect(room(lib, h, v, 0)).toMatchObject({ defeated: true });
          goingDown = false;
        }
        const next = stairs(lib, h, v, goingDown ? "down" : "up", 0, v.seconds + 13);
        if (!next.visit) {
          const e = lib.entrance(readMap(h, 0).location);
          expect(next.map).toBe(e.map);
          expect(next.point.z).toBe(e.point.z + 8192);
          bury(h);
          follow(h, 0);
          expect(h.grottoResume.slice(512).every((x) => !x)).toBe(true);
          enter(lib, h, e.map, e.point, 0, 1);
          expect(h.grottoResume.slice(0, 512).every((x) => x === 255)).toBe(true);
          break;
        }
        v = next.visit;
      }
    }
    expect(seen.size).toBe(5);
    expect(opened).toBeGreaterThan(30);
  });
  test("legacy room, level cap and quick save selection", () => {
    const h = fresh(),
      { visit, area } = start(h, { kind: "legacy", id: 2, level: 99 });
    expect(area).toMatchObject({ kind: "boss", place: { id: 41101 }, defeated: false });
    expect(() => clear(lib, h, visit, { ...victory, offerExperience: true }, 12n)).toThrow();
    expect(clear(lib, h, visit, victory, 12n).best).toBe(true);
    const save = (map: number) => {
      const saved = exportCard(
        new Uint8Array(65536),
        h,
        { map, scene: { type: "field" }, fight: false, visit: "solo", controlled: true, visible: 1 },
        { kind: "quick", spot: { map, x: 0, y: 0, z: 0, facing: 0 } },
      );
      if (saved.kind !== "saved") throw Error(saved.reason);
      return importCard(saved.card).hero;
    };
    const resumed = save(area.place.id);
    expect(room(lib, resumed, visit, 0)).toMatchObject({ defeated: true });
    const outside = leave(lib, resumed, visit);
    expect(following(save(outside.map))).toBe(-1);
    expect(following(h)).toBe(0);
  });
  test("revealed cells against every heading of the scrolling minimap", () => {
    const h = fresh(),
      floor = lib.populate(lib.regular(27, 221), 1, 0);
    const expected = read(join(dir, "minimap.bin"));
    expect(expected.length).toBe(25736 * 32);
    for (let yaw = 0; yaw < 25736; yaw++) {
      h.grottoResume.fill(0, 0, 32);
      reveal(lib, h, floor, { yaw, x: 0x30000 + ((yaw * 317) & 0x7fff), z: 0x40000 + ((yaw * 59) & 0x7fff) });
      if (Buffer.compare(h.grottoResume.subarray(0, 32), expected.subarray(yaw * 32, yaw * 32 + 32)))
        throw Error(`Wrong minimap at angle ${yaw}`);
    }
  });
  test("full cold cards at every stop down and up a sixteen-floor map", () => {
    const before = read(join(dir, "before.sav"));
    let h = importCard(before).hero;
    const saves: string[] = JSON.parse(input("saves"));
    expect(saves.length).toBe(33);
    award(lib, h, 18987n, { kind: "regular", quality: 221, seed: 27 });
    follow(h, 0);
    const e = lib.entrance(readMap(h, 0).location);
    find(lib, h, e.map, e.point);
    let result: ReturnType<typeof stairs> = enter(lib, h, e.map, e.point, 0, 9);
    for (const [i, hash] of saves.entries()) {
      if (!result.visit) throw Error("Early exit");
      const { visit, area, point, yaw } = result;
      const save = exportCard(
        before,
        h,
        {
          map: area.place.id,
          scene: { type: "field" },
          fight: false,
          visit: "solo",
          controlled: true,
          visible: h.order.length,
        },
        { kind: "quick", spot: { ...point, map: area.place.id, facing: yaw } },
      );
      if (save.kind !== "saved") throw Error(save.reason);
      expect(String(Bun.hash.wyhash(save.card))).toBe(hash);
      h = importCard(save.card).hero;
      expect(h.map).toBe(area.place.id);
      result = stairs(lib, h, visit, i < 16 ? "down" : "up", 0, i + 1);
    }
    expect(result.visit).toBeNull();
  });
  test("walk to the boss and back with collision, boxes and restored movement", () => {
    const environments = new Set<number>();
    let steps = 0;
    for (const seed of [44, 131, 480, 3104, 6391]) {
      let h = fresh(),
        down = true;
      environments.add(lib.regular(seed, 2).environment);
      let arrival: ReturnType<typeof stairs> = start(h, { kind: "regular", quality: 2, seed });
      for (let moves = 0; arrival.visit && moves < 33; moves++) {
        const { visit, area, point, yaw } = arrival;
        if (area.kind === "boss") {
          down = false;
          clear(lib, h, visit, victory, 123n);
        } else {
          const { floor } = area,
            geom = terrain(rom, floor.asset, floor.pieces);
          const a = down ? floor.up : floor.down,
            b = down ? floor.down : floor.up;
          const source = a.x + 16 * a.z,
            dest = b.x + 16 * b.z;
          const paths = new Map<number, number[]>([[source, []]]);
          for (const [i, path] of paths)
            for (const d of [1, -1, 16, -16]) {
              const j = i + d;
              if (paths.has(j) || !geom.tiles?.has(j)) continue;
              paths.set(j, [...path, j]);
            }
          const path = paths.get(dest);
          if (!path) throw Error("Disconnected floor");
          const route = path.map((i) => ({ x: (i % 16) * 32768, z: (i >> 4) * 32768 }));
          route.push(b.point);
          let pose: Pose = { ...point, yaw, target: yaw, moving: false, speed: 0 },
            touched = false;
          for (const target of route) {
            for (let tick = 0; tick < 75; tick++) {
              const x = target.x - pose.x,
                z = target.z - pose.z;
              if (target !== b.point && Math.hypot(x, z) < 4800) break;
              const moved = walk(lib, h, floor, geom, pose, (angle(x, z) + 25736) % 25736);
              pose = moved.pose;
              steps++;
              if (steps % 60 === 0) {
                h = Hero.read(h.seal());
                pose = JSON.parse(JSON.stringify(pose));
              }
              if (moved.exit === (down ? "down" : "up")) {
                touched = true;
                break;
              }
            }
            if (touched) break;
          }
          expect(touched).toBe(true);
        }
        arrival = stairs(lib, h, visit, down ? "down" : "up", 0, steps);
      }
      expect(arrival.visit).toBeNull();
      expect(readMap(h, 0).state).toBe("cleared");
    }
    expect(environments.size).toBe(5);
    expect(steps).toBeGreaterThan(5000);
  });
}
