import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join as path } from "node:path";
import type { Point } from "@dqix/rom/contact";
import { buttonYaw } from "@dqix/rom/walk";
import { calendar } from "@dqix/world/counters";
import { closed, looted } from "@dqix/world/field/loot";
import { reduce } from "@dqix/world/field/map";
import { enterScene } from "@dqix/world/field/scene";
import { area, blockers, ground, walk } from "@dqix/world/field/trip";
import type { Seeds } from "@dqix/world/fields";
import { fightFor, fightView } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { itemCount } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import { alone, type Choice, join, step } from "@dqix/world/room";
import { importCard } from "@dqix/world/save";
import { restore } from "../../../world/test/restore.ts";
import { harness } from "./harness.ts";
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
  function trial(name: string) {
    const run: Run = JSON.parse(readFileSync(path(runs, `${name}.inputs.json`), "utf8"));
    const random: (Seeds & { entries: number[] })[] = JSON.parse(
      readFileSync(path(runs, "../split-random-1", `${run.from ? "menu-fight" : name}.inputs.json`), "utf8"),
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
      if (index) t.random.seed = required(r.entries[0]);
      return alone(String(index), h.seal(), t);
    }
    let room = join(open(0), open(1), true, data.items, field);
    const seat = (i: number) => required(room.seats[i]);
    const trip = (i: number) => required(seat(i).trip ?? undefined);
    const hero = (i: number) => Hero.read(seat(i).slot);
    for (const [i, r] of random.entries()) trip(i).random.seed = r.seed;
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

      let load = 0;
      yield "start";
      for (const row of run.steps) {
        if (row.place) {
          for (const [i, point] of row.place.entries())
            Object.assign(trip(i).leader, point, { yaw: 0, target: 0 });
          // Both pads are staged on the exit together. Supply the original
          // generator input to LoadZoneContainers before each new zone.
          if (Bun.deepEquals(row.place[0], row.place[1])) {
            load++;
            for (const [i, r] of random.entries()) {
              const h = hero(i),
                t = trip(i),
                a = area(data, t.place.id);
              walk(h, t, a, ground(h, data, a, t), blockers(h, t), { yaw: null }, undefined, {
                ticks: 2,
                ms: 33,
              });
              expect(t.pending?.kind).toBe("travel");
              t.random.seed = required(r.entries[load]);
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
    }
    return { run, seat, trip, hero, replay, starts, exits, room: () => room };
  }
  function expected(name: string) {
    const ref: Observations = JSON.parse(readFileSync(path(runs, `${name}.observed.json`), "utf8"));
    return (mark: string) => required(ref.samples.find((s) => s.mark === mark)).seats;
  }
  for (const kind of ["blue", "pot", "barrel"])
    for (const owner of ["host", "guest"]) {
      const name = `${kind}-${owner}`;
      test(`two consoles, ${name}, simultaneous exits and re-entry`, () => {
        const { run, trip, hero, replay } = trial(name);
        const sample = expected(name);
        const before = [hero(0), hero(1)];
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
                t = trip(i),
                initial = required(sample("start")[i]);
              expect(t.place.id, `${at} map`).toBe(s.map);
              expect(h.gold, `${at} gold`).toBe(s.gold);
              for (const id of new Set([...Object.keys(initial.items), ...Object.keys(s.items)])) {
                const item = data.items.get(Number(id));
                if (!item) continue;
                expect(
                  itemCount(h, item, true) - itemCount(required(before[i]), item, true),
                  `${at} inventory`,
                ).toBe((s.items[id] ?? 0) - (initial.items[id] ?? 0));
              }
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
