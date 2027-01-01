import { activeQuest, condition, counter, type FieldContext, radians } from "./conditions.ts";
import { type Choice, type Controls, type Cursor, line, page } from "./dialogue.ts";
import { type Facility, facilities, type readFacilities } from "./facilities.ts";
import { Bits, type Hero, type Member } from "./hero.ts";
import type { Items } from "./items.ts";
import { roster } from "./party.ts";
import { advance, clearFlags, enterMap, firstClear, offers, refreshQuests } from "./progress.ts";
import { type Command, records, required, type triggers } from "./records.ts";
import { reward, surrender } from "./rewards.ts";
import { numberOf } from "./script.ts";
import { facing as face } from "./stage.ts";
import { type HeroRules, outfitStyles } from "./stats.ts";
import { recordGesture } from "./tricks.ts";

export { triggers } from "./records.ts";
export type StoryData = {
  field?: FieldContext;
  companion?: (index: number) => Member | { follower: number } | undefined;
  items?: Items;
  heroRules?: HeroRules;
  dayThresholds?: Float32Array;
  appearanceSlots?: Int16Array;
  visibilityGroups?: { flag: number; entries: number[] }[];
  trickOrder?: Int16Array;
  rows: ReturnType<typeof triggers>;
  quests: DataView;
  events?: DataView;
  eventList?: (id: number) => DataView | undefined;
  talk: (npc: number, chapter?: number) => DataView;
  controls: Controls;
  facilities: ReturnType<typeof readFacilities>;
};
export type BattleResult = {
  outcome: "victory" | "defeat" | "escaped";
  script: number | null;
  lead: number;
  turns: number;
};
type Travel = {
  type: "travel";
  map: number;
  entry: number;
  mode: number;
  position?: number[];
  event?: number;
  nextEvent?: number;
  facing?: number;
};
type Item = { owner: "bag" | number; slot: number };
type Service = {
  type: "service";
  name:
    | Facility["name"]
    | "onlineShop"
    | "realm"
    | "medals"
    | "cancelQuest"
    | "treasureMap"
    | "board"
    | "partyPreset";
  args: number[];
  counter?: { npc: number; key: number; offset: number; tags: Facility[] };
  farewell?: { npc: number; key: number };
};
export type Action =
  | { type: "fieldTrigger"; kind: 2 | 3 | 5 | 17 | 23 | 24 | 25 }
  | { type: "gesture"; sequence: number[]; area: number }
  | { type: "return"; service: Service["name"] }
  | { type: "talk"; npc: number }
  | { type: "reply"; choice: Choice }
  | { type: "wait"; ticks: number }
  | { type: "give"; item: Item }
  | { type: "finish"; event: number; result?: number }
  | { type: "battleResult"; result: BattleResult }
  | { type: "arrive"; map: number; position?: NonNullable<Hero["position"]> }
  | { type: "loadZone" }
  | { type: "reload" };
export type Scene = (
  | Service
  | { type: "battle"; script: number }
  | Travel
  | { type: "field" }
  | {
      type: "dialogue";
      npc: number;
      key: number;
      quest: number | null;
      cursor: Cursor;
      answer?: Choice;
      held?: true;
    }
  | { type: "item" }
  | { type: "event"; id: number; nextEvent?: number; arrival?: true; landing?: NonNullable<Hero["position"]> }
) & { offerIds?: number[] };
export type Effect =
  | Service
  | { type: "sceneTask"; task: number; mode: number }
  | { type: "zoneObject"; id: number; on: boolean }
  | { type: "lockFeature"; id: number; locked: boolean }
  | { type: "despawn"; firstMap: number; lastMap: number }
  | { type: "battleSetting"; script: number; value: number }
  | { type: "destinations"; mode: number; stops: number[] }
  | { type: "recover"; revive: boolean; cure: boolean; amount: number; party: boolean }
  | { type: "npcGroup"; ids: number[] }
  | { type: "reloadMember"; index: number }
  | { type: "zoneLevel"; level: number }
  | { type: "door"; operation: "open" | "lock" | "unlock" | "force"; angle: number; id: number; side: number }
  | { type: "time"; period: number; running?: boolean }
  | { type: "wings"; mode: number }
  | { type: "resetDialogue"; npc: number }
  | { type: "placement"; npc: number; mode: number }
  | { type: "stop"; destination: number }
  | { type: "inventory"; id: number; delta: number }
  | { type: "battle"; script: number }
  | Travel
  | { type: "removeNpc"; id: number }
  | { type: "progress"; value: number }
  | { type: "chapter"; chapter: number; step: number; subStep: number }
  | { type: "message"; npc: number; key: number; offset: number }
  | { type: "question"; quest: number }
  | { type: "selectItem" }
  | { type: "accepted" | "completed"; id: number }
  | { type: "gold"; amount: number }
  | { type: "removed"; item: Item; id: number }
  | { type: "start"; id: number }
  | { type: "story"; subStep: number }
  | { type: "reloadField" }
  | { type: "visible"; group?: number; id: number; on: boolean }
  | { type: "triggerArea"; id: number; bounds: number[]; angle: number };
export type Calendar = { year: number; month: number; day: number; hour: number; minute: number };
function stamp(c: Calendar) {
  return (c.year - 2000) | (c.month << 7) | (c.day << 11) | (c.hour << 16) | (c.minute << 21);
}
// Script messages use a direct message id instead of the field's NPC line selector.
// A timed window can also close before the quest question appears.
export type EventQuestion = { prompt: "yesNo" } | { prompt: "accept"; quest: number };
export function eventPage(
  hero: Hero,
  file: DataView,
  controls: Controls,
  message: number,
  previous?: Cursor,
): Cursor {
  const male = (index: number) => !(required(hero.party(index).appearance[20]) & 1);
  const at =
    previous?.next ??
    file.getUint32(4, true) + required(Array.from(records(file)).find((r) => r.args[0] === message)?.args[1]);
  const cursor = required(page(file, controls, at, male(0), male(hero.order.indexOf(0))));
  if (previous?.quest !== undefined && cursor.quest === undefined) cursor.quest = previous.quest;
  holdTimedText(previous, cursor);
  return cursor;
}

// Adjacent controls share the displayed text, but the wait owns the next offset.
function holdTimedText(previous: Cursor | undefined, cursor: Cursor) {
  if (
    previous?.prompt === "time" &&
    (cursor.prompt === "page" || cursor.prompt === "close") &&
    previous.next === cursor.start &&
    cursor.start === cursor.end
  ) {
    cursor.start = previous.start;
    cursor.end = previous.end;
    return true;
  }
  return false;
}
export function eventQuestion(cursor: Cursor): EventQuestion | undefined {
  if (cursor.prompt === "yesNo") return { prompt: "yesNo" };
  if (cursor.prompt === "accept") return { prompt: "accept", quest: required(cursor.quest) };
}
export function answerEventQuestion(
  hero: Hero,
  question: EventQuestion,
  answer: Choice,
  now: Calendar,
): { choice: number; offer?: Extract<Effect, { type: "question" }> } {
  if (question.prompt === "yesNo") {
    if (answer !== "yes" && answer !== "no") throw Error("Missing response");
    return { choice: Number(answer === "no") };
  }
  if (answer !== "accept" && answer !== "decline") throw Error("Missing quest answer");
  const { quest } = question;
  if (answer === "accept") hero.questRecords[quest] = stamp(now);
  return { choice: Number(answer === "decline"), offer: { type: "question", quest } };
}
function pick(hero: Hero, item: Item) {
  const { owner, slot } = item;
  const ids = owner === "bag" ? hero.bag.ids : hero.held(owner);
  const id = ids[slot];
  if (id === undefined || id <= 0) throw Error("Empty item slot");
  return {
    id,
    remove() {
      if (owner === "bag") {
        const counts = hero.bag.counts;
        const count = counts[slot];
        if (!count) throw Error("Empty stack");
        counts[slot] = count - 1;
        if (counts[slot]) return;
        counts.copyWithin(slot, slot + 1);
        counts[counts.length - 1] = 0;
      }
      ids.copyWithin(slot, slot + 1);
      ids[ids.length - 1] = -1;
    },
  };
}

// 02071208 reads the return point and facing as four fixed-point values.
function eventPosition(args: number[]) {
  const fixed = (i: number) => Math.trunc(numberOf({ tag: 1, bits: required(args[i]) }) * 4096);
  return { x: fixed(12), y: fixed(13), z: fixed(14), facing: fixed(15) };
}

// Solo trial. Fail on unimplemented predicates and effects rather than guessing a branch.
export function act(hero: Hero, data: StoryData, scene: Scene, action: Action, now: Calendar) {
  const effects: Effect[] = [];
  const trace: (readonly [string, ...number[]])[] = [];
  const origin = hero.map;
  let next: Scene = { type: "field" };
  const recordsBytes = hero.questState,
    done = new Bits(recordsBytes.subarray(0x84));
  const stepFlags = hero.stepFlags;
  const active = new DataView(recordsBytes.buffer, recordsBytes.byteOffset + 4, 128);
  const selected = action.type === "give" ? pick(hero, action.item) : null;
  const npc = action.type === "talk" ? action.npc : scene.type === "dialogue" ? scene.npc : -1;
  // FindTalkTargetNPC supplies the key of the area the player is standing
  // in. Both the trigger conditions and the fallback line receive it.
  const talkKey = action.type === "talk" ? (data.field?.message ?? 0) : 0;
  // 02094d88 builds the area list on entry. Completing a prerequisite
  // does not add its follow-up to the current visit (02095924).
  let offerIds = action.type === "reload" || action.type === "arrive" ? undefined : scene.offerIds;
  const quests = offers(data.quests, hero, offerIds);
  const context: FieldContext = {
    ...data.field,
    npc,
    target: action.type === "battleResult" ? (action.result.script ?? 0) : 0,
    event: action.type === "finish" ? action.event : 0,
    map: origin,
    message: scene.type === "dialogue" ? scene.key : talkKey,
    choice: scene.type === "dialogue" && (scene.answer === "decline" || scene.answer === "no") ? 1 : 0,
    item: selected?.id ?? 0,
    month: now.month,
    day: now.day,
  };
  function test(cmd: Command) {
    if ((cmd.code === 45 || cmd.code === 46) && context.styles === undefined) {
      const items = required(data.items);
      const player = hero.party(hero.order.indexOf(0));
      const bonuses = outfitStyles(Array.from(player.equipment, (id) => items.get(id)));
      // 02083e28 puts the first bonus in the last of the six character stats.
      context.styles = Array.from(bonuses, (_, i) =>
        Math.min(999, Math.max(0, player.stat("charm") + required(bonuses[(i + 1) % 6]))),
      );
    }
    if (cmd.code === 47 && context.gearMarks === undefined) {
      const items = required(data.items);
      context.gearMarks = Array.from(hero.party(0).equipment).filter(
        (id) => (items.get(id)?.flags ?? 0) & (1 << 18),
      ).length;
    }
    return condition(hero, context, cmd);
  }
  function show(
    npc: number,
    key: number,
    quest: number | null,
    at: number,
    choice?: Choice,
    answer?: Choice,
  ) {
    const male = (index: number) => !(required(hero.party(index).appearance[20]) & 1);
    const cursor = page(
      data.talk(npc, hero.story.chapter),
      data.controls,
      at,
      male(0),
      male(hero.order.indexOf(0)),
      choice,
    );
    if (!cursor) {
      context.choice = choice === "no" ? 1 : 0;
      trigger(1);
      return;
    }
    quest = cursor.quest ?? quest;
    if (cursor.prompt === "accept") {
      if (quest === null) throw Error("Offer without quest");
      effects.push({ type: "question", quest });
    }
    const dialogue: Scene = { type: "dialogue", npc, key, quest, cursor };
    if (scene.type === "dialogue" && holdTimedText(scene.cursor, cursor)) dialogue.held = true;
    if (answer) dialogue.answer = answer;
    next = dialogue;
  }
  function message(id: number, key: number) {
    // The local online shop replaces only the connection prompts. The
    // merchant's farewell runs after the menu closes, including on cancel.
    if (id === 0xd3 && hero.map >= 0xc3b5 && hero.map <= 0xc55b && [112, 114, 127, 131].includes(key)) {
      next = { type: "service", name: "onlineShop", args: [], farewell: { npc: id, key: 130 } };
      effects.push(next);
      return;
    }
    const file = data.talk(id, hero.story.chapter);
    const { offset, quest } = line(hero, file, context, key);
    const tags = facilities(file, offset, data.facilities);
    const first = tags[0];
    if (first) {
      next = {
        type: "service",
        name: first.name,
        args: [first.argument],
        counter: { npc: id, key, offset, tags },
      };
      effects.push(next);
      return;
    }
    trace.push(["message", id, key, offset]);
    effects.push({ type: "message", npc: id, key, offset });
    show(id, key, quest, offset);
  }
  function service(name: Service["name"], ...args: number[]) {
    next = { type: "service", name, args };
    effects.push(next);
  }
  function trigger(kind: number): boolean {
    const chapterStep = hero.story.chapter * 1000 + hero.story.step;
    context.equipmentMask = 0;
    const row = data.rows.find(
      (r) =>
        r.map === hero.map &&
        r.kind === kind &&
        r.min <= chapterStep &&
        chapterStep <= r.max &&
        r.conditions.every(test),
    );
    if (!row) return false;
    trace.push(["match", row.row]);
    // The party joins precede recruitment. Reject an inconsistent roster
    // before even the first flag change. Non-party followers need no slot.
    const join = row.actions.find((cmd) => cmd.code === 205);
    const companion = join && data.companion?.(join.value);
    if (
      companion &&
      !("follower" in companion) &&
      (hero.order.includes(3) || hero.standbyCount + hero.order.length >= 13)
    )
      throw Error("No room for story companion");
    function visible(id: number, on: boolean) {
      effects.push({ type: "zoneObject", id, on });
    }
    const queue: Command[] = [];
    for (const cmd of row.actions) {
      run(cmd);
    }
    function run(cmd: Command, nested = false) {
      const { code, value: v, extra } = cmd;
      if (!nested) trace.push(["action", code]);
      const count = required(recordsBytes[0]);
      switch (code) {
        case 100:
        case 101:
          hero.flags.set(v, code === 100);
          break;
        case 102:
        case 103:
          hero.chapterFlags.set(v, code === 102);
          break;
        case 104:
        case 105:
          stepFlags.set(v, code === 104);
          break;
        case 106:
          effects.push({ type: "resetDialogue", npc: v });
          break;
        case 108:
        case 109:
        case 136:
        case 153:
          effects.push({
            type: "door",
            operation: code === 108 ? "lock" : code === 136 ? "unlock" : code === 109 ? "open" : "force",
            angle: radians(required(extra[1])),
            id: v,
            side: required(extra[0]),
          });
          break;
        case 110:
        case 177: {
          const period = code === 110 ? v : required(extra[0]) >>> 16;
          if (period < 4) {
            hero.dayTimer = required(required(data.dayThresholds)[period]);
            context.timeOfDay = period;
          }
          effects.push(code === 110 ? { type: "time", period } : { type: "time", period, running: !v });
          break;
        }
        case 107:
          if (context.party !== "guest") hero.flags.set(0x113a, !v);
          break;
        case 132:
          if (extra[0] !== hero.story.chapter || extra[1] !== hero.story.step)
            clearFlags(hero, hero.storyIndex, extra[0] !== hero.story.chapter);
          queue.push(cmd);
          break;
        case 114:
        case 115:
        case 116:
        case 117:
        case 145:
        case 118:
        case 119:
        case 120:
        case 121:
        case 122:
        case 123:
        case 124:
        case 133:
        case 138:
        case 141:
        case 148:
        case 214:
        case 225:
        case 226:
          queue.push(cmd);
          break;
        case 155:
          stepFlags.set(required(extra[0]) >>> 16);
          queue.push(cmd);
          break;
        case 125: {
          const q = quests.find((q) => q[0] === v);
          if (!q || count >= 8) return;
          let i = 0;
          while (i < count && (active.getUint16(i * 16, true) & 511) < v) i++;
          const at = 4 + 16 * i;
          recordsBytes.copyWithin(at + 16, at, 4 + count * 16);
          recordsBytes.fill(0, at, at + 16);
          active.setUint32(
            i * 16,
            v |
              (context.party === "guest" ? 512 : 0) |
              (required(q[5]) << 10) |
              (1 << 11) |
              (required(q[10]) << 16),
            true,
          );
          hero.setQuestStage(v, 2);
          recordsBytes[0] = count + 1;
          hero.acceptedQuests.set(v);
          hero.flags.set(0x119d);

          effects.push({ type: "accepted", id: v });
          break;
        }
        case 126:
          if (hero.questStage(v) === 2) service("cancelQuest", v);
          break;
        case 127: {
          offerIds ??= quests.map((q) => required(q[0]));
          let i = 0;
          while (i < count && (active.getUint16(i * 16, true) & 511) !== v) i++;
          if (hero.flags.has(0x1138)) hero.storyCounters[5] = required(hero.storyCounters[5]) + 1;
          if (!done.has(v)) {
            hero.records[0x47] = Math.min(250, required(hero.records[0x47]) + 1);
            done.set(v);
          }
          hero.questRecords[v] = stamp(now);
          hero.setQuestStage(v, 3);
          if (i < count) {
            hero.acceptedQuests.set(v, false);
            recordsBytes.copyWithin(4 + 16 * i, 20 + 16 * i, 4 + 16 * count);
            recordsBytes.fill(0, 4 + 16 * (count - 1), 4 + 16 * count);
            recordsBytes[0] = count - 1;
          }
          effects.push({ type: "completed", id: v });
          break;
        }
        case 129:
          hero.setQuestStage(v, 1);
          break;
        case 134: {
          const bank = required(extra[0]) >>> 16;
          const flags =
            bank === 3
              ? hero.flags
              : bank === 4
                ? hero.chapterFlags
                : bank === 5
                  ? hero.stepFlags
                  : undefined;
          required(flags).set(v);
          break;
        }
        case 142: {
          const index = required(data.trickOrder).indexOf(v);
          if (index >= 17) hero.flags.set(0xbf1 + index);
          break;
        }
        case 144: {
          const record = activeQuest(hero, v);
          // The stage occupies bits 11..13. Advancing it keeps battle credit in bit 14.
          if (record && hero.questStage(v) === 2)
            record.setUint16(
              0,
              (record.getUint16(0, true) & ~0x3800) | (((required(extra[0]) >>> 16) & 7) << 11),
              true,
            );
          break;
        }
        case 151:
          effects.push({ type: "wings", mode: v });
          break;
        case 156:
        case 157: {
          const mode = code === 156 ? 2 : required(extra[0]) >>> 16;
          if (mode !== 0 && mode !== 2 && mode !== 3) throw Error("Invalid quest exchange");
          run({ code: mode === 0 ? 125 : mode === 2 ? 127 : 129, value: v, extra: [] }, true);
          queue.push(cmd);
          break;
        }
        case 160:
          hero.flags.set(0x113f + v);
          break;
        case 161: {
          const entries = new Uint16Array(hero.alchemy.buffer, hero.alchemy.byteOffset + 4, 471);
          const i = entries.findIndex((entry) => !(entry >>> 2) || entry >>> 2 === v);
          if (i >= 0) entries[i] = (v << 2) | (required(entries[i]) & 2) | 1;
          break;
        }
        case 162:
          hero.flags.set(0x113b, !v);
          break;
        case 164:
        case 221:
          effects.push({ type: "sceneTask", task: 164, mode: Number(code === 221) });
          break;
        case 166:
          hero.party(hero.order.indexOf(0)).spells.set(v);
          break;
        case 167: {
          const on = !!(required(extra[0]) >>> 16);
          if (v === 0 && hero.map === 0x2010) {
            visible(2, on);
            hero.flags.set(0x33e, !on);
          }
          if (v === 6 && hero.map === 0x1edd) {
            for (const id of [3, 4]) effects.push({ type: "lockFeature", id, locked: !on });
            visible(16, on);
            hero.flags.set(0x33e + 6, on);
          }
          break;
        }
        case 169:
          if (!v && hero.map === 0x1bbd) {
            const on = !!(required(extra[0]) >>> 16);
            if (scene.type !== "event") {
              visible(13, !on);
              visible(15, on);
            }
            hero.flags.set(0x33e + 9, on);
          }
          break;
        case 175:
          hero.flags.set(0x1136 + v, false);
          break;
        case 176: {
          const q = activeQuest(hero, v);
          if (q) q.setUint8(2, (q.getUint8(2) & ~2) | ((required(extra[0]) >>> 15) & 2));
          break;
        }
        case 178:
          service("treasureMap", v, ...extra);
          break;
        case 180:
          effects.push({ type: "battleSetting", script: v, value: required(extra[0]) >>> 16 });
          break;
        case 185:
          service("board");
          break;
        case 186:
          hero.flags.set(0x1138, !!v);
          break;
        case 187:
          hero.storyCounters[5] = 0;
          break;
        case 199:
          if (hero.map === 0x1647) {
            visible(4, !v);
            hero.flags.set(0x33e + 46, !!v);
          }
          break;
        case 202:
          hero.flags.set(0x1198 + v);
          break;
        case 203:
          for (let index = 0; index < hero.order.length; index++) {
            const member = hero.party(index);
            if (!member.npcKind || member.stat("hp")) continue;
            const hp = member.stat("maxHp");
            member.setStat("hp", v === 0 ? hp : v === 1 ? hp >>> 1 : 1);
            member.status.set(0, false);
          }
          break;
        case 204: {
          hero.followerKind = 0;
          const { waiting, active } = roster(hero);
          const remaining = active.filter(({ member }) => !member.npcKind);
          if (remaining.length !== active.length) hero.replaceRoster(waiting, remaining);
          break;
        }
        case 205: {
          if (!companion) break;
          if ("follower" in companion) {
            if (context.party !== "guest") hero.followerKind = companion.follower;
            break;
          }
          // 021c1e6c reserves object 3 for a temporary party member.
          const { waiting, active } = roster(hero);
          active.push({ id: 3, member: companion, held: new Int16Array(8).fill(-1) });
          hero.replaceRoster(waiting, active);
          break;
        }
        case 206:
          hero.flags.set(0x79a);
          if (context.party !== "guest") effects.push({ type: "despawn", firstMap: 400, lastMap: 499 });
          break;
        case 207:
          hero.flags.set(0x384, !!v);
          effects.push({ type: "npcGroup", ids: extra.flatMap((n) => [n >>> 16, n & 65535]) });
          break;
        case 212:
          service("realm");
          break;
        case 213:
          effects.push({
            type: "recover",
            revive: !v,
            cure: !(required(extra[0]) >>> 16),
            amount: required(extra[0]) & 65535,
            party: !extra[1],
          });
          break;
        case 215:
          effects.push({
            type: "destinations",
            mode: (v << 16) >> 16,
            stops: extra.flatMap((n) => [n >>> 16, n & 65535]),
          });
          break;
        case 216:
          if (context.party !== "guest") effects.push({ type: "stop", destination: (v << 16) >> 16 });
          break;
        case 218: {
          if (v >= hero.order.length) break;
          const member = hero.party(v);
          for (const slot of required(data.appearanceSlots)) {
            const id = required(member.equipment[slot]);
            if (id > 0) {
              member.status.set(2, false);
              reward(hero, required(data.items?.get(id)), 1);
            }
            member.equipment[slot] = -1;
          }
          effects.push({ type: "reloadMember", index: v });
          break;
        }
        case 219:
          service("partyPreset", v);
          break;
        case 220:
          if (hero.map === 0x1cea) {
            const group = v >>> 8,
              on = !!(v & 255);
            if (group > 1) break;
            for (let id = group ? 78 : 55; id <= (group ? 88 : 75); id++) visible(id, on);
            hero.flags.set(0x33e + (group ? 71 : 72), on);
          }
          break;
        case 222:
          context.zoneLevel = 0;
          effects.push({ type: "zoneLevel", level: 0 });
          break;
        case 223:
        case 224:
          hero.flags.set(code === 223 ? 0x799 : 0x798, !!v);
          break;
        case 227:
          effects.push({ type: "sceneTask", task: 227, mode: 0 });
          break;
        case 230:
          hero.flags.set(0xbea + v, !!(required(extra[0]) >>> 16));
          break;
        case 231:
          if (context.party !== "guest") {
            hero.flags.set(0x796, !!v);
            firstClear(hero);
          }
          break;
        case 233:
          if (hero.map === 0x164a || hero.map === 0x21ff) {
            const start = hero.map === 0x164a ? 0 : 4;
            for (let i = start; i < start + 4; i++) {
              const { flag, entries } = required(required(data.visibilityGroups)[i]);
              for (const id of entries) visible(id, !hero.flags.has(flag));
            }
          }
          break;
        case 232:
          effects.push({ type: "placement", npc: v, mode: (required(extra[0]) >>> 16) & 7 });
          break;
        case 188: {
          const record = activeQuest(hero, v);
          if (!record) break;
          const packed = required(extra[0]),
            at = counter(packed >>> 16),
            amount = packed & 65535,
            before = record.getUint16(at, true);
          const op = required(extra[1]);
          record.setUint16(
            at,
            op === 0
              ? amount
              : op === 1
                ? Math.min(65535, before + amount)
                : op === 2
                  ? Math.max(0, before - amount)
                  : before,
            true,
          );
          break;
        }
        case 197:
          if (hero.story.progress !== v) hero.records.fill(0, 0xa4, 0xcc);
          hero.story = { ...hero.story, progress: v };
          effects.push({ type: "progress", value: v });
          break;
        case 208:
          if (context.party !== "guest") hero.returnMap = v;
          break;
        case 130:
        case 131: {
          const flag = required(extra[0]) >>> 16;
          hero.flags.set(flag >= 1024 ? flag + 0x6fa : flag, code === 130);
          break;
        }
        case 139: {
          const before = hero.gold;
          hero.gold = Math.min(9999999, (before + required(extra[0])) >>> 0);
          effects.push({ type: "gold", amount: hero.gold - before });
          break;
        }
        case 143:
          trace.push(["action", code]);
          effects.push({
            type: "triggerArea",
            id: v,
            bounds: extra
              .slice(0, 6)
              .map((bits) =>
                Math.trunc(new DataView(new Int32Array([bits]).buffer).getFloat32(0, true) * 4096),
              ),
            angle: required(extra[6]),
          });
          break;
        case 149:
        case 150:
          effects.push({
            type: "visible",
            ...(v ? { group: v } : {}),
            id: required(extra[0]) >>> 16,
            on: code === 150,
          });
          break;
        case 189:
          next = { type: "item" };
          effects.push({ type: "selectItem" });
          break;
        case 229:
          if (!selected || action.type !== "give") break;
          selected.remove();
          effects.push({ type: "removed", item: action.item, id: selected.id });
          break;
        default:
          throw Error(`Unsupported action ${code}`);
      }
    }
    let reload = false;
    let travel: Travel | undefined;
    let position: number[] | undefined, facing: number | undefined;
    function coordinate(bits: number) {
      const f = required(new Float32Array(new Int32Array([bits]).buffer)[0]);
      const rounded = Math.trunc(Math.fround(f * 4096 + (f > 0 ? 0.5 : -0.5)));
      // Fixed-point integers have one zero. Truncating a negative fraction can leave -0 until reload.
      return rounded === 0 ? 0 : rounded;
    }
    function remove(id: number, count: number) {
      effects.push({
        type: "inventory",
        id,
        delta: -surrender(hero, required(data.items?.get(id)), count, data.heroRules),
      });
    }
    function receive(id: number, count: number) {
      effects.push({ type: "inventory", id, delta: reward(hero, required(data.items?.get(id)), count) });
    }
    // RunDeferredTriggerActions (0206f81c) resets the same talk task for
    // each request. Only its final speaker and key reach text selection.
    const talk = queue.findLast((cmd) => cmd.code === 118);
    for (const cmd of queue) {
      const { code, value: v, extra } = cmd;
      trace.push(["drain", code]);
      switch (code) {
        case 114:
        case 116:
          receive(v, code === 114 ? 1 : required(extra[0]) >>> 16);
          break;
        case 115:
        case 117:
          remove(v, code === 115 ? 1 : required(extra[0]) >>> 16);
          break;
        case 156:
        case 157: {
          const packed = required(extra[0]);
          if (code === 156) remove(packed >>> 16, 1);
          receive(packed & 65535, 1);
          break;
        }
        case 145: {
          if (v === 2) service("party");
          else if (v === 5 || v === 6) service("onlineShop", v);
          else if (v === 7) service("medals");
          else if (v === 8) service("realm");
          else throw Error(`Unsupported service ${v}`);
          break;
        }
        case 118:
          if (cmd !== talk) break;
          message(v, required(extra[0]) >>> 16);
          break;
        case 119:
        case 155: {
          const list = data.eventList?.(v) ?? data.events;
          const entries =
            list && Array.from(records(list)).filter((row) => row.op === 102 && row.args[5] === v);
          const event = entries?.find(({ args }) => args[22] === hero.map);
          if (event && event.args[4] !== hero.map) {
            travel = { type: "travel", map: required(event.args[4]), mode: code, entry: 0, event: v };
            break;
          }
          next = { type: "event", id: v };
          // An entry trigger can start the event after the listed crossing.
          // Keep the landing with that event until it returns control to the field.
          if (action.type === "arrive" && origin !== hero.map) {
            const entry = entries?.find(({ args }) => args[22] === origin && args[4] === hero.map);
            if (entry?.args[16]) next.landing = eventPosition(entry.args);
          }
          effects.push({ type: "start", id: v });
          break;
        }
        case 120:
          next = { type: "battle", script: v };
          effects.push(next);
          break;
        case 121:
        case 225:
          travel = { type: "travel", map: v, entry: 0, mode: code };
          break;
        case 133:
        case 138:
        case 226: {
          // 0206f81c writes the second operand to the arrival event slot.
          const event = required(extra[0]) >>> 16;
          travel = { type: "travel", map: v, entry: 0, mode: code };
          if (event) travel.event = event;
          break;
        }
        case 122:
          position = extra.map(coordinate);
          break;
        case 123:
          facing = coordinate(required(extra[0]));
          break;
        case 124:
          effects.push({ type: "removeNpc", id: v });
          break;
        case 132:
        case 148:
        case 214: {
          reload = true;
          const before = hero.story;
          for (const index of code === 148 ? [0, 1, 2, 3, 4] : [code === 214 ? v : hero.storyIndex])
            advance(hero, index, extra);
          const { chapter, step, subStep } = hero.story;
          if (before.chapter !== chapter || before.step !== step)
            effects.push({ type: "chapter", chapter, step, subStep });
          else if (before.subStep !== subStep) effects.push({ type: "story", subStep });
          break;
        }
        case 141:
          // 0206f81c queues a field object reload without a type 20 trigger.
          if (v) effects.push({ type: "reloadField" });
          break;
        default:
          throw Error(`Unsupported deferred action ${code}`);
      }
    }
    if (reload) trigger(20);
    if (travel) {
      hero.clearNearestNpc();
      if (position) travel.position = position;
      if (facing !== undefined) travel.facing = facing;
      effects.push(travel);
      next = travel;
    }
    return true;
  }
  switch (action.type) {
    case "gesture":
      if (scene.type !== "field") throw Error("Not in field");
      if (action.sequence.length) recordGesture(hero);
      context.gestures = action.sequence;
      context.entrance = action.area;
      trigger(19);
      break;
    case "return":
      if (scene.type !== "service" || scene.name !== action.service) throw Error("Unexpected service result");
      if (scene.name === "treasureMap") {
        // The reward task keeps the low byte of its first operand until the window closes.
        context.travelMode = required(scene.args[0]) & 255;
        trigger(27);
      }
      if (scene.farewell) message(scene.farewell.npc, scene.farewell.key);
      break;
    case "battleResult": {
      const result = action.result;
      if (scene.type !== "battle" || scene.script !== result.script) throw Error("Unexpected battle result");
      trigger(20);
      if (result.outcome !== "escaped") trigger(result.outcome === "victory" ? 15 : 16);
      break;
    }
    case "arrive":
      if (scene.type !== "travel" || scene.map !== action.map) throw Error("Wrong destination");
      if (scene.event === undefined && !action.position) throw Error("Missing field position");
      trigger(6);
      trigger(30);
      enterMap(hero, scene.map);
      if (action.position && hero.quick) hero.setPosition(action.position);
      context.map = scene.map;
      context.entrance = scene.entry;
      trigger(20);
      // 0219e384 refreshes offers while loading the zone, even when
      // an arrival event takes control before the player can move.
      refreshQuests(hero, offers(data.quests, hero), context);
      if (scene.event !== undefined) {
        context.event = scene.event;
        next = { type: "event", id: scene.event };
        if (scene.nextEvent !== undefined) next.nextEvent = scene.nextEvent;
        effects.push({ type: "start", id: scene.event });
        trigger(10);
      } else {
        trigger(3);
        trigger(5);
      }
      break;
    case "fieldTrigger":
      if (scene.type !== "field") throw Error("Not in field");
      trigger(action.kind);
      break;
    case "loadZone":
      if (scene.type !== "field") throw Error("Not in field");
      // LoadZoneTriggers (02064574) runs setup before loading the quest list.
      // The room dispatches entry after restoring masks and residents.
      trigger(20);
      refreshQuests(hero, offers(data.quests, hero), context);
      break;
    case "reload":
      if (scene.type !== "field") throw Error("Not in field");
      refreshQuests(hero, quests, context);
      break;
    case "talk":
      if (scene.type !== "field") throw Error("Already talking");
      refreshQuests(hero, quests, context, npc);
      if (!trigger(0)) message(npc, talkKey);
      // An event can intercept a talk before the ordinary task turns the leader.
      if (context.npcPosition && hero.position && (next as Scene).type !== "event") {
        const [x, , z] = context.npcPosition,
          p = hero.position;
        hero.setPosition({ ...p, facing: face(x - p.x, z - p.z) });
      }
      break;
    case "wait": {
      if (scene.type !== "dialogue" || scene.cursor.prompt !== "time") throw Error("No timed wait");
      if (!Number.isInteger(action.ticks) || action.ticks <= 0) throw Error("Invalid wait");
      const ticks = scene.cursor.ticks - action.ticks;
      if (ticks > 0) next = { ...scene, cursor: { ...scene.cursor, ticks } };
      else show(npc, scene.key, scene.quest, scene.cursor.next, undefined, scene.answer);
      break;
    }
    case "reply": {
      if (scene.type !== "dialogue") throw Error("No dialogue");
      const { choice } = action,
        { cursor, key, quest } = scene;
      if (cursor.prompt === "time") throw Error("Dialogue timer running");
      if (cursor.prompt === "accept") {
        if (choice !== "accept" && choice !== "decline") throw Error("Missing quest answer");
        // The confirmation records the date. The closing trigger inserts the active record later.
        if (choice === "accept" && quest !== null) hero.questRecords[quest] = stamp(now);
      } else if (cursor.prompt === "yesNo") {
        if (choice !== "yes" && choice !== "no") throw Error("Missing response");
      } else if (choice !== "continue") throw Error("No question");
      if (cursor.prompt === "close") trigger(1);
      else show(npc, key, quest, cursor.next, choice, choice === "continue" ? scene.answer : choice);
      break;
    }
    case "give":
      if (scene.type !== "item") throw Error("No item requested");
      trigger(22);
      break;
    case "finish":
      if (scene.type !== "event" || scene.id !== action.event) throw Error("Wrong event");
      context.eventResult = action.result ?? context.eventResult ?? 0;
      trigger(11);
      if (scene.nextEvent !== undefined && next.type === "field") {
        next = { type: "event", id: scene.nextEvent };
        effects.push({ type: "start", id: scene.nextEvent });
      }
      // 021bc77c applies the listed return position after the finish trigger.
      // Battle and travel take over before the party regroups in the field.
      if (data.events && next.type === "field") {
        const row = Array.from(records(data.events)).find((r) => r.op === 102 && r.args[5] === action.event);
        if (row?.args[16]) hero.setPosition(eventPosition(row.args));
      }
      break;
  }
  return { scene: offerIds ? { ...(next as Scene), offerIds } : (next as Scene), effects, trace };
}
