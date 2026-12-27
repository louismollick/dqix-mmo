import assert from "node:assert/strict";
import { FRAME_MS } from "../../packages/wire/src/messages.ts";
import { BUTTONS } from "../../server/src/console.ts";
import { creationScreens } from "../../server/src/creation-screen.ts";
import { Conversation } from "../../server/src/dialogue.ts";
import { parseMessage } from "../../server/src/input.ts";
import { battleState, compareProgress, progress } from "../../server/test/action-replay.ts";
import { start } from "./pace.ts";
import { program, Session } from "./session.ts";
import { connect } from "./worker.ts";

const { a, b } = BUTTONS;

async function quietCreation() {
  const sheets = creationScreens(program);
  try {
    const sheet = await sheets.get(await start("field"));
    const sent: string[] = [];
    const wire = await connect(
      (data) => sent.push(data),
      () => 0,
      [],
    );
    wire.send(JSON.stringify({ type: "creation", revision: crypto.randomUUID(), ...sheet }));
    wire.tick(16);
    async function press(key: number) {
      await wire.input(key);
      await wire.input(0);
      wire.tick(16);
    }
    for (let i = 0; i < 8; i++) await press(a);
    for (let i = 0; i < 15; i++) wire.tick(4000);
    await press(BUTTONS.start);
    await press(a);
    const action = sent.map((s) => parseMessage(s)).find((m) => m?.type === "createHero");
    assert.equal(action?.name.length, 1);
    console.log("quiet creation", "60s");
  } finally {
    sheets.stop();
  }
}

export async function network() {
  // A phone can lose the connection before even the first picture or creation sheet.
  const opening = await connect(
    () => {},
    () => 56,
    [],
  );
  // A busy server can still answer heartbeats during a long restore.
  for (let i = 0; i < 15; i++) {
    opening.send(JSON.stringify({ type: "restoring" }));
    opening.tick(4000);
  }
  assert.deepEqual(opening.closed, []);
  // The menu state can arrive a display tick before the field it belongs to.
  opening.send(JSON.stringify({ type: "menuState", state: null }));
  opening.tick(56);
  assert.equal(opening.layout, undefined);
  for (let i = 0; i < 4; i++) opening.advance(4000);
  assert.deepEqual(opening.closed, [4000]);
  for (const place of ["field", "dialogue", "battle", "shop"]) {
    const reconnect = new Session();
    try {
      await reconnect.start(await start(place));
      await reconnect.attach(false, 40, { type: "input", buttons: BUTTONS.left | a, angle: 96 });
      const { held } = reconnect.player.controls;
      assert.equal(held.buttons, place === "field" ? BUTTONS.left : 0, place);
      assert.equal(held.angle, place === "field" ? 96 : undefined);
      if (place === "field") {
        await reconnect.input(BUTTONS.right | a);
        await reconnect.run(12);
        assert.equal(reconnect.player.controls.held.buttons, BUTTONS.right);
      }
      assert.deepEqual(reconnect.actions, []);
    } finally {
      reconnect.game?.db.close();
    }
  }
  await quietCreation();
  let ticks = 0;
  for (const test of ["silent", "sleep", "delay", "receipt", "purchase", "order"]) {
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
      if (test === "sleep") {
        // Wake a live tab. Queued packets must get a chance to arrive.
        s.wire.advance(60000);
        await s.run(260);
      }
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
        if (test === "silent" || test === "sleep") {
          // No packets or close event. The answer has not reached the server.
          if (test === "sleep") s.wire.advance(60000);
          else {
            s.wire.advance(4000);
            s.wire.advance(4000);
          }
          assert.deepEqual(s.wire.closed, []);
          s.wire.advance(4000);
          assert.deepEqual(s.wire.closed, [4000]);
          s.wire.advance(4000);
          assert.deepEqual(s.wire.closed, [4000]);
          assert.deepEqual(s.actions, []);
          await s.attach();
        } else if (test === "delay") {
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
