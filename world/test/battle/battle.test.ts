import { describe, expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { Rom, view } from "@dqix/rom/rom";
import { B, member, object } from "../../src/battle/arena.ts";
import { advance, type Battle, choose, flee, resolve, start, wait } from "../../src/battle/battle.ts";
import { actions } from "../../src/battle/events.ts";
import { experience, loot, settle } from "../../src/battle/rewards.ts";
import { rules } from "../../src/battle/tables.ts";
import type { Choice, Encounter } from "../../src/battle/types.ts";
import { required } from "../../src/battle/types.ts";
import { earned } from "../../src/collection.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { battleQuests } from "../../src/script.ts";
import { next, probe } from "./probe.ts";

type Image = {
  battle: string;
  address: number;
  records: string;
  actors: { id: number; stats: string; actor: string; member: string }[];
};
type Fixture = {
  input: {
    heroes: string[];
    encounter: Encounter;
    commands: Choice[][];
    allocations?: { seat: number; member: number; tree: number; points: number }[];
  };
  expected: {
    public: [string, string][];
    turns: { before: Image; after: Image; draws: [string, string][]; camera: [string, string][] }[];
    gold: number;
    xp: number[];
    home: string[];
    field: [number, string, "other" | "loot"][];
    dropDraws: number[];
  };
};
const concurrent = new Set([
  "PickFieldEncounterGroup_02073ec4",
  "func_02073fdc",
  "LoadPartyLineupScene_ov026_021dc440",
  "TurnEnemiesTowardCamera_ov026_021daec8",
  "func_ov000_021663a0",
  "func_02078e60",
  "UpdateFieldMonsterSpawn_020733d8",
  "UpdateCamera_0202e0a4",
  "InitNPC_020404c0",
  "InitNPCSprite_0203c794",
  "UpdateFieldItemSpots_0208ec78",
  "SpawnBeffParticles_02055f5c",
  "InitBeffParticle_02058d40",
  "PickLoadingSlimeColor_020de0ec",
]);
const decode = (s: string) => Buffer.from(s, "hex");
function equal(a: Buffer, b: Buffer, what: string) {
  if (a.length !== b.length) throw Error(`Size of ${what}`);
  const i = a.findIndex((v, i) => v !== b[i]);
  if (i !== -1) throw Error(`${what} +${i.toString(16)}: ${a[i]} expected ${b[i]}`);
}
function reload(b: Battle): Battle {
  return JSON.parse(JSON.stringify(b));
}

// Translate links in declared pointer fields only. Bytes not written by the
// turn (including the gaps between messages) retain their original contents.
function project(p: ReturnType<typeof probe>, before: Image, after: Image, b: Battle) {
  const mem = p.mem,
    actual = decode(before.battle),
    expected = decode(after.battle);
  const res = Buffer.from(mem.subarray(B, B + actual.length));
  const links = [0x8e58];
  for (const [start, count, stride, offsets] of [
    [0x6060, 20, 40, [16, 20]],
    [0x6380, 20, 52, [16, 20, 48]],
    [0x6790, 20, 36, [0, 4, 8, 32]],
    [0x6a60, 20, 36, [8, 32]],
    [0x20, 72, 52, [16, 20, 48]],
    [0xec0, 136, 36, [0, 4, 8, 32]],
    [0x21e0, 360, 36, [8, 32]],
    [0x5480, 252, 8, [4]],
    [0x821c, 72, 40, [16, 20]],
  ] as const)
    for (let j = 0; j < count; j++) for (const o of offsets) links.push(start + j * stride + o);
  for (const q of links) {
    const x = res.readUInt32LE(q);
    if (x >= B && x < B + res.length) res.writeUInt32LE(x - B + before.address, q);
  }
  for (let i = 0; i < actual.length; i++) if (p.writes[i]) actual[i] = res.readUInt8(i);
  equal(actual, expected, "battle");
  const records = decode(before.records);
  for (const [j, v] of p.records.entries()) if (v !== b.round.records[j]) records[j] = v;
  equal(records, decode(after.records), "battle records");
  for (const [j, t] of after.actors.entries()) {
    const i =
      t.id >= 192 ? b.party.members.length + t.id - 192 : b.party.members.findIndex((x) => x.id === t.id);
    const obj = object(i),
      stats = mem.readUInt32LE(obj + 0x138);
    equal(mem.subarray(stats, stats + 162), decode(t.stats), "stats");
    const prev = required(before.actors[j]);
    if (t.id < 192) {
      const data = decode(prev.member);
      data.set(mem.subarray(stats, stats + 162), 0x94);
      data.set(mem.subarray(member(i) + 0x454, member(i) + 0x464), 0x454);
      equal(data, decode(t.member), "member");
    } else equal(mem.subarray(obj + 0x17c, obj + 0x18e), decode(t.actor).subarray(0x17c, 0x18e), "enemy");
  }
}

const dir = process.env.DQIX_BATTLE_TRIAL;
if (!dir) test.skip("standalone battle recordings", () => {});
else
  describe("standalone battle rules", () => {
    const rom = read(process.env.DQIX_ROM ?? "");
    const wasm = read(new URL("../../build/rules.wasm", import.meta.url));
    const slots: number[] = JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8"));
    const p = probe(wasm),
      cartridge = new Rom((i, n) => rom.subarray(i, i + n)),
      lib = rules(cartridge, p.code, slots);
    const review = process.env.DQIX_REVIEW_TRIAL;
    type Result = Pick<ReturnType<typeof settle>["participants"][number], "events" | "gold">;
    const settlement: Record<string, Result[]> | undefined =
      review && JSON.parse(read(`${review}/settlement.json`, "utf8"));
    // The old standalone traces stopped at a shared random helper. The review
    // traces resolve its callers and separately prove selection from contact.
    const callers: Record<string, string[]> | undefined =
      review && JSON.parse(read(`${review}/field-callers.json`, "utf8"));
    const contacts: { name: string; field: [number, string][] }[] = review
      ? JSON.parse(read(`${review}/contacts.json`, "utf8"))
      : [];
    const quest = battleQuests((n) => view(cartridge.file(`data/scenario/quest_btl_${n}.stb`)));
    const plain = { ...lib, code: new WebAssembly.Module(wasm) };
    for (const k of ["ivor", "guard", "leaf", "toxic", "fin2", "guest"]) {
      const { input, expected }: Fixture = JSON.parse(read(`${dir}/${k}.json`, "utf8"));
      const heroes = input.heroes.map((s) => Hero.read(decode(s)));
      const begin = () => start(lib, heroes, input.encounter, p.attach);
      const command = (b: Battle, c: Choice) => choose(lib, b, heroes.length === 1 ? 0 : c.member, c);
      test(`${k} from encounter through last turn`, () => {
        let b = begin();
        expect(p.draws).toEqual(expected.public);
        for (const [i, t] of expected.turns.entries()) {
          for (const a of t.before.actors) {
            const idx =
              a.id >= 192
                ? b.party.members.length + a.id - 192
                : b.party.members.findIndex((x) => x.id === a.id);
            const stats = p.mem.readUInt32LE(object(idx) + 0x138);
            const pre = Buffer.from(p.mem.subarray(stats, stats + 162));
            equal(pre, decode(a.stats), "before stats");
          }
          for (const c of required(input.commands[i])) b = reload(command(b, c));
          const after = resolve(lib, b, p.attach);
          expect(p.draws).toEqual(t.draws);
          project(p, t.before, t.after, b);
          expect(after.events).toEqual(actions(decode(t.after.battle), 0, t.after.address));
          const raw = decode(t.after.battle),
            round = after.round;
          expect(round.records).toEqual(Array.from(p.records));
          expect(round.turns).toBe(raw.readUInt32LE(0x8e20));
          expect(round.lastDefeated).toBe(raw.readInt16LE(0x8e04));
          expect(round.battleSeed).toBe(raw.readBigUInt64LE().toString(16));
          expect(round.publicSeed).toBe(b.round.publicSeed);
          for (const [j, g] of round.groups.entries())
            expect(g.sizeAndLiving).toBe(raw.readUInt8(0x81be + j * 24));
          for (const [j, d] of round.defeated.entries()) {
            const at = 0x8d66 + j * 10;
            expect(d.count).toBe((raw.readUInt16LE(at) >>> 3) & 2047);
            expect(d.listEntry).toBe(raw.readUInt16LE(at + 4));
          }
          for (const [j, d] of round.kills.entries()) {
            const at = 0x5c60 + j * 64;
            expect(d.action).toBe(raw.readUInt16LE(at + 20));
            expect(d.attacker).toBe(raw.readInt16LE(at + 18));
            expect(d.monster).toBe(raw.readUInt16LE(at + 16));
            expect(d.hpRatio).toBe(raw.readFloatLE(at + 32));
          }
          for (const tActor of t.after.actors) {
            const i =
              tActor.id < 192
                ? b.party.members.findIndex((m) => m.id === tActor.id)
                : b.party.members.length + tActor.id - 192;
            const a = required(round.actors[i]),
              raw = decode(tActor.stats);
            expect([a.hp, a.mp, a.attack, a.agility, a.status, a.effectFlags, a.letter]).toEqual([
              raw.readUInt16LE(),
              raw.readUInt16LE(2),
              raw.readUInt16LE(8),
              raw.readUInt16LE(12),
              raw.readUInt32LE(20),
              raw.readUInt32LE(28),
              raw.readUInt8(37),
            ]);
            expect(a.durations).toEqual(Array.from(raw.subarray(92, 127)));
            if (a.enemy) {
              expect(a.enemy.rage).toBe(decode(tActor.actor).readUInt8(0x17f));
              expect(a.enemy.rageFlags).toBe(decode(tActor.actor).readUInt32LE(0x180));
              expect(a.enemy.dead).toBe(decode(tActor.actor).readUInt8(0x17d));
              expect(a.enemy.monster).toBe(decode(tActor.actor).readUInt16LE(2));
            } else
              expect(a.held).toEqual(
                Array.from({ length: 8 }, (_, j) => decode(tActor.member).readInt16LE(0x454 + 2 * j)),
              );
          }
          b = after;
          while (wait(b).kind === "action") b = reload(advance(b));
          for (const [draw, caller] of t.camera) {
            expect(caller).toBe("StartActorTargetCamera_ov000_0216e678");
            b.round.battleSeed = next(b.round.battleSeed);
            expect(b.round.battleSeed).toBe(draw);
          }
        }
        expect(b.result?.outcome).toBe("victory");
        expect(b.result).toEqual({
          outcome: "victory",
          turns: expected.turns.length,
          lead: input.encounter.lead,
          script: input.encounter.script,
        });
        expect(b.round.gold).toBe(expected.gold);
        expect(experience(lib, b)).toEqual(b.party.members.map((m) => required(expected.xp[m.id])));
        // These unit fixtures start with a selected encounter. Check the
        // entire generator sequence, including the draws before the turn.
        const sources = callers && required(callers[k]);
        const selection = contacts.find((c) => c.name === k)?.field ?? [];
        const selected: typeof selection = [];
        if (sources) expect(sources.length).toBe(expected.field.length);
        let field = input.encounter.seeds.field;
        const trace: [number, string][] = [];
        for (const [i, [, , phase]] of expected.field.entries()) {
          if (phase === "loot") break;
          field = Number((BigInt(field) * 1103515245n + 12345n) & 0xffffffffn);
          trace.push([field, "other"]);
          if (!sources) continue;
          const caller = required(sources[i]);
          if (
            caller === "RollSurpriseSide_ov017_021970a0" ||
            caller === "RollScriptedBattleId_ov017_021b8a34"
          )
            selected.push([field, caller]);
          else if (!concurrent.has(caller)) throw Error(`Unexpected field draw by ${caller}`);
        }
        expect(selected).toEqual(selection);
        const rolled = loot(lib, b, field);
        for (const state of rolled.rolls) {
          if (sources) expect(sources[trace.length]).toBe("RollBattleDrops_ov023_021f454c");
          trace.push([state, "loot"]);
        }
        expect(trace).toEqual(expected.field.map(([seed, , phase]) => [seed, phase]));
        expect(rolled.rolls).toEqual(expected.dropDraws);
        // Replay the other field users before settling, as above.
        const previous = heroes.map((h) => h.seal());
        const finished = { ...b, encounter: { ...b.encounter, seeds: { ...b.encounter.seeds, field } } };
        const { participants } = settle(lib, finished, heroes, quest, {
          month: 1,
          day: 1,
          choices: input.allocations ?? [],
        });
        if (settlement)
          expect(participants.map(({ events, gold }) => ({ events, gold }))).toEqual(required(settlement[k]));
        // Original quicksaves bracket settlement. Only the leader's level and XP
        // were staged after the final turn, before the original split the XP.
        if (review && settlement && k === "fin2")
          for (const key of ["cap99", "cap39"]) {
            const card = read(`${review}/${key}-start.sav`);
            const source = Hero.read(card.subarray(slotSize));
            const leader = source.party(0);
            const variant = reload(finished);
            required(variant.party.members[0]).level = required(leader.levels[leader.vocation]);
            const choices: NonNullable<Fixture["input"]["allocations"]> = JSON.parse(
              read(`${review}/${key}.json`, "utf8"),
            ).choices;
            // This variant deliberately starts settlement from a different reference card.
            variant.revisions = [source.revision];
            const result = settle(lib, variant, [source], quest, { month: 1, day: 1, choices });
            const { hero, events, gold } = required(result.participants[0]);
            expect([{ events, gold }]).toEqual(required(settlement[key]));
            const original = Hero.read(read(`${review}/${key}-settled.sav`).subarray(slotSize));
            expect(earned(hero).bytes).toEqual(earned(original).bytes);
          }
        expect(heroes.map((h) => h.seal())).toEqual(previous);
        for (const [seat, { hero }] of participants.entries()) {
          const actual = Hero.read(hero.seal()),
            home = Hero.read(decode(required(expected.home[seat])));
          expect(actual.gold).toBe(home.gold);
          expect(actual.bag).toEqual(home.bag);
          expect(actual.importantBag).toEqual(home.importantBag);
          expect(actual.equipmentBag).toEqual(home.equipmentBag);
          expect(actual.monsters).toEqual(home.monsters);
          for (const [i] of actual.order.entries()) {
            const m = actual.party(i),
              ref = home.party(i);
            expect(m.xp).toEqual(ref.xp);
            expect(m.levels).toEqual(ref.levels);
            expect(m.skillPoints).toEqual(ref.skillPoints);
            expect(m.skills.bytes).toEqual(ref.skills.bytes);
            expect(m.spells.bytes).toEqual(ref.spells.bytes);
            expect(m.seedBonuses).toEqual(ref.seedBonuses);
            expect(m.remainingSkillPoints).toBe(ref.remainingSkillPoints);
            expect(actual.held(i)).toEqual(home.held(i));
            expect(m.stat("hp")).toBe(ref.stat("hp"));
            expect(m.stat("mp")).toBe(ref.stat("mp"));
            expect(m.status.bytes).toEqual(ref.status.bytes);
          }
          for (const [at, n] of [
            [8, 3],
            [0x26, 2],
            [0x3c, 3],
            [0x44, 4],
          ] as const) {
            const counter = (h: Hero) => Buffer.from(h.records).readUIntLE(60 + at, n);
            expect(counter(actual)).toBe(counter(home));
          }
        }
      });
      test(`${k} without presentation draws, with and without JSON restore`, () => {
        let b = begin(),
          live = start(plain, heroes, input.encounter);
        let seed = b.round.battleSeed;
        expect(live).toEqual(b);
        let pub = input.encounter.seeds.public;
        for (const [s] of p.draws) {
          pub = next(pub);
          expect(s).toBe(pub);
        }
        expect(b.round.publicSeed).toBe(pub);
        for (const choices of input.commands) {
          for (const c of choices) {
            b = reload(command(b, c));
            live = command(live, c);
          }
          b = resolve(lib, b, p.attach);
          live = resolve(plain, live);
          for (const [draw] of p.draws) {
            seed = next(seed);
            expect(draw).toBe(seed);
          }
          expect(b.round.battleSeed).toBe(seed);
          expect(b.round.publicSeed).toBe(pub);
          while (wait(b).kind === "action") {
            b = reload(advance(b));
            live = advance(live);
          }
          expect(b).toEqual(reload(live));
        }
        expect(b.result?.outcome).toBe("victory");
        let field = input.encounter.seeds.field;
        const rolled = loot(lib, b, field);
        for (const state of rolled.rolls) {
          field = Number((BigInt(field) * 1103515245n + 12345n) & 0xffffffffn);
          expect(state).toBe(field);
        }
        expect(rolled.seed).toBe(field);
        expect(loot(plain, live, input.encounter.seeds.field)).toEqual(rolled);
      });
      if (k === "guard")
        test("refuse stale and foreign choices, detect a corrupted save and an omitted input", () => {
          const b = begin(),
            c = required(required(input.commands[0])[0]);
          expect(() => choose(lib, b, 1, c)).toThrow();
          expect(() => command(command(b, c), c)).toThrow();
          const changed = reload(command(b, c));
          changed.round.battleSeed = "0";
          resolve(lib, changed, p.attach);
          expect(p.draws).not.toEqual(required(expected.turns[0]).draws);
          expect(() =>
            start(lib, heroes, input.encounter, (g, m) => {
              const mark = p.attach(g, m);
              return (at, n) => {
                if (at !== 0xb0200) mark(at, n);
              };
            }),
          ).not.toThrow();
          expect(() =>
            resolve(lib, command(b, c), (g, m) => {
              const mark = p.attach(g, m);
              return (at, n) => {
                if (at !== 0xb0200) mark(at, n);
              };
            }),
          ).toThrow("Missing rule input");
          const surprise = start(lib, heroes, { ...input.encounter, surprise: 1 }, p.attach);
          expect(flee(lib, surprise, p.attach).result?.outcome).toBe("escaped");
        });
    }
  });
