import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { BattlePrompt, BattleRequest } from "@dqix/wire/battle";
import { type ActionReply, FRAME_MS, stickButtons } from "@dqix/wire/messages";
import { BattleMenu } from "../../client/src/game/battle-menu.ts";
import { BattlePlan } from "../../client/src/game/battle-plan.ts";
import { HeldButtons } from "../../client/src/game/dialogue.ts";
import { ListCursor } from "../../client/src/game/list.ts";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { battleInput, battlePrompt, type Command, flee, submitTurn } from "../src/battle.ts";
import { BUTTONS, type Console, loadProgram } from "../src/console.ts";
import { Conversation } from "../src/dialogue.ts";
import { Game } from "../src/game.ts";
import { Controls, parseMessage } from "../src/input.ts";
import { slots } from "../src/menu.ts";
import { MenuChannel } from "../src/menu-channel.ts";
import { compareProgress, Replay } from "./action-replay.ts";
import { encounter, field, hold } from "./encounter.ts";
import { referenceMovie } from "./replay.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "", DQIX_QUESTS = "" } = process.env;
const withBattle = test.skipIf(!DQIX_ROM || !DQIX_QUESTS || !DQIX_BASE_SAVE);
const { a, b, up, down, right } = BUTTONS;
const state = 0x020f33d8;
const word = (c: Console, at: number) => c.view.getUint32(at, true);
const object = (c: Console, id: number) => word(c, state + 8 + 4 * id);
const data = (c: Console, id: number) => word(c, object(c, id) + 0x150);
function press(c: Console, ...keys: number[]) {
  for (const key of keys) {
    hold(c, 3, key);
    hold(c, 1);
  }
}
function prompt(c: Console) {
  const p = battlePrompt(c);
  if (!p) throw Error("Expected a battle prompt");
  return p;
}
function later(c: Console) {
  for (let i = 0; i < 4000 && !battlePrompt(c); i++) hold(c, 1);
  const next = prompt(c);
  const rng = word(c, word(c, word(c, state) + 0x3718) + 0x6b0);
  return {
    next,
    random: c.view.getBigUint64(rng, true),
    enemies: [192, 193].map((id) => c.view.getUint16(word(c, object(c, id) + 0x138), true)),
    // Includes consumed items, equipment and both remembered action ids.
    records: next.members.map((m) => c.memory.slice(data(c, m.id), data(c, m.id) + 0x964)),
  };
}

withBattle(
  "a submitted round matches the original selectors and replays from the journal",
  async () => {
    const program = loadProgram(DQIX_ROM, "");
    const { c, save } = encounter(program);
    const buttons = c.copy();
    const keys = [a, down, a, a, down, a, up, a, a, down, a, right, down, a, down, down, a, down, a];
    press(buttons, ...keys);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const hero = accounts.list(accounts.provision(save).id)[0]?.id ?? "";
      const open = () => Game.open(db, program, hero, save);
      (await open()).checkpoint(c.state());
      const game = await open();
      const p = prompt(game.console);
      expect(p.order).toEqual([0, 3, 2, 1]);
      expect(p.enemies.map((e) => e.id)).toEqual([192, 193]);
      const item = p.members.find((m) => m.id === 1)?.items.find((i) => i.slot === 2);
      const spell = p.members[0]?.spells[0];
      if (!spell || !item) throw Error("Missing choices");
      expect(item.targets).toContain(3);
      const weapon = game.console.view.getInt16(data(game.console, 0) + 0x488 + 2 * slots.weapon, true);
      expect(p.members[0]?.items.find((i) => i.slot === 8)?.id).toBe(weapon);
      const last = { member: 1, kind: "item", id: item.id, slot: item.slot, target: 3 } as const;
      const commands: Command[] = [
        { member: 0, kind: "spell", id: spell.id, target: 3 },
        { member: 3, kind: "defend" },
        { member: 2, kind: "attack", target: 193 },
        last,
      ];
      const turn = { commands };
      const plan = new BattlePlan({ ...p, revision: crypto.randomUUID() });
      // Back out of the first command and the next member before starting over.
      for (const key of [a, a, b, up, a, b, b, ...keys.slice(0, -1)]) expect(plan.press(key)).toBeUndefined();
      const request = plan.press(a);
      expect(request).toMatchObject({ type: "submitTurn", ...turn });
      expect(plan.press(a)).toBeUndefined();
      expect(parseMessage(JSON.stringify(request))).toEqual(request);
      const before = game.console.state();
      expect(battlePrompt(game.console)).toBe(p);
      for (const bad of [
        commands.slice(1),
        commands.toReversed(),
        [...commands.slice(0, 3), { ...last, slot: 99 }],
        [...commands.slice(0, 3), { ...last, target: 192 }],
      ]) {
        expect(submitTurn(game.console, p, { ...turn, commands: bad })).toEqual({
          reason: "invalid",
        });
      }
      const result = submitTurn(game.console, p, turn);
      if (!("input" in result)) throw Error(result.reason);
      expect(Buffer.compare(before, game.console.state())).toBe(0);
      game.advance(result.input);
      expect(submitTurn(game.console, p, turn)).toEqual({ reason: "stale" });
      const replay = await open();
      expect(Buffer.compare(game.console.state(), replay.console.state())).toBe(0);
      replay.advance({ buttons: 0 });
      const continued = await open();
      expect(Buffer.compare(replay.console.state(), continued.console.state())).toBe(0);
      const end = later(continued.console);
      expect(end).toEqual(later(buttons));
      expect(end.next.enemies.map((e) => e.id)).toEqual([192]);
      expect(end.enemies[1]).toBe(0);

      // Using one item left three rows before the first page of equipment.
      const nextPlan = new BattlePlan({ ...end.next, revision: "next" });
      const openItems = [a, up, a, up, a, up, a, right, down, a, right];
      press(buttons, ...openItems);
      for (const key of openItems) nextPlan.press(key);
      hold(buttons, 12);
      hold(buttons, 36, down);
      hold(buttons, 4);
      nextPlan.press(down);
      nextPlan.press(down, true);
      nextPlan.press(down, true);
      expect(nextPlan.slot).toBe(word(buttons, buttons.game.gList.value + 24));

      expect(submitTurn(continued.console, p, turn)).toEqual({ reason: "stale" });
    } finally {
      db.close();
    }
  },
  60000,
);

withBattle(
  "an unfinished local panel after submission returns control to the native menu",
  () => {
    const { c } = encounter(loadProgram(DQIX_ROM, ""));
    const p = prompt(c);
    const ui = word(c, c.game.battle_prompt() + 4);
    const battle = word(c, ui - 0x3760 + 0x29c);
    const round = word(c, battle + 0x8e20);
    const result = submitTurn(c, p, { commands: p.order.map((member) => ({ member, kind: "defend" })) });
    if (!("input" in result)) throw Error(result.reason);
    c.frame(result.input);
    // Simulate the fault after acceptance. One panel still wants a command
    // but no member is selected, so pressing A alone could never proceed.
    const panel = ui + 0x958;
    c.memory[panel + 0x10 + (c.memory[panel + 0x18] ?? 0)] = 13;
    hold(c, 24);
    const restored = c.copy();
    hold(restored, 52);
    expect(word(restored, battle + 0x8e20)).toBe(round);
    expect(battlePrompt(restored)).toBeUndefined();
    expect(restored.game.battle_choosing()).toBe(0);
    // Fight, then Defend for each member using only native buttons.
    for (const key of [a, ...p.order.flatMap(() => [up, a])]) {
      hold(restored, 4, key);
      hold(restored, 4);
    }
    hold(restored, 20);
    expect(word(restored, battle + 0x8e20)).toBe(round + 1);
    expect(later(restored).next.commands).toContain("fight");
  },
  30000,
);

withBattle(
  "the party prompt owns input from its first tick and falls back if the browser never responds",
  async () => {
    const program = loadProgram(DQIX_ROM, "");
    let start: Uint8Array | undefined;
    const { save } = encounter(program, (c) => {
      if (c.game.battle_choosing()) start = c.state();
    });
    if (!start) throw Error("No party command tick");
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const hero = accounts.list(accounts.provision(save).id)[0]?.id ?? "";
      const game = await Game.open(db, program, hero, save);
      for (let delay = 0; delay <= 8; delay++) {
        game.console.restore(start);
        const offers: (BattlePrompt | null)[] = [];
        const channel = new MenuChannel(game, (m) => {
          if (m.type === "battlePrompt") offers.push(m.prompt);
        });
        for (let i = 0; i < 16; i++) {
          const keys = i >= delay && i < delay + 3 ? { buttons: a, touch: { x: 88, y: 16 } } : { buttons: 0 };
          const input = channel.input(keys);
          expect(input).toEqual({ buttons: 0 });
          game.console.frame(input);
          channel.publish();
        }
        expect(offers).toHaveLength(1);
        expect(offers[0]?.commands).toContain("fight");
        for (let i = 0; i < 60; i++) game.console.frame(channel.input({ buttons: 0 }));
        for (let i = 0; i < 4; i++) game.console.frame(channel.input({ buttons: a }));
        expect(battlePrompt(game.console)).toBeUndefined();
      }
    } finally {
      db.close();
    }
  },
  60000,
);

withBattle(
  "the native party row stays hidden while a submenu is in flight",
  () => {
    const { c } = encounter(loadProgram(DQIX_ROM, ""));
    const menu = new Conversation("hero");
    const keys = new HeldButtons();
    const cursor = new ListCursor(keys);
    function input(buttons: number) {
      return cursor.input(keys.change(buttons).buttons, 1);
    }
    menu.show(c, 1);
    cursor.show(menu.list, 0, 1);
    expect(cursor.active).toBeFalse();
    // Misc was submitted locally, but the next picture is still the party window.
    expect(input(down)).toBeUndefined();
    input(0);
    expect(input(a)).toBeUndefined();
    input(0);
    // The following direction may arrive with Misc on either sampling phase.
    for (const phase of [0, 1]) {
      const copy = c.copy();
      hold(copy, phase);
      const controls = new Controls();
      controls.release(true);
      controls.queue({ type: "input", number: 1, buttons: down });
      controls.queue({ type: "input", number: 2, buttons: 0 });
      const result = battleInput(copy, prompt(copy), {
        type: "battleMenu",
        page: "misc",
        id: "open",
        revision: "start",
      });
      if (!("input" in result)) throw Error(result.reason);
      expect(controls.advance().buttons).toBe(0);
      copy.frame(result.input);
      for (let i = 0; i < 20; i++) copy.frame(controls.advance());
      menu.show(copy, 3);
      expect(menu.list?.cursor).toBe(1);
    }
    cursor.show(menu.list, 2, 3);
    expect(input(a)).toMatchObject({ type: "pick", row: 1 });
  },
  60000,
);

withBattle(
  "a called enemy gets a selectable slot even when the previous enemy leaves",
  () => {
    const { c } = encounter(loadProgram(DQIX_ROM, ""));
    // Give the first monster its own reinforcement move in every AI slot.
    const moves = word(c, object(c, 192) + 0x148) + 0x18;
    for (let i = 0; i < 6; i++) c.view.setUint16(moves + 2 * i, 0xf2, true);
    const buttons = c.copy();
    const p = prompt(c);
    const commands = p.order.map((member): Command => ({ member, kind: "defend" }));
    const result = submitTurn(c, p, { commands });
    if (!("input" in result)) throw Error(result.reason);
    c.frame(result.input);
    press(buttons, a, ...p.order.flatMap(() => [up, a]));
    const end = later(c);
    expect(end).toEqual(later(buttons));
    expect(end.next.enemies.map((e) => e.name)).not.toEqual(p.enemies.map((e) => e.name));
    const target = end.next.enemies[1];
    if (!target) throw Error("No reinforcement");
    expect(end.next.enemies[0]?.group).toBe(target.group);
    expect(submitTurn(c, p, { commands })).toEqual({ reason: "stale" });
    commands[0] = { member: 0, kind: "attack", target: target.id };
    expect("input" in submitTurn(c, end.next, { commands })).toBeTrue();
  },
  60000,
);

withBattle(
  "cancel immediately after submitting a plan returns to a fresh party prompt",
  () => {
    const { c } = encounter(loadProgram(DQIX_ROM, ""));
    const p = prompt(c);
    const commands = p.order.map((member): Command => ({ member, kind: "defend" }));
    const result = submitTurn(c, p, { commands });
    if (!("input" in result)) throw Error(result.reason);
    c.frame(result.input);
    hold(c, 3, b);
    hold(c, 12);
    expect(prompt(c)).not.toBe(p);
    expect(submitTurn(c, p, { commands })).toEqual({ reason: "stale" });
  },
  60000,
);

withBattle(
  "enemy names are inflected and a changed target invalidates the plan",
  () => {
    const { c } = encounter(loadProgram(DQIX_ROM, ""), undefined, 2, 3);
    const p = prompt(c);
    expect(p.enemies).toHaveLength(1);
    const enemy = p.enemies[0];
    if (!enemy) throw Error("Missing enemy");
    expect(enemy.name.length).toBeGreaterThan(0);
    expect(enemy.name).not.toContain("[");
    const commands = p.order.map((member): Command => ({ member, kind: "attack" }));
    expect("input" in submitTurn(c, p, { commands })).toBeTrue();
    // Same slot and count, different monster.
    const monster = word(c, object(c, enemy.id) + 0x144);
    c.view.setUint16(monster + 8, c.view.getUint16(monster + 8, true) + 1, true);
    const changed = c.state();
    expect(submitTurn(c, p, { commands })).toEqual({ reason: "stale" });
    expect(Buffer.compare(c.state(), changed)).toBe(0);
  },
  60000,
);

withBattle(
  "cost, charge, AI, incapacitation and changing the original menu restrict a plan",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const { c } = encounter(program, (c) => {
      // Set field and live MP and the sleeping status before the panels load.
      c.view.setUint16(data(c, 0) + 0x1e, 0, true);
      c.view.setUint16(data(c, 0) + 0x96, 0, true);
      c.memory[data(c, 1) + 0x94c] = 0;
      for (const offset of [0x1c, 0x94]) {
        const at = data(c, 3) + offset + 0x14;
        c.view.setUint8(at, c.view.getUint8(at) | 16);
      }
    });
    const p = prompt(c);
    expect(p.order).toEqual([0, 2]);
    expect(p.members.map((m) => m.control)).toEqual(["manual", "incapacitated", "manual", "ai"]);
    const spell = p.members[0]?.spells.find((m) => m.disabled === "mp");
    if (!spell) throw Error("Missing disabled spell");
    const before = c.state();
    const attempt = (first: Command) =>
      submitTurn(c, p, { commands: [first, { kind: "defend", member: 2 }] });
    expect(attempt({ member: 0, kind: "spell", id: spell.id })).toEqual({ reason: "mp" });
    expect(attempt({ member: 0, kind: "coup" })).toEqual({ reason: "charge" });
    expect(attempt({ member: 0, kind: "attack", target: 199 })).toEqual({ reason: "invalid" });
    expect(Buffer.compare(before, c.state())).toBe(0);
    const { buttons, ui: menu } = battleMenu(program);
    menu.show({ ...p, revision: "start" });
    function tap(key: number, point?: { x: number; y: number }) {
      buttons.change(key, point);
      menu.input(point, !!point);
      buttons.change(0);
      menu.input(undefined, false);
    }
    for (const key of [a, down, a, a]) tap(key);
    press(c, a, down, a, a);
    const ui = c.game.battle_prompt();
    expect(ui).toBe(0);
    const scene = word(c, word(c, word(c, state) + 0x3718) + 0x6ac);
    const panel = scene + 0x3760 + 0x958;
    expect(c.memory[panel + 0x10 + c.view.getUint8(panel + 0x18)]).toBe(26);
    expect(flee(c, p)).toEqual({ reason: "stale" });
    // A tap on the insufficient MP message returns control to the spell list.
    const touch = { x: 110, y: 90 };
    hold(c, 12);
    for (let i = 0; i < 4; i++) c.frame({ buttons: 0, touch });
    hold(c, 6);
    tap(0, touch);
    expect(c.memory[panel + 0x10 + c.view.getUint8(panel + 0x18)]).toBe(15);
    press(c, down);
    tap(down);
    expect(menu.position).toBe(word(c, c.game.gList.value + 24));
    press(c, b, b);
    hold(c, 12);
    expect(prompt(c)).not.toBe(p);
    expect(flee(c, p)).toEqual({ reason: "stale" });
  },
  60000,
);

function battleMenu({ rom }: ReturnType<typeof loadProgram>) {
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  const buttons = new HeldButtons();
  const ui = new BattleMenu(
    rom,
    { family: "Test", weight: 600, glyphs },
    buttons,
    () => {
      throw Error("Unexpected submission");
    },
    () => {},
  );
  return { buttons, ui };
}

function chargeParty(c: Console) {
  for (let i = 0; i < 4; i++) {
    const stats = word(c, object(c, i) + 0x138);
    if (stats) c.view.setUint8(stats + 0x3b, c.view.getUint8(stats + 0x3b) | 8);
  }
}

withBattle(
  "held battle directions match native rows and repeat ticks on every page",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const { c } = encounter(program, chargeParty);
    const { buttons, ui } = battleMenu(program);
    function check(page: string, ...keys: number[]) {
      const offer = { ...prompt(c), revision: "start" };
      const start = c.copy();
      press(start, ...keys);
      // Allow the native co-op voting window to finish opening.
      hold(start, page === "joint" ? 180 : 12);
      for (let angle = 0; angle < 128; angle += 16) {
        const dir = stickButtons(angle);
        const native = start.copy();
        // The list index includes off-page rows and individual monsters
        // sharing one group label. The drawn arrow cannot distinguish them.
        const row = () => word(native, native.game.gList.value + 24);
        const input = (key: number) => {
          buttons.change(key);
          ui.input(undefined, false, 0);
        };
        ui.show(offer);
        for (const key of keys) {
          input(key);
          input(0);
        }

        const actual = [ui.position];
        const expected = [row()];
        input(dir);
        // The native selector polls every other tick. Align its first
        // poll with the browser's immediate press, then compare every tick.
        hold(native, 1, dir);
        for (let tick = 1; tick < 100; tick++) {
          hold(native, 1, dir);
          ui.frame((tick - 0.5) * FRAME_MS);
          actual.push(ui.position);
          expected.push(row());
        }
        input(0);
        expect(actual, `${page} ${dir}`).toEqual(expected);
      }
    }
    check("party");
    check("party from row two", down, down);
    check("member", a);
    check("second column", a, right);
    check("spell", a, down, a);
    check("ability", a, right, a);
    check("item", a, right, down, a);
    check("ally", a, down, a, a);
    check("enemy", a, a);
    check("group", a, down, a, right, down, a);
    check("coup", a, right, up, a);
    check(
      "joint",
      a,
      ...prompt(c).order.flatMap((id) => [right, down, down, a, a, ...(id === 3 ? [a] : [])]),
    );

    // Call a reinforcement and keep the other monster from fleeing. Two
    // individuals now share the first group, followed by a second group.
    for (const id of [192, 193]) {
      const moves = word(c, object(c, id) + 0x148) + 0x18;
      for (let i = 0; i < 6; i++) c.view.setUint16(moves + 2 * i, id === 192 ? 0xf2 : 0, true);
    }
    press(c, a, ...prompt(c).order.flatMap(() => [up, a]));
    const next = later(c).next;
    expect(next.enemies.map((e) => e.group)).toEqual([0, 0, 1]);
    hold(c, 12);
    check("reinforcements", a, a);
    check("second individual", a, a, right);
  },
  60000,
);

withBattle(
  "a submitted co-op choice survives a checkpoint before the voting window",
  () => {
    const { c } = encounter(loadProgram(DQIX_ROM, ""), chargeParty);
    const p = prompt(c);
    // The second joint move raises everyone's tension to its highest stage.
    const choice = p.coOp[1];
    if (!choice) throw Error("No co-op option");
    expect(p.coOp.at(-1)?.id).toBe(0);
    const commands = p.order.map(
      (member): Command => (member === 3 ? { member, kind: "coup", target: 192 } : { member, kind: "coup" }),
    );
    const turn = { commands };
    expect(submitTurn(c, p, { ...turn, coOp: { id: choice.id, target: 192 } })).toEqual({
      reason: "invalid",
    });
    const plan = new BattlePlan({ ...p, revision: crypto.randomUUID() });
    for (const key of [
      a,
      ...p.order.flatMap((member) => [right, down, down, a, a, ...(member === 3 ? [a] : [])]),
    ])
      expect(plan.press(key)).toBeUndefined();
    expect(plan.page).toBe("joint");
    expect(plan.press(down)).toBeUndefined();
    expect(plan.press(a)).toMatchObject({ type: "submitTurn", ...turn, coOp: { id: choice.id } });
    const result = submitTurn(c, p, { ...turn, coOp: { id: choice.id } });
    if (!("input" in result)) throw Error(result.reason);
    const buttons = c.copy();
    press(buttons, a);
    for (const member of p.order) {
      press(buttons, right, down, down, a, a);
      if (member === 3) press(buttons, a);
    }
    const scene = word(buttons, word(buttons, word(buttons, state) + 0x3718) + 0x6ac);
    for (let i = 0; i < 400 && buttons.memory[scene + 0x7712] !== 255; i++) hold(buttons, 1);
    hold(buttons, 20);
    press(buttons, down, a);
    c.frame(result.input);
    const replay = c.copy();
    expect(later(replay)).toEqual(later(buttons));
    expect(p.order.map((id) => replay.memory[word(replay, object(replay, id) + 0x138) + 0x24])).toEqual([
      4, 4, 4, 4,
    ]);
  },
  60000,
);

const { DQIX_STORY_SAVES = "", DQIX_MOVIE_INPUT = "" } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_STORY_SAVES || !DQIX_MOVIE_INPUT)(
  "a boss accepts Flee but still takes its turn when escape fails",
  async () => {
    const save = readFileSync(join(DQIX_STORY_SAVES, "0105439.sav"));
    const c = field(loadProgram(DQIX_ROM, ""), save);
    hold(c, 24);
    let frame = 0;
    for await (const input of referenceMovie(DQIX_MOVIE_INPUT)) {
      if (++frame <= 105439) continue;
      c.frame(input);
      if (frame === 105439 + 303) break;
    }
    const manager = word(c, state) + 0x3718;
    for (let i = 0; i < 5000 && !word(c, word(c, manager) + 0x6ac); i++) hold(c, 1, i % 18 < 3 ? a : 0);
    for (let i = 0; i < 1000 && !battlePrompt(c); i++) hold(c, 1);
    const p = prompt(c);
    const scene = word(c, word(c, manager) + 0x6ac);
    const battle = word(c, scene + 0x29c);
    // Keep an unanswered request while a competing round ends in a wipe.
    const lost = c.copy(),
      previous = prompt(lost);
    const commands: Command[] = [{ member: 0, kind: "defend" }];
    lost.view.setUint16(word(lost, object(lost, 0) + 0x138), 1, true);
    lost.view.setUint16(data(lost, 0) + 0x94, 1, true);
    press(lost, a, up, a);
    for (let i = 0; i < 1200 && word(lost, scene + 0xea8) !== 10; i++) hold(lost, 1);
    expect(word(lost, scene + 0xea8)).toBe(10);
    expect(submitTurn(lost, previous, { commands })).toEqual({ reason: "stale" });
    const round = word(c, battle + 0x8e20);
    expect(p.commands).toContain("flee");
    const buttons = c.copy();
    press(buttons, down, down, a);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const hero = accounts.list(accounts.provision(save).id)[0]?.id ?? "";
      const game = await Game.open(db, c.models.program, hero, save);
      game.console.restore(c.state());
      const browser = new Replay(game);
      if (!browser.battle) throw Error("Missing offer");
      const plan = new BattlePlan(browser.battle);
      plan.press(down);
      plan.press(down);
      const request = plan.press(a);
      if (request?.type !== "flee") throw Error("Expected Flee");
      browser.send(request);
      for (let i = 0; i < 4000 && !browser.battle; i++) browser.tick();
      expect(word(game.console, battle + 0x8e20)).toBe(round + 1);
      later(buttons);
      compareProgress(buttons, game.console);
    } finally {
      db.close();
    }
  },
  60000,
);

test("battle actions accept named choices, never extra controls or unbounded values", () => {
  const common = { id: "turn", revision: crypto.randomUUID() };
  const parse = (fields: object) => parseMessage(JSON.stringify({ ...common, ...fields }))?.type;
  expect(parse({ type: "flee" })).toBe("flee");
  expect(parse({ type: "battleMenu", page: "misc" })).toBe("battleMenu");
  const turn = { type: "submitTurn", commands: [{ member: 0, kind: "attack", target: 192 }] };
  expect(parse(turn)).toBe("submitTurn");
  for (const bad of [
    { type: "flee", buttons: 1 },
    { type: "battleMenu", page: "fight" },
    { ...turn, coOp: { id: -1 } },
    { ...turn, commands: Array(5).fill(turn.commands[0]) },
    ...[
      { member: 0, kind: "attack", target: 256 },
      { member: 4, kind: "defend" },
      { member: 1, kind: "item", id: 2 },
      { member: 0, kind: "spell", id: 3.1 },
      { member: 0, kind: "defend", buttons: 2 },
    ].map((row) => ({ ...turn, commands: [row] })),
  ])
    expect(parse(bad)).toBe("invalidAction");
});

withBattle(
  "battle prompts belong to the attachment and receipts survive only committed rounds",
  async () => {
    const program = loadProgram(DQIX_ROM, "");
    const { c, save } = encounter(program);
    // Battle introductions on the live path leave the observation buffer empty.
    const capture: unknown = Reflect.get(c.game, "battle_events");
    if (typeof capture !== "function") throw Error("Missing battle observer");
    expect(word(c, capture(0))).toBe(0);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const hero = accounts.list(accounts.provision(save).id)[0]?.id ?? "";
      const open = () => Game.open(db, program, hero, save);
      (await open()).checkpoint(c.state());
      function connect(game: Game) {
        let offer: BattlePrompt | null = null;
        const answers: ActionReply[] = [];
        const channel = new MenuChannel(game, (m) => {
          if (m.type === "battlePrompt") {
            expect(m).not.toHaveProperty("facts");
            offer = m.prompt;
          }
          if (m.type === "actionReply") answers.push(m);
        });
        channel.publish();
        function current() {
          if (!offer) throw Error("No battle offer");
          return offer;
        }
        function tick(buttons = 0) {
          game.advance(channel.input({ buttons }));
          channel.publish();
        }
        function submit(request: BattleRequest) {
          channel.receive(request);
          tick();
          return answers.at(-1);
        }
        function defend(): BattleRequest {
          const { revision, order } = current();
          return {
            type: "submitTurn",
            id: crypto.randomUUID(),
            revision,
            commands: order.map((member) => ({ member, kind: "defend" })),
          };
        }
        return { channel, current, answers, defend, submit, tick };
      }
      const first = await open();
      const tab = connect(first);
      const other = connect(first);
      const current = tab.current();
      const revision = other.current().revision;
      for (const action of [
        other.defend(),
        { type: "battleMenu", revision, page: "misc", id: crypto.randomUUID() },
        { type: "flee", revision, id: crypto.randomUUID() },
      ] as const) {
        expect(tab.submit(action)?.reason).toBe("stale");
        expect(tab.current().revision).toBe(current.revision);
      }
      const bad = { ...tab.defend(), type: "submitTurn", commands: [] } as const;
      expect(tab.submit(bad)?.reason).toBe("invalid");
      expect(tab.current().revision).not.toBe(bad.revision);
      expect(
        tab.submit({
          type: "battleMenu",
          page: "misc",
          id: crypto.randomUUID(),
          revision: tab.current().revision,
        })?.reason,
      ).toBeUndefined();
      for (let i = 0; i < 30; i++) tab.tick();
      for (let i = 0; i < 60 && !battlePrompt(first.console); i++) tab.tick(i % 8 === 0 ? b : 0);
      const returned = tab.current();
      expect(returned.commands[new BattlePlan(returned).root]).toBe("misc");
      const aborted = tab.defend();
      db.exec("CREATE TRIGGER crash AFTER INSERT ON receipts BEGIN SELECT RAISE(ABORT,'crash');END;");
      expect(() => tab.submit(aborted)).toThrow("crash");
      db.exec("DROP TRIGGER crash");
      const restored = await open();
      expect(restored.receipts.find(aborted.id)).toBeUndefined();
      const next = connect(restored);
      const accepted = next.defend();
      next.channel.receive(accepted);
      restored.advance(next.channel.input({ buttons: 0 }));
      expect(next.answers).toBeEmpty();
      const retry = await open();
      const attached = connect(retry);
      attached.channel.receive(accepted);
      expect(attached.answers).toMatchObject([{ id: accepted.id, type: "actionReply" }]);
      expect(attached.answers[0]?.reason).toBeUndefined();
      attached.channel.receive({ type: "flee", id: accepted.id, revision: accepted.revision });
      expect(attached.answers[1]).toEqual(attached.answers[0]);
      expect(Buffer.compare(restored.console.state(), retry.console.state())).toBe(0);
    } finally {
      db.close();
    }
  },
  60000,
);
