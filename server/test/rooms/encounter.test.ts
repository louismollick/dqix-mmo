import { expect, test } from "bun:test";
import type { BattleFact } from "@dqix/wire/battle-events";
import { fightView } from "@dqix/world/fights";
import { required } from "@dqix/world/records";
import { BattlePlayer } from "../../../client/src/game/battle/player.ts";
import { BattleScene } from "../../../client/src/game/battle/scene.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { battlePrompt } from "../../src/battle.ts";
import { BattleEvents } from "../../src/battle-events.ts";
import { Console, loadProgram } from "../../src/console.ts";
import { finishCreation } from "../../src/creation.ts";
import { boot } from "../../src/game.ts";
import { create, creation } from "../../src/next/create.ts";
import { Encounter } from "../../src/next/encounter.ts";
import { loadWorld } from "../../src/next/load.ts";
import { Rooms } from "../../src/next/store.ts";
import { opening } from "../../src/scene.ts";

const { DQIX_ROM = "", DQIX_STORY_TRIAL = "" } = process.env;

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL)(
  "the room places and names the opening formation as in the original, then plays a committed round once",
  async () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db);
      const hero = required(accounts.create(accounts.provision().id)).id;
      const rooms = new Rooms(db, world.room);
      const choice = {
        ...required(creation(world, hero, 1).defaults[0]).initial,
        type: "createHero" as const,
        id: crypto.randomUUID(),
        revision: hero,
        name: [6],
      };
      const c = new Console(loadProgram(DQIX_ROM), { bootTime: 0 });
      await boot(c, async () => {});
      const state = await finishCreation(c, choice, () => true);
      if (!state || state === "name") throw Error("Missing original creation");
      c.restore(state.state);
      for (let i = 0; i < 2000 && opening(c) !== "before"; i++) c.frame({ buttons: 0 });
      const observer = new BattleEvents(c);
      const observed: BattleFact[] = [];
      for (let tick = 0; tick < 12000 && !battlePrompt(c); tick++) {
        observer.begin();
        c.frame({ buttons: tick % 8 < 4 ? 1 : 0 });
        observed.push(...observer.read(tick));
      }
      const expected = required(observed.find((f) => f.kind === "begin"));
      expect(create(world, rooms, hero, 1, choice).reason).toBeUndefined();
      const { revision } = required(rooms.open(hero));
      const room = required(
        rooms.commit(
          revision,
          [
            {
              hero,
              request: { type: "field", id: "skip", revision, action: { kind: "skip", stage: "before" } },
            },
          ],
          123,
        ),
      ).room;
      const stream = new Encounter(world, 1),
        player = new BattlePlayer(),
        scene = new BattleScene(world.places.rom);
      const facts = required(stream.update(room) ?? undefined);
      const begin = required(facts.find((f) => f.kind === "begin"));
      expect(begin.map === expected.map).toBeTrue();
      const formation = (start: typeof begin) =>
        start.actors.map(({ slot, group, monster, name, rig, x, z }) => ({
          slot,
          group,
          monster,
          name,
          rig,
          x,
          z,
        }));
      expect(formation(expected).length).toBe(5);
      for (const [i, actor] of formation(expected).entries())
        expect(Bun.deepEquals(actor, formation(begin)[i])).toBeTrue();
      expect(stream.update(room)?.length).toBe(0);
      for (const f of facts) player.accept(f);
      const pose = required(player.state);
      expect(scene.frame(pose, 36).some((p) => p.actor?.slot === 192)).toBeTrue();
      const view = fightView(required(room.fight), 0);
      const commands = view.members.map((member) => ({
        kind: "attack" as const,
        member,
        target: required(view.enemies[0]),
      }));
      const next = required(
        rooms.commit(
          revision,
          [{ hero, request: { type: "submitTurn", id: "turn", revision, prompt: view.prompt, commands } }],
          456,
        ),
      ).room;
      const recap = required(stream.update(next) ?? undefined);
      expect(recap.some((f) => f.kind === "hit")).toBeTrue();
      for (const f of recap) {
        player.accept(f);
        if (f.kind === "hit")
          expect(scene.frame(required(player.state), f.tick + 1).length).toBeGreaterThan(0);
      }
      expect(stream.update(next)?.length).toBe(0);
      expect(player.state?.next).toBe(facts.length + recap.length);
      const reconnect = new Encounter(world, 1);
      const replay = new BattlePlayer();
      for (const fact of reconnect.update(next) ?? []) replay.accept(fact);
      expect(replay.state?.actors.map((a) => [a.hp, a.mp])).toEqual(
        player.state?.actors.map((a) => [a.hp, a.mp]),
      );
    } finally {
      db.close();
    }
  },
  30000,
);
