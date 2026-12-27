import { latin1 } from "@dqix/rom/rom";
import type { Console, Input } from "./console.ts";
import { readVitals } from "./vitals.ts";

// A command names a member and an action, never a cursor position. Held
// items can be identical. Their slot includes the gap before equipped gear.
export type Command = { member: number; target?: number } & (
  | { kind: "attack" | "defend" | "coup" }
  | { kind: "spell" | "ability"; id: number }
  | { kind: "item"; slot: number; id: number }
);
export type Turn = { revision: string; commands: readonly Command[] };

// The journal keeps the accepted native rows, independent of the attachment's
// revision. High bits select an offered row, low byte its target or 255.
export type BattleInput = {
  generation: number;
  flee: boolean;
  picks: [number, number, number, number];
};
const kinds = ["attack", "spell", "defend", "ability", "item", "coup"] as const;
const openers = ["fight", "misc", "examine", "flee"] as const;
const blocked = [null, "equipment", "mp", "gold", "target", "charge"] as const;
const gear = ["torso", "legs", null, null, "arms", "feet", "head", "weapon", "shield", "accessory"] as const;
const state = 0x020f33d8;

function scope(range: number, window: number) {
  if (window === 14) return (range & 15) === 4 ? "group" : "enemy";
  if (window === 18) return "ally";
  if (window === 19) return "ownParty";
  if (window === 20) return "otherAlly";
  if (range === 0x13) return "allEnemies";
  if (range === 0x14) return "group";
  if (range >> 4 === 1) return "enemy";
  if (range === 0x21) return "self";
  if (range >> 4 === 2) return (range & 15) >= 3 && range !== 0x27 ? "allAllies" : "self";
  return "none";
}

function read(c: Console, offer: number) {
  const { view: v, memory: m } = c;
  const word = (at: number) => v.getUint32(at, true);
  const half = (at: number) => v.getUint16(at, true);
  const byte = (at: number) => v.getUint8(at);
  const ui = word(offer + 4);
  const scene = ui - 0x3760;
  const battle = word(scene + 0x29c);
  const vitals = readVitals(c, true);
  if (!vitals?.battle) return;
  const enemies: { id: number; slot: number; group: number; monster: number; name: string }[] = [];
  for (let slot = 0; slot < word(offer + 12); slot++) {
    const id = word(ui + 0x1d3c + slot * 4);
    if (id < 192 || id >= 200) return;
    const obj = word(state + 8 + id * 4);
    if (!obj) return;
    const bytes = m.subarray(obj + 0x14c, obj + 0x14c + 64);
    const end = bytes.indexOf(0);
    if (end < 0) return;
    enemies.push({
      id,
      slot,
      group: word(ui + 0x1d1c + slot * 4),
      monster: half(word(obj + 0x144) + 8),
      name: latin1(bytes.subarray(0, end)),
    });
  }
  const commands = [];
  for (let i = 0; i < 4; i++) {
    const kind = openers[word(offer + 16 + i * 4)];
    if (kind) commands.push(kind);
  }
  const own = m.subarray(ui + 0x70, ui + 0x74);
  const members = vitals.members.map((member) => {
    const actor = word(state + 8 + member.id * 4);
    const data = word(actor + 0x150);
    const panel = ui + 0x958 + member.id * 0x448;
    const tactic = byte(data + 0x94c);
    const status = word(panel + 0x28);
    const actions = [];
    for (let index = 0; index < word(offer + 36); ++index) {
      const row = offer + 40 + index * 12;
      if (byte(row + 4) !== member.id) continue;
      const kind = kinds[byte(row + 5)];
      if (!kind) throw Error("Unknown battle command");
      const id = half(row);
      const slot = byte(row + 6);
      const window = byte(row + 8);
      const mask = byte(row + 9);
      const disabled = blocked[byte(row + 10)];
      const cost = half(row + 2);
      const equipment =
        kind === "item" && half(data + 0x454 + slot * 2) !== id
          ? gear.find((name, i) => name && half(data + 0x488 + i * 2) === id)
          : undefined;
      actions.push({
        kind,
        id,
        index,
        slot,
        scope: scope(byte(row + 7), window),
        ...(mask && {
          targets:
            window === 14
              ? enemies.filter((e) => mask & (1 << e.slot)).map((e) => e.id)
              : vitals.members.filter((m) => mask & (1 << m.id)).map((m) => m.id),
        }),
        ...(cost && (byte(row + 11) ? { gold: cost } : { mp: cost })),
        ...(disabled && { disabled }),
        ...(equipment && { equipment }),
      });
    }
    const control = !own.includes(member.id)
      ? "remote"
      : actions.length
        ? "manual"
        : !member.hp || status & 0x80019
          ? "incapacitated"
          : !byte(panel + 0x87) || !byte(panel + 0x445)
            ? "forced"
            : tactic !== 5
              ? "ai"
              : "forced";
    return {
      ...member,
      control,
      status,
      tactic,
      actions,
      spell: half(data + 0x960),
      ability: half(data + 0x962),
    } as const;
  });
  return {
    revision: crypto.randomUUID(),
    round: word(battle + 0x8e20),
    surprise: byte(battle + 0x8e49),
    commands,
    canEscape: !!word(offer + 32),
    members,
    enemies,
    order: [...own].filter((id) => members.some((m) => m.id === id && m.control === "manual")),
  };
}
export type BattlePrompt = NonNullable<ReturnType<typeof read>>;
const offers = new WeakMap<Console, { generation: number; prompt: BattlePrompt }>();

export function forgetBattle(c: Console) {
  offers.delete(c);
}

/** Only an actual idle party command window can be replaced. Tactics,
 * equipment, line-up, examine and joint consent stay with their native tasks. */
export function battlePrompt(c: Console) {
  const at = c.game.battle_prompt();
  if (!at) {
    forgetBattle(c);
    return;
  }
  const generation = c.view.getUint32(at, true);
  const old = offers.get(c);
  if (old?.generation === generation) return old.prompt;
  const prompt = read(c, at);
  if (prompt) offers.set(c, { generation, prompt });
  return prompt;
}

type Answer = { input: Input } | { reason: "stale" | "invalid" | NonNullable<(typeof blocked)[number]> };

// Resolve on the owning seat just before Game.advance or Visit.advance. The
// native side checks the entire set again before touching the first panel.
function prepare(c: Console, revision: string, commands?: readonly Command[]): Answer {
  const prompt = battlePrompt(c);
  if (!prompt || prompt.revision !== revision) return { reason: "stale" };
  const entry = offers.get(c);
  if (!entry || !prompt.commands.includes(commands ? "fight" : "flee")) return { reason: "invalid" };
  const picks: BattleInput["picks"] = [-1, -1, -1, -1];
  if (commands) {
    if (commands.length !== prompt.order.length) return { reason: "invalid" };
    for (const [i, command] of commands.entries()) {
      if (!command || command.member !== prompt.order[i]) return { reason: "invalid" };
      const member = prompt.members.find((m) => m.id === command.member);
      const action = member?.actions.find(
        (a) =>
          a.kind === command.kind &&
          (!("id" in command) || a.id === command.id) &&
          (!("slot" in command) || a.slot === command.slot),
      );
      if (
        !action ||
        (["item", "spell", "ability"].includes(action.kind) && !("id" in command)) ||
        (action.kind === "item" && !("slot" in command))
      )
        return { reason: "invalid" };
      if (action.disabled) return { reason: action.disabled };
      const target = command.target;
      if (target === undefined ? action.targets : !action.targets?.includes(target))
        return { reason: "invalid" };
      const enemy = prompt.enemies.find((e) => e.id === target);
      picks[command.member] = (action.index << 8) | (enemy?.slot ?? target ?? 255);
    }
  }
  return { input: { buttons: 0, turn: { generation: entry.generation, flee: !commands, picks } } };
}

export function submitTurn(c: Console, turn: Turn): Answer {
  if (!Array.isArray(turn?.commands)) return { reason: "invalid" };
  return prepare(c, turn.revision, turn.commands);
}

export function flee(c: Console, revision: string) {
  return prepare(c, revision);
}
