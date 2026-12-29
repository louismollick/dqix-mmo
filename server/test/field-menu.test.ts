import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { ArtReader } from "@dqix/wire/art";
import type { Menu, MenuRefusal, MenuRequest } from "@dqix/wire/menu";
import { REGIONS } from "@dqix/wire/picture";
import { Decoder, Encoder } from "@dqix/wire/stream";
import { BrowserMenu } from "../../client/src/game/field-menu.ts";
import { menuData } from "../../client/src/game/menu-data.ts";
import { description } from "../../client/src/game/menu-details.ts";
import { MenuLooks } from "../../client/src/game/menu-look.ts";
import { MenuStream, type MenuUpdate } from "../../client/src/game/menu-stream.ts";
import { FlatChip } from "../../client/src/render/flat.ts";
import { readGlyphs } from "../../client/src/render/fonts.ts";
import { Memory } from "../../client/src/render/memory.ts";
import { Panel } from "../../client/src/render/panel.ts";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { BUTTONS, Console, type Input, loadProgram, type Program } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { readList } from "../src/lists.ts";
import {
  closeMenu,
  type MenuAction,
  mayOpen,
  menuRevision,
  openMenu,
  readMenu,
  submitMenu,
} from "../src/menu.ts";
import { MenuChannel } from "../src/menu-channel.ts";
import { canJoin, idleGuestMenu } from "../src/online.ts";
import { Party } from "../src/party.ts";
import { shownBy } from "../src/picture.ts";
import { SLOT } from "../src/save.ts";
import { Visit } from "../src/visit.ts";
import { addWalking } from "./native-walk.ts";

const { DQIX_ROM = "", DQIX_BASE_SAVE = "", DQIX_PARTY_SAVES = "" } = process.env;
const { a, b, x, right, up, down } = BUTTONS;
const state = 0x020f33d8;
const party = state + 0x2a04;

function field(program: Program, save: string) {
  const c = new Console(program, { bootTime: 1230768000, save: readFileSync(save) });
  expect(mayOpen(c)).toBeFalse();
  for (let i = 0; i < 2400 && !c.game.party_ready(0); i++) c.frame({ buttons: i % 24 < 4 ? a : 0 });
  for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
  expect(mayOpen(c)).toBeTrue();
  return c;
}

function menu(c: Console) {
  const value = readMenu(c);
  if (!value) throw Error("Expected an openable field menu");
  return value;
}

const idle = { buttons: 0 };
const repeat = (key: number, count: number) => Array<number>(count).fill(key);
function applyMenu(
  c: Console,
  action: MenuAction,
  frame: (input: Input) => void = (input) => c.frame(input),
) {
  frame(openMenu);
  frame(submitMenu(action));
  for (let i = 0; i < 180 && c.menuResult === undefined; i++) frame(idle);
  const result = c.menuResult;
  if (result === undefined) throw Error("No menu result");
  frame(closeMenu);
  for (let i = 0; i < 121 && c.fieldMenu; i++) frame(idle);
  if (c.fieldMenu) throw Error("Menu did not close");
  return result;
}

function clock(c: Console | undefined) {
  if (!c) throw Error("Missing console");
  return c.view.getBigUint64(c.game.gHost.value + 8, true);
}

// The direct route already spent ticks opening and dismissing the native
// task. Let only the button route advance until both are on the same tick.
function compareRoute(c: Console, native: Console, route: number[]) {
  keys(route, (buttons) => {
    native.frame({ buttons });
    if (clock(c) < clock(native)) c.frame(idle);
  });
  expect(clock(c)).toBe(clock(native));
}

function sameProgress(actual: Console, native: Console) {
  const equal = (start: number, size: number) =>
    expect(
      Buffer.compare(
        actual.memory.subarray(start, start + size),
        native.memory.subarray(start, start + size),
      ),
    ).toBe(0);
  equal(state + 0x474, 4 * 0x964);
  equal(party, 0xf70);
  equal(0x02108ddc, 8); // public random stream used by field effects
  const payload = (c: Console) => {
    const save = c.portable(null);
    if (!save) throw Error("No portable save");
    return save.subarray(SLOT, SLOT + 28644);
  };
  expect(Buffer.compare(payload(actual), payload(native))).toBe(0);
  expect(menu(actual)).toEqual(menu(native));
}

function compareDeparture(group: Party, native: Party, slot: number) {
  const guest = group.players.get(slot);
  const original = native.players.get(slot);
  if (!guest || !original) throw Error("Missing guest");
  group.leave(slot);
  native.leave(slot);
  keys([0, 0, 0], (buttons) => {
    guest.frame({ buttons });
    original.frame({ buttons });
  });
  sameProgress(guest, original);
}

function keys(keys: number[], frame: (buttons: number) => void) {
  for (const key of keys) {
    for (let i = 0; i < 60; i++) frame(i < 3 ? key : 0);
  }
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a native map list offers Select until the action window takes its cursor",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const c = field(program, DQIX_BASE_SAVE);
    const ui = new BrowserMenu(
      program.rom,
      { family: "Test", weight: 600, glyphs: [] },
      () => {},
      () => {},
    );
    function canSort(route: number[]) {
      keys(route, (buttons) => c.frame({ buttons }));
      const list = readList(c, "")?.list;
      if (!list) throw Error("Missing list cursor");
      const memory = new Memory();
      for (const [at, size] of REGIONS) memory.write(at, c.memory.subarray(at, at + size));
      const picture = new FlatChip(memory, list.second ? memory.second : memory.main).draw();
      return ui.hasSelectPrompt(list, picture);
    }
    expect(canSort([x, a, up, a, 0, 0])).toBe(true);
    expect(canSort([a, 0])).toBe(false);
    expect(canSort([b, 0])).toBe(true);
  },
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "native Attributes writes its named globals into the page state read by the game",
  () => {
    const c = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const hero = menu(c).members[0];
    if (!hero) throw Error("Missing Hero");
    const word = (at: number) => c.view.getUint32(at, true);
    const data = word(word(state + 8 + 4 * hero.id) + 0x150);
    const list = c.game.field_actions(hero.id);
    const bonuses = Array.from({ length: 9 }, (_, i) => c.view.getUint16(list + 2 * i, true));
    keys([x, up, a, 0, a, 0, 0], (buttons) => c.frame({ buttons }));
    expect(c.memory[0x021707ea]).toBe(hero.vocation);
    expect(c.memory[0x021707f1]).toBe(hero.vocations.length);
    const levels = word(0x021707fc);
    expect(levels).toBeGreaterThan(0x02000000);
    expect(levels).toBeLessThan(0x02400000);
    for (const [page, job] of hero.vocations.entries()) {
      expect(word(0x02170858 + 4 * page)).toBe(job.id);
      if (!job.stats) continue;
      const packed = (base: number, i: number) =>
        (word(base + 4 * Math.floor(i / 3)) >>> (10 * (i % 3))) & 1023;
      for (const [i, total] of Object.values(job.stats).entries()) {
        const base = packed(levels + (hero.id * 12 + job.id - 1) * 24, i);
        const seeds = packed(data + 0x850 + 12 * job.id, i);
        expect(total).toBe(Math.min(999, base + seeds + (bonuses[i] ?? 0)));
      }
    }
    keys([right], (buttons) => c.frame({ buttons }));
    expect(c.memory[0x021707f0]).toBe(2);
  },
  30000,
);

const tactics = [x, right, up, a, down, a];
const close = [b, b, b];

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "X follows the field guard and refuses stale or ineligible selections",
  () => {
    const c = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const hero = menu(c).members.find((m) => m.hero);
    if (!hero) throw Error("Missing Hero");
    const actor = c.view.getUint32(state + 8 + 4 * hero.id, true);
    const before = menu(c);
    for (const [at, mask] of [
      [actor + 0x17c, 1],
      [actor + 0x18c, 1],
      [actor + 0xac, 1],
      [actor + 0xc4, 1],
      [state + 0x3fa, 1],
    ] as const) {
      const value = c.view.getUint8(at);
      c.view.setUint8(at, value | mask);
      expect(mayOpen(c)).toBeFalse();
      expect(readMenu(c)).toBeNull();
      c.view.setUint8(at, value);
    }
    expect(applyMenu(c, { kind: "setTactics", member: hero.id, tactic: 0 })).toBe("hero");
    expect(applyMenu(c, { kind: "setLineup", member: hero.id, row: hero.row })).toBe("unchanged");
    expect(applyMenu(c, { kind: "setLineup", member: hero.id + 2 ** 32, row: hero.row })).toBe("member");
    expect(menu(c)).toEqual(before);
    keys([x], (buttons) => c.frame({ buttons }));
    expect(mayOpen(c)).toBeFalse();
    c.frame(submitMenu({ kind: "setLineup", member: hero.id, row: hero.row }));
    expect(c.menuResult).toBe("closed");
    keys([b], (buttons) => c.frame({ buttons }));
    expect(menu(c)).toEqual(before);
  },
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "sampled tactics, lineup and inventory changes match the original and later saves",
  () => {
    const c = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const native = c.copy();
    let seed = 41;
    const sample = (n: number) => {
      seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
      return Math.floor((seed / 2 ** 32) * n);
    };
    let transferred = false;
    for (let i = 0; i < 15; i++) {
      const { members, tactics: choices } = menu(c);
      const index = i === 0 ? 0 : sample(members.length);
      const member = members[index];
      if (!member) throw Error("Missing party member");
      let route = [...tactics, ...Array<number>(index).fill(down)];
      let action: MenuAction;
      if (i % 3 === 2) {
        const owner = members[1];
        const from = sample(8);
        const to = (from + sample(7) + 1) % 8;
        const source = owner?.held[from];
        const target = owner?.held[to];
        if (!owner || !source || !target) throw Error("Expected a full hand");
        action = {
          kind: "transfer",
          from: { member: owner.id, index: from, item: source.item },
          to: { member: owner.id, index: to, item: target.item },
        };
        // The game remembers both the last command and the last recipient.
        const choose = transferred ? [a, a] : [down, a, down, a];
        route = [
          x,
          a,
          a,
          down,
          a,
          ...Array<number>(from).fill(down),
          a,
          ...choose,
          ...Array<number>(to).fill(down),
          a,
          0,
          0,
          b,
          b,
          b,
        ];
        transferred = true;
      } else if (member.tactic === null || sample(2) === 0) {
        action = { kind: "setLineup", member: member.id, row: member.row === "front" ? "back" : "front" };
        route.push(right, a);
      } else {
        const steps = sample(choices.length - 1) + 1;
        const choice = choices[(member.tactic + steps) % choices.length];
        if (!choice) throw Error("Missing tactic");
        action = { kind: "setTactics", member: member.id, tactic: choice.id };
        route.push(a, ...Array<number>(steps).fill(down), a);
      }
      expect(applyMenu(c, action)).toBeNull();
      compareRoute(c, native, [...route, ...close]);
      // UpdateFieldItemSpots visits one of 100 spots per update. Even
      // opening X and cancelling can shift the pass by a few frames.
      // Compare whole saves after both passes, including all spot timers.
      const spot = 0x02109020;
      for (let frame = 0; frame < 240 && (c.memory[spot] || native.memory[spot]); frame++) {
        native.frame({ buttons: 0 });
        c.frame({ buttons: 0 });
      }
      sameProgress(c, native);
    }
    keys([0, 0], (buttons) => {
      native.frame({ buttons });
      c.frame({ buttons });
    });
    sameProgress(c, native);
  },
  60000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a Visit permits the owner's row change at a shared boundary",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const host = field(program, join(DQIX_PARTY_SAVES, "0.sav"));
    const guest = field(program, join(DQIX_PARTY_SAVES, "1.sav"));
    const group = new Party(host);
    const slot = group.join(guest);
    for (let i = 0; i < 500; i++) group.frame([]);
    const native = Party.restore(program, group.checkpoint());
    const hero = menu(guest).members.find((m) => m.hero);
    if (!hero) throw Error("Missing guest");
    expect(hero.id).toBe(slot);
    const action = { kind: "setLineup", member: slot, row: hero.row === "front" ? "back" : "front" } as const;
    expect(applyMenu(host, action, (input) => group.frame([input]))).toBe("member");
    expect(applyMenu(guest, action, (input) => group.frame([idle, input]))).toBeNull();
    const restored = Party.restore(program, group.checkpoint());
    keys([...tactics, right, a, ...close, 0], (buttons) => {
      native.frame([{ buttons: 0 }, { buttons }]);
      if (clock(host) < clock(native.players.get(0))) {
        group.frame([]);
        restored.frame([]);
      }
    });
    for (const [id, player] of group.players) {
      const original = native.players.get(id);
      const resumed = restored.players.get(id);
      if (!original || !resumed) throw Error("Missing seat");
      expect(menu(player)).toEqual(menu(original));
      expect(Buffer.compare(player.state(), resumed.state())).toBe(0);
    }
    expect(menu(guest).members.find((m) => m.hero)?.row).toBe(action.row);
    compareDeparture(group, native, slot);
  },
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "Equip includes shield skill and shows equal values alongside gains and losses",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const snapshot = menu(field(program, DQIX_BASE_SAVE));
    const leader = snapshot.members[0];
    if (!leader) throw Error("Missing leader");
    const { rom } = program;
    const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
    const panel = new Panel(rom, { family: "Test", weight: 600, glyphs });
    const data = menuData(rom, 1);
    // Compare the same grid cells as the original game's Equip window on this save.
    const rows = (slot: string, cell: number) => {
      const item = snapshot.wardrobe.find((g) => g.slot === slot)?.stacks.find((s) => s.cell === cell);
      const choice = item?.choices.find((c) => c.member === leader.id);
      if (!item || !choice?.preview) throw Error("Missing equipment choice");
      panel.clear();
      const info = description(panel, data, item.item, leader, choice);
      return [109, 122].map((y) => {
        const row = info.letters.filter((l) => l.y === y);
        return [row.map((l) => glyphs[l.glyph]?.code).join(""), row.at(-1)?.shown];
      });
    };
    expect(rows("shield", 0)[1]).toEqual([expect.stringContaining("14.5%<r_arrow>6.0%"), 0x00003e]);
    expect(rows("head", 23)[0]).toEqual([expect.stringContaining("514<r_arrow>514"), 0x3e3e3e]);
    expect(rows("feet", 3)[0]).toEqual([expect.stringContaining("514<r_arrow>528"), 0x003800]);
  },
);

function equipmentRoute(member: number, row: number, cell: number, single = false) {
  // One extra wait for each overlay transition. Confirming the current
  // piece twice takes it off. Down enters the four-column equipment grid.
  return [
    x,
    down,
    a,
    0,
    ...(single ? [] : [...repeat(down, member), a, 0]),
    ...repeat(down, row),
    a,
    ...(cell < 0 ? [] : [...repeat(down, 1 + Math.floor(cell / 4)), ...repeat(right, cell % 4)]),
    a,
    a,
    b,
    b,
    b,
    b,
    0,
  ];
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "every equipment slot matches the original grid, preview and save",
  () => {
    const start = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const initial = menu(start);
    const rows = ["weapon", "shield", "head", "torso", "arms", "legs", "feet", "accessory"];
    for (const [row, slot] of rows.entries()) {
      const group = initial.wardrobe.find((g) => g.slot === slot);
      if (!group) throw Error("Missing equipment tab");
      for (const member of row === 0 ? [0, 1] : [0]) {
        const owner = initial.members[member];
        if (!owner) throw Error("Missing party member");
        const first = group.stacks.findIndex(
          (s) => !s.cursed && s.choices.some((c) => c.member === owner.id && c.preview),
        );
        expect(first).toBeGreaterThanOrEqual(0);
        expect(first).toBeLessThan(16);
        for (const cell of [-1, first]) {
          const c = start.copy();
          const native = start.copy();
          const stack = group.stacks[cell];
          const action: MenuAction = stack
            ? { kind: "equip", member: owner.id, slot: group.slot, item: stack.item }
            : { kind: "unequip", member: owner.id, slot: group.slot };
          expect(applyMenu(c, action)).toBeNull();
          const after = menu(c).members[member];
          expect(after?.equipment.find((p) => p.slot === slot)?.item).toBe(stack?.item ?? null);
          const estimate = stack?.choices.find((candidate) => candidate.member === owner.id)?.preview;
          if (estimate) {
            expect(after?.total.attack).toBe(estimate.attack);
            expect(after?.total.defence).toBe(estimate.defence);
            expect(after?.hpMax).toBe(estimate.hp);
            expect(after?.mpMax).toBe(estimate.mp);
          }
          compareRoute(c, native, equipmentRoute(member, row, cell));
          sameProgress(c, native);
        }
      }
    }
  },
  60000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a refused piece, a held item and a stale choice preserve the party",
  () => {
    const c = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const native = c.copy();
    const initial = menu(c);
    const hero = initial.members[0];
    const head = initial.wardrobe.find((w) => w.slot === "head");
    const piece = head?.stacks[0];
    const held = hero?.held[0];
    if (!hero || !piece || !held) throw Error("Expected a restricted piece and an item in hand");
    const action = { kind: "equip", member: hero.id, slot: "head", item: piece.item } as const;
    expect(applyMenu(c, action)).toBe("vocation");
    expect(applyMenu(c, { ...action, item: held.item })).toBe("choice");
    expect(applyMenu(c, { ...action, item: piece.item + 2 ** 32 })).toBe("choice");
    compareRoute(c, native, [...equipmentRoute(0, 2, 0), b, b, 0]);
    expect(menu(c)).toEqual(initial);
    sameProgress(c, native);
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "guest equipment reaches both seats and survives a whole Visit restore",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const host = field(program, join(DQIX_PARTY_SAVES, "f0.sav"));
    const guest = field(program, join(DQIX_PARTY_SAVES, "f1.sav"));
    const group = new Party(host);
    const slot = group.join(guest);
    for (let i = 0; i < 500; i++) group.frame([]);
    const native = Party.restore(program, group.checkpoint());
    const stateBefore = guest.state();
    const weapon = menu(guest).wardrobe.find((g) => g.slot === "weapon")?.stacks[0];
    if (!weapon) throw Error("Missing guest weapon");
    expect(Buffer.compare(stateBefore, guest.state())).toBe(0);
    const action = { kind: "equip", member: slot, slot: "weapon", item: weapon.item } as const;
    expect(applyMenu(host, action, (input) => group.frame([input]))).toBe("member");
    expect(applyMenu(guest, action, (input) => group.frame([idle, input]))).toBeNull();
    const resumed = Party.restore(program, group.checkpoint());
    keys(equipmentRoute(0, 0, 0, true), (buttons) => {
      native.frame([{ buttons: 0 }, { buttons }]);
      if (clock(host) < clock(native.players.get(0))) {
        group.frame([]);
        resumed.frame([]);
      }
    });
    for (const [id, c] of group.players) {
      const original = native.players.get(id);
      const restored = resumed.players.get(id);
      if (!original || !restored) throw Error("Missing player");
      expect(Buffer.compare(c.state(), restored.state())).toBe(0);
      const after = menu(c);
      expect(after.members.find((m) => m.id === slot)?.equipment.find((p) => p.slot === "weapon")?.item).toBe(
        weapon.item,
      );
      expect(after).toEqual(menu(original));
    }
    compareDeparture(group, native, slot);
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)("a cursed piece locks its slot after equipping", () => {
  const c = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
  const native = c.copy();
  const initial = menu(c);
  const owner = initial.members[2];
  const head = initial.wardrobe.find((w) => w.slot === "head");
  if (!owner || !head) throw Error("Missing companion or equipment");
  const cell = head.stacks.findIndex(
    (s) => s.cursed && s.choices.some((v) => v.member === owner.id && v.preview),
  );
  const piece = head.stacks[cell];
  if (!piece || cell >= 16) throw Error("Expected an eligible cursed piece on the first page");
  for (const takeOff of [false, true]) {
    const member = owner.id;
    const refusal = takeOff
      ? applyMenu(c, { kind: "unequip", member, slot: "head" })
      : applyMenu(c, { kind: "equip", member, slot: "head", item: piece.item });
    expect(refusal).toBe(takeOff ? "cursed" : null);
    const route = equipmentRoute(2, 2, takeOff ? -1 : cell);
    // Acknowledge the curse and the refusal before closing.
    route.splice(route.indexOf(b), 0, a, 0, a, 0, b, b);
    compareRoute(c, native, route);
    sameProgress(c, native);
  }
  const hero = initial.members[0];
  const spell = hero?.actions[11];
  if (!hero || !spell) throw Error("Missing spell");
  expect(applyMenu(c, { kind: "cast", member: hero.id, action: spell.id, target: owner.id })).toBeNull();
  compareRoute(c, native, [x, right, a, a, right, down, down, down, a, down, down, a, 0, 0, ...repeat(b, 9)]);
  sameProgress(c, native);
  expect(c.view.getUint32(status(c, owner.id), true) & 4).toBe(0);
});

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "inventory confirmations preserve hand order, bag order and menu cursors",
  () => {
    const start = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const initial = menu(start);
    const hero = initial.members[0];
    const companion = initial.members[1];
    const held = companion?.held[1];
    const first = initial.bag[0];
    const swap = hero?.held[1];
    const protectedItem = hero?.held[0];
    if (!hero || !companion || !held || !first || !swap || !protectedItem) throw Error("Missing items");
    const from = { member: companion.id, index: held.index, item: held.item };
    const bag = { member: "bag", item: first.item } as const;
    const to = { member: hero.id, index: swap.index, item: swap.item };
    const source = [down, a, down, a];
    const give = [...source, down, a];
    const routes: [MenuAction, number[]][] = [
      [{ kind: "transfer", from, to }, [...give, a, down, a]],
      [{ kind: "transfer", from, to: "bag" }, [...give, up, a]],
      [
        { kind: "transfer", from: bag, to: { member: hero.id, index: 0, item: protectedItem.item } },
        [up, up, a, a, down, a, a, a],
      ],
      [{ kind: "transfer", from: bag, to: "bag" }, [up, up, a, a, down, a, up, a]],
      [
        {
          kind: "transfer",
          from,
          to: { member: companion.id, index: 0, item: companion.held[0]?.item ?? null },
        },
        [...give, down, a, a],
      ],
      [{ kind: "organise", member: hero.id }, [up, a, down, a, 0, a]],
      [{ kind: "organise", member: "all" }, [up, a, a, 0, a]],
      [{ kind: "discard", from }, [...source, down, down, a, 0, a]],
    ];
    for (const [action, route] of routes) {
      const direct = start.copy();
      const native = start.copy();
      expect(applyMenu(direct, action)).toBeNull();
      compareRoute(direct, native, [x, 0, a, a, ...route, 0, 0, b, b, b, b, b, b, b, 0]);
      sameProgress(direct, native);
    }
    expect(
      applyMenu(start, { kind: "discard", from: { member: hero.id, index: 0, item: protectedItem.item } }),
    ).toBe("protected");
    expect(applyMenu(start, { kind: "transfer", from, to: { ...to, item: null } })).toBe("choice");
    expect(applyMenu(start, { kind: "transfer", from: { ...from, index: 8 }, to })).toBe("choice");
    expect(menu(start)).toEqual(initial);

    // Empty a hand slot, then give to it instead of swapping.
    const direct = start.copy();
    expect(applyMenu(direct, { kind: "organise", member: hero.id })).toBeNull();
    const native = direct.copy();
    const index = menu(direct).members[0]?.held.length;
    if (index === undefined || index >= 8) throw Error("Expected space in hand");
    expect(
      applyMenu(direct, { kind: "transfer", from, to: { member: hero.id, index, item: null } }),
    ).toBeNull();
    compareRoute(direct, native, [x, a, a, ...give, a, a, 0, 0, b, b, b, b, b, b, b, 0]);
    sameProgress(direct, native);
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a guest can manage items and heal only their own Hero while both seats advance",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const start = new Party(field(program, join(DQIX_PARTY_SAVES, "f0.sav")));
    const guest = field(program, join(DQIX_PARTY_SAVES, "f1.sav"));
    const slot = start.join(guest);
    for (let i = 0; i < 500; i++) start.frame([]);
    const checkpoint = start.checkpoint();
    const before = menu(guest);
    const held = before.members.find((m) => m.hero)?.held[0];
    const index = before.bag.findIndex((stack) => stack.discardable && !stack.confirmTwice);
    const stack = before.bag[index];
    if (!held || !stack) throw Error("Missing guest items");
    const from = { member: slot, index: 0, item: held.item };
    const transfer = { kind: "transfer", from, to: "bag" } as const;
    expect(
      applyMenu(guest, { ...transfer, to: { member: 0, index: 0, item: held.item } }, (input) =>
        start.frame([idle, input]),
      ),
    ).toBe("member");
    const spell = before.members.find((m) => m.hero)?.actions[1];
    const medicine = before.bag[51];
    if (!spell || !medicine) throw Error("Missing guest actions");
    const cast = { kind: "cast", member: slot, action: spell.id, target: slot } as const;
    expect(applyMenu(guest, { ...cast, target: 0 }, (input) => start.frame([idle, input]))).toBe(
      "anotherSeat",
    );
    const routes: [MenuAction, number[]][] = [
      [transfer, [a, a, a, a, down, a, up, a]],
      [{ kind: "organise", member: slot }, [a, a, up, a, a, 0, a]],
      [
        { kind: "discard", from: { member: "bag", item: stack.item } },
        [a, a, up, up, a, ...Array<number>(index).fill(down), a, down, down, a, 0, a],
      ],
      [cast, [right, a, a, down, a, down, a]],
      [{ kind: "healAll" }, [right, up, a, a, ...repeat(0, 8), a]],
      [
        { kind: "use", from: { member: "bag", item: medicine.item }, target: slot },
        [a, a, up, up, a, ...repeat(right, 6), ...repeat(down, 3), a, a, down, a],
      ],
    ];
    for (const [action, route] of routes) {
      const group = Party.restore(program, checkpoint);
      const native = Party.restore(program, checkpoint);
      const player = group.players.get(slot);
      if (!player) throw Error("Missing guest");
      expect(applyMenu(player, action, (input) => group.frame([idle, input]))).toBeNull();
      keys([x, ...route, 0, 0, b, b, b, b, b, b, b, 0], (buttons) => {
        native.frame([{ buttons: 0 }, { buttons }]);
        if (clock(player) < clock(native.players.get(slot))) group.frame([]);
      });
      for (const [id, c] of group.players) {
        const seat = native.players.get(id);
        if (!seat) throw Error("Missing seat");
        expect(menu(c)).toEqual(menu(seat));
      }
      compareDeparture(group, native, slot);
    }
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "X stays at the native root behind the previous picture",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const c = field(program, DQIX_BASE_SAVE);
    const stateBefore = c.state();
    const revision = menuRevision(c);
    const initial = menu(c);
    expect(Buffer.compare(stateBefore, c.state())).toBe(0);
    expect(Bun.gzipSync(Buffer.from(JSON.stringify(initial))).length).toBeLessThan(15000);
    const encoder = new Encoder(program.art, () => {});
    const decoder = new Decoder(new ArtReader(program.rom));
    const picture = (frame: number) => decoder.decode(encoder.encode(shownBy(c, frame), [], frame));
    const last = picture(1);
    expect(last.scene.screen).toBe("field");
    c.frame(openMenu);
    for (let i = 2; i <= 46; i++) {
      const sound = i === 2 ? [{ type: "masterVolume" as const, volume: 0 }] : [];
      const packet = encoder.encode(shownBy(c, i), i === 2 ? [{ kind: "master", volume: 0 }] : [], i);
      if (!sound.length) expect(packet).toHaveLength(3);
      expect(decoder.tick(packet)).toEqual({ hold: true, frame: i, input: i, sound });
      c.frame({ buttons: a | right, touch: { x: 12, y: 12 } });
    }
    expect(c.game.party_field_ready()).toBe(0);
    expect(mayOpen(c)).toBeFalse();
    expect(menu(c)).toEqual(initial);
    const hero = initial.members[0];
    if (!hero) throw Error("Missing hero");
    const openRevision = menuRevision(c);
    c.frame(submitMenu({ kind: "setLineup", member: hero.id, row: hero.row === "front" ? "back" : "front" }));
    expect(c.menuResult).toBeNull();
    expect(menuRevision(c)).not.toBe(openRevision);
    expect(c.game.field_root()).toBeGreaterThan(0);
    c.frame(closeMenu);
    for (let i = 0; i < 60 && c.fieldMenu; i++) c.frame(idle);
    expect(c.fieldMenu).toBeNull();
    expect(mayOpen(c)).toBeTrue();
    expect(menuRevision(c)).not.toBe(revision);
    const resume = encoder.encode(shownBy(c, 120), [], 120);
    const missingMarker = resume.slice(1);
    missingMarker.set(resume.subarray(0, 2));
    expect(() => decoder.tick(missingMarker)).toThrow("Missing resume");
    expect(decoder.decode(resume).scene.screen).toBe("field");
    // Disconnect or cancellation between the X press and the table loads.
    for (const delay of [0, 2, 6, 9, 15]) {
      c.frame(openMenu);
      for (let i = 0; i < delay; i++) c.frame(idle);
      c.frame(closeMenu);
      for (let i = 0; i < 130 && c.fieldMenu; i++) c.frame(idle);
      expect(mayOpen(c)).toBeTrue();
    }
    c.frame(openMenu);
    for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) c.frame(idle);
    const task = c.game.field_root();
    expect(task).toBeGreaterThan(0);
    // The host-disconnected handler replaces X with its own prompt.
    c.view.setUint8(task + 0x248e, 1);
    c.view.setUint32(task + 0x1bb8, 0x2a, true);
    c.view.setUint32(task + 0x1bc0, 0, true);
    c.frame(submitMenu({ kind: "healAll" }));
    expect(c.menuResult).toBe("closed");
    expect(c.fieldMenu).toBeNull();
    expect(shownBy(c, 300).hold).toBeUndefined();
    expect(c.view.getUint16(status(c, hero.id) + 4, true)).toBe(hero.hp);
  },
  30000,
);

function status(c: Console, id: number) {
  const actor = c.view.getUint32(state + 8 + id * 4, true);
  return c.view.getUint32(actor + 0x130, true);
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "field use matches buttons, including MP, stock, status, RNG and Heal All",
  () => {
    const start = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const initial = menu(start);
    const hero = initial.members[0];
    const companion = initial.members[1];
    if (!hero || !companion) throw Error("Missing party");
    const done = [0, 0, ...repeat(b, 9)];
    const cast = (caster: number, row: number, target: number, setup?: "low" | "poison" | "dead") => {
      const c = start.copy();
      const owner = initial.members[caster];
      const spell = owner?.actions[row];
      const recipient = initial.members[target];
      if (!owner || !spell || !recipient) throw Error("Missing spell");
      const at = status(c, recipient.id);
      if (setup === "poison") c.view.setUint32(at, 2, true);
      if (setup === "dead") {
        c.view.setUint32(at, 1, true);
        c.view.setUint16(at + 4, 0, true);
      }
      if (setup === "low") c.view.setUint16(status(c, owner.id) + 6, 0, true);
      const native = c.copy();
      const action = {
        kind: "cast",
        member: owner.id,
        action: spell.id,
        target: spell.scope === "party" ? "party" : recipient.id,
      } as const;
      const result = applyMenu(c, action);
      expect(result).toBe(setup === "low" ? "mp" : spell.scope === "self" && !setup ? "noEffect" : null);
      const route = [
        x,
        right,
        a,
        ...repeat(down, caster),
        a,
        ...repeat(right, Math.floor(row / 8)),
        ...repeat(down, row % 8),
        a,
      ];
      if (setup !== "low" && spell.scope !== "party" && spell.scope !== "self")
        route.push(...repeat(down, target), a);
      compareRoute(c, native, [...route, ...done]);
      sameProgress(c, native);
      const after = menu(c);
      if (!result) expect(after.members[caster]?.mp).toBe(owner.mp - spell.cost);
      if (setup === "poison") expect(c.view.getUint32(status(c, recipient.id), true)).toBe(0);
      if (setup === "dead") expect(after.members[target]?.hp).toBeGreaterThan(0);
    };
    cast(0, 1, 0);
    cast(0, 4, 1);
    cast(1, 1, 0);
    cast(0, 6, 0);
    cast(0, 1, 0, "low");
    cast(0, 2, 0, "poison");
    cast(0, 8, 1, "dead");
    cast(0, 12, 0);
    cast(0, 12, 0, "poison");
    for (const bag of [false, true]) {
      const c = start.copy();
      if (bag) c.view.setUint32(status(c, hero.id), 2, true);
      const native = c.copy();
      const held = companion.held[1];
      const stack = initial.bag[8];
      if (!held || !stack) throw Error("Missing items");
      const from = bag
        ? ({ member: "bag", item: stack.item } as const)
        : { member: companion.id, index: held.index, item: held.item };
      expect(applyMenu(c, { kind: "use", from, target: hero.id })).toBeNull();
      compareRoute(c, native, [x, a, a, ...(bag ? [up, up, a, right] : [down, a, down]), a, a, a, ...done]);
      sameProgress(c, native);
      if (bag) expect(c.view.getUint32(status(c, hero.id), true)).toBe(0);
      else expect(menu(c).members[0]?.hp).toBeGreaterThan(hero.hp);
    }
    for (const index of [97, 98]) {
      const c = start.copy();
      const item = initial.bag[index];
      if (!item?.use) throw Error("Missing recovery item");
      if (!item.use.party) {
        const at = status(c, companion.id);
        c.view.setUint32(at, 1, true);
        c.view.setUint16(at + 4, 0, true);
      }
      const native = c.copy();
      const from = { member: "bag", item: item.item } as const;
      expect(applyMenu(c, { kind: "use", from, target: item.use.party ? "party" : companion.id })).toBeNull();
      const path = [
        x,
        a,
        a,
        up,
        up,
        a,
        ...repeat(right, Math.floor(index / 8)),
        ...repeat(down, index % 8),
        a,
        a,
      ];
      if (!item.use.party) path.push(down, a);
      compareRoute(c, native, [...path, ...done]);
      sameProgress(c, native);
    }
    const c = start.copy(),
      native = start.copy();
    expect(applyMenu(c, { kind: "healAll" })).toBeNull();
    compareRoute(c, native, [x, right, up, a, a, ...repeat(0, 12), a, b, b, b]);
    sameProgress(c, native);
    expect(menu(c).members.every((m) => m.hp === m.hpMax)).toBeTrue();
    expect(applyMenu(c, { kind: "healAll" })).toBe("noEffect");
    compareRoute(c, native, [x, right, up, a, a, 0, 0, ...repeat(b, 7)]);
    sameProgress(c, native);
  },
  60000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a disconnected guest cancels a queued cast on the shared clock, including after replay",
  async () => {
    const program = loadProgram(DQIX_ROM, "");
    const accounts = new Accounts(openDatabase(":memory:"));
    async function open(file: string) {
      const save = readFileSync(join(DQIX_PARTY_SAVES, file));
      const { id } = accounts.provision(save);
      const hero = accounts.list(id)[0]?.id;
      if (!hero) throw Error("Missing Hero");
      const game = await Game.open(accounts.db, program, hero, save);
      for (let i = 0; i < 2400 && !game.console.game.party_ready(0); i++)
        game.advance({ buttons: i % 24 < 4 ? a : 0 });
      return game;
    }
    try {
      const host = await open("f0.sav");
      const guest = await open("f1.sav");
      guest.advance(openMenu);
      expect(canJoin([host], guest)).toContain("menus");
      expect(() => Visit.start(host, guest)).toThrow("Menu open");
      guest.advance(closeMenu);
      for (let i = 0; i < 180 && guest.console.fieldMenu; i++) guest.advance(idle);
      const group = Visit.start(host, guest);
      for (let i = 0; i < 500; i++) group.advance([]);
      const hero = menu(guest.console).members.find((m) => m.hero);
      const spell = hero?.actions[1];
      if (!hero || !spell) throw Error("Missing caster");
      const cast = submitMenu({ kind: "cast", member: hero.id, action: spell.id, target: hero.id });
      group.advance([idle, openMenu]);
      for (let i = 0; i < 60 && !guest.console.fieldMenu?.ready; i++) group.advance([idle, idle]);
      expect(guest.console.game.party_field_ready()).toBe(0);
      expect(idleGuestMenu(guest)).toBeTrue();
      const beforeLook = [host.console.state(), guest.console.state()];
      const picture = new MenuLooks(program.rom).show(hero, null);
      expect(picture).toBeTruthy();
      for (const [i, seat] of [host, guest].entries())
        expect(Buffer.compare(beforeLook[i] ?? new Uint8Array(), seat.console.state())).toBe(0);
      group.advance([idle, { ...cast, menuId: "first" }]);
      for (let i = 0; i < 60 && !guest.console.fieldMenu?.waiting; i++) group.advance([idle, idle]);
      expect(guest.console.fieldMenu?.waiting).toBe(1);
      group.advance([idle, { ...cast, menuId: "second" }]);
      expect(guest.console.menuResults).toContainEqual({ id: "second", reason: "busy" });
      const resumed = await Visit.open(accounts.db, program, host.hero);
      const c = resumed.seats.get(1)?.console;
      if (!c) throw Error("Missing seat");
      expect(c.fieldMenu).toEqual(guest.console.fieldMenu);
      for (let i = 0; i < 180 && c.fieldMenu; i++) resumed.advance([idle]);
      expect(c.fieldMenu).toBeNull();
      expect(guest.receipts.find("first")?.reason).toBe("closed");
      expect(guest.receipts.find("second")).toBeUndefined();
      expect(menu(c).members.find((m) => m.hero)).toEqual(hero);
      const seat = resumed.seats.get(1);
      if (!seat) throw Error("Missing guest");
      const events: MenuUpdate[] = [];
      const stream = new MenuStream();
      const socket = new MenuChannel(seat, (m) => {
        if (m.type !== "battlePrompt") events.push(stream.receive(m));
      });
      socket.publish(resumed.room);
      function tick() {
        resumed.advance([idle, socket.input(idle, resumed.room)]);
        socket.publish(resumed.room);
      }
      function request(id: string, action: MenuRequest["action"], revision = events.at(-1)?.state?.revision) {
        if (!revision) throw Error("No revision");
        socket.receive({ type: "menu", action, id, revision });
      }
      request("open", { kind: "openMenu" });
      for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) tick();
      const revision = events.at(-1)?.state?.revision;
      request("held", cast.menu);
      tick();
      expect(c.fieldMenu?.waiting).toBe(1);
      expect(idleGuestMenu(seat)).toBeFalse();
      request("blocked", cast.menu, revision);
      expect(events.at(-1)).toMatchObject({ reason: "busy" });
      expect(seat.receipts.find("blocked")).toBeUndefined();
      for (let i = 0; i < 150 && !seat.receipts.find("held"); i++) tick();
      expect(seat.receipts.find("held")?.reason).toBeUndefined();
      expect(readMenu(c)?.members.find((m) => m.hero)?.mp).toBe(hero.mp - spell.cost);
      request("blocked", cast.menu, revision);
      tick();
      expect(events.at(-1)).toMatchObject({ reason: "stale" });
      request("close", { kind: "closeMenu" }, revision);
      for (let i = 0; i < 180 && c.fieldMenu; i++) tick();
      expect(seat.receipts.find("close")).toEqual({ type: "actionReply", id: "close" });
      expect(menu(c).members.find((m) => m.hero)?.mp).toBe(hero.mp - spell.cost);
      const replayed = await Visit.open(accounts.db, program, host.hero);
      for (const [id, player] of resumed.seats) {
        const seat = replayed.seats.get(id);
        if (!seat) throw Error("Missing seat");
        expect(Buffer.compare(player.console.state(), seat.console.state())).toBe(0);
      }
      request("reopen", { kind: "openMenu" });
      for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) tick();
      expect(idleGuestMenu(seat)).toBeTrue();
      resumed.leave(1);
      expect(c.fieldMenu).toBeNull();
      const home = await Game.open(accounts.db, program, seat.hero, null);
      expect(Buffer.compare(home.console.state(), c.state())).toBe(0);
      expect(readMenu(home.console)?.members.find((m) => m.hero)?.mp).toBe(hero.mp - spell.cost);
    } finally {
      accounts.db.close();
    }
  },
  60000,
);

function input(ui: BrowserMenu, buttons: number, point?: { x: number; y: number }) {
  ui.buttons.change(buttons, point);
  ui.input(point);
}

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "Misc. skips Quick Save and routes each remaining row in all five languages",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const { rom } = program;
    const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
    const original = menu(field(program, DQIX_BASE_SAVE));
    for (const language of [1, 2, 3, 4, 5]) {
      for (const enabled of [false, true]) {
        const menu = { ...original, skills: enabled, callToArms: enabled };
        // One extra Down must wrap directly to Heal All.
        const rows = enabled
          ? (["healAll", "tactics", "skills", "tricks", "profile", "volume", "call", "healAll"] as const)
          : (["healAll", "tactics", "tricks", "profile", "volume", "healAll"] as const);
        for (const [index, page] of rows.entries()) {
          const sent: MenuRequest[] = [];
          const ui = new BrowserMenu(
            rom,
            { family: "Test", weight: 600, glyphs },
            (m) => sent.push(m),
            () => {},
          );
          const state = { menu, open: false, language, revision: crypto.randomUUID() };
          ui.receive({ type: "menuState", state });
          input(ui, x);
          input(ui, 0);
          const open = sent.shift();
          if (!open) throw Error("No menu request");
          ui.receive({ type: "actionReply", id: open.id, state: { ...state, open: true } });
          for (const key of [right, up, a, ...repeat(down, index), a]) {
            input(ui, key);
            input(ui, 0);
          }
          if (page === "tactics") expect(ui.page).toBe("tactics");
          else
            expect(sent.map((m) => m.action)).toEqual([
              page === "healAll" ? { kind: "healAll" } : { kind: "nativePage", page },
            ]);
        }
      }
    }
  },
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "browser selections produce the same portable save as buttons, including paging and cursor choices",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const { rom } = program;
    const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
    const start = field(program, DQIX_BASE_SAVE);
    const original = menu(start);
    const routes: [MenuAction["kind"], number[]][] = [
      ["moveGear", [x, down, a, 0, a, 0, a, down, a, down, a, right, a, ...repeat(b, 7)]],
      ["discardGear", [x, down, a, 0, a, 0, a, down, a, down, down, a, 0, a, 0, a, ...repeat(b, 7)]],
      ["discardGear", [x, down, a, 0, a, 0, a, down, right, a, down, down, a, 0, a, 0, a, ...repeat(b, 7)]],
      ["sortBag", [x, a, a, up, up, a, BUTTONS.select, ...repeat(b, 7)]],
      ["sortGear", [x, down, a, 0, a, 0, down, down, a, BUTTONS.select, ...repeat(b, 7)]],
      ["sortGear", [x, down, a, 0, a, 0, a, BUTTONS.select, ...repeat(b, 7)]],
      ["setLineup", [...tactics, right, a, ...close]],
      ["setTactics", [...tactics, down, a, down, a, ...close]],
      ["equip", equipmentRoute(0, 0, 0)],
      ["unequip", equipmentRoute(1, 0, -1)],
      ["cast", [x, right, a, a, down, a, a, 0, 0, ...repeat(b, 9)]],
      ["healAll", [x, right, up, a, a, ...repeat(0, 12), a, b, b, b]],
      ["use", [x, a, a, down, a, down, a, a, a, 0, 0, ...repeat(b, 9)]],
      ["transfer", [x, a, a, down, a, down, a, down, a, a, down, a, 0, 0, ...repeat(b, 7)]],
      ["discard", [x, a, a, down, a, down, a, down, down, a, 0, a, 0, 0, ...repeat(b, 7)]],
      ["organise", [x, a, a, up, a, a, 0, a, 0, 0, ...repeat(b, 7)]],
    ];
    for (const [kind, path] of routes) {
      const outbound: MenuRequest[] = [];
      const ui = new BrowserMenu(
        rom,
        { family: "Test", weight: 600, glyphs },
        (m) => outbound.push(m),
        () => {},
      );
      const state = { menu: original, open: false, language: 1, revision: crypto.randomUUID() };
      ui.receive({ type: "menuState", state });
      for (const buttons of path) {
        if (!buttons) continue;
        input(ui, buttons);
        input(ui, 0);
        const first = outbound[0];
        if (first?.action.kind === "openMenu") {
          outbound.shift();
          ui.receive({
            type: "actionReply",
            id: first.id,
            state: { ...state, open: true, revision: crypto.randomUUID() },
          });
        }
        if (outbound.length) break;
      }
      const action = outbound[0]?.action;
      expect(action?.kind, kind).toBe(kind);
      if (!action || action.kind === "closeMenu" || action.kind === "openMenu") throw Error("Missing choice");
      if (kind === "transfer" || kind === "use") {
        expect(ui.page).toBe("held");
        input(ui, a);
        input(ui, 0);
        expect(ui.page).toBe("held");
        input(ui, b);
        expect(ui.page).toBe("holders");
      }
      const actual = start.copy(),
        native = start.copy();
      expect(applyMenu(actual, action), kind).toBeNull();
      compareRoute(actual, native, path);
      sameProgress(actual, native);
    }
    for (const language of [1, 2, 3, 4, 5]) {
      const outbound: MenuRequest[] = [];
      const ui = new BrowserMenu(
        rom,
        { family: "Test", weight: 600, glyphs },
        (m) => outbound.push(m),
        () => {},
      );
      ui.receive({
        type: "menuState",
        state: { menu: original, open: false, language, revision: crypto.randomUUID() },
      });
      input(ui, 0, { x: 226, y: 24 });
      input(ui, 0);
      expect(ui.page).toBe("root");
      expect(ui.picture?.letters.length).toBeGreaterThan(30);
      for (const key of [up, a, a]) {
        input(ui, key);
        input(ui, 0);
      }
      expect(ui.memberDetails).toBeTrue();
      const stats = ui.info?.letters.length;
      input(ui, a);
      input(ui, 0);
      expect(ui.info?.letters.length).toBeGreaterThan(20);
      expect(ui.info?.letters.length).not.toBe(stats);
      for (const key of [b, b, down, a, a, up, up, a, right, a, b, b, b, b, b]) {
        input(ui, key);
        input(ui, 0);
      }
      expect(ui.active).toBeFalse();
      expect(outbound).toHaveLength(1);
      const open = outbound[0];
      if (!open) throw Error("No request");
      ui.receive({
        type: "actionReply",
        id: open.id,
        state: { menu: original, open: true, language, revision: crypto.randomUUID() },
      });
      expect(outbound[1]?.action.kind).toBe("closeMenu");
    }
  },
  60000,
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "native handovers stop on the original pages, including the teleport list",
  () => {
    const start = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const member = menu(start).members[0],
      spell = member?.actions[0],
      item = member?.held[0];
    if (!member || !spell || !item) throw Error("Missing owner");
    const choices: [MenuAction, number][] = [
      [{ kind: "nativeColour", member: member.id }, 28],
      [{ kind: "nativePage", page: "records" }, 43],
      [{ kind: "nativePage", page: "maps" }, 43],
      [{ kind: "nativePage", page: "skills" }, 31],
      [{ kind: "nativePage", page: "tricks" }, 33],
      [{ kind: "nativePage", page: "volume" }, 35],
      [{ kind: "nativePage", page: "profile" }, 43],
      [{ kind: "nativeSpell", member: member.id, action: spell.id }, 20],
      [{ kind: "nativeItem", from: { member: member.id, index: 0, item: item.item } }, 38],
    ];
    for (const [action, page] of choices) {
      const c = start.copy();
      c.frame(openMenu);
      for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) c.frame(idle);
      const root = c.game.field_root();
      c.frame(submitMenu(action));
      for (let i = 0; i < 130 && c.fieldMenu; i++) c.frame(idle);
      expect(c.menuResult).toBeNull();
      expect(c.fieldMenu).toBeNull();
      expect(c.view.getUint32(root + 0x1bb8, true)).toBe(page);
    }
  },
  30000,
);

const cartridge = process.env.DQIX_CARTRIDGE;
test.skipIf(!cartridge || !DQIX_ROM)(
  "merchant purchases, equipment, sales and refusals match the original through the next field save",
  () => {
    const dir = join(cartridge ?? "", "field", "shop");
    const start = new Console(loadProgram(DQIX_ROM, ""), {
      bootTime: 1230768000,
      save: readFileSync(join(dir, "input.sav")),
    });
    for (let i = 0; i < 2400 && !start.game.party_ready(0); i++) start.frame({ buttons: i % 24 < 4 ? a : 0 });
    // Swap only the facility tag, before the game loads the shop record.
    // This exercises all stock lists with the same party, including mixed
    // vendors and the two special-price merchants that keep native controls.
    const tag = 0x02108d20;
    const keys = readFileSync(join(dir, "controls"), "utf8")
      .split("\n")
      .map((line) => Number.parseInt(line, 10) || 0);
    for (const buttons of keys) {
      start.frame({ buttons });
      if (start.view.getInt32(tag - 4, true) > 0 && start.view.getInt16(tag, true) === 32) break;
    }
    const records = Buffer.from(start.models.program.rom.file("data/bin/menu/shopdata1.bin"));
    const enter = (c: Console) => {
      for (let i = 0; i < 130; i++) c.frame(idle);
    };
    for (let i = 0; i < records.readUInt32LE(36); i++) {
      const offset = 52 + 100 * i;
      const c = start.copy();
      const id = records.readInt32LE(offset);
      c.view.setInt16(tag, id, true);
      enter(c);
      if (records.readInt32LE(offset + 80) !== 100) {
        expect(c.game.shop_root()).toBe(0);
        expect(c.game.shop_greeting()).toBe(0);
        continue;
      }
      const merchant = menu(c).shop;
      expect(merchant?.id).toBe(id);
      const stock = Array.from({ length: 18 }, (_, j) => records.readInt32LE(offset + 8 + 4 * j)).filter(
        (item) => item > 0,
      );
      expect(merchant?.stock.map((r) => r.item)).toEqual(stock);
    }
    // In a separate fixture, make the story follower an ordinary companion
    // before the game builds its member list. The original fixture excludes it.
    const two = start.copy();
    const companion = two.view.getUint32(state + 8 + 3 * 4, true);
    two.view.setUint32(companion + 0x1c4, 0, true);
    two.view.setUint8(two.view.getUint32(companion + 0x150, true) + 0x56b, 0);
    enter(two);
    enter(start);
    expect(menu(two).members.map((m) => m.id)).toEqual([0, 3]);
    const shop = menu(start).shop;
    const herb = shop?.stock[0],
      weapon = shop?.stock[4],
      owner = menu(start).members[0],
      held = owner?.held[0],
      bag = menu(start).bag[1];
    if (!shop || !herb || !weapon || !owner || !held || !bag) throw Error("Missing test merchant");
    const weaponBefore = owner.equipment.find((e) => e.slot === weapon.slot)?.item;
    if (!weaponBefore) throw Error("Missing weapon");
    const buy: MenuAction = { kind: "buy", item: herb.item, count: 1, recipient: "bag", equip: [] };
    const equip = { ...buy, item: weapon.item, equip: [owner.id] };
    const price = { x: 220, y: 78 };
    const run = (steps: [MenuAction, string, MenuRefusal?][], gold = 2000, initial = start) => {
      const actual = initial.copy(),
        native = initial.copy();
      for (const c of [actual, native]) c.view.setUint32(party + 0xf6c, gold, true);
      for (const [action, path, reason] of [
        ...steps,
        [{ kind: "leaveShop" }, "bb"] as [MenuAction, string],
      ]) {
        let first = true;
        for (const [place, key] of [...path].entries()) {
          const buttons =
            key === "a" ? a : key === "b" ? b : key === "d" ? down : key === "l" ? BUTTONS.left : up;
          for (let i = 0; i < (buttons === a || buttons === b ? 122 : 24); i++) {
            if (key === "t") native.frame({ buttons: 0, touch: i < 3 ? price : undefined });
            else native.frame({ buttons: i < 3 ? buttons : 0 });
            actual.frame(
              first
                ? submitMenu(action)
                : action.kind === "leaveShop" && place > 0
                  ? { buttons: i < 3 ? buttons : 0 }
                  : idle,
            );
            if (first) expect(actual.menuResult, path).toBe(reason ?? null);
            first = false;
          }
        }
        expect(actual.view.getUint32(party + 0xf6c, true), path).toBe(
          native.view.getUint32(party + 0xf6c, true),
        );
      }
      sameProgress(actual, native);
    };
    run([[{ ...equip, count: 2, equip: [3, 0] }, "aaddddauaaadaaaaaab"]], 2000, two);
    run([[{ ...equip, count: 3, equip: [0, 0, 0] }, `aaddddauu${"aaa".repeat(4)}b`]], 2000, two);
    run([
      [equip, "aaddddaaaaabb"],
      [{ kind: "sell", from: { member: "wardrobe", item: weaponBefore }, count: 1 }, "dadaaaaabbb"],
    ]);
    run([
      [
        { kind: "sell", from: { member: owner.id, item: held.item, index: held.index }, count: 1 },
        "daaaaaabbb",
      ],
    ]);
    // Put a protected item and a last-copy warning in the same hand.
    const actor = start.view.getUint32(state + 8 + owner.id * 4, true);
    const handSlot = start.view.getUint32(actor + 0x150, true) + 0x454 + held.index * 2;
    const sellHeld = (item: number): MenuAction => ({
      kind: "sell",
      from: { member: owner.id, item, index: held.index },
      count: 1,
    });
    start.view.setInt16(handSlot, 22034, true);
    run([[sellHeld(22034), "daaaaaaabbb", "protected"]]);
    start.view.setInt16(handSlot, 22035, true);
    expect(menu(start).shop?.sales[22035]?.warning).toBeTrue();
    run([[sellHeld(22035), "daaaaaaaabbb"]]);
    start.view.setInt16(handSlot, held.item, true);
    run([[{ kind: "sell", from: { member: "bag", item: bag.item }, count: 2 }, "daaadadauaabbb"]]);
    run([[equip, "aaddddaa", "gold"]], 0);
    run(
      [
        [
          { kind: "sell", from: { member: owner.id, item: held.item, index: held.index }, count: 1 },
          "daaaaaaa",
          "limit",
        ],
      ],
      9999999,
    );
    run([
      [{ ...buy, count: herb.capacity, equip: [] }, "aaalaadaab"],
      [{ ...buy, equip: [] }, "aaab", "full"],
    ]);
    run([[{ ...buy, count: 9, recipient: owner.id, equip: [] }, "aaauuuuuuuuaaaabbb"]]);
    let seed = 5;
    for (let i = 0; i < 6; i++) {
      seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
      const count = 1 + (seed % 5);
      const hand = !!(seed & 8);
      run([
        [
          { ...buy, count, recipient: hand ? owner.id : "bag", equip: [] },
          `aaa${"u".repeat(count - 1)}aa${hand ? "" : "d"}aabb`,
        ],
        [
          { kind: "sell", from: { member: "bag", item: bag.item }, count: 1 + ((seed >>> 8) % 3) },
          `daaadada${"u".repeat((seed >>> 8) % 3)}aabbb`,
        ],
        [{ ...buy, count: 1, recipient: "bag", equip: [] }, "uaaaaadaabb"],
      ]);
    }
    const { rom } = start.models.program;
    const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
    for (const language of [1, 2, 3, 4, 5]) {
      const sent: MenuRequest[] = [];
      const ui = new BrowserMenu(
        rom,
        { family: "Test", weight: 600, glyphs },
        (m) => sent.push(m),
        () => {},
      );
      const show = () =>
        ui.receive({
          type: "menuState",
          state: { menu: menu(start), language, open: true, revision: crypto.randomUUID() },
        });
      const press = (keys: number[]) => {
        for (const key of keys) {
          input(ui, key);
          input(ui, 0);
        }
      };
      show();
      press([a, a, a, up, a]);
      expect(sent).toHaveLength(0);
      show(); // A revised quote cancels the draft.
      press([a, a, a]);
      input(ui, 0, price);
      input(ui, 0);
      press([up, a, a, down, a]);
      expect(sent.map((m) => m.action)).toEqual([{ ...buy, count: 2 }]);
    }
    run([[{ ...buy, count: 2 }, "aaatuaadaabb"]]);
    const before = start.state();
    for (const action of [
      { ...equip, count: 100 },
      { ...equip, equip: [3] },
      { ...equip, item: 0 },
      { ...equip, equip: [0, 0] },
    ]) {
      const copy = start.copy();
      copy.frame(submitMenu(action));
      expect(copy.menuResult).toBeTruthy();
      expect(menu(copy)).toEqual(menu(start));
    }
    expect(Buffer.compare(before, start.state())).toBe(0);
  },
  120000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "Important Items uses the same rows and descriptions as the original without leaving the local menu",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const c = field(program, join(DQIX_PARTY_SAVES, "f0.sav"));
    const original = menu(c);
    const { rom } = program;
    const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
    const font = { family: "Test", weight: 600, glyphs };
    const requests: MenuRequest[] = [];
    const ui = new BrowserMenu(
      rom,
      font,
      (m) => requests.push(m),
      () => {},
    );
    const state = { menu: original, open: false, language: 1, revision: crypto.randomUUID() };
    ui.receive({ type: "menuState", state });
    const tap = (key: number) => {
      input(ui, key);
      input(ui, 0);
      keys([key], (buttons) => c.frame({ buttons }));
    };
    tap(x);
    const root = c.game.field_root();
    ui.receive({ type: "actionReply", id: requests[0]?.id ?? "", state: { ...state, open: true } });
    tap(a);
    tap(down);
    tap(a);
    const chosen = requests[1];
    if (chosen?.action.kind !== "itemCategory") throw Error("Missing category");
    const updated = { ...original, lastItems: chosen.action.page };
    ui.receive({ type: "actionReply", id: chosen.id, state: { ...state, open: true, menu: updated } });
    const d = menuData(rom, 1);
    const panel = new Panel(rom, font);
    expect(original.important.length).toBeGreaterThan(1);
    expect(readList(c, "")?.list.rows).toHaveLength(original.important.length);
    for (const entry of original.important) {
      expect(ui.page).toBe("important");
      expect(c.view.getInt16(root + 0x1c22, true)).toBe(entry.item);
      expect(ui.info?.letters).toEqual(
        description(panel, d, entry.item, undefined, undefined, 0, entry).letters,
      );
      tap(down);
    }
    tap(a);
    expect(ui.page).toBe("important");
    tap(b);
    expect(ui.page).toBe("items");
    expect(ui.info).toBeUndefined();
    tap(b);
    expect(ui.page).toBe("root");
    tap(b);
    expect(ui.active).toBeFalse();
    expect(mayOpen(c)).toBeTrue();
    expect(requests.map((m) => m.action.kind)).toEqual(["openMenu", "itemCategory", "closeMenu"]);
  },
);

test.skipIf(!DQIX_ROM || !DQIX_BASE_SAVE)(
  "a short last page keeps the selected item, restricts arrow taps and drops stale details",
  () => {
    const program = loadProgram(DQIX_ROM, "");
    const original = menu(field(program, DQIX_BASE_SAVE));
    const { rom } = program;
    const glyphs = readGlyphs(rom.file("data/pack_lv5/fi_s7.bin"), rom.file("data/pack_lv5/fd_s7.bin"));
    const font = { family: "Test", weight: 600, glyphs };
    const d = menuData(rom, 1);
    const panel = new Panel(rom, font);
    // Exercise a partial second page without depending on quest progression.
    const rows = original.bag.slice(0, 11);
    expect(rows).toHaveLength(11);
    const requests: MenuRequest[] = [];
    const ui = new BrowserMenu(
      rom,
      font,
      (m) => requests.push(m),
      () => {},
    );
    const offer = (important: Menu["important"], open = true) => ({
      menu: { ...original, lastItems: "important" as const, important },
      open,
      language: 1,
      revision: crypto.randomUUID(),
    });
    const tap = (key: number, x?: number, y?: number) => {
      input(ui, key, x === undefined || y === undefined ? undefined : { x, y });
      input(ui, 0);
    };
    const check = (i: number) => {
      const row = rows[i];
      if (!row) throw Error("Missing row");
      expect(ui.info?.letters).toEqual(description(panel, d, row.item, undefined, undefined, 0, row).letters);
    };
    ui.receive({ type: "menuState", state: offer(rows, false) });
    tap(x);
    ui.receive({ type: "actionReply", id: requests[0]?.id ?? "", state: offer(rows) });
    tap(a);
    tap(down);
    tap(a);
    check(0);
    tap(up);
    check(7);
    tap(right);
    check(10);
    tap(down);
    check(8);
    tap(0, 110, 29);
    check(9);
    tap(0, 110, 68);
    check(9);
    tap(0, 175, 125);
    check(9);
    tap(0, 100, 125);
    check(1);
    tap(0, 230, 125);
    check(9);
    ui.receive({ type: "menuState", state: offer(rows.slice(1)) });
    check(9);
    ui.receive({ type: "menuState", state: offer([]) });
    expect(ui.page).toBe("items");
    expect(ui.info).toBeUndefined();
    tap(a);
    expect(ui.page).toBe("items");
    expect(ui.picture?.letters.some((letter) => letter.y >= 144)).toBeTrue();
    expect(requests.map((m) => m.action.kind)).toEqual(["openMenu"]);
  },
);

test.skipIf(!DQIX_ROM || !process.env.DQIX_QUESTS)(
  "a grotto keeps the menu overlay loaded but returns to the field after B",
  () => {
    const c = field(loadProgram(DQIX_ROM, ""), join(process.env.DQIX_QUESTS ?? "", "grotto/start.sav"));
    c.frame(openMenu);
    for (let i = 0; i < 60 && !c.fieldMenu?.ready; i++) c.frame(idle);
    expect(c.fieldMenu?.ready).toBeTrue();
    expect(shownBy(c, 1).scene.fieldMenu).toBeTrue();
    c.frame(closeMenu);
    for (let i = 0; i < 60; i++) c.frame(idle);
    const shown = shownBy(c, 2);
    expect(c.memory[0x01ffd364]).toBe(2);
    expect(shown.scene.fieldMenu).toBeUndefined();
    addWalking(c, shown, 0);
    expect(shown.walk).toBeDefined();
  },
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "reopening X immediately after Important Items cannot hold a half-faded map",
  () => {
    const c = field(loadProgram(DQIX_ROM, ""), join(DQIX_PARTY_SAVES, "f0.sav"));
    // A player can still reach the original list before the browser adopts X.
    keys([x, a, down, a], (buttons) => c.frame({ buttons }));
    for (const buttons of [b, b, 0, 0, 0, 0, b, b]) c.frame({ buttons });
    for (let i = 0; i < 10 && c.game.field_root() <= 0; i++) c.frame(idle);
    c.frame({ buttons: 0, menu: "resume" });
    expect(c.fieldMenu?.ready).toBeTrue();
    c.frame(closeMenu);
    for (let i = 0; i < 90 && !(c.game.field_menu() & 1); i++) c.frame(idle);
    c.frame(idle);
    expect(mayOpen(c)).toBeTrue();
    expect(c.view.getUint16(0x0400106c, true) & 31).toBeGreaterThan(0);
    c.frame(openMenu);
    expect(shownBy(c, 1).hold).toBeUndefined();
    for (let i = 0; i < 90 && c.fieldMenu?.returning; i++) c.frame(idle);
    expect(shownBy(c, 1).hold).toBeTrue();
    expect(c.view.getUint16(0x0400106c, true) & 31).toBe(0);
  },
);
