import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { addPlayTime } from "../src/clock.ts";
import { mapList } from "../src/field/map.ts";
import { placements, readPeople } from "../src/field/people.ts";
import { Hero, slotSize } from "../src/hero.ts";
import { required } from "../src/records.ts";
import { importCard } from "../src/save.ts";
import { act, type Scene } from "../src/story.ts";
import { observe } from "./kit/instrument.ts";
import { counterStory, probe, ready, state } from "./kit/reference.ts";

const directory = process.env.DQIX_FIXTURES ?? join(homedir(), ".local/share/dqix-mmo-next/fixtures");
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
type Service = Extract<Scene, { type: "service" }>;
export type Pause = <T>(h: Hero, record: T) => [Hero, T];

// Start from a real party placed at the selected counter. Both sides
// still have to find the conversation and dispatch its facility tag.
export function counter(map: number, npc: number, chapter: string, watch: RegExp) {
  const source = probe(
    new RegExp(`^FindTalkTargetNPC_|^QueueFacilityTask_|^func_ov017_021ba810|${watch.source}`),
  );
  const { p } = source,
    story = counterStory(p, chapter);
  const input = readFileSync(join(directory, "player-saves/four-gladiators.sav"));
  const h = importCard(input).hero;
  h.map = map;
  const rows = readPeople(p.rom, required(mapList(p.rom).maps.get(map)));
  const { point, trigger } = required(placements(h, rows, map, false).find((person) => person.npc === npc));
  const area = trigger[0];
  const x = area ? (required(area[0]) + required(area[2])) >> 1 : point.x;
  const z = area ? (required(area[1]) + required(area[3])) >> 1 : point.z + 4608;
  h.setPosition({ x, y: point.y, z, facing: 12867 });
  input.set(h.seal(), slotSize);
  function visit(prepare: (h: Hero) => void) {
    const initial = importCard(input).hero;
    prepare(initial);
    const save = Uint8Array.from(input);
    save.set(initial.seal(), slotSize);
    const c = ready(p, save);
    const g = c.game as typeof c.game & { trace: WebAssembly.Global; observer: WebAssembly.Table };
    for (let i = 0; i < 260; i++) c.frame({ buttons: 0 });
    const before = required(p.writeQuickSave(c.memory));
    const card = Uint8Array.from(c.save);
    const seconds = () => Number(((c.view.getBigUint64(g.gHost.value, true) >> 6n) << 6n) / 0x1ff6210n);
    const start = seconds();
    const elapsed = () => seconds() - start;
    story.field = {
      timeOfDay: c.view.getInt32(state + 0x3dc, true),
      message: area?.[4] ?? 0,
      talkCount: 0,
      zoneTalkCount: 0,
      npcPosition: [point.x, point.y, point.z],
    };
    let tick = 0,
      key = 0,
      tag = 0,
      talked = false;
    function run(
      buttons: (tick: number) => number,
      enter: (name: string, a: number, b: number, n: number) => void,
    ) {
      observe(g.observer, (j, a, b, n, k) => {
        const name = source.names[j] ?? "";
        if (!talked && k === -3 && name.startsWith("FindTalkTargetNPC_") && b)
          key = c.view.getUint16(b, true);
        if (k !== -2) return;
        if (name.startsWith("func_ov017_021ba810") && n === npc) talked = true;
        if (name.startsWith("QueueFacilityTask_")) tag = required(c.memory[a + 4 * b]);
        enter(name, a, b, n);
      });
      g.trace.value = 1;
      for (; tick < 5000; tick++) {
        c.frame({ buttons: buttons(tick) });
        if (talked && g.party_ready(0)) break;
      }
      g.trace.value = 0;
      assert(talked && tick < 5000);
      assert.equal(key, story.field?.message);
      return tick + 1;
    }
    function check(
      name: Service["name"] | null,
      apply: (hero: Hero, pause: Pause) => Hero | { hero: Hero; saved: Uint8Array },
      yes = true,
    ) {
      const after = p.writeQuickSave(c.memory);
      assert(after);
      for (const reload of [false, true]) {
        const pause: Pause = (hero, value) =>
          reload ? [Hero.read(hero.seal()), JSON.parse(JSON.stringify(value))] : [hero, value];
        let hero = importCard(before).hero;
        let scene = act(hero, story, { type: "field" }, { type: "talk", npc }, now).scene;
        for (let i = 0; i < 10 && scene.type === "dialogue"; i++) {
          [hero, scene] = pause(hero, scene);
          const prompt = scene.cursor.prompt;
          scene = act(
            hero,
            story,
            scene,
            prompt === "time"
              ? { type: "wait", ticks: scene.cursor.ticks }
              : { type: "reply", choice: prompt === "yesNo" ? (yes ? "yes" : "no") : "continue" },
            now,
          ).scene;
        }
        let log: Uint8Array = card;
        if (name) {
          assert(scene.type === "service" && scene.name === name && scene.counter);
          assert.equal(scene.counter.tags[0]?.tag, tag);
          [hero, scene] = pause(hero, scene);
          const result = apply(hero, pause);
          if (result instanceof Hero) hero = result;
          else {
            hero = result.hero;
            log = result.saved;
          }
          scene = act(hero, story, scene, { type: "return", service: name }, now).scene;
        } else assert.equal(tag, 0);
        assert.equal(scene.type, "field");
        addPlayTime(hero, elapsed() + importCard(before).hero.playTime - hero.playTime);
        const predicted = before.slice();
        assert.equal(Buffer.compare(log, c.save), 0);
        predicted.set(log.subarray(0, slotSize));
        predicted.set(hero.seal(), slotSize);
        const differences = [];
        for (let i = 0; i < after.length; i++) if (after[i] !== predicted[i]) differences.push(i - slotSize);
        assert.deepEqual(differences, []);
      }
    }
    return { c, run, check, elapsed, card };
  }
  return { p, visit };
}
