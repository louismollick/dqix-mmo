import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { BUTTONS } from "../../../server/src/console.ts";
import { addPlayTime } from "../../src/clock.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { church, confession } from "../../src/services.ts";
import { readHeroRules } from "../../src/stats.ts";
import { act } from "../../src/story.ts";
import { observe } from "./instrument.ts";
import { counterStory, party, probe, ready, state } from "./reference.ts";

const directory = process.env.DQIX_CARTRIDGE;
assert(directory);
const input = readFileSync(join(directory, "field/inn/input.sav"));
const source = probe(
  /^UpdateChurchMenuLoad_|StringList9GetStringEi|^SetMessageNumber_|^WriteSaveData_|^QueueJingle_|^StopJingle_/,
);
const { p } = source,
  story = counterStory(p, "M03D0"),
  rules = readHeroRules(p.rom);
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
let ticks = 0;
for (const confirm of [true, false]) {
  const c = ready(p, input);
  const g = c.game as typeof c.game & {
    GetFacilityTags_0206f504(): number;
    ClearFacilityTags_0206f510(tags: number): void;
    GetMessageWindow_020421a0(): number;
    func_0206f550(tags: number, src: number, dest: number): number;
    QueueFacilityTask_0206f6cc(tags: number, index: number): number;
    trace: WebAssembly.Global;
    observer: WebAssembly.Table;
  };
  for (let i = 0; i < 260; i++) c.frame({ buttons: 0 });
  const before = c.portable(null);
  assert(before);
  // Boot consumes the quick return before the church can touch the card.
  const card = Uint8Array.from(c.save);
  const h = Hero.read(before.subarray(slotSize));
  const seconds = () => Number(((c.view.getBigUint64(g.gHost.value, true) >> 6n) << 6n) / 0x1ff6210n);
  const start = seconds();
  const npc = 19,
    script = story.talk(npc);
  story.field = { timeOfDay: c.view.getInt32(state + 0x3dc, true), talkCount: 0, zoneTalkCount: 0 };
  const { scene } = act(h, story, { type: "field" }, { type: "talk", npc }, now);
  assert(scene.type === "service" && scene.name === "church" && scene.counter);
  const tags = g.GetFacilityTags_0206f504(),
    file = 0x820000;
  c.memory.set(new Uint8Array(script.buffer, script.byteOffset, script.byteLength), file);
  g.ClearFacilityTags_0206f510(tags);
  const buffer = c.view.getUint32(g.GetMessageWindow_020421a0() + 0x5c, true);
  assert.equal(g.func_0206f550(tags, file + scene.counter.offset, buffer), 1);
  assert.equal(c.memory[tags], scene.counter.tags[0]?.tag);
  let tick = 0,
    root = 0,
    stamp = -1;
  const cues: (number | { jingle: number } | "write" | "stopJingle")[] = [],
    numbers: number[] = [];
  observe(g.observer, (i, a, b, n, k) => {
    if (k !== -2) return;
    const name = source.names[i];
    if (name?.startsWith("UpdateChurchMenuLoad_")) root = a;
    if (!root) return;
    if (name?.startsWith("SetMessageNumber_")) numbers.push(n);
    if (c.memory[root + 0x588] !== 3) return;
    if (name?.includes("StringList9GetStringEi") && a === root + 0x64) cues.push(b);
    if (name?.startsWith("QueueJingle_")) cues.push({ jingle: b });
    if (name?.startsWith("StopJingle_")) cues.push("stopJingle");
    if (name?.startsWith("WriteSaveData_")) {
      assert.equal(n, 1);
      cues.push("write");
      stamp = seconds();
    }
  });
  g.trace.value = 1;
  assert.equal(g.QueueFacilityTask_0206f6cc(tags, 0), 0);
  for (tick = 1; tick <= 2100; tick++) {
    const cancel = !confirm && root && c.memory[root + 0x588] === 3 && c.memory[root + 0x580] === 1;
    c.frame({ buttons: tick % 15 === 0 ? (cancel ? BUTTONS.b : BUTTONS.a) : 0 });
    if (root && g.party_ready(0)) break;
  }
  g.trace.value = 0;
  assert(tick <= 2100);
  ticks += tick;
  assert.deepEqual(numbers, [
    h.gold,
    ...Array.from(h.order, (_, i) => {
      const m = h.party(i);
      return m.levels[m.vocation];
    }),
  ]);
  assert.deepEqual(cues, confession(confirm));
  if (confirm) {
    assert(stamp >= start);
    addPlayTime(h, stamp - start);
    const [ev] = church(h, rules, {
      kind: "church",
      map: h.map,
      card,
      boundary: {
        scene,
        map: h.map,
        visit: "solo",
        fight: false,
        visible: h.order.length,
        controlled: false,
      },
    });
    assert(ev?.kind === "saved");
    assert.equal(Buffer.compare(ev.card, c.save), 0);
    const cold = ready(p, ev.card);
    assert.equal(cold.view.getUint32(party + 0xf6c, true), h.gold);
  } else {
    assert.equal(stamp, -1);
    assert.equal(Buffer.compare(card, c.save), 0);
  }
  assert.equal(act(h, story, scene, { type: "return", service: "church" }, now).scene.type, "field");
}
console.log({ visits: 2, ticks });
