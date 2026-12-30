import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { BattlePrompt, BattleUpdate } from "@dqix/wire/battle";
import { validDialogue } from "@dqix/wire/facts";
import { validField } from "@dqix/wire/field";
import type { MenuRequest, MenuState } from "@dqix/wire/menu";
import type { ActionReply, CreateHero } from "@dqix/wire/messages";
import type { RoomMessage } from "@dqix/wire/room";
import { Decoder } from "@dqix/wire/stream";
import { encounterGroups } from "@dqix/world/field/encounters";
import { appear } from "@dqix/world/field/monsters";
import { startFight } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { importCard } from "@dqix/world/save";
import { MenuStream } from "../../../client/src/game/menu-stream.ts";
import { call, script } from "../../../world/test/kit/script.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { battlePrompt } from "../../src/battle.ts";
import { BUTTONS, Console, loadProgram } from "../../src/console.ts";
import { finishCreation } from "../../src/creation.ts";
import { creationScreen } from "../../src/creation-screen.ts";
import { Conversation } from "../../src/dialogue.ts";
import { readField } from "../../src/field-view.ts";
import { boot } from "../../src/game.ts";
import { Browser, fieldDirection } from "../../src/next/browser.ts";
import { create, creation } from "../../src/next/create.ts";
import { formation } from "../../src/next/encounter.ts";
import { FieldProjection, vitals } from "../../src/next/field.ts";
import { orders } from "../../src/next/fight.ts";
import { loadWorld } from "../../src/next/load.ts";
import { Sessions } from "../../src/next/session.ts";
import { Rooms } from "../../src/next/store.ts";
import { Talk } from "../../src/next/talk.ts";
import { finishOpening, opening } from "../../src/scene.ts";
import { readVitals } from "../../src/vitals.ts";
import { harness } from "./harness.ts";

const { DQIX_ROM = "", DQIX_STORY_TRIAL = "", DQIX_PARTY_SAVES = "", DQIX_BASE_SAVE = "" } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_PARTY_SAVES || !DQIX_BASE_SAVE);

compare("walking and braking use the first display frame acknowledging a burst of inputs", () => {
  const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
  using t = harness(world.room, readFileSync(join(DQIX_PARTY_SAVES, "f0.sav")));
  const player = t.player("a");
  t.sessions.disconnect(player.peer);
  const decoder = new Decoder(new ArtReader(world.places.rom));
  const frames: ReturnType<Decoder["decode"]>[] = [];
  const peer = new Browser(
    world,
    t.sessions,
    { hero: player.id, token: player.peer.token, language: 1 },
    (data) => {
      if (typeof data !== "string") frames.push(decoder.decode(data));
    },
    () => {
      throw Error("unexpected close");
    },
  );
  try {
    t.sessions.connect(peer);
    const send = (m: object) => peer.receive(JSON.stringify(m));
    const input = (number: number, buttons: number) => send({ type: "input", number, buttons });
    const last = () => required(frames.at(-1));
    const check = (number: number, frame: number) => {
      expect(last().input).toBe(number);
      expect(last().field?.accepted).toBe(frame);
      expect(last().field?.facts.contacts?.accepted).toBe(frame);
      expect(frame).toBeLessThanOrEqual(last().frame);
    };
    const checkRepeats = (number: number, frame: number) => {
      send({ type: "heartbeat" });
      expect(last().frame).toBe(frame + 1);
      check(number, frame);
      input(number, BUTTONS.right);
      input(number - 1, BUTTONS.right);
      send({ type: "heartbeat", held: true });
      send({ type: "heartbeat" });
      expect(last().frame).toBe(frame + 2);
      check(number, frame);
    };
    check(0, 0);

    // Entering and leaving gesture mode each draw immediately.
    const start = last().frame;
    for (let i = 1; i <= 20; i++) {
      input(i, i % 2 ? BUTTONS.b : 0);
      expect(last().frame).toBe(start + i);
      check(i, start + i);
    }
    checkRepeats(20, start + 20);

    // Shoulder inputs accumulate until the next display.
    const count = frames.length;
    const first = last().frame + 1;
    for (let i = 21; i <= 40; i++) input(i, i % 2 ? BUTTONS.r : 0);
    expect(frames.length).toBe(count);
    send({ type: "heartbeat" });
    expect(last().frame).toBe(first);
    check(40, first);
    checkRepeats(40, first);

    const walking = last().frame + 1;
    input(41, BUTTONS.right);
    t.advance();
    check(41, walking);
    send({ type: "heartbeat", held: true });
    t.advance();
    check(41, walking);
    expect(last().field?.facts.contacts?.pose.moving).toBeTrue();
    const braking = last().frame + 1;
    input(42, 0);
    for (let i = 0; i < 8; i++) t.advance();
    check(42, braking);
    expect(last().field?.facts.contacts?.pose.moving).toBeFalse();
    send({ type: "heartbeat" });
    check(42, braking);
  } finally {
    peer.stop();
  }
});

compare(
  "the browser receives the same initial party, map and visible scenery from a saved room",
  () => {
    const program = loadProgram(DQIX_ROM);
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const projection = new FieldProjection(world.places);
    for (const name of ["t0", "f0", "2", "base"]) {
      const save = readFileSync(name === "base" ? DQIX_BASE_SAVE : join(DQIX_PARTY_SAVES, `${name}.sav`));
      const c = new Console(program, { bootTime: 1760000000, save });
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
      const old = readField(c, 0, 0);
      const { hero } = importCard(save);
      const trip = world.room.field.open(hero, { seed: 1, hi: 2, lo: 3 });
      if (!old || !trip) throw Error("Missing field");
      const facts = projection.project(hero, trip, 0, true);
      expect(validField(facts)).toBe(true);
      // Compare booleans so failures never dump names or the contents of a save.
      expect(Bun.deepEquals(vitals(hero), readVitals(c)?.members)).toBe(true);
      expect(
        Bun.deepEquals(
          facts.actors.find((a) => a.id === facts.leader)?.body,
          old.actors.find((a) => a.id === old.leader)?.body,
        ),
      ).toBe(true);
      expect(
        facts.place.id === old.place.id &&
          facts.place.map === old.place.map &&
          facts.place.minimap === old.place.minimap &&
          facts.place.sky === old.place.sky,
      ).toBe(true);
      const transforms = (f: typeof facts) => f.place.props.map(({ alpha: _, ...p }) => p);
      expect(Bun.deepEquals(transforms(facts), transforms(old))).toBe(true);
      expect(facts.steering === old.steering && facts.place.shadowAlpha === old.place.shadowAlpha).toBe(true);
    }
  },
  30000,
);

compare(
  "only current browser offers pause the room and a new worker releases a lost menu",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const db = openDatabase(":memory:");
    const sessions = new Sessions(new Rooms(db, world.room));
    try {
      const accounts = new Accounts(db);
      const { id, code } = accounts.provision(readFileSync(join(DQIX_PARTY_SAVES, "t0.sav")));
      const hero = required(accounts.list(id)[0]).id,
        token = required(accounts.signIn(code) ?? undefined);
      function attach() {
        const stream = new MenuStream();
        let state: MenuState | null = null;
        let reply: ActionReply | undefined;
        const peer = new Browser(
          world,
          sessions,
          { hero, token, language: 1 },
          (data) => {
            if (typeof data !== "string") return;
            const message = JSON.parse(data);
            if (message.type === "menuOffer" || message.type === "actionReply") {
              const update = stream.receive(message);
              state = update.state;
              if (update.type === "actionReply") reply = update;
            } else expect(["roster", "notice", "line", "ask", "dismiss"]).toContain(message.type);
          },
          () => {
            throw Error("Unexpected disconnect");
          },
        );
        sessions.connect(peer);
        peer.receive(JSON.stringify({ type: "menus" }));
        return {
          state: () => required(state ?? undefined),
          send: (m: MenuRequest) => {
            reply = undefined;
            peer.receive(JSON.stringify(m));
            return required<ActionReply>(reply);
          },
          peer,
        };
      }
      const first = attach(),
        initial = first.state();
      expect(initial.open).toBe(false);
      const open = {
        type: "menu",
        revision: initial.revision,
        id: crypto.randomUUID(),
        action: { kind: "openMenu" },
      } as const;
      expect(first.send(open).reason).toBeUndefined();
      expect(first.state().open).toBe(true);
      first.peer.receive(JSON.stringify({ type: "menus" }));
      expect(first.state().open).toBe(true);
      first.peer.stop();
      const next = attach();
      expect(next.state().open).toBe(false);
      expect(sessions.rooms.open(hero)?.seats[0]?.menu).toBeUndefined();
      expect(
        next.send({ ...open, revision: next.state().revision, id: crypto.randomUUID() }).reason,
      ).toBeUndefined();
      expect(next.state().open).toBe(true);
      expect(next.send({ ...open, id: crypto.randomUUID(), action: { kind: "closeMenu" } }).reason).toBe(
        "stale",
      );
      expect(next.state().open).toBe(true);
      expect(
        next.send({
          ...open,
          id: crypto.randomUUID(),
          revision: next.state().revision,
          action: { kind: "closeMenu" },
        }).reason,
      ).toBeUndefined();
      expect(next.state().open).toBe(false);
      expect(next.send(open).reason).toBeUndefined();
      expect(next.state().open).toBe(false);
      next.peer.stop();
    } finally {
      sessions.stop();
      db.close();
    }
  },
  30000,
);

const { DQIX_QUESTS, DQIX_STORY_SAVES } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_QUESTS || !DQIX_STORY_SAVES)(
  "a travel or healer save only sends walking pose fields on arrival",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const projection = new FieldProjection(world.places);
    for (const path of [
      join(required(DQIX_QUESTS), "travel", "start.sav"),
      join(required(DQIX_STORY_SAVES), "0018548.sav"),
    ]) {
      const { hero } = importCard(readFileSync(path));
      const trip = world.room.field.open(hero, { seed: 1, hi: 2, lo: 3 });
      if (!trip) throw Error("Missing field");
      const facts = projection.project(hero, trip, 0, true);
      expect(validField(facts)).toBe(true);
      expect("facing" in required(facts.contacts).pose).toBe(false);
    }
  },
  30000,
);

compare(
  "counter pages only submit a chosen, confirmed room action",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    using t = harness(world.room, readFileSync(join(DQIX_PARTY_SAVES, "1.sav")));
    const p = t.player("a");
    t.sessions.disconnect(p.peer);
    const seat = p.seat(),
      h = Hero.read(seat.slot),
      trip = required(seat.trip ?? undefined);
    h.gold = 12345;
    const layout = new FieldProjection(world.places).layout(seat.map);
    for (const language of [1, 2, 3, 4, 5]) {
      const talk = new Talk(world, language);
      let frame = 0;
      function page() {
        const d = required(talk.show(h, seat, layout, 1, ++frame));
        expect(validDialogue(d)).toBe(true);
        expect(d.page.text.split("\n").length <= 3).toBe(true);
        return d;
      }
      function choose(id: string) {
        let current = page();
        for (let i = 0; i < 24 && !current.prompt && current.page.end === "next"; i++) {
          expect(talk.answer(current.page.revision, "advance") === "page").toBe(true);
          current = page();
        }
        expect(!!current.prompt).toBe(true);
        expect(talk.answer(current.page.revision, "unknown")).toBeUndefined();
        return talk.answer(current.page.revision, id);
      }
      trip.scene = { type: "service", name: "church", args: [0] };
      expect(choose("save")).toBe("page");
      expect(choose("yes")).toEqual({ kind: "save" });
      talk.settled({ kind: "save" }, false);
      expect(choose("save")).toBe("page");
      expect(choose("yes")).toEqual({ kind: "save" });
      talk.settled({ kind: "save" }, true);
      for (let i = 0; i < 12 && page().page.end === "next"; i++)
        expect(talk.answer(page().page.revision, "advance")).toBe("page");
      expect(talk.answer(page().page.revision, "advance")).toEqual({ kind: "close" });
      trip.scene = { type: "field" };
      talk.show(h, seat, layout, 1, ++frame);
      trip.scene = { type: "service", name: "bank", args: [] };
      expect(choose("deposit")).toBe("page");
      expect(choose("increase")).toBe("page");
      expect(choose("confirm")).toEqual({ kind: "deposit", amount: 2000 });
      expect(h.gold).toBe(12345);
      trip.scene = { type: "service", name: "inn", args: [3] };
      expect(choose("day")).toEqual({ kind: "stay", until: "day" });
      trip.scene = { type: "service", name: "abbey", args: [] };
      expect(choose("change")).toBe("page");
      if (h.order.length > 1) expect(choose("member-0")).toBe("page");
      const job = h.party(h.order.indexOf(0)).vocation === 1 ? 2 : 1;
      expect(choose(`job-${job}`)).toBe("page");
      expect(choose("yes")).toEqual({ kind: "change", member: 0, job });
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_PARTY_SAVES || !DQIX_BASE_SAVE || !DQIX_QUESTS)(
  "a browser walk follows the original home camera, speaker prompt and first question page",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL),
      program = loadProgram(DQIX_ROM);
    const paths = [
      [join(DQIX_PARTY_SAVES, "t0.sav"), 60, 16],
      [join(DQIX_PARTY_SAVES, "f0.sav"), 60, 16],
      [join(DQIX_PARTY_SAVES, "2.sav"), 0, 40],
      [DQIX_BASE_SAVE, 60, 16],
      [join(required(DQIX_QUESTS), "travel", "start.sav"), 48, 18],
    ] as const;
    for (const [path, idle, up] of paths) {
      const save = readFileSync(path),
        c = new Console(program, { bootTime: 1760000000, save });
      for (let i = 0; i < 2400 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      const { hero: h } = importCard(save);
      const field = world.room.field,
        trip = field.open(h, { hi: 1, lo: 2, seed: 3 });
      if (!trip) throw Error("Missing field");
      const seat: Seat = {
        hero: "a",
        map: h.map,
        x: trip.leader.x,
        slot: h.seal(),
        trip,
        walk: null,
        home: null,
      };
      const room = { seats: [seat], fights: [] },
        viewer = new FieldProjection(world.places);
      let last = viewer.project(h, trip, 0, true);
      for (let tick = 0; tick < idle + up; tick += 2) {
        const buttons = tick < idle ? 0 : BUTTONS.up;
        c.frame({ buttons });
        c.frame({ buttons });
        seat.walk = buttons
          ? { direction: fieldDirection(buttons, undefined, last.steering), left: 1, due: 0 }
          : null;
        field.advance(room, tick * 17);
        const old = required(readField(c, tick + 2, 0));
        last = viewer.project(Hero.read(seat.slot), trip, 0, true);
        const pose = (f: typeof last) => {
          const {
            x,
            y,
            z,
            yaw,
            height,
            activity: { kind, speed },
          } = required(f.actors.find((a) => a.id === f.leader));
          return [x, y, z, yaw, height, kind, speed, f.steering];
        };
        expect(validField(last)).toBe(true);
        expect(pose(last)).toEqual(pose(old));
      }
      if (path !== paths[4][0]) continue;
      const reference = new Conversation("walk");
      const prompt = required(readField(c, idle + up, 0)).prompt;
      if (!prompt || !last.prompt) throw Error("Missing talk prompt");
      expect([last.prompt.target, last.prompt.kind, last.prompt.icon]).toEqual([
        prompt.target,
        prompt.kind,
        prompt.icon,
      ]);
      expect(field.act?.(room, seat, { kind: "examine" }, 0)).toBe(true);
      field.advance(room, 0);
      const page = required(
        new Talk(world, 1).show(Hero.read(seat.slot), seat, viewer.layout(seat.map), 1, 1),
      );
      let found = false;
      for (let i = 0; i < 240; i++) {
        c.frame({ buttons: i < 4 ? BUTTONS.a : 0 });
        const expected = reference.show(c, i);
        if (!expected?.waiting) continue;
        expect(expected.page.text === page.page.text && expected.page.speaker === page.page.speaker).toBe(
          true,
        );
        expect(page.page.end).toBe(expected.page.end);
        expect(page.limit).toBe(expected.limit);
        found = true;
        break;
      }
      expect(found).toBe(true);
    }
  },
  30000,
);

compare(
  "a blank Hero accepts a single named creation and resumes the same opening after a lost reply",
  async () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const db = openDatabase(":memory:");
    const accounts = new Accounts(db);
    const rooms = new Rooms(db, world.room);
    const sessions = new Sessions(rooms);
    try {
      const { id, code } = accounts.provision();
      const hero = required(accounts.create(id) ?? undefined).id;
      const form = creation(world, hero, 1);
      const console = new Console(loadProgram(DQIX_ROM), { bootTime: 0 });
      await boot(console, async () => {});
      expect(Bun.deepEquals(creationScreen(console, hero), form)).toBe(true);
      const input = {
        ...required(form.defaults[0]).initial,
        type: "createHero" as const,
        id: crypto.randomUUID(),
        revision: hero,
        name: [6],
      };
      const commit = (m: CreateHero) => create(world, rooms, hero, 1, m);
      expect(commit({ ...input, revision: crypto.randomUUID() }).reason).toBe("stale");
      expect(commit({ ...input, name: [255] }).reason).toBe("name");
      expect(!!accounts.list(id)[0]?.summary).toBe(false);
      let closed = 0;
      const token = required(accounts.signIn(code) ?? undefined);
      const viewer = new Browser(
        world,
        sessions,
        { hero, token, language: 1 },
        () => {},
        (code) => {
          closed = code;
        },
      );
      viewer.beginCreation(form, commit);
      accounts.signOut(token);
      viewer.receive(JSON.stringify(input));
      expect(closed).toBe(4001);
      expect(!!accounts.list(id)[0]?.summary).toBe(false);
      expect(commit(input).reason).toBeUndefined();
      expect(!!accounts.list(id)[0]?.summary).toBe(true);
      const room = required(rooms.open(hero));
      expect(room.seats[0]?.trip?.scene.type).toBe("event");
      expect(commit(input).reason).toBeUndefined();
      expect(commit({ ...input, id: crypto.randomUUID() }).reason).toBe("stale");
      expect(Bun.deepEquals(room, new Rooms(db, world.room).open(hero))).toBe(true);
      expect(db.query("SELECT id FROM creations").all()).toEqual([{ id: input.id }]);
      for (let tick = 0; tick < 3000; tick++) {
        const s = required(rooms.commit(room.revision, [], tick * 33)).room.seats[0];
        if (s?.showing?.state.message != null) break;
      }
      const held = required(rooms.open(hero)?.seats[0]);
      const layout = new FieldProjection(world.places).layout(held.map);
      for (const language of [1, 2, 3, 4, 5]) {
        const talk = new Talk(world, language);
        const line = required(talk.show(Hero.read(held.slot), held, layout, 1, 1));
        expect(validDialogue(line)).toBe(true);
        expect(line.page.text.length).toBeGreaterThan(0);
        const message = required(talk.show(Hero.read(held.slot), held, layout, 2, 2, true));
        expect(talk.answer(line.page.revision, "advance")).toBeUndefined();
        expect(talk.answer(message.page.revision, "advance")).not.toEqual({
          kind: "reply",
          choice: "continue",
        });
      }
      const decoder = new Decoder(new ArtReader(world.places.rom));
      const stages: (string | undefined)[] = [];
      let stageTick: number | undefined;
      let page: string | undefined;
      const resumed = new Browser(
        world,
        sessions,
        { hero, token: required(accounts.signIn(code) ?? undefined), language: 1 },
        (data) => {
          if (typeof data !== "string") {
            const { scene, field } = decoder.decode(data);
            stageTick = field?.stage?.tick;
            stages.push(scene.skip);
            page = scene.dialogue?.page.revision;
          }
        },
        () => {
          throw Error("unexpected disconnect");
        },
      );
      sessions.connect(resumed);
      expect(stages.at(-1)).toBe("before");
      expect(stageTick).toBe(required(held.showing?.stage).tick);
      expect(!!page).toBeTrue();
      for (let i = 0; i < 8 && page; i++)
        resumed.receive(JSON.stringify({ type: "advance", revision: page, id: `${page}_${i}` }));
      expect(page).toBeUndefined();
      resumed.receive(JSON.stringify({ type: "skip", stage: "after" }));
      expect(rooms.open(hero)?.fights[0]).toBeUndefined();
      resumed.receive(JSON.stringify({ type: "skip", stage: "before" }));
      expect(stages.at(-1)).toBeUndefined();
      expect(!!rooms.open(hero)?.fights[0]).toBe(true);
      resumed.stop();
    } finally {
      sessions.stop();
      db.close();
    }
  },
  30000,
);

compare(
  "watched and skipped openings offer the original battle party and only its manual commands",
  async () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const console = new Console(loadProgram(DQIX_ROM), { bootTime: 0 });
    await boot(console, async () => {});
    const revision = crypto.randomUUID();
    const input = {
      ...required(creation(world, revision, 1).defaults[0]).initial,
      type: "createHero" as const,
      id: crypto.randomUUID(),
      revision,
      name: [6],
    };
    const state = await finishCreation(console, input, () => true);
    if (!state || state === "name") throw Error("Missing original creation");
    console.restore(state.state);
    for (let i = 0; i < 2000 && opening(console) !== "before"; i++) console.frame({ buttons: 0 });
    expect(opening(console)).toBe("before");
    const summary = (p: Pick<BattlePrompt, "members" | "order">) => ({
      order: p.order,
      members: p.members
        .filter((m) => m.control !== "absent")
        .map(({ id, name, control, level }) => ({ id, name, control, level })),
    });
    const counts: number[] = [],
      matches: boolean[] = [];
    for (const skip of [true, false]) {
      const original = skip ? required(await finishOpening(console, "before", () => true)) : console.copy();
      for (let i = 0; i < 12000 && !battlePrompt(original); i++)
        original.frame({ buttons: i % 8 < 4 ? 1 : 0 });
      const expected = summary(required(battlePrompt(original) ?? undefined));
      expect(expected.members.length).toBe(2);
      const db = openDatabase(":memory:");
      try {
        const accounts = new Accounts(db),
          hero = required(accounts.create(accounts.provision().id)).id;
        const rooms = new Rooms(db, world.room);
        expect(create(world, rooms, hero, 1, { ...input, revision: hero }).reason).toBeUndefined();
        let room = required(rooms.open(hero));
        for (let i = 0; i < 12000 && !room.fights[0]; i++) {
          const showing = room.seats[0]?.showing;
          const action = skip
            ? ({ kind: "skip", stage: "before" } as const)
            : showing && showing.state.message !== null && !showing.state.closing && !showing.dismiss
              ? ({ kind: "reply", choice: "continue" } as const)
              : undefined;
          room = required(
            rooms.commit(
              room.revision,
              action
                ? [
                    {
                      hero,
                      request: {
                        type: "field",
                        id: String(i),
                        revision: room.revision,
                        choice: room.seats[0]?.choice ?? 0,
                        action,
                      },
                    },
                  ]
                : [],
              33 * i,
            ),
          ).room;
        }
        const actual = summary(
          required(orders(world, room, required(room.seats[0]), 1, revision).prompt ?? undefined),
        );
        counts.push(actual.members.length);
        matches.push(Bun.deepEquals(actual, expected));
      } finally {
        db.close();
      }
    }
    expect(counts).toEqual([2, 2]);
    expect(matches).toEqual([true, true]);
  },
  60000,
);

compare("browser menu offers expire on every change of Visit membership", () => {
  const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
  using t = harness(world.room, readFileSync(join(DQIX_PARTY_SAVES, "f0.sav")));
  const host = t.player("a"),
    guest = t.player("b"),
    other = t.player("c");
  t.sessions.disconnect(host.peer);
  const stream = new MenuStream();
  let state: MenuState | null = null;
  let reply: ActionReply | undefined;
  const peer = new Browser(
    world,
    t.sessions,
    { hero: host.id, token: host.peer.token, language: 1 },
    (data) => {
      if (typeof data !== "string") return;
      const message = JSON.parse(data);
      if (message.type !== "menuOffer" && message.type !== "actionReply") return;
      const update = stream.receive(message);
      state = update.state;
      if (update.type === "actionReply") reply = update;
    },
    () => {
      throw Error("unexpected close");
    },
  );
  t.sessions.connect(peer);
  peer.receive(JSON.stringify({ type: "menus" }));
  const offer = () => required(state ?? undefined).revision;
  for (const change of [
    () => t.sessions.join(host.id, guest.id),
    () => t.sessions.join(host.id, other.id),
    () => t.sessions.leave(guest.id),
    () => t.sessions.leave(host.id),
  ]) {
    const revision = offer();
    change();
    expect(offer()).not.toBe(revision);
    reply = undefined;
    peer.receive(
      JSON.stringify({ type: "menu", revision, id: crypto.randomUUID(), action: { kind: "openMenu" } }),
    );
    expect(required<ActionReply>(reply).reason).toBe("stale");
    expect(host.seat().menu).toBeUndefined();
  }
  peer.stop();
});
compare(
  "each Visit browser shows only its own map, roster and pending fight",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    using t = harness(world.room, readFileSync(join(DQIX_PARTY_SAVES, "f0.sav")));
    const host = t.player("a"),
      guest = t.player("b"),
      other = t.player("c", importCard(readFileSync(join(DQIX_PARTY_SAVES, "1.sav"))).hero.map);
    t.sessions.join(host.id, guest.id);
    t.sessions.join(host.id, other.id);
    const room = host.open();
    const a = required(room.seats[0]),
      b = required(room.seats[1]),
      c = required(room.seats[2]);
    c.trip = required(c.home?.trip ?? undefined);
    c.map = c.trip.place.id;
    expect(c.map).not.toBe(a.map);
    function viewer(s: Seat) {
      const decoder = new Decoder(new ArtReader(world.places.rom));
      const updates: BattleUpdate[] = [];
      const frames: ReturnType<Decoder["decode"]>[] = [];
      const viewer = new Browser(
        world,
        t.sessions,
        { hero: s.hero, token: "", language: 1 },
        (data) => {
          if (typeof data !== "string") frames.push(decoder.decode(data));
          else {
            const m = JSON.parse(data);
            if (m.type === "battlePrompt") updates.push(m);
          }
        },
        () => {
          throw Error("unexpected close");
        },
      );
      return {
        updates,
        frames,
        show() {
          viewer.present(room, s);
          return required(frames.at(-1)?.field);
        },
        [Symbol.dispose]() {
          viewer.stop();
        },
      };
    }
    using first = viewer(a),
      second = viewer(b),
      third = viewer(c);
    const trip = required(a.trip ?? undefined);
    const group = required(
      encounterGroups(world.places.encounters, a.map, Hero.read(a.slot).story).find((g) =>
        g.monsters.some((m) => !m.extra && world.places.species.has(m.id)),
      ),
    );
    const m = required(group.monsters.find((m) => !m.extra && world.places.species.has(m.id)));
    const foe = appear({
      point: trip.leader,
      yaw: 0,
      node: trip.node,
      group: group.id,
      monster: m.id,
      scale: m.scale,
    });
    trip.monsters = [{ ...foe, state: 1, alpha: 31, slot: 0, wall: null }];
    expect(second.show().facts.actors.some((actor) => actor.id === "monster/0")).toBeTrue();
    expect(third.show().facts.place.id).toBe(c.map);
    expect(third.show().facts.actors.some((actor) => actor.id === "monster/0")).toBeFalse();
    function begin(s: Seat) {
      s.challenge = { monster: m.id };
      const f = startFight(
        [s],
        s,
        required(world.room.field.combat ?? undefined),
        1n,
        room.fights.length + 1,
      );
      room.fights.push(f);
      return f;
    }
    a.showing = { state: script(call(405, 2, 0, 1)).state, shared: true, stage: { tick: 19 } };
    a.audience = [b.hero, c.hero];
    expect(second.show().stage?.tick).toBe(19);
    expect(third.show().stage).toBeUndefined();
    a.audience = [];
    expect(second.show().stage).toBeUndefined();
    delete a.showing;
    delete a.audience;
    const f = begin(a);
    expect(first.show().locked).toBeTrue();
    expect(first.updates[0]?.prompt?.order).toEqual([0]);
    const held = first.updates[0]?.prompt?.revision;
    expect(second.show().locked).toBeFalse();
    expect(second.updates).toHaveLength(0);
    const visitor = Hero.read(b.slot);
    visitor.dayTimer = world.places.cycle.night;
    b.slot = visitor.seal();
    required(b.trip ?? undefined).place.time = world.places.cycle.day;
    const guestFight = begin(b);
    expect(formation(world, room, 1, guestFight).begin.period).toBe(2);
    expect(second.show().locked).toBeTrue();
    expect(second.updates[0]?.prompt?.order).toEqual([required(b.home?.party)]);
    expect(first.show().map).toBeFalse();
    expect(first.updates.at(-1)?.prompt?.revision).toBe(held);
    expect(first.updates.at(-1)?.facts).toEqual([]);
    expect(third.show().map).toBeTrue();
    expect(third.updates).toHaveLength(0);
    room.fights.splice(room.fights.indexOf(f), 1);
    trip.pending = null;
    expect(first.show().map).toBeTrue();
    expect(first.updates.at(-1)?.facts).toBeNull();
    expect(second.show().map).toBeFalse();
    expect(second.updates.at(-1)?.prompt?.order).toEqual([required(b.home?.party)]);
    required(b.trip ?? undefined).pending = null;
    a.challenge = { monster: m.id };
    room.fights = [startFight([a, b], a, required(world.room.field.combat ?? undefined), 1n, 3)];
    for (const [seat, local, remote] of [
      [a, 0, required(b.home?.party)],
      [b, required(b.home?.party), 0],
    ] as const) {
      using peer = viewer(seat);
      expect(peer.show().locked).toBeTrue();
      const prompt = required(peer.updates.at(-1)?.prompt ?? undefined);
      expect(prompt.order).toEqual([local]);
      expect(
        peer.frames
          .at(-1)
          ?.scene.vitals?.members.filter((m) => m.hero)
          .map((m) => m.id),
      ).toEqual([local]);
      const actor = required(prompt.members.find((x) => x.id === remote));
      expect(actor.control).toBe("remote");
      expect(actor.attack).toBeUndefined();
      expect(actor.defend).toBeUndefined();
      expect(actor.coup).toBeUndefined();
      expect(actor.setup).toBeUndefined();
      expect([actor.items, actor.abilities, actor.spells]).toEqual([[], [], []]);
    }
  },
  30000,
);

compare(
  "a nearby Hero becomes one Visit body and blocking hides the body and card",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    using t = harness(world.room, readFileSync(join(DQIX_PARTY_SAVES, "f0.sav")));
    function browser() {
      const account = t.player(crypto.randomUUID());
      t.sessions.disconnect(account.peer);
      const decoder = new Decoder(new ArtReader(world.places.rom));
      let picture: ReturnType<Decoder["decode"]> | undefined;
      const events: RoomMessage[] = [];
      const peer = new Browser(
        world,
        t.sessions,
        { ...account.peer, language: 1 },
        (data) => {
          if (typeof data === "string") events.push(JSON.parse(data));
          else picture = decoder.decode(data);
        },
        account.peer.close,
      );
      t.sessions.connect(peer);
      peer.receive(JSON.stringify({ type: "online" }));
      return {
        peer,
        show() {
          const room = account.open();
          peer.present(room, required(room.seats.find((s) => s.hero === peer.hero)));
          const { field, scene } = required(picture);
          const facts = required(field).facts;
          return {
            scene,
            facts,
            people: facts.actors.filter((a) => a.body.kind === "ghost" || a.body.kind === "guest"),
          };
        },
        inspect(id: string) {
          peer.receive(JSON.stringify({ type: "inspect", id }));
          return required(events.at(-1));
        },
        [Symbol.dispose]() {
          peer.stop();
        },
      };
    }
    using host = browser(),
      guest = browser();
    const seen = host.show();
    expect(seen.people.length).toBe(1);
    const ghost = required(seen.people[0]);
    expect(ghost.body.kind).toBe("ghost");
    expect(Object.keys(ghost).sort()).toEqual(["activity", "body", "height", "id", "x", "y", "yaw", "z"]);
    expect(Object.keys(ghost.body).sort()).toEqual(["kind", "look", "steering"]);
    expect(guest.peer.figure("elsewhere")).toBeUndefined();
    const own = host.inspect(host.peer.hero);
    expect(own.type === "card" && Array.isArray(own.collection?.maps)).toBeTrue();
    const card = host.inspect(guest.peer.hero);
    expect(card.type === "card" && card.collection && Object.keys(card.collection.maps).sort()).toEqual([
      "cleared",
      "held",
    ]);
    t.sessions.join(host.peer.hero, guest.peer.hero);
    for (const [viewer, visitor] of [
      [host, guest],
      [guest, host],
    ] as const) {
      const { people, scene, facts } = viewer.show();
      expect(people.length).toBe(1);
      expect(people[0]?.body.kind).toBe("guest");
      expect(people[0]?.id).not.toBe(facts.leader);
      expect(scene.visitors?.[Number(people[0]?.id.slice(6))] === visitor.peer.hero).toBeTrue();
      expect(scene.vitals?.members.map((m) => m.hero)).toEqual([true, false]);
    }
    t.sessions.leave(guest.peer.hero);
    expect(host.show().people[0]?.body.kind).toBe("ghost");
    host.peer.receive(JSON.stringify({ type: "protect", mode: "block", id: guest.peer.hero }));
    expect(host.show().people.length).toBe(0);
    expect(guest.show().people.length).toBe(0);
    const refused = host.inspect(guest.peer.hero);
    expect(refused.type === "notice" && refused.inspection === guest.peer.hero).toBeTrue();
  },
  30000,
);
