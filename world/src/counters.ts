import { readProgram } from "@dqix/rom/program";
import type { FieldAction } from "@dqix/wire/room";
import type { Effect } from "@dqix/wire/stream";
import { alchemy, type Pot, readRecipes } from "./alchemy.ts";
import type { Rules } from "./battle/tables.ts";
import { chapters, regroupAfterEvent } from "./chapters.ts";
import { createCompanion, readCreator } from "./creation.ts";
import { leaveEvent } from "./event.ts";
import { readFacilities } from "./facilities.ts";
import { snap } from "./field/collision.ts";
import { finishDoors } from "./field/doors.ts";
import { fieldStory, landScene, reloadPeople, type SceneAction, sceneStep } from "./field/scene.ts";
import { type Area, boundary, ground, idlePeople, type Places, type Trip } from "./field/trip.ts";
import { Hero } from "./hero.ts";
import { menus } from "./menus.ts";
import { playing } from "./music.ts";
import { required } from "./records.ts";
import type { Seat } from "./room.ts";
import {
  advancePrayer,
  advanceStay,
  bank,
  bookRoom,
  checkIn,
  churchOffer,
  confirmPrayer,
  readInn,
  type Sleeping,
  wake,
} from "./services.ts";
import { readCompanions } from "./starting.ts";
import { answerEventQuestion, eventQuestion, type StoryData } from "./story.ts";
import { readTricks } from "./tricks.ts";
import { abbeyOffer, advanceAbbey, confirmAbbey, readAbbey } from "./vocations.ts";

type Group = { size: number; visiting: boolean };
export type ScriptTables = Pick<StoryData, "controls" | "quests" | "events"> & { language?: number };
export type ServiceWait =
  | { mix: NonNullable<Pot["pending"]> }
  | Sleeping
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
  if (t.scene.type === "event")
    return (
      !s.showing ||
      s.showing.page?.prompt === "time" ||
      s.showing.state.message === null ||
      !!s.showing.state.closing ||
      !!s.showing.dismiss
    );
  if (t.scene.type === "battle") return true;
  const task = t.pending?.kind;
  return (
    (!!s.serviceWait && (!("mix" in s.serviceWait) || s.serviceWait.mix.phase !== "confirm")) ||
    (t.scene.type === "dialogue" && t.scene.cursor.prompt === "time") ||
    t.scene.type === "travel" ||
    task === "travel" ||
    task === "gesture" ||
    task === "breaking" ||
    task === "reading" ||
    task === "opening" ||
    task === "release" ||
    task === "summon"
  );
}

export function counters(data: Places, rules: Rules, tables: ScriptTables) {
  const modules = readProgram(data.rom);
  const chapter = chapters(data.rom, tables.language ?? 1, tables.controls, data.cycle, data.introductions);
  const companions =
    tables.language && tables.language !== 1
      ? readCompanions(data.rom, tables.language, modules)
      : data.storyCompanions;
  const base = {
    eventList: chapter.eventList,
    companion: companions.lookup,
    ...tables,
    facilities: readFacilities(modules),
    items: data.items,
    heroRules: rules.hero,
    trickOrder: Int16Array.from(readTricks(data.rom, modules)),
  };
  let creator: ReturnType<typeof readCreator> | undefined;
  const recipes = readRecipes(data.rom);
  const abbey = readAbbey(data.rom, modules);
  const scripts = new Map<number, StoryData>();
  const { shops, apply, mapBook } = menus(data, rules.hero, tables.language ?? 1, rules.code);
  function script(a: Area, s: Pick<Seat, "home" | "trip">, group: Group, from?: Trip) {
    let story = from ? undefined : scripts.get(a.id);
    if (!story) {
      story = fieldStory(data, a, base, from);
      if (!from) scripts.set(a.id, story);
    }
    const party = s.home ? "guest" : group.visiting ? "host" : "solo";
    return {
      ...story,
      field: {
        party,
        partySize: group.size,
        zoneSignal: 0,
        zoneFloor: s.trip?.grotto?.number ?? 0,
        zoneLevel: 0,
      },
    } satisfies StoryData;
  }
  function confirmMix(s: Seat, card: Uint8Array, multi: boolean) {
    const t = s.trip;
    if (
      t?.scene.type !== "service" ||
      t.scene.name !== "alchemy" ||
      !s.serviceWait ||
      !("mix" in s.serviceWait) ||
      s.serviceWait.mix.phase !== "confirm"
    )
      return;
    const h = Hero.read(s.slot);
    const pot: Pot = { random: t.field, pending: s.serviceWait.mix };
    const result = alchemy(h, data.items, recipes, pot, {
      kind: "confirm",
      card,
      boundary: boundary(t, s.home ? "guest" : multi ? "host" : "solo"),
    });
    const saved = result.find((e) => e.kind === "saved");
    if (!saved || !pot.pending) return;
    s.slot = h.seal();
    s.serviceWait = { mix: pot.pending };
    return saved;
  }
  function respond(s: Seat, a: Area, action: FieldAction, tick: number, group: Group) {
    const t = required(s.trip ?? undefined),
      scene = t.scene;
    if (s.pendingMap) return false;
    if (scene.type === "event") {
      if (
        action.kind !== "reply" ||
        !s.showing ||
        s.showing.dismiss ||
        s.showing.page?.prompt === "time" ||
        s.showing.state.message === null ||
        s.showing.state.closing
      )
        return false;
      const question = s.showing.page && eventQuestion(s.showing.page);
      if (question) {
        const h = Hero.read(s.slot);
        const { choice } = answerEventQuestion(h, question, action.choice, calendar(tick));
        s.slot = h.seal();
        s.showing = { ...s.showing, state: { ...s.showing.state, choice }, dismiss: true };
      } else {
        if (action.choice !== "continue") return false;
        s.showing = { ...s.showing, dismiss: true };
      }
      return true;
    }
    if (s.serviceWait) {
      if (action.kind !== "cancelMix" || !("mix" in s.serviceWait) || s.serviceWait.mix.phase !== "confirm")
        return false;
      delete s.serviceWait;
      return true;
    }
    if (action.kind === "examine" && scene.type === "field" && (!t.pending || t.pending.kind === "reading")) {
      if (s.examine) return false;
      s.examine = true;
      return true;
    }
    const h = Hero.read(s.slot);
    if (action.kind === "recruit") {
      if (scene.type !== "service" || scene.name !== "party" || group.visiting || s.home) return false;
      creator ??= readCreator(data.rom, modules);
      const random = { ...t.field };
      const result = createCompanion(h, creator, rules.hero, random, {
        ...action.candidate,
        job: action.job,
      });
      if (result.kind === "refused") return false;
      s.trip = { ...t, field: random };
    } else if (action.kind === "recipe" || action.kind === "manual") {
      if (scene.type !== "service" || scene.name !== "alchemy") return false;
      const pot: Pot = { random: { ...t.field }, pending: null };
      alchemy(h, data.items, recipes, pot, action);
      if (!pot.pending) return false;
      s.trip = { ...t, field: pot.random };
      s.serviceWait = { mix: pot.pending };
    } else if (action.kind === "deposit" || action.kind === "withdraw") {
      if (scene.type !== "service" || scene.name !== "bank" || bank(h, action)[0]?.kind === "refused")
        return false;
    } else if (action.kind === "stay") {
      if (scene.type !== "service" || (scene.name !== "inn" && scene.name !== "reception")) return false;
      const tag = scene.name === "inn" ? required(scene.args[0]) : scene.name;
      const { pricePerGuest } = readInn(data.rom, tag, tables.language);
      const stay = bookRoom(h, data.cycle, pricePerGuest, action.until);
      if (stay.kind !== "sleep") return false;
      s.serviceWait = checkIn(stay);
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
      const { wait } = confirmPrayer(h, offer, true, s.music ? playing(s.music) : true);
      if (!wait) return false;
      s.serviceWait = wait;
    } else {
      let input: SceneAction;
      if (action.kind === "reply") {
        const task = t.pending?.kind;
        if (task === "flight" || task === "shore" || task === "cabin") {
          if (action.choice !== "yes" && action.choice !== "no") return false;
          input = { type: task === "flight" ? "flightReply" : "shipReply", accept: action.choice === "yes" };
        } else input = { type: "reply", choice: action.choice };
      } else if (action.kind === "give" && scene.type === "item") {
        input = { type: "give", item: { owner: action.owner, slot: action.slot } };
      } else if (action.kind === "station") input = { type: "station", stop: action.stop };
      else if (action.kind === "close" && scene.type === "service")
        input = { type: "return", service: scene.name };
      else if (action.kind === "close" && t.pending?.kind === "reading") input = { type: "closeBook" };
      else if (action.kind === "examine") input = { type: "interact" };
      else return false;
      const copy = structuredClone(t);
      const homeTime = h.dayTimer;
      if (s.home) h.dayTimer = t.place.time;
      sceneStep(h, data, a, copy, script(a, s, group), input, calendar(tick));
      if (s.home) h.dayTimer = homeTime;
      s.trip = copy;
    }
    s.slot = h.seal();
    return true;
  }
  const owned = new Set<number>();
  function progress(
    s: Seat,
    h: Hero,
    t: Trip,
    a: Area,
    tick: number,
    group: Group,
    finish?: (e: Effect) => void,
  ) {
    if (t.scene.type === "event") {
      const { id, arrival, landing, nextEvent } = t.scene;
      const map = !s.showing && chapter.transfer(id, a.id, h);
      if (map) {
        t.scene = { type: "travel", map, mode: 0, entry: 0, event: id };
        if (nextEvent !== undefined) t.scene.nextEvent = nextEvent;
        return true;
      }
      const showing = chapter.play(
        id,
        s.showing,
        h,
        rules.hero,
        s.home ? "guest" : group.visiting ? "host" : "solo",
        t,
        !!s.music && playing(s.music),
        (point) => snap(ground(h, data, a, t), point),
        finish,
      );
      // Task 4 blocks new destinations, but the patrol timer keeps running.
      // Events which take the field heap have no residents until restoration.
      if (!showing.state.reloadPeople) idlePeople(t, s.frames && s.frames % 3 ? 33 : 34, 2, owned);
      if (showing.state.frames.length) s.showing = showing;
      else {
        const { state } = showing;
        finishDoors(a.layout, t.doors, state.doors);
        if (h.position && Object.values(state.actors).some((a) => a.object === 0 && a.npc === null)) {
          leaveEvent(h, state, t.people);
          if (a.meshes.length) landScene(h, data, a, t);
        }
        if (state.entry) {
          const intro = required(data.introductions.get(a.id));
          h.flags.set(intro.flag);
          h.setPosition({ ...intro.point, facing: intro.facing });
          landScene(h, data, a, t);
        }
        delete s.showing;
        const queued = state.nextEvent ?? state.queuedEvent;
        // 021bc77c restores the field heap before running finish triggers.
        if (state.reloadPeople && (!(state.flags00 & 0x1000) || !queued)) reloadPeople(h, data, a, t);
        if (queued !== undefined) t.scene.nextEvent = queued;
        const result = sceneStep(
          h,
          data,
          a,
          t,
          script(a, s, group),
          { type: "finish", event: id, result: state.eventResult ?? 0 },
          calendar(tick),
        );
        if (state.destination) {
          t.scene = {
            type: "travel",
            mode: 0,
            ...state.destination,
            ...(queued !== undefined && { event: queued }),
          };
        } else if ((arrival || landing) && !s.home && result.scene.type === "field") {
          // Limit placement to arrivals. Replacing an existing trail changes
          // which monster spawn points are within range of the party.
          if (landing) {
            h.setPosition(landing);
            landScene(h, data, a, t);
          }
          regroupAfterEvent(data.rom, id, t);
        }
        // A locked display survives a direct script handoff, even across a map load.
        const { main, second } = showing.stage?.display ?? {};
        const handoff =
          t.scene.type === "event" || (t.scene.type === "travel" && t.scene.event !== undefined);
        if (handoff && (main?.locked || second?.locked))
          t.lockedDisplay = { ...(main?.locked && { main }), ...(second?.locked && { second }) };
      }
      return true;
    }
    const wait = s.serviceWait;
    if (wait) {
      if ("mix" in wait) {
        const pot: Pot = { random: t.field, pending: { ...wait.mix } };
        alchemy(h, data.items, recipes, pot, { kind: "tick" });
        if (pot.pending) s.serviceWait = { mix: pot.pending };
        else delete s.serviceWait;
      } else if ("request" in wait || "treatment" in wait) {
        const result =
          "request" in wait ? advanceAbbey(h, rules.hero, abbey, wait) : advancePrayer(h, rules.hero, wait);
        if (result.wait) s.serviceWait = result.wait;
        else delete s.serviceWait;
      } else if (wait.fade) wait.fade -= 2;
      else if (wait.ticks) advanceStay(wait, 2);
      else if (!wait.finished) {
        const before = h.dayTimer;
        wake(h, data.cycle, wait);
        if (s.home) h.dayTimer = before;
        else t.place.time = h.dayTimer;
      } else if (wait.reload) wait.reload -= 2;
      else {
        wait.returning -= 2;
        if (!wait.returning) delete s.serviceWait;
      }
      return true;
    }
    if (t.scene.type === "dialogue" && t.scene.cursor.prompt === "time") {
      sceneStep(h, data, a, t, script(a, s, group), { type: "wait", ticks: 2 }, calendar(tick));
      return true;
    }
    return false;
  }
  return {
    shops,
    mapBook,
    recipes,
    apply,
    script,
    respond,
    progress,
    confirmMix,
    hold: chapter.hold,
    openingCompanion: companions.opening,
  };
}
