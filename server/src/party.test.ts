import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { BUTTONS, Console, type Language, loadProgram } from "./console.ts";
import { Party } from "./party.ts";

// Four single-Hero saves from make-test-save, players 0..3. The host
// (f0.sav) starts in Western Stornway and 1.sav..3.sav at the inn.
const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;

function hero(c: Console) {
  const word = (at: number) => c.view.getUint32(at, true);
  const state = 0x020f33d8;
  const slot = word(state + 0x3ac);
  const object = word(state + 8 + slot * 4);
  const data = word(object + 0x150);
  return {
    slot,
    zone: c.view.getUint16(0x020fb3f0, true),
    x: word(object + 0x44),
    z: word(object + 0x4c),
    gold: word(state + 0x2a04 + 0xf6c),
    xp: word(data + 0x138 + 4 * word(data + 0x950)),
  };
}

test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
  "four Heroes playing in different languages fight, lose the battle owner and go home",
  () => {
    const program = loadProgram(join(import.meta.dir, "../../game/build"), DQIX_ROM);
    function load(name: string, language: Language) {
      const save = readFileSync(join(DQIX_PARTY_SAVES, `${name}.sav`));
      const player = new Console(program, { save, bootTime: 1760000000, language });
      expect(player.game.party_ready(1)).toBe(0);
      for (let i = 0; i < 2000 && !player.game.party_ready(0); i++)
        player.frame({ buttons: i >= 600 && i % 200 < 5 ? BUTTONS.a : 0 });
      return { player, home: hero(player), save, language };
    }
    const players = [load("f0", 2), load("1", 3), load("2", 4), load("3", 5)] as const;
    const party = new Party(players[0].player);
    let frame = 0;
    for (const i of [1, 2, 3] as const) {
      expect(party.join(players[i].player)).toBe(i);
      const joined = players.slice(0, i + 1);
      const ready = () =>
        joined.every(
          ({ player }) =>
            player.memory[0x020f8af9] === i + 1 && (i === 3 ? frame >= 700 : player.game.party_ready(i + 1)),
        );
      while (frame < 700 && !ready()) {
        party.frame([]);
        frame++;
      }
      expect(ready()).toBe(true);
      for (const [slot, { player, language }] of joined.entries()) {
        expect(hero(player)).toMatchObject({ slot, zone: 20002 });
        expect(player.memory[0x020f33d8 + 5]).toBe(language);
        expect(player.memory[0x020f8af9]).toBe(i + 1);
      }
    }

    // Walk together into an encounter. Slot 1 starts it, then leaves
    // while the other consoles are loading their command panels.
    const { right, left, up, down, a } = BUTTONS;
    const path = [left, left | up, right | up, right | down, right, right | up, right, up];
    const owner = () => players[0].player.memory[0x02108ea8 + 4];
    for (; frame < 1340 && owner() === 255; frame++) {
      const buttons = path[Math.floor((frame - 700) / 80)] ?? 0;
      party.frame(players.map(() => ({ buttons })));
    }
    expect(owner()).toBe(1);
    const battle = frame;
    for (; frame < battle + 1100; frame++) {
      if (frame === battle + 195) {
        expect(owner()).toBe(1);
        party.leave(1);
        expect(hero(players[1].player)).toEqual(players[1].home);
      }
      party.frame(players.map((_, slot) => ({ buttons: (frame + slot * 7) % 20 < 5 ? a : 0 })));
    }
    for (const slot of [0, 2, 3] as const) {
      const { player, home } = players[slot];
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
