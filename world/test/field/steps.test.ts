import { expect, test } from "bun:test";
import { stepEffects, walkingGear } from "../../src/field/steps.ts";
import { area, arrive, readPlaces } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { field } from "../kit/items.ts";
import { member, state } from "../kit/reference.ts";

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "walking recovery, poison and four floor hazards preserve their counters through stops and saves",
  () => {
    const { p, c } = field(),
      data = readPlaces(p.rom, p.modules),
      v = c.view;
    const g = c.game as typeof c.game & {
      func_0208af78(effects: number): void;
      func_0208b494(effects: number): void;
      func_0208b088(effects: number): number;
      CountWalkingHPRecoveryEquipment_020852a4(member: number): number;
      CountWalkingMPRecoveryEquipment_02085318(member: number): number;
      func_020855d0(member: number): number;
    };
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const w = (a: number) => v.getInt32(a, true);
    const card = () => {
      const bytes = p.writeQuickSave(c.memory);
      if (!bytes) throw Error("No card");
      return bytes;
    };
    const at = 0x02108f0c;
    const start = Hero.read(card().subarray(slotSize));
    const options = [...data.walking.gear].filter(
      ([id, bits]) => data.items.get(id)?.gear && bits & ((1 << 14) | (1 << 15) | (1 << 22)),
    );
    expect(options.length).toBeGreaterThan(0);
    const order = Array.from(start.order);
    const room = area(data, start.map);
    const enabled = [...data.list.monsterZones][0];
    const disabled = [...data.list.maps.keys()].find((id) => !data.list.monsterZones.has(id));
    if (enabled === undefined || disabled === undefined) throw Error("Missing test maps");
    const counts = new Set<number>();
    for (const sample of [null, ...options]) {
      const record = member(c, 0);
      // Give the original and the new rule the same equipped row. The original
      // keeps its battle parameters separately from the display equipment.
      for (let i = 0; i < 8; i++) {
        const index = c.memory[0x020e8b49 + i * 2] ?? 0;
        v.setInt16(record + 0x1ac + 32 * index, -1, true);
        v.setInt32(record + 0x2f4 + 44 * i, 0, true);
      }
      if (sample) {
        v.setInt16(record + 0x1ac + 32 * 8, sample[0], true);
        v.setUint32(record + 0x2f4, sample[1], true);
      }
      start.party(order.indexOf(0)).equipment.fill(-1);
      if (sample) start.party(order.indexOf(0)).equipment[7] = sample[0];
      const gear = walkingGear(start.party(order.indexOf(0)), data.walking.gear);
      expect(gear).toEqual({
        hp: g.CountWalkingHPRecoveryEquipment_020852a4(record),
        mp: g.CountWalkingMPRecoveryEquipment_02085318(record),
        safe: !!g.func_020855d0(record),
      });
    }
    for (const mode of [0, 14, 15, 22]) {
      const sample = options.find(([, bits]) => bits & (1 << mode));
      if (mode && !sample) throw Error("Missing gear");
      const record = member(c, 0);
      v.setInt16(record + 0x1ac + 32 * 8, mode && sample ? sample[0] : -1, true);
      v.setUint32(record + 0x2f4, mode && sample ? sample[1] : 0, true);
      for (const id of order) {
        const obj = w(state + 8 + 4 * id),
          status = w(obj + 0x130);
        v.setUint32(status, 2, true);
        // Exercise both the one-HP floor and the full cost of later hazards.
        v.setUint16(status + 4, mode === 0 ? 90 : 18, true);
        v.setUint16(status + 6, 0, true);
      }
      const worn = new Int16Array(c.memory.buffer, record + 0x488, 10);
      worn.fill(-1);
      if (sample && mode) worn[7] = sample[0];
      v.setUint16(0x20fb3f0, room.id, true);
      const before = card(),
        hero = Hero.read(before.subarray(slotSize));
      expect(hero.party(order.indexOf(0)).equipment).toEqual(worn);
      const trip = arrive(hero, data, room, {
        random: { seed: 0 },
        spawning: { random: { seed: 1 }, elapsed: 0 },
        cooldown: 0,
        repel: null,
        field: { hi: 0, lo: 0 },
        clock: { index: 0, seconds: 60 },
        tick: 0,
      });
      g.func_0208af78(at);
      for (let t = 0; t < 500; t++) {
        const moving = t % 37 > 2 && t % 37 !== 4 && t % 37 !== 7 && t % 37 !== 11;
        trip.place.id = t >= 360 && t < 420 ? disabled : enabled;
        c.memory[at + 0x9c] = Number(trip.place.id === enabled);
        v.setUint16(0x20fb3f0, trip.place.id, true);
        if (t === 213) {
          g.func_0208b494(at);
          trip.steps.protectedMap = trip.place.id;
        }
        if (t === 240) {
          c.memory[at + 0xa8] = 7;
          trip.steps.trigger = 7;
        }
        trip.leader.speed = moving ? 212 : 0;
        for (const [i, id] of order.entries()) {
          const obj = w(state + 8 + 4 * id);
          v.setInt16(obj + 0xb2, trip.leader.speed, true);
          const floor = (Math.floor(t / 48) + i) % 5;
          const pose = i ? trip.companions[i - 1]?.pose : trip.leader;
          if (!pose) throw Error("Missing party pose");
          pose.surface = [floor << 16, 0];
          v.setUint32(obj + 0x114, floor << 16, true);
        }
        const expected = c.memory.slice(at, at + 0xb4);
        const events = stepEffects(hero, data, trip);
        for (const e of events) if (e.kind === "damage" && e.amount > 0) counts.add(e.hazard);
        const steps = trip.steps;
        expected.set(steps.hp, 0x94);
        expected.set(steps.mp, 0x98);
        expected[0x20] = Number(trip.place.id === disabled);
        expected[0xa8] = steps.trigger;
        const counters = new DataView(expected.buffer, expected.byteOffset);
        counters.setInt32(0xac, steps.protectedMap ?? -1, true);
        counters.setInt32(0xb0, Number(steps.protectedMap !== null), true);
        for (const [i, h] of steps.hazards.entries()) {
          const offset = i === 0 ? 4 : 0x24 + 28 * (i - 1);
          expected.set(
            h.counters.map((c) => c.elapsed),
            offset + 7,
          );
          expected.set(
            h.counters.map((c) => c.run),
            offset + 24,
          );
        }
        g.func_0208b088(at);
        const label = JSON.stringify({ mode, t, events });
        expect(c.memory.slice(at, at + 0xb4), label).toEqual(expected);
        for (const [i, id] of order.entries()) {
          const status = w(w(state + 8 + 4 * id) + 0x130);
          expect([hero.party(i).stat("hp"), hero.party(i).stat("mp")], label).toEqual([
            v.getUint16(status + 4, true),
            v.getUint16(status + 6, true),
          ]);
        }
        if (t % 13 === 0) trip.steps = JSON.parse(JSON.stringify(steps));
      }
      v.setUint16(0x20fb3f0, room.id, true);
      before.set(hero.seal(), slotSize);
      expect(Buffer.compare(before, card())).toBe(0);
    }
    expect(counts.size).toBe(5);
  },
  30000,
);
