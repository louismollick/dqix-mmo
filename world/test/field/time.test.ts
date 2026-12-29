import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { period } from "../../src/clock.ts";
import { advanceTime, area, arrive, phases, readPlaces } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
import { flags, program, ready, state } from "../kit/reference.ts";
import { restore } from "../restore.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "world time through indoor and outdoor rooms, held pages and stopped clocks",
  () => {
    const p = program(),
      c = ready(p, readFileSync(required(save))),
      data = readPlaces(p.rom, p.modules);
    const g = c.game as typeof c.game & {
      func_02099950(list: number, map: number): number;
      GetZone3D_02012fe4(): number;
      _ZN15LightingManager11GetInstanceEv(): number;
      _ZN9GameState11SetDayTimerEf(state: number, t: number): void;
      _ZNK9GameState11GetDayTimerEv(state: number): number;
      _ZNK9GameState12GetTimeOfDayEv(state: number): number;
      _ZN9GameState18SetDayTimerRunningEi(state: number, running: number): void;
      _ZNK9GameState12GetTickCountEv(state: number): number;
      SetFlag_0206df6c(flags: number, base: number, id: number, value: number): void;
      UpdateDayTimer_ov017_0218d0ec(resources: number): void;
    };
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const v = c.view,
      w = (a: number) => v.getInt32(a, true),
      set = (a: number, n: number) => v.setInt32(a, n, true);
    const resources = w(state),
      zone = g.GetZone3D_02012fe4(),
      light = g._ZN15LightingManager11GetInstanceEv();
    const queue = w(resources + 0x36fc),
      original = w(zone + 8);
    const ticks = g._ZNK9GameState12GetTickCountEv(state);
    expect(ticks).toBeGreaterThan(0);
    const card = () => required(p.writeQuickSave(c.memory) ?? undefined);
    const maps = new Map<number, number>();
    for (const id of data.list.authored.values()) maps.set(required(data.list.types.get(id)), id);
    let cases = 0,
      advances = 0;
    for (const id of maps.values()) {
      const room = area(data, id);
      for (const time of [data.cycle.morning, data.cycle.day, data.cycle.evening, data.cycle.length]) {
        for (const mode of ["free", "held", "stopped", "travel"]) {
          g._ZN9GameState11SetDayTimerEf(state, time - 0.01);
          g._ZN9GameState18SetDayTimerRunningEi(state, Number(mode !== "stopped"));
          set(light + 0x98, g._ZNK9GameState12GetTimeOfDayEv(state));
          g.SetFlag_0206df6c(flags, flags + 0x8c, 0x1140, 0);
          const start = card(),
            hero = Hero.read(start.subarray(slotSize));
          const trip = arrive(hero, data, room, {
            random: { seed: 15 },
            field: { hi: 68, lo: 73 },
            clock: { index: 0, seconds: 37 },
            tick: 23,
            cooldown: 1,
            repel: null,
            clockRunning: mode !== "stopped",
          });
          if (mode === "held") trip.pending = { kind: "reading", id: 2, page: "known", facing: 0, frames: 0 };
          if (mode === "travel") trip.scene = { type: "travel", map: id, entry: 1, mode: 121 };
          const restored = restore(trip);
          set(zone + 8, g.func_02099950(state + 0x468, id));
          const head = w(queue);
          set(queue, mode === "travel" || mode === "held" ? 0x800000 : 0);
          v.setUint8(0x800000, mode === "travel" ? 3 : 6);
          g.UpdateDayTimer_ov017_0218d0ec(resources);
          set(queue, head);
          set(zone + 8, original);
          const events = advanceTime(hero, data, restored, ticks, 0, true, 0);
          expect(restored.place.time).toBe(g._ZNK9GameState11GetDayTimerEv(state));
          expect(phases[period(hero, data.cycle)]).toBe(g._ZNK9GameState12GetTimeOfDayEv(state));
          if (events.length) advances++;
          start.set(hero.seal(), slotSize);
          expect(Buffer.compare(start, card())).toBe(0);
          cases++;
        }
      }
    }
    expect(cases).toBe(maps.size * 16);
    expect(advances).toBeGreaterThan(0);
  },
);
