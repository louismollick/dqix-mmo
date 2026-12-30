import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import type { FieldAction } from "@dqix/wire/room";
import type { Round } from "@dqix/world/battle/record";
import { award, count, following, readMap, record } from "@dqix/world/grotto/maps";
import { finishBoss, resume } from "@dqix/world/grotto/visit";
import { Hero, slotSize } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { harness } from "./harness.ts";
import { loadRules } from "./strides.ts";

const { DQIX_ROM: path, DQIX_GROTTO: root } = process.env;
if (!path || !process.env.DQIX_STORY_TRIAL || !root) test.skip("Visit grotto", () => {});
else {
  const { loaded, lib } = loadRules(path);
  const combat = required(loaded.field.combat ?? undefined),
    caves = combat.caves;
  const dir = join(root, "../joined-boss-2");
  const input: {
    seats: string[];
    round: Pick<
      Round,
      | "publicSeed"
      | "turns"
      | "experience"
      | "gold"
      | "experienceMultiplier"
      | "goldMultiplier"
      | "records"
      | "defeated"
    >;
    actors: { hp: number; mp: number; status: number; alive: number }[];
    offer: boolean;
  } = JSON.parse(read(join(dir, "visit.json"), "utf8"));
  const cards = input.seats.map((s) => Buffer.from(s, "base64"));
  const original = required(cards[0]);
  function setup(regular: boolean, four = true, full = false) {
    const t = harness(loaded, original, true),
      card = new Uint8Array(original);
    const h = importCard(card).hero;
    h.grottoResume.fill(0);
    if (regular) {
      h.treasureMaps.fill(0);
      award(caves.lib, h, 1234567n, { kind: "regular", quality: 221, seed: 44 });
    }
    const e = caves.lib.entrance(readMap(h, 0).location);
    h.map = e.map;
    h.setPosition({ ...e.point, facing: 0 });
    card.set(h.seal(), slotSize);
    const guestCard = new Uint8Array(required(cards[1]));
    if (full) {
      const guest = importCard(guestCard).hero;
      for (let i = count(guest); i < 99; i++)
        award(caves.lib, guest, BigInt(100000 + i), { kind: "regular", quality: 221, seed: i + 1 });
      guestCard.set(guest.seal(), guest.quick ? slotSize : 0);
    }
    const host = t.player("a", e.map, card),
      guest = t.player("b", e.map, guestCard);
    t.sessions.join(host.id, guest.id);
    const guests = [guest];
    if (four)
      for (const id of ["c", "d"]) {
        const other = t.player(id, e.map, required(cards[1]));
        guests.push(other);
        t.sessions.join(host.id, other.id);
      }
    const revision = host.open().revision;
    let id = 0;
    function act(p: typeof host, action: FieldAction, refused = false) {
      const key = String(++id);
      p.send({ type: "field", revision, id: key, action });
      expect(required(t.rooms.receipt(p.id, key)).reason).toBe(refused ? "choice" : undefined);
    }
    act(guest, { kind: "followMap", index: 0 }, true);
    if (following(h) < 0) act(host, { kind: "followMap", index: 0 });
    host.edit((trip) => Object.assign(trip.leader, e.point));
    if (readMap(h, 0).state === "undiscovered") act(host, { kind: "enterMap" });
    act(host, { kind: "enterMap" });
    const level = () => caves.level(Hero.read(host.seat().slot), required(host.trip().grotto));
    return { ...t, host, guest, guests, act, level, revision };
  }
  for (const regular of [true, false])
    test(`opening an underground quick return grounds the party before movement (regular ${regular})`, () => {
      using t = setup(regular);
      const h = Hero.read(t.host.seat().slot);
      const pos = required(h.position ?? undefined);
      h.setPosition({ ...pos, y: pos.y + 0x1000 });
      const direct = Hero.read(h.seal());
      const expected = required(resume(caves.lib, direct) ?? undefined);
      const trip = required(loaded.field.open(h, { seed: 7, hi: 3, lo: 5 }) ?? undefined);
      expect(trip.grotto).toEqual(expected.visit);
      expect(trip.place.id).toBe(expected.area.place.id);
      expect(trip.leader).toMatchObject({ x: pos.x, z: pos.z, y: required(direct.position ?? undefined).y });
      expect(Buffer.compare(h.seal(), direct.seal())).toBe(0);
      expect(trip.people).toHaveLength(0);
    });
  test("the host owns the floor, a visitor can reach the stairs, and the same box cannot pay twice", () => {
    using t = setup(true);
    const { host, guest, act } = t;
    const before = Hero.read(guest.seat().slot);
    expect(guest.trip().grotto).toBeUndefined();
    act(guest, { kind: "enterMap" }, true);
    const menu = (kind: "openMenu" | "closeMenu") =>
      guest.send({ type: "menu", action: { kind }, revision: guest.open().revision, id: kind });
    menu("openMenu");
    const prior = guest.trip();
    t.advance();
    expect(guest.trip().tick).toBe(prior.tick);
    expect(host.trip().tick).toBeGreaterThan(prior.tick);
    act(host, { kind: "up" }, true);
    menu("closeMenu");
    let opened = false;
    for (let floor = 1; floor <= 16; floor++) {
      const a = t.level();
      if (a.kind === "boss") break;
      expect(a.floor.number).toBe(floor);
      const index = a.floor.chests.findIndex((c) => c.loot.type !== 3);
      if (!opened && index >= 0) {
        const { point } = required(a.floor.chests[index]);
        host.edit((trip) => Object.assign(trip.leader, point, { z: point.z - 4096, yaw: 0 }));
        act(guest, { kind: "chest", index }, true);
        act(host, { kind: "chest", index });
        const saved = host.seat().slot;
        act(host, { kind: "chest", index }, true);
        expect(Buffer.compare(saved, host.seat().slot)).toBe(0);
        opened = true;
      }
      const walker = required(t.guests[floor % t.guests.length]);
      walker.edit((trip) => Object.assign(trip.leader, a.floor.down.point));
      t.sessions.disconnect(walker.peer);
      t.advance();
      t.sessions.connect(walker.peer);
      walker.send({ type: "online" });
      expect(host.open().seats.every((s) => s.map === walker.seat().map)).toBeTrue();
      expect(host.trip().grotto?.number).toBe(floor + 1);
      expect(host.seat().map).toBe(guest.seat().map);
    }
    expect(opened).toBeTrue();
    expect(t.level().kind).toBe("boss");
    act(host, { kind: "up" });
    expect(t.level().kind).toBe("floor");
    expect(Buffer.compare(before.grottoResume, Hero.read(guest.seat().slot).grottoResume)).toBe(0);
  });
  for (const [four, full] of [
    [false, false],
    [true, false],
    [false, true],
  ] as const)
    test(`the boss offer is the host's, settlement and ${four ? 4 : 2} separate rewards survive retry (full book ${full})`, () => {
      using t = setup(false, four, full);
      const { host, guest, revision, act } = t;
      const a = t.level();
      if (a.kind !== "boss") throw Error("Expected boss");
      act(host, { kind: "examine" }, true);
      host.edit((trip) => Object.assign(trip.leader, a.point, { z: a.point.z + 12288 }));
      act(host, { kind: "examine" });
      const state = host.open(),
        fight = required(state.fights[0]),
        b = fight.battle;
      const heroes = state.seats.map((s) => Hero.read(s.slot));
      Object.assign(b.round, input.round);
      // The captured pair gives the two extra visitors their guest's finishing stats.
      b.alive = heroes.map((_, i) => {
        const { alive, ...stats } = required(input.actors[i] ?? input.actors[1]);
        Object.assign(required(b.round.actors[i]), stats);
        return alive;
      });
      b.localTurns = b.alive.slice(); // One member per console in this recording.
      b.result = { turns: b.round.turns, outcome: "victory", script: 1, lead: a.monster };
      fight.phase = "recap";
      t.db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([fight]), revision);
      const expected = finishBoss(
        caves.lib,
        lib,
        heroes,
        required(host.trip().grotto),
        b,
        combat.quests,
        input.offer,
        3351400n,
      );
      const recap = { type: "recap", revision, prompt: fight.prompt, id: "done" };
      guest.send({ ...recap, id: "wrong", offer: true });
      expect(t.rooms.receipt("b", "wrong")?.reason).toBe("choice");
      host.send({ ...recap, offer: input.offer });
      expect(guest.open().fights[0]?.answers[0]?.seat).toBe(0);
      for (const p of t.guests.toReversed()) {
        p.send(recap);
        t.sessions.disconnect(p.peer);
        t.sessions.connect(p.peer);
        p.send({ type: "online" });
        p.send(recap);
      }
      const rewards = required(host.open().fights[0]);
      expect(rewards.phase).toBe("rewards");
      for (const player of [host, ...t.guests]) {
        player.send({
          type: "reward",
          action: { kind: "defer" },
          revision,
          id: "finish",
          prompt: rewards.prompt,
        });
      }
      const final = host.open();
      expect(final.fights[0]).toBeUndefined();
      for (const [i, s] of final.seats.entries()) {
        const h = Hero.read(s.slot),
          old = required(heroes[i]);
        expect(Buffer.compare(s.slot, required(expected.result.participants[i]).hero.seal())).toBe(0);
        expect(count(h)).toBe(Math.min(99, count(old) + 1));
        if (i) expect(Buffer.compare(record(h, 0), record(old, 0))).toBe(0);
        else expect(readMap(h, 0).state).toBe("cleared");
      }
      if (full) {
        const pending = required(guest.seat().pendingMap);
        expect(pending.length).toBe(28);
        t.sessions.disconnect(guest.peer);
        const turn = required(host.events.findLast((e) => e.type === "roster")).continueTurn;
        expect(turn).toBeTruthy();
        host.send({ type: "continue", turn });
        expect(guest.open().seats).toHaveLength(1);
        expect(guest.seat().pendingMap).toEqual(pending);
        t.sessions.connect(guest.peer);
        const home = guest.open();
        const index = following(Hero.read(guest.seat().slot)) === 0 ? 1 : 0;
        guest.send({
          type: "field",
          id: "keep",
          revision: home.revision,
          action: { kind: "replaceMap", index },
        });
        expect(guest.seat().pendingMap).toBeUndefined();
        expect([...record(Hero.read(guest.seat().slot), 98)]).toEqual(pending);
        return;
      }
      act(host, { kind: "examine" }, true);
    });
}
