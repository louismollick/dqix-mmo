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
  "native tactics and lineup match sampled changes and later saves",
  () => {
    const c = field(loadProgram(DQIX_ROM, ""), DQIX_BASE_SAVE);
    const native = c.copy();
    let seed = 41;
    const sample = (n: number) => {
      seed = (Math.imul(seed, 1664525) + 1013904223) >>> 0;
      return Math.floor((seed / 2 ** 32) * n);
    };
    for (let i = 0; i < 10; i++) {
      const { members, tactics: choices } = menu(c);
      const index = i === 0 ? 0 : sample(members.length);
      const member = members[index];
      if (!member) throw Error("Missing party member");
      const route = [...tactics, ...Array<number>(index).fill(down)];
      let action: MenuAction;
      if (member.tactic === null || sample(2) === 0) {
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
      sameProgress(c, native);
    }
    keys([0, 0], (buttons) => {
      native.frame({ buttons });
      c.frame({ buttons });
    });
    sameProgress(c, native);
  },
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
  },
);
