import { expect, setSystemTime, test } from "bun:test";
import { mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { Dialogue, Page } from "@dqix/wire/dialogue";
import { type CreateHero, choices } from "@dqix/wire/messages";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { moveCursor } from "../../client/src/game/creation-cursor.ts";
import { keyboard as readKeyboard } from "../../client/src/game/creation-keyboard.ts";
import { Accounts, openDatabase, SESSION_SECONDS } from "../src/accounts.ts";
import { battlePrompt, submitTurn } from "../src/battle.ts";
import { BUTTONS, Console, type Language, loadProgram, type Program } from "../src/console.ts";
import { Creation, fields, finishCreation } from "../src/creation.ts";
import { Conversation } from "../src/dialogue.ts";
import { Game, resetIncompatibleGames } from "../src/game.ts";
import { Controls, parseMessage } from "../src/input.ts";
import { shownBy } from "../src/picture.ts";
import { hasQuickSave, SLOT, savedMap, storable } from "../src/save.ts";
import { finishOpening, opening } from "../src/scene.ts";
import { Visit } from "../src/visit.ts";
import { readVitals } from "../src/vitals.ts";
import { bootTime } from "./replay.ts";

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

test("session access ends at expiry before the next sign-in cleans up", () => {
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db);
    const account = accounts.provision();
    const start = Date.now();
    setSystemTime(start);
    const token = accounts.signIn(account.code) ?? "";
    const expiry = start + SESSION_SECONDS * 1000;
    setSystemTime(expiry - 1);
    expect(accounts.authenticate(token)).toBe(account.id);
    setSystemTime(expiry);
    expect(accounts.authenticate(token)).toBeUndefined();
    expect(accounts.signIn(account.code)).toBeDefined();
    expect(db.query("SELECT count(*) AS n FROM sessions").get()).toEqual({ n: 1 });
  } finally {
    setSystemTime();
    db.close();
  }
});

test("the input queue holds 30 edges and accepts a retry after one drains", () => {
  const keys = new Controls();
  const press = (number: number) => keys.queue({ type: "input", number, buttons: number % 2 });
  for (let i = 1; i <= 30; i++) expect(press(i)).toBe(true);
  expect(press(31)).toBe(false);
  expect(keys.advance().buttons).toBe(1);
  expect(press(31)).toBe(true);
  for (let i = 1; i <= 31; i++) {
    expect(keys.number).toBe(i);
    keys.advance();
    keys.advance();
  }
});

test("press and release survive batching and touch motion is coalesced", () => {
  const keys = new Controls();
  const press = { type: "input", number: 1, buttons: 1 } as const;
  expect(keys.queue(press)).toBe(true);
  expect(keys.queue(press)).toBe(false);
  keys.queue({ ...press, number: 2, buttons: 0 });
  expect(keys.advance().buttons).toBe(1);
  expect(keys.number).toBe(1);
  expect(keys.advance().buttons).toBe(1);
  expect(keys.advance().buttons).toBe(0);
  expect(keys.advance().buttons).toBe(0);
  for (let i = 3; i < 40; i++) keys.queue({ ...press, number: i, touch: { x: i, y: 0 } });
  expect(keys.advance().touch?.x).toBe(3);
  expect(keys.advance().touch?.x).toBe(3);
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

test("both button sampling phases see rapid taps and cancellation discards queued input", () => {
  const keys = new Controls();
  for (const [i, buttons] of [128, 0, 128, 0, 1].entries())
    keys.queue({ type: "input", number: i + 1, buttons });
  const taps = Array.from({ length: 8 }, () => keys.advance().buttons);
  for (const phase of [0, 1]) expect(taps.filter((_, i) => i % 2 === phase)).toEqual([128, 0, 128, 0]);
  expect(keys.number).toBe(4);
  keys.release();
  expect(keys.advance().buttons).toBe(0);
  expect(keys.number).toBe(4);
});

test("a mouse click spans both touch sampling phases before release is acknowledged", () => {
  const keys = new Controls();
  const down = { type: "input", number: 1, buttons: 0, touch: { x: 226, y: 29 } } as const;
  keys.queue(down);
  keys.queue({ type: "input", number: 2, buttons: 0 });
  expect(keys.advance().touch).toEqual(down.touch);
  expect(keys.advance().touch).toEqual(down.touch);
  expect(keys.number).toBe(1);
  expect(keys.advance().touch).toBeUndefined();
  expect(keys.number).toBe(2);
});

test("both touch sampling phases see the first coordinate and two distinct taps", () => {
  const keys = new Controls();
  [10, 90, 0, 40, 0].forEach(
    (x, i) => void keys.queue({ type: "input", number: i + 1, buttons: 0, ...(x && { touch: { x, y: 1 } }) }),
  );
  const taps = Array.from({ length: 10 }, () => keys.advance().touch?.x ?? 0);
  for (const phase of [0, 1]) {
    const sampled = taps.filter((_, i) => i % 2 === phase);
    expect(sampled.filter((x, i) => x && !sampled[i - 1])).toEqual([10, 40]);
  }
});

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
test.skipIf(!DQIX_BASE_SAVE)("provisioning rejects truncated saves and impossible rosters", () => {
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db);
    const save = readFileSync(DQIX_BASE_SAVE);
    expect(() => accounts.provision(save.subarray(0, -1))).toThrow("invalid save");
    for (const [offset, value] of [
      [7577, 255],
      [7577, 5],
      [7577, 0],
      [7573, 4],
      [7573, 255],
      [7574, 0], // Duplicate of the first party member.
    ] as const) {
      const edited = Buffer.from(save);
      for (const slot of [0, SLOT]) {
        edited[slot + offset] = value;
        edited.writeUInt32LE(Bun.hash.crc32(edited.subarray(slot + 136, slot + 28644)), slot + 132);
      }
      expect(() => accounts.provision(edited)).toThrow("invalid save");
    }
    expect(db.query("SELECT 1 FROM accounts").get()).toBeNull();
    accounts.provision(save);
  } finally {
    db.close();
  }
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "reopen the database with a held input and resume the exact game",
  async () => {
    const dir = mkdtempSync(join(tmpdir(), "hero-"));
    const path = join(dir, "test.sqlite");
    let db = openDatabase(path);
    try {
      const p = loadProgram(DQIX_ROM);
      const save = readFileSync(DQIX_BASE_SAVE);
      const accounts = new Accounts(db);
      const account = accounts.provision(save);
      const id = accounts.list(account.id)[0]?.id ?? "";
      const first = await Game.open(db, p, id, save);
      for (let i = 0; i < 803; i++) first.advance({ buttons: i >= 800 ? 32 : i % 80 < 5 ? 1 : 0 });
      const expected = first.console.state();
      db.close();
      db = openDatabase(path);
      let yielded = false;
      setImmediate(() => {
        yielded = true;
      });
      const resumed = await Game.open(db, p, id, save);
      expect(yielded).toBe(true);
      expect(resumed.frame).toBe(803);
      db.exec(
        "CREATE TEMP TRIGGER fail BEFORE INSERT ON snapshots BEGIN SELECT RAISE(ABORT,'disk error'); END",
      );
      expect(() => resumed.checkpoint()).toThrow("disk error");
      db.exec("DROP TRIGGER fail");
      const retry = await Game.open(db, p, id, save);
      expect(Buffer.compare(retry.console.state(), expected)).toBe(0);
      resumed.checkpoint();
      expect(db.query("SELECT 1 FROM inputs").get()).toBeNull();
      expect(Buffer.compare(resumed.console.state(), expected)).toBe(0);
      // No new input row is written while the same direction stays down.
      for (let i = 0; i < 12; i++) {
        resumed.advance({ buttons: BUTTONS.left });
        first.console.frame({ buttons: BUTTONS.left });
      }
      const held = await Game.open(db, p, id, save);
      expect(Buffer.compare(held.console.state(), first.console.state())).toBe(0);
      for (let i = 0; i < 180; i++) {
        const input = { buttons: i % 20 < 4 ? 1 : 0 };
        resumed.advance(input);
        first.console.frame(input);
      }
      expect(Buffer.compare(resumed.console.state(), first.console.state())).toBe(0);
      await expect(Game.open(db, { ...p, version: "other" }, id, save)).rejects.toThrow(
        "Incompatible game checkpoint",
      );
      db.query("DELETE FROM snapshots WHERE hero=?").run(id);
      await expect(Game.open(db, p, id, save)).rejects.toThrow("Missing game snapshot");
      const fresh = new Accounts(db).create(account.id);
      if (!fresh) throw new Error("no slot");
      const next = await Game.open(db, p, fresh.id, null);
      expect(next.console.memory[0x01ffd366]).toBe(21);
      // A nearly empty stack page must survive even when its only byte
      // sits at a boundary. A previously dirty page must clear on restore.
      const memory = next.console.memory;
      const at = 0x03000000 + 59 * 0x40000;
      memory.fill(0, at, at + 0xc000);
      memory[at + 0x3fff] = 7;
      memory[at + 0x4000] = 9;
      const state = next.console.state();
      memory.fill(1, at, at + 0xc000);
      next.console.restore(state);
      expect(memory[at + 0x3fff]).toBe(7);
      expect(memory[at + 0x4000]).toBe(9);
      expect(memory.subarray(at + 0x8000, at + 0xc000).every((b) => !b)).toBe(true);
    } finally {
      db.close();
      rmSync(dir, { recursive: true });
    }
  },
  20000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("a church save rotates the previous backup once", async () => {
  const p = loadProgram(DQIX_ROM);
  const save = readFileSync(DQIX_BASE_SAVE);
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db);
    const { id } = accounts.provision(save);
    const hero = accounts.list(id)[0]?.id ?? "";
    const session = await Game.open(db, p, hero, save);
    for (let i = 0; i < 850; i++) session.advance({ buttons: i % 24 < 5 ? 1 : 0 });
    const row = db
      .query<{ backup: Uint8Array; save: Uint8Array }, [string]>("SELECT backup,save FROM heroes WHERE id=?")
      .get(hero);
    if (!row) throw new Error("missing Hero");
    expect(Buffer.compare(row.save, save)).not.toBe(0);
    expect(Buffer.compare(row.backup, save)).toBe(0);
    expect(Buffer.compare(row.save, session.console.save)).toBe(0);
  } finally {
    db.close();
  }
});

test.skipIf(!DQIX_ROM)(
  "a new Hero can be identified and resumed before a first portable save",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const program = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      const { id } = accounts.provision();
      const slot = accounts.create(id);
      if (!slot) throw new Error("Missing Hero");
      const game = await Game.open(db, program, slot.id, null);
      const action: CreateHero = {
        type: "createHero",
        id: crypto.randomUUID(),
        revision: game.creationRevision ?? "",
        gender: 0,
        body: 2,
        face: 0,
        hair: 0,
        hairColour: 0,
        eyes: 0,
        skin: 3,
        name: [58, 61, 54, 45],
      };
      const active = () => true;
      const initial = game.console.state();
      const other = await Game.open(db, program, slot.id, null);
      for (const field of fields) {
        for (const value of [-1, 0.5, choices[field], null, "0"]) {
          const message = parseMessage(JSON.stringify({ ...action, [field]: value }));
          expect(message?.type).toBe("invalidAction");
        }
      }
      for (const name of [[], [0], [255], Array(9).fill(6), Array(8).fill(112)]) {
        expect((await game.createHero({ ...action, name }, active)).reason).toBeDefined();
      }
      expect((await game.createHero({ ...action, revision: crypto.randomUUID() }, active)).reason).toBe(
        "stale",
      );
      db.exec(
        "CREATE TEMP TRIGGER fail AFTER INSERT ON creations BEGIN SELECT RAISE(ABORT,'disk error'); END",
      );
      await expect(game.createHero(action, active)).rejects.toThrow("disk error");
      db.exec("DROP TRIGGER fail");
      expect(db.query("SELECT * FROM creations").get()).toBeNull();
      expect(Buffer.compare(game.console.state(), initial)).toBe(0);
      const restarted = await Game.open(db, program, slot.id, null);
      expect(Buffer.compare(restarted.console.state(), initial)).toBe(0);
      const accepted = { type: "actionReply", id: action.id } as const;
      const [first, second] = await Promise.all([
        game.createHero(action, active),
        other.createHero({ ...action, id: "second" }, active),
      ]);
      expect(first).toEqual(accepted);
      expect(second.reason).toBe("stale");
      expect(game.frame).toBe(1);

      expect(accounts.list(id)[0]).toMatchObject({
        id: slot.id,
        downloadable: false,
        summary: { name: "rune", level: 1 },
      });
      expect(accounts.hero(id, slot.id)?.save).toBeNull();
      const reopened = await Game.open(db, program, slot.id, null);
      expect(Buffer.compare(game.console.state(), reopened.console.state())).toBe(0);
      expect(await reopened.createHero(action, active)).toEqual(accepted);
      expect(reopened.frame).toBe(1);
      const version = "ab".repeat(32);
      const extended = { ...action, oldField: true };
      expect(parseMessage(JSON.stringify(extended))?.type).toBe("invalidAction");
      db.query("UPDATE creations SET request=?").run(JSON.stringify(extended));
      resetIncompatibleGames(db, { ...program, version });
      expect(accounts.list(id)[0]?.summary?.name).toBe("rune");
      const fresh = await Game.open(db, { ...program, version }, slot.id, null);
      expect(fresh.creationRevision).toBeUndefined();
      expect(await fresh.createHero(action, active)).toEqual(accepted);
      expect(fresh.profile?.name).toBe("rune");
      for (let i = 0; i < 1200 && !opening(fresh.console); i++) fresh.advance({ buttons: 0 });
      expect(opening(fresh.console)).toBe("before");
      expect(readVitals(fresh.console, true)?.members[0]?.name).toBe("rune");
      expect(await fresh.skip("before", active)).toBe(true);
      for (let i = 0; i < 4000 && !fresh.skippable; i++)
        fresh.advance({ buttons: i % 8 < 4 ? BUTTONS.a : 0 });
      expect(await fresh.skip("after", active)).toBe(true);
      for (let i = 0; i < 120; i++) fresh.advance({ buttons: 0 });
      expect(accounts.hero(id, slot.id)?.save).toBeTruthy();
      expect(db.query("SELECT id, request FROM creations").get()).toEqual({ id: action.id, request: null });
      expect(await fresh.createHero(action, active)).toEqual(accepted);
    } finally {
      db.close();
    }
  },
  20000,
);

function createHero(game: Game) {
  // Accept each appearance choice, type a name on the lower screen and confirm.
  const points = [
    { x: 95, y: 88 },
    { x: 143, y: 88 },
    { x: 143, y: 119 },
    { x: 79, y: 88 },
    { x: 219, y: 145 },
  ];
  for (let i = 0; i < 2000; i++) {
    const point = points[Math.floor((i - 820) / 40)];
    const confirm = (i >= 400 && i < 820 && i % 60 < 4) || (i >= 1100 && i < 1105);
    game.advance({
      buttons: confirm ? 1 : 0,
      ...(point && i % 40 >= 20 && i % 40 < 25 ? { touch: point } : {}),
    });
  }
}

test.skipIf(!DQIX_ROM)(
  "a fresh connection during the opening conversation recovers both message palettes",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const program = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      const slot = accounts.create(accounts.provision().id);
      if (!slot) throw new Error("Missing Hero");
      const game = await Game.open(db, program, slot.id, null, 1);
      createHero(game);
      while (game.frame < 7742) game.advance({ buttons: game.frame >= 6470 && game.frame < 6474 ? 1 : 0 });
      const scene = conversation(
        game.console.copy(),
        Array.from({ length: 7500 }, (_, i) => (i % 150 < 4 ? 1 : 0)),
      );
      expect(scene.pages).toBeGreaterThan(4);
      const resumed = await Game.open(db, program, slot.id, null);
      const picture = shownBy(resumed.console, resumed.frame);
      const packet = new Encoder(program.art).encode(picture, [], 0);
      const decoded = new Decoder(new ArtReader(program.rom)).decode(packet);
      const start = 0x05000000;
      expect(decoded.scene.vitals).toBeNull();
      expect(decoded.scene.dialogueNames).toEqual(["rune"]);
      const colours = new Uint8Array(64);
      for (const { address, data } of decoded.memory) {
        if (address >= start && address < start + colours.length)
          colours.set(data.subarray(0, start + colours.length - address), address - start);
      }
      expect(colours.subarray(32).some(Boolean)).toBeTrue();
      expect(Buffer.compare(colours, game.console.memory.subarray(start, start + colours.length))).toBe(0);
    } finally {
      db.close();
    }
  },
  60000,
);

// Compare the value fields written by WriteSaveData, excluding time played,
// and the Hero's live field position. Do not compare pointers or animation.
function progress(c: Console) {
  const state = 0x020f33d8;
  const party = state + 0x2a04;
  const word = (at: number) => c.view.getUint32(at, true);
  const object = word(state + 8 + 4 * word(state + 0x3ac));
  const bytes = (at: number, length: number) => c.memory.slice(at, at + length);
  return {
    place: c.view.getUint16(0x020fb3f0, true),
    position: bytes(object + 0x44, 12),
    story: bytes(state + 0x5cb0, 16),
    flags: bytes(0x02108844, 0x333),
    quests: bytes(0x02109418, 0x178),
    // The title can move the same Hero to a different physical record.
    stats: Array.from({ length: 4 }, (_, i) => state + 0x474 + i * 0x964)
      .filter((at) => c.view.getUint16(at + 0x568, true) === word(state + 0x3ac))
      .map((at) => bytes(at, 0x94)),
    items: bytes(party + 0xc, 0x1c8),
    gear: bytes(party + 0x1d4, 0xbd0),
    gold: bytes(party + 0xf68, 8),
    vitals: readVitals(c),
  };
}

// The opening companion fights alongside the Hero but is missing from
// the command order. Play through victory both ways, including the rewards.
function firstBattle(game: Game) {
  const buttons = game.console.copy();
  for (let i = 0; i < 4000 && !opening(buttons); i++) buttons.frame({ buttons: i % 8 < 4 ? 1 : 0 });
  expect(opening(buttons)).toBe("after");
  let rounds = 0;
  for (let i = 0; i < 4000 && !opening(game.console); i++) {
    const p = battlePrompt(game.console);
    if (!p) {
      game.advance({ buttons: game.console.game.battle_choosing() || i % 8 >= 4 ? 0 : BUTTONS.a });
      continue;
    }
    expect(p.order).toEqual([0]);
    expect(p.members[1]?.control).toBe("ai");
    const target = p.members[0]?.attack?.targets?.[0];
    const turn = submitTurn(game.console, p, {
      commands: [{ member: 0, kind: "attack", ...(target !== undefined && { target }) }],
    });
    if (!("input" in turn)) throw Error(turn.reason);
    const ui = game.console.view.getUint32(game.console.game.battle_prompt() + 4, true);
    const battle = game.console.view.getUint32(ui - 0x3760 + 0x29c, true);
    const round = () => game.console.view.getUint32(battle + 0x8e20, true);
    game.advance(turn.input);
    // No raw button or timeout recovery should be needed to start playback.
    for (let tick = 0; tick < 30 && round() === rounds; tick++) game.advance({ buttons: 0 });
    expect(round()).toBe(++rounds);
  }
  expect(rounds).toBeGreaterThan(0);
  expect(opening(game.console)).toBe("after");
  expect(progress(game.console)).toEqual(progress(buttons));
}

test.skipIf(!DQIX_ROM)(
  "opening skips preserve the battle, field progress and restart in all five languages",
  async () => {
    const program = loadProgram(DQIX_ROM);
    for (const language of [1, 2, 3, 4, 5] as const) {
      const db = openDatabase(":memory:");
      try {
        const accounts = new Accounts(db);
        const slot = accounts.create(accounts.provision().id);
        if (!slot) throw new Error("Missing Hero");
        let game = await Game.open(db, program, slot.id, null, language);
        expect(await game.skip("before", () => true)).toBe(false);
        createHero(game);
        const initial = game.console.state();
        let probes = 0;
        expect(await game.skip("before", () => ++probes < 3)).toBe(false);
        expect(Buffer.compare(game.console.state(), initial)).toBe(0);
        for (const stage of ["before", "after"] as const) {
          expect(opening(game.console)).toBe(stage);
          const watched = game.console.copy();
          for (let i = 0; i < 12000; i++) {
            watched.frame({ buttons: i % 8 < 4 ? 1 : 0 });
            if (stage === "before" ? readVitals(watched)?.battle : watched.game.party_field_ready()) break;
          }
          expect(await game.skip(stage, () => true)).toBe(true);
          expect(progress(game.console)).toEqual(progress(watched));
          expect(opening(game.console)).toBeUndefined();
          const restored = await Game.open(db, program, slot.id, null);
          expect(Buffer.compare(game.console.state(), restored.console.state())).toBe(0);
          game = restored;
          if (stage === "before") {
            expect(readVitals(game.console)?.battle).toBe(true);
            expect(game.console.portable(null)).toBeUndefined();
            expect(await game.skip("after", () => true)).toBe(false);
            firstBattle(game);
          } else {
            expect(game.console.game.party_field_ready()).toBe(1);
            expect(progress(game.console).place).toBe(4105);
            for (let i = 0; i < 60; i++) game.advance({ buttons: 0 });
            const saved = db
              .query<{ save: Uint8Array | null }, [string]>("SELECT save FROM heroes WHERE id=?")
              .get(slot.id)?.save;
            if (!saved) throw new Error("Missing first automatic save");
            expect(hasQuickSave(saved)).toBe(true);
            expect(savedMap(saved, SLOT)).toBe(4105);
            expect(game.hasLog).toBe(false);
            const account = accounts.provision(saved);
            const id = accounts.list(account.id)[0]?.id ?? "";
            const loaded = await Game.open(db, program, id, saved, language);
            for (let i = 0; i < 2000 && !loaded.console.game.party_ready(0); i++)
              loaded.advance({ buttons: i % 60 < 4 ? 1 : 0 });
            expect(loaded.console.game.party_ready(0)).toBe(1);
            expect(progress(loaded.console)).toEqual(progress(game.console));
            // Dismissing a standby adventurer legitimately reduces the roster.
            const standby = 0x020f33d8 + 0x2a04 + 0x2c8c;
            const count = loaded.console.view.getUint8(standby);
            expect(count).toBeGreaterThan(0);
            loaded.console.view.setUint8(standby, count - 1);
            const dismissed = loaded.console.portable(saved);
            expect(dismissed?.[SLOT + 7572]).toBe(count - 1);
          }
        }
      } finally {
        db.close();
      }
    }
  },
  60000,
);

test("skips keep the last held direction without replaying taps", () => {
  const keys = new Controls();
  const press = { type: "input", number: 1, buttons: 1 } as const;
  keys.queue(press);
  keys.release();
  expect(keys.queue(press, true)).toBe(false);
  for (let number = 2; number < 60; number++)
    expect(keys.queue({ ...press, number, buttons: number % 2 }, true)).toBe(true);
  keys.queue({ ...press, number: 60, buttons: 32 }, true);
  expect(keys.number).toBe(0);
  expect(keys.advance().buttons).toBe(32);
  expect(keys.number).toBe(60);
  expect(keys.advance().buttons).toBe(32);
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "automatic saves defer in menus and preserve the log, backup and exact game",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const program = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      const save = readFileSync(DQIX_BASE_SAVE);
      const account = accounts.provision(save);
      const hero = accounts.list(account.id)[0]?.id ?? "";
      const session = await Game.open(db, program, hero, save);
      const latest = () => accounts.hero(account.id, hero)?.save;
      for (let i = 0; i < 3600; i++)
        session.advance({ buttons: i < 330 && i % 60 < 4 ? 1 : i >= 3450 && i < 3454 ? 1024 : 0 });
      expect(session.console.memory[0x01ffd364]).toBe(2);
      const checkpoint = db
        .query<{ checkpoint: number }, [string]>("SELECT checkpoint FROM games WHERE hero=?")
        .get(hero);
      expect(checkpoint?.checkpoint).toBe(900 + (Number.parseInt(hero.slice(0, 6), 16) % 2400));
      expect(latest()).toEqual(new Uint8Array(save));
      session.console.portable = () => {
        throw new WebAssembly.RuntimeError("test writer failure");
      };
      for (let i = 0; i < 120; i++) session.advance({ buttons: i % 60 < 4 ? 2 : 0 });
      expect(latest()).toEqual(new Uint8Array(save));
      const retry = await Game.open(db, program, hero, save);
      expect(retry.frame).toBe(3720);
      expect(Buffer.compare(session.console.state(), retry.console.state())).toBe(0);
      for (let i = 0; i < 120; i++) retry.advance({ buttons: 0 });
      const output = latest();
      if (!output) throw new Error("Missing save");
      expect(hasQuickSave(output)).toBe(true);
      expect(storable(output, save)).toBe(true);
      expect(Buffer.compare(output.subarray(0, SLOT), save.subarray(0, SLOT))).toBe(0);
      const exact = retry.console.state();
      const copy = retry.console.portable(output);
      expect(copy).toBeDefined();
      expect(Buffer.compare(exact, retry.console.state())).toBe(0);
      const reopened = await Game.open(db, program, hero, output);
      expect(Buffer.compare(exact, reopened.console.state())).toBe(0);
      for (let i = 0; i < 3600; i++) reopened.advance({ buttons: 0 });
      const refreshed = latest();
      if (!refreshed) throw new Error("Missing refreshed save");
      expect(Buffer.compare(refreshed, output)).not.toBe(0);
      const row = db
        .query<{ backup: Uint8Array }, [string]>("SELECT backup FROM heroes WHERE id=?")
        .get(hero);
      if (!row) throw new Error("Missing backup");
      expect(Buffer.compare(row.backup, save)).toBe(0);
    } finally {
      db.close();
    }
  },
  20000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a solo-only map cannot remove hidden companions from a download",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const program = loadProgram(DQIX_ROM);
      const save = readFileSync(DQIX_BASE_SAVE);
      for (const slot of [0, SLOT]) {
        save.writeUInt16LE(1, slot + 11476);
        save.writeUInt32LE(Bun.hash.crc32(save.subarray(slot + 136, slot + 28644)), slot + 132);
      }
      const accounts = new Accounts(db);
      const { id } = accounts.provision(save);
      const hero = accounts.list(id)[0]?.id ?? "";
      const game = await Game.open(db, program, hero, save);
      for (let i = 0; i < 3600; i++) game.advance({ buttons: i < 330 && i % 60 < 4 ? 1 : 0 });
      expect(game.console.game.party_ready(0)).toBe(1);
      expect(readVitals(game.console)?.members).toHaveLength(1);
      expect(game.console.portable(save)).toBeUndefined();
      // This can be the first download since recruiting the party.
      expect(game.console.portable(null)).toBeUndefined();
      expect(accounts.hero(id, hero)?.save).toEqual(new Uint8Array(save));
    } finally {
      db.close();
    }
  },
  20000,
);

test.skipIf(!DQIX_ROM)(
  "a new Hero can skip the first offering and the descent to Angel Falls after choosing each",
  async () => {
    const db = openDatabase(":memory:");
    try {
      // NPCs can wander across the path. Use the same game clock as the reference run.
      setSystemTime(new Date(1760000000000));
      const program = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      const slot = accounts.create(accounts.provision().id);
      if (!slot) throw new Error("Missing Hero");
      const game = await Game.open(db, program, slot.id, null);
      createHero(game);
      expect(await game.skip("before", () => true)).toBe(true);
      for (let i = 0; i < 4000 && !game.skippable; i++) game.advance({ buttons: i % 8 < 4 ? BUTTONS.a : 0 });
      expect(await game.skip("after", () => true)).toBe(true);

      const encoder = new Encoder(program.art);
      const { up, down, left, right, a } = BUTTONS;
      function hold(buttons: number, frames: number) {
        for (let i = 0; i < frames; i++) {
          game.advance({ buttons });
          encoder.encode(shownBy(game.console, game.frame), [], 0);
        }
      }
      function confirm(times: number) {
        for (let i = 0; i < times; i++) {
          hold(a, 4);
          hold(0, 16);
        }
      }

      function waitingForChoice() {
        const view = game.console.view;
        const message = view.getUint32(0x0210781c, true);
        return message !== 0 && view.getUint32(message + 0x9a0, true) === 6;
      }

      // Take the south stairs, speak to Apus Major and leave by the balcony.
      hold(0, 100);
      hold(left, 78);
      hold(down, 300);
      hold(right, 81);
      hold(up, 240);
      hold(0, 100);
      expect(progress(game.console).place).toBe(4107);
      hold(up, 240);
      hold(0, 40);
      confirm(85);
      hold(down, 120);
      hold(right, 39);
      hold(down, 210);
      hold(0, 20);
      hold(left, 42);
      hold(down, 125);
      hold(0, 100);
      expect(progress(game.console).place).toBe(4101);

      // Climb the outer stairs and ask the guard to let the Hero through.
      hold(left, 110);
      hold(up, 80);
      hold(right, 124);
      hold(up, 200);
      hold(0, 120);
      hold(left, 168);
      hold(up, 95);
      hold(right, 185);
      hold(0, 30);
      hold(right, 34);
      hold(up, 94);
      hold(0, 60);
      hold(left, 130);
      hold(0, 25);
      hold(a, 5);
      hold(0, 150);
      confirm(22);
      hold(0, 10);
      hold(left, 300);
      hold(0, 30);
      expect(progress(game.console).place).toBe(4103);

      // Follow the spiral ramp to the tree. Leave the yes/no decision to the player.
      hold(up, 197);
      hold(right, 180);
      hold(0, 30);
      hold(right, 465);
      hold(0, 70);
      hold(down, 45);
      hold(right, 36);
      hold(up, 350);
      hold(0, 140);
      hold(up, 300);
      hold(0, 40);
      expect(progress(game.console).place).toBe(4104);
      hold(a, 4);
      hold(0, 90);
      expect(waitingForChoice()).toBe(true);
      expect(await game.skip("offering", () => true)).toBe(false);
      hold(a, 4);
      hold(0, 100);
      expect(game.skippable).toBe("offering");
      expect(await game.skip("after", () => true)).toBe(false);
      async function skipAndResume(stage: "offering" | "descent") {
        const watched = game.console.copy();
        for (let i = 0; i < 4000 && !watched.game.party_field_ready(); i++)
          watched.frame({ buttons: i % 20 < 4 ? a : 0 });
        expect(watched.game.party_field_ready()).toBe(1);
        expect(await game.skip(stage, () => true)).toBe(true);
        expect(game.skippable).toBeUndefined();
        expect(progress(game.console)).toEqual(progress(watched));
        const restored = await Game.open(db, program, game.hero, null);
        expect(Buffer.compare(game.console.state(), restored.console.state())).toBe(0);
        const save = restored.console.portable(null);
        if (!save) throw new Error(`Missing Quick Save after ${stage}`);
        const copy = accounts.provision(save);
        const id = accounts.list(copy.id)[0]?.id ?? "";
        const loaded = await Game.open(db, program, id, save);
        for (let i = 0; i < 2000 && !loaded.console.game.party_ready(0); i++)
          loaded.advance({ buttons: i % 60 < 4 ? a : 0 });
        expect(loaded.console.game.party_ready(0)).toBe(1);
        expect(progress(loaded.console)).toEqual(progress(watched));
      }
      await skipAndResume("offering");

      // Return to the throne room. Reporting to Apus Major unlocks the descent.
      hold(down, 420);
      hold(0, 120);
      hold(left, 320);
      hold(up, 60);
      hold(left, 55);
      hold(down, 280);
      hold(right, 245);
      hold(0, 110);
      hold(down, 130);
      hold(left, 240);
      hold(down, 156);
      hold(right, 197);
      hold(down, 66);
      hold(left, 140);
      hold(down, 42);
      hold(right, 130);
      hold(up, 173);
      hold(0, 130);
      expect(progress(game.console).place).toBe(4107);
      hold(left, 40);
      hold(up, 165);
      hold(right, 33);
      hold(up, 119);
      hold(0, 14);
      hold(up, 16);
      hold(0, 20);
      for (let i = 0; i < 1200; i++) {
        if (i > 30 && game.console.game.party_field_ready()) break;
        hold(i % 20 < 4 ? a : 0, 1);
      }

      // Talk to the angel by the pool, then say yes to leaving.
      hold(0, 40);
      hold(down, 320);
      hold(0, 100);
      hold(down, 101);
      hold(left, 83);
      hold(up, 268);
      hold(0, 40);
      hold(right, 79);
      hold(down, 85);
      hold(0, 40);
      hold(down, 80);
      hold(right, 60);
      hold(up, 22);
      hold(a, 4);
      hold(0, 136);
      expect(waitingForChoice()).toBe(true);
      expect(await game.skip("descent", () => true)).toBe(false);
      for (let i = 0; i < 30 && !game.console.game.party_field_ready(); i++) {
        hold(BUTTONS.b, 4);
        hold(0, 16);
      }
      expect(game.console.game.party_field_ready()).toBe(1);
      expect(progress(game.console).place).toBe(4105);
      expect(game.skippable).toBeUndefined();
      hold(0, 60);
      for (let i = 0; i < 20 && !waitingForChoice(); i++) confirm(1);
      hold(0, 60);
      expect(waitingForChoice()).toBe(true);
      hold(a, 4);
      hold(0, 80);
      expect(game.skippable).toBe("descent");
      const fromPool = await finishOpening(game.console, "descent", () => true);
      if (!fromPool) throw new Error("Cannot finish the descent from the pool");
      // The landing scene starts after a map change. A player joining here
      // must still be able to skip without playing the departure twice.
      for (let i = 0; i < 80 && progress(game.console).place === 4105; i++) confirm(1);
      hold(0, 120);
      expect(progress(game.console).place).toBe(1100);
      expect(game.skippable).toBe("descent");
      await skipAndResume("descent");
      expect(progress(game.console)).toEqual(progress(fromPool));
      expect(progress(game.console).place).toBe(1100);
    } finally {
      setSystemTime();
      db.close();
    }
  },
  30000,
);

test("storage uses WAL NORMAL and refuses unversioned or different schemas", () => {
  const root = mkdtempSync(join(tmpdir(), "schema-"));
  try {
    for (const version of [0, 4]) {
      const file = join(root, String(version));
      const db = openDatabase(file);
      expect(db.query("PRAGMA journal_mode").get()).toEqual({ journal_mode: "wal" });
      expect(db.query("PRAGMA synchronous").get()).toEqual({ synchronous: 1 });
      db.exec(`PRAGMA user_version=${version}`);
      db.close();
      expect(() => openDatabase(file)).toThrow("fresh database");
    }
  } finally {
    rmSync(root, { recursive: true });
  }
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("a build change keeps saves and matching games", () => {
  const db = openDatabase(":memory:");
  try {
    const accounts = new Accounts(db);
    const save = readFileSync(DQIX_BASE_SAVE);
    const { id } = accounts.provision(save);
    const hero = accounts.list(id)[0]?.id;
    const other = accounts.create(id)?.id;
    if (!hero || !other) throw Error("Missing Heroes");
    db.query("INSERT INTO games VALUES (?,'old',2,0,''),(?,'next',4,0,'')").run(hero, other);
    resetIncompatibleGames(db, { ...loadProgram(DQIX_ROM), version: "next" });
    expect(accounts.hero(id, hero)?.save).toEqual(new Uint8Array(save));
    expect(db.query("SELECT hero,frame FROM games").all()).toEqual([{ hero: other, frame: 4 }]);
  } finally {
    db.close();
  }
});

test("upgrade a populated version 1 database in place", () => {
  const dir = mkdtempSync(join(tmpdir(), "creation-"));
  const file = join(dir, "test.db");
  try {
    const db = openDatabase(file);
    const accounts = new Accounts(db);
    const { id } = accounts.provision();
    const slot = accounts.create(id);
    db.exec("DROP TABLE receipts; DROP TABLE creations; PRAGMA user_version=1");
    db.close();
    const migrated = openDatabase(file);
    try {
      expect(migrated.query("PRAGMA user_version").get()).toEqual({ user_version: 3 });
      expect(new Accounts(migrated).list(id)[0]?.id).toBe(slot?.id);
      expect(migrated.query("SELECT * FROM creations").all()).toEqual([]);
    } finally {
      migrated.close();
    }
  } finally {
    rmSync(dir, { recursive: true, force: true });
  }
});

// The keyboard has a separate cursor grid for each layout. Use indices
// into the same list of keys that touch input uses.
function referenceKeyboard(menu: Creation) {
  const list = menu.word(menu.keyboard + 4);
  const { view } = menu.c;
  const ids = new Map<number, number>();
  for (let i = 0; i < view.getUint16(list + 6, true); i++)
    ids.set(view.getInt16(menu.word(list) + 20 * i + 16, true), i);
  return Array.from({ length: view.getUint16(list + 14, true) }, (_, i) => {
    const grid = menu.word(list + 8) + 8 * i;
    const cols = view.getUint8(grid + 1);
    const rows = Array.from({ length: view.getUint8(grid + 2) }, (_, y) =>
      Array.from({ length: cols }, (_, x) => {
        const id = view.getInt16(menu.word(grid + 4) + 2 * (y * cols + x), true);
        return id < 0 ? id : (ids.get(id) ?? -1);
      }),
    );
    return { layout: view.getUint8(grid), rows };
  });
}

test.skipIf(!DQIX_ROM)(
  "every creation option matches D-pad play in each language",
  async () => {
    const program = loadProgram(DQIX_ROM);

    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const id = accounts.provision().id;
      for (const language of [1, 2, 3, 4, 5] as const) {
        const hero = accounts.create(id)?.id;
        if (!hero) throw Error("Missing Hero");
        const game = await Game.open(db, program, hero, null, language);
        const source = game.console;
        const initial = source.state(),
          reference = source.copy(),
          created = source.copy();
        // Prove the browser's keyboard can drive every advertised glyph
        // through the original keyboard, including layout changes.
        const keyboard = new Creation(reference);
        await keyboard.press(0, 70);
        for (const _ of fields) await keyboard.press(BUTTONS.a, 60);
        const font = keyboard.font;
        const sheet = readKeyboard(program.rom, font);
        const list = keyboard.word(keyboard.keyboard + 4);
        const first = keyboard.word(list);
        expect(sheet.keys).toEqual(
          keyboard.keys().map((key, i) => {
            const size = reference.view.getUint8(first + 20 * i + 14);
            return { ...key, width: reference.view.getUint16(0x0217f3b2 + 4 * size, true) };
          }),
        );
        expect(sheet.keyboards).toEqual(referenceKeyboard(keyboard));
        const glyphs = new Set(sheet.keys.flatMap((k) => [k.glyph, k.upper]).filter((id) => id >= 0));
        expect(glyphs.size).toBe(154);
        for (const glyph of glyphs) {
          expect(await keyboard.type([glyph])).toBe(true);
          const at = keyboard.word(keyboard.keyboard + 8);
          const end = reference.memory.indexOf(0, at);
          expect(font[glyph]?.code).toBe(Buffer.from(reference.memory.subarray(at, end)).toString("latin1"));
          await keyboard.press(BUTTONS.b, 8);
        }
        // Vary the combinations too. Both genders cover every option on every page.
        for (const gender of [0, 1])
          for (let n = 0; n < 10; n++) {
            const action: CreateHero = {
              type: "createHero",
              id: "test",
              revision: game.creationRevision ?? "",
              gender,
              body: n % 5,
              hair: n,
              face: (n * 3 + language) % 10,
              hairColour: (n * 7 + gender) % 10,
              skin: n % 8,
              eyes: (n + language) % 8,
              name: [6],
            };
            const result = await finishCreation(source, action, () => true);
            if (!result || result === "name") throw Error("Refused creation");
            created.restore(result.state);
            reference.restore(initial);
            const menu = new Creation(reference);
            await menu.press(0, 100);
            for (const field of fields) {
              const from = menu.appearance[field],
                to = action[field],
                { cols } = menu.grid;
              if (Math.floor(from / cols) !== Math.floor(to / cols))
                await menu.press(to >= cols ? 128 : 64, 10);
              for (let i = 0; i < ((to % cols) - (from % cols) + cols) % cols; i++) await menu.press(16, 10);
              expect(menu.appearance[field]).toBe(to);
              await menu.press(1, 60);
            }
            await menu.press(1, 20);
            await menu.press(8, 20);
            await menu.press(1, 4);
            // Align by story event, not time spent choosing. Compare all 572 bytes
            // of the save writer's Hero record without publishing an early save.
            function record(c: Console) {
              for (let i = 0; i < 1200 && !opening(c); i++) c.frame({ buttons: 0 });
              expect(opening(c)).toBe("before");
              const save = program.writeQuickSave(c.memory);
              if (!save || !hasQuickSave(save)) throw Error("No test save");
              const at = SLOT + 136 + 572 * (save[SLOT + 7572] ?? 0);
              return save.slice(at, at + 572);
            }
            expect(record(created)).toEqual(record(reference));
            expect(progress(created)).toEqual(progress(reference));
          }
        accounts.remove(id, hero);
      }
    } finally {
      db.close();
    }
  },
  120000,
);

test.skipIf(!DQIX_ROM)(
  "an unreadable creation request leaves the Hero free to start over",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const program = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      const hero = accounts.create(accounts.provision().id)?.id;
      if (!hero) throw Error("Missing Hero");
      db.query("INSERT INTO creations VALUES (?,?,?,?,?)").run(hero, "old", "{", 1, "test");
      const game = await Game.open(db, program, hero, null);
      expect(db.query("SELECT * FROM creations").get()).toBeNull();
      const action: CreateHero = {
        ...new Creation(game.console).appearance,
        type: "createHero",
        id: "next",
        revision: game.creationRevision ?? "",
        name: [6],
      };
      expect((await game.createHero({ ...action, name: [255] }, () => true)).reason).toBe("name");
      // A scene on the wrong page should never blame the player's name.
      const start = game.console.state();
      const menu = new Creation(game.console);
      await menu.press(0, 70);
      await menu.press(BUTTONS.a, 60);
      expect((await game.createHero(action, () => true)).reason).toBe("failed");
      game.console.restore(start);
      expect((await game.createHero(action, () => true)).reason).toBeUndefined();
    } finally {
      db.close();
    }
  },
  20000,
);

test.skipIf(!DQIX_ROM)(
  "random creation cursor moves match the scene on every grid, keyboard and page tab",
  async () => {
    const db = openDatabase(":memory:");
    try {
      const program = loadProgram(DQIX_ROM);
      const accounts = new Accounts(db);
      const hero = accounts.create(accounts.provision().id)?.id;
      if (!hero) throw Error("Missing Hero");
      const { console: c } = await Game.open(db, program, hero, null);
      const menu = new Creation(c);
      await menu.press(0, 70);
      const initial = c.state();
      await menu.press(BUTTONS.b, 36);
      expect(c.memory[0x01ffd366]).toBe(20);
      c.restore(initial);
      let seed = 312;
      const directions = [BUTTONS.up, BUTTONS.down, BUTTONS.left, BUTTONS.right];
      const keys = menu.keys();
      async function walk(grid: Parameters<typeof moveCursor>[0], key: number, length: number) {
        let tab = -1;
        const page = Number(menu.step) - 1;
        for (let i = 0; i < length || tab >= 0; i++) {
          seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
          const button = i >= length ? BUTTONS.down : directions[seed >>> 30];
          if (!button) throw Error("Missing direction");
          const dx = Number(button === BUTTONS.right) - Number(button === BUTTONS.left);
          const dy = Number(button === BUTTONS.down) - Number(button === BUTTONS.up);
          ({ key, tab } = moveCursor(grid, key, tab, page, page, dx, dy));
          await menu.press(button, 10);
          const { x, y, cols, dx: sx, dy: sy } = menu.grid;
          const target =
            tab >= 0
              ? { x: 120 + 16 * tab, y: 8 }
              : Array.isArray(grid)
                ? keys[key]
                : { x: x + sx * (key % cols), y: y + sy * Math.floor(key / cols) };
          if (!target) throw Error("Missing cursor target");
          const pos = menu.menu + 0xc4c;
          expect([c.view.getInt16(pos, true), c.view.getInt16(pos + 2, true)]).toEqual([target.x, target.y]);
        }
      }
      for (const field of fields) {
        await walk({ cols: menu.grid.cols, count: choices[field] }, menu.appearance[field], 40);
        await menu.press(BUTTONS.a, 60);
      }
      for (const [layout, action] of [
        [1, 3],
        [2, 1],
        [4, 4],
        [8, 7],
      ] as const) {
        const key = keys.findIndex((k) => k.action === action);
        const grid = referenceKeyboard(menu).find((k) => k.layout & layout);
        if (!grid) throw Error("Missing grid");
        await menu.press(0, 12, keys[key]);
        await walk(grid.rows, key, 160);
      }
    } finally {
      db.close();
    }
  },
  30000,
);

// Compare both consoles on the same ticks, including pauses and all
// intermediate pages. Only replace presses on a recognized native wait.
function conversation(original: Console, buttons: number[]) {
  const local = original.copy();
  const native = new Conversation("hero");
  const browser = new Conversation("hero");
  const expected = new Map<string, Page>();
  let last = 0,
    held = false,
    pages = 0,
    forecasts = 0;
  const choices: string[] = [];
  let previous: Dialogue | undefined, previousNative: Dialogue | undefined;
  for (const [frame, keys] of buttons.entries()) {
    const d = browser.show(local, frame);
    const actual = native.show(original, frame);
    if (d !== previous || actual !== previousNative) {
      // Moving the local cursor does not update the server's cursor or
      // restart its clock. Use the recorded selection for the named choice.
      if (
        d?.prompt &&
        actual?.prompt &&
        previous?.prompt &&
        previous.page.revision === d.page.revision &&
        d.prompt.cursor !== actual.prompt.cursor
      ) {
        expect(d).toEqual({
          ...actual,
          frame: previous.frame,
          prompt: { ...actual.prompt, cursor: previous.prompt.cursor },
        });
      } else expect(d).toEqual(actual);
      if (d && d.page.revision !== previous?.page.revision) {
        const window = original.view.getUint32(0x0210781c, true);
        const rect = original.view.getUint32(window + 0x1e20, true);
        expect(original.view.getUint32(rect + 8, true)).toBe(2);
        const predicted = expected.get(d.page.revision);
        if (predicted) {
          expect(d.page).toEqual(predicted);
          forecasts++;
        }
        for (const page of d.ahead) expected.set(page.revision, page);
      }
    }
    previous = d;
    previousNative = actual;
    if (!keys) held = false;
    if (!last && (keys === 1 || keys === 2) && d?.waiting) {
      const offer = d.prompt;
      const option = keys === 2 ? "cancel" : offer?.options[actual?.prompt?.cursor ?? offer.cursor]?.id;
      const base = { id: String(frame), revision: d.page.revision };
      if (offer && option && (keys !== 2 || offer.cancel)) {
        expect(browser.submit(local, { ...base, type: "choose", option })).toBeUndefined();
        choices.push(option);
        held = true;
      } else if (d.page.end === "next" || d.page.end === "close") {
        expect(browser.submit(local, { ...base, type: "advance" })).toBeUndefined();
        pages++;
        held = true;
      }
    }
    last = keys;
    original.frame({ buttons: keys });
    local.frame(browser.input(local, { buttons: held ? 0 : keys }));
    const answer = browser.committed(local);
    if (answer?.reason) throw Error(`Refused at ${frame}`);
    if (original.messagePage !== local.messagePage) throw Error(`Different page on frame ${frame}`);
    const a = original.view.getUint32(0x0210781c, true),
      b = local.view.getUint32(0x0210781c, true);
    if (a && b && original.view.getUint32(a + 0x78, true) !== local.view.getUint32(b + 0x78, true))
      throw Error(`Different typing position on frame ${frame}`);
  }
  expect(progress(local)).toEqual(progress(original));
  expect(Buffer.compare(local.save, original.save)).toBe(0);
  return { pages, choices, forecasts };
}

function field(program: Program, save: Buffer, language: Language = 1) {
  const c = new Console(program, { bootTime, save, language });
  for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? 1 : 0 });
  expect(c.game.party_ready(0)).toBe(1);
  return c;
}

const { DQIX_QUESTS, DQIX_PARTY_SAVES } = process.env;
const talk = (n: number): number[] =>
  Array.from({ length: n }, (_, i) => (i < 48 ? 0 : i < 66 ? 64 : (i - 66) % 150 < 4 ? 1 : 0));

test.skipIf(!DQIX_ROM || !DQIX_QUESTS)(
  "a town conversation forecasts only matching pages in every language",
  () => {
    const program = loadProgram(DQIX_ROM);
    const save = readFileSync(join(DQIX_QUESTS ?? "", "travel", "start.sav"));
    for (const language of [1, 2, 3, 4, 5] as const) {
      const { choices, forecasts, pages } = conversation(field(program, save, language), talk(1230));
      expect(choices).toContain("yes");
      expect(forecasts).toBeGreaterThan(0);
      expect(pages).toBeGreaterThan(2);
    }
  },
  60000,
);

test.skipIf(!DQIX_ROM || !DQIX_QUESTS)(
  "accept and decline the original quest offer",
  () => {
    const program = loadProgram(DQIX_ROM);
    const dir = join(DQIX_QUESTS ?? "", "item");
    const save = readFileSync(join(dir, "start.sav"));
    // Return to the giver before the quest was taken. Keep the recorded
    // party and inventory, clearing the active slots and this quest's flags.
    const { quest, runs } = JSON.parse(readFileSync(join(dir, "route.json"), "utf8"));
    const slot = save.subarray(SLOT);
    slot[0x3074] = 0;
    slot.fill(0, 0x3078, 0x30f8);
    const flags = 0x300c + (quest >> 1),
      known = 0x2d10 + (quest >> 3);
    slot[flags] = slot.readUInt8(flags) & ~(15 << (4 * (quest % 2)));
    slot[known] = slot.readUInt8(known) & ~(1 << (quest % 8));
    slot.writeUInt32LE(0, 0x3114 + 4 * quest);
    const [map, facing, x, y, z] = runs[1].travel;
    slot.writeUInt16LE(map, 11476);
    slot.writeUInt16LE(map, 27104);
    slot.writeInt16LE(facing, 27106);
    slot.writeInt32LE(x, 27108);
    slot.writeInt32LE(y, 27112);
    slot.writeInt32LE(z, 27116);
    slot.writeUInt32LE(Bun.hash.crc32(slot.subarray(136, 28644)), 132);
    const start = field(program, save);
    for (const decline of [false, true]) {
      const keys = talk(820);
      if (decline) keys.fill(128, 470, 474);
      const { choices } = conversation(start.copy(), keys);
      expect(choices[0]).toBe(decline ? "decline" : "accept");
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE || !DQIX_PARTY_SAVES)(
  "church, service prompts and the inn match the recorded buttons",
  () => {
    const program = loadProgram(DQIX_ROM);
    const church = new Console(program, { bootTime, save: readFileSync(DQIX_BASE_SAVE ?? "") });
    const result = conversation(
      church,
      Array.from({ length: 2400 }, (_, i) => (i >= 600 && i % 200 < 6 ? 1 : 0)),
    );
    expect(result.choices).toContain("yes");
    const c = field(program, readFileSync(join(DQIX_PARTY_SAVES ?? "", "2.sav")));
    const inn = conversation(
      c,
      Array.from({ length: 2200 }, (_, i) => (i < 40 ? 64 : i % 150 < 5 ? 1 : 0)),
    );
    expect(inn.pages).toBeGreaterThan(3);
    expect(inn.forecasts).toBeGreaterThan(0);
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_QUESTS)(
  "lost dialogue replies replay once through a checkpoint and reject stale choices",
  async () => {
    const program = loadProgram(DQIX_ROM);
    const db = openDatabase(":memory:");
    try {
      const save = readFileSync(join(DQIX_QUESTS ?? "", "travel", "start.sav"));
      const accounts = new Accounts(db);
      const hero = accounts.list(accounts.provision(save).id)[0]?.id ?? "";
      const open = () => Game.open(db, program, hero, save);
      const start = field(program, save);
      for (const buttons of talk(100)) start.frame({ buttons });
      (await open()).checkpoint(start.state());
      let game = await open();
      let client = new Conversation(hero);
      const first = client.show(game.console, game.frame);
      if (!first || first.waiting) throw Error("Expected typing");
      const advance = { type: "advance", id: "one", revision: first.page.revision } as const;
      expect(client.submit(game.console, advance)).toBeUndefined();
      expect(client.submit(game.console, advance)).toBeUndefined();
      for (let i = 0; i < 120; i++) {
        game.advance(client.input(game.console, { buttons: 0 }));
        client.show(game.console, game.frame);
        if (game.console.answer) break;
      }
      expect(game.console.answer).toEqual(advance);
      game = await open();
      client = new Conversation(hero);
      expect(client.submit(game.console, advance)).toEqual({ type: "actionReply", id: "one" });
      for (let i = 0; i < 80; i++) game.advance({ buttons: 0 });
      game.checkpoint();
      game = await open();
      const choice = client.show(game.console, game.frame);
      if (!choice?.prompt) throw Error("Expected prompt");
      const early = { buttons: 1, touch: { x: choice.prompt.x, y: choice.prompt.y + 8 } };
      expect(client.input(game.console, early)).toEqual({ buttons: 0 });
      const choose = { type: "choose", option: "no", id: "two", revision: choice.page.revision } as const;
      const other = new Conversation("other");
      other.show(game.console, game.frame);
      expect(other.submit(game.console, choose)?.reason).toBe("stale");
      expect(client.submit(game.console, { ...choose, option: "unused" })?.reason).toBe("stale");
      expect(client.submit(game.console, { ...advance, id: "old" })?.reason).toBe("stale");
      expect(client.submit(game.console, choose)).toBeUndefined();
      for (let i = 0; i < 4; i++) {
        game.advance(client.input(game.console, { buttons: 0 }));
        client.show(game.console, game.frame);
        if (client.committed(game.console)) break;
      }
      game = await open();
      expect(game.console.answer).toEqual(choose);
      client = new Conversation(hero);
      client.show(game.console, game.frame);
      expect(client.submit(game.console, choose)).toEqual({ type: "actionReply", id: "two" });
      expect(client.submit(game.console, { ...choose, option: "yes" })?.reason).toBe("invalid");
      expect(client.submit(game.console, { ...choose, id: "late" })?.reason).toBe("stale");
    } finally {
      db.close();
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_QUESTS)(
  "a Visit keeps the answer on the speaking seat through a group restart",
  async () => {
    const program = loadProgram(DQIX_ROM),
      db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const save = readFileSync(join(DQIX_QUESTS ?? "", "travel", "start.sav"));
      const slot = save.subarray(SLOT);
      slot.set([0, 0, 0, 0, 0, 1], 7572);
      slot.writeUInt32LE(Bun.hash.crc32(slot.subarray(136, 28644)), 132);
      const initial = field(program, save).state();
      async function player() {
        const id = accounts.list(accounts.provision(save).id)[0]?.id ?? "";
        const game = await Game.open(db, program, id, save);
        game.console.restore(initial);
        return game;
      }
      const host = await player(),
        guest = await player(),
        group = Visit.start(host, guest);
      for (let i = 0; i < 180; i++) group.advance([]);
      for (const buttons of talk(295)) group.advance([{ buttons }]);
      const owner = new Conversation(host.hero);
      const other = new Conversation(guest.hero);
      const d = owner.show(host.console, host.frame);
      other.show(guest.console, guest.frame);
      if (!d?.prompt) throw Error("Expected the host's choice");
      const action = { type: "choose", id: "answer", revision: d.page.revision, option: "cancel" } as const;
      expect(other.submit(guest.console, action)?.reason).toBe("stale");
      expect(owner.submit(host.console, action)).toBeUndefined();
      for (let i = 0; i < 4; i++) {
        group.advance([owner.input(host.console, { buttons: 0 })]);
        owner.show(host.console, host.frame);
        if (owner.committed(host.console)) break;
      }
      const resumed = await Visit.open(db, program, host.hero);
      expect(resumed.host.console.answer).toEqual(action);
      expect(resumed.seats.get(1)?.console.answer).toBeUndefined();
      expect(Buffer.compare(resumed.host.console.state(), host.console.state())).toBe(0);
    } finally {
      db.close();
    }
  },
  30000,
);

test("dialogue ids belong to one revision and cannot include raw input", () => {
  const advance = { type: "advance", revision: "abc-12", id: "abc-12_test" } as const;
  const choose = { ...advance, type: "choose", option: "stop-3" } as const;
  for (const valid of [advance, choose]) expect(parseMessage(JSON.stringify(valid))).toEqual(valid);
  for (const invalid of [
    { ...advance, revision: "abc-13" },
    { ...advance, buttons: 1 },
    { ...choose, option: 2 },
    { ...choose, option: "" },
    { ...choose, command: 4 },
  ]) {
    expect(parseMessage(JSON.stringify(invalid))).toEqual({ type: "invalidAction", id: advance.id });
  }
});
