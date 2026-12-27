import { Database } from "bun:sqlite";
import { expect, setSystemTime, test } from "bun:test";
import { mkdirSync, mkdtempSync, readFileSync, rmSync, writeFileSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { battlePrompt, submitTurn } from "../src/battle.ts";
import { writeSnapshot } from "../src/checkpoint.ts";
import { mapRecords } from "../src/collection.ts";
import { BUTTONS, loadProgram, type Program } from "../src/console.ts";
import { Game, resetIncompatibleGames } from "../src/game.ts";
import { openMenu, readMenu, submitMenu } from "../src/menu.ts";
import { MAX_REPORTS, Moments, reports } from "../src/moments.ts";
import { canJoin, Online } from "../src/online.ts";
import { SLOT } from "../src/save.ts";
import { hostOf, Visit } from "../src/visit.ts";
import { readVitals } from "../src/vitals.ts";
import { backup } from "../tools/backup.ts";
import { approachBoss, atGrotto, bossReady, warp } from "./grotto.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
async function ready(ac: Accounts, p: Program, name: string, prepare?: (bytes: Uint8Array) => Buffer) {
  const source = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
  const save = prepare ? prepare(source) : source;
  const { id } = ac.provision(save);
  const hero = ac.list(id)[0]?.id;
  if (!hero) throw new Error("Missing Hero");
  const game = await Game.open(ac.db, p, hero, save);
  for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
    game.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
  expect(game.console.game.party_ready(0)).toBe(1);
  return { game, id, save };
}

for (const route of ["host Pavo", "guest Pavo", "Wings"]) {
  test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
    `a confirmed ${route} exit survives a restart and leaves both Heroes free to visit again`,
    async () => {
      const db = openDatabase(":memory:");
      try {
        const program = loadProgram(DQIX_ROM);
        const accounts = new Accounts(db);
        const host = await ready(accounts, program, "1");
        const guest = await ready(accounts, program, "2");
        const { right, left, up, down, a, b } = BUTTONS;
        for (const { game } of [host, guest]) {
          for (let i = 0; i < 212; i++)
            game.advance({ buttons: i < 100 || i >= 192 ? 0 : i < 162 ? right : up });
        }
        const visit = Visit.start(host.game, guest.game);
        for (let i = 0; i < 800; i++) visit.advance([]);
        expect(readMenu(host.game.console)?.bag.some((item) => item.item === 0x5612)).toBeFalse();
        expect(readMenu(guest.game.console)?.bag.some((item) => item.item === 0x5612)).toBeTrue();
        if (route === "host Pavo") {
          visit.join((await ready(accounts, program, "3")).game);
          for (let i = 0; i < 800; i++) visit.advance([]);
        }
        const idle = { buttons: 0 };
        if (route === "guest Pavo")
          for (let i = 0; i < 80; i++)
            visit.advance([{ buttons: i < 35 ? down : 0 }, { buttons: i >= 40 && i < 49 ? left : 0 }]);
        const actor = route === "host Pavo" ? host.game : guest.game;
        const c = actor.console;
        const word = (at: number) => c.view.getUint32(at, true);
        const task = word(word(0x020f33d8) + 0x3b00);
        if (route === "Wings") {
          visit.advance([idle, openMenu]);
          visit.advance([idle, submitMenu({ kind: "nativeItem", from: { member: "bag", item: 0x5612 } })]);
        }
        function pavoButtons(i: number) {
          if (i < 24) return up;
          if (i < 40 || (i - 40) % 50 >= 5) return 0;
          if (i < 45) return a;
          // Decline the introduction. Only the host needs to move down one row.
          const menu = word(task + 0x24);
          if (!menu) return b;
          return c.view.getInt16(menu + 0x48a, true) === 0xa8 ? down : a;
        }
        for (let i = 0; i < 1800; i++) {
          const buttons = route === "Wings" ? (i > 180 && i % 50 < 5 ? a : 0) : pavoButtons(i);
          visit.advance(actor === host.game ? [{ buttons }, idle] : [idle, { buttons }]);
          if (c.memory[c.game.gLeaveVisit.value]) break;
          if (c.game.party_ready(0))
            throw Error("The DS restored a Hero before the server could return progress");
        }
        expect(c.memory[c.game.gLeaveVisit.value]).toBe(1);
        // Both players drop before the menu finishes closing.
        const resumed = await Visit.open(db, program, host.game.hero);
        const online = new Online(new Map(), accounts);
        const returning = resumed.seats.get(1);
        if (!returning) throw Error("Missing guest");
        for (
          let i = 0;
          i < 120 && ![...resumed.seats.values()].every((g) => g.console.game.party_field_ready());
          i++
        )
          resumed.advance([]);
        // Compare the entire returned Hero, including both clocks and inventory,
        // with leaving via the web control at the very same frame.
        const copy = Database.deserialize(db.serialize());
        try {
          const manual = await Visit.open(copy, program, host.game.hero);
          const expected = manual.leave(1).console.state();
          online.finishExits(resumed);
          expect(resumed.seats.size).toBe(1);
          expect(Buffer.compare(returning.console.state(), expected)).toBe(0);
        } finally {
          copy.close();
        }
        for (let i = 0; i < 1200 && resumed.seats.size; i++) resumed.advance([]);
        expect(resumed.seats.size).toBe(0);
        expect(db.query("SELECT 1 FROM seats").get()).toBeNull();
        async function reopen({ game, save }: typeof host) {
          const restored = await Game.open(db, program, game.hero, save);
          expect(restored.console.game.party_ready(0)).toBe(1);
          return restored;
        }
        expect(Visit.start(await reopen(host), await reopen(guest)).seats.size).toBe(2);
      } finally {
        db.close();
      }
    },
    30000,
  );
}

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a guest church log keeps the home suite events and Erinn's announcement across a deploy",
  async () => {
    const program = loadProgram(DQIX_ROM);
    for (const pending of [0, 1]) {
      const db = openDatabase(":memory:");
      try {
        const accounts = new Accounts(db);
        const { game: host } = await ready(accounts, program, "1", (save) =>
          warp(save, 109, 860, 491, -5652),
        );
        const { game: guest } = await ready(accounts, program, "2");
        const book = guest.console.guestbook;
        expect(book).toBeGreaterThan(0);
        // This Hero already used one event. The host still has all of them.
        guest.console.view.setUint32(book + 0x1b4c, 0xfffffc, true);
        guest.console.memory[book + 0x1b61] = pending;
        const visit = Visit.start(host, guest);
        const { a, up, left, down } = BUTTONS;
        for (let i = 0; i < 800; i++) visit.advance([]);
        for (let i = 0; i < 80; i++)
          visit.advance([{ buttons: i < 35 ? down : 0 }, { buttons: i >= 40 && i < 49 ? left : 0 }]);
        const writes = guest.console.saveWrites;
        for (let i = 0; i < 1600; i++) {
          visit.advance([{ buttons: 0 }, { buttons: i < 22 ? up : i >= 60 && i % 60 < 4 ? a : 0 }]);
          if (guest.console.saveWrites > writes && guest.console.game.party_field_ready()) break;
        }
        expect(guest.console.saveWrites).toBeGreaterThan(writes);
        visit.leave(1);
        db.query("UPDATE games SET version='old'").run();
        resetIncompatibleGames(db, program);
        const save = db
          .query<{ save: Uint8Array }, [string]>("SELECT save FROM heroes WHERE id=?")
          .get(guest.hero)?.save;
        if (!save) throw Error("Missing guest log");
        const restored = await Game.open(db, program, guest.hero, save);
        const c = restored.console;
        for (let i = 0; i < 2000 && !c.guestbook; i++) restored.advance({ buttons: i % 60 < 4 ? a : 0 });
        expect(c.guestbook).toBeGreaterThan(0);
        expect(c.memory[c.guestbook + 0x1b61]).toBe(pending);
        expect(c.view.getUint32(c.guestbook + 0x1b4c, true)).toBe(0xfffffc);
      } finally {
        db.close();
      }
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "saving or cancelling at church returns solo, host and guest to play without a power-off prompt",
  async () => {
    const program = loadProgram(DQIX_ROM);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const church = (save: Uint8Array) => warp(save, 109, 860, 491, -5652);
      for (const role of ["solo", "host", "guest"]) {
        const { game: host } = await ready(accounts, program, "1", church);
        for (let i = 0; i < 100; i++) host.advance({ buttons: 0 });
        const guest = role === "solo" ? undefined : (await ready(accounts, program, "2", church)).game;
        const visit = guest && Visit.start(host, guest);
        const player = role === "guest" && guest ? guest : host;
        const { a, b, up, left, down } = BUTTONS;
        if (visit) for (let i = 0; i < 800; i++) visit.advance([]);
        if (visit && player === guest) {
          for (let i = 0; i < 80; i++)
            visit.advance([{ buttons: i < 35 ? down : 0 }, { buttons: i >= 40 && i < 49 ? left : 0 }]);
        }
        const c = player.console;
        const word = (at: number) => c.view.getUint32(at, true);
        const task = word(word(0x020f33d8) + 0x372c);
        for (const save of [true, false]) {
          const writes = c.saveWrites;
          let asked = false;
          for (let i = 0; i < 2000; i++) {
            const menu = word(task + 0x1c);
            const confession = menu && c.memory[menu + 0x588] === 3;
            const step = confession && c.memory[menu + 0x580];
            if (step === 1) asked = true;
            if (step === 4) throw Error("Offered power-off after confession");
            const buttons = i < 12 ? up : i >= 40 && (i - 40) % 50 < 5 ? (asked && !save ? b : a) : 0;
            if (!visit) player.advance({ buttons });
            else if (player === guest) visit.advance([{ buttons: 0 }, { buttons }]);
            else visit.advance([{ buttons }]);
            if (asked && c.game.party_field_ready()) break;
          }
          expect(asked).toBeTrue();
          expect(c.saveWrites > writes).toBe(save);
          expect(c.game.party_field_ready()).toBe(1);
          expect(visit?.seats.size ?? 0).toBe(guest ? 2 : 0);
        }
        if (visit && guest) {
          const resumed = await Visit.open(db, program, host.hero);
          const returned = resumed.leave(1);
          for (let i = 0; i < 1200 && resumed.seats.size; i++) resumed.advance([]);
          expect(resumed.seats.size).toBe(0);
          expect(Visit.start(resumed.host, returned).seats.size).toBe(2);
        }
      }
    } finally {
      db.close();
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a server edit preserves complete field and battle checkpoints until the game build changes",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const p = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      const field = await ready(accounts, p, "f0", atGrotto);
      const battle = await ready(accounts, p, "f0");
      const { left, right, up, down } = BUTTONS;
      const directions = [
        left,
        left | up,
        right | up,
        right | down,
        right,
        right | up,
        right,
        up,
        left | down,
        down,
      ];
      for (let i = 0; i < 7200 && !readVitals(battle.game.console, true)?.battle; i++)
        battle.game.advance({ buttons: directions[Math.floor(i / 78) % directions.length] ?? 0 });
      expect(readVitals(battle.game.console, true)?.battle).toBe(true);
      field.game.checkpoint();
      battle.game.checkpoint();
      db.query("UPDATE games SET version=?").run(`${p.checkpointVersion}:${"a".repeat(64)}`);
      resetIncompatibleGames(db, p);
      for (const { game, save } of [field, battle]) {
        const restored = await Game.open(db, p, game.hero, save);
        expect(restored.frame).toBe(game.frame);
        expect(Buffer.compare(restored.console.state(), game.console.state())).toBe(0);
      }
      field.game.advance({ buttons: left });
      const next = { ...p, version: "next" };
      resetIncompatibleGames(db, next);
      expect(db.query("SELECT 1 FROM inputs").get()).toBeNull();
      for (const { game, id, save } of [field, battle]) {
        const row = accounts.hero(id, game.hero);
        expect(row?.save).toEqual(new Uint8Array(save));
        const loaded = await Game.open(db, next, game.hero, row?.save ?? null);
        expect(loaded.frame).toBe(0);
        for (let i = 0; i < 2000 && !loaded.console.game.party_ready(0); i++)
          loaded.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
        expect(loaded.console.game.party_ready(0)).toBe(1);
        expect(loaded.console.view.getUint16(0x020fb3f0, true)).toBe(
          game.console.view.getUint16(0x020fb3f0, true),
        );
      }
    } finally {
      db.close();
    }
  },
  120_000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a stale Visit cannot overwrite a new seat or advance without it on the same frame",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const p = loadProgram(DQIX_ROM);
      const ac = new Accounts(db);
      const host = await ready(ac, p, "f0");
      const first = await ready(ac, p, "1");
      const second = await ready(ac, p, "2");
      const third = await ready(ac, p, "3");
      const active = Visit.start(host.game, first.game);
      for (let i = 0; i < 350; i++) active.advance([]);
      const reopen = () => Visit.open(db, p, host.game.hero);
      const staleSolo = await Game.open(db, p, second.game.hero, second.save);
      const staleJoin = await reopen();
      const staleFrame = await reopen();
      expect(active.join(second.game)).toBe(2);
      expect(() => staleSolo.checkpoint()).toThrow("stale checkpoint");
      expect(() => staleSolo.advance({ buttons: 0 })).toThrow("stale game");
      expect(() => staleJoin.join(third.game)).toThrow("stale Visit");
      expect(() => staleFrame.advance([])).toThrow("stale Visit");
      expect(hostOf(db, third.game.hero)).toBeUndefined();
      expect(hostOf(db, second.game.hero)).toBe(host.game.hero);
      const restored = await reopen();
      expect(restored.seats.get(2)?.hero).toBe(second.game.hero);
      for (let i = 0; i < 350; i++) restored.advance([]);
      expect(restored.leave(2).console.game.party_ready(0)).toBe(1);
    } finally {
      db.close();
    }
  },
  120_000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a Visit commits all players together and survives a restart and an interrupted write",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "visit-"));
    const path = join(root, "visit.sqlite");
    let db = openDatabase(path);
    try {
      const p = loadProgram(DQIX_ROM);
      const ac = new Accounts(db);
      const a = await ready(ac, p, "f0"),
        b = await ready(ac, p, "1");
      const host = a.game.hero,
        guest = b.game.hero;
      let visit = Visit.start(a.game, b.game);
      expect(hostOf(db, guest)).toBe(host);

      expect(a.game.console.portable(a.save)).toBeUndefined();
      expect(b.game.console.portable(b.save)).toBeUndefined();
      expect(ac.remove(b.id, guest)).toBe(0);
      await expect(Game.open(db, p, guest, b.save)).rejects.toThrow("Visit");
      // Force a periodic checkpoint with no guest input. Neither the host
      // nor the guest may lose its seat while the Visit revision changes.
      db.exec(
        "CREATE TEMP TRIGGER keep_seats BEFORE DELETE ON seats BEGIN SELECT RAISE(ABORT,'seat removed'); END",
      );
      Object.defineProperty(a.game, "phase", { value: a.game.frame + 20 });
      for (let i = 0; i < 38; i++) visit.advance([]);
      expect(db.query("SELECT count(*) AS n FROM games WHERE frame-checkpoint=18").get()).toEqual({ n: 2 });
      const initial = () =>
        Array.from(visit.seats, ([slot, player]) => ({
          slot,
          hero: player.hero,
          frame: player.frame,
          state: player.console.state(),
        }));
      async function reopen(expected = initial()) {
        db.close();
        db = openDatabase(path);
        visit = await Visit.open(db, p, host);
        const actual = initial();
        expect(actual.length).toBe(expected.length);
        for (const [i, row] of actual.entries()) {
          const other = expected[i];
          if (!other) throw new Error("Missing player");
          expect(row.slot).toBe(other.slot);
          expect(row.hero).toBe(other.hero);
          expect(row.frame).toBe(other.frame);
          expect(Buffer.compare(row.state, other.state)).toBe(0);
        }
      }
      await reopen();
      for (let i = 0; i < 300; i++)
        visit.advance([{ buttons: i > 205 ? BUTTONS.left : 0 }, { buttons: i > 250 ? BUTTONS.up : 0 }]);
      const checkpoint = initial();
      visit.checkpoint();
      db.query("UPDATE games SET version=?").run(`${p.checkpointVersion}:${"b".repeat(64)}`);
      for (const fault of ["journal", "frame", "restore", "home", "records"]) {
        db.exec("SAVEPOINT damage");
        if (fault === "journal") db.query("INSERT INTO inputs VALUES(?,0,'{}')").run(guest);
        if (fault === "frame") db.query("UPDATE games SET frame=frame+1 WHERE hero=?").run(guest);
        if (fault === "restore") writeSnapshot(db, guest, new Uint8Array(48));
        if (fault === "records") db.exec("UPDATE visits SET records=X'00'");
        if (fault === "home")
          db.query("UPDATE seats SET home=? WHERE hero=?").run(
            Bun.zstdCompressSync(new Uint8Array(48)),
            guest,
          );
        resetIncompatibleGames(db, p);
        expect(db.query("SELECT 1 FROM games").get()).toBeNull();
        expect(db.query("SELECT 1 FROM visits").get()).toBeNull();
        db.exec("ROLLBACK TO damage; RELEASE damage");
      }
      db.query("UPDATE games SET held=? WHERE hero=?").run('{"buttons":32,"angle":1}', host);
      db.query("UPDATE games SET held=? WHERE hero=?").run('{"buttons":64}', guest);
      resetIncompatibleGames(db, p);
      expect(db.query("SELECT DISTINCT held FROM games").all()).toEqual([{ held: '{"buttons":0}' }]);
      await reopen(checkpoint);
      visit.advance([]);
      const before = initial();
      await reopen(before);
      const copy = openDatabase((await backup(path, join(root, "backup"))).path);
      try {
        // Only the absent guest is incompatible. Both members must go home.
        copy.query("UPDATE games SET version='old' WHERE hero=?").run(guest);
        copy.exec(`CREATE TEMP TRIGGER fail BEFORE DELETE ON games WHEN OLD.hero='${guest}'
          BEGIN SELECT RAISE(ABORT,'disk error'); END`);
        expect(() => resetIncompatibleGames(copy, p)).toThrow("disk error");
        expect(hostOf(copy, guest)).toBe(host);
        expect(hostOf(copy, host)).toBe(host);
        copy.exec("DROP TRIGGER fail");
        resetIncompatibleGames(copy, p);
        for (const table of ["visits", "seats", "games", "snapshots", "inputs", "profiles", "backgrounds"])
          expect(copy.query(`SELECT 1 FROM ${table}`).get()).toBeNull();
        const restored = new Accounts(copy);
        for (const { game, id, save } of [a, b]) {
          const row = restored.hero(id, game.hero);
          expect(row?.save).toEqual(new Uint8Array(save));
          expect((await Game.open(copy, p, game.hero, row?.save ?? null)).frame).toBe(0);
        }
      } finally {
        copy.close();
      }
      db.exec(
        `CREATE TEMP TRIGGER fail BEFORE UPDATE OF frame ON games WHEN OLD.hero='${guest}' BEGIN SELECT RAISE(ABORT,'disk error'); END`,
      );
      expect(() => visit.advance([])).toThrow("disk error");
      await reopen(before);
      const home = visit.leave(1);
      expect(hostOf(db, guest)).toBeUndefined();
      expect(
        Buffer.compare((await Game.open(db, p, guest, b.save)).console.state(), home.console.state()),
      ).toBe(0);
      await reopen();
      for (let i = 0; i < 200 && visit.seats.size; i++) visit.advance([]);
      expect(hostOf(db, host)).toBeUndefined();
      expect(
        Buffer.compare((await Game.open(db, p, host, a.save)).console.state(), visit.host.console.state()),
      ).toBe(0);
    } finally {
      db.close();
      rmSync(root, { recursive: true });
    }
  },
  120_000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a guest finishes the turn and goes home before the host returns to the results",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const p = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      setSystemTime(new Date(1760000000000));
      const host = await ready(accounts, p, "f0"),
        guest = await ready(accounts, p, "f1");
      let group = Visit.start(host.game, guest.game);
      const { right, left, up, down, a } = BUTTONS;
      const path = [left, left | up, right | up, right | down, right, right | up, right, up];
      for (let i = 0; i < 600; i++) group.advance([]);
      for (let i = 0; i < 800 && group.host.console.memory[0x02108eac] === 255; i++) {
        const buttons = path[Math.floor(i / 80) % path.length] ?? 0;
        group.advance([{ buttons }, { buttons }]);
      }
      const confirmGuest = (i: number) => group.advance([{ buttons: 0 }, { buttons: i % 20 < 5 ? a : 0 }]);
      for (let i = 0; i < 700 && !battlePrompt(guest.game.console); i++) group.advance([]);
      const prompt = battlePrompt(guest.game.console);
      if (!prompt) throw Error("No guest prompt");
      expect(prompt.order).toEqual([1]);
      expect(prompt.members.find((m) => m.id === 0)?.control).toBe("remote");
      const target = prompt.members.find((m) => m.id === 1)?.attack?.targets?.[0];
      const attack = { member: 1, kind: "attack", ...(target !== undefined && { target }) } as const;
      const turn = { commands: [attack] };
      expect(submitTurn(group.host.console, prompt, turn)).toEqual({ reason: "stale" });
      expect(
        submitTurn(guest.game.console, prompt, { ...turn, commands: [{ ...attack, member: 0 }] }),
      ).toEqual({
        reason: "invalid",
      });
      const result = submitTurn(guest.game.console, prompt, turn);
      if (!("input" in result)) throw Error(result.reason);
      group.advance([{ buttons: 0 }, result.input]);
      // Waiting for the other console must outlast the local recovery timer.
      for (let i = 0; i < 180; i++) group.advance([]);
      expect(battlePrompt(guest.game.console)).toBeUndefined();
      expect(battlePrompt(group.host.console)?.order).toEqual([0]);
      expect(group.canSuspend([0])).toBe(true);
      for (let i = 0; i < 16; i++) group.advance([{ buttons: 0 }, { buttons: i < 3 ? BUTTONS.b : 0 }]);
      const retry = battlePrompt(guest.game.console);
      if (!retry) throw Error("Missing guest prompt after cancel");
      expect(retry).not.toBe(prompt);
      expect(submitTurn(guest.game.console, prompt, turn)).toEqual({ reason: "stale" });
      const again = submitTurn(guest.game.console, retry, turn);
      if (!("input" in again)) throw Error(again.reason);
      group.advance([{ buttons: 0 }, again.input]);
      for (let i = 0; i < 100 && !group.canSuspend([0]); i++) group.advance([]);
      const hostState = group.host.console.state();
      const guestState = guest.game.console.state();
      expect(group.canSuspend([0])).toBe(true);
      const resume = () => Visit.open(db, p, host.game.hero);
      db.exec(`CREATE TEMP TRIGGER fail BEFORE UPDATE OF checkpoint ON games WHEN OLD.hero='${guest.game.hero}'
        BEGIN SELECT RAISE(ABORT,'disk error'); END`);
      expect(() => group.suspend([0])).toThrow("disk error");
      db.exec("DROP TRIGGER fail");
      group = await resume();
      expect(Buffer.compare(group.host.console.state(), hostState)).toBe(0);
      expect(Buffer.compare(group.seats.get(1)?.console.state() ?? Buffer.alloc(0), guestState)).toBe(0);
      expect(group.suspend([0])).toBe(true);
      expect(battlePrompt(group.host.console)).toBeUndefined();
      group = await resume();
      expect(group.canSuspend([0])).toBe(false);
      for (let i = 0; i < 1200 && !group.seats.get(1)?.console.game.party_field_ready(); i++) confirmGuest(i);
      expect(group.seats.get(1)?.console.game.party_field_ready()).toBe(1);
      expect(group.host.console.game.party_field_ready()).toBe(0);
      const returned = group.leave(1);
      const home = await Game.open(db, p, guest.game.hero, guest.save);
      expect(Buffer.compare(home.console.state(), returned.console.state())).toBe(0);
      group = await resume();
      for (let i = 0; i < 800 && group.seats.size; i++) group.advance([{ buttons: i % 30 < 4 ? a : 0 }]);
      expect(group.seats.size).toBe(0);
      expect(group.host.console.game.party_ready(0)).toBe(1);
      const solo = await Game.open(db, p, host.game.hero, host.save);
      expect(Buffer.compare(solo.console.state(), group.host.console.state())).toBe(0);
    } finally {
      setSystemTime();
      db.close();
    }
  },
  20000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a church save and matching regional chapters cannot bypass the main story's inn unlock",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const p = loadProgram(DQIX_ROM);
      const ac = new Accounts(db);
      const { game: host } = await ready(ac, p, "f0");
      const { game: guest } = await ready(ac, p, "1");
      expect(canJoin([host], guest)).toBeUndefined();
      for (const game of [host, guest]) {
        game.console.memory.set([2, 7, 1], 0x02108844);
        expect(canJoin([host], guest)).toContain("Pavo");
        game.console.memory.set([3, 0, 1], 0x02108844);
        expect(canJoin([host], guest)).toContain("Pavo");
        game.console.memory.set([3, 1, 1], 0x02108844);
        expect(canJoin([host], guest)).toBeUndefined();
      }
      guest.console.view.setUint32(0x020f33d8 + 0x5cb0, 4, true);
      expect(canJoin([host], guest)).toContain("different points");
    } finally {
      db.close();
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a Visit restocks together after a menu closes, including after replay",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const friday = Date.UTC(2026, 11, 25, 8);
      setSystemTime(new Date(friday - 60000));
      const p = loadProgram(DQIX_ROM);
      const ac = new Accounts(db);
      const { game: host } = await ready(ac, p, "f0");
      const { game: guest } = await ready(ac, p, "1");
      const block = 0x020f33d8 + 0x5e6c;
      const shop = (g: Game) => g.console.memory.slice(block + 4, block + 0xf8);
      const price = (g: Game) => g.console.view.getUint32(block + 8, true) >>> 7;
      const home = shop(guest);
      p.sales = Array.from({ length: 52 }, (_, j) =>
        Array.from({ length: 6 }, (_, i) => [
          host.console.view.getUint16(0x020f33d8 + 0x2a10 + 2 * i, true),
          1,
          100 + j,
        ]),
      );
      let visit = Visit.start(host, guest);
      for (let i = 0; i < 800; i++) visit.advance([]);
      expect(shop(host)).toEqual(shop(guest));
      const before = price(host);
      for (let i = 0; i < 100; i++) visit.advance([{ buttons: i < 5 ? BUTTONS.x : 0 }]);
      expect(host.console.game.party_field_ready()).toBe(0);
      setSystemTime(new Date(friday + 1000));
      visit = await Visit.open(db, p, host.hero);
      for (let i = 0; i < 50; i++) visit.advance([]);
      expect(price(visit.host)).toBe(before);
      for (let i = 0; i < 300 && price(visit.host) === before; i++)
        visit.advance([{ buttons: i % 60 < 5 ? BUTTONS.b : 0 }]);
      expect(price(visit.host)).not.toBe(before);
      const expected = shop(visit.host);
      setSystemTime(new Date(friday - 60000));
      visit = await Visit.open(db, p, host.hero);
      for (const g of visit.seats.values()) expect(shop(g)).toEqual(expected);
      expect(shop(visit.leave(1))).toEqual(home);
    } finally {
      setSystemTime();
      db.close();
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a returning host regains the donation prompt on another legacy map with a gap between seats",
  async () => {
    const db = openDatabase(":memory:");
    try {
      setSystemTime(new Date(1760000000000));
      const p = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      const host = await ready(accounts, p, "f0", (save) => {
        const local = bossReady(atGrotto(save));
        const first = mapRecords(local)[0];
        if (!first) throw new Error("Missing legacy map");
        first[23] = 1;
        local.writeUInt32LE(Bun.hash.crc32(local.subarray(SLOT + 136, SLOT + 28644)), SLOT + 132);
        return local;
      });
      const guest = await ready(accounts, p, "f1", bossReady);
      const extra = await ready(accounts, p, "f2");
      let group = Visit.start(host.game, extra.game);
      for (let i = 0; i < 350; i++) group.advance([]);
      expect(group.join(guest.game)).toBe(2);
      for (let i = 0; i < 350; i++) group.advance([]);
      group.leave(1);
      expect([...group.seats.keys()]).toEqual([0, 2]);
      approachBoss(group);
      expect(group.host.console.view.getUint8(0x020f33d8 + 0x6450 + 23)).toBe(1);
      const press = (i: number, host: boolean) => {
        const buttons = i % 20 < 4 ? BUTTONS.a : 0;
        group.advance([{ buttons: host ? buttons : 0 }, { buttons: 0 }, { buttons }]);
      };
      for (let i = 0; i < 1000 && !group.canSuspend([0]); i++) press(i, false);
      expect(group.suspend([0])).toBe(true);
      group = await Visit.open(db, p, host.game.hero);
      let prompt = -1;
      for (let i = 0; i < 15000 && prompt < 0; i++) {
        press(i, true);
        for (const [slot, player] of group.seats) {
          const c = player.console;
          if (
            readVitals(c, true)?.battle &&
            c.view.getUint32(c.view.getUint32(0x0210781c, true) + 0x9a0, true) === 6
          )
            prompt = slot;
        }
      }
      expect(prompt).toBe(0);
      // Select Yes on the host. A message on the guest or a different
      // choice in the same window cannot level up the host's map.
      for (let i = 0; i < 60; i++) group.advance([{ buttons: i >= 30 && i < 34 ? BUTTONS.up : 0 }]);
      for (let i = 0; i < 1600 && readVitals(group.host.console, true)?.battle; i++) press(i, true);
      const restored = await Visit.open(db, p, host.game.hero);
      expect(restored.host.console.view.getUint8(0x020f33d8 + 0x6450 + 24)).toBe(2);
    } finally {
      setSystemTime();
      db.close();
    }
  },
  120_000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a guest report replays both seats after the live journal is pruned",
  async () => {
    const root = mkdtempSync(join(tmpdir(), "moment-"));
    try {
      using db = openDatabase(join(root, "play.sqlite"));
      const accounts = new Accounts(db);
      const p = loadProgram(DQIX_ROM);
      const host = await ready(accounts, p, "f0");
      const guest = await ready(accounts, p, "1");
      const visit = Visit.start(host.game, guest.game);
      for (let i = 0; i < 18; i++)
        visit.advance([{ buttons: i < 8 ? BUTTONS.left : 0 }, { buttons: BUTTONS.right }]);
      const before = Array.from(visit.seats, ([slot, g]) => ({ slot, state: g.console.state() }));
      const pixel = Buffer.from(
        "iVBORw0KGgoAAAANSUhEUgAAAAEAAAABCAQAAAC1HAwCAAAAC0lEQVR42mNk+A8AAQUBAScY42YAAAAASUVORK5CYII=",
        "base64",
      );
      const jpeg = await new Bun.Image(pixel).jpeg().bytes();
      const moments = new Moments(p.version);
      const send = (headers: Record<string, string> = {}, body: Uint8Array = jpeg, store = moments) =>
        store.save(
          new Request("http://localhost/", {
            method: "POST",
            body,
            headers: {
              "content-type": "image/jpeg",
              "x-width": "800",
              "x-height": "400",
              "x-ratio": "2",
              "user-agent": "test",
              ...headers,
            },
          }),
          guest.id,
          () => guest,
        );
      for (const headers of [
        { "x-width": "0" },
        { "x-height": "1.5" },
        { "x-ratio": "NaN" },
        { "user-agent": "x".repeat(513) },
        { "content-type": "image/png" },
      ])
        expect(await send(headers)).toBe(400);
      expect(await send({}, jpeg.slice(0, 20), new Moments(p.version))).toBe(400);
      const dir = `${db.filename}.moments`;
      writeFileSync(dir, "unwritable");
      expect(await send({}, jpeg, new Moments(p.version))).toBe(503);
      rmSync(dir);
      mkdirSync(dir);
      for (let i = 0; i < MAX_REPORTS; i++) writeFileSync(join(dir, `${1000000000000 + i}.sqlite`), "");
      expect(await send()).toBe(204);
      expect(await send()).toBe(429);
      visit.advance([]);
      visit.checkpoint();
      const names = await reports(dir);
      expect(names).toHaveLength(MAX_REPORTS);
      expect(names[0]).toBe("1000000000001.sqlite");
      using copy = new Database(join(dir, names.at(-1) ?? ""), { readonly: true });
      const group = await Visit.open(copy, p, host.game.hero);
      for (const { slot, state } of before)
        expect(Buffer.compare(group.seats.get(slot)?.console.state() ?? new Uint8Array(), state)).toBe(0);
    } finally {
      rmSync(root, { recursive: true });
    }
  },
  60000,
);
