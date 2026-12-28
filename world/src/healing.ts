import { type Field, type FieldEvent, fieldUse, restoreAmount } from "./field.ts";
import type { Hero, Member } from "./hero.ts";
import { availableSpells } from "./progression.ts";
import type { FieldRandom } from "./random.ts";

function missing(m: Member) {
  return m.stat("maxHp") - m.stat("hp");
}
function priority(job: number) {
  switch (job) {
    case 2:
      return 10;
    case 10:
      return 8;
    case 6:
    case 9:
    case 11:
      return 5;
    case 5:
    case 12:
      return 3;
    default:
      return 0;
  }
}
function affordable(m: Member, field: Field, id: number) {
  const a = field.actions.get(id);
  return !!a && m.stat("mp") >= (m.skills.has(0x106) ? Math.ceil(0.75 * a.cost) : a.cost);
}
function choose(need: number, rolls: number[], full: boolean) {
  const [small = 0, medium = 0, large = 0] = rolls;
  if (need <= small) return 0x1e;
  if (need < medium * 2) return 0x1f;
  if (need < large * 3) return 0x20;
  if (full) return 0x21;
  return large ? 0x20 : medium ? 0x1f : 0x1e;
}
// The menu rolls an estimate for each spell before choosing a target's
// treatment. It reuses these estimates until the target or caster changes.
export function healAll(h: Hero, field: Field, r: FieldRandom) {
  const party = Array.from(h.order, (member, i) => {
    const m = h.party(i),
      spells = availableSpells(m, field.rules);
    const knows = (id: number) => m.spells.has(id) && spells.includes(id);
    const heals = Array.from({ length: 5 }, (_, i) => knows(26 + i) && m.stat("mp") >= 2);
    const count = heals.filter(Boolean).length;
    const base = priority(m.vocation);
    const bonus = m.spells.has(31) ? (knows(31) ? 200 : 0) : knows(30) ? 100 : 0;
    const score = !base || m.status.has(0) ? 0 : base + (m.backRow ? 5 : 0) + 4 * count + bonus;
    return { member, m, knows, heals, count, score };
  });
  const casters = party.filter((x) => x.score).sort((a, b) => b.score - a.score);
  const events: FieldEvent[] = [];
  const none: FieldEvent[] = [{ kind: "refused", reason: "noEffect" }];
  if (
    !party.some(
      ({ m }) =>
        !m.status.has(0) &&
        ((missing(m) && casters.some((x) => x.count)) ||
          (m.status.has(1) && casters.some((x) => x.m.spells.has(32) && affordable(x.m, field, 35)))),
    )
  )
    return none;
  let rank = 0;
  for (const target of party) {
    while (rank < casters.length) {
      const caster = casters[rank];
      if (!caster) break;
      const m = caster.m;
      const estimates = caster.heals.map((known, i) => {
        const a = field.actions.get(30 + i);
        return known && m.stat("mp") >= 2 && a?.damage ? restoreAmount(a, m, r) : 0;
      });
      let cast = false;
      if (target.m.status.has(1)) {
        const curer = casters.find((x) => x.knows(32) && affordable(x.m, field, 35));
        if (curer) {
          const result = fieldUse(h, field, r, {
            kind: "cast",
            member: curer.member,
            action: 35,
            target: target.member,
          });
          if (result[0]?.kind !== "refused") {
            events.push(...result);
            cast = true;
          }
        }
      }
      if (!caster.count && !cast) {
        rank++;
        continue;
      }
      if (target.m.status.has(0)) break;
      while (missing(target.m)) {
        const [small = 0, medium = 0, large = 0, , multi = 0] = estimates;
        const full = !!caster.heals[3] && !!estimates.some(Boolean);
        const group =
          multi > medium &&
          party.length === 4 &&
          affordable(m, field, 34) &&
          party.every(
            ({ m }) => !m.status.has(0) && missing(m) >= medium && (!full || missing(m) <= 6 * multi),
          ) &&
          (party.every(({ m }) => missing(m) > small) ||
            party.every(({ m }) => missing(m) > medium) ||
            (large > 0 && party.every(({ m }) => missing(m) < 2 * multi)));
        let action = group ? 34 : choose(missing(target.m), estimates, full);
        while (action >= 30 && !affordable(m, field, action)) action--;
        if (action < 30) break;
        const result = fieldUse(h, field, r, {
          kind: "cast",
          member: caster.member,
          action,
          target: group ? "party" : target.member,
        });
        if (result[0]?.kind === "refused") break;
        events.push(...result);
        cast = true;
      }
      if (!missing(target.m)) {
        if (cast && !target.m.status.has(1)) rank = 0;
        break;
      }
      rank++;
    }
  }
  return events.length ? events : none;
}
