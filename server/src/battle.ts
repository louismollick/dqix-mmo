import { latin1 } from "@dqix/rom/rom";
import type { BattlePrompt, BattleRequest, Command, Turn } from "@dqix/wire/battle";
import type { Console } from "./console.ts";
import { heroSlot, readVitals } from "./vitals.ts";

export type { BattlePrompt, Command, Turn } from "@dqix/wire/battle";
// The journal keeps the accepted native rows, independent of the attachment's
// revision. High bits select an offered row, low byte its target or 255.
export type BattleInput = {
  generation: number;
  flee: boolean;
  joint: number;
  picks: [number, number, number, number];
};
const kinds = ["attack", "spell", "defend", "ability", "item", "coup", "coOp"] as const;
const openers = ["fight", "misc", "examine", "flee"] as const;
const blocked = [null, "equipment", "mp", "gold", "target", "charge"] as const;
const gear = [
  "torso",
  "legs",
  null,
  null,
  null,
  "arms",
  "feet",
  "head",
  "weapon",
  "shield",
  "accessory",
] as const;
const state = 0x020f33d8;
const enemySize = 276;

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
  // Only the native target list is selectable. The game has already
  // excluded hidden and dead combatants and assigned letter suffixes.
  const text = (at: number) => {
    const bytes = m.subarray(at, at + 128);
    const end = bytes.indexOf(0);
    return end < 0 ? "" : latin1(bytes.subarray(0, end));
  };
  const enemies = Array.from({ length: word(offer + 12) }, (_, slot) => {
    const at = offer + 40 + slot * enemySize;
    return {
      id: word(at),
      slot,
      group: word(at + 4),
      monster: word(at + 8),
      name: text(at + 12),
      plural: text(at + 140),
      x: v.getInt32(at + 268, true),
      y: v.getInt32(at + 272, true),
    };
  });
  const commands: (typeof openers)[number][] = [];
  for (let i = 0; i < 4; i++) {
    const kind = openers[word(offer + 16 + i * 4)];
    if (kind) commands.push(kind);
  }
  const own = m.subarray(ui + 0x70, ui + 0x74);
  const rows = Array.from({ length: word(offer + 36) }, (_, index) => {
    const row = offer + 40 + 8 * enemySize + index * 12;
    const kind = kinds[byte(row + 5)];
    if (!kind) throw Error("Unknown battle command");
    const amount = half(row + 2);
    const window = byte(row + 8);
    const mask = byte(row + 9);
    const disabled = blocked[byte(row + 10)];
    const equipment = kind === "item" && gear[amount - 1];
    const move = {
      id: half(row),
      scope: scope(byte(row + 7), window),
      ...(mask && {
        targets:
          window === 14
            ? enemies.filter((e) => mask & (1 << e.slot)).map((e) => e.id)
            : vitals.members.filter((m) => mask & (1 << m.id)).map((m) => m.id),
      }),
      ...(disabled && { disabled }),
      ...(kind === "ability" || kind === "spell" ? (byte(row + 11) ? { gold: amount } : { mp: amount }) : {}),
    } as const;
    const member = byte(row + 4);
    if (kind === "item")
      return {
        member,
        kind,
        move: { ...move, slot: byte(row + 6), ...(equipment && { equipment }) },
      } as const;
    return { member, kind, move } as const;
  });
  const panels = [0, 1, 2, 3].map((i) => ui + 0x958 + i * 0x448);
  const members = vitals.members.map((member) => {
    const actor = word(state + 8 + member.id * 4);
    const data = word(actor + 0x150);
    const panel = panels.find((p) => word(p + 0x4c) === member.id);
    const tactic = byte(data + 0x94c);
    const status = panel ? word(panel + 0x28) : 0;
    const actions = rows.filter((r) => r.member === member.id && r.kind !== "coOp");
    const list = (kind: Command["kind"]) => actions.filter((r) => r.kind === kind).map((r) => r.move);
    function control() {
      if (!panel) return "absent";
      if (!own.includes(member.id)) return "remote";
      if (actions.length) return "manual";
      if (!member.hp || status & 0x80019) return "incapacitated";
      if (!byte(panel + 0x87) || !byte(panel + 0x445)) return "forced";
      return tactic === 5 ? "forced" : "ai";
    }
    return {
      ...member,
      colour: half(0x02109dcc + 32 * byte(data + 0x56a) + 30),
      control: control(),
      status,
      tactic,
      attack: list("attack")[0],
      spells: list("spell"),
      defend: list("defend")[0],
      abilities: list("ability"),
      items: actions.filter((r) => r.kind === "item").map((r) => r.move),
      coup: list("coup")[0],
      spell: half(data + 0x960),
      ability: half(data + 0x962),
    } as const;
  });
  const prompt = {
    revision: crypto.randomUUID(),
    language: word(c.game.gInput.value + 28),
    owner: byte(word(scene + 0x2a0) + 0x2a),
    round: word(battle + 0x8e20),
    surprise: byte(battle + 0x8e49),
    partyRow: byte(ui + 0x1d69),
    commands,
    // These lead to the game's other windows. A boss can still accept
    // the Flee command even though the game will deny the escape.
    misc: {
      tactics: !byte(offer + 9) && !byte(offer + 11),
      equipment: byte(offer + 9) ? ("hero" as const) : ("party" as const),
      lineUp: byte(offer + 10),
      callToArms: !!c.receiveParty && heroSlot(v) === 0,
    },
    coOp: rows.filter((r) => r.kind === "coOp").map((r) => r.move),
    canEscape: !!word(offer + 32),
    members,
    enemies,
    order: [...own].filter((id) => members.some((m) => m.id === id && m.control === "manual")),
  } satisfies BattlePrompt;
  return { generation: word(offer), prompt, rows };
}
type Offer = NonNullable<ReturnType<typeof read>>;

const offers = new WeakMap<Console, Offer>();

export function forgetBattle(c: Console) {
  offers.delete(c);
}

/** Only an actual idle party command window can be replaced. Tactics,
 * equipment, line-up, examine and Visit votes stay with their native tasks. */
export function battlePrompt(c: Console) {
  const at = c.game.battle_prompt();
  if (!at) {
    forgetBattle(c);
    return;
  }
  const generation = c.view.getUint32(at, true);
  const old = offers.get(c);
  if (old?.generation === generation) return old.prompt;
  const offer = read(c, at);
  if (offer) offers.set(c, offer);
  return offer?.prompt;
}

type Answer =
  | { input: { buttons: 0; turn: BattleInput } }
  | { reason: "stale" | "invalid" | NonNullable<(typeof blocked)[number]> };

function pick(offer: Offer, row: Offer["rows"][number], target?: number) {
  const { move: action } = row;
  const index = offer.rows.indexOf(row);
  if (target === undefined) return action.targets ? undefined : (index << 8) | 255;
  if (!action.targets?.includes(target)) return;
  const enemy = offer.prompt.enemies.find((e) => e.id === target);
  return (index << 8) | (enemy?.slot ?? target);
}

// Resolve on the owning seat just before Game.advance or Visit.advance. The
// native side checks the entire set again before touching the first panel.
function prepare(c: Console, revision: string, turn?: Turn): Answer {
  const prompt = battlePrompt(c);
  if (!prompt || prompt.revision !== revision) return { reason: "stale" };
  const entry = offers.get(c);
  if (!entry || !prompt.commands.includes(turn ? "fight" : "flee")) return { reason: "invalid" };
  const picks: BattleInput["picks"] = [-1, -1, -1, -1];
  let joint = -1;
  if (turn) {
    const { commands } = turn;
    if (commands.length !== prompt.order.length) return { reason: "invalid" };
    for (const [i, command] of commands.entries()) {
      if (!command || command.member !== prompt.order[i]) return { reason: "invalid" };
      const action = entry.rows.find(({ member, kind, move: a }) => {
        if (member !== command.member || kind === "coOp" || kind !== command.kind) return false;
        if (command.kind === "item") return kind === "item" && a.id === command.id && a.slot === command.slot;
        if (command.kind === "ability" || command.kind === "spell") return a.id === command.id;
        return true;
      });
      if (!action) return { reason: "invalid" };
      const size =
        command.kind === "item" ? 4 : command.kind === "spell" || command.kind === "ability" ? 3 : 2;
      if (Object.keys(command).length !== size + Number(command.target !== undefined))
        return { reason: "invalid" };
      if (action.move.disabled) return { reason: action.move.disabled };
      const value = pick(entry, action, command.target);
      if (value === undefined) return { reason: "invalid" };
      picks[command.member] = value;
    }
    const allCharged = commands.length === 4 && commands.every((c) => c.kind === "coup");
    const coOp = turn.coOp === undefined && allCharged && prompt.coOp.length ? { id: 0 } : turn.coOp;
    if (coOp !== undefined) {
      if (!coOp || Object.keys(coOp).length !== 1 + Number(coOp.target !== undefined) || !allCharged)
        return { reason: "invalid" };
      const action = entry.rows.find((r) => r.kind === "coOp" && r.move.id === coOp.id);
      if (!action || action.move.disabled) return { reason: "invalid" };
      const value = pick(entry, action, coOp.target);
      if (value === undefined) return { reason: "invalid" };
      joint = value;
    }
  }
  return { input: { buttons: 0, turn: { generation: entry.generation, flee: !turn, picks, joint } } };
}

export function submitTurn(c: Console, turn: Turn): Answer {
  if (!Array.isArray(turn?.commands) || Object.keys(turn).length !== 2 + Number(turn.coOp !== undefined))
    return { reason: "invalid" };
  return prepare(c, turn.revision, turn);
}

export function flee(c: Console, revision: string): Answer {
  return prepare(c, revision);
}

export function battleInput(c: Console, request: BattleRequest) {
  const { revision } = request;
  if (request.type === "submitTurn") {
    const { type, id, ...turn } = request;
    return submitTurn(c, turn);
  }
  if (request.type === "flee") return flee(c, revision);
  const offer = offers.get(c);
  if (!offer || battlePrompt(c)?.revision !== revision || !offer.prompt.commands.includes(request.page))
    return { reason: "stale" } as const;
  return { input: { buttons: 0, battleMenu: { generation: offer.generation, page: request.page } } } as const;
}
