import assert from "node:assert/strict";
import { Accounts, openDatabase } from "../../../server/src/accounts.ts";
import { Creation, finishCreation } from "../../../server/src/creation.ts";
import { Game } from "../../../server/src/game.ts";
import { createCompanion, createHero, readCreator } from "../../src/creation.ts";
import { Hero } from "../../src/hero.ts";
import { readHeroRules } from "../../src/stats.ts";
import { field } from "./items.ts";
import { party } from "./reference.ts";

const { p, h: initial } = field(),
  data = readCreator(p.rom, p.modules),
  rules = readHeroRules(p.rom);
const db = openDatabase(":memory:");
let heroes = 0,
  companions = 0;
try {
  const accounts = new Accounts(db),
    id = accounts.provision().id,
    hero = accounts.create(id)?.id;
  assert(hero);
  const game = await Game.open(db, p, hero, null, 1);
  const c = game.console.copy();
  const g = c.game as typeof c.game & {
    UpdateCompanionCreationConfirmation_ov009_0218742c(menu: number): void;
    InitPattyMember_02086404(out: number): void;
    BuildPattyMember_020830cc(member: number, out: number): void;
  };
  const font = new Creation(c).font;
  const narrow = font.findIndex((x) => x.code === "i");
  const space = font.findIndex((x) => x.code === " ");
  assert(!data.glyphsFor([]));
  assert(!data.glyphsFor([space, space]));
  assert(!data.glyphsFor(new Array<number>(9).fill(narrow)));
  for (const gender of [0, 1])
    for (let n = 0; n < 10; n++) {
      const a = {
        type: "createHero" as const,
        id: "test",
        revision: "",
        gender,
        body: n % 5,
        hair: n,
        face: (n * 3 + 1) % 10,
        hairColour: (n * 7 + gender) % 10,
        eyes: (n + 1) % 8,
        skin: n % 8,
        name: n === 0 ? [6] : new Array<number>(1 + (n % 8)).fill(narrow),
      };
      const result = await finishCreation(game.console, a, () => true);
      assert(result && result !== "name");
      c.restore(result.state);
      const menu = new Creation(c),
        out = 0x810000;
      c.memory.fill(0, out, out + 572);
      g.InitPattyMember_02086404(out);
      g.BuildPattyMember_020830cc(menu.member, out);
      const m = createHero(data, a);
      assert(m);
      assert.deepEqual(m.record, c.memory.slice(out, out + 572));
      heroes++;
      if (n >= 6) continue;
      // Enter the companion confirmation with the selected model already
      // dressed. The game supplies the stats, spells, seat and random draw.
      const job = n + 1;
      const weapon = [0x218ab78, 0x218ab94, 0x218ab7a, 0x218ab7c, 0x218ab98, 0x218ab7e][n];
      assert(weapon);
      c.memory[menu.menu + 0xd95] = 1;
      c.memory[menu.menu + 0xc59] = 3;
      c.memory[menu.menu + 0xda2] = job;
      for (const [offset, source] of [
        [0, 0x218ab80],
        [2, 0x218ab82],
        [10, 0x218ab92],
        [22, 0x218ab84],
        [14, weapon],
      ] as const)
        c.view.setInt16(menu.member + 0x488 + offset, c.view.getInt16(source, true), true);
      const h = Hero.read(initial.seal());
      const before = h.standbyCount;
      c.memory[party + 0x2c8c] = before;
      for (let i = 0; i < before; i++) c.memory.set(h.standby(i).record, party + 0xf80 + 572 * i);
      const r = { hi: n * 100 + gender, lo: job };
      c.view.setUint32(0x2108de0, r.hi, true);
      c.view.setUint32(0x2108ddc, r.lo, true);
      g.UpdateCompanionCreationConfirmation_ov009_0218742c(menu.menu);
      const event = createCompanion(h, data, rules, r, { ...a, job });
      const ptr = party + 0xf80 + before * 572;
      assert.deepEqual(event, { kind: "created", standby: c.memory[ptr] });
      assert.equal(h.standbyCount, c.memory[party + 0x2c8c]);
      assert.deepEqual(h.standby(before).record, c.memory.slice(ptr, ptr + 572));
      assert.equal(r.hi, c.view.getUint32(0x2108de0, true));
      assert.equal(r.lo, c.view.getUint32(0x2108ddc, true));
      companions++;
    }
} finally {
  db.close();
}
console.log({ heroes, companions });
