import { expect, setSystemTime, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, Console, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { Party } from "../src/party.ts";
import { readSales, restock, shopWeek, stock } from "../src/shop.ts";

test("Friday rollover refills once, preserving unrelated shop records and rejecting invalid sales", () => {
  const friday = Date.UTC(2026, 11, 25, 8);
  const week = shopWeek(friday);
  expect(shopWeek(friday - 1)).toBe(week - 1);
  expect(restock(week - 1)).toBe(friday);
  const sale = Array.from({ length: 6 }, (_, i) => [i + 1, 3, 200]);
  const schedule = (rows: number[][]) => JSON.stringify(Array(52).fill(rows));
  for (const bad of [
    [1, 1, 1],
    [9, 0, 1],
    [9, 1, -1],
    [9, 1, 0x2000000],
    [0x8000, 1, 2],
  ])
    expect(() => readSales(schedule([...sale.slice(0, 5), bad]))).toThrow();
  const sales = readSales(schedule(sale));
  const view = new DataView(new ArrayBuffer(0x110));
  view.setUint32(0xf8, 12345, true);
  stock(view, 0, sales, week - 1);
  view.setUint8(8, 0);
  stock(view, 0, sales, week - 1);
  expect(view.getUint32(8, true) & 127).toBe(0);
  stock(view, 0, sales, week);
  expect(view.getUint32(8, true) & 127).toBe(3);
  expect(view.getUint32(8, true) >>> 7).toBe(200);
  expect(view.getUint32(0xf8, true)).toBe(12345);
  view.setUint8(8, 0);
  expect(stock(view, 0, sales, week - 1)).toBe(false);
  expect(stock(view, 0, sales, week)).toBe(false);
  expect(view.getUint32(8, true) & 127).toBe(0);
  expect(stock(view, 0, sales, week + 1)).toBe(true);
  expect(view.getUint32(8, true) & 127).toBe(3);
});

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "Sellma opens the stock directly and B returns to the inn",
  () => {
    const program = loadProgram(DQIX_ROM);
    for (const scheduled of [false, true]) {
      const c = new Console(program, {
        bootTime: 1760000000,
        save: readFileSync(join(DQIX_PARTY_SAVES, "1.sav")),
      });
      for (let i = 0; i < 2000 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i >= 600 && i % 200 < 5 ? 1 : 0 });
      const block = 0x020f33d8 + 0x5e6c;
      if (scheduled)
        program.sales = Array.from({ length: 52 }, () =>
          Array.from({ length: 6 }, (_, i) => [c.view.getUint16(0x020f33d8 + 0x2a10 + 2 * i, true), 1, 37]),
        );
      walkToShop((buttons) => c.frame({ buttons }));
      const writes = c.saveWrites;
      for (let i = 0; i < 180; i++) c.frame({ buttons: i < 12 ? BUTTONS.a : 0 });
      expect(c.view.getUint8(block + 0x10c) & 0x20).toBe(0x20);
      if (scheduled) expect(c.view.getUint32(block + 8, true) >>> 7).toBe(37);
      for (let i = 0; i < 1800 && !c.game.party_ready(0); i++)
        c.frame({ buttons: i % 40 < 4 ? BUTTONS.b : 0 });
      expect(c.game.party_ready(0)).toBe(1);
      expect(c.saveWrites).toBe(writes);
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "Sellma bills once and delivers once after a mid-purchase restart across restock",
  async () => {
    const db = openDatabase(":memory:");
    try {
      setSystemTime(new Date(1760000000000));
      const program = loadProgram(DQIX_ROM);
      const save = readFileSync(join(DQIX_PARTY_SAVES, "1.sav"));
      const accounts = new Accounts(db);
      const hero = accounts.list(accounts.provision(save).id)[0]?.id;
      if (!hero) throw new Error("Missing Hero");
      const game = await Game.open(db, program, hero, save);
      for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
        game.advance({ buttons: i % 60 < 4 ? 1 : 0 });
      expect(game.console.game.party_ready(0)).toBe(1);
      const state = 0x020f33d8,
        block = state + 0x5e6c,
        bag = state + 0x2a04;
      const { view } = game.console;
      const item = view.getUint16(bag + 12, true);
      const count = (g: Game) => {
        const v = g.console.view;
        const word = (a: number) => v.getUint32(a, true),
          half = (a: number) => v.getUint16(a, true);
        let n = 0;
        for (let i = 0; i < half(bag + 8); i++)
          if (half(word(bag) + 2 * i) === item) n += v.getUint8(word(bag + 4) + i);
        const worn = word(word(state + 8) + 0x150) + 0x454;
        for (let i = 0; i < 8; i++) if (half(worn + 2 * i) === item) n++;
        return n;
      };
      // Six items already known to the test Hero. Vary price per week so an
      // unjournalled change of calendar on replay is observable.
      program.sales = Array.from({ length: 52 }, (_, j) =>
        Array.from({ length: 6 }, (_, i) => [view.getUint16(bag + 12 + 2 * i, true), 2, 37 + j]),
      );
      const price = 37 + (shopWeek() % 52);
      const start = count(game),
        gold = view.getUint32(state + 0x3970, true);
      const { a, b } = BUTTONS;
      walkToShop((buttons) => game.advance({ buttons }));
      for (let i = 0; i < 12; i++) game.advance({ buttons: a });
      let resumed: Game | undefined;
      for (let i = 0; i < 3500; i++) {
        const buttons = i % 60 < 5 ? (resumed ? b : a) : 0;
        (resumed ?? game).advance({ buttons });
        if (!resumed && view.getUint32(state + 0x3970, true) !== gold) {
          expect(view.getUint32(state + 0x3970, true)).toBe(gold - price);
          expect(view.getUint32(block + 8, true) & 127).toBe(1);
          expect(count(game)).toBe(start);
          setSystemTime(new Date(restock(shopWeek()) + 1000));
          resumed = await Game.open(db, program, hero, save);
          expect(Buffer.compare(resumed.console.state(), game.console.state())).toBe(0);
        }
      }
      if (!resumed) throw new Error("No purchase");
      expect(count(resumed)).toBe(start + 1);
      expect(resumed.console.view.getUint32(state + 0x3970, true)).toBe(gold - price);
    } finally {
      db.close();
      setSystemTime();
    }
  },
);

function walkToShop(press: (buttons: number) => void) {
  const { right, up, left } = BUTTONS;
  for (const [buttons, n] of [
    [right, 42],
    [up, 25],
    [left, 9],
    [0, 1],
    [up, 18],
    [0, 821],
    [right, 4],
    [0, 1],
    [up, 12],
  ] as const)
    for (let i = 0; i < n; i++) press(buttons);
}

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)("only one Hero pays for the last item in the host's shop", () => {
  const program = loadProgram(DQIX_ROM);
  function open(id: number) {
    const c = new Console(program, {
      bootTime: 1760000000,
      save: readFileSync(join(DQIX_PARTY_SAVES, `${id}.sav`)),
    });
    for (let i = 0; i < 2000 && !c.game.party_ready(0); i++)
      c.frame({ buttons: i >= 600 && i % 200 < 5 ? 1 : 0 });
    walkToShop((buttons) => c.frame({ buttons }));
    for (let i = 0; i < 30; i++) c.frame({ buttons: 0 });
    return c;
  }
  const host = open(1),
    guest = open(2);
  const state = 0x020f33d8,
    block = state + 0x5e6c;
  const gold = (c: Console) => c.view.getUint32(state + 0x3970, true);
  const left = (c: Console) => c.view.getUint32(block + 8, true) & 127;
  const home = guest.memory.slice(block, block + 0x110);
  program.sales = Array.from({ length: 52 }, () =>
    Array.from({ length: 6 }, (_, i) => [host.view.getUint16(state + 0x2a10 + 2 * i, true), 1, 37]),
  );
  const party = new Party(host);
  party.join(guest);
  host.stockVisit(shopWeek());
  for (let i = 0; i < 800; i++) party.frame([]);
  expect([left(host), left(guest)]).toEqual([1, 1]);
  const start = party.checkpoint();
  // The guest gets a greeting. Delay the host to race the last item one frame apart.
  for (const delay of [122, 123]) {
    const race = Party.restore(program, start);
    const a = race.players.get(0),
      b = race.players.get(1);
    if (!a || !b) throw new Error("Missing seat");
    for (let i = 0; i < 2300; i++) {
      const press = (t: number) => ({
        buttons:
          t < 0
            ? 0
            : t < 12
              ? BUTTONS.up
              : t < 30 || (t - 30) % 60 >= 5
                ? 0
                : i >= 1650
                  ? BUTTONS.b
                  : BUTTONS.a,
      });
      race.frame([press(i - delay), press(i)]);
      if (i > 1700 && a.game.party_field_ready() && b.game.party_field_ready()) break;
    }
    expect([a.game.party_field_ready(), b.game.party_field_ready()]).toEqual([1, 1]);
    expect([left(a), left(b)]).toEqual([0, 0]);
    race.leave(1);
    expect([gold(host) - gold(a), gold(guest) - gold(b)]).toEqual(delay === 123 ? [0, 37] : [37, 0]);
    expect(b.memory.slice(block, block + 0x110)).toEqual(home);
  }
});
