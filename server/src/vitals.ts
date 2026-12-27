import { latin1 } from "@dqix/rom/rom";
import type { MemberVitals, PartyVitals } from "@dqix/wire/vitals";
import type { Console } from "./console.ts";

const STATE = 0x020f33d8;
const ORDER = 0x020f8af5;
const PLACE = 0x020fb3f0;
const MESSAGE_WINDOW = 0x0210781c;

// The local Hero already has a slot while a Visit is rebuilding the roster.
export function heroSlot(view: DataView) {
  return view.getUint32(STATE + 0x3ac, true);
}

function pointer(view: DataView, at: number, size: number) {
  const p = view.getUint32(at, true);
  return p >= 0x02000000 && p + size <= 0x02400000 ? p : 0;
}

export function fieldBody(view: DataView, slot: number) {
  const member = pointer(view, STATE + 8 + 4 * slot, 12);
  const model = member && pointer(view, member + 8, 8);
  return model && view.getUint32(model + 4, true);
}

function battleScene(view: DataView) {
  // The battle overlay also stays loaded outdoors. Only a running encounter has a BattleScene.
  const resources = pointer(view, STATE, 0x371c);
  const manager = resources && pointer(view, resources + 0x3718, 0x6b0);
  return manager && pointer(view, manager + 0x6ac, 0x780c);
}

// The joint choice (23) and its target (25) use native buttons after Fight.
// A finished seat waits in window 100 until the other votes arrive.
export function jointVoteState({ view }: Console) {
  const scene = battleScene(view);
  if (
    !scene ||
    view.getUint32(scene + 0xea8, true) !== 7 ||
    view.getUint32(scene + 0xeac, true) !== 4 ||
    view.getInt8(scene + 0x7712) !== -1
  )
    return;
  const ui = scene + 0x3760;
  const top = view.getUint8(ui + 0x1d68);
  const slot = heroSlot(view);
  if (top >= 8 || slot >= 4) return;
  const window = view.getUint8(ui + 0x1d60 + top);
  const done = view.getUint32(scene + 0x54f4 + 4 * slot, true);
  if (window === 100 && done) return "voted";
  if (!done && (window === 23 || window === 25)) return "pending";
}

/** The party status window. No party before a map loads, during field dialogue or mid-rebuild. */
export function readVitals(
  { memory, view, receiveParty, game }: Console,
  includeDialogue = false,
): PartyVitals | null {
  const byte = (at: number) => view.getUint8(at);
  const half = (at: number) => view.getUint16(at, true);
  const word = (at: number) => view.getUint32(at, true);
  const count = byte(ORDER + 4);
  if (!half(PLACE) || count < 1 || count > 4) return null;

  const battle = battleScene(view);
  const message = pointer(view, MESSAGE_WINDOW, 0x9a4);
  const talking = message !== 0 && word(message + 0x9a0) !== 0;
  if (!battle && talking && !includeDialogue) return null;

  // PositionPartyMemberPanels expands the panel taking commands. The selected ID alone
  // would leave the cursor on the last member through the attacks and results.
  const hero = heroSlot(view);
  const panels: number[] = [];
  let choosing = -1;
  let mask = 0;
  if (battle) {
    const phase = word(battle + 0xea8);
    // The original command panels mark remote Heroes as waiting until
    // their input arrives. Only show this after our own seat has finished.
    const done = (id: number) => word(battle + 0x54f4 + 4 * id);
    const setup =
      receiveParty &&
      !talking &&
      phase === 7 &&
      word(battle + 0xeac) === 4 &&
      hero < 4 &&
      done(hero) &&
      pointer(view, battle + 0x2a0, 0x35);
    const participants = setup ? byte(setup + 0x34) : 0;
    for (let i = 0; i < 4; i++) {
      const panel = battle + 0x3760 + 0x958 + i * 0x448;
      const id = word(panel + 0x4c);
      // Resolution writes the whole turn at once. Through the action load
      // and playback, DrawBattleUI uses the panels updated by each effect.
      if (id < 4 && (phase === 17 || phase === 19 || phase === 8)) panels[id] = panel;
      if (!talking && byte(panel + 0x24) & 4) choosing = id;
      if (id < 4 && participants & (1 << id) && !byte(panel + 0x87) && !done(id)) mask |= 1 << id;
    }
  }

  const records: number[] = [];
  for (let i = 0; i < 4; i++) {
    const at = STATE + 0x474 + i * 0x964;
    const id = half(at + 0x568);
    if (id >= 4) continue;
    if (records[id]) return null;
    records[id] = at;
  }

  const members: MemberVitals[] = [];
  for (let i = 0; i < count; i++) {
    const id = byte(ORDER + i);
    const at = records[id];
    if (!at || members.some((m) => m.id === id)) return null;
    const bytes = memory.subarray(at + 0x3c, at + 0x48);
    const end = bytes.indexOf(0);
    const text = end < 0 ? bytes : bytes.subarray(0, end);
    if (text.some((c) => c < 32 || (c >= 127 && c < 160))) return null;
    const name = latin1(text).trim();
    const vocation = word(at + 0x950);
    if (!name || vocation >= 13) return null;
    const level = half(at + 0x16c + 2 * vocation);

    // Field totals wait for the battle to end. A nonzero battle maximum marks live stats.
    const live = battle && half(at + 0x98) > 0;
    const panel = panels[id];
    const current = panel ? panel + 0xc : at + (live ? 0x94 : 0x1c);
    const maximum = panel ? panel + 8 : at + (live ? 0x98 : 0x6c);
    const hp = half(current);
    const mp = half(current + 2);
    const hpMax = half(maximum);
    const mpMax = half(maximum + 2);
    if (level < 1 || level > 99 || !hpMax || hpMax > 9999 || mpMax > 9999 || hp > hpMax || mp > mpMax)
      return null;
    members.push({ id, hero: id === hero, name, vocation, level, hp, hpMax, mp, mpMax });
  }
  if (!members.some((m) => m.hero)) return null;
  return {
    members,
    battle: !!battle,
    active: members.findIndex((m) => m.id === choosing),
    ...(mask && { waiting: { mask, language: word(game.gInput.value + 28) } }),
  };
}
