import assert from "node:assert/strict";
import { readdirSync } from "node:fs";
import { join } from "node:path";
import { FRAME_MS } from "../../packages/wire/src/messages.ts";
import { BUTTONS, type Console } from "../../server/src/console.ts";
import { Conversation } from "../../server/src/dialogue.ts";
import { event } from "../../server/src/scene.ts";
import { readVitals } from "../../server/src/vitals.ts";
import { compareProgress } from "../../server/test/action-replay.ts";
import { referenceMovie } from "../../server/test/replay.ts";
import { checkField, mash } from "./mash.ts";
import { decision } from "./pace.ts";
import { field, Session } from "./session.ts";

const { a, b, x, up, down, left, right } = BUTTONS;
const directions = [up, down, left, right, up | left, up | right, down | left, down | right];
const place = (c: Console) => c.view.getUint16(0x020fb3f0, true);
function wait(c: Console, n: number, buttons = 0) {
  for (let i = 0; i < n; i++) c.frame({ buttons });
}

type Route = { keys: number[]; pause: number };
type Start = { state: Uint8Array; id: number };

// Probe with ordinary controls, never a warp. Try the recorded walk and
// eight straight approaches. Take the nearest result in input ticks.
function find(c: Console, movie: number[]) {
  const map = place(c),
    initial = c.state();
  const routes: { talk?: Route; exit?: Route; walk?: Route; scene?: Start; battle?: Start } = {};
  function tryPath(path: number[]) {
    c.restore(initial);
    const reader = new Conversation("story");
    let lost = 0;
    for (let i = 0; i < path.length + 720; i++) {
      const buttons = lost ? 0 : path[i];
      if (buttons === undefined) {
        if (path.length > 4 && path.some((k) => k & (up | down | left | right)))
          routes.walk = { keys: path, pause: 55 };
        return;
      }
      c.frame({ buttons });
      if (!lost && !c.game.party_field_ready()) lost = i + 1;
      if (!lost || i % 4) continue;
      if (c.game.battle_prompt()) {
        routes.battle ??= { state: c.state(), id: place(c) };
        return;
      }
      if (readVitals(c, true)?.battle) continue;
      const script = c.memory[0x01ffd364] === 1 && event(c);
      if (script && script !== 0xffff && !routes.scene) routes.scene = { state: c.state(), id: script };
      const next = reader.show(c, i)?.waiting
        ? "talk"
        : c.game.party_field_ready() && place(c) !== map
          ? "exit"
          : undefined;
      if (next) {
        if (lost < (routes[next]?.keys.length ?? Infinity))
          routes[next] = { keys: path.slice(0, lost), pause: i + 1 - lost };
        return;
      }
      if (c.game.party_field_ready()) return;
    }
  }
  tryPath([a, a, a, 0]);
  for (const key of directions)
    tryPath(Array.from({ length: 144 }, (_, i) => key | (i % 24 >= 12 && i % 24 < 15 ? a : 0)));
  // Two samples per edge, as in Controls.advance. Only walking and
  // interaction buttons belong to the approach.
  const path = [];
  for (let i = 0; i < movie.length; i += 2) {
    const mask =
      ((movie[i] ?? 0) & (up | down | left | right)) | (((movie[i] ?? 0) | (movie[i + 1] ?? 0)) & a);
    path.push(mask, mask);
  }
  tryPath(path);
  return routes;
}

async function play(c: Console, route: Route | undefined, rtt: number) {
  const s = new Session();
  try {
    await s.start(c, () => rtt / 2);
    const raw = s.c.copy();
    if (!route) {
      await checkField(s);
      wait(raw, 3, x);
      wait(raw, 70);
      assert(raw.game.field_root() > 0);
      await s.tap(b, 3, 70);
      wait(raw, 3, b);
      wait(raw, 70);
    } else {
      wait(raw, Math.max(0, Math.ceil(rtt / 2 / FRAME_MS) - 1));
      let held = 0;
      for (const buttons of route.keys) {
        if (buttons !== held) await s.input(buttons);
        held = buttons;
        await s.run(1);
        raw.frame({ buttons });
      }
      if (held) await s.input(0);
      wait(raw, route.pause + 40);
      await s.run(route.pause + 40 + Math.max(0, Math.ceil(rtt / 2 / FRAME_MS) - 1));
    }
    s.check();
    compareProgress(raw, s.c);
    assert.deepEqual(decision(raw), decision(s.c), "Different prompt");
    const result = place(s.c);
    if (route && decision(raw).waiting) assert(s.screen?.dialogue, "Missing dialogue");
    for (let i = 0; i < 16 && (!s.ready || s.screen?.dialogue); i++) {
      await s.tap(b, 3, 75);
      wait(raw, 3, b);
      wait(raw, 75);
    }
    if (!s.ready || s.screen?.dialogue)
      throw Error(`No return to field (original ready=${!!raw.game.party_field_ready()})`);
    await checkField(s);
    return result;
  } catch (error) {
    throw Error(`${error} ${s.status}`);
  } finally {
    s.game?.db.close();
  }
}

export async function story(
  part = "0/1",
  only: string | undefined,
  rtt: number,
  jitter: number,
  routeName?: string,
) {
  const dir = process.env.DQIX_STORY_SAVES;
  if (!dir) throw Error("Set DQIX_STORY_SAVES");
  const [index = -1, count = 0] = part.split("/").map(Number);
  if (!Number.isInteger(index) || !Number.isInteger(count) || index < 0 || index >= count)
    throw Error("Use --part 0/4 through 3/4 for four processes");
  const files = readdirSync(dir)
    .filter((f) => /^\d{7}\.sav$/.test(f))
    .sort()
    .filter((f, i) => i % count === index && (!only || parseInt(f, 10) === Number(only)));
  if (!files.length) throw Error("No matching story saves");
  const movie: number[] = [];
  for await (const input of referenceMovie(process.env.DQIX_MOVIE_INPUT ?? "")) {
    movie.push(input.buttons);
    if (movie.length >= parseInt(files.at(-1) ?? "", 10) + 360) break;
  }
  let failures = 0;
  for (const file of files) {
    const frame = parseInt(file, 10);
    const report: string[] = [];
    async function run(label: string, task: () => Promise<number>) {
      const field = label !== "battle" && label !== "scene";
      if (
        routeName &&
        !(routeName === "field" ? field : routeName === "events" ? !field : routeName === label)
      )
        return;
      try {
        report.push(`${label}=${await task()}`);
      } catch (error) {
        failures++;
        console.error("FAIL", frame, label, String(error).split("\n")[0]);
      }
    }
    try {
      const c = field(join(dir, file));
      report.push(`map=${place(c)}`);
      await run("menu", () => play(c, undefined, rtt));
      for (const seed of [frame * 4, frame * 4 + 1])
        await run(String(seed), async () => (await mash(c, seed, rtt, jitter)).ticks);
      const raw = c.copy();
      wait(raw, 24 + Math.max(0, Math.ceil(rtt / 2 / FRAME_MS) - 1));
      const routes = find(raw, movie.slice(frame, frame + 360));
      for (const name of ["talk", "exit"] as const) {
        const route = routes[name];
        if (route) await run(name, () => play(c, route, rtt));
      }
      if (!routes.exit && routes.walk) await run("walk", () => play(c, routes.walk, rtt));
      for (const name of ["scene", "battle"] as const) {
        const start = routes[name];
        if (!start) continue;
        await run(name, async () => {
          raw.restore(start.state);
          await mash(raw, frame * 4 + (name === "scene" ? 2 : 3), rtt, jitter);
          return start.id;
        });
      }
    } catch (error) {
      failures++;
      console.error("FAIL", frame, "start", String(error).split("\n")[0]);
    }
    console.log(frame, report.join(" "));
    Bun.gc(true);
  }
  console.log("saves", files.length, "failures", failures);
  process.exitCode = Number(failures > 0);
}
