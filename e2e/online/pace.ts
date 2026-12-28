import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { FRAME_MS } from "../../packages/wire/src/messages.ts";
import { battlePrompt } from "../../server/src/battle.ts";
import { BUTTONS, Console } from "../../server/src/console.ts";
import { Conversation } from "../../server/src/dialogue.ts";
import { boot } from "../../server/src/game.ts";
import { readMenu } from "../../server/src/menu.ts";
import { battleState, compareProgress, progress } from "../../server/test/action-replay.ts";
import { atGrotto, skillListOpen } from "../../server/test/grotto.ts";
import { bootTime, referenceMovie } from "../../server/test/replay.ts";
import { field, program, Session } from "./session.ts";

const { a, b, x, up, down, left, right } = BUTTONS;
const { DQIX_QUESTS = "", DQIX_PARTY_SAVES = "", DQIX_CARTRIDGE = "", DQIX_MOVIE_INPUT = "" } = process.env;
function hold(c: Console, n: number, buttons = 0) {
  for (let i = 0; i < n; i++) c.frame({ buttons });
}

// Follow the same legacy map as gameplay.test. Attacking brings this party
// to the winning turn. Trying to flee gives the boss its turns unopposed.
async function legacy(name: string) {
  const save = atGrotto(readFileSync(process.env.DQIX_BASE_SAVE ?? ""));
  const c = new Console(program, { save, bootTime: 1760000000 });
  await boot(c, async () => {});
  function tap(key: number, gap = key === a ? 134 : 25) {
    hold(c, 4, key);
    hold(c, gap);
  }
  for (let i = 0; i < 6; i++) tap(a, 56);
  hold(c, 90);
  hold(c, 115, down);
  hold(c, 235);
  for (const key of [x, a, down, down, a, a, a, a]) tap(key);
  hold(c, 120);
  hold(c, 36, up);
  hold(c, 100);
  for (let i = 0; i < 3; i++) tap(a);
  hold(c, 200);
  assert.equal(progress(c).place, 41101);
  hold(c, 500, up);
  hold(c, 80);
  for (let i = 0; i < 2000 && !c.game.battle_prompt(); i++) hold(c, 1, i % 20 < 4 ? a : 0);
  const rounds = name === "level" ? 3 : name === "loss" ? 9 : 0;
  for (let i = 0; i < rounds; i++) {
    const p = battlePrompt(c);
    assert(p);
    for (const key of name === "level" ? [a, ...p.order.map(() => a)] : [down, down, a]) tap(key, 22);
    for (let j = 0; j < 3200 && !c.game.battle_prompt(); j++) hold(c, 1);
  }
  assert(battlePrompt(c));
  return c;
}

export async function start(name: string) {
  if (["grottoFight", "level", "loss"].includes(name)) return legacy(name);
  if (name === "companion") {
    const c = new Console(program, { bootTime, language: 1 });
    let i = 0;
    for await (const input of referenceMovie(DQIX_MOVIE_INPUT)) {
      c.frame(input);
      if (c.game.battle_prompt()) return c;
      if (++i > 14000) break;
    }
    throw Error("No opening battle");
  }
  if (name === "inn" || name === "deposit" || name === "withdraw") {
    const c = field(join(DQIX_PARTY_SAVES, "2.sav"));
    if (name === "inn") hold(c, 40, up);
    else {
      hold(c, 70);
      hold(c, 45, right);
      hold(c, 62, down);
      hold(c, 30, right);
    }
    return c;
  }
  if (name === "zoom") {
    const c = field();
    hold(c, 115, down);
    hold(c, 235);
    return c;
  }
  if (["door", "shop", "sell", "weapon"].includes(name)) {
    const dir = join(DQIX_CARTRIDGE, "field", name === "door" ? "stairs" : "shop");
    const c = field(join(dir, "input.sav"));
    const keys = readFileSync(join(dir, "controls"), "utf8").split("\n");
    for (const line of keys.slice(0, name === "door" ? 342 : keys.length)) {
      hold(c, 1, parseInt(line, 10));
      if (c.game.shop_root()) break;
    }
    return c;
  }
  if (name === "talk" || name === "dialogue" || name === "alchemy") {
    const c = field(join(DQIX_QUESTS, name === "alchemy" ? "craft" : "travel", "start.sav"));
    hold(c, 48);
    hold(c, 18, up);
    if (name === "dialogue") {
      hold(c, 3, a);
      hold(c, 77);
      assert(decision(c).waiting, "Missing conversation");
    }
    return c;
  }
  if (name === "grotto") return field(join(DQIX_QUESTS, "grotto/start.sav"));
  if (name === "battle" || name === "hold" || name === "flee") {
    const c = field(join(DQIX_PARTY_SAVES, "f0.sav"));
    hold(c, 90);
    for (let i = 0; i < 3000 && !c.game.battle_prompt(); i++)
      hold(c, 1, Math.floor(i / 90) % 2 ? right : left);
    return c;
  }
  return field();
}

export function decision(c: Console) {
  const reader = new Conversation("test"),
    d = reader.show(c, 0),
    list = battlePrompt(c) ? undefined : reader.list;
  return {
    page: d?.page.text,
    end: d?.page.end,
    waiting: d?.waiting,
    options: d?.prompt,
    rows: list?.rows,
    cursor: list?.cursor,
  };
}

export const routes = [
  "menu",
  "list",
  "maps",
  "talk",
  "shop",
  "door",
  "grotto",
  "hold",
  "battle",
  "companion",
  "burst",
  "confession",
  "lineup",
  "sell",
  "flee",
];
export const wider = [
  "divination",
  "inn",
  "deposit",
  "withdraw",
  "weapon",
  "cast",
  "use",
  "zoom",
  "alchemy",
  "grottoFight",
  "level",
  "loss",
];
export async function pace(name: string, rtt = 112) {
  const s = new Session();
  try {
    await s.start(await start(name), () => rtt / 2);
    await s.run(50);
    const c = s.c.copy();
    // A native animation can finish well after the local menu changed.
    // Wait for the selectors, never push through a missing decision with A.
    async function meet(label: string, ready: () => boolean, limit = 240) {
      for (let i = 0; i < limit; i++) {
        if (ready()) return;
        hold(c, 1);
        await s.run(1);
      }
      throw Error(`Missing ${label}`);
    }
    function compare() {
      s.check();
      compareProgress(c, s.c);
      assert.deepEqual(decision(c), decision(s.c), "Different next prompt");
    }
    async function wait(ticks: number) {
      hold(c, ticks);
      await s.run(ticks);
    }
    async function press(key: number, ticks = 3, gap = 100, delay = 0) {
      await s.tap(key, ticks, gap + delay);
      hold(c, delay);
      hold(c, ticks, key);
      hold(c, gap);
    }
    async function menu(...buttons: number[]) {
      for (const key of buttons) {
        if (key === x) fieldAgain();
        else {
          await meet(
            "menu selection",
            () =>
              decision(c).cursor !== undefined &&
              !!s.screen &&
              s.screen.layout !== "field" &&
              !!(s.c.fieldMenu?.ready || s.player.conversation.list),
          );
          if (!s.c.fieldMenu) compare();
          else compareProgress(c, s.c);
        }
        await press(key, 3, Math.max(28, Math.ceil(rtt / FRAME_MS) + 12));
      }
    }
    function fieldAgain() {
      assert(c.game.party_field_ready() && s.ready, "Missing field control");
      compare();
    }
    async function dialogue(key = a, end = "next") {
      // Start both answers on the input's arrival tick so the play clock
      // written at confession also matches, down to the second.
      await press(key, 3, 32, Math.max(0, Math.ceil(rtt / 2 / FRAME_MS) - 1));
      await meet(
        end,
        () => {
          const raw = decision(c),
            online = decision(s.c);
          return !!(
            raw.waiting &&
            online.waiting &&
            raw.end === end &&
            online.end === end &&
            (end !== "choice" || (raw.options && online.options)) &&
            s.screen?.dialogue
          );
        },
        720,
      );
      await wait(Math.ceil(rtt / FRAME_MS) + 24);
      compare();
    }
    const cash = () => Buffer.from(progress(c).gold).readUInt32LE(4);
    const gold = cash();
    compare();
    switch (name) {
      case "menu":
      case "burst": {
        await menu(x, a, down, a);
        await meet(
          "Important Items",
          () => s.screen?.layout === "pages" && !!s.c.fieldMenu?.ready && decision(c).cursor !== undefined,
        );
        assert.deepEqual(s.actions, ["openMenu", "itemCategory"]);
        assert(!s.player.conversation.list);
        compareProgress(c, s.c);
        if (name === "burst") {
          for (const k of [b, b, b, x]) await s.tap(k, 3, 3);
          await s.run(150);
          assert(s.c.fieldMenu?.ready && s.screen?.layout === "menu", "Failed to reopen X");
          await s.tap(b, 3, 75);
          s.check();
          assert(s.ready);
          break;
        }
        await menu(b, b);
        await meet("return to X", () => !!s.c.fieldMenu?.ready);
        await press(b);
        fieldAgain();
        break;
      }
      case "maps":
        await menu(x, a, up, a);
        await meet("maps", () => !!s.player.conversation.list?.pick && !!decision(c).rows);
        await wait(Math.ceil(rtt / FRAME_MS) + 12);
        compare();
        for (const key of [right, BUTTONS.select]) {
          await press(key, 3, 2);
          await press(a);
          assert.equal(decision(c).rows?.length, 2);
          compare();
          await press(b);
          compare();
        }
        break;
      case "list":
        await menu(x, right, up, a, down, down, down, a);
        await meet("list", () => !!s.player.conversation.list?.pick && decision(c).cursor !== undefined);
        compare();
        await press(down);
        compare();
        await press(a);
        assert(s.actions.includes("pick"));
        compare();
        await menu(b, b, b);
        await meet("fast X after list", () => !!s.c.fieldMenu?.ready);
        await press(b);
        fieldAgain();
        break;
      case "grotto":
        await menu(x, b);
        fieldAgain();
        break;
      case "talk":
        await dialogue();
        await dialogue(a, "choice");
        await dialogue();
        assert.deepEqual(s.actions, ["advance", "choose"]);
        break;
      case "confession":
      case "divination": {
        const writes = c.saveWrites;
        await dialogue(a, "script");
        if (name === "confession") {
          await dialogue();
          await dialogue(a, "script");
          await dialogue();
          assert(c.saveWrites > writes && s.c.saveWrites > writes);
          assert.equal(Buffer.compare(c.save, s.c.save), 0, "Saved bytes");
          await dialogue(a, "close");
        } else {
          await dialogue(down, "script");
          for (let i = 0; i < 5; i++) await dialogue();
          await dialogue(a, "script");
          await dialogue(b, "close");
        }
        await press(a);
        fieldAgain();
        break;
      }
      case "inn":
        await dialogue(); // Erinn announces the special guests before offering a room.
        await dialogue();
        await dialogue(a, "script");
        await dialogue();
        await dialogue();
        await dialogue(a, "script");
        await dialogue(a, "close");
        await dialogue(a, "close");
        await press(a);
        fieldAgain();
        assert.equal(cash(), gold - 3);
        break;
      case "deposit":
      case "withdraw": {
        const bank = readMenu(c)?.bank;
        assert(bank !== undefined);
        for (let i = 0; i < 3; i++) await dialogue();
        await dialogue(a, "script");
        if (name === "withdraw") await dialogue(down, "script");
        await dialogue(a, "script");
        await dialogue(up, "script");
        await dialogue();
        await dialogue(a, "close");
        await press(a);
        fieldAgain();
        const amount = name === "deposit" ? 1000 : -1000;
        assert.equal(readMenu(c)?.bank, bank + amount);
        assert.equal(cash(), gold - amount);
        break;
      }
      case "lineup":
      case "cast":
      case "use": {
        const row = readMenu(c)?.members[0]?.row;
        if (name === "lineup") await menu(x, right, up, a, down, a, right, a);
        if (name === "cast") await menu(x, right, a, a, down, a, a);
        if (name === "use") await menu(x, a, a, down, a, down, a, a, a);
        const kind = name === "lineup" ? "setLineup" : name;
        await meet(kind, () => s.actions.includes(kind));
        await wait(120);
        compareProgress(c, s.c);
        for (let i = 0; i < 6 && !(c.game.party_field_ready() && s.ready); i++) await press(b, 3, 46);
        fieldAgain();
        assert.deepEqual(s.actions, ["openMenu", kind, "closeMenu"]);
        if (name === "lineup") {
          const after = readMenu(c)?.members[0]?.row;
          assert(after && after !== row);
          assert.equal(readMenu(s.c)?.members[0]?.row, after);
        }
        break;
      }
      case "zoom":
        await menu(x, right, a, a, a);
        // The worker still owns the spell menu until the destination list arrives.
        await wait(Math.ceil(rtt / FRAME_MS) + 8);
        await meet(
          "destination",
          () =>
            !!s.player.conversation.list?.pick &&
            decision(c).rows?.length === s.player.conversation.list.rows.length,
        );
        compare();
        await press(a);
        await press(a);
        await meet("arrival", () => !!c.game.party_field_ready() && s.ready && !!s.screen?.map, 720);
        fieldAgain();
        assert.equal(progress(c).place, 20001);
        assert(s.actions.includes("nativeSpell"));
        break;
      case "alchemy": {
        await dialogue(a, "choice");
        for (const key of [a, a, up, a]) {
          await press(key);
          await meet(
            "recipe list",
            () => s.screen?.layout === "pages" && !!s.player.conversation.list && !!decision(c).rows,
          );
          compare();
        }
        const stock = progress(c).items.slice();
        for (let i = 0; i < 8; i++) {
          await press(a, 3, i === 4 ? 480 : 147);
          assert.equal(s.screen?.layout, "pages");
          compare();
        }
        assert(!Bun.deepEquals(stock, progress(c).items));
        await press(b);
        await press(b);
        await dialogue(b, "close");
        await press(a);
        fieldAgain();
        break;
      }
      case "sell":
      case "weapon":
      case "shop": {
        assert(c.game.shop_root() && s.screen?.layout === "menu");
        // The original charges before the recipient selection. Compare once
        // both have handed the item over and again at the closing message.
        const sell = name === "sell",
          weapon = name === "weapon";
        const path = sell
          ? [down, a, a, a, a, a, a]
          : weapon
            ? [a, a, down, down, down, down, down, a, a, a]
            : [a, a, a, a, a, a];
        const trade = sell ? "sell" : "buy";
        for (const [i, key] of path.entries()) {
          await press(key);
          const layout = sell ? (i === 4 || i === 5 ? "pages" : "menu") : i ? "pages" : "menu";
          await meet(
            "merchant",
            () =>
              s.screen?.layout === layout &&
              !!(decision(c).waiting || decision(c).rows || (sell ? i === 4 : !weapon && i === 2)),
          );
        }
        assert.deepEqual(s.actions, [trade]);
        compareProgress(c, s.c);
        assert(sell ? cash() > gold : cash() < gold);
        for (const key of weapon ? [a, a, b, b] : [a, b, b, b]) await press(key);
        await meet(
          "closing dialogue",
          () => !!s.screen?.dialogue && !!decision(c).waiting && !!decision(s.c).waiting,
        );
        assert.deepEqual(s.actions, [trade, "leaveShop"]);
        compare();
        break;
      }
      case "level":
      case "loss":
      case "grottoFight": {
        const p = battlePrompt(c);
        assert(p && s.screen?.party?.battle);
        assert.equal(progress(c).place, 41101);
        const loss = name === "loss";
        for (const k of loss ? [down, down, a] : [a, ...p.order.map(() => a)]) await press(k, 3, 22);
        assert.deepEqual(s.actions, [loss ? "flee" : "submitTurn"]);
        if (name === "grottoFight") {
          await meet(
            "next round",
            () => !!(battlePrompt(c) && battlePrompt(s.c) && s.screen?.partyCommand),
            2000,
          );
          compare();
          break;
        }
        const phase = loss ? 10 : 9;
        await meet(
          "battle result",
          () => battleState(c).phase === phase && battleState(s.c).phase === phase,
          2200,
        );
        await wait(180);
        compare();
        if (loss) {
          await dialogue(a, "close");
          assert.equal(cash(), Math.floor(gold / 2));
          await press(a);
          await meet("revival", () => !!c.game.party_field_ready() && s.ready && !!s.screen?.map, 600);
          fieldAgain();
          assert.equal(progress(c).place, 109);
          assert(progress(c).vitals?.members.every((m) => m.hp > 0));
        } else {
          for (let i = 0; i < 10 && !skillListOpen(c); i++) {
            await press(a, 3, 115);
            compare();
          }
          assert(skillListOpen(c) && skillListOpen(s.c) && s.screen?.layout === "pages");
          assert(progress(c).vitals?.members.some((m, i) => m.level === (p.members[i]?.level ?? 0) + 1));
        }
        break;
      }
      case "flee":
        assert(s.screen?.party?.battle);
        for (const k of [down, down, a]) await press(k, 3, 20);
        await meet("escaped", () => !!c.game.party_field_ready() && s.ready && !!s.screen?.map, 900);
        assert.deepEqual(s.actions, ["flee"]);
        fieldAgain();
        break;
      case "door":
        await press(down, 47, 0);
        await press(down | a, 2, 0);
        await press(down, 7, 22);
        await press(down, 50, 150);
        assert.equal(c.view.getUint16(0x020fb3f0, true), 4101);
        fieldAgain();
        break;
      case "hold":
        assert(battlePrompt(c) && s.screen?.party?.battle);
        await press(down, 100, 12);
        await press(a);
        assert.deepEqual(s.actions, ["misc"]);
        compare();
        break;
      case "battle":
      case "companion": {
        const p = battlePrompt(c);
        assert(p && s.screen?.party?.battle);
        assert.equal(p.members.length, name === "battle" ? 1 : 2);
        await press(a, 3, 12);
        await meet("member command", () => decision(c).cursor !== undefined && !!s.screen?.party?.battle);
        await press(a, 3, 12);
        await meet("target", () => decision(c).cursor !== undefined && !!s.screen?.party?.battle);
        await press(a, 3, Math.max(12, Math.ceil(rtt / FRAME_MS)));
        assert.deepEqual(s.actions, ["submitTurn"]);
        for (let i = 0; i < 1500 && (!c.game.battle_prompt() || !s.c.game.battle_prompt()); i++) {
          if (!c.game.battle_prompt()) hold(c, 1);
          await s.run(1);
        }
        hold(c, 25);
        await s.run(25);
        assert(battlePrompt(c) && battlePrompt(s.c), "No next battle prompt");
        compare();
        break;
      }
      default:
        throw Error(`Unknown route ${name}`);
    }
    return s.ticks;
  } catch (error) {
    throw Error(`${name}: ${error} ${s.game ? s.status : ""}`, { cause: error });
  } finally {
    s.game?.db.close();
  }
}
