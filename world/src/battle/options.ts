import type { BattleMove, BattlePrompt } from "@dqix/wire/battle";
import { panelItems, panelSkills } from "./arena.ts";
import type { Battle } from "./battle.ts";
import type { Rules } from "./tables.ts";
import { required } from "./types.ts";

// A defeated actor can still own its slot until the next round.
export function enemyTargets(b: Battle) {
  return b.round.actors
    .slice(b.party.members.length)
    .flatMap((a, i) => (a.enemy && !a.enemy.dead && a.hp > 0 ? [192 + i] : []));
}

type Moves = Pick<
  BattlePrompt["members"][number],
  "attack" | "defend" | "coup" | "spells" | "abilities" | "items"
>;

function panel(rules: Rules, b: Battle, member: number) {
  const { members } = b.party;
  const i = members.findIndex((m) => m.id === member),
    m = required(members[i]),
    actor = required(b.round.actors[i]);
  const enemies = enemyTargets(b);
  const groups = new Set(enemies.map((id) => b.round.actors[members.length + id - 192]?.enemy?.group));
  function enemy(id: number, range: number): BattleMove {
    const scope = range === 3 ? "allEnemies" : range === 4 ? "group" : "enemy";
    const auto = range === 3 || (range === 4 ? groups.size : enemies.length) === 1;
    return {
      id,
      scope,
      ...(!auto && enemies.length && { targets: enemies }),
      ...(!enemies.length && { disabled: "target" }),
    };
  }
  function move(id: number, item = false): BattleMove {
    const row = rules.moves.get(id);
    if (!row) return enemy(id, 2);
    const side = row.readUInt8(9) & 3;
    let range = row.readUInt8(23) >> 4;
    if (side === 1) return enemy(id, range);
    if (side !== 2) return { id, scope: "none" };
    if (range === 6) range = m.learned.includes(0xe6) ? 3 : 2;
    if (range === 1)
      return {
        id,
        scope: "self",
        ...((id === 0xb9 || id === 0xb6) && members.length === 1 && { disabled: "target" }),
      };
    if (range === 3 || range === 4) return { id, scope: "allAllies" };
    if (range === 8 && members.length === 1) return { id, scope: "allAllies", disabled: "target" };
    if (
      members.length === 1 ||
      (item && range === 7 && members.filter((a) => a.seat === m.seat).length === 1)
    )
      return { id, scope: "self" };
    const scope = range === 7 ? "ownParty" : range === 8 ? "otherAlly" : "ally";
    const revive = ((row.readUInt16LE(24) >> 5) & 127) === 0x12;
    const targets = members.flatMap((person, j) => {
      if ((scope === "ownParty" && person.seat !== m.seat) || (scope === "otherAlly" && person.id === member))
        return [];
      const dead = !!(required(b.round.actors[j]).status & 1);
      return item || id === 0x26 || id === 0x27 || id === 0x54 || dead === revive ? [person.id] : [];
    });
    return targets.length ? { id, scope, targets } : { id, scope, disabled: "target" };
  }
  return { actor, m, move, enemy };
}

export function options(rules: Rules, b: Battle, member: number): Moves {
  const { actor, m, move, enemy } = panel(rules, b, member);
  const spells: BattleMove[] = [],
    abilities: BattleMove[] = [];
  for (const { id, usable, kind } of panelSkills(rules, m)) {
    if (kind !== 1 && kind !== 2) continue;
    const row = required(rules.moves.get(id)),
      base = row.readUInt8(8);
    const gold = kind === 1 && ((row.readUInt8(45) >> 2) & 15) === 6;
    const cost = gold
      ? row.readUInt16LE(50)
      : actor.timedEffects & 0x200
        ? 0
        : kind === 2 && id === 0x28
          ? 20
          : base === 255
            ? 1
            : m.learned.includes(0x106)
              ? Math.ceil(base * 0.75)
              : base;
    const balance = gold ? required(b.party.wallets[m.seat]) : actor.mp;
    const action = move(id);
    if (!usable) action.disabled = "equipment";
    else if (balance < cost) action.disabled = gold ? "gold" : "mp";
    (kind === 1 ? abilities : spells).push({ ...action, ...(gold ? { gold: cost } : { mp: cost }) });
  }
  const items = panelItems(m, b.party.itemOrder).flatMap((id, slot) => {
    if (id <= 0) return [];
    const action = rules.itemRow(id)?.readUInt16LE(22) ?? 0;
    return [{ ...move(action, true), id, slot }];
  });
  const weapon = m.params[0] ?? -1,
    flags = weapon < 0 ? 0 : rules.param.readUInt8(weapon);
  const coup = move(m.coup);
  if (!(actor.actionFlags & (1 << 27))) coup.disabled = "charge";
  return {
    attack: enemy(1, flags & 2 ? 3 : flags & 1 ? 4 : 2),
    defend: { id: 3, scope: "none" },
    coup,
    items,
    spells,
    abilities,
  };
}

// BattleCoOpOptions lists unique actions in vocation order, then the
// option to keep each member's individual move.
export function jointOptions(b: Battle) {
  const options = new Set<number>();
  for (const m of b.party.members.toSorted((a, b) => a.job - b.job))
    if (m.joint && (b.encounter.script === null || m.joint !== 0x20a)) options.add(m.joint);
  return [...options, 0];
}

export function jointMoves(rules: Rules, b: Battle): BattleMove[] {
  const ids = jointOptions(b);
  if (ids.length === 1) return [];
  const { move } = panel(rules, b, required(b.party.members[0]).id);
  return ids.map((id) => (id ? move(id) : { id, scope: "none" }));
}

// The UI omits a target when the panel picks it automatically. Store the
// resolved actor in the round so reloading it never needs a cursor position.
export function resolveTarget(b: Battle, member: number, move: BattleMove | undefined, target?: number) {
  if (!move || move.disabled) throw Error("Unavailable command");
  if (move.targets) {
    if (target === undefined || !move.targets.includes(target)) throw Error("Invalid target");
    return target;
  }
  const automatic =
    move.scope === "enemy" || move.scope === "group" || move.scope === "allEnemies"
      ? required(enemyTargets(b)[0])
      : member;
  if (target !== undefined && target !== automatic) throw Error("Invalid target");
  return automatic;
}
