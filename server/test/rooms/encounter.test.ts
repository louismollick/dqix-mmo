import { expect, spyOn, test } from "bun:test";
import { ArtReader } from "@dqix/wire/art";
import type { BattleUpdate } from "@dqix/wire/battle";
import { type BattleFact, commandTick } from "@dqix/wire/battle-events";
import { type ActionReply, FRAME_MS } from "@dqix/wire/messages";
import { Decoder } from "@dqix/wire/stream";
import { choose, resolve } from "@dqix/world/battle/battle";
import { owned } from "@dqix/world/conditions";
import { enterFight, fightView, previewRewards } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { BattlePlayer } from "../../../client/src/game/battle/player.ts";
import { BattleScene } from "../../../client/src/game/battle/scene.ts";
import { BattleTimeline } from "../../../client/src/game/battle/timeline.ts";
import { SpeechFont } from "../../../client/src/game/dialogue.ts";
import { rewardPage } from "../../../client/src/render/battle-text.ts";
import { readGlyphs } from "../../../client/src/render/fonts.ts";
import { Panel } from "../../../client/src/render/panel.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { battlePrompt, submitTurn } from "../../src/battle.ts";
import { BattleEvents } from "../../src/battle-events.ts";
import { Console, loadProgram } from "../../src/console.ts";
import { finishCreation } from "../../src/creation.ts";
import { boot } from "../../src/game.ts";
import { Browser } from "../../src/next/browser.ts";
import { create, creation } from "../../src/next/create.ts";
import { Encounter } from "../../src/next/encounter.ts";
import { loadWorld } from "../../src/next/load.ts";
import { rewardMessages } from "../../src/next/reward-messages.ts";
import { Sessions } from "../../src/next/session.ts";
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
      let tick = 0;
      for (; tick < 12000 && !battlePrompt(c); tick++) {
        observer.begin();
        c.frame({ buttons: tick % 8 < 4 ? 1 : 0 });
        observed.push(...observer.read(tick));
      }
      const expected = required(observed.find((f) => f.kind === "begin"));
      const unlocked = tick - expected.tick;
      const native = required(battlePrompt(c) ?? undefined);
      const order = submitTurn(c, native, {
        commands: native.order.map((member) => ({
          kind: "attack",
          member,
          target: required(native.enemies[0]).id,
        })),
      });
      if (!("input" in order)) throw Error(order.reason);
      const turn: BattleFact[] = [];
      for (let i = 0; i < 2000; i++) {
        observer.begin();
        c.frame(i ? { buttons: 0 } : order.input);
        turn.push(...observer.read(tick++));
        if (battlePrompt(c)) break;
      }
      const originalEnd = required(turn.find((f) => f.kind === "roundEnd")).tick;
      expect(create(world, rooms, hero, 1, choice).reason).toBeUndefined();
      const { revision } = required(rooms.open(hero));
      const room = required(
        rooms.commit(
          revision,
          [
            {
              hero,
              request: {
                type: "field",
                id: "skip",
                revision,
                choice: 0,
                action: { kind: "skip", stage: "before" },
              },
            },
          ],
          123,
        ),
      ).room;
      const stream = new Encounter(world, 1),
        player = new BattlePlayer(),
        scene = new BattleScene(world.places.rom);
      const enemy = required(room.fights[0]?.battle.round.actors.find((a) => a.enemy));
      Object.assign(enemy, { privateValue: 123 });
      const facts = required(stream.update(room) ?? undefined);
      const begin = required(facts.find((f) => f.kind === "begin"));
      expect(begin.map === expected.map).toBeTrue();
      expect(begin.period).toBe(expected.period);
      expect(begin.ground).toEqual(expected.ground);
      const start = observed.slice(1, observed.findIndex((f) => f.kind === "clear") + 1);
      expect(
        Bun.deepEquals(
          facts.slice(1),
          start.map((f) => ({ ...f, tick: f.tick - expected.tick })),
        ),
      ).toBeTrue();
      const foe = required(begin.actors.find((a) => a.slot >= 192));
      expect(foe.alive).toBeTrue();
      expect(Object.keys(foe).sort()).toEqual([
        "alive",
        "appear",
        "group",
        "id",
        "monster",
        "name",
        "rig",
        "slot",
        "status",
        "x",
        "z",
      ]);
      expect(begin.actors[0]?.hp).toBeGreaterThan(0);
      const formation = (start: typeof begin) =>
        start.actors.map(({ slot, group, monster, name, rig, x, z, appear }) => ({
          appear,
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
      const view = fightView(required(room.fights[0]), 0);
      const commands = view.members.map((member) => ({
        kind: "attack" as const,
        member,
        target: required(view.enemies[0]),
      }));
      // Changing only the presentation stream leaves the whole gameplay
      // record, including the next rolls and pending decisions, unchanged.
      const simulation = (viewSeed: number) => {
        let b = structuredClone(required(room.fights[0]).battle);
        b.viewSeed = viewSeed;
        for (const command of commands) b = choose(world.battle, b, 0, command);
        const { viewSeed: _, placement, ...result } = resolve(world.battle, b);
        return { result, cells: placement?.map((p) => p.cells) };
      };
      expect(simulation(1)).toEqual(simulation(0x7fff_ffff));
      const next = required(
        rooms.commit(
          revision,
          [{ hero, request: { type: "submitTurn", id: "turn", revision, prompt: view.prompt, commands } }],
          456,
        ),
      ).room;
      const hits = required(next.fights[0]).battle.events.flatMap((e) =>
        e.targets.filter((t) => t.id >= 192).flatMap((t) => t.results),
      );
      for (const hit of hits) Object.assign(hit, { privateValue: 456 });
      const recap = required(stream.update(next) ?? undefined);
      expect(required(recap.find((f) => f.kind === "act")).tick).toBe(
        required(turn.find((f) => f.kind === "act")).tick - expected.tick,
      );
      const placement = required(next.fights[0]?.battle.placement);
      const paths = (facts: BattleFact[]) => facts.filter((f) => f.kind === "motion").map((f) => f.cells);
      expect(placement.length).toBeGreaterThan(1);
      expect(placement.some((f) => f.cells.some((c) => c.reserved !== undefined))).toBe(true);
      expect(paths(recap)).toEqual(placement.map((f) => f.cells));
      for (const cells of paths(recap))
        for (const cell of cells ?? []) {
          expect(
            Object.keys(cell).every((k) =>
              ["id", "cell", "reserved", "destination", "path", "extension"].includes(k),
            ),
          ).toBe(true);
        }
      for (const [i, event] of required(next.fights[0]).battle.events.entries()) {
        const path = required(placement[i]);
        const actor = path.cells.find((c) => c.id === event.actors[0]?.id);
        if (event.action !== 1 || !actor) continue;
        const { opening } = required(path.windup);
        const walk = world.battle.walk(actor, 33, 0);
        if (walk?.length) expect(opening).toBe(2 * (walk.length + 1));
      }
      const openingMove = required(recap.find((f) => f.kind === "motion" && f.lead));
      if (openingMove.kind !== "motion" || !openingMove.lead) throw Error("Missing attack timing");
      const message = required(recap.find((f) => f.kind === "message" && f.seq > openingMove.seq));
      expect(message.tick - openingMove.tick).toBe(openingMove.lead);
      const contact = required(recap.find((f) => f.kind === "hit" && f.seq > openingMove.seq));
      expect(contact.tick - message.tick).toBeGreaterThan(20);
      const heard: number[] = [];
      let frame = 0;
      const live = new BattleTimeline(
        () => scene,
        () => heard.push(frame),
      );
      live.receive(facts, 0);
      live.receive(recap, 0);
      for (frame = 0; frame <= contact.tick; frame++) {
        const now = (frame + 0.1) * FRAME_MS;
        live.advance(now);
        live.advance(now);
      }
      expect(heard.filter((t) => t === message.tick - 2)).toHaveLength(1);
      expect(heard.at(-1)).toBe(contact.tick);
      // Skipping across the entire turn drains the same cues in order,
      // and loading the round as history stays silent.
      const last = (required(recap.at(-1)).tick + 1) * FRAME_MS;
      live.advance(last);
      const count = heard.length;
      const orbit = structuredClone(required(live.state?.motion?.shot?.start));
      live.receive([...facts, ...recap], 0);
      live.advance(last);
      expect(heard).toHaveLength(count);
      expect(live.state?.motion?.shot?.start).toEqual(orbit);
      live.receive(facts, 0);
      live.receive(recap, 0);
      live.advance(last);
      expect(heard).toHaveLength(count * 2);
      expect(live.state?.motion?.shot?.start).toEqual(orbit);

      const impact = required(recap.find((f) => f.kind === "hit" && f.target >= 192));
      if (impact.kind !== "hit") throw Error("Missing enemy hit");
      expect(impact.alive).toBe(required(hits[0]).hp > 0);
      expect(impact.amount).toBe(required(hits[0]).amount);
      expect(Object.keys(impact).sort()).toEqual([
        "alive",
        "amount",
        "flags",
        "impact",
        "index",
        "intended",
        "kind",
        "seq",
        "source",
        "status",
        "target",
        "tick",
      ]);
      for (const f of recap) {
        player.accept(f);
        if (f.kind === "hit")
          expect(scene.frame(required(player.state), f.tick + 1).length).toBeGreaterThan(0);
      }
      expect(stream.update(next)?.length).toBe(0);
      expect(player.state?.next).toBe(facts.length + recap.length);
      // A late join replaces the prompt, but existing viewers already saw these hits.
      const changed = structuredClone(next);
      required(changed.fights[0]).prompt++;
      expect(stream.update(changed)).toEqual([]);
      const menus = new BattleTimeline(() => scene);
      function opens(batch: BattleFact[], at: number) {
        menus.receive(batch, 0);
        menus.advance((at - 0.5) * FRAME_MS);
        expect(menus.pending).toBeTrue();
        menus.receive([], 0);
        menus.advance((at + 0.5) * FRAME_MS);
        expect(menus.pending).toBeFalse();
      }
      opens(facts, unlocked);
      menus.receive(recap, 0);
      const after = structuredClone(changed);
      const ongoing = required(after.fights[0]);
      ongoing.phase = "command";
      ongoing.prompt++;
      const lineup = required(stream.update(after) ?? undefined);
      const end = required(recap.find((f) => f.kind === "roundEnd")).tick;
      expect(required(lineup.find((f) => f.kind === "lineup")).tick - end).toBe(
        required(turn.find((f) => f.kind === "lineup")).tick - originalEnd,
      );
      opens(lineup, end + tick - originalEnd);
      const reconnect = new Encounter(world, 1);
      const replay = new BattlePlayer();
      const resumed = required(reconnect.update(next) ?? undefined);
      expect(paths(resumed)).toEqual(paths(recap));
      // Reattaching starts a local clock but must preserve every interval
      // between the committed facts. No camera samples go over the wire.
      const relative = (rows: BattleFact[]) => {
        const i = rows.findIndex((f) => f.kind === "act");
        const start = required(rows[i]).tick;
        return rows.slice(i).map(({ seq: _, tick, ...f }) => ({ ...f, tick: tick - start }));
      };
      expect(relative(resumed)).toEqual(relative(recap));
      const cold = required(new Encounter(world, 1).update(structuredClone(next)) ?? undefined);
      expect(cold).toEqual(resumed);
      for (const row of cold)
        if (row.kind === "motion") {
          expect(
            Object.keys(row).every((k) =>
              ["kind", "seq", "tick", "entry", "cells", "lead", "simple"].includes(k),
            ),
          ).toBeTrue();
        }
      for (const fact of resumed) replay.accept(fact);
      expect(replay.state?.actors.map((a) => [a.hp, a.mp, a.alive])).toEqual(
        player.state?.actors.map((a) => [a.hp, a.mp, a.alive]),
      );

      // Cover leaves the motion aimed at the original target. Only the
      // protector receives the damage, popup, and updated party stats.
      const battle = required(next.fights[0]).battle;
      const attack = required(battle.events.find((e) => e.actors[0]?.id === 192) ?? battle.events[0]);
      const actor = required(attack.actors[0]);
      const hit = { ...required(hits[0]), amount: 3, hp: 12, mp: 5, maxHp: 15, maxMp: 9 };
      battle.events = [
        {
          ...attack,
          actors: [{ ...actor, id: 192, results: [], extra: [] }],
          targets: [{ id: 0, recipient: 1, results: [hit], extra: [], counter: [] }],
        },
      ];
      const covered = required(new Encounter(world, 1).update(next) ?? undefined);
      expect(covered.find((f) => f.kind === "act")?.targets).toEqual([0]);
      expect(covered.find((f) => f.kind === "hit")).toMatchObject({
        source: 192,
        intended: 0,
        target: 1,
        hp: 12,
        mp: 5,
        maxHp: 15,
        maxMp: 9,
      });
      expect(covered.find((f) => f.kind === "popup")?.target).toBe(1);
      const coverPlayer = new BattlePlayer();
      for (const fact of covered) {
        coverPlayer.accept(fact);
        if (fact.kind === "hit") {
          const pieces = scene.frame(required(coverPlayer.state), fact.tick + 1);
          expect(pieces.some((p) => p.actor?.slot === 1 && p.actor.last === fact)).toBeTrue();
        }
      }

      // A move with no usable opening template still gets a gesture, a
      // public line and all the results, including the second recipient.
      for (const action of [9, 30, 510, 9001]) {
        const heal = action === 30;
        const source = heal ? 1 : 192;
        const recipients = heal ? [0] : [0, 1];
        battle.events = [
          {
            ...attack,
            action,
            messages: [],
            actors: [{ ...actor, id: source, results: [], extra: [] }],
            targets: recipients.map((id) => ({
              id,
              recipient: id,
              results: [{ ...hit, amount: heal ? -3 : 3, messages: [] }],
              extra: [],
              counter: [],
            })),
          },
        ];
        const moves = required(new Encounter(world, 1).update(next) ?? undefined);
        const motion = required(moves.find((f) => f.kind === "motion"));
        expect(motion.entry).toBe(action);
        expect(!!motion.simple).toBe(!heal);
        const line = required(moves.find((f) => f.kind === "message"));
        expect(line.text).toContain(required(begin.actors.find((a) => a.slot === source)).name);
        const results = moves.flatMap((f) => (f.kind === "hit" ? [f] : []));
        expect(results.map((f) => f.target)).toEqual(recipients);
        expect(required(results[0]).tick).toBeGreaterThan(line.tick);
        expect(
          moves.filter((f) => f.kind === "popup").map((f) => [f.target, f.value, f.style, f.tick]),
        ).toEqual(results.map((f) => [f.target, 3, heal ? 2 : 0, f.tick]));
        expect(moves.at(-1)?.kind).toBe("roundEnd");
        const trial = new BattlePlayer();
        for (const fact of moves) {
          trial.accept(fact);
          if (fact.kind === "motion") {
            const pieces = scene.frame(required(trial.state), fact.tick + 12);
            expect(pieces.some((p) => p.actor?.slot === source)).toBeTrue();
          }
          if (fact.kind === "hit") {
            const pieces = scene.frame(required(trial.state), fact.tick + 1);
            expect(pieces.some((p) => p.actor?.slot === fact.target)).toBeTrue();
          }
        }
      }
      // Only a successful escape removes the monster, including on resume.
      battle.events = [
        {
          ...attack,
          action: 225,
          messages: [],
          actors: [{ ...actor, id: 192, results: [], extra: [] }],
          targets: [],
        },
      ];
      const runner = required(battle.round.actors.find((a) => a.enemy)?.enemy ?? undefined);
      for (const fled of [0, 1]) {
        runner.fled = fled;
        const moves = required(new Encounter(world, 1).update(next) ?? undefined);
        const trial = new BattlePlayer();
        for (const fact of moves) trial.accept(fact);
        expect(moves.filter((f) => f.kind === "withdraw").length).toBe(fled);
        expect(trial.state?.actors.some((a) => a.slot === 192)).toBe(!fled);
        expect(scene.frame(required(trial.state), required(moves.at(-1)).tick + 1).length).toBeGreaterThan(0);
      }
      required(next.fights[0]).phase = "command";
      const returned = required(new Encounter(world, 1).update(next) ?? undefined);
      expect(returned.find((f) => f.kind === "lineup")?.enemies).not.toContain(192);
    } finally {
      db.close();
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL)(
  "a browser confirms a skill choice once and cannot spend it again after reconnect",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const db = openDatabase(":memory:");
    const rooms = new Rooms(db, world.room),
      sessions = new Sessions(rooms);
    try {
      const accounts = new Accounts(db);
      const account = accounts.provision(),
        hero = required(accounts.create(account.id)).id;
      const token = required(accounts.signIn(account.code) ?? undefined);
      const choice = {
        ...required(creation(world, hero, 1).defaults[0]).initial,
        type: "createHero" as const,
        id: crypto.randomUUID(),
        revision: hero,
        name: [6],
      };
      expect(create(world, rooms, hero, 1, choice).reason).toBeUndefined();
      const open = () => required(rooms.open(hero));
      const { revision } = open();
      rooms.commit(
        revision,
        [
          {
            hero,
            request: {
              type: "field",
              id: "skip",
              revision,
              choice: 0,
              action: { kind: "skip", stage: "before" },
            },
          },
        ],
        123,
      );
      for (let i = 0; i < 80; i++) {
        const f = required(open().fights[0]);
        if (f.battle.result) break;
        const view = fightView(f, 0);
        const base = { id: String(i), revision, prompt: f.prompt };
        rooms.commit(
          revision,
          [
            {
              hero,
              request:
                f.phase === "recap"
                  ? { ...base, type: "recap" }
                  : {
                      ...base,
                      type: "submitTurn",
                      commands: view.members.map((member) => ({
                        kind: "attack",
                        target: required(view.enemies[0]),
                        member,
                      })),
                    },
            },
          ],
          124 + i,
        );
      }
      const fight = required(open().fights[0]);
      expect(fight.battle.result?.outcome).toBe("victory");
      const live = new Encounter(world, 1);
      const recap = open();
      const finished = required(live.update(recap) ?? undefined);
      const end = required(finished.find((f) => f.kind === "roundEnd"));
      const victory = required(finished.find((f) => f.kind === "message" && f.tick > end.tick));
      expect(victory.tick - end.tick).toBe(16);
      expect(finished.at(-1)?.kind).toBe("awaitAdvance");
      expect(live.update(open())).toEqual([]);
      // Give a genuine victory a level award without relying on a particular save.
      fight.battle.round.experience = 10000;
      fight.battle.round.gold = 67;
      fight.battle.party.wallets[0] = 9999998;
      const defeated = required(fight.battle.round.defeated[0]);
      fight.battle.round.defeated = [{ ...defeated, unrewarded: 0, commonGuaranteed: true }];
      db.query("UPDATE rooms SET fight=? WHERE revision=?").run(JSON.stringify([fight]), revision);
      rooms.commit(
        revision,
        [{ hero, request: { id: "see", revision, prompt: fight.prompt, type: "recap" } }],
        456,
      );
      const rewards = required(live.update(open()) ?? undefined);
      const initial = Hero.read(required(open().seats[0]).slot).party(0);
      const originalXp = required(initial.xp[initial.vocation]);
      const panel = required(rewards.find((f) => f.kind === "results"));
      const xp = required(rewards.find((f) => f.kind === "award" && f.reward === "xp"));
      if (xp.kind !== "award") throw Error("Missing experience award");
      expect(xp.tick - panel.tick).toBe(2);
      expect(rewards.find((f) => f.kind === "message")?.tick).toBe(xp.tick);
      expect(rewards.at(-1)?.kind).toBe("awaitAdvance");
      expect(live.ready).toBeFalse();
      const rom = world.places.rom;
      const table = rom.file("data/pack_lv5/fi_me.bin");
      const glyphs = readGlyphs(table, rom.file("data/pack_lv5/fd_me.bin"));
      const font = { family: "Test", weight: 600, glyphs };
      const face = new SpeechFont(table, font);
      const textPanel = new Panel(rom, font, 1, "battle");
      function drawReward(batch: BattleFact[]) {
        const player = new BattlePlayer();
        for (const fact of batch) player.accept(fact);
        const state = required(player.state);
        const line = required(state.line);
        const wait = required(line.waiting);
        const draw = (tick: number) => {
          const picture = rewardPage(textPanel, face, state, tick);
          if (!picture) throw Error(`Missing reward text panel at tick ${tick}`);
          return picture;
        };
        expect(draw(line.tick + 3).letters).toHaveLength(0);
        const first = draw(line.tick + 5).letters;
        const letters = draw(wait).letters;
        expect(first.length).toBeGreaterThan(0);
        expect(first.length).toBeLessThan(letters.length);
        const complete = draw(wait + 40).letters;
        const marker = (age: number) => draw(wait + age).front[182 * 256 + 125];
        expect(marker(34)).not.toBe(0x3e3e3e);
        expect(marker(35)).toBe(0x3e3e3e);
        expect(marker(66)).toBe(0x3e3e3e);
        expect(marker(67)).not.toBe(0x3e3e3e);
        return { first, letters, complete };
      }
      const warm = drawReward([...finished, ...rewards]);
      const pending = open();
      const f = required(pending.fights[0]);
      const { payout } = required(
        previewRewards(pending, required(world.room.field.combat ?? undefined), f).result.participants[0],
      );
      expect(payout.items).toHaveLength(1);
      const drop = required(payout.items[0]);
      const beforeDrop = owned(Hero.read(required(pending.seats[0]).slot), drop.item);
      for (let language = 1; language <= 5; language++) {
        const words = rewardMessages(world, language, pending, f, 0);
        const held = words.item({ ...drop, recipient: 0 });
        const bag = words.item({ ...drop, recipient: "bag" });
        const extra = words.item({ ...drop, thief: 0 });
        expect(held).toHaveLength(2);
        expect(bag).toHaveLength(2);
        expect(extra).toHaveLength(1);
        expect(held[1]?.text === bag[1]?.text).toBeFalse();
        expect(words.gold(67).text.includes("67")).toBeTrue();
        for (const { text } of [words.gold(1), words.gold(67), ...held, ...bag, ...extra]) {
          expect(text.length > 3 && !/<[A-Z_]{2,}|<val_|<Cap>|\[[a-z]+\]/.test(text)).toBeTrue();
        }
      }
      using now = spyOn(performance, "now").mockReturnValue(1000);
      const advance = (ticks: number) => now.mockReturnValue(performance.now() + ticks * FRAME_MS);
      // Replay the same victory with and without the recap. A small award
      // reaches the loot pages directly, without the level and skill screens.
      function comparePages(experience: number, gold: number) {
        const room = open();
        const { round } = required(room.fights[0]).battle;
        round.experience = experience;
        round.gold = gold;
        const expected: ("xp" | "gold" | "item" | undefined)[] = ["item", undefined];
        if (gold) expected.unshift("gold");
        if (experience) expected.unshift("xp");
        const play = (fromRecap: boolean) => {
          const encounter = new Encounter(world, 1);
          const stream = fromRecap ? required(encounter.update(recap) ?? undefined) : [];
          advance(1 + encounter.remaining / FRAME_MS);
          return expected.map((reward, i) => {
            const batch = required(encounter.update(room) ?? undefined);
            stream.push(...batch);
            const awards = batch.flatMap((f) => (f.kind === "award" && f.amount ? [f.reward] : []));
            expect(awards).toEqual(reward ? [reward] : []);
            expect(batch.filter((f) => f.kind === "message")).toHaveLength(1);
            expect(batch.at(-1)?.kind).toBe("awaitAdvance");
            expect(encounter.update(room)).toEqual([]);
            const picture = drawReward(stream);
            advance(1 + encounter.remaining / FRAME_MS);
            expect(encounter.reward(1)).toEqual(i === expected.length - 1 ? { kind: "defer" } : undefined);
            return picture;
          });
        };
        expect(play(false)).toEqual(play(true));
      }
      comparePages(1, 67);
      comparePages(0, 67);
      comparePages(0, 0);
      const facts: BattleFact[] = [];
      function attach() {
        const decoder = new Decoder(new ArtReader(world.places.rom));
        const peer = new Browser(
          world,
          sessions,
          { hero, token, language: 1 },
          (data) => {
            if (typeof data !== "string") {
              // Check every paired display packet, just as the connected worker does.
              decoder.decode(data);
              return;
            }
            const msg = JSON.parse(data);
            if (msg.type === "battlePrompt" && msg.facts) facts.push(...msg.facts);
          },
          () => {
            throw Error("Unexpected disconnect");
          },
        );
        sessions.connect(peer);
        return peer;
      }
      // Press and release numbers can overtake the display frame while
      // the previous turn plays out, or immediately after a reconnect.
      let peer = attach(),
        number = 44;
      const press = (buttons: number) => {
        const packet = JSON.stringify({ type: "input", number: ++number, buttons });
        peer.receive(packet);
        peer.receive(packet);
        peer.receive(JSON.stringify({ type: "input", number: ++number, buttons: 0 }));
      };
      const confirmXp = () => {
        const restored = required(facts.find((f) => f.kind === "results"));
        const relative = (batch: BattleFact[], origin: number) =>
          batch
            .filter(
              (f) =>
                (f.kind === "award" && f.reward === "xp") ||
                f.kind === "message" ||
                f.kind === "awaitAdvance",
            )
            .map(({ tick, seq, ...event }) => ({ ...event, tick: tick - origin }));
        expect(relative(facts, restored.tick)).toEqual(relative(rewards, panel.tick));
        expect(facts.some((f) => f.kind === "roundEnd" || f.kind === "act")).toBeFalse();
        expect(drawReward(facts)).toEqual(warm);
        const current = Hero.read(required(open().seats[0]).slot).party(0);
        expect(current.xp[current.vocation]).toBe(originalXp);
        const wait = required(facts.find((f) => f.kind === "awaitAdvance"));
        const before = open();
        advance(wait.tick - 1);
        press(1);
        expect(open().cursor).toBe(before.cursor);
        expect(facts.at(-1)?.kind).toBe("awaitAdvance");
        advance(1.01);
        press(1);
      };
      confirmXp();
      expect(facts.some((f) => f.kind === "award" && f.reward === "level")).toBeTrue();
      advance(6);
      press(1);
      const menu = required(facts.findLast((f) => f.kind === "skillMenu"));
      const skill = required(menu.allocation?.skills[0]);
      const old = required(menu.allocation).remaining;
      advance(64);
      for (const buttons of [1, 64, 1, 2, 1]) press(buttons);
      expect(open().fights[0]?.rewards?.choices).toHaveLength(0);
      press(1);
      expect(open().fights[0]?.rewards?.choices).toEqual([{ seat: 0, member: 0, tree: skill.id, points: 1 }]);
      expect(facts.some((f) => f.kind === "skillEnd")).toBeTrue();
      peer.stop();
      facts.length = 0;
      peer = attach();
      confirmXp();
      advance(6);
      press(1);
      expect(facts.some((f) => f.kind === "skillStart")).toBeFalse();
      const gold = required(facts.find((f) => f.kind === "award" && f.reward === "gold"));
      expect(gold).toMatchObject({ amount: 67, recipient: -1 });
      for (let page = 0; page < 3; page++) {
        const line = required(facts.findLast((f) => f.kind === "message"));
        const wait = required(facts.findLast((f) => f.kind === "awaitAdvance"));
        expect(wait.tick).toBeGreaterThan(line.tick);
        expect(facts.filter((f) => f.kind === "message")).toHaveLength(page + 2);
        drawReward(facts);
        const count = facts.length;
        press(1);
        expect(facts).toHaveLength(count);
        expect(open().fights[0]?.rewards?.choices).toHaveLength(1);
        advance(wait.tick - line.tick + 3);
        // A packet ignored before the deadline stays stale after it.
        peer.receive(JSON.stringify({ type: "input", number: number - 1, buttons: 1 }));
        expect(facts).toHaveLength(count);
        expect(owned(Hero.read(required(open().seats[0]).slot), drop.item)).toBe(beforeDrop);
        press(1);
      }
      expect(facts.filter((f) => f.kind === "award" && f.reward === "item")).toMatchObject([
        { amount: 1, item: drop.item, monster: drop.monster, recipient: -1 },
      ]);
      const room = open();
      expect(Hero.read(required(room.seats[0]).slot).gold).toBe(9999999);
      expect(owned(Hero.read(required(room.seats[0]).slot), drop.item)).toBe(beforeDrop + 1);
      expect(room.fights[0]).toBeUndefined();
      const member = Hero.read(required(room.seats[0]).slot).party(0);
      expect(member.xp[member.vocation]).toBe(originalXp + xp.amount);
      expect(member.skillPoints[skill.id]).toBe(skill.points + 1);
      expect(member.remainingSkillPoints).toBe(old - 1);
      peer.stop();
    } finally {
      sessions.stop();
      db.close();
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL)(
  "a browser keeps its command revision across room updates and replays accepted turn and flee receipts",
  () => {
    const world = loadWorld(DQIX_ROM, DQIX_STORY_TRIAL);
    const db = openDatabase(":memory:");
    const rooms = new Rooms(db, world.room);
    const sessions = new Sessions(rooms);
    try {
      const accounts = new Accounts(db);
      for (const type of ["submitTurn", "flee"] as const) {
        const account = accounts.provision();
        const hero = required(accounts.create(account.id)).id;
        const token = required(accounts.signIn(account.code) ?? undefined);
        expect(
          create(world, rooms, hero, 1, {
            ...required(creation(world, hero, 1).defaults[0]).initial,
            type: "createHero",
            id: crypto.randomUUID(),
            revision: hero,
            name: [6],
          }).reason,
        ).toBeUndefined();
        const { revision } = required(rooms.open(hero));
        const start = required(
          rooms.commit(
            revision,
            [
              {
                hero,
                request: {
                  type: "field",
                  id: "skip",
                  revision,
                  choice: 0,
                  action: { kind: "skip", stage: "before" },
                },
              },
            ],
            123,
          ),
        ).room;
        const seat = required(start.seats[0]);
        const trip = required(seat.trip ?? undefined);
        const fight = required(start.fights[0]);
        // Give each source a recognizable value in this projection only.
        trip.random.seed = 1827364501;
        trip.field.hi = 1827364502;
        trip.field.lo = 1827364503;
        const { encounter, round } = fight.battle;
        encounter.seeds = { public: "abcdef012301", battle: "abcdef012302", field: 1827364504 };
        round.publicSeed = "abcdef012303";
        round.battleSeed = "abcdef012304";
        const privateValues = [
          trip.random.seed,
          trip.field.hi,
          trip.field.lo,
          ...Object.values(encounter.seeds),
          round.publicSeed,
          round.battleSeed,
        ];
        const decoder = new Decoder(new ArtReader(world.places.rom));
        const replies: ActionReply[] = [],
          updates: BattleUpdate[] = [];
        const peer = new Browser(
          world,
          sessions,
          { hero, token, language: 1 },
          (data) => {
            const text = typeof data === "string" ? data : JSON.stringify(decoder.decode(data));
            for (const value of privateValues) expect(text.includes(String(value))).toBeFalse();
            if (typeof data !== "string") return;
            const msg: BattleUpdate | ActionReply | { type: "other" } = JSON.parse(data);
            if (msg.type === "battlePrompt") updates.push(msg);
            if (msg.type === "actionReply") replies.push(msg);
          },
          () => {
            throw Error("Unexpected disconnect");
          },
        );
        using now = spyOn(performance, "now").mockReturnValue(1000);
        peer.present(start, seat);
        expect(updates[0]?.facts?.[0]?.kind).toBe("begin");
        const offered = () => required(updates.at(-1)?.prompt ?? undefined);
        const initial = offered().revision;
        fight.prompt++;
        peer.present(start, seat);
        expect(offered().revision).toBe(initial);
        required(round.actors[0]).mp++;
        peer.present(start, seat);
        expect(offered().revision).not.toBe(initial);
        sessions.connect(peer);
        const prompt = offered();
        const id = crypto.randomUUID();
        const request = JSON.stringify({
          type,
          id,
          revision: prompt.revision,
          ...(type === "submitTurn" && {
            commands: prompt.order.map((member) => ({
              member,
              kind: "attack",
              target: required(prompt.enemies[0]).id,
            })),
          }),
        });
        const deadline = 1000 + commandTick(required(updates[0]?.facts ?? undefined)) * FRAME_MS;
        const before = required(rooms.open(hero));
        now.mockReturnValue(deadline - 1);
        const row = { kind: "setLineup", member: 0, row: "back" };
        for (const packet of [
          JSON.stringify({ type: "menu", action: row, id, revision: prompt.revision }),
          JSON.stringify({ type: "battleMenu", page: "examine", id, revision: prompt.revision }),
          request,
        ]) {
          peer.receive(packet);
          expect(replies.pop()).toEqual({ type: "actionReply", id, reason: "stale" });
          expect(rooms.receipt(hero, id)).toBeUndefined();
          const blocked = required(rooms.open(hero));
          expect(blocked.cursor).toBe(before.cursor);
          expect(blocked.fights).toEqual(before.fights);
        }
        now.mockReturnValue(deadline);
        peer.receive(request);
        const cursor = required(rooms.open(hero)).cursor;
        expect(replies).toEqual([{ type: "actionReply", id }]);
        peer.receive(request);
        expect(replies).toEqual([
          { type: "actionReply", id },
          { type: "actionReply", id },
        ]);
        expect(required(rooms.open(hero)).cursor).toBe(cursor);
        peer.stop();
        peer.receive(request);
        expect(replies).toHaveLength(2);
        if (type !== "submitTurn") continue;

        // A cancelled timer may already be in the event queue. Invoke the
        // callback ourselves and check it cannot send even a stale request.
        using timers = spyOn(globalThis, "setTimeout");
        using requests = spyOn(sessions, "receive");
        const attach = () => {
          const browser = new Browser(
            world,
            sessions,
            { hero, token, language: 1 },
            (message) => {
              if (typeof message !== "string") return;
              const event = JSON.parse(message);
              if (event.type === "actionReply") replies.push(event);
            },
            (code) => expect(code).toBe(4002),
          );
          sessions.connect(browser);
          return browser;
        };
        const battle = required(rooms.open(hero));
        const first = required(battle.seats[0]);
        const pending = required(battle.fights[0]);
        expect(pending.phase).toBe("recap");
        const active = attach();
        const scheduled = () => {
          timers.mockClear();
          active.present(battle, first);
          const [wake, delay] = required(timers.mock.calls.at(-1));
          expect(delay).toBeGreaterThan(0);
          return wake;
        };
        const beforeJoin = scheduled();
        const guest = {
          ...structuredClone(first),
          hero: "guest",
          home: { map: first.map, x: first.x, trip: null, party: 2, leader: 0, companions: [], world: "" },
        };
        battle.seats.push(guest);
        // Being in a Visit alone still leaves only one owner in this fight.
        requests.mockImplementationOnce(() => {});
        const due = scheduled();
        due();
        due();
        expect(requests.mock.calls).toHaveLength(1);
        expect(JSON.parse(String(requests.mock.calls[0]?.[1]))).toMatchObject({
          type: "recap",
          prompt: pending.prompt,
        });
        requests.mockClear();
        const inVisit = scheduled();
        enterFight(battle, pending, guest, world.battle, pending.prompt + 1);
        timers.mockClear();
        active.present(battle, first);
        expect(timers.mock.calls).toHaveLength(0);
        beforeJoin();
        inVisit();
        expect(requests.mock.calls).toHaveLength(0);
        // Reload the saved solo recap and reconnect before it finishes.
        const solo = required(rooms.open(hero));
        active.present(solo, required(solo.seats[0]));
        const disconnected = required(timers.mock.calls.at(-1))[0];
        const resumed = attach();
        const late = required(timers.mock.calls.at(-1))[0];
        now.mockReturnValue(100000);
        // A replaced owner cannot recover a receipt or vote after unlock.
        active.receive(request);
        expect(replies).toHaveLength(2);
        expect(required(rooms.open(hero)).cursor).toBe(cursor);
        disconnected();
        expect(requests.mock.calls).toHaveLength(0);
        resumed.receive(JSON.stringify({ type: "input", number: 1, buttons: 1 }));
        expect(requests.mock.calls).toHaveLength(1);
        late();
        expect(requests.mock.calls).toHaveLength(1);
        expect(required(rooms.open(hero)).fights[0]?.phase).toBe("command");
        resumed.stop();
      }
    } finally {
      sessions.stop();
      db.close();
    }
  },
  30000,
);
