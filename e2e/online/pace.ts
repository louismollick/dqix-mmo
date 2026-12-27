import assert from "node:assert/strict";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { FRAME_MS } from "../../packages/wire/src/messages.ts";
import { battlePrompt } from "../../server/src/battle.ts";
import { BUTTONS, Console } from "../../server/src/console.ts";
import { Conversation } from "../../server/src/dialogue.ts";
import { compareProgress } from "../../server/test/action-replay.ts";
import { bootTime, referenceMovie } from "../../server/test/replay.ts";
import { field, program, Session } from "./session.ts";

const { a, b, x, up, down, left, right } = BUTTONS;
const { DQIX_QUESTS = "", DQIX_PARTY_SAVES = "", DQIX_CARTRIDGE = "", DQIX_MOVIE_INPUT = "" } = process.env;
function hold(c: Console, n: number, buttons = 0) {
  for (let i = 0; i < n; i++) c.frame({ buttons });
}

export async function start(name: string) {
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
  if (name === "door" || name === "shop") {
    const dir = join(DQIX_CARTRIDGE, "field", name === "door" ? "stairs" : "shop");
    const c = field(join(dir, "input.sav"));
    const keys = readFileSync(join(dir, "controls"), "utf8").split("\n");
    for (const line of keys.slice(0, name === "door" ? 342 : keys.length)) {
      hold(c, 1, parseInt(line, 10));
      if (c.game.shop_root()) break;
    }
    return c;
  }
  if (name === "talk" || name === "dialogue") {
    const c = field(join(DQIX_QUESTS, "travel/start.sav"));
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
  if (name === "battle" || name === "hold") {
    const c = field(join(DQIX_PARTY_SAVES, "f0.sav"));
    hold(c, 90);
    for (let i = 0; i < 3000 && !c.game.battle_prompt(); i++)
      hold(c, 1, Math.floor(i / 90) % 2 ? right : left);
    return c;
  }
  return field();
}

function decision(c: Console) {
  const reader = new Conversation("test"),
    d = reader.show(c, 0),
    list = battlePrompt(c) ? undefined : reader.list;
  return {
    page: d?.page.glyphs,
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
  "talk",
  "shop",
  "door",
  "grotto",
  "hold",
  "battle",
  "companion",
  "burst",
];
export async function pace(name: string, rtt = 112) {
  const s = new Session();
  try {
    await s.start(await start(name), () => rtt / 2);
    await s.run(50);
    const c = s.c.copy();
    // A native animation can finish well after the local menu changed.
    // Wait for the selectors, never push through a missing decision with A.
    async function meet(label: string, ready: () => boolean) {
      for (let i = 0; i < 240; i++) {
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
    async function press(key: number, ticks = 3, gap = 100) {
      await s.tap(key, ticks, gap);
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
    compare();
    switch (name) {
      case "menu":
      case "burst": {
        await menu(x, a, down, a);
        await meet(
          "Important Items",
          () =>
            s.screen?.layout === "pages" && !!s.player.conversation.list && decision(c).cursor !== undefined,
        );
        assert(s.actions.includes("nativePage"));
        compare();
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
        for (const end of ["next", "choice", "next"]) {
          await press(a, 3, 12);
          await meet("dialogue", () => {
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
          });
          compare();
          // Let the worker show the final letter before pressing A.
          hold(c, 32);
          await s.run(Math.ceil(rtt / FRAME_MS) + 32);
        }
        assert.deepEqual(s.actions, ["advance", "choose"]);
        break;
      case "shop":
        assert(c.game.shop_root() && s.screen?.layout === "menu");
        // The original charges before the recipient selection. Compare once
        // both have handed the item over and again at the closing message.
        for (const [i, layout] of ["menu", "pages", "pages", "pages", "pages", "pages"].entries()) {
          await press(a);
          // Quantity is a number selector, with no row cursor.
          await meet(
            "merchant",
            () => s.screen?.layout === layout && !!(i === 2 || decision(c).waiting || decision(c).rows),
          );
        }
        assert.deepEqual(s.actions, ["buy"]);
        compareProgress(c, s.c);
        for (const key of [a, b, b, b]) await press(key);
        await meet(
          "closing dialogue",
          () => !!s.screen?.dialogue && !!decision(c).waiting && !!decision(s.c).waiting,
        );
        assert.deepEqual(s.actions, ["buy", "leaveShop"]);
        compare();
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
