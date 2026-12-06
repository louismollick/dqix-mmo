import { expect, test } from "bun:test";
import { watchedChange } from "./engine-version";

test("a change below a watched folder counts, also in a checkout inside a dot folder", () => {
  for (const root of ["/Users/u/.t3/worktrees/dqix-mmo/t3-1", "/home/u/dqix-mmo"]) {
    const watched = [`${root}/build/toolchain/version`, `${root}/engine/runtime`, `${root}/engine/recomp`];
    expect(watchedChange(watched, `${root}/build/toolchain/version`)).toBe(true);
    expect(watchedChange(watched, `${root}/engine/runtime/report.c`)).toBe(true);
    expect(watchedChange(watched, `${root}/engine/recomp/__pycache__/x.pyc`)).toBe(false);
    expect(watchedChange(watched, `${root}/engine/recomp/x.pyc`)).toBe(false);
    expect(watchedChange(watched, `${root}/engine/runtime/.x.c.swp`)).toBe(false);
    expect(watchedChange(watched, `${root}/engine/build/x.o`)).toBe(false);
    expect(watchedChange(watched, `${root}/engine/runtimes/x.c`)).toBe(false);
  }
});
