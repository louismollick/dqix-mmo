import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { rules } from "../../src/battle/tables.ts";
import { encounterGroups } from "../../src/field/encounters.ts";
import { formation, leaveFight } from "../../src/field/fight.ts";
import { shipContact } from "../../src/field/ship.ts";
import { area, arrive, ground, readPlaces } from "../../src/field/trip.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
import { field } from "../kit/items.ts";
import { flags, state } from "../kit/reference.ts";
import { restore } from "../restore.ts";

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "ship requests, formation and both random streams against the original",
  () => {
    const { c, p } = field(),
      v = c.view;
    const data = readPlaces(p.rom, p.modules),
      room = area(data, 10000);
    const lib = rules(
      p.rom,
      new WebAssembly.Module(readFileSync(new URL("../../build/rules.wasm", import.meta.url))),
      JSON.parse(readFileSync(new URL("../../build/rules.json", import.meta.url), "utf8")),
    );
    const g = c.game as typeof c.game & {
      SetFlag_0206df6c(flags: number, base: number, id: number, value: number): void;
      TryStartShipEncounter_ov017_02196c4c(resources: number): number;
      _Z11GetBTRandomv(): number;
      RunFieldEncounterScript_0209bc98(
        groups: number,
        file: number,
        length: number,
        allocator: number,
        map: number,
        chapter: number,
        step: number,
      ): void;
      ResetBattleEncounterGroups_0209af34(rows: number): void;
      RunBattleEncounterScript_0209af58(
        rows: number,
        file: number,
        length: number,
        allocator: number,
        groups: number,
      ): void;
      func_0209b448(rows: number, group: number, out: number, zone: number): void;
    };
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const w = (p: number) => v.getUint32(p, true),
      u = (p: number) => v.getUint16(p, true),
      put = (p: number, n: number) => v.setUint32(p, n, true);
    const resources = w(state),
      zone = 0x20fb3f0,
      ship = 0x800000,
      seed = 0x20eef30,
      pub = g._Z11GetBTRandomv(),
      manager = w(resources + 0x3718);
    const input = ship + 0x10000,
      out = ship + 0x1000,
      active = w(resources + 0x36f8),
      rows = active + 0x124;
    const card = () => required(p.writeQuickSave(c.memory) ?? undefined);
    const story = Hero.read(card().subarray(slotSize)).story;
    const groups = encounterGroups(data.encounters, room.id, story);
    const fld = p.rom.file("data/prm/encfld.bin"),
      btl = p.rom.file("data/prm/encbtl.bin");
    put(state + 0x32c, ship);
    v.setUint16(active, room.id, true);
    c.memory.fill(0, active + 0x60, rows);
    c.memory.set(fld, input);
    g.RunFieldEncounterScript_0209bc98(
      active + 0x60,
      input,
      fld.length,
      0,
      room.id,
      story.chapter,
      story.step,
    );
    c.memory.set(btl, input);
    g.ResetBattleEncounterGroups_0209af34(rows);
    g.RunBattleEncounterScript_0209af58(rows, input, btl.length, 0, active + 0x60);
    const snapshot = c.memory.slice();
    let fights = 0;
    for (const { id } of [...groups, { id: 999 }])
      for (let i = 0; i < 34; i++) {
        c.memory.set(snapshot);
        const surface =
          (Math.trunc(id / 100) | ((Math.trunc(id / 10) % 10) << 5) | ((id % 10) << 10) | 0x8000) >>> 0;
        put(ship + 0x118, surface);
        g.SetFlag_0206df6c(flags, flags + 0x8c, 0x2b, +(i !== 0));
        put(zone + 0x2794, i === 1 ? 1 : i === 2 ? 0 : -i);
        const start = card(),
          h = Hero.read(start.subarray(slotSize));
        const trip = arrive(h, data, room, {
          random: { seed: 15 },
          field: { hi: 68, lo: 73 },
          clock: { index: 1, seconds: 37 },
          tick: 23,
          cooldown: 1,
          repel: null,
        });
        trip.random.seed = 0x183794 + i * 13568;
        trip.field.lo = 0xe7a6df10 + i * 127;
        trip.field.hi = 0x51e6 + 13 * i;
        put(seed, trip.random.seed);
        put(pub, trip.field.lo);
        put(pub + 4, trip.field.hi);
        const due = g.TryStartShipEncounter_ov017_02196c4c(resources);
        trip.pending = shipContact(h, trip.field, surface);
        expect(Number(!!trip.pending)).toBe(due);
        expect(h.seaSteps).toBe(v.getInt32(zone + 0x2794, true));
        expect([trip.field.lo, trip.field.hi]).toEqual([w(pub), w(pub + 4)]);
        start.set(h.seal(), slotSize);
        expect(Buffer.compare(start, card())).toBe(0);
        if (!trip.pending) continue;
        const group = u(manager + 0x44);
        expect(trip.pending.group).toBe(group);
        const live = restore(trip);
        const hit = formation(h, data, live, lib, 1000n);
        expect(Number(hit.surprise)).toBe(v.getUint8(manager + 0x51));
        c.memory.fill(0, out, out + 12);
        g.func_0209b448(rows, group, out, active);
        expect(hit.groups).toEqual(
          [0, 2, 4].map((i) => ({ monster: u(out + i), count: u(out + 6 + i) })).filter((a) => a.count),
        );
        expect(hit.seeds.field).toBe(w(seed));
        expect(hit.seeds.public).toBe(v.getBigUint64(pub, true).toString(16));
        const done = restore(live);
        leaveFight(done, hit.seeds.public, {
          kind: "cleared",
          seed: hit.seeds.field,
          elapsedTicks: 0,
          geom: ground(h, data, room, done),
        });
        expect(done.pending).toBeNull();
        fights++;
      }
    expect(fights).toBe((groups.length + 1) * 32);
  },
  60000,
);
