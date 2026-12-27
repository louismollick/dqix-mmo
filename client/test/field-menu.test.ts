import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import type { Member, Menu, MenuRequest } from "@dqix/wire/menu";
import { BrowserMenu } from "../src/game/field-menu.ts";
import { predict } from "../src/game/menu-choice.ts";
import { menuData } from "../src/game/menu-data.ts";
import { readGlyphs } from "../src/render/fonts.ts";

function member(id: number): Member {
  const base = {
    strength: 1,
    agility: 1,
    resilience: 1,
    deftness: 1,
    charm: 1,
    magicalMending: 0,
    magicalMight: 0,
    hp: 10,
    mp: 1,
  };
  return {
    id,
    name: String(id),
    hero: !id,
    vocation: 1,
    level: 1,
    hp: 10,
    mp: 1,
    hpMax: 10,
    mpMax: 1,
    selectable: true,
    appearance: id,
    colour: 0,
    held: [],
    base,
    seeds: base,
    total: { ...base, attack: 1, defence: 1, block: 0, evasion: 0, mpAbsorption: 0, critical: 0 },
    style: 1,
    female: false,
    vocations: [1, 2].map((v) => ({
      id: v,
      level: 1,
      experience: 0,
      revocations: 0,
      stats: v === 1 ? null : base,
      spells: [],
      skills: [],
    })),
    abilities: [],
    traits: [],
    statusFlags: 0,
    reachable: true,
    actions: [],
    equipment: [{ slot: "weapon", item: null, vocations: 0, cursed: false }],
    tactic: null,
    row: "front",
  };
}
function menu(): Menu {
  return {
    members: [member(0), member(1)],
    bag: [],
    bagCapacity: 1,
    wardrobe: [{ slot: "weapon", capacity: 16, stacks: [] }],
    important: [],
    bank: 0,
    medals: 0,
    minutes: 0,
    gold: 0,
    tactics: [],
    rows: ["front", "back"],
    records: true,
    skills: true,
    callToArms: false,
  };
}

test("predicting a lineup change leaves the committed party untouched", () => {
  const saved = menu(),
    shown = structuredClone(saved);
  predict(shown, { kind: "setLineup", member: 1, row: "back" });
  expect(shown.members.map((m) => m.row)).toEqual(["front", "back"]);
  expect(saved.members.map((m) => m.row)).toEqual(["front", "front"]);
});

const path = process.env.DQIX_ROM;
test.skipIf(!path)("field directions resume exactly once after the last close reply", () => {
  const bytes = readFileSync(path ?? "");
  const rom = new Rom((at, length) => bytes.subarray(at, at + length));
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  const sent: MenuRequest[] = [];
  const ui = new BrowserMenu(
    rom,
    { family: "Test", weight: 600, glyphs },
    (m) => sent.push(m),
    () => {},
  );
  const state = { menu: menu(), open: false, revision: crypto.randomUUID(), language: 1 };
  const key = (n: number) => {
    ui.buttons.change(n);
    return ui.input();
  };
  const resume = () => ui.buttons.capture(ui.ownsInput);
  const reply = (open: boolean) => {
    const req = sent.shift();
    if (!req) throw Error("No request");
    expect(req.action.kind).toBe(open ? "openMenu" : "closeMenu");
    ui.receive({ type: "actionReply", id: req.id, state: { ...state, open } });
  };
  ui.receive({ type: "menuState", state });
  key(1024);
  key(2);
  expect(key(32)).toBe(true);
  reply(true);
  expect(resume()).toBeUndefined();
  // This pair never left the client.
  key(1024 | 32);
  key(2 | 32);
  reply(false);
  expect(sent).toHaveLength(0);
  expect(resume()).toBe(32);
  expect(resume()).toBeUndefined();
  key(16);
  key(16 | 1024);
  reply(true);
  key(16 | 2);
  expect(resume()).toBeUndefined();
  reply(false);
  expect(resume()).toBe(16);
  key(0);
  ui.receive({ type: "menuState", state: null });
  ui.closingDialogue(performance.now());
  expect(key(1024)).toBe(true);
  key(0);
  expect(sent).toHaveLength(0);
  ui.receive({ type: "menuState", state });
  expect(ui.page).toBe("root");
  reply(true);
});

test.skipIf(!path)("held keys, controls, page changes and localized menu refusals", () => {
  const bytes = readFileSync(path ?? "");
  const rom = new Rom((at, length) => bytes.subarray(at, at + length));
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  for (const language of [1, 2, 3, 4, 5]) {
    const data = menuData(rom, language);
    expect(data.kind(13000).tile).toBe(data.kind(13032).tile);
    expect(data.kind(12180).tile).not.toBe(data.kind(15000).tile);
    if (language === 3) {
      expect(data.item(15000)).not.toContain("[-]");
      expect(data.prompt("<SGL_I_NAME>", 15000)).not.toContain("[-]");
    }
    expect(data.learned(1)).toBe(data.learned(11));
    expect(data.attribute(497)).toBeTruthy();
    expect(data.text(9003)).not.toMatch(/<ST=|<val_|,0>/);
    expect(data.text(9003).length).toBeGreaterThan(4);
  }
  const sent: MenuRequest[] = [];
  const sounds: number[] = [];
  const ui = new BrowserMenu(
    rom,
    { family: "Test", weight: 600, glyphs },
    (m) => sent.push(m),
    (offset) => sounds.push(offset),
  );
  const state = { menu: menu(), open: false, revision: crypto.randomUUID(), language: 1 };
  ui.receive({ type: "menuState", state });
  const press = (keys: number) => {
    ui.buttons.change(keys);
    ui.input();
  };
  const tap = (keys: number) => {
    press(keys);
    press(0);
  };
  const open = () => {
    const req = sent.shift();
    if (!req) throw Error("No request");
    ui.receive({ type: "actionReply", id: req.id, state: { ...state, open: true } });
  };
  const now = performance.now() + 1000;
  press(128);
  press(128 | 1024);
  open();
  press(128);
  ui.frame(now, false);
  press(0);
  tap(1);
  expect(ui.page).toBe("items");
  tap(2);
  press(16);
  ui.frame(now + 100, false);
  press(0);
  tap(32);
  tap(1);
  expect(ui.page).toBe("items");
  tap(2);
  press(128);
  ui.frame(now + 200, false);
  ui.frame(now + 400, false);
  press(0);
  tap(1);
  expect(ui.page).toBe("attributes");
  expect(sounds).toEqual([324, 324, 324]);
  tap(1);
  const original = structuredClone(ui.info?.letters);
  sounds.length = 0;
  tap(16);
  expect(ui.info?.letters).not.toEqual(original);
  expect(sounds).toEqual([]);
  tap(1);
  expect(ui.info?.letters.length).toBeLessThan(original?.length ?? 0);
  tap(2);
  tap(64);
  tap(1);
  expect(ui.memberDetails).toBe(false);
  tap(2048);
  expect(ui.memberDetails).toBe(false);
  tap(2);
  tap(2);
  tap(64);
  tap(1);
  tap(1);
  tap(1);
  expect(ui.page).toBe("grid");
  sounds.length = 0;
  tap(128);
  tap(2);
  tap(2);
  expect(sounds).toEqual([428, 624]);
  tap(1);
  tap(1);
  tap(2048);
  tap(512);
  tap(256);
  expect(sent).toHaveLength(0);
  tap(4);
  expect(sent[0]?.action).toMatchObject({ kind: "sortGear", member: 1 });
});
