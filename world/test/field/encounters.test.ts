import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { fieldRoll, scripted } from "../../src/battle/encounter.ts";
import { readDay } from "../../src/clock.ts";
import {
  battleGroup,
  battleRows,
  battleZone,
  encounterGroups,
  pickGroup,
  pickMonster,
  readEncounters,
  special,
} from "../../src/field/encounters.ts";
import { mapList } from "../../src/field/map.ts";
import { program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "encounter groups, battle formations, weighted spawns and draw counts",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      c = ready(p, readFileSync(save)),
      data = readEncounters(p.rom);
    const g = c.game as typeof c.game & {
      RunFieldEncounterScript_0209bc98(
        groups: number,
        input: number,
        length: number,
        allocator: number,
        zone: number,
        chapter: number,
        step: number,
      ): void;
      ResetBattleEncounterGroups_0209af34(rows: number): void;
      RunBattleEncounterScript_0209af58(
        rows: number,
        input: number,
        length: number,
        allocator: number,
        groups: number,
      ): void;
      _ZN9GameState11SetDayTimerEf(state: number, t: number): void;
      PickFieldEncounterGroup_02073ec4(mask: number, groups: number): number;
      func_0207416c(out: number, id: number, bytes: number, length: number): void;
      GetBattleZoneId_0204bd7c(at: number): number;
      func_02099a68(list: number, map: number): number;
      func_0209bdc8(groups: number, period: number, mask: number): number;
      RollScriptedBattleId_ov017_021b8a34(rows: number, group: number, lead: number): number;
      func_02073fdc(group: number): number;
    };
    const groups = 0x800000,
      rows = groups + 256,
      field = groups + 0x1000,
      battle = field + 0x20000,
      seed = 0x20eef30;
    const cycle = readDay(p.rom, p.modules),
      f = p.rom.file("data/prm/encfld.bin"),
      b = p.rom.file("data/prm/encbtl.bin");
    c.memory.set(f, field);
    c.memory.set(b, battle);
    const u = (p: number) => c.view.getUint16(p, true),
      w = (p: number) => c.view.getUint32(p, true);
    for (const [map, mask] of mapList(p.rom).masks)
      expect(mask, String(map)).toBe(g.func_02099a68(state + 0x468, map));
    const input = p.rom.file("data/event/eventbattle.bin");
    c.memory.set(input, battle + 0x80000);
    for (const [id, formation] of data.scripts) {
      g.func_0207416c(groups, id, battle + 0x80000, input.length);
      expect(formation.groups, String(id)).toEqual(
        [0, 2, 4]
          .map((i) => ({ monster: u(groups + 2 + i), count: u(groups + 8 + i) }))
          .filter((g) => g.count),
      );
      expect(formation.zone & 65535).toBe(u(groups + 16));
    }
    for (let i = 0; i < 32768; i++) {
      c.view.setInt32(groups, i, true);
      expect(battleZone(i)).toBe(g.GetBattleZoneId_0204bd7c(groups));
    }
    let spawns = 0;
    for (const [zone, sections] of data.zones) {
      for (const time of new Set([101, 1901, ...sections.flatMap((s) => [s.start, s.end])])) {
        const chapter = Math.floor(time / 100),
          step = time % 100;
        c.memory.fill(0, groups, rows);
        g.RunFieldEncounterScript_0209bc98(groups, field, f.length, 0, zone, chapter, step);
        const list = encounterGroups(data, zone, { chapter, step });
        expect(list.length).toBe(w(groups + 192));
        for (const [i, group] of list.entries()) {
          const at = groups + 32 * i;
          expect([group.id, group.settings, group.monsters.length]).toEqual([u(at), w(at + 4), u(at + 2)]);
          for (const [j, m] of group.monsters.entries()) {
            const a = at + 8 + 4 * j;
            expect([m.id | (m.weight << 12) | (+m.extra << 15), m.scale]).toEqual([u(a), u(a + 2)]);
          }
        }
        g.ResetBattleEncounterGroups_0209af34(rows);
        g.RunBattleEncounterScript_0209af58(rows, battle, b.length, 0, groups);
        expect(battleRows(data, list), String(zone)).toEqual(c.memory.slice(rows, rows + 456));
        for (const night of [true, false]) {
          g._ZN9GameState11SetDayTimerEf(state, night ? 0 : cycle.day);
          const random = { seed: zone + time };
          c.view.setInt32(seed, random.seed, true);
          for (const mask of [0, 1, 2, 4, 8, 16, 32, 64, 128, 255]) {
            const override = g.func_0209bdc8(groups, night ? 0 : 2, mask);
            expect(battleGroup(list, night, mask)?.id).toBe(override ? u(override) : undefined);
            const group = pickGroup(list, mask, night, random),
              at = g.PickFieldEncounterGroup_02073ec4(mask, groups);
            expect(group?.id).toBe(at ? u(at) : undefined);
            if (group) {
              const id = pickMonster(group, random)?.id ?? -1;
              expect(id).toBe(g.func_02073fdc(at));
              const fixed = scripted(special(data, group.id, id), () => {
                const draw = fieldRoll(random.seed, 100);
                random.seed = draw.seed;
                return draw.value;
              });
              expect(fixed?.id ?? -1).toBe(g.RollScriptedBattleId_ov017_021b8a34(rows, group.id, id));
              spawns++;
            }
            expect(random.seed).toBe(w(seed));
          }
        }
      }
    }
    expect(spawns).toBeGreaterThan(0);
  },
  60000,
);
