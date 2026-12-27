import assert from "node:assert/strict";
import { FRAME_MS } from "../../packages/wire/src/messages.ts";
import { BUTTONS } from "../../server/src/console.ts";
import { Conversation } from "../../server/src/dialogue.ts";
import { battleState, compareProgress, progress } from "../../server/test/action-replay.ts";
import { start } from "./pace.ts";
import { Session } from "./session.ts";

const { a, b } = BUTTONS;

export async function network() {
  let ticks = 0;
  for (const test of ["delay", "receipt", "purchase", "order"]) {
    const s = new Session();
    let spike = 0;
    try {
      const place = test === "purchase" ? "shop" : test === "order" ? "battle" : "dialogue";
      await s.start(await start(place), () => {
        const delay = spike || 56;
        spike = 0;
        return delay;
      });
      await s.run(80);
      const c = s.c.copy();
      if (test === "order") {
        // Disconnect before the final choice gets to the server.
        for (const key of [a, a]) await s.tap(key);
        await s.tap(a, 1, 0);
        await s.attach();
        compareProgress(c, s.c);
        assert(s.screen?.partyCommand);
        assert.deepEqual(s.actions, []);
        for (const key of [a, a, a]) await s.tap(key);
        for (let i = 0; i < 1500 && !s.screen?.partyCommand; i++) await s.run(1);
        assert(s.screen?.partyCommand);
        assert.equal(battleState(s.c).round, battleState(c).round + 1);
        assert.deepEqual(s.actions, ["submitTurn"]);
      } else if (test === "purchase") {
        // Crash in the gap between the charge and publication. Play the
        // original through one purchase to check both gold and inventory.
        const gold = progress(c).gold.slice();
        for (let i = 0; i < 6; i++) {
          for (let j = 0; j < 104; j++) c.frame({ buttons: j < 3 ? a : 0 });
          await s.tap(a, 1, i === 5 ? 0 : 103);
        }
        await s.run(20, () => !Bun.deepEquals(gold, progress(s.c).gold));
        assert(!Bun.deepEquals(gold, progress(s.c).gold));
        await s.attach(true);
        await s.run(90);
        compareProgress(c, s.c);
        assert(s.screen?.layout === "menu");
        await s.tap(b, 3, 140);
        assert(s.screen?.dialogue);
        assert.deepEqual(s.actions, ["buy", "leaveShop"]);
      } else {
        const page = s.c.messagePage;
        if (test === "delay") spike = 5000;
        await s.tap(a, 1, 0);
        const id = s.answers[0]?.id;
        assert(id);
        if (test === "delay") {
          await s.run(Math.floor(5000 / FRAME_MS) - 1);
          assert.deepEqual(s.actions, []);
        } else {
          // Lose the committed answer's receipt, then drop the first
          // reconnect before it can return a replacement.
          for (let i = 0; i < 12 && !s.c.answer; i++) await s.run(1);
          assert.equal(s.c.answer?.id, id);
          assert.equal(s.answers[0]?.id, id);
          await s.attach(false, 5);
          assert.equal(s.answers[0]?.id, id);
          await s.attach();
        }
        await s.run(140);
        assert.equal(s.c.answer?.id, id);
        assert.equal(s.answers.length, 0);
        assert.equal(s.c.messagePage, page + 1);
        assert(new Conversation("test").show(s.c, 0)?.prompt && s.screen?.dialogue);
        await s.tap(a, 3, 160);
        assert.equal(s.actions.at(-1), "choose");
        assert(s.c.answer?.id !== id);
      }
      s.check();
      console.log(test, s.ticks, s.actions.join(","));
      ticks += s.ticks;
    } catch (error) {
      throw Error(`${test}: ${s.status}`, { cause: error });
    } finally {
      s.game?.db.close();
    }
  }
  return ticks;
}
