import { expect, test } from "bun:test";
import { mkdirSync, mkdtempSync, readFileSync, rmSync } from "node:fs";
import { tmpdir } from "node:os";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { MenuFact } from "@dqix/wire/facts";
import type { MenuRequest, MenuState } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { FieldPlayback } from "../../client/src/game/field-playback.ts";
import { MenuLooks } from "../../client/src/game/menu-look.ts";
import { MenuStream, type MenuUpdate } from "../../client/src/game/menu-stream.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { Receipts } from "../src/actions.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Conversation } from "../src/dialogue.ts";
import { Game, resetIncompatibleGames } from "../src/game.ts";
import { Controls, parseMessage } from "../src/input.ts";
import { readList } from "../src/lists.ts";
import { start } from "../src/main.ts";
import { mayOpen, readMenu } from "../src/menu.ts";
import { MenuChannel } from "../src/menu-channel.ts";
import { publishPlayer, receiveAction } from "../src/player.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "" } = process.env;
const idle = { buttons: 0 };

function expectHiddenList(game: Game) {
  const c = game.console;
  const conversation = new Conversation(game.hero);
  const native = readList(c, "hidden")?.list;
  if (!native) throw Error("Expected an underlying list");
  conversation.show(c, game.frame);
  expect(conversation.list).toBeUndefined();
  const revision = native.revision;
  const pick = { type: "pick", id: `${revision}_test`, revision, row: native.cursor } as const;
  expect(conversation.submit(c, pick)?.reason).toBe("stale");
  expect(conversation.input(c, idle).pick).toBeUndefined();
}

function request(state: MenuState, action: MenuRequest["action"]): MenuRequest {
  return { type: "menu", action, id: crypto.randomUUID(), revision: state.revision };
}
function connect(game: Game) {
  const events: MenuUpdate[] = [];
  const stream = new MenuStream();
  const wire: (MenuFact | ActionReply)[] = [];
  const channel = new MenuChannel(game, (m) => {
    if (m.type === "battlePrompt") return;
    wire.push(m);
    events.push(stream.receive(JSON.parse(JSON.stringify(m))));
  });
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
  function refuse(...actions: MenuRequest["action"][]) {
    const current = state();
    for (const action of actions) {
      const message = request(current, action);
      expect(act(message).reason).toBe("stale");
      expect(state()).toEqual(current);
      expect(game.receipts.find(message.id)?.reason).toBe("stale");
    }
  }
  return { channel, events, wire, state, tick, act, refuse };
}

test("menu requests accept only typed selections", () => {
  expect(parseMessage(JSON.stringify({ type: "menus" }))).toEqual({ type: "menus" });
  expect(parseMessage(JSON.stringify({ type: "menus", buttons: 1 }))).toBeUndefined();
  const message = { type: "menu", id: "id", revision: crypto.randomUUID() };
  const parse = (action: unknown) => parseMessage(JSON.stringify({ ...message, action }))?.type;
  const from = { member: "bag", item: 3 };
  for (const action of [
    { kind: "transfer", from, to: { member: 3, index: 7, item: null } },
    { kind: "moveGear", slot: "head", item: 1, cell: 7, to: null },
    { kind: "sortGear", slot: "weapon", member: 2, by: "equippable" },
    { kind: "openMenu" },
    { kind: "buy", item: 1, count: 2, recipient: "bag", equip: [0, 1] },
    { kind: "sell", from: { member: "wardrobe", item: 3 }, count: 1 },
    { kind: "leaveShop" },
    { kind: "equip", member: 0, slot: "arms", item: 1 },
    { kind: "cast", member: 1, action: 2, target: "party" },
  ])
    expect(parse(action)).toBe("menu");
  for (const action of [
    { kind: "moveGear", slot: "head", item: 1, cell: 272, to: null },
    { kind: "sortGear", slot: "shield", member: 2, by: "rarity" },
    { kind: "sortBag", by: "equippable" },
    { kind: "unknown", member: 0 },
    { kind: "nativePage", page: "save" },
    { kind: "buy", item: 1, count: 1, recipient: "bag", equip: [0, 0] },
    { kind: "buy", item: 1, count: 2, recipient: "bag", equip: [], price: 1 },
    { kind: "sell", from, count: -1 },
    { kind: "sell", from: { member: "wardrobe", item: 3, index: 0 }, count: 1 },
    { kind: "leaveShop", count: 1 },
    { kind: "itemCategory", page: "maps" },
    { kind: "nativePage", page: "important" },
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
      const initial = tab.state();
      const offer = tab.wire[0];
      if (offer?.type !== "menuOffer" || offer.revision === null) throw Error("Missing opening offer");
      expect(initial.menu).toEqual(JSON.parse(JSON.stringify(readMenu(game.console))));
      const stream = new MenuStream();
      expect(JSON.stringify(offer).length).toBeLessThan(JSON.stringify(initial).length);
      expect(stream.receive(JSON.parse(JSON.stringify(offer))).state).toEqual(
        JSON.parse(JSON.stringify(initial)),
      );
      const patch = {
        ...offer,
        sequence: 2,
        previous: initial.revision,
        revision: crypto.randomUUID(),
        open: true,
        changes: {},
      };
      expect(() => stream.receive({ ...patch, sequence: 3 })).toThrow();
      expect(() => stream.receive({ ...patch, previous: crypto.randomUUID() })).toThrow();
      expect(() => stream.receive({ ...patch, changes: { bag: [-1] } })).toThrow();
      expect(() => stream.receive({ ...patch, changes: { gold: NaN } })).toThrow();
      const members = initial.menu.members.map((m) => ({
        ...m,
        appearance: { ...m.appearance, hair: 1.5 },
      }));
      expect(() => stream.receive({ ...patch, changes: { members } })).toThrow();
      expect(stream.receive(patch).state?.menu).toEqual(JSON.parse(JSON.stringify(initial.menu)));
      expect(
        stream.receive({ type: "menuOffer", sequence: 3, previous: patch.revision, revision: null }).state,
      ).toBeNull();
      expect(() => stream.receive({ ...patch, sequence: 4, previous: null })).toThrow();
      tab.refuse({ kind: "healAll" }, { kind: "closeMenu" }, { kind: "leaveShop" });
      const opening = request(tab.state(), { kind: "openMenu" });
      opening.revision = crypto.randomUUID();
      expect(tab.act(opening).reason).toBeUndefined();
      expect(tab.state().open).toBeTrue();
      const opened = tab.wire.at(-1);
      if (opened?.type !== "menuOffer" || opened.revision === null) throw Error("Missing opening reply");
      expect(opened.reply).toEqual({ type: "actionReply", id: opening.id });
      expect(opened.changes.bag).toBeUndefined();
      expect(opened.changes.wardrobe).toBeUndefined();
      expect(opened.changes.members).toBeUndefined();
      tab.refuse({ kind: "openMenu" }, { kind: "leaveShop" });
      const owner = tab.state().menu.members[0];
      if (!owner) throw Error("Missing member");
      for (let i = 0; i < 60 && !game.console.fieldMenu?.ready; i++) tab.tick();
      for (let i = 0; i < 20; i++) tab.tick();
      expectHiddenList(game);
      const outfits = new MenuLooks(program.rom);
      const state = tab.state();
      const beforeLook = game.console.state();
      const models = new Set(state.menu.members.map((member) => outfits.show(member, null)));
      expect(models.size).toBe(state.menu.members.length);
      for (const slot of ["weapon", "shield"] as const) {
        const stack = state.menu.wardrobe
          .find((w) => w.slot === slot)
          ?.stacks.find((s) => s.choices.some((c) => c.member === owner.id && !c.refusal));
        if (!stack) throw Error("Missing alternative");
        const model = outfits.show(owner, { slot, item: stack.item });
        expect(models.has(model)).toBeFalse();
      }
      expect(Buffer.compare(beforeLook, game.console.state())).toBe(0);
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
      const replayed = await open();
      expect(Buffer.compare(replayed.console.state(), recovered.console.state())).toBe(0);
      replayed.checkpoint();
      db.query("UPDATE games SET version=?").run(`${program.checkpointVersion}:${"c".repeat(64)}`);
      resetIncompatibleGames(db, program);
      const resumed = await open();
      expect(resumed.frame).toBe(recovered.frame);
      expect(resumed.console.fieldMenu?.ready).toBeTrue();
      expect(Buffer.compare(resumed.console.state(), recovered.console.state())).toBe(0);
      expect(resumed.receipts.dirty()).toBeTrue();
      const other = connect(resumed);
      const answer = other.act(next);
      expect(answer.reason).toBeUndefined();
      expect(answer.state?.menu.members[0]?.row).not.toBe(owner.row);
      expect(other.act(next)).toEqual(answer);
      expect(other.act({ ...next, action: { kind: "closeMenu" } })).toEqual(answer);
      expect(other.state().open).toBeTrue();
      const controls = new Controls();
      controls.queue({ type: "input", number: 1, buttons: BUTTONS.right });
      controls.queue({ type: "input", number: 2, buttons: 0 });
      receiveAction(resumed, { controls, conversation: new Conversation(hero), menus: other.channel }, next);
      expect(other.events.at(-1)).toEqual(answer);
      expect(controls.advance().buttons).toBe(BUTTONS.right);
      expect(controls.advance().buttons).toBe(BUTTONS.right);
      expect(controls.advance().buttons).toBe(0);
      expect(controls.number).toBe(2);
      expect(resumed.frame).toBe(recovered.frame);
      expect(readMenu(resumed.console)?.members[0]?.row).not.toBe(owner.row);
      const active = connect(resumed);
      const old = request(active.state(), change.action);
      const revive = request(active.state(), { kind: "healAll" });
      expect(active.act(revive).reason).toBeUndefined();
      const swap = request(active.state(), change.action);
      expect(active.act(old).reason).toBe("stale");
      expect(active.state().revision).toBe(swap.revision);
      active.channel.receive(swap);
      active.tick("changed-room");
      expect(active.events.at(-1)).toMatchObject({ reason: "stale" });
      const closing = connect(resumed);
      expect(closing.act(request(state, { kind: "closeMenu" })).reason).toBeUndefined();
      for (let i = 0; i < 180 && (resumed.receipts.dirty() || !mayOpen(resumed.console)); i++)
        resumed.advance(idle);
      expect(resumed.receipts.dirty()).toBeFalse();
      const another = connect(resumed);
      const lost = request(another.state(), { kind: "openMenu" });
      expect(another.act(lost).reason).toBeUndefined();
      resetIncompatibleGames(db, { ...program, version: "new" });
      expect(resumed.receipts.find(lost.id)).toBeUndefined();
      expect(resumed.receipts.find(next.id)).toEqual({ type: "actionReply", id: next.id });
      expect(another.act(next).state?.revision).toBe(another.state().revision);
      const updated = await open();
      for (let i = 0; i < 2000 && !updated.console.game.party_ready(0); i++)
        updated.advance({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 60; i++) updated.advance(idle);
      expect(readMenu(updated.console)?.members[0]?.row).not.toBe(owner.row);
      expect(connect(updated).act(lost).state?.open).toBeTrue();
    } finally {
      db.close();
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a replacement socket closes a hidden menu before sending its first full field picture",
  async () => {
    const accounts = new Accounts(openDatabase(":memory:"));
    const program = loadProgram(DQIX_ROM, "");
    const save = readFileSync(DQIX_BASE_SAVE);
    const account = accounts.provision(save);
    const hero = accounts.list(account.id)[0]?.id;
    if (!hero) throw Error("Missing hero");
    const game = await Game.open(accounts.db, program, hero, save);
    for (let i = 0; i < 2200 && !game.console.game.party_ready(0); i++)
      game.advance({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
    for (let i = 0; i < 60; i++) game.advance(idle);
    game.checkpoint();
    const site = mkdtempSync(join(tmpdir(), "menu-"));
    mkdirSync(join(site, "assets"));
    const server = start(program, accounts, { port: 0, site });
    const origin = server.url.origin;
    const cookie = `session=${accounts.signIn(account.code)}`;
    function tab(retry?: MenuRequest) {
      const socket = new WebSocket(`${origin.replace("http", "ws")}/game?hero=${hero}`, {
        headers: { origin, cookie },
      });
      socket.binaryType = "arraybuffer";
      socket.onopen = () => {
        if (retry) socket.send(JSON.stringify(retry));
        socket.send(JSON.stringify({ type: "menus" }));
      };
      const closed = new Promise<number>((resolve) => {
        socket.onclose = (e) => resolve(e.code);
      });
      const events: MenuUpdate[] = [];
      const stream = new MenuStream();
      const decoder = new Decoder(new ArtReader(program.rom));
      const first = new Promise<ReturnType<Decoder["decode"]>>((resolve, reject) => {
        socket.onerror = () => reject(Error("socket error"));
        socket.onmessage = ({ data }) => {
          if (typeof data === "string") {
            const message: ActionReply | MenuFact = JSON.parse(data);
            events.push(stream.receive(message));
          } else {
            const tick = decoder.tick(new Uint8Array(data));
            if ("hold" in tick) reject(Error("Hold before first field picture"));
            else resolve(tick);
          }
        };
      });
      return { socket, first, closed, events };
    }
    try {
      const first = tab();
      await first.first;
      for (let i = 0; i < 100 && !first.events.length; i++) await Bun.sleep(10);
      const state = first.events[0]?.state;
      if (!state) throw Error("Missing field");
      const message = request(state, { kind: "openMenu" });
      first.socket.send(JSON.stringify(message));
      for (let i = 0; i < 200 && !first.events.at(-1)?.state?.open; i++) await Bun.sleep(10);
      const opened = first.events.at(-1)?.state;
      const member = opened?.menu.members[0];
      if (!opened?.open || !member) throw Error("Missing open menu");
      expect(new MenuLooks(program.rom).show(member, null).models.size).toBeGreaterThan(0);
      const second = tab();
      expect(await first.closed).toBe(4002);
      const picture = await second.first;
      expect(picture.memory).toHaveLength(0);
      expect(picture.drawing).toHaveLength(0);
      expect(picture.field).toBeDefined();
      new FieldPlayback(program.rom).prepare(picture, new Memory());
      expect(picture.scene.hero).toBeDefined();
      expect(picture.models?.size).toBeGreaterThan(0);
      expect(picture.drawing.length).toBeGreaterThan(0);
      expect(picture.scene.screen).toBe("field");
      for (let i = 0; i < 100 && !second.events.length; i++) await Bun.sleep(10);
      expect(second.events[0]?.state?.open).toBeFalse();
      second.socket.send(JSON.stringify(message));
      for (let i = 0; i < 100 && second.events.length < 2; i++) await Bun.sleep(10);
      expect(second.events[1]).toEqual({
        type: "actionReply",
        id: message.id,
        state: second.events[0]?.state ?? null,
      });
      second.socket.close();
      await second.closed;
      // The first message on a fresh socket may retry a lost receipt
      // before the server has attached a new menu channel.
      const third = tab(message);
      await third.first;
      for (let i = 0; i < 100 && !third.events.length; i++) await Bun.sleep(10);
      expect(third.events[0]).toEqual({ type: "actionReply", id: message.id, state: null });
      third.socket.close();
      await third.closed;
    } finally {
      await server.stop();
      rmSync(site, { recursive: true });
      accounts.db.close();
    }
  },
  15000,
);

test("a save retains the latest hundred receipts and busy retries do not consume them", () => {
  const accounts = new Accounts(openDatabase(":memory:"));
  const { db } = accounts;
  try {
    const account = accounts.provision();
    const hero = accounts.create(account.id);
    if (!hero) throw Error("Missing Hero");
    const receipts = new Receipts(db, hero.id);
    db.transaction(() => {
      for (let i = 0; i < 103; i++) receipts.write({ type: "actionReply", id: String(i) });
      receipts.write({ type: "actionReply", id: "busy", reason: "busy" });
      expect(receipts.find("0")).toBeDefined();
      receipts.saved();
    })();
    expect(receipts.find("2")).toBeUndefined();
    expect(receipts.find("3")).toBeDefined();
    expect(receipts.find("102")).toBeDefined();
    expect(receipts.find("busy")).toBeUndefined();
  } finally {
    db.close();
  }
});

const shopFixture = process.env.DQIX_CARTRIDGE;
test.skipIf(!shopFixture || !DQIX_ROM)(
  "a merchant rechecks stock and gold, then recovers a purchase and its receipt together",
  async () => {
    const accounts = new Accounts(openDatabase(":memory:"));
    const { db } = accounts;
    try {
      const dir = join(shopFixture ?? "", "field", "shop");
      const program = loadProgram(DQIX_ROM, "");
      const account = accounts.provision(readFileSync(join(dir, "input.sav")));
      const hero = accounts.list(account.id)[0]?.id;
      if (!hero) throw Error("Missing hero");
      const open = () => Game.open(db, program, hero, accounts.hero(account.id, hero)?.save ?? null);
      const game = await open();
      for (let i = 0; i < 2400 && !game.console.game.party_ready(0); i++)
        game.advance({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      const conversation = new Conversation(hero);
      let greeting = false;
      for (const line of readFileSync(join(dir, "controls"), "utf8").split("\n")) {
        game.advance({ buttons: Number.parseInt(line, 10) || 0 });
        if (game.console.game.shop_root()) break;
        const speech = conversation.show(game.console, game.frame);
        if (speech?.waiting && speech.page.end === "script" && speech.shopGreeting) greeting = true;
      }
      expect(greeting).toBeTrue();
      for (let i = 0; i < 18; i++) game.advance(idle);
      const tab = connect(game);
      expectHiddenList(game);
      // A fresh tab receives the greeting and the offer. The two main text
      // planes and cursor belong to the browser until the farewell starts.
      const encoder = new Encoder(program.art);
      const decoder = new Decoder(new ArtReader(program.rom));
      const player = { controls: new Controls(), conversation, menus: tab.channel };
      const shown = publishPlayer(game, player, () => {}, [])?.shown;
      if (!shown) throw Error("Missing merchant scene");
      expect(shown.scene.dialogue?.shopGreeting).toBeTrue();
      expect(shown.scene.list).toBeUndefined();
      expect(shown.covers).toContainEqual({ at: 0x07000000, size: 64, objects: true });
      const picture = decoder.decode(encoder.encode(shown, [], 0));
      const mainTiles = picture.memory
        .flatMap((m) => m.paint ?? [])
        .filter((p) => p.address >= 0x06000000 && p.address < 0x06004000);
      expect(mainTiles).toHaveLength(0);
      expect(game.console.memory.subarray(0x600e800, 0x600f800).some(Boolean)).toBeTrue();
      for (const { address, data } of picture.memory) {
        const first = Math.max(0, 0x600e800 - address);
        const last = Math.min(data.byteLength, 0x600f800 - address);
        if (first < last)
          expect(
            new Uint8Array(data.buffer, data.byteOffset + first, last - first).some(Boolean),
          ).toBeFalse();
      }
      tab.refuse({ kind: "openMenu" }, { kind: "closeMenu" }, { kind: "healAll" });
      const { gold, shop, bag } = tab.state().menu;
      const row = shop?.stock[0];
      if (!row) throw Error("Missing stock");
      const action: MenuRequest["action"] = {
        kind: "buy",
        item: row.item,
        count: 2,
        recipient: "bag",
        equip: [],
      };
      const c = game.console,
        s = c.game.shop_root();
      const cash = 0x20f33d8 + 0x2a04 + 0xf6c;
      const entry = c.game.shop_item(row.item);
      // Change the quote without touching the inventory or stock IDs.
      const original = c.view.getUint16(entry + 0x1c, true);
      c.view.setUint16(entry + 0x1c, row.price + 1, true);
      expect(c.game.shop_price(entry)).not.toBe(row.price);
      expect(tab.act(request(tab.state(), action)).reason).toBe("stale");
      expect(tab.state().menu.shop?.stock[0]?.price).toBe(c.game.shop_price(entry));
      expect(tab.state().menu.gold).toBe(gold);
      c.view.setUint16(entry + 0x1c, original, true);
      expect(tab.act(request(tab.state(), action)).reason).toBe("stale");
      const stale = request(tab.state(), action);
      c.view.setUint32(cash, gold - 1, true);
      expect(tab.act(stale).reason).toBe("stale");
      expect(tab.state().menu.gold).toBe(gold - 1);
      const quote = request(tab.state(), action);
      c.view.setUint16(s + 0x848, c.view.getUint16(s + 0x84a, true), true);
      expect(tab.act(quote).reason).toBe("stale");
      c.view.setUint16(s + 0x848, row.item, true);
      c.view.setUint32(cash, gold, true);
      tab.tick();
      game.checkpoint();
      const buy = request(tab.state(), action);
      db.exec("CREATE TRIGGER crash AFTER INSERT ON receipts BEGIN SELECT RAISE(ABORT,'crash');END;");
      expect(() => tab.act(buy)).toThrow("crash");
      db.exec("DROP TRIGGER crash");
      const recovered = await open();
      const fresh = connect(recovered);
      expect(fresh.state().menu.gold).toBe(gold);
      expect(recovered.receipts.find(buy.id)).toBeUndefined();
      const next = request(fresh.state(), action);
      expect(fresh.act(buy).reason).toBe("stale");
      expect(fresh.state().revision).toBe(next.revision);
      fresh.channel.receive(next);
      recovered.advance(fresh.channel.input(idle));
      const resumed = await open();
      const other = connect(resumed);
      const result = other.act(next);
      expect(result.reason).toBeUndefined();
      expect(result.state?.menu.gold).toBe(gold - row.price * 2);
      const before = bag.find((stack) => stack.item === row.item)?.count ?? 0;
      expect(result.state?.menu.bag.find((stack) => stack.item === row.item)?.count).toBe(before + 2);
      expect(other.act(next)).toEqual(result);
      expect(other.wire.at(-1)).toEqual({ type: "actionReply", id: next.id });
      // An upgrade before leaving the shop rolls both sides back to the portable save.
      db.exec("SAVEPOINT in_shop");
      resetIncompatibleGames(db, { ...program, version: "another build" });
      expect(resumed.receipts.find(next.id)).toBeUndefined();
      expect(accounts.hero(account.id, hero)?.save).toEqual(readFileSync(join(dir, "input.sav")));
      db.exec("ROLLBACK TO in_shop; RELEASE in_shop");
      expect(other.act(request(other.state(), { kind: "leaveShop" })).reason).toBeUndefined();
      for (let i = 0; i < 360 && !mayOpen(resumed.console); i++)
        resumed.advance({ buttons: i % 60 < 3 ? BUTTONS.b : 0 });
      expect(mayOpen(resumed.console)).toBeTrue();
      for (let i = 0; i < 360 && resumed.receipts.dirty(); i++) resumed.advance(idle);
      expect(resumed.receipts.dirty()).toBeFalse();
      resetIncompatibleGames(db, { ...program, version: "another build" });
      const upgraded = await open();
      for (let i = 0; i < 2400 && !upgraded.console.game.party_ready(0); i++)
        upgraded.advance({ buttons: i % 24 < 4 ? BUTTONS.a : 0 });
      for (let i = 0; i < 60; i++) upgraded.advance(idle);
      expect(upgraded.console.view.getUint32(cash, true)).toBe(gold - row.price * 2);
      expect(upgraded.receipts.find(next.id)).toEqual({ type: "actionReply", id: next.id });
    } finally {
      db.close();
    }
  },
  30000,
);
