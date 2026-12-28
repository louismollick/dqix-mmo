import assert from "node:assert/strict";
import { allocate, gainExperience, learnSkills, readVocations } from "../../src/progression.ts";
import { levelEntry, readHeroRules } from "../../src/stats.ts";
import { field } from "./items.ts";
import { member, state } from "./reference.ts";

const { c, p, h, items } = field();
const g = c.game as typeof c.game & {
  func_02084e4c(member: number, before: number, amount: number, cap: number): number;
  GetVocationSkill_020dd11c(job: number, index: number): number;
  LearnNewSkillEntries_0209a678(table: number, actor: number, output: number): number;
  LearnVocationSpellsAboveLevel_0209aa54(
    table: number,
    actor: number,
    output: number,
    previous: number,
  ): number;
  ReadLevelEntries_02082490(out: number, data: number, size: number, level: number, xp: number): number;
};
const rules = readHeroRules(p.rom, items),
  jobs = readVocations(p.rom, p.modules);
const m = h.party(h.order.indexOf(0)),
  at = member(c, 0);
const actor = c.view.getUint32(state + 8, true),
  output = 0x810000,
  file = 0x820000;
g.field_actions(0);
const table = c.fieldTables;
assert(table && actor);
let gains = 0,
  spells = 0,
  skills = 0,
  allocations = 0;
for (const [job, trees] of jobs.entries()) {
  const bytes = p.rom.file(`data/prm/level${job}.bin`);
  c.memory.set(bytes, file);
  m.vocation = job;
  c.view.setUint32(at + 0x950, job, true);
  for (const initial of [0, 2598, 2599, 2600]) {
    const max = levelEntry(rules, job, 99).xp;
    m.levels[job] = 1;
    m.xp[job] = 0;
    m.remainingSkillPoints = initial;
    const gain = gainExperience(h, rules, 0, max);
    g.ReadLevelEntries_02082490(output, file, bytes.length, 1, max);
    const points = g.func_02084e4c(at, initial, c.view.getUint16(output + 44, true) >>> 7, 2600);
    assert.deepEqual(gain[1], { kind: "level", member: 0, level: 99, points });
    assert.equal(m.remainingSkillPoints, initial + points);
    assert.deepEqual(gainExperience(h, rules, 0, 1), [{ kind: "experience", member: 0, xp: 0 }]);
  }
  m.levels[job] = 1;
  m.xp[job] = 0;
  m.remainingSkillPoints = 0;
  let unspent = 0;
  m.spells.bytes.fill(0);
  c.memory.fill(0, at + 0x910, at + 0x919);
  for (let level = 2; level <= 99; level++) {
    const xp = levelEntry(rules, job, level).xp;
    const previous = level - 1;
    const current: number = m.xp[job] ?? 0;
    if (xp > current) assert.equal(gainExperience(h, rules, 0, xp - current - 1).length, 1);
    const events = gainExperience(h, rules, 0, xp - (m.xp[job] ?? 0));
    const hit = g.ReadLevelEntries_02082490(output, file, bytes.length, previous, xp);
    assert.equal(hit, level);
    assert.equal(m.levels[job], hit);
    assert.equal(m.xp[job], xp);
    unspent += c.view.getUint16(output + 44, true) >>> 7;
    assert.equal(m.remainingSkillPoints, unspent);
    assert.deepEqual(events[1], {
      kind: "level",
      member: 0,
      level,
      points: c.view.getUint16(output + 44, true) >>> 7,
    });
    c.view.setUint16(at + 0x16c + job * 2, level, true);
    const n = g.LearnVocationSpellsAboveLevel_0209aa54(table + 8, actor, output, previous);
    assert.deepEqual(
      events.slice(2),
      Array.from(c.memory.subarray(output, output + n), (spell) => ({
        kind: "learnedSpell",
        member: 0,
        spell,
      })),
    );
    assert.equal(Buffer.compare(m.spells.bytes, c.memory.subarray(at + 0x910, at + 0x919)), 0);
    spells += n;
    gains++;
  }
  assert.equal(gainExperience(h, rules, 0, 100)[0]?.kind, "experience");
  assert.equal(m.xp[job], levelEntry(rules, job, 99).xp);
  for (const [index, tree] of trees.entries()) {
    assert.equal(tree, g.GetVocationSkill_020dd11c(job, index));
    if (!tree) continue;
    m.skillPoints.fill(0);
    m.skills.bytes.fill(0);
    m.remainingSkillPoints = 100;
    c.memory.fill(0, at + 0x8ec, at + 0x910);
    for (let points = 1; points <= 100; points++) {
      c.memory.fill(0, at + 0x464, at + 0x464 + 27);
      c.memory[at + 0x464 + tree] = points;
      const n = g.LearnNewSkillEntries_0209a678(table, actor, output);
      const events = allocate(h, rules, jobs, 0, [{ tree, points: 1 }]);
      assert.equal(events[0]?.kind, "allocated");
      assert.deepEqual(
        events.slice(1),
        Array.from(new Uint16Array(c.memory.buffer, output, n), (skill) => ({
          kind: "learnedSkill",
          member: 0,
          skill,
        })),
      );
      assert.equal(Buffer.compare(m.skills.bytes, c.memory.subarray(at + 0x8ec, at + 0x910)), 0);
      assert.equal(m.remainingSkillPoints, 100 - points);
      skills += n;
      allocations++;
    }
    assert.deepEqual(learnSkills(m, rules), []);
  }
}
console.log({ gains, spells, allocations, skills });
for (const invalid of [-1, 0x100000000, 0.5, NaN])
  assert.deepEqual(gainExperience(h, rules, 0, invalid), [{ kind: "refused", reason: "choice" }]);
for (const id of [-1, 4])
  assert.deepEqual(gainExperience(h, rules, id, 1), [{ kind: "refused", reason: "member" }]);
for (const n of [0, 0xffffffff]) {
  const final = levelEntry(rules, m.vocation, 99).xp;
  m.xp[m.vocation] = final;
  m.levels[m.vocation] = 99;
  assert.deepEqual(gainExperience(h, rules, 0, n), [{ kind: "experience", member: 0, xp: 0 }]);
}
