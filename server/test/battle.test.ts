import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { BattlePrompt, BattleRequest } from "@dqix/wire/battle";
import type { ActionReply } from "@dqix/wire/messages";
import { BattlePlan } from "../../client/src/game/battle-plan.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { battlePrompt, type Command, flee, submitTurn } from "../src/battle.ts";
import { BUTTONS, Console, type Language, loadProgram, type Program } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { parseMessage } from "../src/input.ts";
import { MenuChannel } from "../src/menu-channel.ts";
import { SLOT } from "../src/save.ts";
import { bootTime, referenceMovie } from "./replay.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "", DQIX_QUESTS = "" } = process.env;
const withBattle = test.skipIf(!DQIX_ROM || !DQIX_QUESTS || !DQIX_BASE_SAVE);
const { a, b, up, down, right } = BUTTONS;
const state = 0x020f33d8;
const word = (c: Console, at: number) => c.view.getUint32(at, true);
const object = (c: Console, id: number) => word(c, state + 8 + 4 * id);
const data = (c: Console, id: number) => word(c, object(c, id) + 0x150);
function hold(c: Console, ticks: number, buttons = 0) {
  for (let i = 0; i < ticks; i++) c.frame({ buttons });
}
function press(c: Console, ...keys: number[]) {
  for (const key of keys) {
    hold(c, 3, key);
    hold(c, 1);
  }
}
function field(program: Program, save: Buffer, language: Language = 1) {
  const c = new Console(program, { save, bootTime, language });
  for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? a : 0 });
  expect(c.game.party_ready(0)).toBe(1);
  return c;
}
// Bring the reference party to the recorded encounter, retaining its
// spells, skills, tactics, duplicate held items and nontrivial order.
function encounter(program: Program, setup?: (c: Console) => void, seed = 1, language: Language = 1) {
  const original = readFileSync(DQIX_BASE_SAVE);
  const start = field(program, original, language);
  hold(start, 60);
  const portable = start.portable(original);
  if (!portable) throw Error("Missing field save");
  const save = Buffer.from(portable);
  const slot = save.subarray(SLOT);
  const route = readFileSync(join(DQIX_QUESTS, "battle-item", "start.sav")).subarray(SLOT);
  route.copy(slot, 11476, 11476, 11478);
  route.copy(slot, 27104, 27104, 27120);
  slot.writeUInt32LE(Bun.hash.crc32(slot.subarray(136, 28644)), 132);
  const c = field(program, save, language);
  hold(c, 50);
  c.view.setBigUint64(0x02108ddc, BigInt(seed), true);
  c.view.setUint32(0x020eef30, seed, true);
  const manager = word(c, state) + 0x3718;
  const scene = () => word(c, word(c, manager) + 0x6ac);
  for (let i = 0; i < 750 && !scene(); i++) hold(c, 1, up | right);
  for (let i = 0; i < 750 && !battlePrompt(c); i++) {
    setup?.(c);
    hold(c, 1);
  }
  if (!battlePrompt(c)) throw Error("Missing command prompt");
  hold(c, 12);
  return { c, save };
}
function prompt(c: Console) {
  const p = battlePrompt(c);
  if (!p) throw Error("Expected a battle prompt");
  return p;
}
function later(c: Console) {
  for (let i = 0; i < 2000 && !battlePrompt(c); i++) hold(c, 1);
  const { revision, ...next } = prompt(c);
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
      expect(p.members[0]?.items.some((i) => i.equipment === "weapon")).toBeTrue();
      const last = { member: 1, kind: "item", id: item.id, slot: item.slot, target: 3 } as const;
      const commands: Command[] = [
        { member: 0, kind: "spell", id: spell.id, target: 3 },
        { member: 3, kind: "defend" },
        { member: 2, kind: "attack", target: 193 },
        last,
      ];
      const turn = { revision: p.revision, commands };
      const plan = new BattlePlan(p);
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
        expect(submitTurn(game.console, { ...turn, commands: bad })).toEqual({
          reason: "invalid",
        });
      }
      const result = submitTurn(game.console, turn);
      if (!("input" in result)) throw Error(result.reason);
      expect(Buffer.compare(before, game.console.state())).toBe(0);
      game.advance(result.input);
      expect(submitTurn(game.console, turn)).toEqual({ reason: "stale" });
      const replay = await open();
      expect(Buffer.compare(game.console.state(), replay.console.state())).toBe(0);
      replay.advance({ buttons: 0 });
      const continued = await open();
      expect(Buffer.compare(replay.console.state(), continued.console.state())).toBe(0);
      const end = later(continued.console);
      expect(end).toEqual(later(buttons));
      expect(end.next.enemies.map((e) => e.id)).toEqual([192]);
      expect(end.enemies[1]).toBe(0);
      expect(submitTurn(continued.console, turn)).toEqual({ reason: "stale" });
    } finally {
      db.close();
    }
  },
  60000,
);

withBattle(
  "cancel immediately after submitting a plan returns to a fresh party prompt",
  () => {
    const { c } = encounter(loadProgram(DQIX_ROM, ""));
    const p = prompt(c);
    const commands = p.order.map((member): Command => ({ member, kind: "defend" }));
    const result = submitTurn(c, { revision: p.revision, commands });
    if (!("input" in result)) throw Error(result.reason);
    c.frame(result.input);
    hold(c, 3, b);
    hold(c, 12);
    expect(prompt(c).revision).not.toBe(p.revision);
    expect(submitTurn(c, { revision: p.revision, commands })).toEqual({ reason: "stale" });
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
    for (const name of [enemy.name, enemy.plural]) {
      expect(name.length).toBeGreaterThan(0);
      expect(name).not.toContain("[");
    }
    const commands = p.order.map((member): Command => ({ member, kind: "attack" }));
    expect("input" in submitTurn(c, { revision: p.revision, commands })).toBeTrue();
    // Same slot and count, different monster.
    const monster = word(c, object(c, enemy.id) + 0x144);
    c.view.setUint16(monster + 8, enemy.monster + 1, true);
    const changed = c.state();
    expect(submitTurn(c, { revision: p.revision, commands })).toEqual({ reason: "stale" });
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
      submitTurn(c, { revision: p.revision, commands: [first, { kind: "defend", member: 2 }] });
    expect(attempt({ member: 0, kind: "spell", id: spell.id })).toEqual({ reason: "mp" });
    expect(attempt({ member: 0, kind: "coup" })).toEqual({ reason: "charge" });
    expect(attempt({ member: 0, kind: "attack", target: 199 })).toEqual({ reason: "invalid" });
    expect(Buffer.compare(before, c.state())).toBe(0);
    press(c, a, down, a, a);
    const ui = c.game.battle_prompt();
    expect(ui).toBe(0);
    const scene = word(c, word(c, word(c, state) + 0x3718) + 0x6ac);
    const panel = scene + 0x3760 + 0x958;
    expect(c.memory[panel + 0x10 + c.view.getUint8(panel + 0x18)]).toBe(26);
    expect(flee(c, p.revision)).toEqual({ reason: "stale" });
    press(c, b, b, b);
    hold(c, 12);
    expect(prompt(c).revision).not.toBe(p.revision);
    expect(flee(c, p.revision)).toEqual({ reason: "stale" });
  },
  60000,
);

withBattle(
  "a submitted co-op choice survives a checkpoint before the voting window",
  () => {
    const { c } = encounter(loadProgram(DQIX_ROM, ""), (c) => {
      for (let i = 0; i < 4; i++) {
        const stats = word(c, object(c, i) + 0x138);
        if (stats) c.view.setUint8(stats + 0x3b, c.view.getUint8(stats + 0x3b) | 8);
      }
    });
    const p = prompt(c);
    const choice = p.coOp[0];
    if (!choice) throw Error("No co-op option");
    expect(p.coOp.at(-1)?.id).toBe(0);
    const commands = p.order.map(
      (member): Command => (member === 3 ? { member, kind: "coup", target: 192 } : { member, kind: "coup" }),
    );
    const turn = { revision: p.revision, commands };
    expect(submitTurn(c, { ...turn, coOp: { id: choice.id, target: 192 } })).toEqual({ reason: "invalid" });
    const plan = new BattlePlan(p);
    for (const key of [
      a,
      ...p.order.flatMap((member) => [right, down, down, a, a, ...(member === 3 ? [a] : [])]),
    ])
      expect(plan.press(key)).toBeUndefined();
    expect(plan.page).toBe("joint");
    expect(plan.press(a)).toMatchObject({ type: "submitTurn", ...turn, coOp: { id: choice.id } });
    const result = submitTurn(c, { ...turn, coOp: { id: choice.id } });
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
    press(buttons, a);
    c.frame(result.input);
    expect(later(c.copy())).toEqual(later(buttons));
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
    expect(p.canEscape).toBeFalse();
    expect(p.commands).toContain("flee");
    const buttons = c.copy();
    press(buttons, down, down, a);
    const result = flee(c, p.revision);
    if (!("input" in result)) throw Error(result.reason);
    c.frame(result.input);
    const end = later(c);
    expect(end).toEqual(later(buttons));
    expect(end.next.round).toBe(p.round + 1);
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
          if (m.type === "battlePrompt") offer = m.prompt;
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
      const stale = other.defend();
      expect(tab.submit(stale)?.reason).toBe("stale");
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
      expect(Buffer.compare(restored.console.state(), retry.console.state())).toBe(0);
    } finally {
      db.close();
    }
  },
  60000,
);
