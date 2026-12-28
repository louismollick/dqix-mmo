import assert from "node:assert/strict";
import { Accounts, openDatabase } from "../../../server/src/accounts.ts";
import { finishCreation } from "../../../server/src/creation.ts";
import { Game } from "../../../server/src/game.ts";
import { createHero, readCreator } from "../../src/creation.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { readStarters, startingParty } from "../../src/starting.ts";
import { readHeroRules } from "../../src/stats.ts";
import { party, program } from "./reference.ts";

const p = program(),
  db = openDatabase(":memory:");
const accounts = new Accounts(db),
  id = accounts.provision().id,
  hero = accounts.create(id)?.id;
assert(hero);
const game = await Game.open(db, p, hero, null, 1);
const c = game.console.copy();
const rules = readHeroRules(p.rom);
const creator = readCreator(p.rom, p.modules),
  data = readStarters(p.rom, 1, p.modules);
let parties = 0;
try {
  for (const gender of [0, 1])
    for (let n = 0; n < 5; n++) {
      const choice = {
        type: "createHero" as const,
        id: "test",
        revision: "",
        gender,
        body: n,
        face: n * 2,
        hair: n * 2 + 1,
        eyes: n,
        skin: n,
        hairColour: n,
        name: [6],
      };
      const confirmed = createHero(creator, choice);
      assert(confirmed);
      const result = await finishCreation(game.console, choice, () => true);
      assert(result && result !== "name");
      c.restore(result.state);
      const random = () => ({ hi: c.view.getUint32(0x2108de0, true), lo: c.view.getUint32(0x2108ddc, true) });
      let roster: ReturnType<typeof startingParty> | undefined;
      for (let frame = 0; frame < 1500; frame++) {
        const r = random();
        c.frame({ buttons: frame % 24 < 5 ? 1 : 0 });
        if (c.memory[party + 0x2c8c] === 3) {
          roster = startingParty(data, rules, r, confirmed);
          assert.deepEqual(r, random());
          break;
        }
      }
      assert(roster);
      // Finish loading models before comparing cached equipment stats.
      for (let frame = 0; frame < 160; frame++) c.frame({ buttons: 0 });
      const card = p.writeQuickSave(c.memory);
      assert(card);
      // This is a projection onto the party section of the opening scene's
      // first card. It makes no claim about the rest of that scene.
      const h = Hero.read(card.subarray(slotSize));
      h.replaceRoster(roster.waiting, roster.active);
      assert.equal(Buffer.compare(h.seal(), card.subarray(slotSize)), 0);
      parties++;
    }
} finally {
  db.close();
}
console.log({ parties });
