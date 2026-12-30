import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { type Battle, resolve, start, wait } from "@dqix/world/battle/battle";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { alone } from "@dqix/world/room";
import { BattlePlayer } from "../../../client/src/game/battle/player.ts";
import { BattleScene } from "../../../client/src/game/battle/scene.ts";
import { Encounter } from "../../src/next/encounter.ts";
import { loadWorld } from "../../src/next/load.ts";

const { DQIX_BATTLE_TRIAL: dir, DQIX_ROM: rom, DQIX_STORY_TRIAL: story } = process.env;
if (!dir || !rom || !story) test.skip("battle recipients", () => {});
else {
  const world = loadWorld(rom, story);
  const { input }: { input: { heroes: string[] } } = JSON.parse(read(join(dir, "guard.json"), "utf8"));
  const samples: { encounter: Battle["encounter"]; turns: { cmd: Battle["choices"][number] }[] }[] =
    JSON.parse(read(join(dir, "../battle-scenes-1/all.json"), "utf8"));
  for (const [name, index] of [
    ["counter", 5],
    ["reflection", 12],
  ] as const) {
    test(`a ${name} sends the damage and life state to the attacking monster`, () => {
      const heroes = input.heroes.map((s) => Hero.read(Buffer.from(s, "hex")));
      const sample = required(samples[index]);
      const b = start(world.battle, heroes, sample.encounter);
      const hero = required(b.round.actors[0]);
      if (name === "counter") hero.stance = 4;
      else {
        hero.status |= 512;
        hero.durations.fill(5);
        hero.wear.fill(5);
      }
      const prompt = wait(b);
      if (prompt.kind === "choose" && prompt.members.length) b.choices = [required(sample.turns[0]).cmd];
      const battle = resolve(world.battle, b);
      const action = required(battle.events.find((e) => e.actors[0]?.id === 193 && e.targets[0]?.id === 0));
      const target = required(action.targets[0]);
      expect(target.recipient).toBe(193);
      const hit = required(target.results[0]);
      expect(hit.maxHp).not.toBe(hero.maxHp);
      const h = required(heroes[0]);
      const trip = required(world.room.field.open(h, { hi: 1, lo: 2, seed: 3 }) ?? undefined);
      trip.leader.surface = [33, 0];
      const room = alone("hero", h.seal(), trip);
      room.fights = [{ heroes: ["hero"], map: h.map, battle, phase: "recap", prompt: 1, answers: [] }];
      // Round-trip through the same JSON boundary as a restored room.
      const show = () =>
        required(
          new Encounter(world, 1).update({ ...room, fights: JSON.parse(JSON.stringify(room.fights)) }) ??
            undefined,
        );
      const player = new BattlePlayer(),
        scene = new BattleScene(world.places.rom);
      let seen = false;
      for (const fact of show()) {
        player.accept(fact);
        if (fact.kind !== "hit" || fact.source !== 193 || fact.intended !== 0 || fact.amount !== hit.amount)
          continue;
        seen = true;
        const state = required(player.state);
        expect(fact.target).toBe(193);
        expect(fact.alive).toBe(hit.hp > 0);
        const pieces = scene.frame(state, fact.tick + 1);
        expect(pieces.some((p) => p.actor?.last === fact && p.actor.slot === 193)).toBeTrue();
        expect(state.actors.find((a) => a.slot === 0)?.last).not.toBe(fact);
      }
      expect(seen).toBeTrue();

      // The same recipient rule covers every actor and target list. Distinct
      // amounts identify each result even if the order changes.
      battle.events = [action];
      const actor = required(action.actors[0]);
      action.targets = [target];
      actor.results = [{ ...hit, amount: 1 }];
      actor.extra = [{ ...hit, amount: 2 }];
      target.results = [{ ...hit, amount: 3 }];
      target.extra = [{ ...hit, amount: 4 }];
      target.counter = [{ ...hit, amount: 5 }];
      const facts = show();
      const hits = facts.flatMap((f) => (f.kind === "hit" ? [f] : []));
      expect(hits.map((f) => f.amount)).toEqual([1, 2, 3, 4, 5]);
      for (const f of hits) {
        expect(f.target).toBe(193);
        for (const key of ["hp", "mp", "maxHp", "maxMp"]) expect(key in f).toBeFalse();
      }
      expect(facts.filter((f) => f.kind === "popup").map((f) => f.target)).toEqual([193, 193, 193, 193, 193]);
    });
  }
}
