import type { Module } from "@dqix/rom/program";
import { latin1, view } from "@dqix/rom/rom";
import { type FieldContext, questMatches } from "./conditions.ts";
import type { Hero } from "./hero.ts";
import { records, required } from "./records.ts";

// ApplyMessageStartTags (0206a3c0) only considers consecutive leading
// formatting tags. The first three names are case-sensitive.
export function readSpeakerTurn(main: Module) {
  const tags: string[] = [];
  for (let at = 0x20f0934 - main.base; at <= 0x20f0972 - main.base; ) {
    const end = main.bytes.indexOf(0, at);
    if (end <= at) throw Error("Missing message prefix");
    const name = latin1(main.bytes.subarray(at, end));
    tags.push(tags.length < 3 ? name : name.toLowerCase());
    at = end + 1;
  }
  return (file: DataView, at: number) => {
    const bytes = new Uint8Array(file.buffer, file.byteOffset, file.byteLength);
    while (bytes[at] === 60) {
      const end = bytes.indexOf(62, at);
      if (end < 0) break;
      const tag = latin1(bytes.subarray(at, end + 1));
      const match = tags.findIndex((prefix, i) => (i < 3 ? tag : tag.toLowerCase()).startsWith(prefix));
      if (match === 0) return false;
      if (match < 0) break;
      at = end + 1;
    }
    return true;
  };
}

export function line(hero: Hero, file: DataView, context: FieldContext, key: number) {
  let offset: number | undefined,
    quest: number | null = null;
  let wireless = false,
    fallen = false,
    night = false,
    subStep = -1;
  for (const { op, args } of records(file)) {
    if (op < 1 || op > 6 || args.length < 4 || args.length > 5) throw Error(`Unsupported dialogue row ${op}`);
    const a = required(args[0]),
      b = required(args[1]);
    if (op >= 5) {
      if (context.party === "guest" || hero.party(hero.order.indexOf(0)).stat("hp") > 0) continue;
    } else if (fallen) continue;
    // The native match register is signed char. Quest IDs above 127
    // still select text but cannot prevent a later ordinary line winning.
    const matched = quest !== null && quest < 128;
    if (op === 2 || op === 6) {
      if (quest !== null && matched && quest !== a) {
        const old = hero.questStage(quest),
          stage = hero.questStage(a);
        if (stage !== 1 && stage !== 2 && !(old === 3 && stage === 3 && quest <= a)) continue;
      }
      if (b === 4) {
        if (!hero.quest(a).unlocked || hero.questStage(a) !== 0) continue;
      } else if (!questMatches(hero, a, b, context.party === "guest")) continue;
    } else {
      if (op < 5 && matched) continue;
      if (op === 1 && wireless) continue;
      if (op === 3 && context.party !== "host") continue;
      if (op === 4 && context.party !== "guest") continue;
      if (a >= 0 && (hero.story.step < a || hero.story.step > b)) continue;
    }
    if (args.length === 5 && args[2]) {
      if (required(context.timeOfDay) !== 0) continue;
      night = true;
    } else if (args.length === 4 && night) continue;
    const candidate = required(args.at(-2));
    if (Math.trunc(candidate / 80) !== Math.trunc(key / 80)) continue;
    const index = candidate % 16;
    switch (Math.trunc((candidate % 80) / 16)) {
      case 0:
        if (index > (context.talkCount ?? 0)) continue;
        break;
      case 1:
        if (index > (context.zoneTalkCount ?? 0)) continue;
        break;
      case 4:
        if (index < subStep || index > hero.story.subStep) continue;
        subStep = index;
        break;
      default:
        if (candidate !== key) continue;
    }
    if (op === 3 || op === 4) wireless = true;
    if (op === 5) fallen = true;
    quest = op === 2 || op === 6 ? a : null;
    offset = file.getUint32(4, true) + required(args.at(-1));
  }
  if (offset === undefined) throw Error(`No matching dialogue for key ${key}`);
  return { offset, quest };
}

// Offsets stay relative to the source file. No localized string enters the scene record.
type Control =
  | "quest"
  | "page"
  | "close"
  | "time"
  | "accept"
  | "yesNo"
  | "yes"
  | "no"
  | "take"
  | "refuse"
  | "male"
  | "female"
  | "endIf"
  | "heroMale"
  | "heroFemale"
  | "heroEndIf";
export type Controls = Readonly<Record<string, Control>>;
// The message interpreter dispatches on eight-byte name/handler pairs.
// Conditional tags are made of separate words in its expression dictionary.
export function readControls(main: Module): Controls {
  const data = view(main.bytes);
  const word = (address: number) => {
    const start = address - main.base;
    const end = main.bytes.indexOf(0, start);
    if (start < 0 || end <= start) throw Error("Missing message control");
    return latin1(main.bytes.subarray(start, end));
  };
  const tag = (index: number) => word(data.getUint32(0x020e7f84 - main.base + index * 8, true)).slice(0, -1);
  const condition = word(0x020e8198),
    otherwise = word(0x020e80f0),
    end = word(0x020e80fc);
  const hero = word(0x020e815c),
    male = word(0x020e81c8),
    not = word(0x020e8210);
  return {
    [tag(1)]: "page",
    [tag(7)]: "page",
    [tag(37)]: "close",
    [tag(28)]: "close",
    [tag(38)]: "close",
    [tag(14)]: "yesNo",
    [tag(18)]: "accept",
    [tag(33)]: "yes",
    [tag(34)]: "no",
    [tag(36)]: "refuse",
    [tag(35)]: "take",
    [tag(4)]: "time",
    [tag(23)]: "quest",
    [[condition, male].join("_")]: "male",
    [[otherwise, not, male].join("_")]: "female",
    [[end, male].join("_")]: "endIf",
    [[condition, hero, male].join("_")]: "heroMale",
    [[otherwise, hero, not, male].join("_")]: "heroFemale",
    [[end, hero, male].join("_")]: "heroEndIf",
  };
}
export type Prompt = "page" | "close" | "accept" | "yesNo" | "time";
export type Cursor = {
  start: number;
  end: number;
  next: number;
  prompt: Prompt;
  ticks: number;
  quest?: number;
};
export type Choice = "accept" | "decline" | "yes" | "no" | "continue";
export function page(
  file: DataView,
  controls: Controls,
  at: number,
  leaderMale: boolean,
  heroMale: boolean,
  branch?: Choice,
): Cursor | undefined {
  const decoder = new TextDecoder();
  let start = at,
    skip = 0;
  const find =
    branch === "accept"
      ? "take"
      : branch === "decline"
        ? "refuse"
        : branch === "yes"
          ? "yes"
          : branch === "no"
            ? "no"
            : null;
  let seeking = !!find;
  let markersEnd = -1;
  let quest: number | undefined;
  while (file.getUint8(at)) {
    if (file.getUint8(at++) !== 60) continue;
    const end = at - 1;
    while (file.getUint8(at) !== 62) {
      if (!file.getUint8(at)) throw Error("Unterminated dialogue tag");
      at++;
    }
    const [key, value] = decoder
      .decode(new Uint8Array(file.buffer, file.byteOffset + end + 1, at - end - 1))
      .split("=");
    at++;
    const tag = controls[required(key)];
    if (seeking) {
      if (tag === find) {
        seeking = false;
        start = at;
        if (find === "yes" || find === "no") markersEnd = at;
      }
      continue;
    }
    // CopyMessagePage (0206aa28) closes before drawing if only answer
    // markers precede the terminator. Keep explicit waits and questions.
    if (end === markersEnd) {
      if (tag === "close") return undefined;
      if (tag === "yes" || tag === "no") markersEnd = at;
    }
    if (!skip && tag === "quest") {
      quest = Number(value);
      if (!Number.isInteger(quest) || quest <= 0) throw Error("Invalid quest tag");
    } else if (tag === "male" || tag === "heroMale") {
      if (skip || !(tag === "male" ? leaderMale : heroMale)) skip++;
    } else if (tag === "female" || tag === "heroFemale") {
      if (skip <= 1) skip = 1 - skip;
    } else if (tag === "endIf" || tag === "heroEndIf") {
      if (skip) skip--;
    } else if (
      !skip &&
      (tag === "page" || tag === "time" || tag === "close" || tag === "accept" || tag === "yesNo")
    ) {
      const ticks = tag === "time" ? Number(value) : 0;
      if (!Number.isInteger(ticks) || ticks < 0) throw Error("Invalid dialogue wait");
      // 020440cc handles the no-cursor wait (ff1f) by closing on that press.
      // The trailing quest controls do not start another page.
      const prompt = tag === "page" && key === "PAD_WAIT_NOCUR" ? "close" : tag;
      return { start, end, next: at, prompt, ticks, ...(quest === undefined ? {} : { quest }) };
    }
  }
  // 0206b2c8 closes the window if the selected response has no marker.
  // A marker followed by an explicit wait still produces a page above.
  if (seeking && (find === "yes" || find === "no")) return undefined;
  if (seeking) throw Error(`Missing dialogue branch ${branch}`);
  return { start, end: at, next: at, prompt: "close", ticks: 0 };
}
