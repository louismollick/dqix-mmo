import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { mapList } from "../../src/field/map.ts";
import { evac, faint, readTravel, temple, zoom, zoomList } from "../../src/field/travel.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { importCard } from "../../src/save.ts";
import { field } from "../kit/items.ts";
import { flags, member, program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "Zoom, return ports and Evac across the full map list",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      card = readFileSync(save),
      c = ready(p, card),
      hero = importCard(card).hero;
    const g = c.game as typeof c.game & {
      _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
      func_020a8170(list: number): void;
      func_020a818c(list: number, heap: number): void;
      func_020a8304(list: number): void;
      func_020a83fc(list: number, id: number): number;
      func_02011584(state: number): number;
      func_ov017_021ab6b0(args: number, count: number): number;
      SetFlag_0206df6c(flags: number, base: number, index: number, on: number): void;
      _ZN6Script10InitializeEv(at: number): void;
      _ZN6Script15SetOpcodeLookupEPNS_17OpcodeLookupEntryE(at: number, lookup: number): void;
      _ZN6Script4LoadEPKvj(at: number, data: number, size: number): void;
      _ZN6Script7ExecuteEv(at: number): void;
    };
    const data = readTravel(p.rom),
      list = mapList(p.rom),
      heap = 0x800000,
      dests = heap + 0x100;
    const w = (a: number) => c.view.getInt32(a, true),
      u = (a: number) => c.view.getUint16(a, true),
      h = (a: number) => c.view.getInt16(a, true);
    const point = (a: number) => ({ x: w(a), y: w(a + 4), z: w(a + 8) });
    const ship = (a: number) => ({ map: u(a + 26), feature: u(a + 28), x: w(a + 32), z: w(a + 36) });
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x1000, 0x8000);
    g.func_020a8170(dests);
    g.func_020a818c(dests, heap);
    expect(data.destinations.length).toBe(u(dests + 6));
    hero.flags.set(0x2b);
    for (const mask of [0, 0x55555, 0xaaaaa, 0xfffff]) {
      for (let i = 0; i < 18; i++) {
        hero.flags.set(0x200 + i, !!(mask & (1 << i)));
        g.SetFlag_0206df6c(flags, flags + 0x8c, 0x200 + i, (mask >> i) & 1);
      }
      g.func_020a8304(dests);
      const unlocked = zoomList(hero, data);
      expect(unlocked.length).toBe(u(dests + 12));
      let a = w(dests + 8);
      for (const d of unlocked) {
        expect([d.id, d.option, d.home]).toEqual([c.view.getUint8(a), c.view.getUint8(a + 2), u(a + 24)]);
        expect(zoom(hero, data, d.id)).toEqual({
          landing: { map: u(a + 8), yaw: h(a + 10), point: point(a + 12) },
          ship: ship(a),
        });
        a = w(a + 40);
      }
      expect(a).toBe(0);
      for (const id of list.maps.keys()) {
        const row = g.func_020a83fc(dests, id);
        expect(faint(hero, data, false, id).ship).toEqual(row ? ship(row) : null);
      }
    }
    hero.flags.set(0x113a, false);
    const raw = p.rom.file("data/map/riremito.bin"),
      runner = heap + 0x10000,
      input = runner + 0x1000,
      context = 0x21d83b0;
    const maps = g.func_02011584(state);
    c.memory.set(raw, input);
    let exits = 0;
    const seen = new Set<number>();
    for (let i = 0; i < w(maps + 4); i++) {
      const at = w(maps) + i * 16,
        id = u(at);
      if (!seen.has(id)) {
        seen.add(id);
        expect(list.types.get(id)).toBe(c.view.getUint8(at + 12) & 15);
        expect(list.teleport.get(id)).toBe(c.view.getUint8(at + 14) & 3);
      }
      c.memory.fill(0, context, context + 28);
      c.view.setInt32(context, at, true);
      g._ZN6Script10InitializeEv(runner);
      g._ZN6Script15SetOpcodeLookupEPNS_17OpcodeLookupEntryE(runner, 0x21d78a4);
      g._ZN6Script4LoadEPKvj(runner, input, raw.length);
      g._ZN6Script7ExecuteEv(runner);
      const map = u(context + 8);
      expect(evac(hero, data, list, id, 0), String(id)).toEqual(
        map ? { map, yaw: h(context + 24), point: point(context + 12) } : null,
      );
      if (map) exits++;
    }
    expect(exits).toBeGreaterThan(0);
    expect(seen.size).toBe(list.types.size);

    // Every authored row has only one exit. Exercise the original opcode
    // directly with two alternatives and a nonmatching previous zone.
    const at = w(maps),
      id = u(at),
      group = u(at + 2) & 0x7fff;
    const alternatives = [11, 22].map((map) => ({ map, yaw: 0, point: { x: 0, y: 0, z: 0 } }));
    const args = [group, 0, 11, 0, 0, 0, 0, 22, 0, 0, 0, 0];
    for (const [i, n] of args.entries()) {
      c.view.setInt32(input + 8 * i, 1, true);
      c.view.setInt32(input + 8 * i + 4, n, true);
    }
    for (const enteredFrom of [11, 22, 33]) {
      c.view.setUint16(member(c, 0) + 0x566, enteredFrom, true);
      c.memory.fill(0, context, context + 28);
      c.view.setInt32(context, at, true);
      expect(g.func_ov017_021ab6b0(input, args.length)).toBe(1);
      const escapes = [{ group, zone: 0, exits: alternatives }];
      expect(evac(hero, { ...data, escapes }, list, id, enteredFrom)?.map).toBe(u(context + 8));
    }
  },
  30000,
);

test.skipIf(!process.env.DQIX_CARTRIDGE || !process.env.DQIX_ROM)(
  "fainting restores dead members, home ports and the entire party on a temple return",
  () => {
    const { p, c, h } = field(),
      data = readTravel(p.rom);
    const g = c.game as typeof c.game & {
      ReviveDeadPartyAtReturnZone_02010604(state: number, battle: number, halve: number, map: number): void;
      GetZoneEntry_0200fd0c(state: number): number;
      SetFlag_0206df6c(flags: number, base: number, index: number, on: number): void;
    };
    const w = (a: number) => c.view.getInt32(a, true);
    function card() {
      const out = p.writeQuickSave(c.memory);
      if (!out) throw Error("No card");
      return out;
    }
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const ram = c.memory.slice();
    for (const realm of [0, 1])
      for (const halve of [0, 1])
        for (let mask = 0; mask < 1 << h.order.length; mask++) {
          c.memory.set(ram);
          c.memory[state + 0x63dc] = realm;
          for (const [i, id] of h.order.entries()) {
            const status = w(w(state + 8 + 4 * id) + 0x130);
            c.view.setInt32(status, ((mask >> i) & 1) | 2 | (i % 2 ? 4 : 0), true);
            c.view.setInt16(status + 4, mask & (1 << i) ? 0 : 1, true);
            c.view.setInt16(status + 6, 0, true);
          }
          c.view.setUint32(state + 0x3970, 12345, true);
          if (halve) {
            c.view.setInt32(state + 0x5cb0, 16, true);
            c.view.setInt32(state + 0x5cb4, 2, true);
            c.view.setInt32(state + 0x5cb8, 1, true);
          }
          g.SetFlag_0206df6c(flags, flags + 0x8c, 0x113a, 1);
          const before = card(),
            hero = Hero.read(before.subarray(slotSize));
          const result = faint(hero, data, !!halve);
          g.ReviveDeadPartyAtReturnZone_02010604(state, 0, halve, 0);
          expect(result.map).toBe(c.view.getUint16(g.GetZoneEntry_0200fd0c(state), true));
          expect(!!result.landing).toBe(!!realm);
          before.set(hero.seal(), slotSize);
          const after = card();
          const diff = after.findIndex((b, i) => b !== before[i]);
          expect(diff, `realm ${realm} halve ${halve} mask ${mask}`).toBe(-1);
        }
    const zone = 0x20fb3f0;
    const homes = new Set([...data.destinations.map((d) => d.home), 0x119a, 0x16a9, 0x7fff]);
    for (const map of homes)
      for (const ship of [0, 1]) {
        if (!map) continue;
        c.memory.set(ram);
        g.SetFlag_0206df6c(flags, flags + 0x8c, 0x2b, ship);
        c.memory[zone + 0x2788] = 1;
        c.view.setInt16(zone + 0x27b4, 4, true);
        c.view.setInt16(zone + 0x27b6, 2, true);
        const before = card(),
          hero = Hero.read(before.subarray(slotSize));
        const result = faint(hero, data, false, map);
        g.ReviveDeadPartyAtReturnZone_02010604(state, 0, 0, map);
        expect(result.map).toBe(c.view.getUint16(g.GetZoneEntry_0200fd0c(state), true));
        before.set(hero.seal(), slotSize);
        const after = card();
        expect(
          after.findIndex((b, i) => b !== before[i]),
          `home ${map} ship ${ship}`,
        ).toBe(-1);
      }
  },
  30000,
);

test.skipIf(!save || !process.env.DQIX_ROM)(
  "field travel redirects only from the realm and preserves other flags",
  () => {
    if (!save) throw Error("Missing field save");
    const c = ready(program(), readFileSync(save));
    const g = c.game as typeof c.game & {
      InitZoneEntry_02070378(entry: number): void;
      SendPartyToTemple_ov017_0219ff58(
        resources: number,
        travel: number,
        queued: number,
        restored: number,
      ): number;
    };
    const entry = state + 0x3f8,
      expected = 0x800000;
    for (let realm = 0; realm < 256; realm++) {
      c.memory[state + 0x63dc] = realm;
      c.memory.fill(0x55, entry, entry + 0x70);
      c.memory.copyWithin(expected, entry, entry + 0x70);
      const hero = { realm },
        landing = temple(hero);
      if (landing) {
        g.InitZoneEntry_02070378(expected);
        // The native copy leaves both padding bytes untouched.
        c.memory[expected + 0xf] = c.memory[expected + 0x6f] = 0x55;
        c.view.setInt16(expected, landing.map, true);
        c.memory[expected + 2] = 1;
        c.memory[expected + 7] = 1;
        c.view.setInt32(expected + 16, landing.point.x, true);
        c.view.setInt32(expected + 20, landing.point.y, true);
        c.view.setInt32(expected + 24, landing.point.z, true);
        c.view.setInt16(expected + 28, landing.yaw, true);
      }
      expect(g.SendPartyToTemple_ov017_0219ff58(c.view.getInt32(state, true), 1, 0, 0)).toBe(
        Number(!!landing),
      );
      expect(c.memory[state + 0x63dc]).toBe(hero.realm);
      expect(c.memory.slice(entry, entry + 0x70)).toEqual(c.memory.slice(expected, expected + 0x70));
    }
  },
);
