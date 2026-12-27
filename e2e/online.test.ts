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

test.skipIf(!process.env.DQIX_STORY_SAVES || fixtures.some((name) => !process.env[`DQIX_${name}`]))(
  "the opening samples both maps of a continuing event",
  async () => {
    const child = Bun.spawn(
      [process.execPath, `${import.meta.dir}/online/run.ts`, "--story", "--frame", "0", "--route", "events"],
      { stdout: "pipe", stderr: "inherit" },
    );
    const output = await new Response(child.stdout).text();
    if (await child.exited) throw Error(output);
    const scenes = [...output.matchAll(/scene-(\w+)=(\d+)/g)];
    if (!scenes.some(([, id, map]) => scenes.some(([, other, place]) => id === other && map !== place)))
      throw Error(output);
  },
  60000,
);
