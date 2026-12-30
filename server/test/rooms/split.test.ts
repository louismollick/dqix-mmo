import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join as path } from "node:path";
import type { Point } from "@dqix/rom/contact";
import { buttonYaw } from "@dqix/rom/walk";
import { calendar } from "@dqix/world/counters";
import { closed, looted, lootFlag } from "@dqix/world/field/loot";
import { reduce } from "@dqix/world/field/map";
import { enterScene } from "@dqix/world/field/scene";
import { area, blockers, ground, walk } from "@dqix/world/field/trip";
import type { Seeds } from "@dqix/world/fields";
import { fightFor, fightView } from "@dqix/world/fights";
import { Bits, Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { alone, type Choice, join, returnHome, step } from "@dqix/world/room";
import { importCard } from "@dqix/world/save";
import { restore } from "../../../world/test/restore.ts";
import { harness } from "./harness.ts";
import { linkedDraws, type Schedule, type Trace } from "./split-random.ts";
import { loadRules } from "./strides.ts";

type Run = {
  cards: string[];
  boot: number;
  loot?: { id: number; kind: string };
  from?: number;
  until?: number;
  steps: {
    ticks: number;
    buttons: number[];
    place?: Point[];
    menu?: "open" | "close";
    mark?: string;
    reload?: boolean;
  }[];
};
type Sample = {
  map: number;
  flag?: boolean;
  closed?: boolean;
  roll?: number[];
  gold: number;
  items: Record<string, number>;
  ready: boolean;
  menu: boolean;
  battle: boolean;
  slot: number;
  pose: number[];
  xp: number;
};
type Observations = { slot: number; samples: { mark: string; seats: Sample[] }[] };
const { DQIX_JOINED_TRIAL: dir, DQIX_ROM: rom, DQIX_STORY_TRIAL: story } = process.env;
if (!dir || !rom || !story) test.skip("split Visits", () => {});
else {
  const { data, loaded } = loadRules(rom);
  const { field } = loaded;
  const runs = path(dir, "../split-visits-1");
  const linked = path(dir, "../split-join-3");
  const flags: { host: string; guest: string }[] = JSON.parse(
    readFileSync(path(linked, "flag-inputs.json"), "utf8"),
  );
  const observed: { joined: string; home: string }[] = JSON.parse(
    readFileSync(path(linked, "flag-observed.json"), "utf8"),
  );
  const pot: {
    id: number;
    amount: number;
    away: number;
    cases: { name: string; steps: ("join" | "leave" | number | number[])[] }[];
  } = JSON.parse(readFileSync(path(linked, "pot-inputs.json"), "utf8"));
  const payouts: { i: number; was: boolean; paid: number; spent: boolean[] }[][] = JSON.parse(
    readFileSync(path(linked, "pot-observed.json"), "utf8"),
  );
  const cards: Run = JSON.parse(readFileSync(path(runs, "pot-host.inputs.json"), "utf8"));
  function solo(i: number, bits: string) {
    const h = importCard(Buffer.from(required(cards.cards[i]), "base64")).hero;
    h.flags.bytes.set(Buffer.from(bits, "base64"));
    return alone(String(i), h.seal());
  }
  // Opposite starting values on the two machines expose both copying and clearing.
  for (const [from, to] of [
    [0, 0x388],
    [0x388, 0x38e],
    [0x38e, 0x776],
    [0x776, 0x79e],
    [0x79e, 0xa5a],
    [0xa5a, 0x11a0],
  ] as const)
    test(`two consoles, Visit flags ${from} to ${to - 1} on arrival and return`, () => {
      expect(flags).toHaveLength(2);
      for (const [i, row] of flags.entries()) {
        const host = solo(0, row.host),
          visitor = solo(1, row.guest);
        // The probe runs before discovering the Wings. Check the real
        // joined card, including that one additional discovery bit.
        const wings = 0xc76 + required(data.items.get(0x5612)).obtained;
        const guest = required(join(host, visitor, true, data.items, field).seats[1]);
        const recorded = required(observed[i]);
        const joined = new Bits(Buffer.from(recorded.joined, "base64"));
        joined.set(wings);
        for (const [h, expected] of [
          [Hero.read(guest.slot), joined],
          [Hero.read(returnHome(guest, data.items).slot), new Bits(Buffer.from(recorded.home, "base64"))],
        ] as const) {
          const bits = h.flags;
          for (let n = from; n < to; n++) expect(bits.has(n), `flag ${n}`).toBe(expected.has(n));
        }
      }
    });
  function playPot(route: (typeof pot.cases)[number], reconnect: boolean, follow = false) {
    const card = (i: number) => Buffer.from(required(cards.cards[i]), "base64");
    using t = harness(loaded, card(0), reconnect);
    const host = t.player("0"),
      guest = t.player("1", undefined, card(1));
    const follower = follow ? t.player("2", undefined, card(1)) : undefined;
    const home = host.seat().map;
    const player = (i: number) => required([host, guest][i]);
    const result: (typeof payouts)[number] = [];
    for (const action of route.steps) {
      if (action === "leave") {
        expect(t.sessions.leave(guest.id)).toBeTrue();
        continue;
      }
      if (action === "join") {
        t.sessions.join(host.id, guest.id);
        if (follower) t.sessions.join(host.id, follower.id);
        continue;
      }
      if (Array.isArray(action)) {
        // A single batch crosses both doors in the same field update.
        const maps = action.map((i) => (player(i).seat().map === home ? pot.away : home));
        for (const [j, i] of action.entries()) {
          const map = required(maps[j]);
          const { point, yaw } = area(data, map).layout.start;
          player(i).edit((trip) => {
            trip.pending = {
              kind: "travel",
              arrival: { map, entry: 0, option: 0, point, yaw, companions: [point] },
            };
          });
        }
        if (follower && action.includes(0)) {
          const { hero, slot, ...seat } = host.seat();
          seat.audience = [follower.id];
          t.db.query("UPDATE room_seats SET place=? WHERE hero=?").run(JSON.stringify(seat), hero);
        }
        if (reconnect) t.sessions.disconnect(guest.peer);
        t.advance();
        if (reconnect) t.sessions.connect(guest.peer);
        for (const [j, i] of action.entries()) expect(player(i).seat().map).toBe(required(maps[j]));
        if (follower) {
          expect(follower.seat().map).toBe(host.seat().map);
          expect(follower.trip().broken).toEqual(host.trip().broken);
        }
        if (action.length === 2 && maps.includes(home) && maps.includes(pot.away))
          expect(player(required(action[maps.indexOf(home)])).trip().broken).toContain(pot.id);
        if (host.seat().map === guest.seat().map) expect(guest.trip().broken).toEqual(host.trip().broken);
        continue;
      }
      const actor = player(action);
      const before = Hero.read(actor.seat().slot);
      const at = actor.trip().loot.findIndex((c) => c.id === pot.id && c.kind === "pot");
      const c = required(actor.trip().loot[at]);
      actor.edit((trip) => {
        required(trip.loot[at]).loot = { type: 1, value: pot.amount };
        if (!trip.broken.includes(c.id)) trip.pending = { kind: "breaking", index: at };
      });
      t.advance();
      result.push({
        i: action,
        was: before.flags.has(lootFlag(c)),
        paid: Hero.read(actor.seat().slot).gold - before.gold,
        spent: host
          .open()
          .seats.slice(0, 2)
          .map((s) => looted(Hero.read(s.slot), c)),
      });
      t.advance();
      expect(Hero.read(actor.seat().slot).gold - before.gold).toBe(required(result.at(-1)).paid);
    }
    return result;
  }
  for (const [index, route] of pot.cases.entries()) {
    test(`two consoles, spent pot ${route.name}`, () => {
      for (const reconnect of [false, true])
        expect(playPot(route, reconnect)).toEqual(required(payouts[index]));
    });
    if (route.name.includes("-"))
      test(`a scene follower crosses with the host during ${route.name}`, () => {
        expect(playPot(route, true, true)).toEqual(required(payouts[index]));
      });
  }
  function recorded(name: string): (Trace & { important: Record<string, Record<string, number>> })[] {
    return JSON.parse(readFileSync(path(runs, "../split-random-4", `${name}.observed.json`), "utf8"));
  }
  function trial(name: string, bonus = 0) {
    const run: Run = JSON.parse(readFileSync(path(runs, `${name}.inputs.json`), "utf8"));
    const random: (Seeds & Schedule & { entries: number[] })[] = JSON.parse(
      readFileSync(path(runs, "../split-random-4", `${run.from ? "menu-fight" : name}.inputs.json`), "utf8"),
    );
    function open(index: number) {
      const h = importCard(Buffer.from(required(run.cards[index]), "base64")).hero;
      const r = required(random[index]);
      if (name === "chapter" && !index) {
        const start = alone(String(index), h.seal());
        const host = required(start.seats[0]);
        const pos = required(h.position ?? undefined);
        const a = area(data, h.map);
        const script = required(field.desks).script(a, host, { size: h.order.length, visiting: false });
        host.trip = enterScene(
          h,
          data,
          a,
          {
            random: { seed: required(r.entries[0]) },
            field: { hi: r.hi, lo: r.lo },
            tick: 0,
            clock: { index: 0, seconds: 60 },
            repel: null,
            cooldown: 0,
          },
          script,
          { type: "travel", map: h.map, entry: 0, mode: 0 },
          calendar(run.boot * 1000),
          { point: pos, yaw: pos.facing, entry: 0 },
        ).trip;
        host.slot = h.seal();
        return start;
      }
      const t = required(field.open(h, { ...r, seed: required(r.entries[0]) }) ?? undefined);
      // The visitor’s recorded first load is the transfer to the host.
      if (index) t.random.seed = required(r.entries[0]);
      return alone(String(index), h.seal(), t);
    }
    let room = join(open(0), open(1), true, data.items, field);
    const seat = (i: number) => required(room.seats[i]);
    const trip = (i: number) => required(seat(i).trip ?? undefined);
    const hero = (i: number) => Hero.read(seat(i).slot);
    for (const [i, r] of random.entries()) {
      trip(i).random.seed = r.seed;
      if (run.loot) {
        const h = hero(i);
        h.spots.set(r.spots);
        seat(i).slot = h.seal();
      }
    }
    let tick = 0,
      cursor = 0;
    function act(actions: Choice[], frame = false) {
      const change = step(
        room,
        actions,
        run.boot * 1000 + Math.floor((tick * 1000) / 60),
        field,
        frame,
        cursor,
      );
      room = change.room;
      cursor += change.events.length;
      return change.events;
    }
    function restoreRoom() {
      room = {
        fights: restore(room.fights),
        seats: room.seats.map(({ slot, ...s }) => ({ ...restore(s), slot: Hero.read(slot).seal() })),
      };
    }
    function* disconnect() {
      using t = harness(loaded, Buffer.from(required(run.cards[0]), "base64"));
      const host = t.player("0"),
        guest = t.player("1", undefined, Buffer.from(required(run.cards[1]), "base64"));
      t.sessions.join("0", "1");
      const revision = host.open().revision;
      t.db
        .query("UPDATE rooms SET fight=?,cursor=? WHERE revision=?")
        .run(JSON.stringify(room.fights), cursor, revision);
      for (const { hero, slot, ...s } of room.seats)
        t.db.query("UPDATE room_seats SET place=?,slot=? WHERE hero=?").run(JSON.stringify(s), slot, hero);
      t.sessions.disconnect(guest.peer);
      yield "drop";
      if (run.until === run.from) t.sessions.connect(guest.peer);
      else for (let i = 0; i < required(run.until) - required(run.from); i += 2) t.advance();
      room = host.open();
      yield "reconnect";
      if (run.until !== run.from) t.sessions.connect(guest.peer);
      for (let i = 0; i < 14; i++) t.advance();
      const saved = guest.open();
      cursor = saved.cursor;
      room = saved;
      yield "active";
    }
    const starts: { tick: number; members: number[] }[] = [];
    const exits: string[] = [];
    function* replay() {
      let acknowledge = false;

      using link = run.loot ? linkedDraws(data, random, trip, hero) : undefined;
      yield "start";
      for (const row of run.steps) {
        if (row.place) {
          for (const [i, point] of row.place.entries())
            Object.assign(trip(i).leader, point, { yaw: 0, target: 0 });
          // Stage both pads on the same exit. Carry the live generator through
          // the transfer, including the original console’s loading interval.
          if (Bun.deepEquals(row.place[0], row.place[1])) {
            for (const i of random.keys()) {
              const h = hero(i),
                t = trip(i),
                a = area(data, t.place.id);
              walk(h, t, a, ground(h, data, a, t), blockers(h, t), { yaw: null }, undefined, {
                ticks: 2,
                ms: 33,
              });
              expect(t.pending?.kind).toBe("travel");
              required(link).transfer(i, tick);
            }
          }
        }
        if (row.menu)
          act([
            { hero: "1", kind: "menu", action: { kind: row.menu === "open" ? "openMenu" : "closeMenu" } },
          ]);
        for (let n = 0; n < row.ticks; n++, tick++) {
          if (tick === run.from) yield* disconnect();
          if (tick % 2 || (run.until !== undefined && tick >= required(run.from) && tick < run.until + 28))
            continue;
          const actions: Choice[] = [];
          for (const [i, key] of row.buttons.entries()) {
            if (key & 240)
              actions.push({ hero: String(i), kind: "walk", direction: reduce(buttonYaw(key)), steps: 1 });
            if (key & 1 && n < 2) {
              const hero = String(i);
              const f = fightFor(room, hero);
              if (f) {
                // Native A presses also advance battle cinematics. Keep
                // the result open until the recording ends that sequence.
                if (f.phase === "rewards" && name !== "chapter") {
                  acknowledge = true;
                  continue;
                }
                if (bonus && f.phase === "rewards") {
                  f.battle.round.gold = bonus;
                  f.battle.round.goldMultiplier = 1;
                }
                const v = fightView(f, f.heroes.indexOf(hero));
                if (!v.waiting) continue;
                const base = { prompt: f.prompt, revision: "visit", id: String(tick) };
                actions.push({
                  kind: "fight",
                  hero,
                  request:
                    f.phase === "rewards"
                      ? { ...base, type: "reward", action: { kind: "defer" } }
                      : f.phase === "recap"
                        ? { ...base, type: "recap" }
                        : {
                            ...base,
                            type: "submitTurn",
                            commands: v.members.map((member) => ({
                              member,
                              kind: "attack",
                              target: required(v.enemies[0]),
                            })),
                          },
                });
              } else if (seat(i).showing) {
                actions.push({ hero, kind: "field", action: { kind: "reply", choice: "continue" } });
              } else if (name === "chapter" || run.loot)
                actions.push({ hero, kind: "field", action: { kind: "examine" } });
            }
          }
          const fighting = room.seats.map((s) => !!fightFor(room, s.hero));
          act(actions, true);
          const f = room.fights[0];
          if (f && f.heroes.length > fighting.filter(Boolean).length && !f.returned)
            starts.push({ tick, members: f.battle.party.members.map((m) => m.id) });
          for (const [i, s] of room.seats.entries())
            if (fighting[i] && !fightFor(room, s.hero)) exits.push(s.hero);
        }
        if (row.mark === "end" && acknowledge) {
          const f = required(room.fights[0]);
          act([
            {
              hero: "0",
              kind: "fight",
              request: {
                type: "reward",
                id: "end",
                revision: "visit",
                prompt: f.prompt,
                action: { kind: "defer" },
              },
            },
          ]);
        }
        if (row.reload) restoreRoom();
        if (row.mark && !(row.mark === "reconnect" && run.from)) yield row.mark;
      }
      if (link) {
        const result = link.finish(tick);
        const observed = recorded(name);
        for (const [i, t] of result.entries()) {
          const original = required(observed[i]);
          expect(t.checks, "departure, arrival and final seed").toEqual(original.checks);
          expect(Bun.deepEquals(t.spawns, original.spawns), "every linked spawn timer and seed").toBeTrue();
          expect(Bun.deepEquals(t.draws, original.draws), "all field draws in caller order").toBeTrue();
        }
      }
    }
    return { run, seat, trip, hero, replay, starts, exits, room: () => room };
  }
  function expected(name: string) {
    const ref: Observations = JSON.parse(readFileSync(path(runs, `${name}.observed.json`), "utf8"));
    return (mark: string) => required(ref.samples.find((s) => s.mark === mark)).seats;
  }
  // Check both ordinary and key items, including unexpected IDs and duplicate stacks.
  function inventory(h: Hero, important = false) {
    const result: Record<number, number> = {};
    function add(id: number, count: number) {
      if (id > 0 && count) result[id] = (result[id] ?? 0) + count;
    }
    for (const { ids, counts } of important ? [h.importantBag] : [h.bag, h.equipmentBag])
      for (const [i, id] of ids.entries()) add(id, required(counts[i]));
    if (!important) for (const id of h.held(0)) add(id, 1);
    return result;
  }
  for (const kind of ["blue", "pot", "barrel"])
    for (const owner of ["host", "guest"]) {
      const name = `${kind}-${owner}`;
      test(`two consoles, ${name}, simultaneous exits and re-entry`, () => {
        const { run, trip, hero, replay } = trial(name);
        const sample = expected(name),
          trace = recorded(name);
        for (const mark of replay()) {
          if (
            mark === "away" ||
            mark === "back" ||
            mark.endsWith("Done") ||
            mark === "fresh" ||
            mark === "start"
          ) {
            for (const [i, s] of sample(mark).entries()) {
              const at = `${mark} player ${i}`;
              const h = hero(i),
                t = trip(i);
              expect(t.place.id, `${at} map`).toBe(s.map);
              expect(h.gold, `${at} gold`).toBe(s.gold);
              expect(inventory(h), `${at} inventory`).toEqual(s.items);
              expect(inventory(h, true), `${at} key items`).toEqual(
                required(required(trace[i]).important[mark]),
              );
              if (mark === "away") continue;
              const c = required(t.loot.find((c) => c.id === run.loot?.id && c.kind === kind));
              expect(looted(h, c), `${at} spent`).toBe(required(s.flag));
              if (kind === "blue") expect(closed(h, c, t.lids), `${at} lid`).toBe(required(s.closed));
              if (s.roll)
                expect(Bun.deepEquals([c.loot.type, c.loot.value], s.roll), `${at} roll`).toBeTrue();
            }
          }
        }
      });
    }

  for (const name of ["menu-town", "menu-exit", "menu-fight", "absent", "resume"]) {
    test(`two consoles, ${name} beside an open menu`, () => {
      const { seat, trip, replay, room, hero } = trial(name);
      const sample = expected(name);
      const old = structuredClone(trip(1));
      const host = structuredClone(trip(0).leader);
      let roaming = "",
        time = 0;
      for (const mark of replay()) {
        const [h, g] = sample(mark);
        const here = required(g),
          at = trip(1);
        expect(!!seat(1).menu, mark).toBe(here.menu);
        expect(seat(1).home?.party, mark).toBe(here.slot);
        expect(seat(1).map, mark).toBe(here.map);
        expect(hero(1).gold, mark).toBe(here.gold);
        expect(!!fightFor(room(), "1"), mark).toBe(here.battle);
        if (here.menu) expect(at.leader, mark).toEqual(old.leader);
        if (mark === "walk") expect(Bun.deepEquals(host, trip(0).leader)).toBeFalse();
        if (mark === "moved") expect(Bun.deepEquals(at.leader, old.leader)).toBeFalse();
        if (mark === "enter") {
          roaming = JSON.stringify(at.monsters);
          time = at.place.time;
        }
        if (mark === "reconnect" || mark === "drop" || mark === "active" || mark === "end") {
          expect(!!fightFor(room(), "0"), mark).toBe(required(h).battle);
          expect(seat(0).map, mark).toBe(required(h).map);
          if (mark === "reconnect" && name === "menu-town")
            expect(Bun.deepEquals(old.people, at.people)).toBeFalse();
          if (mark === "reconnect" && name === "menu-fight") {
            expect(JSON.stringify(at.monsters) === roaming).toBeFalse();
            expect(at.place.time).not.toBe(time);
          }
        }
      }
    });
  }
  // The recorded fight awards no gold. Exercise its settlement a second
  // time with a known award so a missing or doubled guest share is visible.
  test("chapter audience receives one nonzero gold award per participant", () => {
    const { hero, replay } = trial("chapter", 67);
    const before = [hero(0).gold, hero(1).gold];
    Array.from(replay());
    expect([hero(0).gold, hero(1).gold]).toEqual(before.map((n) => n + 67));
  });
  test("two consoles, chapter audience enters in order and receives personal rewards", () => {
    const { starts, exits, hero, seat, replay, room } = trial("chapter");
    const sample = expected("chapter");
    for (const mark of replay()) {
      expect(seat(1).home?.party).toBe(required(sample(mark)[1]).slot);
      if (mark === "dialogue2") {
        expect(seat(0).audience).toEqual(["1"]);
        expect(seat(0).showing?.shared).toBeTrue();
      }
    }
    expect(exits).toEqual(["1", "0"]);
    expect(starts.map((s) => s.members.length)).toEqual([3, 4]);
    expect(required(starts[1]).tick - required(starts[0]).tick).toBe(18);
    expect(room().fights).toHaveLength(0);
    for (const [i, after] of sample("return").entries()) {
      const member = hero(i).party(0);
      expect(member.xp[member.vocation]).toBe(after.xp);
      expect(hero(i).gold).toBe(after.gold);
    }
  });
}
