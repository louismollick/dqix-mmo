import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { BUTTONS, Console, loadProgram, type Program } from "../src/console.ts";
import { applyMenu, type MenuAction, mayOpen, readMenu } from "../src/menu.ts";
import { Party } from "../src/party.ts";
import { SLOT } from "../src/save.ts";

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
    expect(applyMenu(c, { kind: "setLineup", member: hero.id, row: hero.row })).toBe("closed");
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
      keys([...route, ...close], (buttons) => {
        native.frame({ buttons });
        c.frame({ buttons: 0 });
      });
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
    expect(applyMenu(host, action)).toBe("member");
    expect(applyMenu(guest, action)).toBeNull();
    const restored = Party.restore(program, group.checkpoint());
    keys([...tactics, right, a, ...close, 0], (buttons) => {
      native.frame([{ buttons: 0 }, { buttons }]);
      group.frame([]);
      restored.frame([]);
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

function equipmentRoute(member: number, row: number, cell: number, single = false) {
  const repeat = (key: number, count: number) => Array<number>(count).fill(key);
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
          keys(equipmentRoute(member, row, cell), (buttons) => {
            native.frame({ buttons });
            c.frame({ buttons: 0 });
          });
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
    keys([...equipmentRoute(0, 2, 0), b, b, 0], (buttons) => {
      native.frame({ buttons });
      c.frame({ buttons: 0 });
    });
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
    expect(applyMenu(host, action)).toBe("member");
    expect(applyMenu(guest, action)).toBeNull();
    const resumed = Party.restore(program, group.checkpoint());
    keys(equipmentRoute(0, 0, 0, true), (buttons) => {
      native.frame([{ buttons: 0 }, { buttons }]);
      group.frame([]);
      resumed.frame([]);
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
    keys(route, (buttons) => {
      native.frame({ buttons });
      c.frame({ buttons: 0 });
    });
    sameProgress(c, native);
  }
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
      keys([x, 0, a, a, ...route, 0, 0, b, b, b, b, b, b, b, 0], (buttons) => {
        native.frame({ buttons });
        direct.frame({ buttons: 0 });
      });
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
    keys([x, a, a, ...give, a, a, 0, 0, b, b, b, b, b, b, b, 0], (buttons) => {
      native.frame({ buttons });
      direct.frame({ buttons: 0 });
    });
    sameProgress(direct, native);
  },
  30000,
);

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "a guest can manage only their own items while both seats advance",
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
    expect(applyMenu(guest, { ...transfer, to: { member: 0, index: 0, item: held.item } })).toBe("member");
    const routes: [MenuAction, number[]][] = [
      [transfer, [a, a, down, a, up, a]],
      [{ kind: "organise", member: slot }, [up, a, a, 0, a]],
      [
        { kind: "discard", from: { member: "bag", item: stack.item } },
        [up, up, a, ...Array<number>(index).fill(down), a, down, down, a, 0, a],
      ],
    ];
    for (const [action, route] of routes) {
      const group = Party.restore(program, checkpoint);
      const native = Party.restore(program, checkpoint);
      const player = group.players.get(slot);
      if (!player) throw Error("Missing guest");
      expect(applyMenu(player, action)).toBeNull();
      keys([x, a, a, ...route, 0, 0, b, b, b, b, b, b, b, 0], (buttons) => {
        native.frame([{ buttons: 0 }, { buttons }]);
        group.frame([]);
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
