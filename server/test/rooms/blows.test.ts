import { expect, test } from "bun:test";
import type { BattleFact } from "@dqix/wire/battle-events";
import { required } from "@dqix/world/records";
import { BattlePlayer } from "../../../client/src/game/battle/player.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { battlePrompt, submitTurn } from "../../src/battle.ts";
import { BattleEvents } from "../../src/battle-events.ts";
import { loadProgram } from "../../src/console.ts";
import { Encounter } from "../../src/next/encounter.ts";
import { encounter } from "../encounter.ts";
import { stageTurn } from "./staging.ts";

const { DQIX_ROM, DQIX_STORY_TRIAL, DQIX_QUESTS, DQIX_BASE_SAVE } = process.env;
test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL || !DQIX_QUESTS || !DQIX_BASE_SAVE)(
  "replaying the committed round preserves every line, hit and the caster's MP",
  () => {
    let observer: BattleEvents | undefined;
    const { c, save } = encounter(
      loadProgram(required(DQIX_ROM), ""),
      (c) => {
        observer?.read(0);
        observer ??= new BattleEvents(c);
        observer.begin();
      },
      84,
    );
    const prompt = required(battlePrompt(c));
    const spell = required(prompt.members[0]?.spells[0]);
    const commands = prompt.order.map((member) =>
      member === 0
        ? { member, kind: "spell" as const, id: spell.id, target: 3 }
        : { member, kind: "defend" as const },
    );
    const turn = submitTurn(c, prompt, { commands });
    if (!("input" in turn)) throw Error(turn.reason);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const hero = required(accounts.list(accounts.provision(save).id)[0]).id;
      const { world, rooms } = stageTurn(db, hero, c, commands);
      const facts = required(new Encounter(world, 1).update(required(rooms.open(hero))) ?? undefined);
      const original: BattleFact[] = [];
      const reader = required<BattleEvents>(observer);
      for (let i = 0; i < 1800; i++) {
        reader.begin();
        c.frame(i ? { buttons: 0 } : turn.input);
        original.push(...reader.read(i));
        if (i > 20 && battlePrompt(c)) break;
      }
      const lines = (events: BattleFact[]) =>
        events.flatMap((f) => (f.kind === "message" ? [[f.key, f.text]] : []));
      expect(lines(original)).toHaveLength(10);
      expect(Bun.deepEquals(lines(facts), lines(original))).toBeTrue();
      const hits = (events: BattleFact[]) =>
        events.flatMap((f) => (f.kind === "hit" ? [[f.source, f.target, f.amount, f.hp, f.mp]] : []));
      expect(hits(facts)).toEqual(hits(original));
      const player = new BattlePlayer();
      const before = required(facts.find((f) => f.kind === "begin")?.actors.find((a) => a.slot === 0)?.mp);
      let spent = 0;
      for (const fact of facts) {
        player.accept(fact);
        if (fact.kind === "mp") {
          expect(fact.member).toBe(0);
          spent++;
        }
        if (fact.kind === "hit" && fact.amount < 0 && fact.target === 3) {
          expect(spent).toBe(1);
          expect(player.state?.actors.find((a) => a.slot === 0)?.mp).toBe(before - 2);
        }
      }
      expect(spent).toBe(1);
    } finally {
      db.close();
    }
  },
  30000,
);
