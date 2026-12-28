import { Bits, type Hero } from "./hero.ts";

export function required<T>(value: T | undefined): T {
  if (value === undefined) throw Error("Missing script operand");
  return value;
}

// Packed Script records. String operands are offsets from the end of the record area.
export function* records(file: DataView) {
  let at = 16;
  for (let row = 1; row <= file.getUint32(0, true); row++) {
    const op = file.getUint16(at, true),
      n = file.getUint8(at + 2);
    at += (3 + Math.ceil(n / 4) + 3) & ~3;
    const args = Array.from({ length: n }, (_, i) => file.getInt32(at + i * 4, true));
    at += 4 * n;
    if (at > file.getUint32(4, true)) throw Error("Truncated script");
    yield { row, op, args };
  }
}

// Number of extra words consumed by ParseConditionsAndActions, before expansion.
function width(op: number) {
  if (op === 143) return 7;
  if (op === 50 || op === 82) return 4;
  if ([122, 132, 148, 178, 214].includes(op)) return 3;
  if (
    [
      29, 53, 54, 56, 57, 58, 59, 60, 61, 64, 65, 78, 108, 109, 136, 152, 153, 154, 188, 190, 207, 213, 215,
    ].includes(op)
  )
    return 2;
  if (
    [
      32, 33, 44, 46, 47, 48, 49, 52, 55, 62, 63, 66, 69, 70, 73, 74, 75, 76, 79, 83, 85, 90, 91, 116, 117,
      118, 123, 130, 131, 133, 134, 135, 138, 139, 140, 144, 149, 150, 155, 156, 157, 158, 159, 167, 168, 169,
      171, 172, 174, 176, 177, 179, 180, 195, 196, 200, 201, 226, 230, 232, 500,
    ].includes(op)
  )
    return 1;
  return 0;
}
export function triggers(file: DataView) {
  return Array.from(records(file), ({ row, op, args }) => {
    if (op !== 1 || args.length < 6) throw Error("Invalid trigger");
    const conditions: Command[] = [],
      actions: Command[] = [];
    for (let i = 6; i < args.length; ) {
      const word = required(args[i++]),
        code = word >>> 16,
        n = width(code);
      if (i + n > args.length) throw Error("Incomplete trigger");
      (code < 100 || code >= 500 ? conditions : actions).push({
        code,
        value: word & 65535,
        extra: args.slice(i, i + n),
      });
      i += n;
    }
    return {
      row,
      map: required(args[0]),
      min: required(args[1]) * 1000 + required(args[2]),
      max: required(args[3]) * 1000 + required(args[4]),
      kind: required(args[5]),
      conditions,
      actions,
    };
  });
}
type Command = { code: number; value: number; extra: number[] };
export type StoryData = {
  rows: ReturnType<typeof triggers>;
  quests: DataView;
  talk: (npc: number) => DataView;
  acceptTag: string;
};
type Item = { owner: "bag" | number; slot: number };
export type Action =
  | { type: "talk"; npc: number }
  | { type: "reply"; choice: "accept" | "decline" | "continue" }
  | { type: "give"; item: Item }
  | { type: "finish"; event: number }
  | { type: "reload" };
export type Scene =
  | { type: "field" }
  | { type: "dialogue"; npc: number; key: number; question: number | null; answer?: "accept" | "decline" }
  | { type: "item" }
  | { type: "event"; id: number };
export type Effect =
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
  const chapterStep = hero.story.chapter * 1000 + hero.story.step;
  const quests = Array.from(records(data.quests), (r) => r.args).filter(
    (q) =>
      q.length >= 11 &&
      q[1] === hero.map &&
      required(q[3]) * 100 + required(q[4]) <= hero.story.chapter * 100 + hero.story.step &&
      (required(q[6]) < 0 || hero.questStage(required(q[6])) === 3),
  );
  function test({ code, value: v, extra }: Command) {
    switch (code) {
      case 5:
        return !stepFlags.has(v);
      case 6:
        return npc === v;
      case 8:
        return action.type === "finish" && action.event === v;
      case 9:
        return hero.map === v;
      case 11:
        return scene.type === "dialogue" && scene.key === v;
      case 16:
        return scene.type === "dialogue" && v === (scene.answer === "accept" ? 0 : 1);
      case 20:
        return hero.questStage(v) === 2;
      case 23:
        return v === 0 || v === 2;
      case 25:
        return hero.questStage(v) === 1;
      case 26:
        return hero.flags.has(v >= 1024 ? v + 0x6fa : v);
      case 38:
        return !done.has(v);
      case 74:
        return selected?.id === extra[0];
      case 87:
        return (recordsBytes[0] === 8) === (v !== 0);
      default:
        throw Error(`Unsupported condition ${code}`);
    }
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
  function trigger(kind: number) {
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
        case 104:
          stepFlags.set(v);
          break;
        case 118:
        case 119:
        case 132:
        case 141:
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
          active.setUint32(i * 16, v | (required(q[5]) << 10) | (1 << 11) | (required(q[10]) << 16), true);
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
          if (i === count || !done.has(v) || hero.flags.has(0x1138)) throw Error("Expected active repeat");
          hero.questRecords[v] = stamp(now);
          hero.setQuestStage(v, 3);
          hero.acceptedQuests.set(v, false);
          recordsBytes.copyWithin(4 + 16 * i, 20 + 16 * i, 4 + 16 * count);
          recordsBytes.fill(0, 4 + 16 * (count - 1), 4 + 16 * count);
          recordsBytes[0] = count - 1;
          effects.push({ type: "completed", id: v });
          break;
        }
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
    for (const { code, value: v, extra } of queue) {
      trace.push(["drain", code]);
      switch (code) {
        case 118:
          message(v, required(extra[0]) >>> 16);
          break;
        case 119:
          next = { type: "event", id: v };
          effects.push({ type: "start", id: v });
          break;
        case 132: {
          const [chapter, step, subStep] = extra;
          if (hero.story.chapter !== chapter || hero.story.step !== step || subStep === undefined)
            throw Error("Chapter or step change");
          if (hero.story.subStep < subStep) {
            hero.story = { ...hero.story, subStep };
            effects.push({ type: "story", subStep });
          }
          break;
        }
        case 141:
          effects.push({ type: "reloadField" });
          trigger(20);
          break;
      }
    }
    return true;
  }
  switch (action.type) {
    case "reload":
      if (scene.type !== "field") throw Error("Not in field");
      for (const q of quests) {
        const id = required(q[0]);
        if (q[8] || q.length !== 11) throw Error("Unsupported quest prerequisites");
        const stage = hero.questStage(id);
        if (stage < 2 || (stage === 3 && q[5] && q[7])) hero.setQuestStage(id, 1);
      }
      break;
    case "talk":
      if (scene.type !== "field") throw Error("Already talking");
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
