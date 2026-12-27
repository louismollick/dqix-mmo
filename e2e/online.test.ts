import { test } from "bun:test";

// The worker's browser globals and virtual time must not affect other tests.
const fixtures = ["ROM", "BASE_SAVE", "CARTRIDGE", "MOVIE_INPUT", "QUESTS", "PARTY_SAVES"];
test.skipIf(fixtures.some((name) => !process.env[`DQIX_${name}`]))(
  "online controls reach the same decisions as plain buttons",
  async () => {
    const child = Bun.spawn([process.execPath, `${import.meta.dir}/online/run.ts`], {
      stdout: "inherit",
      stderr: "inherit",
    });
    if (await child.exited) throw Error("Online check failed");
  },
  60000,
);
