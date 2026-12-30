import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { angle } from "@dqix/rom/contact";
import { Rom } from "@dqix/rom/rom";
import { type Pose, step, terrain } from "@dqix/rom/walk";
import { mapKey } from "@dqix/wire/collection";
import { openDatabase } from "../../../server/src/accounts.ts";
import { recordProgress } from "../../../server/src/collection.ts";
import { advance, choose, resolve, start as startBattle, wait } from "../../src/battle/battle.ts";
import { rules } from "../../src/battle/tables.ts";
import { required } from "../../src/battle/types.ts";
import { fieldButtons } from "../../src/field/trip.ts";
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
  replace,
  share,
} from "../../src/grotto/maps.ts";
import {
  blockers,
  clear,
  enter,
  finishBoss,
  leave,
  openChest,
  resume,
  reveal,
  room,
  stairs,
  type Visit,
  walk,
} from "../../src/grotto/visit.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { readItems } from "../../src/items.ts";
import { exportCard, importCard } from "../../src/save.ts";
import { field } from "../kit/items.ts";
import { atCounter, program, ready, state } from "../kit/reference.ts";
import { deep, restore } from "../restore.ts";

const dir = process.env.DQIX_GROTTO;
if (!dir) test.skip("grotto routes recordings", () => {});
else {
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
    const pending = award(lib, h, 333n, { kind: "legacy", id: 2, level: 3 });
    if (pending.kind !== "full") throw Error("Expected a pending reward");
    expect(() => replace(h, pending, 98)).toThrow();
    expect(h.seal()).toEqual(full);
    replace(h, pending, 4);
    expect(record(h, 98)).toEqual(Uint8Array.from(pending.pending));
    discard(h, 98);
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
              const restored = Hero.read(before);
              const rebuilt = room(lib, restored, restore(v), 0);
              if (rebuilt.kind !== "floor") throw Error("Missing floor");
              expect(openChest(restored, rebuilt.floor, i, restore(p), items)).toEqual(events);
              expect(restored.seal()).toEqual(h.seal());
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
  test("a grotto quick save keeps the log return and grounds the party before movement", () => {
    const p = program(),
      before = read(join(dir, "before.sav")),
      owner = importCard(before).hero;
    // A regular log is written at a counter. A portable return made
    // underground occupies the second slot and keeps the first intact.
    const log = exportCard(before, owner, atCounter(owner, "church"), {
      kind: "church",
      map: owner.returnMap,
    });
    if (log.kind !== "saved") throw Error(log.reason);
    const h = importCard(log.card).hero;
    expect(resume(lib, h)).toBeNull();
    const original = ready(p, log.card);
    expect(importCard(required(p.writeQuickSave(original.memory) ?? undefined)).hero.map).toBe(h.returnMap);
    award(lib, h, 18987n, { kind: "regular", quality: 221, seed: 27 });
    follow(h, 0);
    const entrance = lib.entrance(readMap(h, 0).location);
    find(lib, h, entrance.map, entrance.point);
    let at: ReturnType<typeof stairs> = enter(lib, h, entrance.map, entrance.point, 0, 9);
    for (let i = 0; i <= 16; i++) {
      if (!at.visit) throw Error("Early exit");
      if (i === 0 || i === 16) {
        const { point, yaw, area } = at,
          map = area.place.id;
        const field = {
          map,
          scene: { type: "field" },
          controlled: true,
          visit: "solo",
          fight: false,
          visible: h.order.length,
        } as const;
        expect(exportCard(log.card, h, field, { kind: "church", map }).kind).toBe("refused");
        const saved = exportCard(log.card, h, field, { kind: "quick", spot: { ...point, map, facing: yaw } });
        if (saved.kind !== "saved") throw Error(saved.reason);
        expect(Buffer.compare(saved.card.subarray(0, slotSize), log.card.subarray(0, slotSize))).toBe(0);
        const loaded = importCard(saved.card);
        expect(resume(lib, required(loaded.log ?? undefined))).toBeNull();
        const active = required(resume(lib, loaded.hero) ?? undefined);
        expect(restore(active.visit)).toEqual({ ...at.visit, seconds: loaded.hero.playTime });
        expect(active.area.kind).toBe(area.kind);
        const c = ready(p, saved.card);
        const native = () => importCard(required(p.writeQuickSave(c.memory) ?? undefined)).hero;
        expect(native().map).toBe(map);
        expect(loaded.hero.position).toEqual(native().position);
        if (active.area.kind === "floor") {
          const floor = active.area.floor,
            ground = lib.ground(floor.asset, floor.pieces);
          const start = required(loaded.hero.position ?? undefined);
          let pose: Pose = { ...start, yaw: start.facing, target: start.facing, moving: false, speed: 0 };
          if (!c.fieldStep) c.frame({ buttons: 0 });
          let previous = 0;
          for (const buttons of [16, 16, 16, 16, 0, 128, 128, 128, 0, 0]) {
            const camera = c.view.getUint32(state + 0x3b0, true);
            const pad = fieldButtons(buttons, previous, c.view.getInt32(camera + 112, true));
            previous = buttons;
            c.frame({ buttons });
            c.frame({ buttons });
            const moved = walk(lib, loaded.hero, floor, ground, restore(pose), pad.yaw);
            pose = moved.pose;
            expect(native().position).toEqual({ x: pose.x, y: pose.y, z: pose.z, facing: pose.yaw });
          }
        }
      }
      if (i < 16) at = stairs(lib, h, at.visit, "down", 0, i + 1);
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
      expect(resume(lib, h)?.visit).toEqual({ ...visit, seconds: h.playTime });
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
      const compare = deep || seed === 44;
      let other = Hero.read(h.seal()),
        saved = restore(arrival.visit);
      for (let moves = 0; arrival.visit && moves < 33; moves++) {
        const { visit, area, point, yaw } = arrival;
        if (area.kind === "boss") {
          down = false;
          const result = clear(lib, h, visit, victory, 123n);
          if (compare) expect(clear(lib, other, saved, victory, 123n)).toEqual(result);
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
          let restoredPose = restore(pose);
          for (const target of route) {
            for (let tick = 0; tick < 75; tick++) {
              const x = target.x - pose.x,
                z = target.z - pose.z;
              if (target !== b.point && Math.hypot(x, z) < 4800) break;
              const yaw = (angle(x, z) + 25736) % 25736;
              const moved = walk(lib, h, floor, geom, pose, yaw);
              if (compare) {
                other = Hero.read(other.seal());
                const next = walk(lib, other, floor, geom, restore(restoredPose), yaw);
                expect(next).toEqual(moved);
                expect(other.seal()).toEqual(h.seal());
                restoredPose = next.pose;
              }
              pose = moved.pose;
              steps++;
              if (!compare && steps % 60 === 0) {
                h = Hero.read(h.seal());
                pose = restore(pose);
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
        if (compare) {
          other = Hero.read(other.seal());
          const next = stairs(lib, other, restore(saved), down ? "down" : "up", 0, steps);
          expect(next).toEqual(arrival);
          expect(other.seal()).toEqual(h.seal());
          if (next.visit) saved = next.visit;
        }
      }
      expect(arrival.visit).toBeNull();
      expect(readMap(h, 0).state).toBe("cleared");
    }
    expect(environments.size).toBe(5);
    expect(steps).toBeGreaterThan(5000);
  });
  test("settle a complete regular and legacy fight, including both experience choices", () => {
    const table = rules(
      rom,
      code,
      JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
    );
    for (const legacy of [false, true]) {
      const h = importCard(read(join(dir, "party.sav"))).hero;
      for (let i = 0; i < h.order.length; i++) h.party(i).tactic = 5;
      const index = count(h);
      award(
        lib,
        h,
        20n,
        legacy ? { kind: "legacy", id: 2, level: 1 } : { kind: "regular", quality: 2, seed: 44 },
      );
      follow(h, index);
      const e = lib.entrance(readMap(h, index).location);
      find(lib, h, e.map, e.point);
      let trip = enter(lib, h, e.map, e.point, 0, 9);
      while (trip.area.kind === "floor") {
        const next = stairs(lib, h, trip.visit, "down", 0, 10);
        if (!next.visit) throw Error("Left on descent");
        trip = next;
      }
      const { monster, boss } = trip.area;
      h.map = trip.area.place.id;
      const seeds = { public: "1234567", battle: "abcdef", field: 2032183 };
      let b = startBattle(table, [h], {
        script: 1,
        lead: monster,
        boss,
        groups: [{ monster, count: 1 }],
        surprise: 0,
        seeds,
      });
      let saved = restore(b);
      for (let i = 0; i < 100 && !b.result; i++) {
        const prompt = wait(b);
        if (prompt.kind === "choose")
          for (const member of prompt.members) {
            const command = { member, kind: "attack" as const, target: 192 };
            b = choose(table, b, 0, command);
            saved = choose(table, restore(saved), 0, command);
            expect(saved).toEqual(b);
          }
        b = resolve(table, b);
        saved = resolve(table, restore(saved));
        expect(saved).toEqual(b);
        while (wait(b).kind === "action") {
          expect(wait(saved)).toEqual(wait(b));
          saved = advance(restore(saved));
          b = advance(b);
        }
        expect(saved).toEqual(b);
      }
      expect(b.result?.outcome).toBe("victory");
      const before = h.seal();
      for (const offer of legacy ? [true, false] : [false]) {
        const { result, completion, visit } = finishBoss(
          lib,
          table,
          [h],
          trip.visit,
          b,
          () => {},
          offer,
          23456n,
        );
        const restored = finishBoss(
          lib,
          table,
          [Hero.read(before)],
          restore(trip.visit),
          restore(saved),
          () => {},
          offer,
          23456n,
        );
        expect(restored.visit).toEqual(visit);
        expect(restored.completion).toEqual(completion);
        const summary = ({ participants, ...rest }: typeof result) => ({
          ...rest,
          participants: participants.map(({ hero, ...p }) => ({ ...p, save: hero.seal() })),
        });
        expect(summary(restored.result)).toEqual(summary(result));
        const { hero, events } = required(result.participants[0]);
        expect(events.some((e) => e.kind === "experience")).toBe(!offer);
        expect(readMap(hero, index).state).toBe("cleared");
        if (legacy)
          expect(readMap(hero, index)).toMatchObject({
            level: offer ? 2 : 1,
            turns: offer ? 0 : b.round.turns,
          });
        else expect(completion.reward?.kind).toBe("receivedMap");
        expect(room(lib, Hero.read(hero.seal()), visit, 0)).toMatchObject({ defeated: true });
        expect(() => finishBoss(lib, table, [hero], visit, b, () => {}, offer, 23456n)).toThrow();
        expect(h.seal()).toEqual(before);
      }
    }
  });
  test("zone exits, arrival positions and facing on both stair directions", () => {
    const exits: [number, number, number[], number][] = JSON.parse(input("exits"));
    expect(exits.length).toBe(1492);
    let i = 0;
    for (let seed = 1; seed <= 48; seed++) {
      const h = fresh();
      let result: ReturnType<typeof stairs> = start(h, { kind: "regular", quality: 221, seed });
      let down = true;
      while (result.visit) {
        const { visit, area, point, yaw } = result;
        if (area.kind === "boss") down = false;
        result = stairs(lib, h, visit, down ? "down" : "up", 0, i);
        expect([
          seed,
          area.place.id,
          [point.x, point.y, point.z, yaw],
          result.visit ? result.area.place.id : result.map,
        ]).toEqual(required(exits[i++]));
      }
    }
    expect(i).toBe(exits.length);
  });
  test("registry matches the save observer across copies, namesakes, duplicate clears and location changes", () => {
    const db = openDatabase(":memory:");
    const registry: Registry = {};
    const observe = (id: string, h: Hero) => {
      const card = new Uint8Array(65536);
      card.set(h.seal(), h.quick ? 32768 : 0);
      const expected = recordProgress(db, id, card).firsts.map(({ map, hero, name, discovery, clear }) => ({
        key: mapKey(map),
        owner: { id: hero, name },
        discovery,
        clear,
      }));
      expect(register(registry, id, h)).toEqual(expected);
      const rows = db
        .query<{ key: string; found: string | null; owner: string | null }, []>(
          "SELECT key,found,owner FROM maps",
        )
        .all();
      expect(rows.length).toBe(Object.keys(registry).length);
      for (const row of rows) {
        const entry = required(registry[row.key]);
        expect(entry.found).toBe(row.found);
        expect(entry.discoverer?.id ?? null).toBe(row.owner);
        const clears = db
          .query<{ id: string; name: string }, [string]>(
            "SELECT hero AS id,name FROM clears WHERE key=? ORDER BY rowid",
          )
          .all(row.key);
        expect(entry.clears).toEqual(clears);
      }
    };
    try {
      db.exec("INSERT INTO heroes(id,updated) VALUES ('a',0),('b',0)");
      const a = fresh(),
        b = fresh();
      for (const [i, request] of (
        [
          { kind: "regular", seed: 638, quality: 152 },
          { kind: "legacy", id: 9, level: 15 },
        ] as const
      ).entries()) {
        award(lib, a, 511n, request);
        observe("a", a);
        follow(a, i);
        const e = lib.entrance(readMap(a, i).location);
        find(lib, a, e.map, e.point);
        observe("a", a);
        const { visit } = enter(lib, a, e.map, e.point, 0, 9);
        visit.number = request.kind === "regular" ? lib.regular(request.seed, request.quality).floors + 1 : 1;
        clear(lib, a, visit, victory, 119n);
        share(a, i, b);
        observe("b", b);
        follow(b, i);
        find(lib, b, e.map, e.point);
        const other = enter(lib, b, e.map, e.point, 0, 9);
        other.visit.number = visit.number;
        clear(lib, b, other.visit, victory, 119n);
        observe("b", b);
        observe("a", a);
        observe("a", a);
      }
      award(lib, b, 446677n, { kind: "regular", seed: 638, quality: 152 });
      expect(readMap(b, 2).location).not.toBe(readMap(b, 0).location);
      observe("b", b);
      expect(Object.keys(registry)).toHaveLength(2);
    } finally {
      db.close();
    }
  });

  test("map labels in every firmware language", () => {
    const cases: [number, number, number, string][] = JSON.parse(input("language"));
    expect(cases.length).toBe(1280);
    for (let i = 1; i <= 5; i++) {
      const local = generation(rom, code, i);
      for (const [language, seed, q, hash] of cases)
        if (i === language)
          expect(String(Bun.hash.wyhash(JSON.stringify(local.regular(seed, q))))).toBe(hash);
    }
  });
  test("monster IDs from every environment and floor rank", () => {
    const cases: [number, number, number[]][] = JSON.parse(input("monsters"));
    expect(cases.length).toBe(60);
    const map = lib.regular(2255, 221);
    for (const [environment, rank, monsters] of cases)
      expect(lib.populate({ ...map, environment, rank }, 1, 77).monsters).toEqual(monsters);
  });
  test("every opened box leaves the same card as the original item and gold routines", () => {
    const { p, c, items, table } = field();
    const g = c.game as typeof c.game & {
      AddItem_0207d300(ctx: number, id: number, count: number, alive: number): number;
      func_0207d2c4(ctx: number, gold: number): number;
      func_020113a8(state: number, floor: number, index: number): void;
      func_02011408(state: number): void;
    };
    const ctx = 0x810000;
    c.view.setUint32(ctx + 44, table, true);
    const card = () => required(p.writeQuickSave(c.memory));
    g.func_02011408(state);
    const before = card();
    let h = Hero.read(before.subarray(slotSize));
    const expected = before.slice();
    let opened = 0;
    for (const seed of [1, 2, 3, 37, 69]) {
      const map = lib.regular(seed, 221);
      g.func_02011408(state);
      h.grottoResume.fill(0, 0x204);
      for (let n = 1; n <= map.floors; n++) {
        const floor = lib.populate(map, n, 123 + 13 * (n - 1));
        for (const [i, { point, loot }] of floor.chests.entries()) {
          g.func_020113a8(state, n, i);
          if (loot.type === 2) g.AddItem_0207d300(ctx, loot.value, 1, 0);
          if (loot.type === 1) g.func_0207d2c4(ctx, loot.value);
          const pose = { ...point, z: point.z - 4096, yaw: angle(0, 4096) };
          expect(openChest(h, floor, i, pose, items)[0]?.kind).toBe("opened");
          expected.set(h.seal(), slotSize);
          const after = card();
          expect(
            after.findIndex((b, j) => b !== expected[j]),
            `${seed}/${n}/${i}`,
          ).toBe(-1);
          h = Hero.read(expected.subarray(slotSize));
          opened++;
        }
      }
    }
    expect(opened).toBe(133);
  }, 60000);
}
