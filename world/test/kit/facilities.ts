import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { view } from "@dqix/rom/rom";
import { namedArchive, unfold } from "@dqix/rom/unfold";
import { line } from "../../src/dialogue.ts";
import { facilities, readFacilities } from "../../src/facilities.ts";
import { records, required } from "../../src/records.ts";
import { act, type StoryData } from "../../src/story.ts";
import { field } from "./items.ts";
import { flags, state } from "./reference.ts";

const { c, p, h } = field();
const g = c.game as typeof c.game & {
  _ZN9GameState20GetGameObjectByIndexEi(state: number, index: number): number;
  func_0206f550(tags: number, src: number, dest: number): number;
  func_ov017_021ba810(
    file: number,
    size: number,
    npc: number,
    step: number,
    key: number,
    talk: number,
    zone: number,
  ): number;
};
const file = 0x810000,
  tags = 0x820000,
  stripped = 0x830000;
const table = readFacilities(p.modules);
const dir = process.env.DQIX_STORY_TRIAL;
const data: StoryData = {
  facilities: table,
  controls: JSON.parse(readFileSync(`${dir}/controls.json`, "utf8")),
  quests: view(readFileSync(`${dir}/orders.bin`)),
  rows: [],
  talk: () => {
    throw Error("No script");
  },
};
const now = { year: 2009, month: 1, day: 1, hour: 0, minute: 0 };
const leader = c.view.getUint32(g._ZN9GameState20GetGameObjectByIndexEi(state, 0) + 0x130, true);
assert(leader);
function talk(npc: number, key: number, mode?: number) {
  data.field = { ...data.field, message: key };
  data.rows =
    mode === undefined
      ? []
      : [
          {
            row: 1,
            map: h.map,
            min: 0,
            max: 999999,
            kind: 0,
            conditions: [],
            actions: [{ code: 145, value: mode, extra: [] }],
          },
        ];
  return act(h, data, { type: "field" }, { type: "talk", npc }, now);
}
const seen = new Set<number>();
let scripts = 0,
  lines = 0,
  priority = 0;
for (const name of p.rom.paths.keys()) {
  if (!name.startsWith("data/scenario/") || !name.endsWith(".gp2")) continue;
  for (const unpack of unfold(p.rom.file(name)))
    for (const bytes of unpack()) {
      const buffer = Buffer.from(bytes.buffer, bytes.byteOffset, bytes.byteLength);
      if (!table.some(({ prefix }) => buffer.includes(prefix))) continue;
      assert(bytes.length < tags - file);
      const script = view(bytes);
      c.memory.set(bytes, file);
      data.talk = () => script;
      let opened = false;
      const rows = Array.from(records(script));
      const questIds = new Set(rows.filter((r) => r.op === 2 || r.op === 6).map((r) => required(r.args[0])));
      for (const { op, args } of rows) {
        const at = script.getUint32(4, true) + required(args.at(-1));
        const actual = facilities(script, at, table);
        c.memory.fill(0, tags, tags + 16);
        const n = g.func_0206f550(tags, file + at, stripped);
        assert.equal(actual.length, n);
        for (const [i, t] of actual.entries()) {
          assert.equal(t.tag, c.memory[tags + i]);
          assert.equal(t.argument, c.view.getInt16(tags + 8 + i * 2, true));
          seen.add(t.tag);
        }
        if (!n) continue;
        lines++;
        // Select against the entire dialogue, including any higher-priority
        // quest, night and wireless rows. The field supplies the talk-area key.
        const hp = op >= 5 ? 0 : 1;
        c.view.setInt32(leader + 4, hp, true);
        h.party(h.order.indexOf(0)).setStat("hp", hp);
        for (const id of questIds) {
          const condition = (op === 2 || op === 6) && args[0] === id ? args[1] : 0;
          const stage = condition === -1 ? 0 : condition === 3 ? 1 : condition === 2 ? 3 : 2;
          h.setQuestStage(id, stage);
          const at = flags + 0x2cc + (id >> 1),
            shift = (id & 1) * 4;
          c.memory[at] = (c.view.getUint8(at) & ~(3 << shift)) | (stage << shift);
        }
        const guest = op === 4,
          host = op === 3;
        c.view.setInt32(0x020fefec, guest ? 6 : host ? 5 : 0, true);
        c.view.setUint16(0x021015a0, +guest, true);
        c.memory[0x020fefec + 0x1038 + +guest] = +guest;
        const timeOfDay = args.length === 5 && args[2] ? 0 : 1;
        c.view.setInt32(state + 0x3dc, timeOfDay, true);
        const key = required(args.at(-2)),
          step = op === 2 ? 99 : Math.max(0, required(args[0])),
          count = key % 16;
        const npc = 1;
        const native = g.func_ov017_021ba810(file, bytes.length, npc, step, key, count, count);
        assert.equal(native, file + at);
        h.story = { ...h.story, step };
        data.field = {
          talkCount: count,
          zoneTalkCount: count,
          timeOfDay,
          party: guest ? "guest" : host ? "host" : "solo",
        };
        const result = talk(npc, key);
        const scene = result.scene;
        assert(scene.type === "service" && scene.counter, `${name} ${at} ${key}`);
        assert.deepEqual(scene.counter, { npc, key, offset: at, tags: actual });
        assert.equal(scene.name, actual[0]?.name);
        assert.deepEqual(result.effects, [scene]);
        const back = act(h, data, structuredClone(scene), { type: "return", service: scene.name }, now);
        assert.equal(back.scene.type, "field");
        if (op === 2 && required(args[0]) >= 128) {
          h.story = { ...h.story, step: 1 };
          const early = g.func_ov017_021ba810(file, bytes.length, npc, 1, key, count, count);
          assert.equal(line(h, script, data.field, key).offset, early - file);
          priority++;
        }
        opened = true;
      }
      if (opened) scripts++;
    }
}
assert.equal(scripts, 3560);
assert.equal(lines, 10540);
assert.equal(seen.size, 8);
// This shop has no facility tag. Check the dialogue override against
// every chapter archive that offers the connection conversation.
const npc = 0xd3;
h.map = 0xc3b5;
h.story = { ...h.story, step: 1 };
data.field = { timeOfDay: 1 };
c.view.setInt32(0x020fefec, 0, true);
c.view.setInt32(state + 0x3dc, 1, true);
c.view.setInt32(leader + 4, 1, true);
h.party(h.order.indexOf(0)).setStat("hp", 1);
let farewells = 0;
for (const name of p.rom.paths.keys()) {
  if (!/^data\/scenario\/R01[A-Z]0\.gp2$/.test(name)) continue;
  const read = namedArchive(p.rom.file(name));
  for (const language of ["en", "fr", "de", "it", "es"]) {
    const bytes = read(`${npc}_${language}.bin`);
    if (!bytes) continue;
    const script = view(bytes);
    if (!Array.from(records(script)).some((row) => row.args.at(-2) === 130)) continue;
    data.talk = () => script;
    c.memory.set(bytes, file);
    const farewell = g.func_ov017_021ba810(file, bytes.length, npc, 1, 130, 0, 0);
    assert(farewell);
    for (const key of [112, 114, 127, 131]) {
      const { scene } = talk(npc, key);
      assert(scene.type === "service" && scene.name === "onlineShop");
      const closed = act(h, data, structuredClone(scene), { type: "return", service: "onlineShop" }, now);
      assert.deepEqual(closed.effects, [{ type: "message", npc, key: 130, offset: farewell - file }]);
      farewells++;
    }
  }
}
assert(farewells);
for (const mode of [5, 6]) {
  const { scene } = talk(npc, 0, mode);
  assert(scene.type === "service" && scene.name === "onlineShop" && !scene.farewell);
}
console.log({ scripts, lines, priority, services: seen.size, farewells });
