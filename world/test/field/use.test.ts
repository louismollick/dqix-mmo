import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { canHide } from "../../src/field/repel.ts";
import { evac } from "../../src/field/travel.ts";
import { area, arrive, readPlaces } from "../../src/field/trip.ts";
import { usePlace } from "../../src/field/use.ts";
import { readField } from "../../src/field.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { readHeroRules } from "../../src/stats.ts";
import { member, party, program, ready, state } from "../kit/reference.ts";

const cartridge = process.env.DQIX_CARTRIDGE;
test.skipIf(!cartridge || !process.env.DQIX_ROM)(
  "field menu pays once for successful concealment and Evac",
  () => {
    if (!cartridge) throw Error("Missing field card");
    const p = program(),
      data = readPlaces(p.rom, p.modules),
      field = readField(p.rom, readHeroRules(p.rom, data.items));
    const c = ready(p, readFileSync(join(cartridge, "field/inn/input.sav")));
    for (let i = 0; i < 240 && !(c.game.field_menu() & 1); i++) c.frame({ buttons: 0 });
    c.frame({ buttons: 0, menu: "open" });
    for (let i = 0; i < 120 && !c.fieldMenu?.ready; i++) c.frame({ buttons: 0 });
    expect(c.fieldMenu?.ready).toBeTrue();
    const g = c.game as typeof c.game & {
      func_02099950(list: number, map: number): number;
      _Z19GetCurrentTimestampv(): bigint;
      AddItemToBag_020a095c(party: number, id: number, count: number): number;
      UseFieldAction_ov002_02157d40(menu: number): void;
      UseFieldItem_ov002_02157634(menu: number): void;
    };
    const card = (c: ReturnType<typeof ready>) => {
      const bytes = p.writeQuickSave(c.memory);
      if (!bytes) throw Error("Missing card");
      return bytes;
    };
    const menu = 0x800000,
      zone = 0x20fb3f0,
      at = member(c, 0),
      v = c.view;
    const source = v.getInt32(0x21d83ac, true);
    g.AddItemToBag_020a095c(party, 0x5602, 2);
    v.setUint32(at + 0x950, 0, true);
    c.memory.fill(255, at + 0x8ec, at + 0x919);
    g.AddItemToBag_020a095c(party, 0x56f1, 2);
    const baseHero = Hero.read(card(c).subarray(slotSize));
    const baseline = c;
    for (const effect of ["hide", "escaping", "temple"]) {
      const escaping = effect !== "hide",
        itemId = escaping ? 0x56f1 : 0x5602,
        action = escaping ? 0xcd : 0xd9;
      for (const allowed of [false, true]) {
        const id = [...data.list.authored.values()].find(
          (id) =>
            (escaping ? !!evac(baseHero, data.travel, data.list, id, 0) : canHide(data.list, id)) === allowed,
        );
        if (id === undefined) throw Error("Missing area");
        const room = area(data, id);
        for (const mode of ["skill", "item", "noMP"]) {
          const c = baseline.copy(),
            v = c.view,
            game = c.game as typeof g;
          v.setUint16(zone, id, true);
          v.setUint16(zone + 4, data.list.groups.get(id) ?? 0, true);
          v.setInt32(zone + 8, game.func_02099950(state + 0x468, id), true);
          v.setUint16(at + 0x1e, mode === "noMP" ? 0 : 12, true);
          c.memory[state + 0x63dc] = effect === "temple" ? 1 : 0;
          const item = mode === "item";
          const choice = item
            ? ({ kind: "nativeItem", from: { member: "bag", item: itemId } } as const)
            : ({ kind: "nativeSpell", member: 0, action } as const);
          let start = card(c);
          if (escaping) {
            // Evac suspends to read the exit script. Use the real menu and
            // capture the card immediately before the confirming frame.
            c.frame({ buttons: 0, menu: choice });
            for (let i = 0; i < 180 && v.getInt32(source + 0x1bb8, true) !== 0x26; i++) {
              start = card(c);
              c.frame({ buttons: 0 });
            }
            expect(v.getInt32(source + 0x1bb8, true)).toBe(0x26);
          }
          const hero = Hero.read(start.subarray(slotSize));
          const trip = arrive(hero, data, room, {
            random: { seed: 0 },
            spawning: { random: { seed: 1 }, elapsed: 0 },
            cooldown: 0,
            repel: null,
            field: { hi: 0, lo: 0 },
            clock: { index: 0, seconds: 60 },
            tick: 0,
          });
          const stamp = Number(game._Z19GetCurrentTimestampv()) + 1;
          const result = usePlace(hero, field, data, trip, choice, stamp);
          if (!escaping) {
            c.memory.copyWithin(menu, source, source + 0x2550);
            v.setInt32(menu + 0x1bb8, item ? 6 : 0x11, true);
            c.memory[menu + 0x1c20] = item ? 4 : 0;
            v.setUint16(menu + 0x1c22, itemId, true);
            v.setUint16(menu + 0x1c26, action, true);
            if (item) game.UseFieldItem_ov002_02157634(menu);
            else game.UseFieldAction_ov002_02157d40(menu);
          }
          const label = JSON.stringify({ effect, id, mode, allowed, result });
          if (escaping) {
            expect(trip.pending?.kind === "travel", label).toBe(allowed && mode !== "noMP");
            expect(hero.realm, label).toBe(v.getUint8(state + 0x63dc));
            if (trip.pending?.kind === "travel") {
              const entry = state + 0x3f8;
              const { map, point, yaw } = trip.pending.arrival;
              expect([map, point.x, point.y, point.z, yaw], label).toEqual([
                v.getUint16(entry, true),
                v.getInt32(entry + 16, true),
                v.getInt32(entry + 20, true),
                v.getInt32(entry + 24, true),
                v.getInt16(entry + 28, true),
              ]);
              expect(usePlace(hero, field, data, JSON.parse(JSON.stringify(trip)), choice, stamp)).toEqual([
                { kind: "refused", reason: "busy" },
              ]);
            }
          } else {
            expect(!!trip.repel, label).toBe(allowed && mode !== "noMP");
            expect(!!trip.repel, label).toBe(!!c.memory[at + 0x56c]);
            if (trip.repel) {
              expect(trip.repel.source, label).toBe(c.memory[at + 0x56d] ? "item" : "skill");
              expect(trip.repel.since, label).toBe(Number(v.getBigUint64(at + 0x480, true)));
            }
          }
          const expected = start.slice();
          expected.set(hero.seal(), slotSize);
          expect(Buffer.compare(expected, card(c)), label).toBe(0);
        }
      }
    }
  },
  30000,
);
