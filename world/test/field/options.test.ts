import { expect, test } from "bun:test";
import { readFileSync as read } from "node:fs";
import { join } from "node:path";
import { readMenu } from "../../../server/src/menu.ts";
import { fieldOptions, menuAccess, readField } from "../../src/field.ts";
import { Hero, slotSize } from "../../src/hero.ts";
import { required } from "../../src/records.ts";
import { readHeroRules } from "../../src/stats.ts";
import { party, program, ready } from "../kit/reference.ts";

const directory = process.env.DQIX_PARTY_SAVES;
if (!directory || !process.env.DQIX_ROM) test.skip("field options", () => {});
else
  test("field menu offers and handed-in medals agree with the running console without rolling", () => {
    const p = program(),
      field = readField(p.rom, readHeroRules(p.rom));
    const c = ready(p, read(join(directory, "p1.sav")));
    for (let i = 0; i < 240 && !(c.game.field_menu() & 1); i++) c.frame({ buttons: 0 });
    c.view.setUint32(party + 0xf74, 134, true);
    const menu = required(readMenu(c) ?? undefined);
    const h = Hero.read(required(p.writeQuickSave(c.memory)).subarray(slotSize));
    const before = h.seal().slice();
    const { skills, records, maps, callToArms, medals } = menu;
    expect(menuAccess(h)).toEqual({ skills, records, maps, callToArms, medals });
    expect(medals).toBe(134);
    let checked = 0;
    for (const { id, actions } of menu.members)
      for (const { id: action, scope, cost, targets, disabled } of actions) {
        const offer = fieldOptions(h, field, { kind: "cast", member: id, action });
        expect(offer).toEqual({ scope, cost, targets, disabled });
        checked++;
      }
    for (const { item, use } of menu.bag) {
      if (!use) continue;
      const offer = fieldOptions(h, field, { kind: "use", from: { member: "bag", item } });
      expect(offer.scope === "party").toBe(use.party);
      expect(offer.targets).toEqual(use.targets);
      expect(offer.disabled).toEqual(use.disabled);
      checked++;
    }
    expect(checked).toBeGreaterThan(0);
    expect(Buffer.compare(before, h.seal())).toBe(0);
  });
