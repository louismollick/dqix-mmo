import { expect, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { Controls, parseMessage } from "../src/input.ts";

test("preview codes, sessions and Hero ownership", () => {
  const db = openDatabase(":memory:");
  const accounts = new Accounts(db);
  const a = accounts.provision();
  const b = accounts.provision();
  expect(accounts.signIn("bad")).toBeUndefined();
  const token = accounts.signIn(a.code) ?? "";
  expect(accounts.authenticate(token)).toBe(a.id);
  for (let i = 0; i < 4; i++) expect(accounts.create(a.id)).toBeDefined();
  expect(accounts.create(a.id)).toBeUndefined();
  const hero = accounts.list(a.id)[0]?.id ?? "";
  expect(accounts.hero(b.id, hero)).toBeNull();
  expect(accounts.remove(b.id, hero)).toBe(0);
  expect(accounts.remove(a.id, hero)).toBe(1);
  expect(accounts.hero(a.id, hero)).toBeNull();
  expect(accounts.create(a.id)).toBeDefined();
  accounts.signOut(token);
  expect(accounts.authenticate(token)).toBeUndefined();
  db.close();
});

test("press and release survive batching and touch motion is coalesced", () => {
  const keys = new Controls();
  const press = { type: "input", number: 1, buttons: 1 } as const;
  expect(keys.queue(press)).toBe(true);
  expect(keys.queue(press)).toBe(false);
  keys.queue({ ...press, number: 2, buttons: 0 });
  expect(keys.advance().buttons).toBe(1);
  expect(keys.number).toBe(1);
  expect(keys.advance().buttons).toBe(0);
  for (let i = 3; i < 40; i++) keys.queue({ ...press, number: i, touch: { x: i, y: 0 } });
  expect(keys.advance().touch?.x).toBe(39);
  for (const bad of [
    { buttons: 4096 },
    { buttons: 0.5 },
    { touch: { x: 1, y: 192 } },
    { touch: null },
    { number: -1 },
  ])
    expect(parseMessage(JSON.stringify({ ...press, ...bad }))).toBeUndefined();
  expect(parseMessage("{")).toBeUndefined();
  expect(parseMessage(JSON.stringify(press))).toEqual(press);
});

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "reopen the database with a held input and resume the exact game",
  () => {
    const dir = mkdtempSync(join(tmpdir(), "hero-"));
    const path = join(dir, "test.sqlite");
    let db = openDatabase(path);
    try {
      const p = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
      const save = readFileSync(DQIX_BASE_SAVE);
      const accounts = new Accounts(db);
      const account = accounts.provision(save);
      const id = accounts.list(account.id)[0]?.id ?? "";
      const first = new Game(db, p, id, save);
      for (let i = 0; i < 803; i++) first.advance({ buttons: i >= 800 ? 32 : i % 80 < 5 ? 1 : 0 });
      const expected = first.console.state();
      db.close();
      db = openDatabase(path);
      const resumed = new Game(db, p, id, save);
      expect(resumed.frame).toBe(803);
      expect(Buffer.compare(resumed.console.state(), expected)).toBe(0);
      for (let i = 0; i < 180; i++) {
        const input = { buttons: i % 20 < 4 ? 1 : 0 };
        resumed.advance(input);
        first.console.frame(input);
      }
      expect(Buffer.compare(resumed.console.state(), first.console.state())).toBe(0);
      expect(() => new Game(db, { ...p, version: "other" }, id, save)).toThrow("previous game build");
      const fresh = new Accounts(db).create(account.id);
      if (!fresh) throw new Error("no slot");
      const next = new Game(db, p, fresh.id, null);
      expect(next.console.memory[0x01ffd366]).toBe(21);
    } finally {
      db.close();
      rmSync(dir, { recursive: true });
    }
  },
  20000,
);
