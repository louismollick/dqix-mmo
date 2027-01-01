import { Database } from "bun:sqlite";
import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { buttonYaw } from "@dqix/rom/walk";
import { ArtReader } from "@dqix/wire/art";
import type { Command } from "@dqix/wire/battle";
import type { MenuRequest } from "@dqix/wire/menu";
import type { FieldAction, FightRequest, RoomRequest } from "@dqix/wire/room";
import { Decoder } from "@dqix/wire/stream";
import { addPlayTime } from "@dqix/world/clock";
import { updateEvent } from "@dqix/world/event";
import { prepareUse } from "@dqix/world/field";
import { placeLeader } from "@dqix/world/field/collision";
import { tickSpots } from "@dqix/world/field/gather";
import { area, ground } from "@dqix/world/field/trip";
import * as fights from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { addStack, giveItem, itemCount, removeHeld, removeStack } from "@dqix/world/items";
import { playerId, startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { importCard, scriptCard } from "@dqix/world/save";
import { churchFee, readInn } from "@dqix/world/services";
import { FieldPlayback } from "../../../client/src/game/field-playback.ts";
import { Memory } from "../../../client/src/render/memory.ts";
import { probe } from "../../../world/test/battle/probe.ts";
import { call, script } from "../../../world/test/kit/script.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { Browser } from "../../src/next/browser.ts";
import { FieldProjection, vitals } from "../../src/next/field.ts";
import { fieldAction } from "../../src/next/field-input.ts";
import { orders } from "../../src/next/fight.ts";
import { loadWorld, type World } from "../../src/next/load.ts";
import { menu as readMenu } from "../../src/next/menu.ts";
import { Sessions, snapshot } from "../../src/next/session.ts";
import { type RoomRules, Rooms, type SavedRoom } from "../../src/next/store.ts";
import type { Cave, Hunt, Training } from "./abbey.ts";
import { type FifthPhases, fifthJourney } from "./chapter-five.ts";
import {
  departureScene,
  type FifthReference,
  type FourthReference,
  fourthCommand,
  fourthLedger,
  type Spells,
} from "./chapter-four.ts";
import { portCommand, type SeventhRoute } from "./chapter-seven.ts";
import {
  type ColdBoot,
  type LandingInputs,
  type LandingPositions,
  partyJourney,
  type SixthRoute,
  throughAbbey,
  towerCommand,
  type WalkingRoute,
} from "./chapter-six.ts";
import {
  type ChapterInputs,
  type ChapterReference,
  chapterLedger,
  partyCommand,
  type Walk,
} from "./chapter-three.ts";
import { controls, mutationTests } from "./opening-faults.ts";
import { type Inputs, type Observed, observeOpening } from "./opening-proof.ts";
import {
  checkSeaRecords,
  throughCrossing,
  throughFour,
  throughPort,
  throughReturn,
  throughSeventh,
  throughSixth,
  throughThree,
  throughTwo,
  throughVictory,
} from "./sea.ts";
import type { VictoryOrders } from "./victory.ts";

function display(world: ReturnType<typeof loadWorld>, rooms: Rooms, hero: string) {
  const decoder = new Decoder(new ArtReader(world.places.rom));
  const playback = new FieldPlayback(world.places.rom);
  const memory = new Memory();
  const packets: Uint8Array[] = [];
  const browser = new Browser(
    world,
    new Sessions(rooms),
    { hero, token: "", language: 1 },
    (data) => {
      if (typeof data !== "string") packets.push(data);
    },
    () => {
      throw Error("unexpected disconnect");
    },
  );
  return (room: SavedRoom) => {
    browser.present(room, required(room.seats[0]));
    const update = decoder.decode(required(packets.shift()));
    const field = required(update.field);
    memory.now++;
    playback.prepare(update, memory);
    for (const { address, data, paint } of update.memory) memory.write(address, data, paint);
    return {
      stage: field.stage?.tick,
      main: memory.main.registers.halves[0x36],
      second: memory.second.registers.halves[0x36],
      hud: field.hud,
      map: field.map,
      contacts: !!field.facts.contacts,
      backdrop: field.facts.place.props.some((p) => p.group === 0 && p.entry === 46),
    };
  };
}

// Committed updates in the two original-input routes, counting actions too.
// Check both sides of each map redirect, even when the display skips a frame.
function handoffs(world: ReturnType<typeof loadWorld>, rooms: Rooms, hero: string, skip: boolean) {
  const live = display(world, rooms, hero);
  const queued = skip ? 7015 : 15302;
  const redirects = skip ? [] : [5308, 5891, 6564];
  return (row: number, room: SavedRoom) => {
    const start = redirects.find((i) => row >= i - 1 && row <= i + 2);
    const fading = !skip && row === 6576;
    if (start === undefined && row !== queued && !fading) return;
    const seen = live(room);
    expect(display(world, rooms, hero)(structuredClone(room)), `fresh display at ${row}`).toEqual(seen);
    if (row === queued || row === 6565) expect(seen.backdrop, `pre-stage scenery at ${row}`).toBeFalse();
    if (row === queued) {
      expect(seen.stage).toBeUndefined();
      expect(seen.hud).toBeTrue();
      return;
    }
    expect([seen.hud, seen.map, seen.contacts], `field controls at ${row}`).toEqual([false, false, false]);
    if (fading) {
      expect([seen.main, seen.second]).toEqual([0x4007, 0x8007]);
      expect(seen.backdrop).toBeTrue();
      return;
    }
    expect([seen.main, seen.second], `locked cut at ${row}`).toEqual([0x4010, 0x8010]);
    const offset = row - required(start);
    if (offset === -1) expect(seen.stage).toBeDefined();
    else if (offset === 2) expect(seen.stage).toBe(0);
    else expect(seen.stage).toBeUndefined();
  };
}

// Feed the outgoing event and its entire successor to one connected display.
// Reopen the committed room independently at each side of the cut.
function lockedTravel(world: World, rooms: Rooms, hero: string, reopen: () => SavedRoom) {
  const live = display(world, rooms, hero);
  const samples: (number | undefined)[] = [];
  let active = false,
    arrived = false;
  return {
    observe(room: SavedRoom, before: SavedRoom, tick: number) {
      const current = required(room.seats[0]),
        scene = current.trip?.scene;
      if (scene?.type === "event" && scene.id === 23189) active = true;
      if (!active) return;
      const seen = live(room);
      const incoming = scene?.type === "event" && scene.id === 23190;
      if (incoming) arrived = true;
      const back = arrived && scene?.type === "field" && !current.showing;
      if (!back && !(incoming && (seen.stage ?? -1) <= 1)) return;
      if (incoming && seen.stage === undefined) {
        // Synthetic single-screen variants of just the final outgoing tick.
        // Never feed these projections back into the continuous journey.
        for (const screen of ["main", "second"] as const) {
          const copy = structuredClone(before);
          const outgoing = required(copy.seats[0]?.showing?.stage?.display);
          delete outgoing[screen];
          world.room.field.advance(copy, tick);
          const one = display(world, rooms, hero)(copy);
          expect([one.main, one.second]).toEqual(screen === "main" ? [0, 0x8010] : [0x8010, 0]);
          expect([one.hud, one.map, one.contacts]).toEqual([false, false, false]);
        }
      }
      const fresh = reopen();
      expect(display(world, rooms, hero)(fresh)).toEqual(seen);
      expect([seen.main, seen.second]).toEqual(back ? [0, 0] : [0x8010, 0x8010]);
      expect([seen.hud, seen.map, seen.contacts]).toEqual([back, back, back]);
      samples.push(seen.stage);
      if (back) active = false;
    },
    finish() {
      expect(samples).toEqual([undefined, 0, 1, undefined]);
    },
  };
}

// Rejected probes run on independent copies. The journey itself sends
// only page replies and neutral ticks until the field really returns.
function checkLocked(
  db: Database,
  loaded: RoomRules,
  room: SavedRoom,
  account: string,
  hero: string,
  tick: number,
  choice: number,
) {
  const card = required(new Accounts(db).hero(account, hero)?.save ?? undefined);
  const base = { id: "probe", revision: room.revision, choice };
  const requests: RoomRequest[] = [
    { ...base, type: "field", action: { kind: "save" } },
    { ...base, type: "menu", action: { kind: "openMenu" } },
  ];
  for (const request of requests) {
    const copy = Database.deserialize(db.serialize());
    try {
      const branch = new Rooms(copy, loaded);
      expect(Bun.deepEquals(branch.open(hero), room)).toBeTrue();
      const result = required(branch.commit(room.revision, [{ hero, request }], tick));
      expect(required(result.replies.get(hero)).reason).toBe(
        request.type === "field" || fights.fightFor(room, hero) ? "choice" : "busy",
      );
      expect(required(result.room.seats[0]).menu).toBeFalsy();
      expect(new Accounts(copy).hero(account, hero)?.save).toEqual(card);
    } finally {
      copy.close();
    }
  }
}

type Move = Walk | { menu: MenuRequest["action"] } | { field: FieldAction } | "partner" | "recover";
type PartyMove =
  | Exclude<Move, string>
  | "stay"
  | "night"
  | "evac"
  | "check"
  | "depart"
  | "close"
  | "cure"
  | "herbs"
  | "pickup"
  | "save"
  | "revive"
  | "church"
  | "boss";
type FourthInputs = { moves: PartyMove[]; church: PartyMove[]; fleeMap: number; spells: Spells };
type PartyRoute = {
  third: { inputs: ChapterInputs; reference: ChapterReference };
  fourth: {
    inputs: FourthInputs;
    reference: FourthReference;
    phases: ChapterReference["transitions"];
  };
  fifth: { moves: (Walk | "save")[]; reference: FifthReference; phases: FifthPhases };
  sixth: SixthRoute;
  seventh: SeventhRoute;
  ninth: WalkingRoute;
  eighth: WalkingRoute;
  afterEight: WalkingRoute;
  abbey: WalkingRoute;
  landing: LandingInputs;
  port: WalkingRoute;
  home: WalkingRoute;
  four: WalkingRoute;
  three: WalkingRoute;
  victory: WalkingRoute;
  victoryOrders: Record<number, VictoryOrders>;
  two: WalkingRoute;
  twoOrders: Record<number, VictoryOrders>;
  sixthItem: WalkingRoute;
  sixthOrders: Record<number, VictoryOrders>;
  crossing: WalkingRoute;
  seventhItem: WalkingRoute;
  seventhOrders: Record<number, VictoryOrders>;
  seaOrders: Record<number, { defend: number; targets: number[] }>;
};
type Supplies = { herb: number; spell: number; bossRoom: number };
type Rewards = ReturnType<typeof fights.previewRewards>["result"];
type Outcome = Rewards["participants"][number] | "herb" | "weapon";
type Creation = ReturnType<typeof startGame>;
type Route = {
  skip: boolean;
  moves: Move[];
  expected: Observed;
  driver?: ReturnType<typeof observeOpening>;
  negative?: boolean;
  cuts?: ReturnType<typeof loadWorld>;
  continuation?: {
    world: World;
    projection: FieldProjection;
    chapters: Move[][];
    supplies: Supplies;
    party?: PartyRoute;
  };
};
function player(h: Hero) {
  return h.party(h.order.indexOf(0));
}

function checkIdentity(saved: Hero, original: Hero) {
  const active = player(saved),
    created = player(original);
  expect(active.nameGlyphs, "original player name").toEqual(created.nameGlyphs);
  expect(active.npcKind, "original player role").toBe(created.npcKind);
  expect(active.sex, "original player sex").toBe(created.sex);
  expect(saved.playerId, "original player ID").toEqual(original.playerId);
}
function checkRoster(saved: Hero, original: Hero) {
  checkIdentity(saved, original);
  expect(saved.standbyCount, "standby count").toBe(original.standbyCount);
  for (let i = 0; i < original.standbyCount; i++)
    expect(saved.standby(i).record, "standby member").toEqual(original.standby(i).record);
}

function play(
  loaded: RoomRules,
  initial: Creation,
  { skip, moves, expected, driver, negative = false, continuation, cuts }: Route,
) {
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db),
      account = accounts.provision(),
      hero = required(accounts.create(account.id)).id;
    let rooms = new Rooms(db, loaded),
      room = rooms.start(hero, initial),
      n = 0,
      tick = continuation?.party?.third?.inputs.start ?? Date.now(),
      refused = false,
      waits = 0;
    const seat = () => required(room.seats[0]),
      trip = () => required(seat().trip ?? undefined);
    const messages: [number, number][] = [],
      manual: [number, number][] = [];
    const answers: string[] = [];
    let machine = 0,
      walking = 0,
      talking = false,
      page = 0;
    const dialogue: Observed["dialogue"] = [];
    const timing = driver?.timing;
    let opening = true;
    let companion: Hero | undefined;
    function body(v = view()) {
      const p = v.seats.find((s) => s.hero === v.you);
      if (
        !p ||
        typeof v.controlled !== "boolean" ||
        ![p.map, p.x, p.y, p.z, p.yaw].every(Number.isInteger) ||
        typeof p.moving !== "boolean"
      )
        throw Error("public navigation");
      return { ...p, z: required(p.z), controlled: v.controlled };
    }
    function walk() {
      const p = body();
      const last = expected.positions[++walking];
      if (timing && last) expect([p.map, p.x, p.z], "public exit pose").toEqual(last);
      act();
    }
    function wait(frames: number) {
      for (let i = 0; i < frames; i++) act();
    }
    const view = () => snapshot(room, seat());
    let rewards: Rewards | undefined;
    const outcomes: Outcome[] = [];
    const bosses: Rewards["participants"][number][] = [];
    let ledger: ReturnType<typeof chapterLedger | typeof fourthLedger> | undefined;
    let fourth: FourthInputs | undefined;
    let departure: ReturnType<typeof departureScene> | undefined;
    let fifth: ReturnType<typeof fifthJourney> | undefined;
    let journey: ReturnType<typeof partyJourney> | undefined;
    const cold = new Map<Uint8Array, ColdBoot>();
    let victoryOrders: VictoryOrders | undefined;
    let priorCard: Uint8Array | undefined;
    let engaging = false;
    let guardAsked = false;
    let travel: ReturnType<typeof lockedTravel> | undefined;
    // Overnight stays restore MP. Spells cost MP only when executed.
    let expectedMp = player(initial.hero).stat("mp");
    // Two early arrival scripts heal the party on the same commit as
    // the transfer. Take caps from before the trip, even after a level up.
    const arrivals = [
      { from: 4104, to: 1100, event: 22590, progress: 5 },
      { from: 1100, to: 1102, event: 2600, progress: 11 },
    ];
    let attackPrice: number | undefined;
    let spellPrice: number | undefined;
    function save() {
      const { map, x, y, z, yaw } = body();
      const live = Hero.read(seat().slot);
      if (priorCard) {
        // At first control the exact room has the win, while the last
        // portable save is still the approach. Reopen before saving it.
        reload(true);
        expect(accounts.hero(account.id, hero)?.save).toEqual(priorCard);
        expect(live.storyIndex).toBe(3);
        expect(live.story.progress).toBe(84);
        priorCard = undefined;
      }
      field({ kind: "save" });
      const card = required(accounts.hero(account.id, hero)?.save ?? undefined);
      const saved = required(importCard(card).quick ?? undefined);
      if (ledger) checkIdentity(saved, initial.hero);
      else checkRoster(saved, initial.hero);
      expect(saved.map, "save map").toBe(map);
      expect(saved.position, "save position").toEqual({ x, y: required(y), z, facing: required(yaw) });
      expect(saved.storyIndex, "saved story index").toBe(live.storyIndex);
      expect(player(live).stat("mp"), "field MP").toBe(expectedMp);
      expect(player(saved).stat("mp"), "saved MP").toBe(expectedMp);
      return card;
    }
    function reload(checkpoint = false) {
      waits++;
      if (!timing && !checkpoint) return;
      rooms = new Rooms(db, loaded);
      const reopened = required(driver ? driver.replay(() => rooms.open(hero)) : rooms.open(hero));
      expect(Bun.deepEquals(reopened, room), `cold room at action ${n}`).toBeTrue();
      room = reopened;
    }
    const inspect = cuts && handoffs(cuts, rooms, hero, skip);
    let row = 0;
    function act(action?: RoomRequest) {
      if (!action) tick += 33;
      driver?.at(tick);
      const result = required(rooms.commit(room.revision, action ? [{ hero, request: action }] : [], tick));
      const next = required(result.room.seats[0]);
      const recovery = arrivals[0];
      if (recovery && seat().map === recovery.from && next.map === recovery.to) {
        const before = Hero.read(seat().slot);
        const after = Hero.read(next.slot);
        expect(next.trip?.scene).toMatchObject({ type: "event", id: recovery.event });
        expect(after.story.progress).toBe(recovery.progress);
        expect(after.order).toEqual(before.order);
        expect(player(before).stat("mp")).toBe(expectedMp);
        expectedMp = player(before).stat("maxMp");
        for (const i of before.order.keys()) {
          expect(after.party(i).stat("hp")).toBe(before.party(i).stat("maxHp"));
          expect(after.party(i).stat("mp")).toBe(before.party(i).stat("maxMp"));
        }
        arrivals.shift();
      }
      if (
        journey?.recovery &&
        trip().scene.type === "event" &&
        next.trip?.scene.type === "field" &&
        Hero.read(next.slot).story.progress === 77
      )
        expectedMp = player(Hero.read(seat().slot)).stat("maxMp");
      if (!opening && !ledger && next.trip?.scene.type === "field" && !fights.fightFor(result.room, hero))
        expect(player(Hero.read(next.slot)).stat("mp"), "field MP between battles").toBe(expectedMp);
      travel?.observe(result.room, room, tick);
      room = result.room;
      inspect?.(++row, room);
      if (journey) {
        if (journey.observe(seat(), body().controlled, !!fights.fightFor(room, hero), tick)) {
          reload(true);
          if (
            trip().scene.type !== "field" ||
            (journey.changes?.hunting && view().fight) ||
            (journey.crossing && !body().controlled && !(journey.returning && seat().menu))
          )
            checkLocked(db, loaded, room, account.id, hero, tick, view().choice ?? 0);
        }
      } else if (!fifth) ledger?.observe(seat().slot, seat().map, seat().trip);
      if ((departure ?? fifth)?.observe(seat(), body().controlled)) {
        reload(true);
        if (!body().controlled) checkLocked(db, loaded, room, account.id, hero, tick, view().choice ?? 0);
      }
      if (action) expect(required(result.replies.get(hero)).reason, "public reply").toBeUndefined();
    }
    function request() {
      return { id: String(++n), revision: room.revision };
    }
    function field(action: FieldAction) {
      const input: RoomRequest = {
        ...request(),
        type: "field",
        action: required(fieldAction(action)),
        choice: view().choice ?? 0,
      };
      act(input);
      if (journey?.crossing) retry(input);
      return input;
    }
    function menu(action: MenuRequest["action"]) {
      const input: RoomRequest = { ...request(), type: "menu", action, choice: view().choice ?? 0 };
      act(input);
      if ((action.kind === "buy" && journey?.changes) || journey?.crossing) retry(input);
    }
    function retry(request: RoomRequest) {
      const original = required(rooms.receipt(hero, request.id));
      const retry = required(rooms.commit(room.revision, [{ hero, request }], tick));
      expect(required(retry.replies.get(hero))).toEqual(original);
      expect(retry.events).toHaveLength(0);
      expect(Bun.deepEquals(retry.room, room)).toBeTrue();
    }
    function declineOffer(choice: "decline" | "no" = "decline") {
      const copy = Database.deserialize(db.serialize());
      try {
        const branch = new Rooms(copy, loaded);
        let other = required(branch.open(hero));
        const before = seat().slot;
        const prompt = view().prompt;
        const immediate = prompt?.kind === "dialogue" && prompt.npc === 230 && prompt.key === 193;
        for (let i = 0; i < 20; i++) {
          const s = required(other.seats[0]);
          const current = snapshot(other, s);
          // All party, inventory, story, flag, quest and date bytes.
          expect(s.slot.subarray(0x88, 0x3444)).toEqual(before.subarray(0x88, 0x3444));
          if (immediate && i === 1) expect(current.controlled).toBeTrue();
          if (current.controlled) {
            expect(Bun.deepEquals(new Rooms(copy, loaded).open(hero), other)).toBeTrue();
            return;
          }
          expect(current.prompt?.kind).toBe("dialogue");
          const request: RoomRequest = {
            type: "field",
            id: `decline-${i}`,
            revision: other.revision,
            choice: current.choice ?? 0,
            action: { kind: "reply", choice: i ? "continue" : choice },
          };
          const result = required(branch.commit(other.revision, [{ hero, request }], tick));
          expect(required(result.replies.get(hero)).reason).toBeUndefined();
          other = result.room;
        }
        throw Error("Declined offer did not return to the field");
      } finally {
        copy.close();
      }
    }
    // Repeat the kill without the required protection, move or tension.
    // The same member must still land the finishing blow and earn the gold.
    function withoutCredit(
      copy: Uint8Array,
      requests: FightRequest[],
      hunt: Hunt,
      training: Training,
      gold: number,
    ) {
      const other = Database.deserialize(copy);
      try {
        const branch = new Rooms(other, loaded);
        let replay = required(branch.open(hero));
        const read = () => Hero.read(required(replay.seats[0]).slot);
        const before = read();
        const first = required(requests[0]);
        if (first.type !== "submitTurn") throw Error("Missing turn");
        const slime = required(replay.seats[0]).map === 20001;
        const ordinary = before.questState[14] === 0;
        const commands = first.commands.map((c): Command => {
          if (!slime) return c.member === 1 ? { kind: "defend", member: 1 } : c;
          if (c.member !== 3) return c;
          const target = required(snapshot(replay, required(replay.seats[0])).fight?.enemies[0]);
          return ordinary
            ? { kind: "attack", member: 3, target }
            : { kind: "ability", member: 3, id: training.slash, target };
        });
        let paid = false;
        for (const turn of [{ ...first, commands }, ...requests.slice(1)]) {
          const prompt = required(snapshot(replay, required(replay.seats[0])).fight).prompt;
          const request = { ...turn, prompt, revision: replay.revision };
          if (request.type === "reward") {
            const kills = required(fights.fightFor(replay, hero)).battle.round.kills;
            expect(kills).toHaveLength(1);
            if (slime) {
              const k = required(kills[0]);
              expect([k.monster, k.attacker, k.action, k.attackerStanceAndTension >>> 4]).toEqual([
                training.slime,
                3,
                ordinary ? 1 : training.slash,
                ordinary ? 4 : 3,
              ]);
            } else
              expect(kills[0]).toMatchObject({
                monster: hunt.monster,
                attacker: 1,
                action: hunt.slash,
                attackerStatus: 0,
              });
            paid = true;
          }
          const result = required(branch.commit(replay.revision, [{ hero, request }], tick));
          expect(required(result.replies.get(hero)).reason).toBeUndefined();
          replay = result.room;
        }
        const after = read();
        expect(paid).toBeTrue();
        expect(after.gold).toBe(gold);
        expect(after.questState).toEqual(before.questState);
        expect(after.acceptedQuests.bytes).toEqual(before.acceptedQuests.bytes);
        expect(after.questRecords).toEqual(before.questRecords);
        if (!slime) expect(after.party(3).stat("mp")).toBe(before.party(3).stat("mp"));
      } finally {
        other.close();
      }
    }
    function settle() {
      let control: { copy: Uint8Array; turns: FightRequest[] } | undefined;
      let offer: RoomRequest | undefined;
      for (let i = 0; i < 20000; i++) {
        const current = view();
        const { fight: v, prompt, skip: stage } = current;
        const stageView = seat().showing?.stage;
        if (stageView?.caption && stageView.tick === stageView.caption.start && prompt?.kind === "event") {
          expect(prompt.message, "narration must not ask for a reply").toBeUndefined();
          messages.push([prompt.id, stageView.caption.message]);
        }
        if (prompt?.kind !== "dialogue") talking = false;
        if (!opening && prompt?.kind === "service" && (ledger || prompt.name === "shop")) return;
        if (
          ledger &&
          prompt?.kind === "dialogue" &&
          prompt.npc === 11 &&
          prompt.key === 192 &&
          prompt.prompt === "yesNo"
        )
          guardAsked = true;
        if (v) {
          reload();
          const base = { ...request(), prompt: v.prompt };
          let action: FightRequest;
          if (v.phase === "recap") action = { ...base, type: "recap" };
          else if (v.phase === "rewards") {
            const fight = required(fights.fightFor(room, hero));
            const result = fights.previewRewards(
              room,
              required(loaded.field.combat ?? undefined),
              fight,
            ).result;
            const reward = required(result.participants[0]);
            if (journey?.win) {
              journey.win.preview(fight.battle, result);
              if (v.skillMember !== undefined) {
                const spend = required(victoryOrders?.skills.find((s) => s.member === v.skillMember));
                journey.win.spend(spend, v.skillMember);
                const input = { ...base, type: "reward" as const, action: spend };
                act(input);
                reload(true);
                retry(input);
                continue;
              }
            }
            if (
              journey?.changes &&
              Hero.read(seat().slot).questStage(25) === 3 &&
              v.skillMember !== undefined
            ) {
              // Allocations are pending until the final confirmation. No
              // award (including the drop) should be visible before then.
              const spend = journey.changes.spend(reward.hero, v.skillMember);
              const input = { ...base, type: "reward" as const, action: spend };
              act(input);
              retry(input);
              continue;
            }
            if (opening) rewards = result;
            else if (journey) journey.award(reward, body(current).map, fight.battle);
            else if (ledger)
              ledger.award(reward, body(current).map, fight.battle.round.experience, Hero.read(seat().slot));
            else if (body(current).map === continuation?.supplies.bossRoom) bosses.push(reward);
            else outcomes.push(reward);
            driver?.settle(fight.battle, result);
            action = { ...base, type: "reward", action: { kind: "defer" } };
          } else if (journey?.win) {
            const panel = orders(required(continuation).world, room, seat(), 1, room.revision);
            const commands = required(victoryOrders?.turns[v.round]);
            journey.win.command(required(panel.prompt ?? undefined), commands);
            action = { ...base, type: "submitTurn", commands };
          } else if (journey?.sea) {
            const party = required(continuation?.party);
            const plan = party.seaOrders[party.third.inputs.seed];
            const target = plan?.targets.find((id) => v.enemies.includes(id)) ?? required(v.enemies[0]);
            action = {
              ...base,
              type: "submitTurn",
              commands: v.members.map(
                (member): Command =>
                  member === plan?.defend ? { kind: "defend", member } : { kind: "attack", target, member },
              ),
            };
          } else if (journey?.changes?.hunting) {
            const panel = orders(required(continuation).world, room, seat(), 1, room.revision);
            const { hunt } = journey.changes;
            const prompt = required(panel.prompt ?? undefined);
            const h = Hero.read(seat().slot);
            const battle = required(fights.fightFor(room, hero)).battle;
            if (body(current).map === journey.changes.boss.map) {
              action = {
                ...base,
                type: "submitTurn",
                commands: journey.changes.bossTurn(prompt, v.members, v.round, battle),
              };
            } else if (h.questStage(27) === 3) {
              const turn = journey.changes.trainingTurn(
                prompt,
                battle,
                v.members,
                v.round,
                body(current).map,
              );
              action = turn ? { ...base, ...turn } : { ...base, type: "flee" };
              if (body(current).map === 20001 && turn?.type === "submitTurn") {
                const charge = required(battle.round.actors[h.order.indexOf(3)]).tension;
                if (charge === (h.questState[14] === 0 ? 4 : 3))
                  control = { copy: db.serialize(), turns: [] };
              }
            } else {
              const commands = journey.changes.commands(prompt, v.members, v.round);
              action = commands ? { ...base, type: "submitTurn", commands } : { ...base, type: "flee" };
              if (commands?.some((c) => c.kind === "ability" && c.id === hunt.ward)) {
                control = { copy: db.serialize(), turns: [] };
              }
            }
          } else if (
            journey?.detour ||
            (!journey && fourth && body(current).map === fourth.fleeMap && !engaging)
          ) {
            action = { ...base, type: "flee" };
          } else {
            const panel =
              !opening && continuation
                ? orders(continuation.world, room, seat(), 1, room.revision)
                : undefined;
            action = {
              ...base,
              type: "submitTurn",
              commands: v.members.map((member): Command => {
                if (panel && continuation) {
                  const { bossRoom, spell, herb } = continuation.supplies;
                  if (ledger) {
                    const {
                      third: { inputs, reference },
                      sixth: route,
                      seventh,
                    } = required(continuation.party);
                    if (member === 0)
                      spellPrice = panel.prompt?.members
                        .find((m) => m.id === member)
                        ?.spells.find((s) => s.id === spell)?.mp;
                    const enemy = required(v.enemies[0]);
                    const choices = { herb, spell, attack: inputs.attack };
                    if (journey && fourth && engaging) {
                      if (member === 0)
                        attackPrice = panel.prompt?.members
                          .find((m) => m.id === member)
                          ?.spells.find((s) => s.id === fourth?.spells.strong)?.mp;
                      if (journey.port)
                        return portCommand(
                          panel,
                          member,
                          enemy,
                          choices,
                          v.round,
                          fourth.spells,
                          required(seventh.inputs.strategies[inputs.seed]),
                        );
                      return towerCommand(
                        panel,
                        member,
                        enemy,
                        choices,
                        v.round,
                        fourth.spells,
                        required(route.inputs.strategies[inputs.seed]),
                      );
                    }
                    if (fourth)
                      return fourthCommand(panel, member, enemy, engaging, choices, v.round, fourth.spells);
                    return partyCommand(
                      panel,
                      member,
                      enemy,
                      reference.bosses.some((b) => b.map === body(current).map),
                      choices,
                    );
                  }
                  const m = required(panel.panels.members[0]),
                    choices = required(panel.prompt?.members[0]);
                  const heal = choices.spells.find((s) => s.id === spell && !s.disabled);
                  spellPrice = heal?.mp;
                  const threshold =
                    body().map === bossRoom ? 16 : m.hpMax * Math.min(0.66, 0.32 + 0.12 * v.enemies.length);
                  if (m.hp <= threshold) {
                    if (heal) return { kind: "spell", id: spell, member, target: member };
                    const item = choices.items.find((i) => i.id === herb && !i.disabled);
                    if (item) return { kind: "item", id: herb, slot: item.slot, member, target: member };
                  }
                }
                return { kind: "attack", target: required(v.enemies[0]), member };
              }),
            };
          }
          if (!opening && v.phase === "recap") {
            expect(v.outcome, `chapter battle at ${body(current).map}`).not.toBe("defeat");
            const b = required(fights.fightFor(room, hero)).battle;
            journey?.changes?.recap(b);
            // A successful escape has no new turn. Its recap can still
            // contain the actions from the preceding failed attempt.
            if (v.outcome === "escaped") {
              expect(required(b.round.actors[0]).mp, "escape MP").toBe(expectedMp);
              journey?.escape(b, body(current).map);
              act(action);
              continue;
            }
            // Only executed spells cost MP. A target result can change the
            // balance before a cast (drain) or after it (recovery).
            let mp = expectedMp;
            expect(required(b.before?.[0]).mp, "starting MP").toBe(mp);
            if (journey?.win) mp = journey.win.recap(b);
            else
              for (const event of b.events) {
                for (const a of event.actors) {
                  if (a.id !== 0) continue;
                  if (journey && event.action === fourth?.spells.strong) {
                    mp -= required(attackPrice);
                    expect(a.mp, "executed attack spell cost").toBe(mp);
                  }
                  if (event.action === continuation?.supplies.spell) {
                    mp -= required(spellPrice);
                    expect(a.mp, "executed spell cost").toBe(mp);
                  }
                  for (const r of [...a.results, ...a.extra]) mp = r.mp;
                }
                for (const t of event.targets)
                  if (t.recipient === 0) for (const r of [...t.results, ...t.extra, ...t.counter]) mp = r.mp;
              }
            expect(required(b.round.actors[0]).mp, "turn MP").toBe(mp);
            expectedMp = mp;
            // Count the executed item command, not the turn it was selected.
            if (journey) {
              for (const action of v.actions)
                if (action.action === 255) for (const id of action.actors) journey.consume(id);
            } else if (v.actions.some((a) => a.action === 255 && a.actors.includes(0))) {
              if (ledger) ledger.consume();
              else outcomes.push("herb");
            }
          }
          control?.turns.push(action);
          const before = seat();
          act(action);
          if (journey?.sea || journey?.win) {
            reload(true);
            retry(action);
          }
          if (!opening && v.phase === "rewards") {
            if (journey?.changes?.hunting) {
              retry(action);
              const after = Hero.read(seat().slot);
              const prior = Hero.read(before.slot);
              if (
                after.questState[30] !== prior.questState[30] ||
                after.questState[14] !== prior.questState[14]
              ) {
                const { copy, turns } = required(control);
                const { hunt, training } = journey.changes;
                // At tension three, strike now instead of charging again.
                const branch =
                  after.questState[14] !== prior.questState[14]
                    ? [required(turns[0]), ...turns.slice(-2)]
                    : turns;
                withoutCredit(copy, branch, hunt, training, after.gold);
              }
            }
            if (!journey && ledger && "checkParty" in ledger) ledger.checkParty(Hero.read(seat().slot));
            expect(player(Hero.read(seat().slot)).stat("mp"), "settled MP").toBe(expectedMp);
          }
          if (!fights.fightFor(room, hero)) driver?.landed(trip());
          continue;
        }
        if (body(current).controlled) return;
        if (journey?.crossing && prompt?.kind === "shore") return;
        if (stage && skip && !departure && !fifth && !journey) {
          reload();
          driver?.skip(true);
          field({ kind: "skip", stage });
          driver?.skip(false);
          continue;
        }
        if (
          ((prompt?.kind === "event" && prompt.message !== undefined) || prompt?.kind === "dialogue") &&
          prompt.prompt !== "time"
        ) {
          if (opening && prompt.kind === "dialogue") {
            if (!talking) {
              talking = true;
              page = 0;
              dialogue.push([body(current).map, prompt.npc, prompt.key, prompt.start]);
            }
            const original = required(expected.dialogue[dialogue.length - 1]);
            expect([body(current).map, prompt.npc, prompt.key], "dialogue identity").toEqual(
              original.slice(0, 3),
            );
            if (timing) {
              wait(timing.dialogue[dialogue.length - 1]?.[page++] ?? 0);
              const speaker = required(trip().people.find((p) => p.npc === prompt.npc)).actor;
              expect([speaker.yaw, speaker.facing], "speaker faces reader").toEqual(
                required(expected.facing[dialogue.length - 1]),
              );
            }
          } else if (timing && prompt.kind === "event") {
            manual.push([prompt.id, required(prompt.message)]);
            wait(timing.replies[`${prompt.id}/${prompt.message}`] ?? 0);
          }
          reload();
          if (prompt.kind === "dialogue" && prompt.prompt === "accept") {
            declineOffer();
            const scene = trip().scene;
            if (scene.type !== "dialogue" || scene.quest === null) throw Error("Missing quest offer");
            required(journey?.changes).accept(scene.quest, tick);
            offer = field({ kind: "reply", choice: "accept" });
            continue;
          }
          if ((journey?.three || journey?.lodging) && prompt.kind === "dialogue" && prompt.prompt === "yesNo")
            declineOffer("no");
          const no =
            prompt.prompt === "yesNo" &&
            ((prompt.kind === "event" && negative) || (body(current).map === 4105 && !refused));
          const choice = prompt.prompt === "yesNo" ? (no ? "no" : "yes") : "continue";
          if (no && prompt.kind === "dialogue") refused = true;
          if (choice !== "continue") answers.push(choice);
          if (prompt.kind === "event") messages.push([prompt.id, required(prompt.message)]);
          const reply = field({ kind: "reply", choice });
          if (journey?.three && prompt.kind === "dialogue" && prompt.npc === 230 && choice === "yes")
            expect(trip().scene).toMatchObject({ type: "event", id: 0x2c2e });
          if (offer && body().controlled) {
            // Retry both the dated answer and the closing trigger after a
            // reopen. Neither may change the room or award a second slot.
            for (const request of [offer, reply]) retry(request);
          } else if (journey?.changes?.hunting && prompt.kind === "dialogue" && body().controlled) {
            retry(reply);
          }
          continue;
        }
        const state = timing && seat().showing?.state;
        if (
          state &&
          (state.jingleTicks === 80 ||
            state.closing === 3 ||
            (stageView?.caption && stageView.tick === stageView.caption.start + 2) ||
            state.loadRemaining === 2 ||
            (state.tick > 0 && state.tick % 180 === 0))
        ) {
          reload();
          machine++;
        }
        act();
      }
      throw Error("Story stalled");
    }
    settle();
    function follow(route: Move[]) {
      for (const move of route) {
        if (move === "partner") {
          companion = Hero.read(seat().slot);
          continue;
        }
        if (move === "recover") {
          const { herb } = required(continuation).supplies;
          const m = required(vitals(Hero.read(seat().slot))[0]);
          const index = required(view().inventory.held[0]).indexOf(herb);
          if (index >= 0 && m.hp < m.hpMax * 0.54) {
            menu({ kind: "openMenu" });
            menu({ kind: "use", from: { member: 0, index, item: herb }, target: 0 });
            outcomes.push("herb");
            menu({ kind: "closeMenu" });
          }
          continue;
        }
        if ("menu" in move) {
          if (move.menu.kind === "buy" && ledger && "purchase" in ledger) {
            const before = Hero.read(seat().slot);
            const { item, equip } = move.menu;
            const stock = required(readMenu(required(continuation).world, before, seat()).shop).stock;
            const { price } = required(stock.find((s) => s.item === item));
            ledger.purchase(item, required(equip?.[0]), price);
            menu(move.menu);
            expect(Hero.read(seat().slot).gold).toBe(before.gold - price);
            continue;
          }
          menu(move.menu);
          if (move.menu.kind === "equip" && move.menu.slot === "weapon") outcomes.push("weapon");
          if (move.menu.kind === "leaveShop") settle();
          continue;
        }
        if ("field" in move) {
          field(move.field);
          if (move.field.kind !== "allocate") settle();
          continue;
        }
        if ("until" in move) {
          // Recheck the public position after each packet. A random fight
          // can interrupt a walk before all of its strides have been used.
          const { map } = body();
          for (let n = 0; body().map === map; n++) {
            const delta = (move.until - body()[move.axis]) / move.stride;
            if (delta < 430 / Math.abs(move.stride)) break;
            if (n >= 200) throw Error(`Stuck on map ${map}`);
            follow([[move.button, Math.min(10, Math.max(1, Math.round(delta)))]]);
          }
          continue;
        }
        const [button, duration] = move;
        if (duration === "talk") {
          const { projection } = required(continuation);
          for (let i = 0; ; i++) {
            if (i >= 1800) throw Error("No public talk prompt");
            if (projection.project(Hero.read(seat().slot), trip(), 0, body().controlled).prompt?.kind === 0)
              break;
            act();
          }
        }
        if (button === 1 || duration === "talk") {
          field({ kind: "examine" });
          walk();
        } else {
          // Line up with the centre of each staircase using the live pose.
          const { map, x, z } = body();
          function walking() {
            const p = body();
            return p.controlled && (opening || p.map === map);
          }
          let left =
            duration === "center"
              ? Math.round(Math.abs(x) / 780)
              : duration === "south"
                ? Math.round((87900 - z) / 780) + 4
                : duration;
          while (left > 0 && walking()) {
            const steps = Math.min(10, left);
            if (button)
              act({ ...request(), type: "walk", direction: (buttonYaw(button) + 25736) % 25736, steps });
            for (let i = 0; i < steps && walking(); i++) {
              walk();
              left--;
            }
            // An encounter interrupts a stride. Resume the remaining steps after escaping.
            if (journey?.detour && view().fight) settle();
          }
        }
        settle();
      }
    }
    follow(moves);
    expect(refused).toBeTrue();
    expect(dialogue, "first dialogue pages").toEqual(expected.dialogue);
    if (timing) {
      expect(walking, "walking control updates").toBe(required(expected.transfers.at(-1))[2]);
      act({ ...request(), type: "menu", action: { kind: "openMenu" }, choice: view().choice ?? 0 });
      wait(timing.menu);
      reload();
      act({ ...request(), type: "menu", action: { kind: "closeMenu" }, choice: view().choice ?? 0 });
    } else reload();
    expect(body().map, "live return map").toBe(required(expected.transfers.at(-1))[0]);
    driver?.save(seat());
    const card = save();
    expect(body().map, "live return map after save").toBe(required(expected.transfers.at(-1))[0]);
    expect(answers).toEqual([negative ? "no" : "yes", "yes", "no", "yes"]);
    const chapters: Uint8Array[] = [];
    if (continuation) {
      opening = false;
      reload(true);
      for (const route of continuation.chapters) {
        follow(route);
        const saved = save();
        const end = required(importCard(saved).quick ?? undefined);
        expect(body().map, "live chapter map").toBe(end.map);
        reload(true);
        chapters.push(saved);
      }
      expect(arrivals).toHaveLength(0);
      if (continuation.party) {
        const {
          third: { inputs, reference },
          fourth: route,
          fifth: five,
          sixth: six,
          seventh: seven,
          ninth: nine,
          eighth: eight,
        } = continuation.party;
        const { herb, spell } = continuation.supplies;
        const live = () => Hero.read(seat().slot);
        ledger = chapterLedger(continuation.world, live(), herb, reference);
        travel = lockedTravel(continuation.world, rooms, hero, () =>
          required(new Rooms(db, loaded).open(hero)),
        );
        const { hunt, training, cave } = required(continuation.party.abbey.reference.changes);
        const evacuate = (member: number) => {
          const action = inputs.evac;
          const offer = prepareUse(
            live(),
            continuation.world.actions,
            { kind: "cast", member, action },
            [84],
          );
          if (typeof offer === "string") throw Error(offer);
          menu({ kind: "openMenu" });
          journey?.evacuate(offer.cost, member);
          menu({ kind: "nativeSpell", member, action });
          settle();
          if (!member) expectedMp -= offer.cost;
          expect(player(live()).stat("mp")).toBe(expectedMp);
        };
        const { landing } = continuation.party;
        const moves = [
          ...inputs.moves,
          "fourth" as const,
          ...route.inputs.moves,
          "fifth" as const,
          ...five.moves,
          "sixth" as const,
          ...six.inputs.moves,
          "seventh" as const,
          ...seven.inputs.moves,
          "ninth" as const,
          ...nine.moves,
          "eighth" as const,
          ...eight.moves,
          "afterEight" as const,
          ...continuation.party.afterEight.moves,
          "abbey" as const,
          ...continuation.party.abbey.moves,
          ...required(hunt.routes[inputs.seed]),
          ...hunt.back,
          ...required(training.routes[inputs.seed]),
          ...required(cave.routes[inputs.seed]),
          "antidotes" as const,
          ...landing.moves,
          "port" as const,
          ...continuation.party.port.moves,
          "home" as const,
          ...continuation.party.home.moves,
          "four" as const,
          ...continuation.party.four.moves,
          "three" as const,
          ...continuation.party.three.moves,
          "victory" as const,
          ...continuation.party.victory.moves,
          "two" as const,
          ...continuation.party.two.moves,
          "sixthItem" as const,
          ...continuation.party.sixthItem.moves,
          "crossing" as const,
          ...continuation.party.crossing.moves,
          "seventhItem" as const,
          ...continuation.party.seventhItem.moves,
        ];
        while (moves.length) {
          const move = required(moves.shift());
          if (typeof move !== "string") {
            if ("walks" in move) {
              follow(required(move.walks[inputs.seed]));
            } else if ("tactic" in move) {
              required(journey?.changes).choose(move.tactic);
            } else if ("defend" in move) {
              required(journey?.changes).defend(move.defend);
            } else if ("evacuate" in move) {
              evacuate(move.evacuate);
            } else if ("prepare" in move) {
              const j = required(journey);
              menu({ kind: "openMenu" });
              for (const action of move.prepare) {
                if (action.kind === "use" || action.kind === "cast") j.restore(trip(), action);
                else if (j.gear && action.kind === "equip") j.gear.equip(action.member, action.item);
                else required(j.changes).prepare(action);
                menu(action);
              }
              menu({ kind: "closeMenu" });
            } else if ("job" in move) {
              const changes = required(journey?.changes);
              expect(view().prompt).toMatchObject({ kind: "service", name: "abbey", busy: false });
              field({ kind: "change", ...move });
              // The outfit changes on update 71, the gauges on 187.
              wait(70);
              changes.change(move.member, move.job);
              act();
              reload(true);
              expect(view().prompt).toMatchObject({ kind: "service", name: "abbey", busy: true });
              checkLocked(db, loaded, room, account.id, hero, tick, view().choice ?? 0);
              wait(115);
              const mp = changes.refill(move.member);
              act();
              reload(true);
              expect(view().prompt).toMatchObject({ kind: "service", name: "abbey", busy: false });
              if (move.member === 0) expectedMp = mp;
            } else if ("sell" in move) {
              required(journey).sell(body().map, move.sell.item, move.count);
              menu({ kind: "sell", from: move.sell, count: move.count });
            } else if ("buy" in move) {
              const stock = required(readMenu(continuation.world, live(), seat()).shop).stock;
              const { price } = required(stock.find((s) => s.item === move.buy));
              const recipient = move.recipient ?? "bag";
              required(journey).buy(body().map, move.buy, move.count, price, recipient);
              menu({ kind: "buy", item: move.buy, count: move.count, recipient, equip: [] });
            } else if ("kind" in move) {
              menu({ kind: "openMenu" });
              required(journey?.port).equip(move.member, move.item);
              menu(move);
              menu({ kind: "closeMenu" });
            } else if ("assign" in move) {
              menu({ kind: "openMenu" });
              for (const [slot, trick] of move.assign) {
                required(journey).assign(slot, trick);
                menu({ kind: "assignTrick", slot, trick });
              }
              menu({ kind: "closeMenu" });
            } else if ("gesture" in move) {
              field({ kind: "gesture", slot: null });
              wait(4);
              field({ kind: "gesture", slot: move.gesture });
              required(journey).gesture();
              act();
              settle();
            } else if ("agility" in move) {
              menu({ kind: "openMenu" });
              required(journey?.home).agility(move.agility);
              menu({ kind: "use", from: { member: "bag", item: move.agility }, target: 0 });
              menu({ kind: "closeMenu" });
            } else if ("escapeItem" in move) {
              menu({ kind: "openMenu" });
              required(journey).escapeItem(move.escapeItem);
              menu({ kind: "nativeItem", from: { member: "bag", item: move.escapeItem } });
              act();
              settle();
            } else if ("zoom" in move) {
              menu({ kind: "openMenu" });
              menu({ kind: "nativeSpell", member: 0, action: six.inputs.zoom });
              expect(view().prompt?.kind).toBe("zoom");
              field({ kind: "zoom", id: move.zoom });
              if ("atControl" in move && move.atControl) {
                // Stop at first control. Exact recovery has already switched
                // records, but the portable card still belongs to the village.
                settle();
                reload(true);
                expect(body().controlled).toBeTrue();
                expect(accounts.hero(account.id, hero)?.save).toEqual(required(chapters.at(-1)));
              } else {
                wait(5);
                settle();
              }
            } else follow([move]);
            continue;
          }
          switch (move) {
            case "fourth":
              ledger.finish();
              required(travel).finish();
              travel = undefined;
              fourth = route.inputs;
              ledger = fourthLedger(continuation.world, live(), herb, route.reference, five.reference);
              break;
            case "fifth":
              ledger.finish();
              if (!("checkParty" in ledger)) throw Error("Missing fourth chapter");
              fifth = fifthJourney(live(), five.reference, five.phases, ledger.checkParty);
              fifth.observe(seat(), body().controlled);
              break;
            case "leave":
              menu({ kind: "leaveShop" });
              settle();
              break;
            case "seventh":
            case "ninth":
            case "eighth":
            case "afterEight":
            case "port":
            case "home":
            case "three":
            case "victory":
            case "sixthItem":
            case "crossing":
            case "seventhItem":
            case "two":
            case "four":
            case "abbey":
              required(journey).finish();
              if (move === "victory") {
                expect(chapters).toHaveLength(229);
                victoryOrders = required(continuation.party.victoryOrders[inputs.seed]);
                priorCard = required(chapters.at(-1));
              } else if (move === "two") {
                expect(chapters).toHaveLength(237);
                victoryOrders = required(continuation.party.twoOrders[inputs.seed]);
              } else if (move === "sixthItem") {
                expect(chapters).toHaveLength(247);
                victoryOrders = required(continuation.party.sixthOrders[inputs.seed]);
              } else if (move === "crossing") {
                expect(chapters).toHaveLength(257);
              } else if (move === "seventhItem") {
                expect(chapters).toHaveLength(267);
                victoryOrders = required(continuation.party.seventhOrders[inputs.seed]);
              }
              journey = partyJourney(continuation.world, live(), continuation.party[move], herb);
              journey.observe(seat(), body().controlled, false);
              if (move === "victory") wait(required(victoryOrders).wait);
              break;
            case "sixth":
              required(fifth).finish();
              fifth = undefined;
              journey = partyJourney(continuation.world, live(), six, herb);
              journey.observe(seat(), body().controlled, false);
              break;
            case "approach":
              wait(required(victoryOrders).wait);
              break;
            case "wait":
              wait(required(six.inputs.strategies[inputs.seed]).wait);
              break;
            case "heal":
              menu({ kind: "openMenu" });
              for (const target of live().order) {
                for (let i = 0; i < 3; i++) {
                  const h = live(),
                    m = h.party(h.order.indexOf(target));
                  if (m.stat("maxHp") - m.stat("hp") < 4) break;
                  const cast = { kind: "cast", member: 2, action: spell, target } as const;
                  required(journey).restore(trip(), cast);
                  menu(cast);
                }
              }
              menu({ kind: "closeMenu" });
              break;
            case "water": {
              menu({ kind: "openMenu" });
              const item = six.inputs.water;
              const index = required(view().inventory.held[0]).indexOf(item);
              expect(index).toBeGreaterThanOrEqual(0);
              const use = { kind: "use", from: { member: 0, index, item }, target: 0 } as const;
              required(journey).restore(trip(), use);
              menu(use);
              expectedMp = player(live()).stat("mp");
              menu({ kind: "closeMenu" });
              break;
            }
            case "church":
              if (vitals(live()).some((m) => !m.hp)) moves.unshift(...route.inputs.church);
              break;
            case "revive":
              expect(view().prompt).toMatchObject({ kind: "service", name: "church" });
              for (const { id, hp } of vitals(live())) {
                if (hp) continue;
                const before = live();
                const index = before.order.indexOf(id);
                const cost = required(churchFee(before.party(index), "resurrect") ?? undefined);
                field({ kind: "prayer", treatment: "resurrect", member: id });
                for (let i = 0; i < 800 && seat().serviceWait; i++) act();
                expect(seat().serviceWait).toBeFalsy();
                expect(live().party(index).stat("hp")).toBeGreaterThan(0);
                expect(live().gold).toBe(before.gold - cost);
                ledger.spend(cost);
              }
              break;
            case "boss":
              engaging = true;
              follow([[1, 1]]);
              engaging = false;
              if (journey?.port) expectedMp = player(live()).stat("maxMp");
              expect(body().controlled).toBeTrue();
              for (const m of vitals(live())) expect(m.hp).toBeGreaterThan(0);
              break;
            case "exit":
              follow([[128, 340]]);
              // A passer-by can push us beside the south gate. Back up,
              // centre on the opening, then walk through it.
              if (body().map === 100)
                follow([
                  { button: 64, until: 23 * 4096, axis: "z", stride: -780 },
                  [body().x > 0 ? 32 : 16, "center"],
                  [128, 80],
                ]);
              expect(body().map).toBe(20002);
              break;
            case "guard":
              expect(body().map).toBe(100);
              guardAsked = false;
              for (let i = 0; i < 8 && !guardAsked; i++) {
                if (i) follow([[64, 1]]);
                follow([[1, 1]]);
              }
              expect(guardAsked, "guard offered passage").toBeTrue();
              expect(Object.values(live().story)).toEqual([3, 1, 2, 15]);
              break;
            case "night":
            case "stay": {
              const prompt = view().prompt;
              if (prompt?.kind !== "service" || (prompt.name !== "reception" && prompt.name !== "inn"))
                throw Error("No inn offer");
              if (!fourth) expect(prompt.name).toBe("reception");
              expect(prompt.busy).toBeFalse();
              const inn = prompt.name === "inn" ? required(prompt.args[0]) : "reception";
              const before = live();
              const guests = Array.from(before.order.keys()).filter((i) => before.party(i).stat("hp") > 0);
              const cost = guests.length * readInn(continuation.world.places.rom, inn).pricePerGuest;
              field({ kind: "stay", until: move === "night" ? "night" : "day" });
              for (let i = 0; i < 800 && seat().serviceWait; i++) act();
              expect(seat().serviceWait).toBeFalsy();
              const after = live();
              expect(after.gold).toBe(before.gold - cost);
              if (!journey) ledger.spend(cost);
              for (const i of guests) {
                const m = after.party(i);
                expect(m.stat("mp")).toBe(m.stat("maxMp"));
                expect(m.stat("hp")).toBe(m.stat("maxHp"));
              }
              expectedMp = player(after).stat("mp");
              break;
            }
            case "party": {
              expect(view().prompt).toMatchObject({ kind: "service", name: "party" });
              const before = live();
              for (let i = 0; i < before.standbyCount; i++)
                field({ kind: "call", standby: before.standby(i).standbyId });
              expect(Array.from(live().order)).toEqual([0, 3, 2, 1]);
              break;
            }
            case "close":
              if (trip().scene.type === "service") field({ kind: "close" });
              settle();
              break;
            case "cure":
            case "herbs":
              for (const target of live().order) {
                const h = live(),
                  m = h.party(h.order.indexOf(target));
                if (!m.stat("hp") || m.stat("maxHp") - m.stat("hp") < (move === "herbs" ? 7 : 4)) continue;
                if (move === "herbs") {
                  const index = h.held(0).indexOf(herb);
                  if (index < 0) continue;
                  menu({ kind: "openMenu" });
                  menu({ kind: "use", from: { member: 0, index, item: herb }, target });
                  ledger.consume();
                } else {
                  const cast = { kind: "cast", member: 2, action: spell, target } as const;
                  const offer = prepareUse(h, continuation.world.actions, cast);
                  if (typeof offer === "string") continue;
                  const index = h.order.indexOf(2);
                  menu({ kind: "openMenu" });
                  menu(cast);
                  expect(live().party(index).stat("mp")).toBe(h.party(index).stat("mp") - offer.cost);
                }
                expect(live().party(h.order.indexOf(target)).stat("hp")).toBeGreaterThan(m.stat("hp"));
                menu({ kind: "closeMenu" });
              }
              break;
            case "antidotes": {
              const targets = required(landing.targets[inputs.seed]);
              const h = live();
              expect(Array.from(h.order).filter((_, i) => h.party(i).status.has(1))).toEqual(targets);
              for (const target of targets) {
                const item = landing.antidote;
                const index = live().held(0).indexOf(item);
                expect(index).toBeGreaterThanOrEqual(0);
                const action = { kind: "use", from: { member: 0, index, item }, target } as const;
                menu({ kind: "openMenu" });
                required(journey).restore(trip(), action);
                menu(action);
                menu({ kind: "closeMenu" });
              }
              break;
            }
            case "land":
              expect(view().prompt?.kind).toBe("shore");
              field({ kind: "reply", choice: "yes" });
              act();
              settle();
              break;
            case "evac":
              evacuate(0);
              break;
            case "chest":
              field({ kind: "examine" });
              // The lid releases its item on the 43rd update after examine.
              wait(42);
              required(journey?.changes).chest(six.inputs.water);
              act();
              settle();
              break;
            case "gather":
              field({ kind: "examine" });
              required(journey?.home).gather(live());
              act();
              settle();
              break;
            case "pickup":
              ledger.pickup(body().map);
              follow([[1, 1]]);
              break;
            case "depart": {
              // Examine queues the interaction. The next field tick starts it.
              const before = live();
              field({ kind: "examine" });
              departure = departureScene(before, route.reference, five.reference, route.phases);
              walk();
              settle();
              departure.finish();
              departure = undefined;
              break;
            }
            case "check":
              if ("stop" in ledger) ledger.stop(live(), body().map);
              else ledger.check(live(), body().map);
              break;
            case "save": {
              if (journey?.recovery && live().story.progress === 78) {
                // At the landing the room is back outside, while the
                // previous portable save is still inside the inn.
                reload(true);
                expect(body().controlled).toBeTrue();
                expect(accounts.hero(account.id, hero)?.save).toEqual(required(chapters.at(-1)));
              }
              const card = save();
              const saved = required(importCard(card).quick ?? undefined);
              if (journey) cold.set(card, journey.save(saved));
              else if (fifth) fifth.check(saved);
              else ledger.check(saved, body().map);
              chapters.push(card);
              reload(true);
              break;
            }
          }
        }
        required(journey).finish();
      }
    }
    if (inspect) expect(row).toBeGreaterThanOrEqual(skip ? 7015 : 15302);
    return {
      card,
      chapters,
      cold,
      companion,
      outcomes,
      bosses,
      rewards: required(rewards),
      waits,
      messages,
      manual,
      machine,
      trip: trip(),
    };
  } finally {
    db.close();
  }
}

const { DQIX_ROM: path, DQIX_STORY_TRIAL: story, DQIX_JOINED_TRIAL: root } = process.env;
if (!path || !story || !root) test.skip("opening route through Quick Save", () => {});
else {
  const world = loadWorld(path, story),
    { room: loaded, places: data } = world;
  const creation = world.opening(1);
  const p = probe(readFileSync(new URL("../../../world/build/rules.wasm", import.meta.url)));
  const read = (name: string) => readFileSync(join(root, "../opening-route-4", name));
  const production: Move[] = JSON.parse(read("production.json").toString());
  const moves: Move[] = JSON.parse(read("route.json").toString());
  test("script save checkpoints the log before mirroring it on the next poll", () => {
    // The opening does not request this save. The reference invokes 830/831
    // in the first running event, with one normal field update between polls.
    const { init }: Inputs = JSON.parse(read("skip.inputs.json").toString());
    const { choice, stamp, ticks, mac, ...rest } = init;
    const initial = startGame(creation, choice, { ...rest, id: playerId(stamp, ticks, mac) });
    const poll = call(831, 2, 0, 1);
    const { file, state } = script(call(830), poll, poll, poll, poll, poll);
    const rules: RoomRules = {
      ...loaded,
      field: {
        ...loaded.field,
        advance(room) {
          const seat = required(room.seats[0]),
            trip = required(seat.trip ?? undefined);
          const h = Hero.read(seat.slot);
          seat.showing ??= { state, shared: false };
          const event = seat.showing;
          updateEvent(file, event.state, "tick", h);
          tickSpots(h, trip.clock, trip.random, 33, 0);
          if (event.state.tick === 2) addPlayTime(h, 1);
          seat.slot = h.seal();
        },
      },
    };
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db),
        account = accounts.provision(),
        hero = required(accounts.create(account.id)).id;
      let rooms = new Rooms(db, rules),
        room = rooms.start(hero, initial);
      for (const [i, busy] of [undefined, 1, 1, 1, 0, 1].entries()) {
        rooms.commit(room.revision, [], 1000 + i * 33);
        rooms = new Rooms(db, rules);
        room = required(rooms.open(hero));
        const s = required(room.seats[0]?.showing).state;
        expect(s.tick).toBe(i + 1);
        if (busy !== undefined) expect(s.frames[0]?.locals[0]?.bits).toBe(busy);
        const card = required(accounts.hero(account.id, hero)?.save ?? undefined);
        if (i === 2) {
          const log = scriptCard(card, required(s.saveLog));
          const staged = new Uint8Array(card);
          staged.set(log.subarray(0, log.length / 2));
          expect(Buffer.compare(staged, read("event-log.card"))).toBe(0);
        }
        expect(Buffer.compare(card, i < 3 ? initial.card : read("event-mirror.card"))).toBe(0);
      }
    } finally {
      db.close();
    }
  });

  // Neither original run had a random drop. Only add items and experience
  // supported by this run's settled opening battle.
  function compareCheckpoint(
    initial: Creation,
    saved: Hero,
    reference: Hero,
    rewards: ReturnType<typeof play>["rewards"],
  ) {
    const award = required(rewards.participants[0]);
    const start = initial.hero.party(0),
      job = start.vocation;
    const xp = accountFor(reference, required(start.xp[job]), [award]);
    compareState(saved, reference, job, xp);
    return award;
  }

  function accountFor(
    reference: Hero,
    xp: number,
    outcomes: Outcome[],
    supplies?: { herb: number; weapon: number },
  ) {
    for (const award of outcomes) {
      if (award === "weapon") {
        expect(addStack(reference, required(loaded.items.get(required(supplies).weapon)), 1)).toBe(1);
        continue;
      }
      if (award === "herb") {
        const held = reference.held(0),
          i = held.indexOf(required(supplies).herb);
        expect(i, "healing supply").toBeGreaterThanOrEqual(0);
        removeHeld(held, i);
        continue;
      }
      for (const event of award.events) {
        if (event.kind === "experience") xp += event.xp;
        if (event.kind === "received")
          expect(
            giveItem(reference, required(loaded.items.get(event.item)), event.count, event.recipient),
          ).toEqual([event]);
      }
    }
    return xp;
  }

  // The movie opens a chest earlier, changing everyday bag order.
  function inventory({ ids, counts }: Hero["bag"]) {
    return Array.from(ids, (id, i) => [id, counts[i]] as const).sort(([a], [b]) => a - b);
  }

  function compareState(saved: Hero, reference: Hero, job: number, xp: number, coldOffer = false) {
    expect(saved.order, "party after chapter").toEqual(reference.order);
    expect(saved.party(0).xp[job]).toBe(xp);
    expect(saved.map).toBe(reference.map);
    expect(saved.storyIndex, "chapter story index").toBe(reference.storyIndex);
    expect(saved.story, "chapter checkpoint").toEqual(reference.story);
    expect(saved.storyRecords).toEqual(reference.storyRecords);
    expect(saved.storyCounters).toEqual(reference.storyCounters);
    expect(saved.flags.bytes, "story, chest and discovery flags").toEqual(reference.flags.bytes);
    expect(saved.acceptedQuests.bytes).toEqual(reference.acceptedQuests.bytes);
    expect(saved.questState).toEqual(reference.questState);
    expect(saved.questRecords).toEqual(reference.questRecords);
    for (const id of reference.questRecords.keys()) {
      const quest = reference.quest(id);
      expect(saved.quest(id), `chapter quest ${id}`).toEqual(
        coldOffer && id === 59 ? { ...quest, stage: 1 } : quest,
      );
    }
    expect(saved.importantBag).toEqual(reference.importantBag);
    expect(saved.equipmentBag).toEqual(reference.equipmentBag);
    expect(saved.held(0)).toEqual(reference.held(0));
    expect(saved.party(0).equipment).toEqual(reference.party(0).equipment);
  }

  // A portable save has no room history. Check it in a different database
  // so the original journey keeps its encounters, timers and random streams.
  function walkFromCard(card: Uint8Array, original: Hero, exception?: ColdBoot) {
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const account = accounts.provision(card);
      const hero = required(accounts.list(account.id)[0]).id;
      const rooms = new Rooms(db, loaded);
      let room = required(rooms.open(hero));
      const seat = required(room.seats[0]);
      const saved = required(importCard(card).quick ?? undefined);
      const cold = Hero.read(seat.slot);
      // Known discrepancy on 2103. Only a fresh account offers this quest.
      // The exact room and the portable save still match both movies.
      if (exception?.coldOffer) {
        expect(saved.questStage(59)).toBe(0);
        expect(cold.questStage(59)).toBe(1);
      }
      // The port restores one local story byte on a portable boot only.
      for (const [offset, value] of exception?.writes ?? []) {
        expect(saved.storyRecords[offset]).not.toBe(value);
        saved.storyRecords[offset] = value;
      }
      // Original Quick Saves between the gesture and the follow-up
      // retain the flag on the card. Only a portable boot clears it.
      if (exception?.clearGesture) {
        expect(saved.flags.has(322)).toBeTrue();
        expect(cold.flags.has(322)).toBeFalse();
        saved.flags.set(322, false);
      }
      // A portable boot resolves the leader against the walking surface.
      // Beside the cave NPC the wall also pushes the leader one unit south.
      if (exception?.snap) {
        const position = required(saved.position ?? undefined);
        const floor = required(
          placeLeader(
            ground(saved, world.places, area(world.places, saved.map), required(seat.trip ?? undefined)),
            position,
            position.facing,
          ),
        );
        if (saved.map === 2108 && saved.story.subStep === 2) {
          // The upstairs entrance puts the leader against the stair wall.
          expect([floor.x - position.x, floor.z - position.z]).toEqual([-11, 9]);
        } else if (exception.snap === "return") {
          // A wall at the chest and one by the door can nudge a
          // returning party one unit along either horizontal axis.
          expect([0, 1]).toContain(floor.x - position.x);
          expect([0, 1]).toContain(floor.z - position.z);
        } else {
          expect(floor.x).toBe(position.x);
          expect(floor.z).toBe(position.z + Number(exception.snap === "wall"));
        }
        saved.setPosition({ ...position, ...floor });
      }
      if (exception?.snap === "return") checkSeaRecords(cold, saved);
      expect(cold.wardrobeCount).toBe(saved.wardrobeCount);
      expect(cold.itemCount).toBe(saved.itemCount);
      expect(cold.tricks).toEqual(saved.tricks);
      expect(cold.monsters).toEqual(saved.monsters);
      compareState(
        cold,
        saved,
        saved.party(0).vocation,
        required(saved.party(0).xp[saved.party(0).vocation]),
        exception?.coldOffer,
      );
      checkIdentity(cold, original);
      const roster = saved.order.length === 1 ? original : saved;
      checkRoster(cold, roster);
      for (const i of saved.order.keys()) {
        expect(cold.party(i).record).toEqual(saved.party(i).record);
        expect(cold.held(i)).toEqual(saved.held(i));
      }
      expect(player(cold).stat("mp")).toBe(player(saved).stat("mp"));
      expect(cold.followerKind).toBe(saved.followerKind);
      expect(!!seat.trip?.follower).toBe(!!saved.followerKind);
      expect(cold.bag).toEqual(saved.bag);
      expect(cold.gold).toBe(saved.gold);
      expect(cold.position).toEqual(saved.position);
      expect(cold.ship).toEqual(saved.ship);
      expect(cold.seaSteps).toBe(saved.seaSteps);
      if (saved.ship.atSea) {
        expect(seat.trip?.leader).toMatchObject(saved.ship.point);
        expect(seat.trip?.ship?.pose).toMatchObject(saved.ship.point);
      }
      expect(snapshot(room, seat).controlled).toBeTrue();

      const tick = Date.now();
      // Walk east past the quest giver and away from the coastal wall at sea.
      const east = saved.map === 4202 || saved.ship.atSea;
      const north =
        (saved.map === 7804 && required(saved.position ?? undefined).z > 0) ||
        (saved.map === 2108 && saved.story.subStep === 3) ||
        (saved.map === 1900 && saved.flags.has(4155)) ||
        (saved.map === 5602 && saved.position?.z === 24576);
      const request: RoomRequest = {
        type: "walk",
        id: "first",
        revision: room.revision,
        direction: east ? buttonYaw(16) : north ? buttonYaw(64) : 0,
        steps: 5,
      };
      const result = required(rooms.commit(room.revision, [{ hero, request }], tick));
      expect(required(result.replies.get(hero)).reason).toBeUndefined();
      room = result.room;
      for (let i = 1; i <= request.steps; i++)
        room = required(rooms.commit(room.revision, [], tick + 33 * i)).room;
      const moved = required(room.seats[0]);
      checkRoster(Hero.read(moved.slot), roster);
      const after = snapshot(room, moved);
      expect(after.controlled).toBeTrue();
      const axis = east ? "x" : "z";
      const delta = required(after.seats[0]?.[axis]) - required(saved.position ?? undefined)[axis];
      expect(north ? -delta : delta).toBeGreaterThan(0);
      expect(Bun.deepEquals(new Rooms(db, loaded).open(hero), room)).toBeTrue();
    } finally {
      db.close();
    }
  }

  const journey = (party?: PartyRoute) => {
    const third = party?.third;
    const second = (name: string) => readFileSync(join(root, "../opening-chapter-2-v2", name));
    const route: Supplies & { moves: Move[]; recordedGold: number; recordedDrop: number; bossDrop: number } =
      JSON.parse(second("route.json").toString());
    // Check for injuries on the way out of the dungeon. Waiting until
    // after the arrival heal changes herb use and later encounters.
    if (party) route.moves.splice(party.seventh.inputs.recoverBefore, 0, "recover");
    const { herb, spell, bossRoom } = route;
    const chapter = (name: string) => readFileSync(join(root, "../opening-chapter-1", name));
    // Turn east earlier to clear the resident who moved during the scene.
    const firstRoute = readFileSync(join(root, "../opening-chapter-1-route-2/route.json"), "utf8");
    const before = required(importCard(chapter("before.card")).quick ?? undefined);
    const reference = required(importCard(chapter("after.card")).quick ?? undefined);
    // The movie predates enabling the extra quests on first field entry.
    data.unlockExtras(reference);
    const [seed = 0, hi = 0, lo = 0, mac = 0] = third
      ? [third.inputs.seed, third.inputs.hi, third.inputs.lo, third.inputs.mac]
      : crypto.getRandomValues(new Uint32Array(4));
    const id = playerId(
      third?.inputs.stamp ?? Math.floor(Date.now() / 1000),
      third?.inputs.ticks ?? Math.floor(performance.now() * 524),
      mac,
    );
    const initial = startGame(
      creation,
      { gender: 1, body: 0, face: 0, hair: 3, eyes: 0, skin: 0, hairColour: 0, name: [6] },
      { id, field: { hi, lo }, random: { seed }, loading: [], seconds: 0 },
    );
    const result = play(loaded, initial, {
      skip: true,
      moves: production,
      expected: JSON.parse(read("skip.observed.json").toString()),
      continuation: {
        ...(party && { party }),
        projection: new FieldProjection(data),
        world,
        supplies: { herb, spell, bossRoom },
        chapters: [JSON.parse(firstRoute), route.moves],
      },
    });
    const first = required(importCard(result.card).quick ?? undefined);
    const saved = required(importCard(required(result.chapters[0])).quick ?? undefined);
    expect(first.storyIndex).toBe(before.storyIndex);
    expect(first.playerId).toEqual(id);
    expect(first.story, "first checkpoint").toEqual(before.story);
    const award = compareCheckpoint(initial, saved, reference, result.rewards);
    expect(saved.gold, "chapter spending").toBe(
      initial.hero.gold + award.gold + reference.gold - before.gold,
    );
    expect(inventory(saved.bag), "chapter items").toEqual(inventory(reference.bag));
    const partner = required(importCard(second("partner.card")).quick ?? undefined);
    const joined = required(result.companion);
    checkRoster(joined, initial.hero);
    expect(joined.order, "temporary party").toEqual(partner.order);
    expect(joined.party(1).record, "temporary member").toEqual(partner.party(1).record);
    expect(joined.held(1)).toEqual(partner.held(1));
    expect(joined.gold, "shop purchases").toBe(saved.gold + partner.gold - reference.gold);

    // The movie brackets the boss fight. Its guaranteed loot and gold
    // are already present in the final card. Only replay random fights.
    const end = required(importCard(required(result.chapters[1])).quick ?? undefined);
    const after = required(importCard(second("after.card")).quick ?? undefined);
    data.unlockExtras(after);
    const job = initial.hero.party(0).vocation;
    after.held(0).fill(-1);
    const boss = required(loaded.items.get(route.bossDrop));
    const pre = required(importCard(second("before-boss.card")).quick ?? undefined);
    const post = required(importCard(second("after-boss.card")).quick ?? undefined);
    const bossXp = required(post.party(0).xp[job]) - required(pre.party(0).xp[job]);
    const count = itemCount(post, boss) - itemCount(pre, boss);
    expect(count).toBe(1);
    expect(result.bosses).toHaveLength(1);
    const settlement = required(result.bosses[0]);
    expect(settlement.gold, "boss gold").toBe(post.gold - pre.gold);
    expect(
      settlement.events.filter((e) => e.kind === "received"),
      "boss drop",
    ).toEqual([{ kind: "received", item: route.bossDrop, count, recipient: "bag" }]);
    expect(
      settlement.events.filter((e) => e.kind === "experience"),
      "boss experience",
    ).toEqual([{ kind: "experience", member: 0, xp: bossXp }]);
    const flag = 0xc76 + required(loaded.items.get(route.recordedDrop)).obtained;
    expect(after.flags.has(flag)).toBeTrue();
    after.flags.set(flag, false);
    // A weapon drop before the exchange can occupy the first slot.
    // Return the original weapon at the exchange in this run's order.
    const weapon = required(partner.party(0).equipment[7]);
    expect(removeStack(after, required(loaded.items.get(weapon)), 1)).toBe(1);
    const openingXp = accountFor(after, required(initial.hero.party(0).xp[job]), [award]);
    // Opening loot occupies the first slots before the recorded purchases.
    for (const id of partner.held(0)) if (id > 0) giveItem(after, required(loaded.items.get(id)), 1, 0);
    expect(joined.held(0), "purchased supplies").toEqual(after.held(0));
    const xp = accountFor(after, openingXp + bossXp, result.outcomes, { herb, weapon });
    const gold = result.outcomes.reduce((sum, o) => (typeof o === "string" ? sum : sum + o.gold), 0);
    expect(end.gold, "second chapter spending").toBe(
      saved.gold + after.gold - reference.gold - route.recordedGold + gold,
    );
    compareState(end, after, job, xp);
    expect(inventory(end.bag), "second chapter items").toEqual(inventory(after.bag));
    expect(result.chapters).toHaveLength(third ? 273 : 2);
    for (const card of [result.card, ...result.chapters])
      walkFromCard(card, initial.hero, result.cold.get(card));
  };
  test(
    "one new Hero reaches chapter three by public actions, reopening every chapter save",
    () => journey(),
    60000,
  );
  const inputs: ChapterInputs = JSON.parse(
    readFileSync(join(root, "../opening-chapter-3-route-1/route.json"), "utf8"),
  );
  const reference: ChapterReference = JSON.parse(
    readFileSync(join(root, "../opening-chapter-3-v1/reference.json"), "utf8"),
  );
  const fourth: PartyRoute["fourth"] = {
    inputs: JSON.parse(readFileSync(join(root, "../opening-chapter-4-route-2/route.json"), "utf8")),
    reference: JSON.parse(readFileSync(join(root, "../opening-chapter-4-v1/reference.json"), "utf8")),
    phases: JSON.parse(readFileSync(join(root, "../opening-chapter-4-route-2/departure.json"), "utf8")),
  };
  const fifth: PartyRoute["fifth"] = {
    reference: JSON.parse(readFileSync(join(root, "../opening-chapter-5-v1/reference.json"), "utf8")),
    moves: JSON.parse(readFileSync(join(root, "../opening-chapter-5-route-1/route.json"), "utf8")),
    phases: JSON.parse(readFileSync(join(root, "../opening-chapter-5-route-1/phases.json"), "utf8")),
  };
  const sixth: SixthRoute = {
    reference: JSON.parse(readFileSync(join(root, "../opening-chapter-6-v1/reference.json"), "utf8")),
    inputs: JSON.parse(readFileSync(join(root, "../opening-chapter-6-route-2/route.json"), "utf8")),
    phases: JSON.parse(readFileSync(join(root, "../opening-chapter-6-route-2/phases.json"), "utf8")),
  };
  const seventh: SeventhRoute = {
    reference: JSON.parse(readFileSync(join(root, "../opening-chapter-7-v1/reference.json"), "utf8")),
    inputs: JSON.parse(readFileSync(join(root, "../opening-chapter-7-route-1/route.json"), "utf8")),
    phases: JSON.parse(readFileSync(join(root, "../opening-chapter-7-route-1/phases.json"), "utf8")),
  };
  const hunt: Hunt = JSON.parse(readFileSync(join(root, "../opening-quest27-route-1/route.json"), "utf8"));
  const training: Training = JSON.parse(
    readFileSync(join(root, "../opening-quest25-route-1/route.json"), "utf8"),
  );
  const cave: Cave = JSON.parse(readFileSync(join(root, "../opening-cave-route-1/route.json"), "utf8"));
  const landing: LandingInputs = JSON.parse(
    readFileSync(join(root, "../opening-landing-route-1/route.json"), "utf8"),
  );
  const positions: LandingPositions = JSON.parse(
    readFileSync(join(root, "../opening-landing-route-1/positions.json"), "utf8"),
  );
  const walkingRoute = (
    part: string,
    through?:
      | typeof throughReturn
      | typeof throughTwo
      | typeof throughSixth
      | typeof throughCrossing
      | typeof throughSeventh,
  ): WalkingRoute => {
    const name = `../opening-${part}`;
    const source =
      through === throughTwo ||
      through === throughSixth ||
      through === throughCrossing ||
      through === throughSeventh
        ? "../opening-from-1061"
        : through
          ? "../opening-from-1011"
          : name;
    const reference = JSON.parse(readFileSync(join(root, `${source}-v1/reference.json`), "utf8"));
    const parts = part === "from-912" ? [name, "../opening-vocations"] : [name];
    const readPart = <T>(file: string) =>
      parts.flatMap((p): T[] => JSON.parse(readFileSync(join(root, `${p}-route-1/${file}.json`), "utf8")));
    const phases = readPart<WalkingRoute["phases"][number]>("phases");
    if (part === "from-912")
      for (const folder of [
        "opening-quest27-route-1",
        "opening-quest25-route-1",
        "opening-cave-route-1",
        "opening-landing-route-1",
      ])
        phases.push(...JSON.parse(readFileSync(join(root, `../${folder}/phases.json`), "utf8")));
    if (through) {
      const saves = JSON.parse(readFileSync(join(root, `${name}-route-1/saves.json`), "utf8"));
      return { reference: through(reference, phases, saves), moves: readPart("route"), phases };
    }
    if (part === "from-1011") {
      const positions = JSON.parse(readFileSync(join(root, `${name}-route-1/positions.json`), "utf8"));
      return { reference: throughPort(reference, phases, positions), moves: readPart("route"), phases };
    }
    return {
      reference:
        part === "from-912" ? throughAbbey(reference, phases, hunt, training, cave, positions) : reference,
      moves: readPart("route"),
      phases,
    };
  };
  const ninth = walkingRoute("chapter-9");
  const eighth = walkingRoute("chapter-8");
  const afterEight = walkingRoute("after-8");
  const abbey = walkingRoute("from-912");
  const port = walkingRoute("from-1011");
  const home = walkingRoute("return", throughReturn);
  const four = walkingRoute("four", throughFour);
  const three = walkingRoute("three", throughThree);
  const victory = walkingRoute("victory", throughVictory);
  const two = walkingRoute("two", throughTwo);
  const sixthItem = walkingRoute("sixth", throughSixth);
  const crossing = walkingRoute("cross", throughCrossing);
  const seventhItem = walkingRoute("seven", throughSeventh);
  const readOrders = (part: string): Record<number, VictoryOrders> =>
    JSON.parse(readFileSync(join(root, `../opening-${part}-route-1/orders.json`), "utf8"));
  const victoryOrders = readOrders("victory");
  const twoOrders = readOrders("two");
  const sixthOrders = readOrders("sixth");
  const seventhOrders = readOrders("seven");
  const seaOrders: PartyRoute["seaOrders"] = JSON.parse(
    readFileSync(join(root, "../opening-from-1011-route-1/orders.json"), "utf8"),
  );
  for (const seed of [inputs.seed, 1, 2])
    test(
      `one new Hero changes vocations and turns in both abbey quests and returns the relic after a sea battle and defeats the next boss with a full party, seed ${seed}`,
      () =>
        journey({
          third: { inputs: { ...inputs, seed }, reference },
          fourth,
          fifth,
          sixth,
          seventh,
          ninth,
          eighth,
          afterEight,
          abbey,
          landing,
          port,
          home,
          four,
          three,
          victory,
          victoryOrders,
          two,
          twoOrders,
          sixthItem,
          sixthOrders,
          crossing,
          seventhItem,
          seventhOrders,
          seaOrders,
        }),
      120000,
    );
  for (const mode of ["skip", "watch"]) {
    const expected: Observed = JSON.parse(read(`${mode}.observed.json`).toString());
    const skip = mode === "skip";
    function run(initial: Creation, input?: Inputs, negative = false, inspectCuts = false) {
      const proof = observeOpening(loaded, p, input);
      try {
        const result = play(loaded, initial, {
          skip,
          moves: input ? moves : production,
          driver: proof,
          ...(inspectCuts && { cuts: world }),
          expected,
          negative,
        });
        const shown = expected.messages.filter(([id]) => !skip || id === 1160 || id === 1170);
        if (negative)
          shown.splice(
            shown.findIndex(([id]) => id === 1160),
            shown.filter(([id]) => id === 1160).length,
            ...expected.negative,
          );
        expect(result.messages, "message order").toEqual(shown);
        if (input)
          expect(result.manual, "manual messages have exactly the recorded replies").toEqual(
            shown.filter(([id, message]) => input.replies[`${id}/${message}`] !== undefined),
          );
        if (!negative) proof.finish(expected, result.trip);
        return result;
      } finally {
        proof.restore();
      }
    }
    test(`production opening, ${mode} with new identity and seeds`, () => {
      const [seed = 0, hi = 0, lo = 0, mac = 0] = crypto.getRandomValues(new Uint32Array(4));
      const id = playerId(Math.floor(Date.now() / 1000), Math.floor(performance.now() * 524), mac);
      const initial = startGame(
        creation,
        { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
        { id, field: { hi, lo }, random: { seed }, loading: [], seconds: 0 },
      );
      const { card, rewards } = run(initial);
      const saved = required(importCard(card).quick ?? undefined);
      const original = required(importCard(read(`${mode}.card`)).quick ?? undefined);
      const award = compareCheckpoint(initial, saved, original, rewards);
      expect(saved.gold).toBe(initial.hero.gold + award.gold);
      expect(saved.party(0).stat("hp")).toBe(award.hero.party(0).stat("hp"));
      expect(saved.position).toEqual(original.position);
      expect(saved.bag).toEqual(original.bag);
    }, 60000);
    test(`equal opening, ${mode} through the first requested Quick Save, cold and muted`, () => {
      const input: Inputs = JSON.parse(read(`${mode}.inputs.json`).toString());
      const { choice, stamp, ticks, mac, ...rest } = input.init;
      const initial = startGame(creation, choice, { ...rest, id: playerId(stamp, ticks, mac) });
      expect(Buffer.compare(initial.card, read(`${mode}.start`))).toBe(0);
      const { card, rewards, waits, machine } = run(initial, input, false, true);
      expect(rewards.rolls).toEqual(expected.rolls);
      expect(Buffer.compare(card, read(`${mode}.card`))).toBe(0);
      expect(machine).toBe(skip ? 2 : 73);
      expect(waits - machine).toBe(skip ? 35 : 70);
    }, 60000);
    if (!skip) mutationTests(expected);
    else
      controls(JSON.parse(read("skip.inputs.json").toString()), (input) => {
        const { choice, stamp, ticks, mac, ...rest } = input.init;
        run(startGame(creation, choice, { ...rest, id: playerId(stamp, ticks, mac) }), input);
      });
    if (skip)
      test("the public No answer follows the original alternate lines", () => {
        const { init }: Inputs = JSON.parse(read("skip.inputs.json").toString());
        const { choice, stamp, ticks, mac, ...rest } = init;
        run(startGame(creation, choice, { ...rest, id: playerId(stamp, ticks, mac) }), undefined, true);
      }, 60000);
  }
}
