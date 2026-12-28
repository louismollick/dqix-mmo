import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { advanceClip, clipClock, ladderClips } from "../../src/field/ladder.ts";
import { program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
test.skipIf(!save || !process.env.DQIX_ROM)(
  "ladder clocks consume whole blend frames and sample before extra advances",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      c = ready(p, readFileSync(save));
    const clips = ladderClips(p.rom, p.modules);
    const g = c.game as typeof c.game & {
      _ZN9GameState20GetUnknownGameObjectEv(state: number): number;
      _ZN9GameState18CalculateDeltaTimeEy(state: number, us: bigint): void;
      _ZN8Object3D24MaybeSetRegularAnimationEPKci(object: number, name: number, flags: number): number;
      _ZN8Object3D17AdvanceAnimationsEv(object: number): void;
    };
    for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
    const l = g._ZN9GameState20GetUnknownGameObjectEv(state);
    const read = (offset: number) => c.view.getInt32(l + offset, true);
    for (const [clip, addr, fast] of [
      [clips.mount, 0x20efb44, true],
      [clips.mount, 0x20efb44, false],
      [clips.over, 0x20efb5a, false],
    ] as const)
      for (const blend of [0, 33, 197])
        for (const dt of [[16], [33], [50], [13, 50, 17, 34]]) {
          const clock = clipClock(blend);
          expect(g._ZN8Object3D24MaybeSetRegularAnimationEPKci(l, addr, 9)).toBeTruthy();
          c.view.setInt32(l + 0x38, blend, true);
          for (let i = 0; ; i++) {
            const ms = dt[i % dt.length] ?? 0;
            g._ZN9GameState18CalculateDeltaTimeEy(state, BigInt(ms * 1000));
            const sample = advanceClip(clock, clip, ms, fast);
            g._ZN8Object3D17AdvanceAnimationsEv(l);
            expect(sample.progress).toBe(read(0x24));
            const stopped = () => !!(c.view.getUint8(l + 0x40) & 1);
            if (fast)
              for (let extra = 0; extra < 2 && !stopped(); extra++) g._ZN8Object3D17AdvanceAnimationsEv(l);
            expect([sample.stopped, Math.max(0, clock.time), clock.blend]).toEqual([
              stopped(),
              read(0x1c),
              read(0x38),
            ]);
            if (sample.stopped) break;
            if (i > 200) throw Error("Clip did not stop");
          }
        }
  },
  60000,
);
