import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { mapList } from "../../src/field/map.ts";
import { canHide, expired } from "../../src/field/repel.ts";
import { program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "hiding permission and expiration across zones and the five-minute boundary",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      c = ready(p, readFileSync(save)),
      g = c.game as typeof c.game & {
        func_02099950(list: number, map: number): number;
        CanHideFromMonstersInZone_0201bc94(at: number): number;
        func_02052bfc(at: number): void;
        _Z19GetCurrentTimestampv(): bigint;
      };
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    const maps = mapList(p.rom);
    const zone = 0x20fb3f0,
      v = c.view,
      w = (p: number) => v.getInt32(p, true);
    const hero = w(state + 8 + 4 * w(state + 0x3ac)),
      record = w(hero + 0x150);
    let tried = 0;
    for (const [id, group] of maps.groups) {
      const entry = g.func_02099950(state + 0x468, id);
      expect(entry).not.toBe(0);
      v.setUint16(zone, id, true);
      v.setUint16(zone + 4, group, true);
      v.setInt32(zone + 8, entry, true);
      const allowed = canHide(maps, id);
      expect(allowed, String(id)).toBe(!!g.CanHideFromMonstersInZone_0201bc94(zone));
      if (tried === 3 || (tried === 0 && allowed) || (tried > 0 && !allowed)) continue;
      const limit = (300 * 0x1ff6210) / 64;
      for (const elapsed of tried === 0 ? [0] : [limit - 1, limit, limit + 1]) {
        // The reference host advances one unit per timestamp read, including the read inside the update.
        const stamp = Number(g._Z19GetCurrentTimestampv()) + 1;
        const repel = { source: "item" as const, since: stamp - elapsed };
        v.setBigInt64(record + 0x480, BigInt(repel.since), true);
        v.setUint8(record + 0x56c, 1);
        g.func_02052bfc(hero);
        expect(expired(repel, maps, id, stamp, false)).toBe(!v.getUint8(record + 0x56c));
        expect(expired(repel, maps, id, stamp, true)).toBeFalse();
      }
      tried++;
    }
    expect(tried).toBe(3);
  },
);
