import { activeQuest, condition, counter, type FieldContext } from "./conditions.ts";
import { Bits, type Hero } from "./hero.ts";
import { advance, clearFlags, enterMap, offers, refreshQuests } from "./progress.ts";
import { type Command, records, required, type triggers } from "./records.ts";

export { triggers } from "./records.ts";
export type StoryData = {
  field?: FieldContext;
  trickOrder?: Int16Array;
  rows: ReturnType<typeof triggers>;
  quests: DataView;
  talk: (npc: number) => DataView;
  acceptTag: string;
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
  facing?: number;
};
type Item = { owner: "bag" | number; slot: number };
export type Action =
  | { type: "talk"; npc: number }
  | { type: "reply"; choice: "accept" | "decline" | "continue" }
  | { type: "give"; item: Item }
  | { type: "finish"; event: number }
  | { type: "battleResult"; result: BattleResult }
  | { type: "arrive"; map: number; position: NonNullable<Hero["position"]> }
  | { type: "reload" };
export type Scene =
  | { type: "battle"; script: number }
  | Travel
  | { type: "field" }
  | { type: "dialogue"; npc: number; key: number; question: number | null; answer?: "accept" | "decline" }
  | { type: "item" }
  | { type: "event"; id: number };
export type Effect =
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
  | { type: "visible"; id: number; on: boolean }
  | { type: "triggerArea"; id: number; bounds: number[]; angle: number };
export type Calendar = { year: number; month: number; day: number; hour: number; minute: number };
function stamp(c: Calendar) {
  return (c.year - 2000) | (c.month << 7) | (c.day << 11) | (c.hour << 16) | (c.minute << 21);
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

// Solo trial. Fail on unimplemented predicates and effects rather than guessing a branch.
export function act(hero: Hero, data: StoryData, scene: Scene, action: Action, now: Calendar) {
  const effects: Effect[] = [];
  const trace: (readonly [string, ...number[]])[] = [];
  let next: Scene = { type: "field" };
  const recordsBytes = hero.questState,
    done = new Bits(recordsBytes.subarray(0x84));
  const stepFlags = hero.stepFlags;
  const active = new DataView(recordsBytes.buffer, recordsBytes.byteOffset + 4, 128);
  const selected = action.type === "give" ? pick(hero, action.item) : null;
  const npc = action.type === "talk" ? action.npc : scene.type === "dialogue" ? scene.npc : -1;
  const quests = offers(data.quests, hero);
  const context: FieldContext = {
    ...data.field,
    npc,
    target: action.type === "battleResult" ? (action.result.script ?? 0) : 0,
    event: action.type === "finish" ? action.event : 0,
    map: hero.map,
    message: scene.type === "dialogue" ? scene.key : 0,
    choice: scene.type === "dialogue" && scene.answer === "decline" ? 1 : 0,
    item: selected?.id ?? 0,
    month: now.month,
    day: now.day,
  };
  function test(cmd: Command) {
    return condition(hero, context, cmd);
  }
  function message(id: number, key: number) {
    const file = data.talk(id);
    for (const { op, args } of records(file)) {
      if (args[2] !== key) continue;
      if (op !== 2 || args.length !== 4) throw Error("Unsupported conversation");
      const q = required(args[0]),
        stage = hero.questStage(q);
      if ((stage === 1 && args[1] === 3) || (stage === 2 && args[1] === 0)) {
        const offset = file.getUint32(4, true) + required(args[3]);
        let end = offset;
        while (file.getUint8(end)) end++;
        const text = new TextDecoder().decode(
          new Uint8Array(file.buffer, file.byteOffset + offset, end - offset),
        );
        const question = text.includes(data.acceptTag);
        trace.push(["message", id, key, offset]);
        effects.push({ type: "message", npc: id, key, offset });
        if (question) effects.push({ type: "question", quest: q });
        next = { type: "dialogue", npc: id, key, question: question ? q : null };
        return;
      }
    }
    throw Error("No matching dialogue");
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
    const queue: Command[] = [];
    for (const cmd of row.actions) {
      const { code, value: v, extra } = cmd;
      trace.push(["action", code]);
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
        case 107:
          if (context.party !== "guest") hero.flags.set(0x113a, !v);
          break;
        case 132:
          if (extra[0] !== hero.story.chapter || extra[1] !== hero.story.step)
            clearFlags(hero, hero.storyIndex, extra[0] !== hero.story.chapter);
          queue.push(cmd);
          break;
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
        case 155:
        case 214:
        case 225:
        case 226:
          queue.push(cmd);
          break;
        case 125: {
          const q = quests.find((q) => q[0] === v);
          if (!q || count >= 8) return true;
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
        case 127: {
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
          if (record && hero.questStage(v) === 2)
            record.setUint16(
              0,
              (record.getUint16(0, true) & ~0x7800) | (((required(extra[0]) >>> 16) & 15) << 11),
              true,
            );
          break;
        }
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
          effects.push({ type: "visible", id: required(extra[0]) >>> 16, on: code === 150 });
          break;
        case 189:
          next = { type: "item" };
          effects.push({ type: "selectItem" });
          break;
        case 229:
          if (!selected || action.type !== "give") throw Error("Missing item");
          selected.remove();
          effects.push({ type: "removed", item: action.item, id: selected.id });
          break;
        default:
          throw Error(`Unsupported action ${code}`);
      }
    }
    let travel: Travel | undefined;
    let position: number[] | undefined, facing: number | undefined;
    function coordinate(bits: number) {
      const f = required(new Float32Array(new Int32Array([bits]).buffer)[0]);
      return Math.trunc(Math.fround(f * 4096 + (f > 0 ? 0.5 : -0.5)));
    }
    for (const { code, value: v, extra } of queue) {
      trace.push(["drain", code]);
      switch (code) {
        case 118:
          message(v, required(extra[0]) >>> 16);
          break;
        case 119:
        case 155:
          next = { type: "event", id: v };
          effects.push({ type: "start", id: v });
          break;
        case 120:
          next = { type: "battle", script: v };
          effects.push(next);
          break;
        case 121:
        case 133:
        case 138:
        case 225:
        case 226:
          travel = { type: "travel", map: v, entry: (extra[0] ?? 0) >>> 16, mode: code };
          break;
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
          effects.push({ type: "reloadField" });
          trigger(20);
          break;
      }
    }
    if (travel) {
      if (position) travel.position = position;
      if (facing !== undefined) travel.facing = facing;
      effects.push(travel);
      next = travel;
    }
    return true;
  }
  switch (action.type) {
    case "battleResult": {
      const result = action.result;
      if (scene.type !== "battle" || scene.script !== result.script) throw Error("Unexpected battle result");
      trigger(20);
      if (result.outcome !== "escaped") trigger(result.outcome === "victory" ? 15 : 16);
      break;
    }
    case "arrive":
      if (scene.type !== "travel" || scene.map !== action.map) throw Error("Wrong destination");
      enterMap(hero, scene.map);
      hero.setPosition(action.position);
      context.map = scene.map;
      context.entrance = scene.entry;
      refreshQuests(hero, offers(data.quests, hero), context);
      trigger(3);
      break;
    case "reload":
      if (scene.type !== "field") throw Error("Not in field");
      refreshQuests(hero, quests, context);
      break;
    case "talk":
      if (scene.type !== "field") throw Error("Already talking");
      refreshQuests(hero, quests, context, npc);
      if (!trigger(0)) message(npc, 0);
      break;
    case "reply":
      if (scene.type !== "dialogue") throw Error("No dialogue");
      if (action.choice !== "continue") {
        if (scene.question === null || scene.answer) throw Error("No pending question");
        // The message records acceptance before the closing trigger inserts the active record.
        if (action.choice === "accept") hero.questRecords[scene.question] = stamp(now);
        next = { ...scene, answer: action.choice };
        break;
      }
      if (scene.question !== null && !scene.answer) throw Error("Missing answer");
      trigger(1);
      break;
    case "give":
      if (scene.type !== "item") throw Error("No item requested");
      trigger(22);
      break;
    case "finish":
      if (scene.type !== "event" || scene.id !== action.event) throw Error("Wrong event");
      trigger(11);
      break;
  }
  return { scene: next as Scene, effects, trace };
}
