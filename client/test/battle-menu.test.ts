import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import type { BattlePrompt, BattleRequest } from "@dqix/wire/battle";
import type { MenuRequest } from "@dqix/wire/menu";
import { BattleMenu } from "../src/game/battle-menu.ts";
import { HeldButtons } from "../src/game/dialogue.ts";
import { readGlyphs } from "../src/render/fonts.ts";
import { Panel } from "../src/render/panel.ts";

const { DQIX_ROM = "" } = process.env;
const a = 1,
  b = 2,
  left = 32,
  up = 64,
  down = 128;

test.skipIf(!DQIX_ROM)(
  "battle touch misses, native handoffs and held directions use the right input owner",
  () => {
    const bytes = readFileSync(DQIX_ROM);
    const rom = new Rom((at, length) => bytes.subarray(at, at + length));
    const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
    const keys = new HeldButtons(),
      sent: (BattleRequest | MenuRequest)[] = [];
    let sounds = 0;
    const ui = new BattleMenu(
      rom,
      { family: "Test", weight: 600, glyphs },
      keys,
      (r) => sent.push(r),
      () => sounds++,
    );
    const offer: BattlePrompt = {
      revision: "start",
      language: 1,
      partyRow: 0,
      commands: ["fight", "examine", "flee", "misc"],
      coOp: [],
      enemies: [],
      order: [0],
      members: [
        {
          id: 0,
          colour: 0,
          name: "Test",
          level: 1,
          mp: 0,
          control: "manual",
          attack: undefined,
          defend: undefined,
          coup: undefined,
          spells: [],
          abilities: [],
          items: [],
          spell: 0,
          ability: 0,
        },
      ],
    };
    const input = (key: number, point?: { x: number; y: number }) => {
      keys.change(key, point);
      return ui.input(point, !!point);
    };
    const tap = (key: number) => {
      input(key);
      input(0);
    };
    ui.show(offer);
    tap(a);
    expect(ui.member).toBe(0);
    ui.refresh(structuredClone(offer));
    expect(ui.member).toBe(0);
    input(0, { x: 20, y: 150 });
    input(0);
    expect(ui.member).toBe(0);
    tap(down);
    tap(a); // No spells available.
    expect(sounds).toBe(2);
    tap(a);
    expect(sounds).toBe(2);
    tap(b);
    tap(up);
    tap(a);
    expect(sent[0]).toMatchObject({ type: "battleMenu", page: "misc" });
    expect(ui.windows).toBeUndefined();
    expect(keys.capture(ui.ownsInput)).toBe(0);
    expect(input(down)).toBeFalse();
    input(0);
    ui.show(offer);
    tap(down);
    tap(down);
    tap(a);
    expect(sent[1]?.type).toBe("flee");
    expect(input(left)).toBeTrue();
    expect(keys.capture(ui.ownsInput)).toBeUndefined();
    ui.show(null);
    expect(keys.capture(ui.ownsInput)).toBe(left);
  },
);

test.skipIf(!DQIX_ROM)("partial battle corners retain their side tiles only in BattleView", () => {
  const bytes = readFileSync(DQIX_ROM);
  const rom = new Rom((at, length) => bytes.subarray(at, at + length));
  const font = { family: "Test", weight: 600, glyphs: [] };
  const standard = new Panel(rom, font);
  const battle = new Panel(rom, font, 0, "battle");
  for (const [width, height] of [
    [121, 18],
    [128, 26],
    [252, 74],
  ] as const) {
    for (const panel of [standard, battle]) {
      panel.clear(false);
      panel.window(0, 0, width, height);
    }
    const extra = battle.picture.brushes.filter((v, i) => v && !standard.picture.brushes[i]);
    expect(extra).toHaveLength(2);
  }
});
