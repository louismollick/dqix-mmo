import { readProgram } from "@dqix/rom/program";
import type { Rom } from "@dqix/rom/rom";
import type { Hero, Member } from "./hero.ts";
import { type HeroRules, levelEntry, refreshStats } from "./stats.ts";

export function readVocations(rom: Rom, modules = readProgram(rom)) {
  const main = modules.find((m) => m.name === "main");
  if (!main) throw Error("Missing vocation skills");
  const start = 0x020ee748 - main.base;
  return Array.from({ length: 13 }, (_, i) => main.bytes.slice(start + i * 5, start + i * 5 + 5));
}

type ProgressEvent =
  | { kind: "refused"; reason: "member" | "choice" | "points" }
  | { kind: "experience"; member: number; xp: number }
  | { kind: "level"; member: number; level: number; points: number }
  | { kind: "learnedSpell"; member: number; spell: number }
  | { kind: "allocated"; member: number; tree: number; points: number }
  | { kind: "learnedSkill"; member: number; skill: number };

export function availableSpells(m: Member, rules: HeroRules) {
  return rules.spells
    .filter((s) => s.job === m.vocation && s.level <= (m.levels[m.vocation] ?? 0))
    .map((s) => s.id);
}

// The battle decides the share and eligibility. ReadLevelEntries uses
// cumulative thresholds and points, even when crossing several levels.
export function gainExperience(h: Hero, rules: HeroRules, member: number, xp: number): ProgressEvent[] {
  const i = h.order.indexOf(member);
  if (i < 0 || h.party(i).npcKind) return [{ kind: "refused", reason: "member" }];
  if (!Number.isSafeInteger(xp) || xp < 0 || xp > 0xffffffff) return [{ kind: "refused", reason: "choice" }];
  const m = h.party(i),
    job = m.vocation,
    old = m.levels[job] ?? 0;
  const from = levelEntry(rules, job, old),
    limit = levelEntry(rules, job, 99).xp;
  const previous = m.xp[job] ?? 0;
  const total = Math.min(limit, previous + xp);
  m.xp[job] = total;
  const events: ProgressEvent[] = [{ kind: "experience", member, xp: total - previous }];
  let level = old;
  while (level < 99 && levelEntry(rules, job, level + 1).xp <= total) level++;
  if (level === old) return events;
  const points = Math.min(2600 - m.remainingSkillPoints, levelEntry(rules, job, level).points - from.points);
  m.remainingSkillPoints += points;
  m.levels[job] = level;
  refreshStats(m, rules);
  events.push({ kind: "level", member, level, points });
  for (const spell of rules.spells)
    if (spell.job === job && spell.level > old && spell.level <= level) {
      m.spells.set(spell.id);
      events.push({ kind: "learnedSpell", member, spell: spell.id });
    }
  return events;
}

// LearnNewSkillEntries scans every tree in table order. The zero-point
// manual at the end of each tree is granted by possession, never by spending.
export function learnSkills(m: Member, rules: HeroRules) {
  const learned: number[] = [];
  for (const skill of rules.skills) {
    if (!skill.points || skill.points > (m.skillPoints[skill.tree] ?? 0) || m.skills.has(skill.id)) continue;
    m.skills.set(skill.id);
    learned.push(skill.id);
  }
  return learned;
}
export function allocate(
  h: Hero,
  rules: HeroRules,
  vocations: ReturnType<typeof readVocations>,
  member: number,
  choices: readonly { tree: number; points: number }[],
): ProgressEvent[] {
  const index = h.order.indexOf(member);
  if (index < 0 || h.party(index).npcKind) return [{ kind: "refused", reason: "member" }];
  const m = h.party(index),
    trees = vocations[m.vocation];
  if (!trees || !choices.length) return [{ kind: "refused", reason: "choice" }];
  let left = m.remainingSkillPoints;
  const spent = m.skillPoints.slice();
  for (const { tree, points } of choices) {
    if (!tree || !trees.includes(tree) || !Number.isInteger(points) || points <= 0)
      return [{ kind: "refused", reason: "choice" }];
    const total = (spent[tree] ?? 0) + points;
    if (total > 100 || left < points) return [{ kind: "refused", reason: "points" }];
    left -= points;
    spent[tree] = total;
  }
  m.remainingSkillPoints = left;
  m.skillPoints.set(spent);
  const events: ProgressEvent[] = choices.map(({ tree, points }) => ({
    kind: "allocated",
    member,
    tree,
    points,
  }));
  for (const skill of learnSkills(m, rules)) events.push({ kind: "learnedSkill", member, skill });
  refreshStats(m, rules);
  return events;
}
