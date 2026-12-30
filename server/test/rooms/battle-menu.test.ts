import { expect, test } from "bun:test";
import type { BattleChange, BattlePrompt } from "@dqix/wire/battle";
import type { ActionReply } from "@dqix/wire/messages";
import { required } from "@dqix/world/records";
import { BattleMenu } from "../../../client/src/game/battle-menu.ts";
import { HeldButtons } from "../../../client/src/game/dialogue.ts";
import { readGlyphs } from "../../../client/src/render/fonts.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { loadProgram } from "../../src/console.ts";
import { Browser } from "../../src/next/browser.ts";
import { Sessions } from "../../src/next/session.ts";
import { encounter } from "../encounter.ts";
import { stageBattle } from "./staging.ts";

const { DQIX_ROM, DQIX_STORY_TRIAL, DQIX_QUESTS, DQIX_BASE_SAVE } = process.env;
const compare = test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_QUESTS || !DQIX_BASE_SAVE);

function battle() {
  const { c, save } = encounter(loadProgram(required(DQIX_ROM), ""), undefined, 84);
  const db = openDatabase(":memory:");
  const accounts = new Accounts(db);
  const { id, code } = accounts.provision(save);
  const hero = required(accounts.list(id)[0]).id;
  const { world, rooms } = stageBattle(db, hero, c);
  const sessions = new Sessions(rooms);
  const prompts: BattlePrompt[] = [];
  const replies: ActionReply[] = [];
  const token = required(accounts.signIn(code) ?? undefined);
  function connect() {
    const peer = new Browser(
      world,
      sessions,
      { hero, token, language: 1 },
      (data) => {
        if (typeof data !== "string") return;
        const message = JSON.parse(data);
        if (message.type === "battlePrompt" && message.prompt) prompts.push(message.prompt);
        if (message.type === "actionReply") replies.push(message);
      },
      () => {
        throw Error("Unexpected close");
      },
    );
    sessions.connect(peer);
    return peer;
  }
  let peer = connect();
  const prompt = () => required(prompts.at(-1));
  return {
    c,
    rom: world.places.rom,
    prompt,
    send(action: BattleChange, revision = prompt().revision, id: string = crypto.randomUUID()) {
      peer.receive(JSON.stringify({ type: "menu", action, revision, id }));
      const reply = required(replies.pop());
      expect(reply.id === id).toBeTrue();
      return reply.reason;
    },
    current: () => required(rooms.open(hero)?.fights[0]),
    reconnect() {
      peer.stop();
      peer = connect();
    },
    [Symbol.dispose]() {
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
    ui.refresh(t.prompt());
    const press = (key: number, point?: { x: number; y: number }) => {
      keys.change(key, point);
      expect(ui.input(point, !!point)).toBeTrue();
      keys.change(0);
      ui.input(undefined, false);
      ui.refresh(t.prompt());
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
    press(b);
    press(down);
    press(a);
    press(a);
    press(a);
    press(a);
    expect(sent).toBe(2);
    press(b);
    press(b);
    expect(ui.position).toBe(1);
    press(0, { x: 92, y: 45 });
    expect(ui.position).toBe(2);
    press(0, { x: 92, y: 45 });
    press(a);
    expect(sent).toBe(3);
    press(b);
    press(b);
    expect(ui.partyCommand).toBe("misc");
    expect(t.current().battle.round.turns).toBe(0);
  },
  30000,
);
