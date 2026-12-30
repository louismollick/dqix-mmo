import { expect, spyOn, test } from "bun:test";
import type { BattleChange, BattlePrompt, BattleUpdate } from "@dqix/wire/battle";
import { commandTick } from "@dqix/wire/battle-events";
import { type ActionReply, FRAME_MS } from "@dqix/wire/messages";
import { required } from "@dqix/world/records";
import { BattleConnection } from "../../../client/src/game/battle/connection.ts";
import { BattleScene } from "../../../client/src/game/battle/scene.ts";
import { BattleTimeline } from "../../../client/src/game/battle/timeline.ts";
import { BattleMenu } from "../../../client/src/game/battle-menu.ts";
import { HeldButtons } from "../../../client/src/game/dialogue.ts";
import { menuData } from "../../../client/src/game/menu-data.ts";
import { readGlyphs } from "../../../client/src/render/fonts.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { battleInput, battlePrompt } from "../../src/battle.ts";
import { type Console, type Language, loadProgram } from "../../src/console.ts";
import { Browser } from "../../src/next/browser.ts";
import { Sessions } from "../../src/next/session.ts";
import { encounter, hold } from "../encounter.ts";
import { stageBattle } from "./staging.ts";

const { DQIX_ROM, DQIX_STORY_TRIAL, DQIX_QUESTS, DQIX_BASE_SAVE } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_QUESTS || !DQIX_BASE_SAVE);

function battle(prepare?: (c: Console) => void, language: Language = 1) {
  const { c, save } = encounter(loadProgram(required(DQIX_ROM), ""), undefined, 84, language);
  prepare?.(c);
  const db = openDatabase(":memory:");
  const accounts = new Accounts(db);
  const { id, code } = accounts.provision(save);
  const hero = required(accounts.list(id)[0]).id;
  const { world, rooms } = stageBattle(db, hero, c);
  const sessions = new Sessions(rooms);
  const prompts: BattlePrompt[] = [];
  const updates: BattleUpdate[] = [];
  const now = spyOn(performance, "now").mockReturnValue(1000);
  const replies: ActionReply[] = [];
  const token = required(accounts.signIn(code) ?? undefined);
  let deadline = 0;
  function connect() {
    const peer = new Browser(
      world,
      sessions,
      { hero, token, language },
      (data) => {
        if (typeof data !== "string") return;
        const message = JSON.parse(data);
        if (message.type === "battlePrompt") {
          updates.push(message);
          if (message.prompt) prompts.push(message.prompt);
        }
        if (message.type === "actionReply") replies.push(message);
      },
      () => {
        throw Error("Unexpected close");
      },
    );
    sessions.connect(peer);
    const opening = required(updates.at(-1));
    deadline = performance.now() + commandTick(opening.facts ?? []) * FRAME_MS;
    now.mockReturnValue(deadline);
    return peer;
  }
  let peer = connect();
  const prompt = () => required(prompts.at(-1));
  return {
    c,
    rom: world.places.rom,
    prompt,
    updates,
    atUnlock(offset = 0) {
      now.mockReturnValue(deadline + offset * FRAME_MS);
    },
    send(action: BattleChange, revision = prompt().revision, id: string = crypto.randomUUID()) {
      peer.receive(JSON.stringify({ type: "menu", action, revision, id }));
      const reply = required(replies.pop());
      expect(reply.id === id).toBeTrue();
      return reply.reason;
    },
    group(tactic: number, revision = prompt().revision, id: string = crypto.randomUUID()) {
      peer.receive(JSON.stringify({ type: "battleMenu", page: "misc", revision, id, tactic }));
      const reply = required(replies.pop());
      expect(reply.id === id).toBeTrue();
      return reply.reason;
    },
    examine(revision = prompt().revision, id: string = crypto.randomUUID()) {
      peer.receive(JSON.stringify({ type: "battleMenu", page: "examine", revision, id }));
      const reply = required(replies.pop());
      expect(reply.id === id).toBeTrue();
      return reply;
    },
    current: () => required(rooms.open(hero)?.fights[0]),
    reconnect() {
      peer.stop();
      peer = connect();
    },
    [Symbol.dispose]() {
      now.mockRestore();
      peer.stop();
      sessions.stop();
      db.close();
    },
  };
}

compare(
  "battle setup changes the waiting player's row, tactic and weapon once without spending a turn",
  () => {
    using t = battle();
    const first = t.prompt();
    const member = required(first.members.find((m) => m.id === 0));
    const setup = required(member.setup);
    const row = setup.row === "front" ? "back" : "front";
    const revision = first.revision;
    const update = { kind: "setLineup" as const, member: 0, row } as const;
    const id = crypto.randomUUID();
    t.atUnlock(-1);
    expect(t.send(update, revision, id)).toBe("stale");
    expect(t.prompt().revision).toBe(revision);
    t.atUnlock();
    expect(t.send(update, revision, id)).toBeUndefined();
    expect(t.send(update, revision, id)).toBeUndefined();
    expect(t.send(update, revision)).toBe("stale");
    const current = () => required(t.prompt().members.find((m) => m.id === 0)?.setup);
    expect(current().row).toBe(row);
    expect(t.send({ kind: "setTactics", member: 0, tactic: 1 })).toBeDefined();
    const companion = required(t.prompt().members.find((m) => m.id !== 0 && m.setup));
    const tactic = companion.setup?.tactic === 1 ? 2 : 1;
    expect(t.send({ kind: "setTactics", member: companion.id, tactic })).toBeUndefined();
    expect(t.prompt().members.find((m) => m.id === companion.id)?.setup?.tactic).toBe(tactic);
    const weapon = required(setup.weapon ?? undefined);
    expect(setup.weapons.includes(weapon)).toBeTrue();
    expect(t.send({ kind: "unequip", member: 0, slot: "weapon" })).toBeUndefined();
    expect(current().weapon === null).toBeTrue();
    t.reconnect();
    expect(current().row).toBe(row);
    expect(current().weapons.includes(weapon)).toBeTrue();
    expect(t.send({ kind: "equip", member: 0, slot: "weapon", item: weapon })).toBeUndefined();
    expect(current().weapon === weapon).toBeTrue();
    expect(t.current().battle.round.turns).toBe(0);
    expect(t.current().answers.length).toBe(0);
  },
  30000,
);

compare(
  "the battle command windows change equipment and formation with keyboard and touch",
  () => {
    using t = battle();
    const keys = new HeldButtons();
    const glyphs = readGlyphs(t.rom.file("data/pack_lv5/fi_s7.bin"), t.rom.file("data/pack_lv5/fd_s7.bin"));
    let sent = 0;
    const ui = new BattleMenu(
      t.rom,
      { family: "Test", weight: 600, glyphs },
      keys,
      (message) => {
        if (message.type === "battleMenu" && message.page === "examine") {
          const reply = t.examine(message.revision, message.id);
          expect(ui.reply(reply)).toBeTrue();
          expect(ui.reply(reply)).toBeFalse();
          return;
        }
        if (message.type === "battleMenu" && "tactic" in message) {
          expect(t.group(message.tactic, message.revision, message.id)).toBeUndefined();
          expect(t.group(message.tactic, message.revision, message.id)).toBeUndefined();
          expect(t.group(message.tactic, message.revision)).toBe("stale");
          sent++;
          return;
        }
        if (message.type !== "menu") throw Error("Unexpected native handoff");
        const action = message.action;
        if (
          action.kind !== "setLineup" &&
          action.kind !== "setTactics" &&
          action.kind !== "equip" &&
          action.kind !== "unequip"
        )
          throw Error("Unexpected change");
        expect(t.send(action, message.revision, message.id)).toBeUndefined();
        sent++;
      },
      () => {},
    );
    // Exercise the real prompt queue without constructing a renderer.
    const connection = new BattleConnection(new BattleTimeline(() => new BattleScene(t.rom)));
    const origin = 7777;
    const opening = required(t.updates.shift());
    connection.receive(opening.facts ?? null, origin, opening.prompt, ui);
    const at = origin + (commandTick(opening.facts ?? []) + 0.1) * FRAME_MS;
    connection.advance(at - FRAME_MS, ui);
    expect(ui.ownsInput).toBeFalse();
    connection.advance(at, ui);
    expect(ui.ownsInput).toBeTrue();
    const press = (key: number, point?: { x: number; y: number }) => {
      keys.change(key, point);
      expect(ui.input(point, !!point)).toBeTrue();
      keys.change(0);
      ui.input(undefined, false);
      for (const update of t.updates.splice(0)) {
        connection.receive(update.facts ?? null, at, update.prompt, ui);
        connection.advance(at + 10 * FRAME_MS, ui);
      }
      expect(ui.windows?.mode).toBe("command");
    };
    const a = 1,
      b = 2,
      up = 64,
      down = 128;
    press(up);
    expect(ui.partyCommand).toBe("misc");
    press(a);
    expect(ui.partyCommand).toBeUndefined();
    press(a);
    press(a);
    press(down);
    press(a);
    expect(sent).toBe(1);
    expect(t.group(6)).toBe("invalid");
    press(up);
    const companions = () => t.prompt().members.filter((m) => m.setup?.tactic != null);
    expect(companions().length).toBeGreaterThan(1);
    expect(ui.position).toBe(companions().length);
    press(a);
    press(down);
    press(a);
    expect(sent).toBe(2);
    expect(companions().every((m) => m.setup?.tactic === 1)).toBeTrue();
    expect(t.prompt().members.find((m) => m.id === 0)?.setup?.tactic).toBeNull();
    press(b);
    press(down);
    press(a);
    press(a);
    press(a);
    press(a);
    expect(sent).toBe(3);
    press(b);
    press(b);
    expect(ui.position).toBe(1);
    press(0, { x: 92, y: 45 });
    expect(ui.position).toBe(2);
    press(0, { x: 92, y: 45 });
    press(down);
    const row = () => t.prompt().members.filter((m) => m.setup)[1]?.setup?.row;
    const initial = row();
    expect(initial).toBeDefined();
    press(a);
    expect(sent).toBe(4);
    expect(ui.position).toBe(1);
    expect(row()).not.toBe(initial);
    const lineup = required(opening.facts?.find((f) => f.kind === "lineup"));
    const seq = required(opening.facts?.at(-1)).seq + 1;
    const tick = commandTick(opening.facts ?? []) + 12;
    const refresh = { ...lineup, seq, tick };
    connection.receive([refresh], origin + tick * FRAME_MS, t.prompt(), ui);
    expect(ui.position).toBe(1);
    connection.advance(origin + (tick + 6) * FRAME_MS, ui);
    expect(ui.position).toBe(1);
    press(a);
    expect(sent).toBe(5);
    expect(row()).toBe(initial);
    press(b);
    press(b);
    expect(ui.partyCommand).toBe("misc");
    press(up);
    press(up);
    expect(ui.partyCommand).toBe("examine");
    press(a);
    expect(ui.partyCommand).toBeUndefined();
    press(0, { x: 58, y: 22 });
    expect(ui.partyCommand).toBe("examine");
    press(a);
    press(b);
    expect(ui.partyCommand).toBe("examine");
    expect(t.current().battle.round.turns).toBe(0);
    connection.receive([], at, null, ui);
    expect(ui.ownsInput).toBeFalse();
    if (lineup.kind !== "lineup") throw Error("Missing first lineup");
    const next = { ...refresh, turn: lineup.turn + 1, seq: seq + 1, tick: tick + 10 };
    connection.receive([next], at, t.prompt(), ui);
    connection.advance(origin + (next.tick + 4.1) * FRAME_MS, ui);
    expect(ui.ownsInput).toBeFalse();
    connection.advance(origin + (next.tick + 5.1) * FRAME_MS, ui);
    expect(ui.ownsInput).toBeTrue();
  },
  30000,
);

function nativeExamine(c: Console, id: string, revision: string) {
  const original = required(battlePrompt(c));
  const input = battleInput(c, original, { type: "battleMenu", page: "examine", id, revision });
  if (!("input" in input)) throw Error("Missing original Examine command");
  c.frame(input.input);
  hold(c, 20);
  const word = (at: number) => c.view.getUint32(at, true);
  const window = word(0x0210781c);
  expect(word(window + 0x998)).toBe(1);
  const start = word(window + 0x5c);
  return Buffer.from(c.memory.subarray(start, start + 0x960))
    .toString("latin1")
    .split("\x00")[0];
}

compare(
  "Examine matches the original page and random draw, including retries after reconnect",
  () => {
    using t = battle();
    const { c } = t;
    const original = required(battlePrompt(c));
    const { revision, commands } = t.prompt();
    expect(commands).toEqual(original.commands);
    const id = crypto.randomUUID();
    const text = nativeExamine(c, id, revision);
    const initial = t.current().battle.round;
    const first = t.examine(revision, id);
    expect(Object.keys(first).sort()).toEqual(["examination", "id", "type"]);
    expect(!!text && first.examination?.[0] === text).toBeTrue();
    const after = t.current().battle.round;
    expect(after.publicSeed).toBe(c.view.getBigUint64(0x02108ddc, true).toString(16));
    expect(after.publicSeed).not.toBe(initial.publicSeed);
    expect(after.battleSeed).toBe(initial.battleSeed);
    expect(t.prompt().revision).toBe(revision);
    t.reconnect();
    t.atUnlock(-1);
    expect(Bun.deepEquals(t.examine(revision, id), first)).toBeTrue();
    expect(t.examine(revision).reason).toBe("stale");
    expect(t.current().battle.round.publicSeed).toBe(after.publicSeed);
    const retry = crypto.randomUUID();
    expect(t.examine(t.prompt().revision, retry).reason).toBe("stale");
    expect(t.current().battle.round.publicSeed).toBe(after.publicSeed);
    t.atUnlock();
    expect(t.examine(t.prompt().revision, retry).reason).toBeUndefined();
    expect(t.current().battle.round.publicSeed).not.toBe(after.publicSeed);
    expect(t.current().battle.round.turns).toBe(0);
    expect(t.current().answers.length).toBe(0);
  },
  30000,
);

for (const [language, rage] of [
  [1, false],
  [1, true],
  [3, false],
] as const) {
  compare(
    `Examine reports one condition per enemy in target order, language ${language}${rage ? " with rage taking priority" : ""}`,
    () => {
      using t = battle((c) => {
        const word = (at: number) => c.view.getUint32(at, true);
        const stats = (id: number) => word(word(0x020f33e0 + 4 * id) + 0x138);
        const first = stats(192);
        c.view.setUint32(first + 20, 0x408, true);
        c.view.setUint32(first + 88, 7, true);
        c.view.setUint8(stats(193) + 36, 3);
        if (rage) {
          c.view.setUint32(first + 24, 0x1000, true);
          c.view.setInt16(first + 46, 0, true);
        }
      }, language);
      const revision = t.prompt().revision,
        id = crypto.randomUUID();
      const text = required(nativeExamine(t.c, id, revision));
      const before = t.current().battle.round.publicSeed;
      const pages = required(t.examine(revision, id).examination);
      expect(pages.length).toBe(2);
      // The reference wraps at the native window width. The command panel
      // reflows words, retaining every character and page break.
      const separator = menuData(t.rom, language).battle(6);
      expect(text.replaceAll("\n", "") === pages.join(separator)).toBeTrue();
      const after = t.current().battle.round.publicSeed;
      expect(after === before).toBe(!rage);
      expect(after).toBe(t.c.view.getBigUint64(0x02108ddc, true).toString(16));
    },
    30000,
  );
}
