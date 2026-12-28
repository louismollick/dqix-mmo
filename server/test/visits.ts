import { Database } from "bun:sqlite";
import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { BattlePrompt, BattleRequest } from "@dqix/wire/battle";
import type { Dialogue } from "@dqix/wire/dialogue";
import type { MenuRequest, MenuState } from "@dqix/wire/menu";
import { FRAME_MS, type MenuAnswer } from "@dqix/wire/messages";
import { MenuStream } from "../../client/src/game/menu-stream.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, type Input, loadProgram } from "../src/console.ts";
import { Conversation } from "../src/dialogue.ts";
import { Game } from "../src/game.ts";
import { Controls } from "../src/input.ts";
import type { Socket } from "../src/main.ts";
import { MenuChannel } from "../src/menu-channel.ts";
import { canJoin, Online } from "../src/online.ts";
import { nextInput, type Player, publishPlayer, receiveAction } from "../src/player.ts";
import { hostOf, Visit } from "../src/visit.ts";
import { heroSlot, readVitals } from "../src/vitals.ts";
import { skillListOpen, warp } from "./grotto.ts";

const { a, b, left, right, up, down } = BUTTONS;
const directions = [left, left | up, up, right | up, right, right | down, down, left | down];
const [count = 4, seed = 1, length = 7200] = process.argv.slice(2, 5).map(Number);
const shop = process.argv[5] === "shop";
assert([count, seed, length].every(Number.isSafeInteger) && count >= 2 && count <= 4 && length > 0);
const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
const program = loadProgram(DQIX_ROM, "");
Date.now = () => 1760000000000;
const db = openDatabase(":memory:");
const ac = new Accounts(db);
const tokens = new Map<string, string>();
const stats = { menus: 0, turns: 0, dialogue: 0, drops: 0, battles: 0, shared: 0 };
let tick = 0;
// Only shrink voluntary actions. Keep answering prompts and trying to regain
// control, or removing every press during a battle would reproduce any stall.
const actions = new Map<number, string>();
let keep: Set<number> | undefined;
function optional(slot: number, description: string) {
  const key = tick * 4 + slot;
  if (keep) return keep.has(key);
  actions.set(key, description);
  return true;
}
function random(n: number) {
  return (limit: number) => {
    n = (Math.imul(n, 1664525) + 1013904223) >>> 0;
    return Math.floor((n * limit) / 4294967296);
  };
}
async function boot(slot: number) {
  const original = readFileSync(join(DQIX_PARTY_SAVES, `f${slot}.sav`));
  const save = shop && !slot ? warp(original, 1103, -13598, 1802, 0) : original;
  const account = ac.provision(save);
  const hero = ac.list(account.id)[0]?.id;
  const token = ac.signIn(account.code);
  assert(hero && token);
  tokens.set(hero, token);
  const game = await Game.open(db, program, hero, save);
  for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
    game.advance({ buttons: i % 60 < 4 ? a : 0 });
  assert(game.console.game.party_ready(0));
  return game;
}
function ready({ console: c }: Game) {
  return !c.fieldMenu && !!c.game.party_field_ready() && readVitals(c)?.battle === false;
}
function position({ console: c }: Game) {
  const at = c.view.getUint32(0x020f33d8 + 8 + 4 * heroSlot(c.view), true);
  return [c.view.getInt32(at + 68, true), c.view.getInt32(at + 76, true)] as const;
}
// Exclude the temporary return item issued to visitors.
function wallet({ console: c }: Game) {
  const word = (at: number) => c.view.getUint32(at, true);
  const party = 0x020f33d8 + 0x2a04;
  const hero = word(word(0x020f33d8 + 8 + 4 * heroSlot(c.view)) + 0x150);
  const items = new Map<number, number>();
  const held: number[] = [];
  function stacks(ids: number, counts: number, size: number) {
    for (let i = 0; i < size; i++) {
      const id = c.view.getInt16(ids + 2 * i, true);
      if (id > 0 && id !== 0x5612) items.set(id, c.view.getUint8(counts + i));
    }
  }
  stacks(word(party), word(party + 4), c.view.getUint16(party + 8, true));
  const gear = party + 0x1d4;
  for (let i = 0; i < 8; i++) {
    stacks(
      word(gear + 0xbd0 + i * 4),
      word(gear + 0xbf0 + i * 4),
      c.view.getUint16(gear + 0xc10 + i * 2, true),
    );
    const id = c.view.getInt16(hero + 0x454 + 2 * i, true);
    if (id > 0 && id !== 0x5612) {
      held.push(id);
      items.set(id, (items.get(id) ?? 0) + 1);
    }
  }
  return {
    gold: word(party + 0xf6c),
    xp: word(hero + 0x138 + 4 * word(hero + 0x950)),
    items,
    held,
  };
}

type Action = MenuRequest | BattleRequest | MenuAnswer;
class Seat {
  player!: Player;
  menu: MenuState | null = null;
  battle: BattlePrompt | null = null;
  speech: Dialogue | undefined;
  purchase: { item: number; price: number; gold: number; request: MenuRequest; paid: boolean } | undefined;
  retried = false;
  reward: { gold: number; xp: number; items: number[] } | undefined;
  offline = 0;
  next = 0;
  queue: { at: number; input: number | Action }[] = [];
  delay: number;
  rand = random(0);
  constructor(
    public game: Game,
    readonly slot: number,
    visit: Visit,
  ) {
    this.delay = Math.round((220 * slot) / (count - 1));
    this.connect(visit);
  }
  connect(visit: Visit) {
    this.queue = [];
    this.menu = this.battle = null;
    this.speech = undefined;
    this.offline = 0;
    this.next = tick + 24;
    const stream = new MenuStream();
    this.player = {
      visit,
      controls: new Controls(),
      conversation: new Conversation(this.game.hero),
      closeMenuOnResume: !!this.game.console.fieldMenu,
      menus: new MenuChannel(this.game, (message) => {
        const m = message.type === "battlePrompt" ? message : stream.receive(message);
        if (m.type === "actionReply" && this.purchase?.request.id === m.id) {
          assert.equal(m.reason, undefined);
          this.purchase.paid = true;
        }
        if (m.type === "battlePrompt") this.battle = m.prompt;
        else if ("state" in m) this.menu = m.state ?? null;
      }),
    };
  }
  choose(rest: boolean, anchor: readonly [number, number]) {
    const id = `s${this.slot}_${tick}`;
    const { speech: d, menu, battle, rand, game } = this;
    // A decision reaches the server after the offer and answer have travelled.
    const at = tick + Math.ceil(this.delay / FRAME_MS);
    this.next = at + 15 + rand(20);
    const send = (input: Action) => this.queue.push({ at, input });
    const tap = (input: number, hold = 4) => {
      this.queue.push({ at, input }, { at: at + hold, input: 0 });
      this.next = Math.max(this.next, at + hold + 3);
    };
    if (battle) {
      const commands = battle.order.map((member) => {
        const m = battle.members.find((x) => x.id === member);
        if (m?.defend && !rest && rand(12) === 0) return { member, kind: "defend" as const };
        const target = m?.attack?.targets?.[0];
        return { member, kind: "attack" as const, ...(target !== undefined && { target }) };
      });
      return send({ type: "submitTurn", id, revision: battle.revision, commands });
    }
    if (menu?.menu.shop) {
      assert.deepEqual(
        menu.menu.members.map((m) => m.id),
        [this.slot],
      );
      const { revision } = menu;
      if (this.purchase?.paid) return send({ type: "menu", id, revision, action: { kind: "leaveShop" } });
      if (!this.purchase) {
        const row = menu.menu.shop.stock[this.slot];
        assert(row && !row.slot);
        const { item, price } = row;
        const request: MenuRequest = {
          type: "menu",
          id,
          revision,
          action: { kind: "buy", item, count: 1, recipient: this.slot ? this.slot : "bag", equip: [] },
        };
        this.purchase = { item, price, gold: menu.menu.gold, request, paid: false };
      } else this.retried = true;
      // A reconnect retries the original action ID, even with a new offer.
      return send(this.purchase.request);
    }
    if (menu?.open) return send({ type: "menu", id, revision: menu.revision, action: { kind: "closeMenu" } });
    if (d?.waiting) {
      const revision = d.page.revision;
      const option = d.prompt?.cancel ? "cancel" : d.prompt?.options[0]?.id;
      if (option) return send({ type: "choose", id, revision, option });
      if (d.page.end === "next" || d.page.end === "close") return send({ type: "advance", id, revision });
    }
    if (shop && this.slot < 2) {
      if (tick === 24) return tap(right | down, this.slot ? 16 : 21);
      if (tick < 85) {
        tap(right, 19);
        this.next = at + 85;
        return;
      }
      if (!this.purchase && ready(game)) tap(a);
      else if (this.purchase?.paid && !ready(game)) tap(b);
      return;
    }
    if (!ready(game)) return tap(skillListOpen(game.console) || !rand(5) ? b : a);
    if (rest) return;
    if (shop && this.slot === 2 && tick >= 190 && tick < 300) return tap(down, 20);
    const roll = rand(16);
    if (roll === 0 && menu && optional(this.slot, "X"))
      return send({ type: "menu", id, revision: menu.revision, action: { kind: "openMenu" } });
    if (shop) return;
    if (roll === 1 && optional(this.slot, "A")) return tap(a);
    if (roll < 4) return;
    const [x, z] = position(game);
    const dx = x - anchor[0],
      dz = z - anchor[1];
    const back =
      (Math.abs(dx) > 40000 ? (dx < 0 ? right : left) : 0) |
      (Math.abs(dz) > 40000 ? (dz < 0 ? down : up) : 0);
    const keys = back || directions[rand(8)] || left,
      hold = 20 + rand(64);
    if (optional(this.slot, `${keys}x${hold}`)) tap(keys, hold);
    else this.next = Math.max(this.next, at + hold + 3);
  }
  input(visit: Visit, rest: boolean, anchor: readonly [number, number]) {
    if (this.offline) {
      if (tick < this.offline) return;
      this.connect(visit);
    }
    if (tick >= this.next) {
      this.rand = random(
        Math.imul(seed + Math.floor(tick / 3600), 7919) + Math.imul(tick * 4 + this.slot, 2654435761),
      );
      if (
        !rest &&
        (!shop || (this.slot > 1 && tick > 120)) &&
        !this.rand(60) &&
        optional(this.slot, "drop")
      ) {
        this.offline = tick + 30 + this.rand(180);
        stats.drops++;
        return;
      }
      this.choose(rest, anchor);
    }
    while (this.queue[0]?.at !== undefined && this.queue[0].at <= tick) {
      const m = this.queue.shift()?.input;
      if (typeof m === "number")
        assert(this.player.controls.queue({ type: "input", number: tick + 1, buttons: m }));
      else if (m) receiveAction(this.game, this.player, m);
    }
    return nextInput(this.game, this.player);
  }
}

// End this async call before the drive. A suspended call to Visit.start
// with two awaited arguments can keep the first Hero and its entire
// original party alive even after the simulated server restart.
async function openVisit() {
  const visit = Visit.start(await boot(0), await boot(1));
  for (let slot = 2; slot < count; slot++) {
    const guest = await boot(slot);
    for (let i = 0; i < 600 && canJoin([...visit.seats.values()], guest); i++) visit.advance([]);
    assert.equal(visit.join(guest), slot);
  }
  for (let i = 0; i < (shop ? 600 : 300); i++) visit.advance([]);
  return visit;
}

async function run() {
  let visit = await openVisit();
  const host = visit.host.hero;
  const anchor = position(visit.host);
  let start = 0,
    snapshot = db.serialize();
  let next: number[] = [];
  async function play(until = Infinity) {
    const db = visit.host.db;
    tick = start;
    const seats = Array.from(visit.seats, ([slot, game]) => new Seat(game, slot, visit));
    for (const s of seats) s.next = next[s.slot] ?? s.next;
    const frames = seats.map((s) => s.game.frame - start);
    const balances = seats.map((s) => wallet(s.game));
    let expected = 0;
    const persisted = db.query<{ hero: string; frame: number; slot: number }, [string]>(
      "SELECT hero,frame,slot FROM seats JOIN games USING(hero) WHERE host=?",
    );
    let lastReady = start,
      participants = 0;
    let started = performance.now(),
      max = 0,
      checkpointMax = 0,
      restoreMs = 0,
      slow = 0;
    const restart = Math.floor(length / 2);
    for (; ; tick++) {
      if (tick % 60 === 0) await new Promise<void>((resolve) => setImmediate(resolve));
      const now = performance.now();
      if (tick > until) return;
      const rest = tick >= length || tick - lastReady > 2000;
      const inputs: Input[] = [];
      for (const s of seats) {
        const input = s.input(visit, rest, anchor);
        if (!input) continue;
        if (input.turn) stats.turns++;
        if (input.menu === "open") stats.menus++;
        if (input.dialogue) stats.dialogue++;
        inputs[s.slot] = input;
      }
      visit.advance(inputs);
      assert.equal(visit.seats.size, count);
      const rows = persisted.all(host);
      assert.equal(rows.length, count);
      for (const { hero, frame, slot } of rows) {
        const game = visit.seats.get(slot);
        assert(game?.hero === hero && game.frame === frame);
      }
      let field = true;
      for (const s of seats) {
        const { game, slot } = s;
        assert.equal(game.frame, (frames[slot] ?? 0) + tick + 1);
        assert(visit.seats.get(slot) === game && game.console.receiveParty);
        // Lose the guest socket between commit and publication of the receipt.
        if (slot === 1 && s.purchase && inputs[slot]?.menuId === s.purchase.request.id) {
          assert.deepEqual(game.receipts.find(s.purchase.request.id), {
            type: "actionReply",
            id: s.purchase.request.id,
          });
          s.offline = tick + 60;
          stats.drops++;
        }
        if (!s.offline) s.speech = publishPlayer(game, s.player, () => {})?.speech;
        if (shop && game.console.game.shop_root() && !s.offline)
          assert(s.menu?.menu.shop, "Missing browser shop");
        if (!ready(game) || s.offline || s.queue.length) field = false;
        if (readVitals(game.console, true)?.battle) {
          participants |= 1 << slot;
          const { view } = game.console;
          const word = (at: number) => view.getUint32(at, true);
          const scene = word(word(word(0x020f33d8) + 0x3718) + 0x6ac);
          if (game.console.game.battle_choosing()) expected |= view.getUint8(word(scene + 0x2a0) + 0x34);
          // The original result panel holds each Hero's own share, even
          // when different encounters overlap in the same Visit.
          if (word(scene + 0xea8) === 9) {
            const items = [];
            if (view.getUint8(scene + 0x5901) & (1 << slot)) {
              for (let i = 0; i < view.getUint8(scene + 0x5900); i++) {
                const at = scene + 0x58d0 + 6 * i;
                items.push(view.getUint16(at, true));
              }
            }
            s.reward = { gold: word(scene + 0x5768), xp: word(scene + 0x5758 + 4 * slot), items };
          }
        } else if (s.reward) {
          const before = balances[slot];
          assert(before);
          const { gold, xp, items } = s.reward;
          before.gold += gold;
          before.xp += xp;
          for (const id of items) before.items.set(id, (before.items.get(id) ?? 0) + 1);
          s.reward = undefined;
        }
      }
      if (field) {
        lastReady = tick;
        assert.equal(expected & ~participants, 0, "Missing battle participant");
        expected = 0;
        for (const { slot, game } of seats) {
          assert.equal(heroSlot(game.console.view), slot);
          assert.equal(game.console.memory[0x020f8af9], count);
          const previous = balances[slot];
          assert(previous);
          const after = wallet(game);
          const buy = seats[slot]?.purchase;
          if (buy && after.gold !== previous.gold) {
            assert.equal(previous.gold, buy.gold);
            previous.gold -= buy.price;
            previous.items.set(buy.item, (previous.items.get(buy.item) ?? 0) + 1);
          }
          // AddItemToBag_020a095c accepts a drop at 99 but leaves the
          // stack full. Items in the Hero's hands do not use that space.
          for (const [id, n] of previous.items)
            if (n > 99) previous.items.set(id, Math.min(n, 99 + after.held.filter((v) => v === id).length));
          assert.deepEqual(after.items, previous.items);
          assert.equal(after.gold, previous.gold);
          assert.equal(after.xp, previous.xp);
          balances[slot] = after;
        }
        if (participants) {
          stats.battles++;
          if (participants === (1 << count) - 1) stats.shared++;
          participants = 0;
        }
        if (tick >= length) {
          if (shop) {
            assert(seats[1]?.retried, "Guest did not retry the lost receipt");
            for (const { slot, purchase } of seats.slice(0, 2)) {
              assert(purchase?.paid, "No purchase receipt");
              assert.equal(balances[slot]?.gold, purchase.gold - purchase.price);
            }
          }
          break;
        }
      }
      assert(tick - lastReady < 9000, "No return to field");
      const elapsed = performance.now() - now;
      if (visit.host.frame % 3600 === visit.host.phase % 3600)
        checkpointMax = Math.max(checkpointMax, elapsed);
      else max = Math.max(max, elapsed);
      if (elapsed > FRAME_MS) slow++;
      if (tick === restart) {
        const restoring = performance.now();
        visit = await Visit.open(db, program, host);
        for (const s of seats) {
          const restored = visit.seats.get(s.slot);
          assert(restored && restored.hero === s.game.hero && restored.frame === s.game.frame);
          assert.equal(
            Buffer.compare(restored.console.state(), s.game.console.state()),
            0,
            `Restart seat ${s.slot}`,
          );
          s.game = restored;
          if (!s.offline) s.connect(visit);
        }
        restoreMs = performance.now() - restoring;
      }
      if (
        !keep &&
        !shop &&
        field &&
        tick - start >= 3600 &&
        seats.every((s) => s.player.controls.idle && s.next > tick + 1)
      ) {
        snapshot = db.serialize();
        start = tick + 1;
        next = seats.map((s) => s.next);
        actions.clear();
      }
      if (!keep && tick % 3600 === 3599) {
        const ms = (performance.now() - started) / 3600;
        const rss = () => Math.round(process.memoryUsage.rss() / 1048576);
        const before = rss();
        if (tick % 36000 === 35999) Bun.gc(true);
        console.log(
          JSON.stringify({
            tick: tick + 1,
            seed: seed + Math.floor(tick / 3600),
            ...stats,
            rss: before,
            ...(tick % 36000 === 35999 && { afterGC: rss() }),
            ms,
            max,
            checkpointMax,
            slow,
            restoreMs,
          }),
        );
        started = performance.now();
        max = checkpointMax = slow = restoreMs = 0;
      }
    }
    const sockets = new Map<string, Socket>();
    const online = new Online(sockets, new Accounts(db));
    for (const { game } of seats) {
      const hero = game.hero;
      sockets.set(hero, {
        data: {
          hero,
          game,
          visit,
          token: tokens.get(hero),
          online: true,
          credit: 6,
          lastSocial: Date.now(),
          encoder: { invalidateDrawing() {} },
        },
        send() {
          return 1;
        },
      } as unknown as Socket);
    }
    function leave(slot: number) {
      const actor = visit.seats.get(slot);
      assert(actor);
      const socket = sockets.get(actor.hero);
      assert(socket);
      online.receive(socket, { type: "leave" });
      assert.equal(visit.seats.size, slot ? count - 1 : 1);
    }
    if (count > 2) leave(1 + random(seed)(count - 1));
    leave(0);
    for (const { game, slot } of seats.slice(1)) {
      assert.equal(hostOf(db, game.hero), undefined);
      assert.deepEqual(wallet(game), balances[slot]);
    }
    for (let i = 0; i < 600 && visit.seats.size; i++) visit.advance([]);
    assert.equal(visit.seats.size, 0);
    assert.equal(hostOf(db, host), undefined);
    if (!keep) console.log(JSON.stringify({ count, seed, tick, ...stats, ended: true }));
  }
  try {
    await play();
  } catch (error) {
    const end = tick;
    console.error({ tick, count, seed, ...stats });
    let keys = [...actions.keys()];
    async function reproduces(candidate: number[]) {
      const copy = Database.deserialize(snapshot);
      copy.exec("PRAGMA foreign_keys=ON");
      keep = new Set(candidate);
      try {
        visit = await Visit.open(copy, program, host);
        await play(end);
        return false;
      } catch (e) {
        return String(e) === String(error);
      } finally {
        copy.close();
      }
    }
    if (await reproduces(keys)) {
      for (let span = Math.ceil(keys.length / 2); span > 0; span = Math.floor(span / 2)) {
        for (let i = keys.length - span; i >= 0; i -= span) {
          const shorter = keys.toSpliced(i, span);
          if (await reproduces(shorter)) keys = shorter;
        }
      }
      console.error(
        "From tick",
        start,
        keys.map((k) => `${Math.floor(k / 4)}#${k % 4}:${actions.get(k)}`).join(" "),
      );
    }
    throw error;
  }
}
try {
  await run();
} finally {
  db.close();
}
