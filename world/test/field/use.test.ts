import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { canHide } from "../../src/field/repel.ts";
import { changeArea, fieldStory, landScene } from "../../src/field/scene.ts";
import { evac, zoomList } from "../../src/field/travel.ts";
import { area, arrive, quickSave, readPlaces } from "../../src/field/trip.ts";
import { chooseZoom, usePlace } from "../../src/field/use.ts";
import { readField } from "../../src/field.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { readHeroRules } from "../../src/stats.ts";
import { counterStory, flags, member, party, program, ready, state } from "../kit/reference.ts";
import { restore } from "../restore.ts";

const cartridge = process.env.DQIX_CARTRIDGE;
function initial() {
  return {
    random: { seed: 0 },
    cooldown: 0,
    repel: null,
    field: { hi: 0, lo: 0 },
    clock: { index: 0, seconds: 60 },
    tick: 0,
  };
}
function openMenu() {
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
    SetFlag_0206df6c(flags: number, base: number, id: number, value: number): void;
    func_02099950(list: number, map: number): number;
    _Z19GetCurrentTimestampv(): bigint;
    AddItemToBag_020a095c(party: number, id: number, count: number): number;
    UseFieldAction_ov002_02157d40(menu: number): void;
    func_0208b494(effects: number): void;
    UpdateTeleportDestinationListWindow_ov002_02165b44(menu: number): void;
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
  return { p, data, field, baseline: c, g, card, menu, zone, at, source };
}
test.skipIf(!cartridge || !process.env.DQIX_ROM)(
  "field menu pays once for successful concealment and Evac",
  () => {
    const { data, field, baseline, g, card, menu, zone, at, source } = openMenu();
    const baseHero = Hero.read(card(baseline).subarray(slotSize));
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
          const trip = arrive(hero, data, room, initial());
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

test.skipIf(!cartridge || !process.env.DQIX_ROM)(
  "Zoom holds the source until confirmation and moves only an unlocked ship",
  () => {
    const { data, field, baseline, g, card, zone, source } = openMenu();
    g.AddItemToBag_020a095c(party, 0x5603, 2);
    for (const d of data.travel.destinations) g.SetFlag_0206df6c(flags, flags + 0x8c, 0x200 + d.id, 1);
    const choiceItem = { kind: "nativeItem", from: { member: "bag", item: 0x5603 } } as const;
    const choiceSpell = { kind: "nativeSpell", member: 0, action: 0xca } as const;
    // The spell diverts before even building a destination list.
    {
      const c = baseline.copy(),
        game = c.game as typeof g,
        v = c.view;
      c.memory[state + 0x63dc] = 1;
      const start = card(c),
        hero = Hero.read(start.subarray(slotSize));
      const trip = arrive(hero, data, area(data, hero.map), initial());
      const result = usePlace(hero, field, data, trip, choiceSpell, 0);
      c.memory[source + 0x1c20] = 0;
      v.setInt32(source + 0x1bb8, 0x11, true);
      v.setUint16(source + 0x1c26, choiceSpell.action, true);
      game.UseFieldAction_ov002_02157d40(source);
      const event = result[0];
      if (event?.kind !== "travel") throw Error("Expected temple");
      expect(event.arrival.map).toBe(v.getUint16(state + 0x3f8, true));
      start.set(hero.seal(), slotSize);
      expect(Buffer.compare(start, card(c))).toBe(0);
    }
    for (const mode of [0, 1, 2, "locked"] as const) {
      const id = [...data.list.authored.values()].find(
        (id) => data.list.teleport.get(id) === (mode === "locked" ? 2 : mode),
      );
      if (id === undefined) throw Error("Missing Zoom mode");
      const room = area(data, id);
      for (const choice of [choiceSpell, choiceItem])
        for (const ship of [0, 1]) {
          const c = baseline.copy(),
            v = c.view,
            game = c.game as typeof g;
          game.SetFlag_0206df6c(flags, flags + 0x8c, 0x2b, ship);
          game.SetFlag_0206df6c(flags, flags + 0x8c, 0x113a, Number(mode === "locked"));
          v.setUint16(zone, id, true);
          v.setUint16(zone + 4, data.list.groups.get(id) ?? 0, true);
          v.setInt32(zone + 8, game.func_02099950(state + 0x468, id), true);
          c.frame({ buttons: 0, menu: choice });
          const page = () => v.getInt32(source + 0x1bb8, true);
          for (let i = 0; i < 180 && (page() !== 0x14 || v.getInt32(source + 0x1bc0, true) !== 1); i++)
            c.frame({ buttons: 0 });
          expect(page()).toBe(0x14);
          const index = ship ? 2 : 0;
          for (let i = 0; i < 12; i++) {
            c.frame({ buttons: 0 });
            if (game.field_pick(0x14, index) === 1) break;
          }
          expect(game.field_pick(0x14, index)).toBe(1);
          // Confirm in the native window itself, without advancing another
          // unrelated gathering timer on the same frame.
          const start = card(c);
          v.setUint32(0x02114e30, 1, true);
          game.UpdateTeleportDestinationListWindow_ov002_02165b44(source);
          expect(v.getInt32(source + 0x1bbc, true)).toBe(
            mode === 1 || mode === 2 ? 0x2b : choice.kind === "nativeItem" ? 5 : 0x11,
          );
          expect(page()).toBe(0x26);
          const hero = Hero.read(start.subarray(slotSize)),
            trip = arrive(hero, data, room, initial());
          const dest = zoomList(hero, data.travel)[index];
          if (!dest) throw Error("Missing destination");
          expect(usePlace(hero, field, data, trip, choice, 0)[0]?.kind).toBe("zoom");
          const restore = (): typeof trip => JSON.parse(JSON.stringify(trip));
          expect(chooseZoom(hero, field, data, restore(), null)).toEqual([]);
          expect(chooseZoom(hero, field, data, restore(), -1)).toEqual([
            { kind: "refused", reason: "choice" },
          ]);
          expect(Buffer.compare(hero.seal(), start.subarray(slotSize, slotSize * 2))).toBe(0);
          const saved = restore();
          const result = chooseZoom(hero, field, data, saved, dest.id);
          const label = JSON.stringify({ id, mode, choice, ship, result });
          expect(result[0]?.kind, label).toBe(mode === 2 ? "travel" : mode === 1 ? "ceiling" : "refused");
          expect(chooseZoom(hero, field, data, saved, dest.id)).toEqual([
            { kind: "refused", reason: "busy" },
          ]);
          const event = result[0];
          if (event?.kind === "travel") {
            const { map, point, yaw } = event.arrival,
              entry = state + 0x3f8;
            expect([map, point.x, point.y, point.z, yaw], label).toEqual([
              v.getUint16(entry, true),
              v.getInt32(entry + 16, true),
              v.getInt32(entry + 20, true),
              v.getInt32(entry + 24, true),
              v.getInt16(entry + 28, true),
            ]);
          }
          const expected = start.slice();
          expected.set(hero.seal(), slotSize);
          expect(Buffer.compare(expected, card(c)), label).toBe(0);
        }
    }
  },
  30000,
);

test.skipIf(!cartridge || !process.env.DQIX_ROM)(
  "Safe Passage charges on cast and protects only the current map",
  () => {
    const { data, field, baseline, g, card, source, at } = openMenu();
    for (const mp of [0, 1, 2, 9]) {
      const c = baseline.copy(),
        v = c.view,
        game = c.game as typeof g;
      v.setUint16(at + 0x1e, mp, true);
      const before = card(c),
        hero = Hero.read(before.subarray(slotSize));
      const trip = arrive(hero, data, area(data, hero.map), initial());
      const result = usePlace(hero, field, data, trip, { kind: "nativeSpell", member: 0, action: 0xce }, 0);
      c.memory[source + 0x1c20] = 0;
      v.setInt32(source + 0x1bb8, 0x11, true);
      v.setUint16(source + 0x1c26, 0xce, true);
      game.UseFieldAction_ov002_02157d40(source);
      // The effect task runs this after closing the menu.
      const queued = v.getInt32(source + 0x1bbc, true) === 0x2b;
      if (queued) game.func_0208b494(0x02108f0c);
      expect(result[0]?.kind === "safePassage").toBe(queued);
      expect(trip.steps.protectedMap).toBe(
        v.getInt32(0x02108f0c + 0xb0, true) ? v.getInt32(0x02108f0c + 0xac, true) : null,
      );
      before.set(hero.seal(), slotSize);
      expect(Buffer.compare(before, card(c))).toBe(0);
    }
  },
);

test.skipIf(!cartridge || !process.env.DQIX_ROM || !process.env.DQIX_STORY_TRIAL)(
  "Evac, the temple override and Zoom from menu input to the first arrival pose",
  () => {
    const { p, data, field, baseline, g, card, zone, at, source } = openMenu();
    const base = counterStory(p, "M03D0");
    g.AddItemToBag_020a095c(party, 0x5603, 2);
    for (const d of data.travel.destinations) g.SetFlag_0206df6c(flags, flags + 0x8c, 0x200 + d.id, 1);
    for (const mode of ["evac", "temple", "zoom"]) {
      const c = baseline.copy(),
        game = c.game as typeof g,
        v = c.view;
      const w = (a: number) => v.getInt32(a, true),
        u = (a: number) => v.getUint16(a, true);
      const ahead = Hero.read(card(c).subarray(slotSize));
      const map = [...data.list.authored.values()].find((id) =>
        mode === "zoom" ? data.list.teleport.get(id) === 2 : !!evac(ahead, data.travel, data.list, id, 0),
      );
      if (map === undefined) throw Error("No usable source");
      v.setUint16(zone, map, true);
      v.setUint16(zone + 4, data.list.groups.get(map) ?? 0, true);
      v.setInt32(zone + 8, game.func_02099950(state + 0x468, map), true);
      game.SetFlag_0206df6c(flags, flags + 0x8c, 0x2b, 0);
      game.SetFlag_0206df6c(flags, flags + 0x8c, 0x113a, 0);
      v.setUint16(at + 0x1e, 12, true);
      c.memory[state + 0x63dc] = mode === "temple" ? 1 : 0;
      const choice = {
        kind: "nativeItem",
        from: { member: "bag", item: mode === "zoom" ? 0x5603 : 0x56f1 },
      } as const;
      const start = card(c),
        hero = Hero.read(start.subarray(slotSize));
      let trip = arrive(hero, data, area(data, map), {
        ...initial(),
        random: { seed: 40 },
        field: { hi: 75, lo: 43 },
        clock: { index: 0, seconds: 23 },
        tick: 21,
      });
      trip.steps.protectedMap = map;
      usePlace(hero, field, data, trip, choice, 0);
      c.frame({ buttons: 0, menu: choice });
      if (mode === "zoom") {
        for (let i = 0; i < 200 && (w(source + 0x1bb8) !== 0x14 || w(source + 0x1bc0) !== 1); i++)
          c.frame({ buttons: 0 });
        for (let i = 0; i < 12; i++) {
          c.frame({ buttons: 0 });
          if (game.field_pick(0x14, 0) === 1) break;
        }
        expect(game.field_pick(0x14, 0)).toBe(1);
        trip = restore(trip);
        const dest = zoomList(hero, data.travel)[0];
        if (!dest) throw Error("No destination");
        chooseZoom(hero, field, data, trip, dest.id);
        v.setUint32(0x02114e30, 1, true);
        game.UpdateTeleportDestinationListWindow_ov002_02165b44(source);
      }
      for (let i = 0; i < 200 && w(source + 0x1bb8) !== 0x26; i++) c.frame({ buttons: 0 });
      expect(w(source + 0x1bb8)).toBe(0x26);
      trip = restore(trip);
      if (trip.pending?.kind !== "travel") throw Error("Missing landing");
      expect(quickSave(start, hero, trip, "solo").kind).toBe("refused");
      const dest = area(data, trip.pending.arrival.map);
      const story = fieldStory(data, dest, base, trip);
      changeArea(hero, data, dest, trip, story, { year: 2009, month: 1, day: 1, hour: 0, minute: 0 });
      expect(trip.steps.protectedMap).toBeNull();
      expect(trip.pending).toBeNull();
      expect(trip.tick).toBe(21);
      expect(trip.clock.seconds).toBe(23);
      trip = restore(trip);
      landScene(hero, data, dest, trip);
      const { x, y, z, yaw } = trip.leader;
      let found = false;
      for (let i = 0; i < 600; i++) {
        c.frame({ buttons: i % 20 === 1 ? 1 : 0 });
        if (u(zone) !== dest.id) continue;
        const leader = w(state + 8 + 4 * w(state + 0x3ac));
        if (!leader || w(leader + 68) !== x || w(leader + 76) !== z) continue;
        expect([x, y, z, yaw], mode).toEqual([
          w(leader + 68),
          w(leader + 72),
          w(leader + 76),
          w(leader + 84),
        ]);
        found = true;
        break;
      }
      expect(found, mode).toBeTrue();
    }
  },
  30000,
);
