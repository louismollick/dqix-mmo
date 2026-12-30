import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { Rom } from "@dqix/rom/rom";
import { arena, B, object } from "@dqix/world/battle/arena";
import { type Battle, choose, resolve, start, suspend } from "@dqix/world/battle/battle";
import { readTurn } from "@dqix/world/battle/events";
import { restore } from "@dqix/world/battle/record";
import { rules } from "@dqix/world/battle/tables";
import type { Choice, Encounter } from "@dqix/world/battle/types";
import { Hero } from "@dqix/world/hero";
import { reserveVisit } from "@dqix/world/party";
import { required } from "@dqix/world/records";
import { probe } from "../../../world/test/battle/probe.ts";
import { restore as reload } from "../../../world/test/restore.ts";

const { DQIX_BATTLE_TRIAL: dir, DQIX_ROM: path } = process.env;
if (!dir || !path) test.skip("shared battle outcomes", () => {});
else {
  const rom = read(path);
  const p = probe(read(new URL("../../../world/build/rules.wasm", import.meta.url)), true);
  const lib = rules(
    new Rom((i, n) => rom.subarray(i, i + n)),
    p.code,
    JSON.parse(read(new URL("../../../world/build/rules.json", import.meta.url), "utf8")),
  );
  const { input }: { input: { heroes: string[]; encounter: Encounter } } = JSON.parse(
    read(join(dir, "guest.json"), "utf8"),
  );
  const heroes = input.heroes.map((s, i) => {
    const h = Hero.read(Buffer.from(s, "hex"));
    h.gold = 12345 + 234 * i;
    h.playerId[0] = 42 + i;
    return h;
  });
  const lead = 245;
  const initial = start(
    lib,
    heroes,
    { ...input.encounter, lead, groups: [{ monster: lead, count: 1 }], owner: 1 },
    p.attach,
  );
  function turn(b: Battle, c: Choice, short = false) {
    const seat = c.member;
    if (c.kind === "ability") required(b.party.members[seat]).abilities.unshift({ id: c.id, usable: true });
    // Also replay the raw insufficient-funds calculation after proving
    // that a player cannot submit that choice from the panel.
    if (short) expect(() => choose(lib, b, seat, c)).toThrow("Unavailable command");
    const pending = suspend(
      short ? { ...b, choices: [c] } : choose(lib, b, seat, c),
      [0, 1, 2, 3].filter((i) => i !== seat),
    );
    const direct = resolve(lib, pending, p.attach);
    const replay = resolve(lib, reload(pending), p.attach);
    expect(Bun.deepEquals(direct, replay)).toBeTrue();
    return reload(replay);
  }
  test("a gold cost checks and debits only the acting console, including the last coin", () => {
    const id = 477;
    let cost = 0;
    for (const index of [1, 3]) {
      const table = required(lib.actions[index]);
      for (let j = 4; j < table.length; j += 60)
        if ((table.readUInt16LE(j + 4) & 4095) === id) cost = table.readUInt16LE(j + 50);
    }
    expect(cost).toBeGreaterThan(1);
    for (const member of [0, 1, 2, 3])
      for (const amount of [cost - 1, cost]) {
        const b = structuredClone(initial);
        b.party.wallets[member] = amount;
        const expected = b.party.wallets.slice();
        if (amount === cost) expected[member] = 0;
        const r = turn(b, { kind: "ability", member, id, target: 192 }, amount < cost);
        expect(r.party.wallets).toEqual(expected);
      }
  });
  function rage(b: Battle, target: number) {
    const a = required(b.round.actors[4]);
    a.rageTarget = target;
    a.timedEffects = 0x1000;
    Object.assign(required(a.enemy ?? undefined), { rage: 1, rageFlags: 0x10000 });
    return a;
  }
  test("a guest can be the target of rage or the finisher", () => {
    for (const member of [0, 1]) {
      const b = structuredClone(initial);
      rage(b, 1 - member).hp = 1;
      required(b.round.actors[member]).buffStages = 2 << 9;
      const r = turn(b, { member, kind: "attack", target: 192 });
      expect(r.result?.outcome).toBe("victory");
      expect(r.round.kills[0]?.attacker).toBe(member);
    }
  });
  test("guest charge expiry, transfers, rage changes, theft and critical effects survive reload", () => {
    for (const [id, n, target] of [
      [116, 0, 192],
      [116, 1, 192],
      [183, 0, 0],
      [198, 0, 192],
      [147, 4, 192],
      [165, 0, 192],
      [165, 7, 192],
    ] as const) {
      const b = structuredClone(initial);
      if (n < 4) rage(b, n);
      else required(b.round.actors[4]).rageTarget = n % 4;
      required(b.round.actors[0]).hp = 1;
      required(b.round.actors[1]).actionFlags = 0x18000000;
      b.round.battleSeed = String(n + 1);
      const r = turn(b, { member: 1, kind: "ability", id, target });
      expect(r.events.some((e) => e.actors.some((a) => a.id === 1))).toBeTrue();
      if (id === 116 && n === 1)
        expect(required(r.party.wallets[1])).toBeGreaterThan(required(b.party.wallets[1]));
      if (id === 165 && n === 7) expect(r.party.steals.map((s) => s.member)).toEqual([1]);
    }
    const b = start(lib, heroes, input.encounter, p.attach);
    b.round.battleSeed = (1 + 10 * 993234489).toString(16);
    const r = turn(b, { member: 1, kind: "ability", id: 92, target: 192 });
    expect(r.events.some((e) => e.action === 92)).toBeTrue();
  });
  // Visits only admit a guest Hero. Exercise the original wireless console
  // and remote-companion paths directly against a restored rule arena.
  test("wireless guest theft and remote companion spending use the acting console", () => {
    for (const mode of ["guest", "empty", "funded"] as const) {
      const b = structuredClone(initial);
      const id = mode === "guest" ? 165 : 477;
      required(b.party.members[1]).abilities.unshift({ id, usable: true });
      const z = arena(
        lib,
        b.party,
        b.encounter,
        (g, m) => {
          const mark = p.attach(g, m);
          mark(0x415a0, 2);
          return mark;
        },
        true,
      );
      restore(z, b.round);
      if (mode === "guest") {
        z.mem.writeUInt32LE(1, 0x3efec);
        z.mem.writeUInt16LE(1, 0x415a0);
      } else {
        // Seat one is a companion of seat two, not the local leader.
        z.mem.writeUInt16LE(0x1980, object(1));
        z.mem[object(1) + 0x2d0] = 2;
        z.mem.writeUInt32LE(mode === "empty" ? 0 : 999999, B + 0x8e84);
      }
      z.turn([{ member: 1, id, target: 192, kind: "ability" }], false, [0, 2, 3]);
      const event = required(readTurn(z.mem).events.find((e) => e.actors.some((a) => a.id === 1)));
      expect(event.action).toBe(mode === "empty" ? 0x3a7 : id);
      if (mode === "guest") expect(z.steals).toHaveLength(0);
      if (mode === "funded") expect(z.mem.readUInt32LE(B + 0x8e84)).toBeLessThan(999999);
    }
  });
  test("a consumable accessory leaves the guest's equipment only", () => {
    const cases: { hero: string; enc: Encounter; commands: Choice[][] }[] = JSON.parse(
      Buffer.from(Bun.gunzipSync(read(join(dir, "../battle-items-1/items-inputs.json.gz")))).toString(),
    );
    const c = required(cases[0]);
    const guest = Hero.read(Buffer.from(c.hero, "hex"));
    reserveVisit(guest);
    const b = start(lib, [required(heroes[0]), guest, ...heroes.slice(2)], c.enc, p.attach);
    const cmd = required(c.commands[0]?.find((a) => a.kind === "item"));
    const r = turn(b, { ...cmd, member: 1, target: cmd.target === 0 ? 1 : cmd.target });
    for (const [i, m] of b.party.members.entries()) {
      const after = required(r.party.members[i]);
      expect(Bun.deepEquals(m.equipment, after.equipment)).toBe(i !== 1);
    }
  });
}
