import { readProgram } from "@dqix/rom/program";
import type { FieldAction } from "@dqix/wire/room";
import type { Rules } from "./battle/tables.ts";
import { readFacilities } from "./facilities.ts";
import { fieldStory, sceneStep } from "./field/scene.ts";
import type { Area, Places, Trip } from "./field/trip.ts";
import { Hero } from "./hero.ts";
import { menus } from "./menus.ts";
import { required } from "./records.ts";
import type { Seat } from "./room.ts";
import { advancePrayer, advanceStay, bank, bookRoom, churchOffer, confirmPrayer, wake } from "./services.ts";
import type { StoryData } from "./story.ts";
import { readTricks } from "./tricks.ts";
import { abbeyOffer, advanceAbbey, confirmAbbey, readAbbey } from "./vocations.ts";

export type ScriptTables = Pick<StoryData, "controls" | "quests" | "events"> & { language?: number };
export type ServiceWait =
  | Extract<ReturnType<typeof bookRoom>, { kind: "sleep" }>
  | NonNullable<ReturnType<typeof confirmAbbey>["wait"]>
  | NonNullable<ReturnType<typeof confirmPrayer>["wait"]>;

export function calendar(tick: number) {
  const d = new Date(tick);
  return {
    year: d.getUTCFullYear(),
    month: d.getUTCMonth() + 1,
    day: d.getUTCDate(),
    hour: d.getUTCHours(),
    minute: d.getUTCMinutes(),
  };
}
export function scheduled(s: Seat) {
  const t = s.trip;
  if (!t) return false;
  const task = t.pending?.kind;
  return (
    !!s.serviceWait ||
    (t.scene.type === "dialogue" && t.scene.cursor.prompt === "time") ||
    task === "travel" ||
    task === "breaking" ||
    task === "reading" ||
    task === "opening" ||
    task === "release" ||
    task === "summon"
  );
}

export function counters(data: Places, rules: Rules, tables: ScriptTables) {
  const modules = readProgram(data.rom);
  const base = {
    ...tables,
    facilities: readFacilities(modules),
    items: data.items,
    heroRules: rules.hero,
    trickOrder: Int16Array.from(readTricks(data.rom, modules)),
  };
  const abbey = readAbbey(data.rom, modules);
  const scripts = new Map<number, StoryData>();
  const { shops, apply } = menus(data, rules.hero, tables.language ?? 1);
  function script(a: Area, s: Seat, size: number, from?: Trip) {
    let story = from ? undefined : scripts.get(a.id);
    if (!story) {
      story = fieldStory(data, a, base, from);
      if (!from) scripts.set(a.id, story);
    }
    const party = s.home ? "guest" : size > 1 ? "host" : "solo";
    return {
      ...story,
      field: { party, partySize: size, zoneSignal: 0, zoneFloor: s.trip?.grotto?.number ?? 0, zoneLevel: 0 },
    } satisfies StoryData;
  }
  function respond(s: Seat, a: Area, action: FieldAction, tick: number, size: number) {
    const t = required(s.trip ?? undefined),
      scene = t.scene;
    if (s.serviceWait || s.pendingMap) return false;
    if (action.kind === "examine" && scene.type === "field" && (!t.pending || t.pending.kind === "reading")) {
      if (s.examine) return false;
      s.examine = true;
      return true;
    }
    const h = Hero.read(s.slot);
    if (action.kind === "deposit" || action.kind === "withdraw") {
      if (scene.type !== "service" || scene.name !== "bank" || bank(h, action)[0]?.kind === "refused")
        return false;
    } else if (action.kind === "stay") {
      if (scene.type !== "service" || scene.name !== "inn") return false;
      const stay = bookRoom(h, data.cycle, required(scene.args[0]), action.until);
      if (stay.kind !== "sleep") return false;
      s.serviceWait = stay;
    } else if (action.kind === "change" || action.kind === "revocate") {
      if (scene.type !== "service" || scene.name !== "abbey") return false;
      const { selection } = abbeyOffer(h, abbey, action);
      if (!selection) return false;
      const { wait } = confirmAbbey(selection, true);
      if (!wait) return false;
      s.serviceWait = wait;
    } else if (action.kind === "prayer") {
      if (scene.type !== "service" || scene.name !== "church") return false;
      const offer = churchOffer(h, action.treatment, action.member).request;
      if (!offer) return false;
      const { wait } = confirmPrayer(h, offer, true);
      if (!wait) return false;
      s.serviceWait = wait;
    } else {
      const input =
        action.kind === "reply"
          ? { type: "reply" as const, choice: action.choice }
          : action.kind === "close" && scene.type === "service"
            ? { type: "return" as const, service: scene.name }
            : action.kind === "examine"
              ? { type: "interact" as const }
              : null;
      if (!input) return false;
      const copy = structuredClone(t);
      sceneStep(h, data, a, copy, script(a, s, size), input, calendar(tick));
      s.trip = copy;
    }
    s.slot = h.seal();
    return true;
  }
  function progress(s: Seat, h: Hero, t: Trip, a: Area, tick: number, size: number) {
    const wait = s.serviceWait;
    if (wait) {
      if ("request" in wait || "treatment" in wait) {
        const result =
          "request" in wait ? advanceAbbey(h, rules.hero, abbey, wait) : advancePrayer(h, rules.hero, wait);
        if (result.wait) s.serviceWait = result.wait;
        else delete s.serviceWait;
      } else if (advanceStay(wait, 2)) {
        const before = h.dayTimer;
        wake(h, data.cycle, wait);
        if (s.home) h.dayTimer = before;
        else t.place.time = h.dayTimer;
        delete s.serviceWait;
      }
      return true;
    }
    if (t.scene.type === "dialogue" && t.scene.cursor.prompt === "time") {
      sceneStep(h, data, a, t, script(a, s, size), { type: "wait", ticks: 2 }, calendar(tick));
      return true;
    }
    return false;
  }
  return { shops, apply, script, respond, progress };
}
