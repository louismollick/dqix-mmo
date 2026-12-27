import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import type { MenuRequest, MenuState, MenuUpdate } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Game, resetIncompatibleGames } from "../src/game.ts";
import { parseMessage } from "../src/input.ts";
import { closeMenu, mayOpen, readMenu } from "../src/menu.ts";
import { MenuChannel } from "../src/menu-channel.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
const idle = { buttons: 0 };

function request(state: MenuState, action: MenuRequest["action"]): MenuRequest {
  return { type: "menu", action, id: crypto.randomUUID(), revision: state.revision };
}
function connect(game: Game) {
  const events: (ActionReply | MenuUpdate)[] = [];
  const channel = new MenuChannel(game, (m) => events.push(m));
  channel.publish();
  function state() {
    const value = events.at(-1)?.state;
    if (!value) throw Error("Missing snapshot");
    return value;
  }
  function tick(room?: string) {
    game.advance(channel.input(idle, room));
    channel.publish(room);
  }
  function act(message: MenuRequest) {
    const count = events.length;
    channel.receive(message);
    for (let i = 0; i < 150 && events.length === count; i++) tick();
    const event = events[count];
    if (event?.type !== "actionReply") throw Error("Missing reply");
    expect(event.id).toBe(message.id);
    return event;
  }
  return { channel, events, state, tick, act };
}

test("menu requests accept only typed selections", () => {
  const message = { type: "menu", id: "id", revision: crypto.randomUUID() };
  const parse = (action: unknown) => parseMessage(JSON.stringify({ ...message, action }))?.type;
  const from = { member: "bag", item: 3 };
  for (const action of [
    { kind: "transfer", from, to: { member: 3, index: 7, item: null } },
    { kind: "openMenu" },
    { kind: "equip", member: 0, slot: "arms", item: 1 },
    { kind: "cast", member: 1, action: 2, target: "party" },
  ])
    expect(parse(action)).toBe("menu");
  for (const action of [
    { kind: "healAll", buttons: 4 },
    { kind: "transfer", from, to: { member: 3, index: 8, item: null } },
    { kind: "discard", from: { ...from, index: 1 } },
    { kind: "equip", member: 1, slot: "constructor", item: 1 },
    { kind: "cast", member: 1, action: 2, target: 4 },
    { kind: "setLineup", member: 2 ** 32, row: "back" },
  ])
    expect(parse(action)).toBe("invalidAction");
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "menu receipts follow journal rollback, replay, ownership and portable saves",
  async () => {
    const accounts = new Accounts(openDatabase(":memory:"));
    const { db } = accounts;
    try {
      const program = loadProgram(DQIX_ROM, "");
      const save = readFileSync(DQIX_BASE_SAVE);
      const account = accounts.provision(save);
      const hero = accounts.list(account.id)[0]?.id;
      if (!hero) throw Error("Missing hero");
      const open = () => Game.open(db, program, hero, accounts.hero(account.id, hero)?.save ?? null);
      const game = await open();
      for (let i = 0; i < 2200 && !game.console.game.party_ready(0); i++)
        game.advance({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 60; i++) game.advance(idle);
      const tab = connect(game);
      for (let i = 0; i < 100; i++) tab.tick();
      expect(tab.events).toHaveLength(1);
      const opening = request(tab.state(), { kind: "openMenu" });
      expect(tab.act(opening).reason).toBeUndefined();
      expect(tab.state().open).toBeTrue();
      const owner = tab.state().menu.members[0];
      if (!owner) throw Error("Missing member");
      const change = request(tab.state(), {
        kind: "setLineup",
        member: owner.id,
        row: owner.row === "back" ? "front" : "back",
      });
      game.checkpoint();
      const before = game.frame;
      db.exec("CREATE TRIGGER crash AFTER INSERT ON receipts BEGIN SELECT RAISE(ABORT,'crash');END;");
      expect(() => tab.act(change)).toThrow("crash");
      db.exec("DROP TRIGGER crash");
      const recovered = await open();
      expect(recovered.frame).toBe(before);
      expect(recovered.receipts.find(change.id)).toBeUndefined();
      expect(readMenu(recovered.console)?.members[0]?.row).toBe(owner.row);
      const fresh = connect(recovered);
      expect(fresh.act(change).reason).toBe("stale");
      const next = request(fresh.state(), change.action);
      fresh.channel.receive(next);
      recovered.advance(fresh.channel.input(idle)); // crash after the commit, before publish
      const resumed = await open();
      const other = connect(resumed);
      const answer = other.act(next);
      expect(answer.reason).toBeUndefined();
      expect(answer.state?.menu.members[0]?.row).not.toBe(owner.row);
      expect(other.act(next)).toEqual(answer);
      expect(readMenu(resumed.console)?.members[0]?.row).not.toBe(owner.row);
      const active = connect(resumed);
      const old = request(active.state(), change.action);
      const revive = request(active.state(), { kind: "healAll" });
      expect(active.act(revive).reason).toBeUndefined();
      expect(active.act(old).reason).toBe("stale");
      const swap = request(active.state(), change.action);
      active.channel.receive(swap);
      active.tick("changed-room");
      expect(active.events.at(-1)).toMatchObject({ reason: "stale" });
      resumed.advance(closeMenu);
      for (let i = 0; i < 180 && (resumed.receipts.dirty() || !mayOpen(resumed.console)); i++)
        resumed.advance(idle);
      expect(resumed.receipts.dirty()).toBeFalse();
      const another = connect(resumed);
      const lost = request(another.state(), { kind: "openMenu" });
      expect(another.act(lost).reason).toBeUndefined();
      resetIncompatibleGames(db, "new");
      expect(resumed.receipts.find(lost.id)).toBeUndefined();
      expect(resumed.receipts.find(next.id)).toEqual(answer);
      const updated = await open();
      for (let i = 0; i < 2000 && !updated.console.game.party_ready(0); i++)
        updated.advance({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      expect(readMenu(updated.console)?.members[0]?.row).not.toBe(owner.row);
      expect(connect(updated).act(lost).reason).toBe("stale");
    } finally {
      db.close();
    }
  },
  30000,
);
