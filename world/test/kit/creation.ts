import assert from "node:assert/strict";
import { Accounts, openDatabase } from "../../../server/src/accounts.ts";
import { Creation, finishCreation } from "../../../server/src/creation.ts";
import { Game } from "../../../server/src/game.ts";
import { createCompanion, createHero, readCreator } from "../../src/creation.ts";
import { Hero } from "../../src/hero.ts";
import { readHeroRules } from "../../src/stats.ts";
import { field } from "./items.ts";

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
    InitPattyMember_02086404(out: number): void;
    BuildPattyMember_020830cc(member: number, out: number): void;
  };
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
        name: [6],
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
    }
} finally {
  db.close();
}
for (let job = 1; job <= 6; job++) {
  const h = Hero.read(initial.seal());
  const a = { job, gender: job % 2, body: 0, hair: 0, face: 0, hairColour: 0, eyes: 0, skin: 0, name: [6] };
  const r = { hi: 1, lo: job };
  const before = h.standbyCount;
  const result = createCompanion(h, data, rules, r, a);
  assert.equal(result.kind, "created");
  const m = h.standby(before);
  assert.equal(m.vocation, job);
  assert.equal(m.stat("hp"), m.stat("maxHp"));
  assert.equal(m.stat("mp"), m.stat("maxMp"));
  assert(m.takenVocations.has(job));
  companions++;
}
console.log({ heroes, companions });
