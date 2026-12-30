import { expect, setSystemTime, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import type { BattleMove, Command } from "@dqix/wire/battle";
import { choose, setupOptions, start, wait } from "@dqix/world/battle/battle";
import { jointMoves, options } from "@dqix/world/battle/options";
import { required } from "@dqix/world/records";
import { importCard } from "@dqix/world/save";
import { BattlePlan } from "../../../client/src/game/battle-plan.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { battlePrompt } from "../../src/battle.ts";
import { BUTTONS, type Console, loadProgram } from "../../src/console.ts";
import { Game } from "../../src/game.ts";
import { loadWorld } from "../../src/next/load.ts";
import { SLOT } from "../../src/save.ts";
import { Visit } from "../../src/visit.ts";
import { firstPrompt } from "../encounter.ts";

const {
  DQIX_ROM = "",
  DQIX_STORY_TRIAL = "",
  DQIX_QUESTS = "",
  DQIX_BASE_SAVE = "",
  DQIX_PARTY_SAVES = "",
} = process.env;
const word = (c: Console, at: number) => c.view.getUint32(at, true);
const object = (c: Console, id: number) => word(c, 0x020f33e0 + 4 * id);

function compare(world: ReturnType<typeof loadWorld>, c: Console, saves: Buffer[], seat = 0) {
  const p = required(battlePrompt(c) ?? undefined);
  const groups = new Map<number, { monster: number; count: number }>();
  for (const enemy of p.enemies) {
    const monster = c.view.getUint16(word(c, object(c, enemy.id) + 0x144) + 8, true) & 0x7fff;
    const group = groups.get(enemy.group);
    if (group) group.count++;
    else groups.set(enemy.group, { monster, count: 1 });
  }
  const foes = [...groups.values()];
  const b = start(
    world.battle,
    saves.map((s) => importCard(s).hero),
    {
      lead: required(foes[0]).monster,
      groups: foes,
      script: null,
      surprise: 0,
      seeds: { public: "1", battle: "1", field: 1 },
    },
  );
  for (const [i, m] of b.party.members.entries()) {
    const data = word(c, object(c, m.id) + 0x150);
    const live = word(c, object(c, m.id) + 0x138);
    const actor = required(b.round.actors[i]);
    actor.mp = c.view.getUint16(live + 2, true);
    actor.status = word(c, live + 20);
    actor.actionFlags = word(c, live + 56);
    actor.timedEffects = word(c, live + 24);
    m.tactic = c.view.getUint8(data + 0x94c);
  }
  const w = wait(b);
  if (w.kind !== "choose") throw Error("Expected commands");
  const order = w.members.filter((id) => b.party.members.find((m) => m.id === id)?.seat === seat);
  expect(order).toEqual(p.order);
  let rows = 0;
  for (const m of p.members) {
    if (m.control !== "manual") continue;
    const actual = options(world.battle, b, m.id);
    const member = m.id;
    function check(move: BattleMove | undefined, command: Command) {
      if (!move) throw Error("Missing command");
      const use = (target?: number) =>
        choose(world.battle, b, seat, target === undefined ? command : { ...command, target });
      if (move.disabled) expect(() => use(move.targets?.[0])).toThrow();
      else if (move.targets) {
        expect(() => use()).toThrow();
        for (const target of move.targets) expect(use(target).choices).toHaveLength(1);
      } else expect(use().choices).toHaveLength(1);
      expect(() => use(255)).toThrow();
    }
    check(m.attack, { kind: "attack", member });
    check(m.defend, { kind: "defend", member });
    check(m.coup, { kind: "coup", member });
    for (const a of m.spells) check(a, { kind: "spell", member, id: a.id });
    for (const a of m.abilities) check(a, { kind: "ability", member, id: a.id });
    for (const a of m.items) check(a, { kind: "item", member, id: a.id, slot: a.slot });
    for (const key of ["attack", "defend", "spells", "abilities", "items", "coup"] as const) {
      expect(Bun.deepEquals(actual[key], m[key]), key).toBeTrue();
      rows += [m[key]].flat().length;
    }
  }
  expect(rows).toBeGreaterThan(0);
  return { p, b };
}

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_BASE_SAVE || !DQIX_QUESTS)(
  "battle actions match the original manual panel",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const program = loadProgram(DQIX_ROM, "");
    for (const seed of [1, 2, 3, 4]) {
      const { c, save } = firstPrompt(
        program,
        (c) => {
          if (seed === 1) {
            for (let id = 0; id < 4; id++) {
              const s = word(c, object(c, id) + 0x138);
              if (s) c.view.setUint8(s + 0x3b, c.view.getUint8(s + 0x3b) | 8);
            }
          } else if (seed === 3) {
            const d = (id: number) => word(c, object(c, id) + 0x150);
            for (const at of [0x1c, 0x94]) {
              c.view.setUint16(d(0) + at + 2, 0, true);
              c.view.setUint8(d(3) + at + 20, c.view.getUint8(d(3) + at + 20) | 16);
            }
          }
        },
        seed,
        1,
        seed === 4
          ? (save) => {
              const { hero } = importCard(save);
              const index = hero.order.indexOf(0);
              hero.held(index).fill(-1);
              hero.party(index).equipment.fill(-1);
              save.set(hero.seal(), SLOT);
            }
          : undefined,
      );
      const { p, b } = compare(world, c, [save]);
      if (seed === 1) {
        expect(p.coOp.length).toBeGreaterThan(1);
        expect(Bun.deepEquals(p.coOp, jointMoves(world.battle, b)), "joint").toBeTrue();
        const plan = new BattlePlan({ ...p, order: [], revision: "ballot" });
        expect(plan.page).toBe("joint");
        plan.press(2);
        expect(plan.page).toBe("joint");
        plan.press(64);
        const vote = plan.press(1);
        expect(vote).toMatchObject({ type: "submitTurn", commands: [], coOp: { id: 0 } });
        for (const key of ["spells", "abilities", "items"] as const)
          expect(p.members.some((m) => m[key].length)).toBeTrue();
      }
      if (seed === 2) expect(p.enemies.length).toBe(1);
      if (seed === 3) {
        expect(p.members.some((m) => m.control === "incapacitated")).toBeTrue();
        expect(p.members.some((m) => m.spells.some((a) => a.disabled === "mp"))).toBeTrue();
      }
      if (seed === 4) expect(p.members.find((m) => m.id === 0)?.items.length).toBe(0);
    }
  },
  30000,
);
test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_PARTY_SAVES)(
  "guest panel offers only the guest's choices",
  async () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const db = openDatabase(":memory:");
    try {
      const program = loadProgram(DQIX_ROM);
      const ac = new Accounts(db);
      setSystemTime(new Date(1760000000000));
      async function ready(name: string) {
        const source = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
        const save = source;
        const { id } = ac.provision(save);
        const hero = ac.list(id)[0]?.id;
        if (!hero) throw new Error("Missing Hero");
        const game = await Game.open(ac.db, program, hero, save);
        for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
          game.advance({ buttons: i % 60 < 4 ? BUTTONS.a : 0 });
        expect(game.console.game.party_ready(0)).toBe(1);
        return { game, id, save };
      }
      const host = await ready("f0"),
        guest = await ready("f1");
      const group = Visit.start(host.game, guest.game);
      const { right, left, up, down } = BUTTONS;
      const path = [left, left | up, right | up, right | down, right, right | up, right, up];
      for (let i = 0; i < 600; i++) group.advance([]);
      for (let i = 0; i < 800 && group.host.console.memory[0x02108eac] === 255; i++) {
        const buttons = path[Math.floor(i / 80) % path.length] ?? 0;
        group.advance([{ buttons }, { buttons }]);
      }
      for (let i = 0; i < 700 && !battlePrompt(guest.game.console); i++) group.advance([]);
      const { p, b } = compare(world, guest.game.console, [host.save, guest.save], 1);
      const hero = importCard(guest.save).hero;
      expect(() => setupOptions(world.battle, b, 1, hero, 0)).toThrow();
      const offered = setupOptions(world.battle, b, 1, hero, 1);
      expect(offered.tactic).toBeNull();
      expect(offered.weapon === hero.party(hero.order.indexOf(0)).equipment[7]).toBeTrue();
      expect(p.order).toEqual([1]);
    } finally {
      setSystemTime();
      db.close();
    }
  },
  30000,
);
