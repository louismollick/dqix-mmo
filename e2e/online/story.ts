import assert from "node:assert/strict";
import { readdirSync } from "node:fs";
import { join } from "node:path";
import { FRAME_MS } from "../../packages/wire/src/messages.ts";
import { BUTTONS, Console, type Input } from "../../server/src/console.ts";
import { Conversation } from "../../server/src/dialogue.ts";
import { event } from "../../server/src/scene.ts";
import { readVitals } from "../../server/src/vitals.ts";
import { compareProgress } from "../../server/test/action-replay.ts";
import { bootTime, referenceMovie } from "../../server/test/replay.ts";
import { checkBattle, checkField, mash } from "./mash.ts";
import { decision } from "./pace.ts";
import { field, program, Session } from "./session.ts";

const { a, b, x, up, down, left, right } = BUTTONS;
const directions = [up, down, left, right, up | left, up | right, down | left, down | right];
const arrival = (rtt: number) => Math.max(0, Math.ceil(rtt / 2 / FRAME_MS) - 1);
const place = (c: Console) => c.view.getUint16(0x020fb3f0, true);
function wait(c: Console, n: number, buttons = 0) {
  for (let i = 0; i < n; i++) c.frame({ buttons });
}

type Route = { keys: number[]; pause: number };
type Approach = "talk" | "trigger" | "exit" | "walk" | "interact";
type Start = { state: Uint8Array; id: number };
type Starts = { scene?: Start & { map: number }; battle?: Start };

function sceneId(c: Console) {
  const id = c.memory[0x01ffd364] === 1 && event(c);
  return id === 0xffff ? 0 : id;
}

// Probe with ordinary controls, never a warp. Try the recorded walk and
// eight straight approaches. Take the nearest result in input ticks.
function find(c: Console, movie: Input[]) {
  const map = place(c),
    initial = c.state();
  const routes: Partial<Record<Approach, Route>> & Starts = {};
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
      const script = sceneId(c);
      if (script && !routes.scene) routes.scene = { state: c.state(), id: script, map: place(c) };
      let next: Approach | undefined;
      if (reader.show(c, i)?.waiting) {
        // Count a walking trigger separately. An A interaction may also be
        // a sign or a chest, so this is not a count of individual NPCs.
        next = path.slice(Math.max(0, lost - 6), lost).some((mask) => mask & a) ? "talk" : "trigger";
      } else if (c.game.party_field_ready() && place(c) !== map) next = "exit";
      if (next) {
        if (lost < (routes[next]?.keys.length ?? Infinity))
          routes[next] = { keys: path.slice(0, lost), pause: i + 1 - lost };
        return;
      }
      if (c.game.party_field_ready()) return;
    }
  }
  routes.interact = { keys: [a, a, a, 0], pause: 55 };
  tryPath(routes.interact.keys);
  for (const key of directions)
    tryPath(Array.from({ length: 144 }, (_, i) => key | (i % 24 >= 12 && i % 24 < 15 ? a : 0)));
  // Two samples per edge, as in Controls.advance. Only walking and
  // interaction buttons belong to the approach.
  const path = [];
  for (let i = 0; i < movie.length; i += 2) {
    const mask =
      ((movie[i]?.buttons ?? 0) & (up | down | left | right)) |
      (((movie[i]?.buttons ?? 0) | (movie[i + 1]?.buttons ?? 0)) & a);
    path.push(mask, mask);
  }
  tryPath(path);
  // A nearby target can be out of range by the first longer stride.
  if (!routes.talk) {
    for (const key of directions)
      tryPath(Array.from({ length: 72 }, (_, i) => key | (i % 12 >= 2 && i % 12 < 5 ? a : 0)));
  }
  // In a crowded room, interacting can interrupt every probe.
  if (!routes.exit && !routes.walk) for (const key of directions) tryPath(Array(144).fill(key));
  return routes;
}

async function play(c: Console, rtt: number, route?: Route, name?: Approach) {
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
      wait(raw, arrival(rtt));
      let held = 0;
      for (const buttons of route.keys) {
        if (buttons !== held) await s.input(buttons);
        held = buttons;
        await s.run(1);
        raw.frame({ buttons });
      }
      if (held) await s.input(0);
      wait(raw, route.pause + 40);
      await s.run(route.pause + 40 + arrival(rtt));
    }
    // Field controls can return a few drawings before the map.
    for (let i = 0; i < 60 && s.ready && !s.screen?.map; i++) {
      await s.run(1);
      wait(raw, 1);
    }
    s.check();
    compareProgress(raw, s.c);
    assert.deepEqual(decision(raw), decision(s.c), "Different prompt");
    const result = place(s.c);
    if (name === "talk" || name === "trigger") {
      assert(decision(raw).page, "Original missed dialogue");
      assert(s.screen?.dialogue, "Missing dialogue");
    }
    if (name === "exit") assert.notEqual(result, place(c), "No map change");
    // A long event can lead straight into a boss battle. Some prompts
    // repeat the question indefinitely on Cancel. Confirm on a repeat.
    let choices = 0;
    for (let i = 0; i < 200 && (!s.ready || s.screen?.dialogue); i++) {
      if (s.screen?.partyCommand) break;
      const key = decision(s.c).end === "choice" && ++choices > 1 ? a : b;
      await s.tap(key, 3, 75);
      wait(raw, 3, key);
      wait(raw, 75);
    }
    if (s.screen?.partyCommand) {
      await checkBattle(s);
      return `${result}/battle`;
    }
    if (!s.ready || s.screen?.dialogue)
      throw Error(`No return to field (original ready=${!!raw.game.party_field_ready()})`);
    await checkField(s);
    return result;
  } catch (error) {
    throw Error(`${error} ${s.status} approach=${route?.keys.length ?? 0} pause=${route?.pause ?? 0}`);
  } finally {
    s.game?.db.close();
  }
}

// The library contains portable field saves, not live scripts or battles.
// Resume the recorded walk and sample the events actually reached. A movie
// input can miss after a Quick Save, so never infer coverage from its index.
function* encounters(c: Console, movie: Input[], starts: Starts) {
  const seen = new Set<string>();
  function first(map: number, id: number) {
    const key = `${map}/${id}`;
    if (!map || !id || seen.has(key)) return false;
    seen.add(key);
    return true;
  }
  let battle = false;
  for (const input of movie) {
    c.frame(input);
    if (!battle && c.game.battle_prompt()) {
      starts.battle = { state: c.state(), id: place(c) };
      battle = true;
    }
    const id = sceneId(c);
    if (id && first(place(c), id)) {
      yield { state: c.state(), id };
    }
  }
  if (starts.scene && first(starts.scene.map, starts.scene.id)) yield starts.scene;
}

// In a long scene X may legitimately stay locked. Check the same interval
// of original playback, and press A if the script stops at a message.
async function scene(c: Console, rtt: number) {
  const s = new Session();
  try {
    await s.start(c, () => rtt / 2);
    const raw = c.copy();
    wait(raw, s.ticks);
    for (let i = 0; i < 240; i += 20) {
      if (decision(raw).waiting || raw.game.battle_prompt()) break;
      wait(raw, 20);
      await s.run(20);
    }
    function compare() {
      compareProgress(raw, s.c);
      assert.equal(sceneId(s.c), sceneId(raw), "Different event");
      assert.deepEqual(decision(raw), decision(s.c), "Different prompt");
      assert(s.screen, "Missing scene");
    }
    compare();
    if (decision(raw).waiting) {
      await s.run(24);
      wait(raw, 24);
      if (decision(raw).waiting && !raw.game.battle_prompt()) {
        const delay = arrival(rtt);
        wait(raw, delay);
        wait(raw, 3, a);
        wait(raw, 96);
        await s.tap(a, 3, 96 + delay);
        compare();
      }
    }
    if (s.ready && !s.screen?.dialogue) await checkField(s);
    else s.check();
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
  const all = readdirSync(dir)
    .filter((f) => /^\d{7}\.sav$/.test(f))
    .sort();
  if (!all.length) throw Error("No story saves");
  const events = routeName === "events" || routeName === "battle" || routeName?.startsWith("scene-");
  // Include the recording before the first Quick Save on the first shard.
  const ranges = all.map((file, i) => ({
    file,
    frame: parseInt(file, 10),
    end: parseInt(all[i + 1] ?? "", 10) || Infinity,
    part: i % count,
  }));
  if (!routeName || events) ranges.unshift({ file: "", frame: 0, end: ranges[0]?.frame ?? 0, part: 0 });
  const selected = ranges.filter(({ frame, part }) => part === index && (!only || frame === Number(only)));
  if (!selected.length) throw Error("No matching story saves");
  const movie: Input[] = [];
  for await (const input of referenceMovie(process.env.DQIX_MOVIE_INPUT ?? "")) {
    movie.push(input);
    if (movie.length === selected.at(-1)?.end) break;
  }
  let failures = 0,
    attempts = 0;
  for (const { file, frame, end } of selected) {
    const report: string[] = [];
    async function run(label: string, task: () => Promise<number | string>) {
      if (routeName && routeName !== "events" && routeName !== "field" && routeName !== label) return;
      attempts++;
      try {
        report.push(`${label}=${await task()}`);
      } catch (error) {
        failures++;
        console.error("FAIL", frame, label, String(error).split("\n")[0]);
      }
    }
    try {
      const c = file ? field(join(dir, file)) : new Console(program, { bootTime, language: 1 });
      const raw = c.copy();
      let routes: ReturnType<typeof find> = {};
      if (file) {
        report.push(`map=${place(c)}`);
        wait(raw, 24 + arrival(rtt));
        routes = find(raw, movie.slice(frame, frame + 360));
      }
      if (file && !events) {
        await run("menu", () => play(c, rtt));
        for (const seed of [frame * 4, frame * 4 + 1])
          await run(String(seed), async () => (await mash(c, seed, rtt, jitter)).ticks);
        const interaction = routes.talk ? "talk" : routes.trigger ? "trigger" : "interact";
        for (const name of [interaction, routes.exit ? "exit" : "walk"] as const) {
          const route = routes[name];
          if (route) await run(name, () => play(c, rtt, route, name));
        }
      }
      if (!routeName || events) {
        // Quick Save restores the field before it accepts movement.
        if (file) wait(c, 24);
        const walk = movie.slice(frame, end);
        for (const start of encounters(c, walk, routes)) {
          await run(`scene-${start.id.toString(16)}`, async () => {
            raw.restore(start.state);
            const map = place(raw);
            await scene(raw, rtt);
            return map;
          });
        }
        const battle = routes.battle;
        if (battle)
          await run("battle", async () => {
            raw.restore(battle.state);
            await mash(raw, frame * 4 + 3, rtt, jitter);
            return battle.id;
          });
      }
    } catch (error) {
      failures++;
      console.error("FAIL", frame, "start", String(error).split("\n")[0]);
    }
    console.log(file ? frame : "opening", report.join(" "));
    Bun.gc(true);
  }
  if (!attempts && !failures && routeName !== "events") throw Error("No matching story route");
  console.log(
    "saves",
    selected.filter(({ file }) => file).length,
    "attempts",
    attempts,
    "failures",
    failures,
  );
  process.exitCode = Number(failures > 0);
}
