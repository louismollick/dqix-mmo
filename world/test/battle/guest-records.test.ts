import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import { advance, joint, resolve, start, wait } from "../../src/battle/battle.ts";
import { settle } from "../../src/battle/rewards.ts";
import { rules as loadRules } from "../../src/battle/tables.ts";
import { required } from "../../src/battle/types.ts";
import { Hero } from "../../src/hero.ts";
import { probe } from "./probe.ts";

// The original linked consoles were stopped at ProcessCombatTurn. Stage
// the same orders and battle conditions, with distinct nonzero counters.
type Turn = {
  acts?: number[];
  seed: number;
  hp?: number;
  charge?: boolean;
  weak?: number;
  revive?: number;
  negative?: number;
  poison?: number;
  rate?: number;
  full?: boolean;
  omit?: number;
  escape?: boolean;
};
const dir = process.env.DQIX_JOINED_TRIAL;
if (!dir) test.skip("linked battle records", () => {});
else {
  const folder = `${dir}/../split-records-2`;
  const rom = read(process.env.DQIX_ROM ?? "");
  const p = probe(read(new URL("../../build/rules.wasm", import.meta.url)), true);
  const game = new Rom((i, n) => rom.subarray(i, i + n));
  const lib = loadRules(
    game,
    p.code,
    JSON.parse(read(new URL("../../build/rules.json", import.meta.url), "utf8")),
  );
  const input: {
    cards: string[];
    lead: number;
    spans: [number, number][];
    totals: [number, number][];
    rows: { name: string; owner: number; turns: Turn[] }[];
  } = JSON.parse(read(`${folder}/inputs.json`, "utf8"));
  const observed: {
    checked: string[];
    monsters: string;
    book: { checked: string[]; rage: number; dead: boolean; defeated: boolean }[];
  }[][] = JSON.parse(read(`${folder}/observed.json`, "utf8"));
  const { cards, lead, spans, totals, rows } = input;
  const checked = (bytes: ArrayLike<number>, fields = spans) =>
    fields.map(([a, n]) => Buffer.from(bytes).toString("hex", a, a + n));
  test("all paired record trials are present", () => {
    expect(rows).toHaveLength(22);
    expect(totals).toHaveLength(8);
    expect(new Set(rows.filter((r) => r.turns.some((t) => t.escape)).map((r) => r.owner))).toEqual(
      new Set([0, 1]),
    );
    expect(observed).toHaveLength(rows.length);
  });
  for (const [i, { name, owner, turns }] of rows.entries())
    test(`linked records ${name}`, () => {
      const recorded = required(observed[i]);
      const heroes = cards.map((card) => Hero.read(Buffer.from(card, "base64")));
      const rules = { ...lib, battle: Buffer.from(lib.battle) };
      let at = 4;
      while ((rules.battle.readUInt16LE(at) & 32767) !== lead) at += 132;
      const item = rules.battle.readUInt16LE(at + 4);
      if (turns.some((t) => t.full)) {
        const h = required(heroes[1]);
        h.bag.ids[0] = item;
        h.bag.counts[0] = 99;
        h.held(0).fill(item);
      }
      let b = start(
        rules,
        heroes,
        {
          lead,
          owner,
          groups: [{ monster: lead, count: 1 }],
          script: null,
          surprise: 0,
          fixedStats: true,
          seeds: { battle: "1", public: "1", field: 1 },
        },
        undefined,
        [3],
      );
      for (const [j, t] of turns.entries()) {
        if (t.rate) {
          rules.battle[at + 2] = t.rate;
          rules.battle[at + 3] = 0;
        }
        const foe = required(b.round.actors[4]);
        if (t.hp !== undefined) foe.hp = t.hp;
        if (t.poison) {
          foe.status |= t.poison;
          foe.statusTypes = 2;
        }
        b.round.battleSeed = t.seed.toString(16);
        b.choices = b.party.members.map(({ id: member }, k) => {
          const a = required(b.round.actors[k]);
          if (t.charge && t.omit !== member) a.actionFlags |= 1 << 27;
          if (t.weak === member) a.hp = 1;
          if (t.negative !== undefined && t.negative !== member) a.status |= 1;
          if (t.revive === member) {
            a.status = 0;
            a.hp = 900;
          }
          if (t.escape) return { member, kind: "flee" };
          const id = required(required(t.acts)[member]);
          if (id === 3) return { member, kind: "defend" };
          if (id === 1) return { member, kind: "attack", target: 192 };
          return { member, kind: t.rate ? "ability" : "coup", target: 192, id };
        });
        if (t.omit !== undefined)
          expect(() => joint(b, 0, required(b.party.members[3]).joint, 192)).toThrow();
        b = resolve(rules, JSON.parse(JSON.stringify(b)));
        while (wait(b).kind === "action") b = advance(b);
        for (const [seat, book] of [b.party, ...b.guests].entries()) {
          const frame = required(required(recorded[seat]).book[j]);
          expect(checked(book.records)).toEqual(frame.checked);
          expect(!required(b.round.actors[3]).hp).toBe(frame.dead);
          expect(!required(b.round.actors[4]).hp).toBe(frame.defeated);
          expect(required(b.round.actors[4]).rageTarget & 65535).toBe(frame.rage);
        }
      }
      const out = settle(rules, JSON.parse(JSON.stringify(b)), heroes, () => {});
      for (const [seat, { hero }] of out.participants.entries()) {
        const saved = Hero.read(hero.seal()),
          ref = required(recorded[seat]);
        // Include both widths of the battle, wipe, escape attempt and successful escape counters.
        expect(checked(saved.records.subarray(60), [...spans, ...totals])).toEqual(ref.checked);
        // WriteSaveData ran before the victory panel added its defeat and drop
        // entries. Theft was already saved at the end of the turn.
        const book = seat ? required(b.guests[seat - 1]) : b.party;
        expect(Buffer.from(book.monsters).toString("hex") === ref.monsters).toBeTrue();
        if (out.result.outcome !== "victory")
          expect(Buffer.from(saved.monsters).toString("hex") === ref.monsters).toBeTrue();
      }
    });
}
