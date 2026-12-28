import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { Rom } from "@dqix/rom/rom";
import type { Member, Menu, MenuRequest } from "@dqix/wire/menu";
import { BrowserMenu } from "../src/game/field-menu.ts";
import { predict } from "../src/game/menu-choice.ts";
import { menuData } from "../src/game/menu-data.ts";
import { readGlyphs } from "../src/render/fonts.ts";
import { Panel } from "../src/render/panel.ts";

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
    appearance: {
      gender: 0,
      width: 4096,
      height: 4096,
      face: 9020,
      hair: 9000,
      hairColour: id,
      eyes: 0,
      skin: 0,
      arms: -1,
      colour: 0,
    },
    colour: 0,
    held: [],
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
    wardrobe: [{ slot: "weapon", capacity: 16, stacks: [] }],
    bank: 0,
    medals: 0,
    minutes: 0,
    gold: 0,
    tactics: [],
    lastItems: "everyday",
    important: [],
    maps: false,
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
  // A fresh Left wraps to the other column, then the hold returns to Items.
  press(32);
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
  expect(sounds).toEqual([324, 324, 324, 324]);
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
  // Entering the grid stops a hold. A new Right stops at the fourth column.
  press(128);
  for (let i = 0; i < 6; i++) ui.frame(now + i * 180, false);
  press(0);
  expect(sounds).toEqual([428]);
  press(16);
  for (let i = 0; i < 6; i++) ui.frame(now + i * 180, false);
  press(0);
  tap(2);
  tap(2);
  expect(sounds).toEqual([428, 428, 428, 428, 624]);
  tap(1);
  tap(1);
  tap(2048);
  tap(512);
  tap(256);
  expect(sent).toHaveLength(0);
  tap(4);
  expect(sent[0]?.action).toMatchObject({ kind: "sortGear", member: 1 });
});

test.skipIf(!path)("merchant speech uses unpadded punctuation and dimming preserves stat colours", () => {
  const bytes = readFileSync(path ?? "");
  const rom = new Rom((at, length) => bytes.subarray(at, at + length));
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_me.bin"), rom.file("data/pack_lv5/fd_me.bin"));
  const p = new Panel(rom, { family: "Test", weight: 600, glyphs }, 1);
  expect(p.speech([", : ?"]).map(({ x }) => x)).toEqual([14, 21, 27]);
  p.number(80, 10, 1, 0x063014);
  p.dimText();
  expect(p.picture.letters.at(-1)?.shown).toBe(0x04240e);
});

function menuControls() {
  const bytes = readFileSync(path ?? "");
  const rom = new Rom((at, length) => bytes.subarray(at, at + length));
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  const sent: MenuRequest[] = [];
  const sounds: number[] = [];
  const ui = new BrowserMenu(
    rom,
    { family: "Test", weight: 600, glyphs },
    (m) => sent.push(m),
    (sound) => sounds.push(sound),
  );
  const contents = menu();
  const show = () =>
    ui.receive({
      type: "menuState",
      state: { menu: contents, open: true, revision: crypto.randomUUID(), language: 1 },
    });
  const hold = (key: number) => {
    ui.buttons.change(key);
    ui.input();
  };
  const press = (...keys: number[]) => {
    for (const key of keys) {
      hold(key);
      hold(0);
    }
  };
  return { contents, ui, sent, sounds, glyphs, show, hold, press };
}
const a = 1,
  b = 2,
  down = 128,
  up = 64,
  left = 32,
  right = 16,
  x = 1024,
  l = 512,
  r = 256;

test.skipIf(!path)(
  "merchant controls wrap on a press, stop on repeat and submit only the final choice",
  () => {
    const { ui, sent, sounds, show, hold, press } = shopControls();
    const now = performance.now();
    ui.closingDialogue(now - 1000, "missing");
    ui.closingDialogue(now, "missing");
    ui.buttons.change(a);
    expect(ui.input()).toBeFalse();
    hold(0);
    ui.closingDialogue(now, "ordinary");
    expect(ui.ownsInput).toBeTrue();
    press(a, b); // Only the first press is buffered.
    show();
    expect(sent).toHaveLength(0);
    expect(ui.hideMessage).toBeTrue();
    show();
    sounds.length = 0;
    press(l, x, a, up, right); // L is ignored here. Next page starts on its first row.
    expect(sounds).toEqual([324, 324]);
    press(down, right);
    hold(down);
    sounds.length = 0;
    const start = performance.now();
    for (let i = 0; i < 6; i++) ui.frame(start + 400 + i * 170, false);
    hold(0);
    expect(sounds).toEqual([]);
    press(right, down, a, left, right, up, a, b, a); // Declining the offer returns to stock.
    expect(sent).toHaveLength(0);
    expect(sounds).toEqual([324, 324, 355, 324]);
    press(a, left, a, l, down, a); // L accepts Yes. Left selects the affordable maximum.
    expect(sent.map((m) => m.action)).toEqual([
      { kind: "buy", item: 22007, count: 10, recipient: 1, equip: [] },
    ]);
    const request = sent.pop();
    if (!request) throw Error("No purchase");
    ui.receive({ type: "actionReply", id: request.id, reason: "stale", state: null });
    ui.closingDialogue(performance.now(), "next");
    press(b);
    show();
    const leave = sent.pop();
    expect(leave?.action.kind).toBe("leaveShop");
    if (!leave) throw Error("No exit");
    ui.receive({ type: "actionReply", id: leave.id, state: null });
  },
);

test.skipIf(!path)("ordinary merchant pages accept directions and shoulders and show a page marker", () => {
  const { ui, show, press } = shopControls();
  for (const key of [left, right, up, down, l, r, b]) {
    show();
    press(a);
    expect(ui.picture?.front[181 * 256 + 128]).toBe(0x3e3e3e);
    press(key);
    expect(ui.info).toBeDefined();
  }
});

test.skipIf(!path)(
  "a second bag sale keeps Bag selected after backing out, re-entering Sell and selling",
  () => {
    const { contents, ui, sent, show, press } = shopControls();
    if (!contents.shop) throw Error("Missing shop");
    const item = {
      item: 22000,
      places: [],
      drops: [],
      discardable: true,
      confirmTwice: false,
      use: null,
    };
    contents.bag.push({ ...item, count: 1 }, { ...item, item: 22001, count: 1 });
    contents.members[0]?.held.push({ ...item, index: 0 });
    contents.shop.sales[22001] = { price: 4, warning: false };
    show();
    press(down, a, a, a, up, a, b); // Back from the bag.
    press(b, b, a, a, a); // Leave Sell and return.
    press(a, a);
    expect(sent).toHaveLength(0);
    expect(ui.info).toBeDefined();
    press(a);
    expect(ui.info).toBeDefined();
    expect(sent).toHaveLength(0);
    press(a);
    expect(sent.map((m) => m.action)).toEqual([
      { kind: "sell", from: { member: "bag", item: 22000 }, count: 1 },
    ]);
    const sold = sent.pop();
    if (!sold) throw Error("No sale");
    contents.bag.shift();
    contents.gold += 4;
    ui.receive({
      type: "actionReply",
      id: sold.id,
      state: { menu: contents, open: true, revision: crypto.randomUUID(), language: 1 },
    });
    press(a, a, a, a);
    expect(sent.map((m) => m.action)).toEqual([
      { kind: "sell", from: { member: "bag", item: 22001 }, count: 1 },
    ]);
  },
);

test.skipIf(!path)("a merchant resets Who after a refusal and shows stats for the pending equipment", () => {
  const { contents, sent, ui, glyphs, show, press } = shopControls();
  const hero = contents.members[0];
  if (!hero) throw Error("Missing Hero");
  hero.total.attack = 16;
  contents.gold = 480;
  contents.shop = {
    id: 1,
    script: 2,
    sales: {},
    stock: [
      {
        item: 20005,
        price: 240,
        capacity: 99,
        slot: "weapon",
        vocations: 1,
        choices: [
          { member: 0, preview: { ...hero.total, attack: 22 }, refusal: null, award: false },
          { member: 1, preview: null, refusal: "vocation", award: false },
        ],
      },
    ],
  };
  show();
  const stats = () =>
    ui.info?.letters
      .filter((l) => l.y === 109 && l.x >= 110)
      .map((l) => glyphs[l.glyph]?.text)
      .join("");
  press(a, a, a, up, a, a, a);
  expect(ui.picture?.letters.find((letter) => letter.y === 39)?.shown).toBe(0x262626);
  const preview = stats();
  expect(preview).toContain("16");
  expect(preview).toContain("22");
  press(down, a, a, a);
  expect(stats()).toBe(preview);
  press(a, a, a);
  expect(stats()).toContain("22");
  expect(stats()).not.toContain("16");
  expect(hero.total.attack).toBe(16);
  expect(sent).toHaveLength(0);
  press(a);
  expect(sent[0]?.action).toMatchObject({ kind: "buy", count: 2, equip: [0, 0] });
});

test.skipIf(!path)("a native page only hands back presses the game has not consumed", () => {
  const bytes = readFileSync(path ?? "");
  const rom = new Rom((at, length) => bytes.subarray(at, at + length));
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  const b = 2,
    x = 1024,
    down = 128;
  for (const [extra, expected] of [
    [[], "root"],
    [[b], undefined],
    [[down], "root"],
    [[b, x], "root"],
    [[x, x], "holders"],
  ] as const) {
    const sent: MenuRequest[] = [];
    const ui = new BrowserMenu(
      rom,
      { family: "Test", weight: 600, glyphs },
      (m) => sent.push(m),
      () => {},
    );
    const state = { menu: { ...menu(), maps: true }, open: true, revision: crypto.randomUUID(), language: 1 };
    const press = (buttons: number) => {
      ui.buttons.change(buttons);
      ui.input();
    };
    const tap = (buttons: number) => {
      press(buttons);
      press(0);
    };
    ui.receive({ type: "menuState", state: { ...state, open: false } });
    tap(1024);
    ui.receive({ type: "actionReply", id: sent[0]?.id ?? "", state });
    tap(1);
    tap(64);
    tap(1);
    expect(sent[1]?.action).toEqual({ kind: "nativePage", page: "maps" });
    // A held cancel makes one edge. A fresh press before the first
    // native picture also belongs to that page.
    press(2);
    press(2);
    ui.receive({ type: "actionReply", id: sent[1]?.id ?? "", state: null });
    expect(ui.frame(0, false)).toBeUndefined();
    press(0);
    press(2);
    expect(ui.frame(1, true)).toEqual([2, 2]);
    expect(ui.frame(2, true)).toBeUndefined();
    expect(ui.ownsInput).toBeFalse();
    // The game consumed both cancels before returning to the root.
    const pending = new Map<number, { pressed: number }>();
    for (const key of [b, b, ...extra]) {
      pending.set(pending.size + 1, { pressed: key });
      pending.set(pending.size + 1, { pressed: 0 });
    }
    ui.receive({ type: "menuState", state, afterInput: 3 }, pending);
    press(b); // still held, no new edge
    expect(ui.page).toBe(expected);
    const closes = sent.filter((m) => m.action.kind === "closeMenu");
    expect(closes).toHaveLength(extra[0] === b ? 1 : 0);
    if (extra[0] === b && extra[1] === x) {
      ui.receive({ type: "actionReply", id: closes[0]?.id ?? "", state: { ...state, open: false } });
      expect(sent.at(-1)?.action.kind).toBe("openMenu");
    }
    if (extra[0] === down) {
      press(0);
      tap(1);
      expect(ui.page).toBe("equip");
    }
  }
});

function shopControls() {
  const controls = menuControls();
  const { contents } = controls;
  const stock = Array.from({ length: 8 }, (_, i) => ({
    item: 22000 + i,
    price: 8,
    capacity: 99,
    slot: null,
    vocations: 0,
    choices: [],
  }));
  contents.gold = 80;
  contents.shop = { id: 1, script: 2, stock, sales: { 22000: { price: 4, warning: true } } };
  return controls;
}

function fieldControls() {
  const controls = menuControls();
  const { ui, contents, press } = controls;
  const state = { menu: contents, open: false, language: 1, revision: "field" };
  ui.receive({ type: "menuState", state });
  press(x);
  return { ...controls, state };
}

test.skipIf(!path)("Up from Everyday Items selects the last available category", () => {
  for (const maps of [false, true]) {
    const { contents, press, sent, ui, state } = fieldControls();
    contents.maps = maps;
    contents.important = [{ item: 1, count: 1, places: [], drops: [] }];
    press(a, up, a);
    ui.receive({ type: "actionReply", id: sent[0]?.id ?? "", state: { ...state, open: true } });
    if (maps) expect(sent[1]?.action).toEqual({ kind: "nativePage", page: "maps" });
    else {
      expect(ui.page).toBe("important");
      expect(sent[1]?.action).toEqual({ kind: "itemCategory", page: "important" });
    }
  }
});

test.skipIf(!path)("losing the offer during open preserves navigation and a queued close", () => {
  for (const key of [a, b]) {
    const { ui, sent, state, press } = fieldControls();
    press(key);
    ui.receive({ type: "menuState", state: null });
    ui.receive({ type: "actionReply", id: sent[0]?.id ?? "", state: { ...state, open: true } });
    if (key === a) expect(ui.page).toBe("items");
    else expect(sent[1]?.action.kind).toBe("closeMenu");
  }
});

test.skipIf(!path)("a stale open retries once on the next field offer", () => {
  for (const wait of [false, true]) {
    const { ui, sent, state } = fieldControls();
    const next = { ...state, revision: "next" };
    ui.receive({ type: "actionReply", id: sent[0]?.id ?? "", state: wait ? null : next, reason: "stale" });
    if (wait) ui.receive({ type: "menuState", state: next });
    expect(sent[1]).toMatchObject({ action: { kind: "openMenu" }, revision: "next" });
    expect(sent[1]?.id).not.toBe(sent[0]?.id);
    ui.receive({ type: "actionReply", id: sent[1]?.id ?? "", state, reason: "stale" });
    expect(sent).toHaveLength(2);
    expect(ui.active).toBeFalse();
  }
});

test.skipIf(!path)("the worn slot keeps its grid page and empty slots enter the grid", () => {
  const { ui, contents, press, glyphs } = fieldControls();
  contents.wardrobe = [
    {
      slot: "weapon",
      capacity: 48,
      stacks: [{ cell: 32, item: 20016, count: 1, choices: [], vocations: 0, discard: 0, cursed: false }],
    },
  ];
  const page = () =>
    ui.picture?.letters
      .filter((l) => l.y === 161)
      .map((l) => glyphs[l.glyph]?.text)
      .join("");
  press(down, a, a, a, down, left);
  expect(page()).toContain("3/");
  press(up);
  expect(page()).toContain("3/");
  press(a, a);
  expect(ui.page).toBe("wear");
});

test.skipIf(!path)("equipment footer taps change member, sort and go back", () => {
  const { ui, press, sent, state } = fieldControls();
  ui.receive({ type: "actionReply", id: sent[0]?.id ?? "", state: { ...state, open: true } });
  press(down, a, a, a);
  const tap = (x: number) => {
    const point = { x, y: 182 };
    ui.buttons.change(0, point);
    ui.input(point);
    ui.buttons.change(0);
    ui.input();
  };
  expect(ui.canSort).toBe(true);
  tap(70);
  const label = () => ui.picture?.front.slice(176 * 256);
  const original = label();
  tap(180);
  expect(sent[1]?.action).toMatchObject({ kind: "sortGear", by: "name", member: 1 });
  expect(label()).not.toEqual(original);
  tap(16);
  expect(ui.canSort).toBe(false);
  expect(ui.page).toBe("slots");
});

test.skipIf(!path)("transfer opens on the empty slot and allows a swap", () => {
  for (const swap of [false, true]) {
    const { contents, press, sent, ui, state } = fieldControls();
    const held = { index: 0, places: [], drops: [], use: null, discardable: true, confirmTwice: false };
    contents.members[0]?.held.push({ ...held, item: 22000 });
    contents.members[1]?.held.push({ ...held, item: 22001 });
    ui.receive({ type: "actionReply", id: sent[0]?.id ?? "", state: { ...state, open: true } });
    press(a, a, a, a, down, a, down, a);
    expect(ui.page).toBe("replace");
    expect(sent).toHaveLength(1);
    if (swap) press(up);
    press(a);
    expect(sent[1]?.action).toEqual({
      kind: "transfer",
      from: { member: 0, index: 0, item: 22000 },
      to: { member: 1, index: swap ? 0 : 1, item: swap ? 22001 : null },
    });
  }
});

test.skipIf(!path)("member lists use the original HP warning colours at both thresholds", () => {
  for (const [hp, ink] of [
    [0, 0x00003e],
    [8, 0x0c1c3e],
    [25, 0x00303e],
    [26, 0x3e3e3e],
  ] as const) {
    const { contents, press, sent, ui, state } = fieldControls();
    const hero = contents.members[0];
    if (!hero) throw Error("Missing Hero");
    hero.hpMax = 100;
    hero.hp = hp;
    ui.receive({ type: "actionReply", id: sent[0]?.id ?? "", state: { ...state, open: true } });
    press(down, a);
    expect(ui.picture?.letters.find((letter) => letter.y === 36)?.shown).toBe(ink);
  }
});

test.skipIf(!path)("Select sorts the bag once and disappears in its action menu", () => {
  const { ui, contents, press, sent, state } = fieldControls();
  contents.bag.push({
    item: 22000,
    count: 1,
    places: [],
    drops: [],
    discardable: true,
    confirmTwice: false,
    use: null,
  });
  ui.receive({ type: "actionReply", id: sent[0]?.id ?? "", state: { ...state, open: true } });
  press(a, a, up, up);
  expect(ui.canSort).toBe(false);
  press(a);
  expect(ui.canSort).toBe(true);
  press(4);
  expect(sent.slice(1).map((m) => m.action)).toEqual([{ kind: "sortBag", by: "type" }]);
  press(a);
  expect(ui.canSort).toBe(false);
  press(b);
  expect(ui.canSort).toBe(true);
});

test.skipIf(!path)("item descriptions in menus and battles keep every word in all five languages", () => {
  const bytes = readFileSync(path ?? "");
  const rom = new Rom((at, n) => bytes.subarray(at, at + n));
  const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
  const panel = new Panel(rom, { glyphs, family: "Test", weight: 600 });
  const letters = panel.picture.letters;
  for (let language = 1; language <= 5; language++) {
    const data = menuData(rom, language);
    for (let id = 0; id <= 0xffff; id++) {
      const text = data.itemDescription(id);
      if (!text) continue;
      letters.length = 0;
      panel.text(0, 0, text);
      const expected = letters.map((l) => l.glyph);
      for (const width of [103, 116]) {
        letters.length = 0;
        panel.wrap(0, 0, width, 4, text);
        expect(letters.map((l) => l.glyph)).toEqual(expected);
        expect(letters.every((l) => l.y < 48 && l.x < width)).toBe(true);
      }
    }
  }
});

test.skipIf(!path)("a tap below the third X menu row cannot move the cursor to a fourth row", () => {
  const { ui, show, press } = menuControls();
  show();
  press(x);
  const point = { x: 110, y: 52 };
  ui.buttons.change(0, point);
  ui.input(point);
  press(0, a);
  expect(ui.page).toBe("items");
});

test.skipIf(!path)("the last Tactics row stays at the bottom with a smaller party", () => {
  const { ui, press } = fieldControls();
  press(right, up, a, down, a);
  expect(ui.page).toBe("tactics");
  const tap = (y: number) => {
    const point = { x: 90, y };
    ui.buttons.change(0, point);
    ui.input(point);
    press(0);
  };
  tap(86);
  tap(86);
  expect(ui.page).toBe("misc");
});

test("a transfer cannot preview a hundredth copy in the bag", () => {
  const saved = menu();
  const item = { item: 22000, places: [], drops: [], use: null, discardable: true, confirmTwice: false };
  saved.members[0]?.held.push({ ...item, index: 0 });
  saved.bag.push({ ...item, count: 99 }, { ...item, item: 22001, count: 1 });
  const hand = { member: 0, index: 0, item: item.item };
  const shown = structuredClone(saved);
  predict(shown, { kind: "transfer", from: hand, to: "bag" });
  expect(shown.bag[0]?.count).toBe(99);
  expect(shown.members[0]?.held).toEqual(saved.members[0]?.held);
  predict(shown, { kind: "transfer", from: { member: "bag", item: 22001 }, to: hand });
  expect(shown).toEqual(saved);
});

test("unequip keeps the piece worn when its stack or category is full", () => {
  for (const item of [10000, 10001]) {
    const saved = menu();
    const weapon = saved.members[0]?.equipment[0];
    const group = saved.wardrobe[0];
    if (!weapon || !group) throw Error("Missing weapon slot");
    weapon.item = 10000;
    group.capacity = 1;
    group.stacks.push({ cell: 0, item, count: 99, choices: [], vocations: 0, discard: 0, cursed: false });
    const shown = structuredClone(saved);
    predict(shown, { kind: "unequip", member: 0, slot: "weapon" });
    expect(shown.members[0]?.equipment).toEqual(saved.members[0]?.equipment);
    expect(shown.wardrobe).toEqual(saved.wardrobe);
  }
});

test("queued unequips keep both weapons visible after discarding a spare", () => {
  const shown = menu();
  const first = shown.members[0]?.equipment[0];
  const second = shown.members[1]?.equipment[0];
  const group = shown.wardrobe[0];
  if (!first || !second || !group) throw Error("Missing weapons");
  first.item = 10000;
  second.item = 10001;
  group.stacks.push({ cell: 0, item: 10001, count: 1, choices: [], vocations: 0, discard: 1, cursed: false });

  predict(shown, { kind: "discardGear", slot: "weapon", item: 10001 });
  for (const member of [0, 1]) predict(shown, { kind: "unequip", member, slot: "weapon" });

  const grid = new Map(group.stacks.filter((s) => s.count).map((s) => [s.cell, s.item]));
  expect([...grid.values()].sort()).toEqual([10000, 10001]);
});
