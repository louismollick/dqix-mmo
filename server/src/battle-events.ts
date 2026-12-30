import { latin1 } from "@dqix/rom/rom";
import type { Look } from "@dqix/wire/appearance";
import type { BattleCell, BattleEvent, BattleFact, BattleRig, Combatant } from "@dqix/wire/battle-events";
import { slots as equipment } from "@dqix/wire/menu";
import { slots as indices, lookOf } from "./appearance.ts";
import type { Console } from "./console.ts";
import { readAllocation } from "./field-window.ts";
import { readVitals } from "./vitals.ts";

// game/host/battle-view.h. Only values captured by the game can select these.
enum Row {
  Begin,
  Action,
  Actor,
  Target,
  Prepared,
  Hit,
  Redirect,
  Popup,
  Message,
  Clear,
  Summon,
  Withdraw,
  Experience,
  Gold,
  Level,
  Points,
  Drop,
  Finish,
  Entry,
  MessageKey,
  Lighting,
  Orbit,
}

const state = 0x020f33d8;
const slots = [0, 1, 2, 3, 192, 193, 194, 195, 196, 197, 198, 199];

function battleScene(view: DataView) {
  const word = (at: number) => view.getUint32(at, true);
  return word(word(word(state) + 0x3718) + 0x6ac);
}

// The level-up display excludes equipment, even for the current vocation.
// Read the pre-award record for learned skills and seeds, then add the
// gains from the battle summary (which may cover more than one level).
function levelAttributes(view: DataView, slot: number) {
  const word = (at: number) => view.getUint32(at, true);
  const scene = battleScene(view);
  const panel = word(scene + 0x5588);
  if (!panel) return;
  const levels = scene + 0x5770 + 0x54 * slot;
  const packed = (at: number, i: number) => (word(at + 4 * Math.floor(i / 3)) >>> (10 * (i % 3))) & 1023;
  const effects = [6, 8, 7, 9, 10, 15, 16, 11, 12];
  for (let row = 0; row < view.getUint8(panel + 0x11e); row++) {
    const record = word(panel + 0x120) + row * 0x99c;
    if (view.getUint8(record) !== slot) continue;
    const member = record + 0x38;
    const seeds = member + 0x850 + 12 * view.getUint8(record + 1);
    const values = effects.map((_, i) => packed(levels + 8, i) + packed(seeds, i));
    const skills = word(state + 0x572c);
    const count = Math.min(287, word(state + 0x5730));
    for (let j = 0; j < count; j++) {
      const entry = skills + j * 12;
      const key = view.getUint16(entry, true);
      const id = key & 2047;
      if (!(view.getUint8(member + 0x8ec + (id >> 3)) & (1 << (id & 7)))) continue;
      const i = effects.indexOf(key >> 11);
      const skill = word(entry + 4);
      // Wand MP only applies while the weapon is equipped.
      if (i < 0 || (i === 8 && (skill & 31) === 4)) continue;
      values[i] = (values[i] ?? 0) + ((skill >>> 12) & 255);
    }
    return values.map((value, i) => {
      const cap = (n: number) => Math.min(999, Math.max(i === 7 ? 1 : 0, n));
      return { before: cap(value), after: cap(value + packed(levels + 0x30, i)) };
    });
  }
}

// Resolve the actor's model at formation time. Never send live model handles,
// material patches, poses, drawing commands or projected target coordinates.
function rigFor(c: Console, actor: number, party: boolean): BattleRig {
  const word = (at: number) => c.view.getUint32(at, true);
  let modelObject = actor;
  // A called monster enters the queue before it acquires a model. Its
  // prototype has already been loaded by the scene for this encounter.
  if (!party && !word(actor + 8)) {
    const scene = battleScene(c.view);
    const monster = c.view.getUint16(actor + 2, true);
    for (let i = 0; i < 4; i++) {
      const candidate = word(scene + 0xeb8 + 4 * i);
      if (candidate && c.view.getUint16(candidate + 2, true) === monster) {
        modelObject = candidate;
        break;
      }
    }
  }
  const handle = word(word(modelObject + 8) + 4);
  const origin = c.origins.overlapping(handle, handle + 1).next().value;
  if (!origin) throw Error("Missing combatant model origin");
  const offset = origin.offset + handle - origin.start;
  const { art, rom } = c.models.program;
  const model = art.models
    .get(origin.archive)
    ?.find((s) => s.start <= offset && offset < s.start + s.data.length);
  if (!model) throw Error("Missing combatant model");
  const { file, member, part } = model;
  if (!party || file !== rom.paths.get("data/pack_lv5/chara_pc.gp2")) return { file, member, part };
  const at = word(actor + 0x150);
  const worn: Look["worn"] = {};
  for (const slot of equipment) {
    const item = c.view.getInt16(at + 0x488 + indices[slot] * 2, true);
    if (item >= 0 && slot !== "accessory") worn[slot] = item;
  }
  const winged = actor === word(state + 8) && word(word(state) + 0x4334);
  return { look: { ...lookOf(c, at), worn }, ...(winged && { winged: true as const }) };
}

function combatant(c: Console, slot: number, id: number, group?: number): Combatant | undefined {
  const { view, memory } = c;
  const word = (at: number) => view.getUint32(at, true);
  const half = (at: number) => view.getUint16(at, true);
  const actor = word(state + 8 + 4 * slot);
  if (!actor || !(word(actor) & 128)) return;
  const stats = word(actor + 0x138);
  if (!stats) return;
  const party = slot < 4;
  const base = word(actor + 0x134);
  const data = party ? 0 : word(actor + 0x144);
  const member = party && word(actor + 0x150);
  const monster = data ? half(data + 8) : 0;
  const name = party
    ? (readVitals(c, true)?.members.find((m) => m.id === slot)?.name ?? "")
    : latin1(memory.subarray(actor + 0x14c, memory.indexOf(0, actor + 0x14c)));
  return {
    id,
    slot,
    group: group ?? (party ? 0 : view.getUint8(actor + 0x17c)),
    rig: rigFor(c, actor, party),
    x: view.getInt32(actor + 0x44, true),
    z: view.getInt32(actor + 0x4c, true),
    monster,
    ...(!party && view.getUint8(actor + 0xc2) & 0x10 && { remainsOnDefeat: true }),
    ...(word(stats + 0x14) && { status: word(stats + 0x14) }),
    ...(member &&
      view.getInt16(member + 0x2ac, true) > 0 &&
      word(member + 0x2f4) & 4 && { doubleStrike: true }),
    ...(party && base && view.getUint8(base + 0x3f) & 0x40 ? { backRow: true } : {}),
    ...(!party &&
      ((monster >= 0xbd && monster <= 0xbf) || monster === 0x110 || monster === 0x155) && { narrow: true }),
    name,
    hp: half(stats),
    mp: half(stats + 2),
    maxHp: half(stats + 4),
    maxMp: half(stats + 6),
  };
}

/** Begin before stepping one console or the whole party. Read after the step
 * and keep the result private until the transaction has committed. */
export class BattleEvents {
  readonly #capture: (active: number) => number;
  #sequence = 0;
  #active = false;
  #tempo: { tick: number; milliseconds: number } | undefined;
  #revealed = false;
  #lineup = false;
  #backRows: number | undefined;
  #pages: string[] = [];
  #line: false | "typing" | "waiting" = false;
  #playing = false;
  #results = false;
  #skills: string | undefined;
  #selectionTicks = 0;
  #accoladeStep = -1;
  #orders = new Map<number, number>();
  #occupants = new Map<number, number>();
  #next = 200;

  constructor(private readonly c: Console) {
    const capture: unknown = Reflect.get(c.game, "battle_events");
    if (typeof capture !== "function") throw Error("Missing battle observer");
    this.#capture = (active) => capture(active);
  }

  private cells() {
    const { view, memory } = this.c;
    const cells: BattleCell[] = [];
    for (const [slot, id] of this.#occupants) {
      const object = view.getUint32(state + 8 + slot * 4, true);
      const grid = object && view.getUint32(object + 0x13c, true);
      if (!grid) continue;
      const cell = view.getUint8(grid + 0x1c);
      const destination = view.getUint8(grid + 0x1d);
      const reserved = view.getUint8(grid + 0x1e);
      if (cell >= 81) continue;
      const pathLength = view.getUint8(grid + 0x34);
      const extension = view.getUint8(grid + 0x1f);
      cells.push({
        id,
        cell,
        ...(destination < 81 && { destination }),
        ...(reserved < 81 && { reserved }),
        ...(pathLength > 1 &&
          pathLength <= 16 && {
            path: Array.from(memory.subarray(grid + 0x24, grid + 0x24 + pathLength)),
            ...(extension < 81 && { extension }),
          }),
      });
    }
    return cells;
  }

  begin() {
    this.#capture(1);
  }

  read(tick: number): BattleFact[] {
    const { view, memory } = this.c;
    const at = this.#capture(0);
    const size = view.getUint32(at, true);
    if (size > 16384) throw Error("Battle observation overflow");
    const facts: BattleFact[] = [];
    const publish = (event: BattleEvent) => facts.push({ ...event, tick, seq: this.#sequence++ });
    const id = (slot: number) => this.#occupants.get(slot) ?? slot;
    let key: number | null = null;
    const end = at + 4 + size * 4;
    let cursor = at + 4;
    while (cursor < end) {
      const kind: Row = view.getInt32(cursor, true);
      const n = view.getUint32(cursor + 4, true);
      const p = cursor + 8;
      cursor = p + n * 4;
      if (cursor > end || n < 1) throw Error("Invalid battle observation");
      if (kind !== Row.Begin && !this.#active) continue;
      const word = (i: number) => view.getInt32(p + 4 * i, true);
      const a = word(0);
      switch (kind) {
        case Row.Begin: {
          this.#active = true;
          this.#tempo = undefined;
          this.#revealed = false;
          this.#lineup = false;
          this.#backRows = 0;
          this.#line = false;
          this.#pages = [];
          this.#playing = false;
          this.#results = false;
          this.#skills = undefined;
          this.#selectionTicks = 0;
          this.#accoladeStep = -1;
          this.#orders.clear();
          this.#sequence = 0;
          this.#next = 200;
          this.#occupants.clear();
          const actors: Combatant[] = [];
          const scene = battleScene(view);
          const setup = view.getUint32(scene + 0x2a0, true);
          const scripted = view.getUint32(setup + 0x2c, true) !== 0;
          for (const slot of slots) {
            const member = combatant(this.c, slot, slot);
            if (member) {
              if (!scripted && slot >= 192) {
                const enemy = view.getUint32(state + 8 + 4 * slot, true);
                const status = view.getUint32(enemy + 0x13c, true);
                if (!status || !(view.getUint32(status + 0x20, true) & 0x80)) member.appear = true;
              }
              actors.push(member);
              if (member.backRow) this.#backRows |= 1 << slot;
              this.#occupants.set(slot, slot);
            }
          }
          const place = view.getUint16(0x020fb3f0, true);
          // Formation uses the encounter's period even if the field clock advances.
          const period = view.getUint8(setup + 5);
          // The battle stage is separate from the field that triggered the encounter.
          const map = latin1(memory.subarray(scene + 0xed4, scene + 0xeda));
          const language = view.getUint32(this.c.game.gInput.value + 28, true);
          const flags = view.getUint32(view.getUint32(state, true) + 4, true);
          publish({
            kind: "begin",
            map,
            period,
            language,
            place,
            seed: (Math.imul(place, 65537) ^ tick) >>> 0,
            spawnMs: view.getUint32(state + 0x3b4, true),
            ...(!(flags & 0x200400) && {
              ground: {
                color: view.getUint16(0x020fb3f0 + 0x38, true),
                alpha: view.getUint32(0x020fb3f0 + 0x3c, true),
              },
            }),
            actors,
          });
          break;
        }
        case Row.Action: {
          const list = (count: number, tag: Row) => {
            const ids: number[] = [];
            for (let i = 0; i < count; i++) {
              if (
                cursor + 24 > end ||
                view.getUint32(cursor, true) !== tag ||
                view.getUint32(cursor + 4, true) !== 4
              )
                throw Error("Incomplete combatant list");
              ids.push(id(view.getUint32(cursor + 8, true)));
              cursor += 24;
            }
            return ids;
          };
          // GetCurrentBattleAction may point at an interrupt instead of the queue.
          const scene = battleScene(view);
          const battle = view.getUint32(scene + 0x29c, true);
          const action =
            view.getUint32(scene + 0x770c, true) ||
            battle + 0x821c + view.getUint32(scene + 0x55d8, true) * 40;
          const chain = view.getUint8(action + 11) >>> 5;
          this.#playing = true;
          publish({
            kind: "act",
            ...(chain && { chain }),
            action: a,
            item: word(1),
            actors: list(word(2), Row.Actor),
            targets: list(word(3), Row.Target),
          });
          break;
        }
        case Row.Prepared:
          // Hidden calculations can precede playback by an entire turn.
          break;
        case Row.Redirect:
        case Row.Hit:
          publish({
            kind: kind === Row.Hit ? "hit" : "redirect",
            source: id(a),
            intended: id(word(1)),
            target: id(word(2)),
            index: word(3),
            impact: word(4),
            flags: word(5) >>> 0,
            effect: word(6) >>> 0,
            amount: view.getInt16(p + 28, true),
            hp: view.getUint16(p + 30, true),
            mp: view.getUint16(p + 32, true),
            maxHp: view.getUint16(p + 34, true),
            maxMp: view.getUint16(p + 36, true),
            status: word(10) >>> 0,
            state: word(11) >>> 0,
          });
          break;
        case Row.Popup:
          publish({ kind: "popup", target: id(a), value: word(1), style: word(2), index: word(3) });
          break;
        case Row.Lighting:
          publish({ kind: "lighting", level: a, duration: word(1) });
          break;
        case Row.Orbit: {
          // The tracking camera samples its first two bones in the previous
          // camera's coordinate system. Keep the unmodified starting pose.
          const camera = battleScene(view) + 0xc18;
          const value = (i: number) => view.getInt32(camera + 4 + 4 * i, true);
          publish({
            kind: "orbit",
            scale: a,
            initial: [value(0), value(1), value(2), value(3), value(4), value(5)],
          });
          break;
        }
        case Row.MessageKey:
          key = a;
          break;
        case Row.Message: {
          if (a < 0 || a > (n - 1) * 4) throw Error("Invalid battle message");
          const body = latin1(memory.subarray(p + 4, p + 4 + a));
          // The result tutorial is submitted once. Its later pages start
          // only after the player advances the current one.
          const [text = "", ...pages] =
            view.getUint32(battleScene(view) + 0xea8, true) === 9 ? body.split("\r\xff") : [body];
          this.#pages = pages;
          // Auto page tags leave their wait in the window, outside the glyph stream.
          const window = text.includes("\x0b\xff") && view.getUint32(0x0210781c, true);
          publish({
            kind: "message",
            key,
            text,
            ...(window && { autoTicks: view.getUint8(window + 0x195e) }),
          });
          key = null;
          this.#line = "typing";
          break;
        }
        case Row.Clear:
          if (this.#line) publish({ kind: "clear" });
          this.#line = false;
          this.#pages = [];
          break;
        case Row.Summon: {
          const actor = combatant(this.c, a, this.#next++, word(2));
          if (!actor) throw Error("Missing summoned combatant");
          this.#occupants.set(a, actor.id);
          publish({ kind: "summon", actor });
          break;
        }
        case Row.Withdraw:
          if (this.#occupants.has(a)) publish({ kind: "withdraw", id: id(a) });
          this.#occupants.delete(a);
          break;
        case Row.Experience:
        case Row.Gold:
        case Row.Level:
        case Row.Points:
        case Row.Drop: {
          const attributes = kind === Row.Level && levelAttributes(view, a);
          publish({
            kind: "award",
            recipient: id(a),
            amount: word(1),
            reward:
              kind === Row.Experience
                ? "xp"
                : kind === Row.Gold
                  ? "gold"
                  : kind === Row.Level
                    ? "level"
                    : kind === Row.Points
                      ? "skill"
                      : "item",
            ...(attributes && { attributes }),
            ...(kind === Row.Drop && { item: word(2), monster: word(3) }),
          });
          break;
        }
        case Row.Finish: {
          // A successful flee leaves the ordinary battle outcome unset.
          const escaped = view.getUint8(battleScene(view) + 0x5950) === 2;
          publish({
            kind: "end",
            outcome: a === 1 ? "victory" : a === 2 ? "defeat" : escaped ? "escaped" : "script",
          });
          this.#active = false;
          break;
        }
        case Row.Entry: {
          // PlaceCombatantOnCell may have advanced the current cell while the
          // actor still stands on the reserved one. Guests need both.
          publish({ kind: "motion", entry: a, cells: this.cells() });
          break;
        }
        default:
          throw Error("Unknown battle observation");
      }
    }
    if (this.#active) {
      const scene = battleScene(view);
      const word = (offset: number) => view.getInt32(scene + offset, true);
      // The command phase begins before the opening shot has finished. The
      // switch to lineup mode is the public cue for the next command window.
      const command = word(0xea8) === 7;
      if (this.#playing && word(0xea8) !== 8) {
        this.#playing = false;
        publish({ kind: "roundEnd" });
      }
      // Entering results moves everyone to their final cells and opens
      // the experience panel. Its first award arrives on a later update.
      if (!this.#results && word(0xea8) === 9 && word(0x5588)) {
        this.#results = true;
        publish({ kind: "results", cells: this.cells() });
      } else if (this.#results && !word(0x5588)) {
        this.#results = false;
        publish({ kind: "resultsClosed" });
      }
      if (this.#line && word(0xea8) === 9) {
        const window = view.getUint32(0x0210781c, true);
        const status = window && view.getUint32(window + 0x9a0, true);
        if (this.#line === "waiting" && status === 5 && this.#pages.length) {
          this.#line = "typing";
          publish({ kind: "message", key: null, text: this.#pages.shift() ?? "" });
        } else if (
          this.#line === "typing" &&
          (status === 3 || status === 1) &&
          view.getUint8(window + 0x19ca)
        ) {
          this.#line = "waiting";
          publish({ kind: "awaitAdvance" });
        }
      }
      // The original keeps one choice clock across command and reward
      // windows. Count active ticks at its shared cursor slot.
      if (view.getUint16(0x07000400 + 80 * 8, true) < 192) this.#selectionTicks++;
      const display = word(0xea8) === 9 && word(0x55cc);
      if (display) {
        const entries = word(0x55d0);
        const count = view.getUint8(scene + 0x55d4);
        if (this.#accoladeStep < 0 && entries && count) {
          const ids = Array.from(
            { length: count },
            (_, i) => view.getUint16(entries + 0x244 * i, true) & 511,
          );
          publish({ kind: "accolades", member: id(view.getUint32(state + 0x3ac, true)), ids });
          this.#accoladeStep = 0;
        }
        if (view.getUint8(display + 0x431) === 1) {
          const step = view.getUint8(display + 0x432);
          // Acknowledge during the slide or sweep to reveal the whole
          // entry. The next press advances to the following award.
          if (step === 4 && this.#accoladeStep < 3) publish({ kind: "accoladeAdvance", skip: true });
          if (step === 5 && this.#accoladeStep !== 5) publish({ kind: "accoladeAdvance", skip: false });
          this.#accoladeStep = step;
        }
      } else this.#accoladeStep = -1;
      const allocation = word(0xea8) === 9 && word(0x5574);
      if (allocation) {
        const panel = word(0x5578);
        const phase = view.getUint8(allocation + 0x63c);
        if (this.#skills === undefined && (panel || view.getUint16(0x0400006c, true) & 31)) {
          this.#skills = "";
          publish({ kind: "skillStart", selectionTicks: this.#selectionTicks });
        }
        if (phase >= 5 && this.#skills !== "done") {
          this.#skills = "done";
          publish({ kind: "skillEnd" });
        } else if (
          phase < 5 &&
          panel &&
          (view.getUint8(panel + 0x65) || view.getUint8(panel + 0x66) >= 7) &&
          !(view.getUint8(panel + 0x69) & 1)
        ) {
          const menu = readAllocation(this.c, allocation);
          const member = view.getUint8(panel + 0x67);
          const row = menu.skills[view.getUint8(panel + 0x68)];
          const icon = view.getInt8(panel + 0x6a);
          if (row) {
            const entry: BattleEvent = {
              kind: "skillMenu",
              panel: {
                language: menu.language,
                member,
                skill: row.id,
                points: row.points,
                ...(icon >= 0 && { icon }),
              },
              vocation: view.getUint8(allocation + 0x6a8),
              ...(phase > 0 && { allocation: menu }),
              ...((phase === 3 || phase === 4) && {
                confirm: {
                  spend: phase === 3,
                  selected: view.getUint32(allocation + 0x660, true),
                },
              }),
            };
            const contents = JSON.stringify(entry);
            if (contents !== this.#skills) {
              this.#skills = contents;
              publish(entry);
            }
          }
        }
      } else this.#skills = undefined;
      const step = word(0xeac);
      if (this.#tempo !== undefined || (command && step !== 0)) {
        const milliseconds = view.getUint32(state + 0x3b4, true);
        // A Visit can wait an extra VBlank between simulation and presentation.
        // During that wait the tick counter has advanced but the frame loop
        // has not yet enabled the pending brightness change. Rebase the clock
        // now, before the next update reports its longer duration.
        const resources = view.getUint32(state, true);
        const delayed =
          this.#tempo &&
          (tick - this.#tempo.tick) % 2 === 1 &&
          view.getUint32(state + 0x3c8, true) > 0 &&
          !memory[resources + 0x28];
        if (milliseconds !== this.#tempo?.milliseconds || delayed) {
          this.#tempo = { tick, milliseconds };
          publish({ kind: "tempo", milliseconds });
        }
      }
      // A scripted encounter can skip the party orbit. Its stage stays
      // behind the transition until the opening message starts.
      if (!this.#revealed && command && (step === 7 || (step === 4 && !memory[scene + 0xeb5]))) {
        this.#revealed = true;
        publish({ kind: "reveal" });
      }
      const lineup = command && memory[scene + 0xc18 + 0x220] === 2;
      if (lineup) this.#backRows = undefined;
      // Other consoles can confirm choices while this one waits. Read only
      // confirmed panels and translate target list slots to stable identities.
      if ((lineup || this.#orders.size) && this.#tempo && (tick - this.#tempo.tick) % 2 === 0) {
        const orders = new Map<number, number>();
        if (lineup && step === 4 && !memory[scene + 0x7712]) {
          const ui = scene + 0x3760;
          for (let i = 0; i < 4; i++) {
            const panel = ui + 0x958 + i * 0x448;
            const member = view.getInt32(panel + 0x4c, true);
            const top = view.getUint8(panel + 0x18);
            const enemy = view.getUint8(panel + 0x1d);
            if (
              member < 0 ||
              member >= 4 ||
              enemy >= 8 ||
              top >= 8 ||
              memory[panel + 0x10 + top] !== 100 ||
              memory[panel + 0x1c] === 6 ||
              view.getUint8(panel + 0x2e) < 4 ||
              view.getUint32(panel + 0x28, true) & 0x80019
            )
              continue;
            const slot = view.getUint32(ui + 0x1d3c + enemy * 4, true);
            if (slot >= 192 && this.#occupants.has(slot)) orders.set(member, id(slot));
          }
        }
        if (orders.size !== this.#orders.size || [...orders].some(([m, t]) => this.#orders.get(m) !== t)) {
          publish({
            kind: "orders",
            choices: Array.from(orders, ([member, target]) => ({ member, target })),
          });
          this.#orders = orders;
        }
      }
      if (this.#backRows !== undefined) {
        let back = 0;
        for (let slot = 0; slot < 4; slot++) {
          if (!this.#occupants.has(slot)) continue;
          const actor = view.getUint32(state + 8 + 4 * slot, true);
          const base = actor && view.getUint32(actor + 0x134, true);
          if (base && view.getUint8(base + 0x3f) & 0x40) back |= 1 << slot;
        }
        if (back !== this.#backRows) {
          this.#backRows = back;
          publish({ kind: "rows", back });
        }
      }
      if (lineup && !this.#lineup) {
        const battle = word(0x29c);
        const enemies = [];
        for (let i = 0; i < 8; i++) {
          const slot = view.getUint8(battle + 0x8de0 + i * 4);
          if (this.#occupants.has(slot)) enemies.push(id(slot));
        }
        publish({
          kind: "lineup",
          turn: view.getUint32(battle + 0x8e20, true),
          enemies,
          ...(word(0x77f0) !== -1 && {
            preset: [word(0x77f4), word(0x77f8), word(0x77fc), word(0x7800), word(0x7804), word(0x7808)],
          }),
        });
      }
      this.#lineup = lineup;
    }
    return facts;
  }
}
