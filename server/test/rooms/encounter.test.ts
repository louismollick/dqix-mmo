import { expect, test } from "bun:test";
import { ArtReader } from "@dqix/wire/art";
import type { BattleUpdate } from "@dqix/wire/battle";
import type { BattleFact } from "@dqix/wire/battle-events";
import { type ActionReply, FRAME_MS } from "@dqix/wire/messages";
import { Decoder } from "@dqix/wire/stream";
import { fightView, previewRewards } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import { BattlePlayer } from "../../../client/src/game/battle/player.ts";
import { BattleScene } from "../../../client/src/game/battle/scene.ts";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { battlePrompt } from "../../src/battle.ts";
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
      const foe = required(begin.actors.find((a) => a.slot >= 192));
      expect(foe.alive).toBeTrue();
      expect(Object.keys(foe).sort()).toEqual([
        "alive",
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
      const view = fightView(required(room.fights[0]), 0);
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
      const hits = required(next.fights[0]).battle.events.flatMap((e) =>
        e.targets.filter((t) => t.id >= 192).flatMap((t) => t.results),
      );
      for (const hit of hits) Object.assign(hit, { privateValue: 456 });
      const recap = required(stream.update(next) ?? undefined);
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
      const reconnect = new Encounter(world, 1);
      const replay = new BattlePlayer();
      for (const fact of reconnect.update(next) ?? []) replay.accept(fact);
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
    } finally {
      db.close();
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_STORY_TRIAL)(
  "a browser confirms a skill choice once and cannot spend it again after reconnect",
  async () => {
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
      const pending = open();
      const f = required(pending.fights[0]);
      const { payout } = required(
        previewRewards(pending, required(world.room.field.combat ?? undefined), f).result.participants[0],
      );
      expect(payout.items).toHaveLength(1);
      const drop = required(payout.items[0]);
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
      const noXp = open();
      required(noXp.fights[0]).battle.round.experience = 0;
      const reconnect = new Encounter(world, 1);
      const firstPage = required(reconnect.update(noXp) ?? undefined);
      expect(firstPage.some((f) => f.kind === "award" && f.reward === "gold")).toBeTrue();
      expect(firstPage.at(-1)?.kind).toBe("awaitAdvance");
      expect(reconnect.update(noXp)).toEqual([]);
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
      expect(facts.some((f) => f.kind === "award" && f.reward === "xp")).toBeTrue();
      press(1);
      expect(facts.some((f) => f.kind === "award" && f.reward === "level")).toBeTrue();
      await Bun.sleep(100);
      press(1);
      const menu = required(facts.findLast((f) => f.kind === "skillMenu"));
      const skill = required(menu.allocation?.skills[0]);
      const old = required(menu.allocation).remaining;
      await Bun.sleep(64 * FRAME_MS);
      for (const buttons of [1, 64, 1, 2, 1]) press(buttons);
      expect(open().fights[0]?.rewards?.choices).toHaveLength(0);
      press(1);
      expect(open().fights[0]?.rewards?.choices).toEqual([{ seat: 0, member: 0, tree: skill.id, points: 1 }]);
      expect(facts.some((f) => f.kind === "skillEnd")).toBeTrue();
      peer.stop();
      facts.length = 0;
      peer = attach();
      press(1);
      await Bun.sleep(100);
      press(1);
      expect(facts.some((f) => f.kind === "skillStart")).toBeFalse();
      const gold = required(facts.find((f) => f.kind === "award" && f.reward === "gold"));
      expect(gold).toMatchObject({ amount: 67, recipient: -1 });
      for (let page = 0; page < 3; page++) {
        const line = required(facts.findLast((f) => f.kind === "message"));
        const wait = required(facts.findLast((f) => f.kind === "awaitAdvance"));
        expect(wait.tick).toBeGreaterThan(line.tick);
        expect(facts.filter((f) => f.kind === "message")).toHaveLength(page + 1);
        const count = facts.length;
        press(1);
        expect(facts).toHaveLength(count);
        expect(open().fights[0]?.rewards?.choices).toHaveLength(1);
        await Bun.sleep((wait.tick - line.tick + 3) * FRAME_MS);
        press(1);
      }
      expect(facts.filter((f) => f.kind === "award" && f.reward === "item")).toMatchObject([
        { amount: 1, item: drop.item, monster: drop.monster, recipient: -1 },
      ]);
      const room = open();
      expect(Hero.read(required(room.seats[0]).slot).gold).toBe(9999999);
      expect(room.fights[0]).toBeUndefined();
      const member = Hero.read(required(room.seats[0]).slot).party(0);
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
      }
    } finally {
      sessions.stop();
      db.close();
    }
  },
  30000,
);
