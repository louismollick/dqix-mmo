import { expect, test } from "bun:test";
import { Q } from "@dqix/rom/contact";
import { approachShore, sailed, voyage } from "../../src/field/ship.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { field } from "../kit/items.ts";
import { state } from "../kit/reference.ts";

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "ship distance, encounter steps and sustained approaches to shore",
  () => {
    const { p, c } = field(),
      v = c.view;
    const g = c.game as typeof c.game & {
      func_020a7ce0(at: number): void;
      func_020a7d74(at: number, map: number, kind: number): number;
      _ZNK9GameState12GetTickCountEv(state: number): number;
    };
    const card = () => {
      const bytes = p.writeQuickSave(c.memory);
      if (!bytes) throw Error("No card");
      return bytes;
    };
    const at = 0x800000,
      zone = 0x20fb3f0,
      map = at + 0x200,
      kind = map + 4;
    const w = (p: number) => v.getInt32(p, true),
      put = (p: number, n: number) => v.setInt32(p, n, true);
    const vector = (p: number) => ({ x: w(p), y: w(p + 4), z: w(p + 8) });
    const ticks = g._ZNK9GameState12GetTickCountEv(state);
    put(zone + 0x2794, 91);
    const before = card(),
      hero = Hero.read(before.subarray(slotSize));
    let ship = voyage(hero);
    expect(hero.ship.point).toEqual(vector(zone + 0x2774));
    expect(hero.ship.yaw).toBe(w(zone + 0x2780));
    expect(hero.ship.map).toBe(v.getUint16(zone + 0x2786, true));
    expect(hero.ship.feature).toBe(v.getInt16(zone + 0x2784, true));
    expect(hero.ship.atSea).toBe(!!c.memory[zone + 0x2788]);
    c.memory.copyWithin(at + 0x144, zone + 0x2774, zone + 0x2780);
    for (let i = 0; i < 2048; i++) {
      const { pose } = ship;
      pose.x += i % 15 === 0 ? 0 : ((i * 131) % 1700) - 850;
      pose.y += (i % 3) - 1;
      pose.z += i % 71 === 0 ? 7 * Q : ((i * 71) % 1500) - 750;
      put(at + 0x44, pose.x);
      put(at + 0x48, pose.y);
      put(at + 0x4c, pose.z);
      sailed(hero, ship);
      g.func_020a7ce0(at);
      expect([ship.previous, ship.distance, hero.seaSteps], String(i)).toEqual([
        vector(at + 0x144),
        w(at + 0x150),
        w(zone + 0x2794),
      ]);
      if (i % 11 === 0) ship = JSON.parse(JSON.stringify(ship));
    }
    before.set(hero.seal(), slotSize);
    expect(Buffer.compare(before, card())).toBe(0);
    let landings = 0;
    for (let i = 0; i < 4096; i++) {
      const heading = (i * 23) % 25736;
      const surface = (((i % 3) << 26) | ((i % 31) << 21) | ((i * 47) & 0x7fff)) >>> 0;
      const normal = { x: ((i * 17) % 8192) - Q, y: 0, z: ((i * 73) % 8192) - Q };
      const moving = i % 19 !== 0,
        collides = i % 29 !== 0;
      ship.pose.yaw = heading;
      ship.pushes = 40 - (i % 4);
      put(at + 0x54, heading);
      put(at + 0x134, Number(moving));
      put(at + 0x138, ship.pushes);
      c.memory[at + 0xe0] = collides ? 64 : 0;
      put(at + 0x11c, surface);
      put(at + 0x108, normal.x);
      put(at + 0x110, normal.z);
      const request = approachShore(ship, moving, ticks, collides ? { normal, surface } : undefined);
      const hit = g.func_020a7d74(at, map, kind);
      expect([request, ship.pushes], String(i)).toEqual([
        hit ? (w(kind) === 1 ? 0x76c : w(map)) : null,
        w(at + 0x138),
      ]);
      if (hit) landings++;
    }
    expect(landings).toBeGreaterThan(0);
  },
);
