import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { PickRow } from "@dqix/wire/messages";
import { REGIONS } from "@dqix/wire/picture";
import { HeldButtons } from "../../client/src/game/dialogue.ts";
import { ListCursor } from "../../client/src/game/list.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, Console, loadProgram } from "../src/console.ts";
import { Conversation } from "../src/dialogue.ts";
import { Game } from "../src/game.ts";
import { Controls, parseMessage } from "../src/input.ts";
import { Visit } from "../src/visit.ts";

const { DQIX_BASE_SAVE = "", DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
const { a, x, up, down, right } = BUTTONS;
function pick(menu: Conversation, row = menu.list?.cursor): PickRow {
  const revision = menu.list?.revision;
  if (!revision || row === undefined || !menu.list?.pick) throw Error("Missing list");
  return { id: `${revision}_test`, revision, row, type: "pick" };
}

test("a pick is bound to the list and a single visible row", () => {
  const action: PickRow = { type: "pick", revision: "abc-7", id: "abc-7_x", row: 0 };
  expect(parseMessage(JSON.stringify(action))).toEqual(action);
  for (const extra of [
    { row: -1 },
    { row: 36 },
    { row: 0.1 },
    { row: "0" },
    { revision: "abc-8" },
    { page: 1 },
  ])
    expect(parseMessage(JSON.stringify({ ...action, ...extra }))).toEqual({
      type: "invalidAction",
      id: action.id,
    });
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("native list moves and picks match the original buttons", () => {
  const field = new Console(loadProgram(DQIX_ROM), {
    bootTime: 1230768000,
    save: readFileSync(DQIX_BASE_SAVE),
  });
  for (let t = 0; t < 2400 && !field.game.party_ready(0); t++) field.frame({ buttons: t % 24 < 4 ? a : 0 });
  let seed = 5;
  const misc = [x, right, up, a];
  for (const path of [
    [x, a, up, a],
    [...misc, down, down, down, a],
    [...misc, down, down, down, down, a],
    [...misc, up, up, a],
    [...misc, down, a],
    [...misc, down, down, a],
  ]) {
    const c = field.copy(),
      menu = new Conversation("test");
    function press(buttons: number, n: number) {
      for (let t = 0; t < n; t++) c.frame({ buttons: t < 3 ? buttons : 0 });
      menu.show(c, n);
    }
    press(0, 60);
    for (const key of path) press(key, 100);
    for (let i = 0; i < 9; i++) {
      const list = menu.list;
      if (!list) throw Error("Missing cursor");
      seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
      const dir = seed >>> 31;
      const next = list.rows[list.cursor]?.[2 + dir];
      press(dir ? down : up, 18);
      expect(menu.list?.cursor).toBe(next ?? -1);
    }
    const original = c.copy(),
      action = pick(menu);
    expect(menu.submit(c, action)).toBeUndefined();
    expect(menu.submit(c, action)).toBeUndefined();
    for (let i = 0; i < 70; i++) {
      c.frame(menu.input(c, { buttons: 0 }));
      original.frame({ buttons: i < 3 ? a : 0 });
      menu.show(c, i + 1);
      menu.committed(c);
    }
    expect(c.answer).toEqual(action);
    for (const [address, size] of REGIONS)
      expect(
        Buffer.compare(
          c.memory.subarray(address, address + size),
          original.memory.subarray(address, address + size),
        ),
      ).toBe(0);
  }
});

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a Visit drains batched moves, checks the row and replays a lost receipt in its own seat",
  async () => {
    const p = loadProgram(DQIX_ROM),
      db = openDatabase(":memory:"),
      accounts = new Accounts(db);
    try {
      async function hero(name: string) {
        const save = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
        const { id } = accounts.provision(save);
        const hero = accounts.list(id)[0]?.id;
        if (!hero) throw Error("Missing Hero");
        const game = await Game.open(db, p, hero, save);
        for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
          game.advance({ buttons: i % 60 < 4 ? a : 0 });
        return game;
      }
      const host = await hero("f0"),
        guest = await hero("1");
      const group = Visit.start(host, guest),
        menu = new Conversation(guest.hero),
        controls = new Controls();
      const c = guest.console;
      for (let i = 0; i < 680; i++) group.advance([{ buttons: 0 }, { buttons: i >= 600 && i < 604 ? x : 0 }]);
      menu.show(c, guest.frame);
      const action = pick(menu, 1);
      expect(new Conversation(host.hero).submit(host.console, action)?.reason).toBe("stale");
      expect(menu.submit(c, { ...action, row: 35 })?.reason).toBe("stale");
      controls.queue({ type: "input", number: 1, buttons: down });
      controls.queue({ type: "input", number: 2, buttons: 0 });
      expect(menu.submit(c, action)).toBeUndefined();
      for (let i = 0; i < 16; i++) {
        group.advance([{ buttons: 0 }, menu.input(c, controls.advance(), controls.idle)]);
        menu.show(c, guest.frame);
        if (menu.committed(c)) break;
      }
      expect(c.answer).toEqual(action);
      expect(host.console.answer).toBeUndefined();
      const recovered = await Visit.open(db, p, host.hero);
      const seat = recovered.seats.get(1)?.console;
      if (!seat) throw Error("Missing guest");
      expect(Buffer.compare(c.state(), seat.state())).toBe(0);
      const fresh = new Conversation(guest.hero);
      expect(fresh.submit(seat, action)).toEqual({ type: "actionReply", id: action.id });
      expect(fresh.submit(seat, { ...action, row: 0 })?.reason).toBe("invalid");
      expect(fresh.submit(seat, { ...action, id: `${action.id}2` })?.reason).toBe("stale");
    } finally {
      db.close();
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "interrupted and mismatched picks never select a different row",
  async () => {
    const p = loadProgram(DQIX_ROM),
      db = openDatabase(":memory:"),
      accounts = new Accounts(db);
    try {
      const save = readFileSync(DQIX_BASE_SAVE);
      const hero = accounts.list(accounts.provision(save).id)[0]?.id;
      if (!hero) throw Error("Missing Hero");
      const open = () => Game.open(db, p, hero, save);
      let game = await open();
      for (let i = 0; i < 2400 && !game.console.game.party_ready(0); i++)
        game.advance({ buttons: i % 24 < 4 ? a : 0 });
      for (let i = 0; i < 160; i++) game.advance({ buttons: i >= 60 && i < 64 ? x : 0 });
      game.checkpoint();
      const menu = new Conversation(hero);
      menu.show(game.console, game.frame);
      const wrong = pick(menu, 1);
      expect(menu.submit(game.console, wrong)).toBeUndefined();
      let refused: ReturnType<typeof menu.committed>;
      for (let i = 0; i < 12 && !refused; i++) {
        game.advance(menu.input(game.console, { buttons: 0 }));
        menu.show(game.console, game.frame);
        refused = menu.committed(game.console);
      }
      expect(refused?.reason).toBe("stale");
      expect(menu.list?.cursor).toBe(0);
      expect(game.console.answer).toBeUndefined();
      expect(db.query("SELECT frame FROM portable").get()).toBeNull();
      const initial = game.console.state(),
        action = { ...pick(menu), id: `${wrong.id}2` };
      expect(menu.submit(game.console, action)).toBeUndefined();
      db.exec(
        "CREATE TEMP TRIGGER fail BEFORE UPDATE OF frame ON games BEGIN SELECT RAISE(ABORT,'disk error'); END",
      );
      expect(() => game.advance(menu.input(game.console, { buttons: 0 }))).toThrow("disk error");
      db.exec("DROP TRIGGER fail");
      game = await open();
      expect(Buffer.compare(game.console.state(), initial)).toBe(0);
      expect(db.query("SELECT frame FROM portable").get()).toBeNull();
      const fresh = new Conversation(hero);
      fresh.show(game.console, game.frame);
      expect(fresh.submit(game.console, action)?.reason).toBe("stale");
      const retry = pick(fresh);
      expect(fresh.submit(game.console, retry)).toBeUndefined();
      for (let i = 0; i < 8 && !game.console.answer; i++) {
        game.advance(fresh.input(game.console, { buttons: 0 }));
        fresh.show(game.console, game.frame);
      }
      expect(game.console.answer).toEqual(retry);
      const resumed = await open();
      expect(Buffer.compare(resumed.console.state(), game.console.state())).toBe(0);
      expect(new Conversation(hero).submit(resumed.console, retry)).toEqual({
        id: retry.id,
        type: "actionReply",
      });
      const exported = () => db.query<{ frame: number }, []>("SELECT frame FROM portable").get()?.frame;
      expect(exported()).toBe(-1);
      const accepted = resumed.frame;
      for (let i = 0; i < 360 && !resumed.console.game.party_ready(0); i++)
        resumed.advance({ buttons: i % 60 < 4 ? BUTTONS.b : 0 });
      expect(resumed.console.game.party_ready(0)).toBe(1);
      // Each Hero has a different autosave phase. Allow one complete
      // period after the original menu has actually returned to the field.
      for (let i = 0; i < 60; i++) resumed.advance({ buttons: 0 });
      expect(exported()).toBeGreaterThan(accepted);
    } finally {
      db.close();
    }
  },
);

function treasureMaps() {
  const c = new Console(loadProgram(DQIX_ROM), {
    bootTime: 1230768000,
    save: readFileSync(DQIX_BASE_SAVE),
  });
  for (let t = 0; t < 2400 && !c.game.party_ready(0); t++) c.frame({ buttons: t % 24 < 4 ? a : 0 });
  for (const buttons of [0, x, a, up, a])
    for (let i = 0; i < 100; i++) c.frame({ buttons: i < 3 ? buttons : 0 });
  const menu = new Conversation("test");
  menu.show(c, 0);
  expect(menu.list?.cursor).toBe(0);
  return { c, menu };
}

const withMaps = test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE);
withMaps("a treasure map pick within a round trip confirms the displayed row", () => {
  const { c, menu } = treasureMaps();
  const action = pick(menu, 1);
  // Submit during the gap between changing the selection and drawing it.
  for (let i = 1; i <= 4; i++) {
    c.frame({ buttons: i < 4 ? down : 0 });
    menu.show(c, i);
  }
  expect(menu.list?.cursor).toBe(1);
  expect(menu.list?.drawn).toBe(0);
  expect(menu.submit(c, action)).toBeUndefined();
  for (let i = 5; i <= 16; i++) {
    c.frame(menu.input(c, { buttons: 0 }));
    menu.show(c, i);
    menu.committed(c);
  }
  expect(c.answer).toEqual(action);
  expect(menu.list?.revision).not.toBe(action.revision);
  expect(menu.submit(c, { ...action, id: `${action.id}_again` })?.reason).toBe("stale");
});

withMaps("the treasure map arrow never moves back while the native details catch up", () => {
  const { c, menu } = treasureMaps();
  const keys = new HeldButtons(),
    cursor = new ListCursor(keys);
  cursor.show(menu.list, 0, 0);
  keys.change(down);
  expect(cursor.input(down, 1)).toBe("move");
  const first = menu.list;
  if (!first) throw Error("Missing maps");
  for (let i = 1; i <= 24; i++) {
    c.frame({ buttons: i <= 3 ? down : 0 });
    menu.show(c, i);
    cursor.show(menu.list, 1, i);
    expect(menu.list?.revision).toBe(first.revision);
    expect(cursor.cursor?.to ?? first.rows[menu.list?.drawn ?? -1]?.[1]).toBe(first.rows[1]?.[1]);
  }
  expect(cursor.cursor).toBeUndefined();
  const old = pick(menu);
  for (let i = 1; i <= 5; i++) {
    c.frame({ buttons: i <= 3 ? BUTTONS.b : 0 });
    menu.show(c, 24 + i);
  }
  expect(menu.submit(c, old)?.reason).toBe("stale");
});
