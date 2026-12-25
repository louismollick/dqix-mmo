import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { BUTTONS, Console, type Language, loadProgram, type Program } from "./console.ts";
import { Party } from "./party.ts";
import { hasQuickSave, SLOT, storable, summarize } from "./save.ts";

// Single-Hero saves from make-test-save, players 0..3. f0..f3 start
// in Western Stornway and 1..3 at the inn. p1 starts in the field
// with three companions.
const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
const withSaves = test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES);
const { right, left, up, down, a, x } = BUTTONS;

function hero(c: Console) {
  const word = (at: number) => c.view.getUint32(at, true);
  const state = 0x020f33d8;
  const slot = word(state + 0x3ac);
  const object = word(state + 8 + slot * 4);
  const data = word(object + 0x150);
  return {
    slot,
    zone: c.view.getUint16(0x020fb3f0, true),
    position: [word(object + 0x44), word(object + 0x48), word(object + 0x4c)],
    roster: c.memory.slice(0x020f8af5, 0x020f8af5 + c.view.getUint8(0x020f8af9)),
    gold: word(state + 0x2a04 + 0xf6c),
    xp: word(data + 0x138 + 4 * word(data + 0x950)),
    // Chapter, step, substep and progress, then the records and flags
    // serialized by WriteSaveData_020a9eb8.
    story: c.memory.slice(state + 0x5cb0, state + 0x5cc0),
    flags: c.memory.slice(0x02108844, 0x02108844 + 0x333),
  };
}

function boot(program: Program, save: Uint8Array, language: Language) {
  const player = new Console(program, { save, bootTime: 1760000000, language });
  expect(player.game.party_ready(1)).toBe(0);
  for (let i = 0; i < 2000 && !player.game.party_ready(0); i++)
    player.frame({ buttons: i >= 600 && i % 200 < 5 ? a : 0 });
  expect(player.game.party_ready(0)).toBe(1);
  return player;
}

function visit(guests: string[], walk: number) {
  const program = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
  function load(name: string, slot: number) {
    const language: Language = ([2, 3, 4, 5] as const)[slot] ?? 1;
    const save = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
    const player = boot(program, save, language);
    // Stand somewhere different from the saved spot before accepting.
    if (slot && hero(player).zone === 20002) {
      for (let f = 0; f < 70; f++) player.frame({ buttons: f < slot * 10 ? left : 0 });
    }
    return { player, home: hero(player), save, language };
  }
  const host = load("f0", 0);
  const players = [host];
  const party = new Party(host.player);
  let frame = 0;
  for (const [index, name] of guests.entries()) {
    const i = index + 1;
    const guest = load(name, i);
    players.push(guest);
    expect(party.join(guest.player)).toBe(i);
    const ready = () =>
      players.every(
        ({ player }) =>
          player.memory[0x020f8af9] === i + 1 &&
          (i === guests.length ? frame === walk : player.game.party_ready(i + 1)),
      );
    while (frame < walk && !ready()) {
      party.frame([]);
      frame++;
    }
    expect(ready()).toBe(true);
    for (const [slot, { player, language }] of players.entries()) {
      expect(hero(player)).toMatchObject({ slot, zone: 20002 });
      expect(player.memory[0x020f33d8 + 5]).toBe(language);
    }
  }

  const path = [left, left | up, right | up, right | down, right, right | up, right, up];
  const owner = () => host.player.memory[0x02108ea8 + 4];
  for (; frame < walk + 800 && owner() === 255; frame++) {
    const buttons = path[Math.floor((frame - walk) / 80) % path.length] ?? 0;
    party.frame(players.map(() => ({ buttons })));
  }
  expect(owner()).toBeLessThan(players.length);
  function fight(frames: number) {
    for (let f = 0; f < frames; f++, frame++)
      party.frame(players.map((_, slot) => ({ buttons: (frame + slot * 7) % 20 < 5 ? a : 0 })));
  }
  return { program, host, players, party, owner, fight };
}

withSaves(
  "four Heroes playing in different languages fight, lose the battle owner and go home",
  () => {
    const { players, party, owner, fight } = visit(["1", "2", "3"], 700);
    expect(owner()).toBe(1);
    fight(195);
    expect(owner()).toBe(1);
    party.leave(1);
    fight(905);
    for (const [slot, { player, home }] of players.entries()) {
      if (slot === 1) {
        expect(hero(player)).toEqual(home);
        continue;
      }
      expect(player.memory[0x020f8af9]).toBe(3);
      const earned = hero(player);
      expect(earned.gold).toBeGreaterThan(home.gold);
      expect(earned.xp).toBeGreaterThan(home.xp);
      if (slot) {
        party.leave(slot);
        expect(hero(player)).toEqual({ ...home, gold: earned.gold, xp: earned.xp });
      }
    }
    for (let f = 0; f < 100; f++) party.frame([]);
    for (const { player, save, language } of players) {
      expect(player.memory[0x020f8af9]).toBe(1);
      expect(player.memory[0x020f33d8 + 5]).toBe(language);
      expect(Buffer.compare(player.save, save)).toBe(0);
    }
  },
  20000,
);

function quickSave(player: Console) {
  // X, Misc., Quick Save, then confirm the prompts in each language.
  for (const button of [x, right, up, a, up, a, a, a, a, a, a]) {
    const frames = button === a || button === x ? 90 : 25;
    for (let f = 0; f < frames; f++) player.frame({ buttons: f < 4 ? button : 0 });
    if (hasQuickSave(player.save)) return player.save.slice();
  }
  throw new Error("Quick Save did not finish");
}

for (const guests of [["p1"], ["f1", "f2"], ["f1", "f2", "f3"]]) {
  withSaves(
    `${guests.length + 1} Heroes join in the field, win, leave and reload their own saves`,
    () => {
      const { program, host, players, party, owner, fight } = visit(guests, 600);
      fight(1200);
      expect(owner()).toBe(255);
      const expected = players.map(({ player, home, language, save }, slot) => {
        const earned = hero(player);
        expect(earned.gold).toBeGreaterThan(home.gold);
        expect(earned.xp).toBeGreaterThan(home.xp);
        if (slot) {
          expect(earned.position).not.toEqual(home.position);
          party.leave(slot);
        }
        const position = slot ? home.position : earned.position;
        return { player, language, save, result: { ...home, position, gold: earned.gold, xp: earned.xp } };
      });
      for (let f = 0; f < 100 && host.player.receiveParty; f++) party.frame([]);
      for (const { player, language, save, result } of expected) {
        expect(player.receiveParty).toBeUndefined();
        expect(player.game.party_ready(0)).toBe(1);
        expect(hero(player)).toEqual(result);
        const saved = quickSave(player);
        expect(storable(saved, save)).toBe(true);
        expect(Buffer.compare(saved.subarray(0, SLOT), save.subarray(0, SLOT))).toBe(0);
        expect(summarize(saved)?.name).toBe(summarize(save)?.name);
        const fresh = boot(program, saved, language);
        // The game restores the full field order just after control returns.
        for (let f = 0; f < 20; f++) fresh.frame({ buttons: 0 });
        expect(hero(fresh)).toEqual(result);
      }
    },
    20000,
  );
}
