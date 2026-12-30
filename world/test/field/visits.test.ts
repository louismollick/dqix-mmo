import { expect, test } from "bun:test";
import { readPlaces } from "../../src/field/trip.ts";
import { field } from "../kit/items.ts";
import { flags } from "../kit/reference.ts";

test.skipIf(!process.env.DQIX_ROM || !process.env.DQIX_CARTRIDGE)(
  "zone visits set the same discovery and Zoom flags on every map",
  () => {
    const { p, c, h } = field();
    const places = readPlaces(p.rom, p.modules);
    const at = 0x800000;
    const g = c.game as typeof c.game & {
      MarkZoneVisited_0201ba68(zone: number): void;
      SetDQLocationVisitedFlag_ov017_0219e290(resources: number, map: number): void;
    };
    const native = c.memory.subarray(flags + 0x8c, flags + 0x8c + h.flags.bytes.length);
    c.memory[at + 0x2820] = 0;
    const maps = new Set([
      ...places.list.maps.keys(),
      40001,
      41505,
      41506,
      20059,
      20060,
      20061,
      20062,
      20063,
      20064,
    ]);
    for (const map of maps) {
      native.fill(0);
      h.flags.bytes.fill(0);
      c.view.setUint16(at, map, true);
      g.MarkZoneVisited_0201ba68(at);
      g.SetDQLocationVisitedFlag_ov017_0219e290(0, map);
      places.markVisited(h, map);
      expect(Buffer.compare(h.flags.bytes, native)).toBe(0);
    }
  },
);
