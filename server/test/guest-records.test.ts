import { expect, setSystemTime, test } from "bun:test";
import { readFileSync } from "node:fs";
import { join } from "node:path";
import { Accounts, openDatabase } from "../src/accounts.ts";
import { readCollection } from "../src/collection.ts";
import { BUTTONS, loadProgram } from "../src/console.ts";
import { Game } from "../src/game.ts";
import { openMenu, submitMenu } from "../src/menu.ts";
import { Online } from "../src/online.ts";
import { hasQuickSave } from "../src/save.ts";
import { Visit } from "../src/visit.ts";
import { approachBoss, atGrotto, bossReady } from "./grotto.ts";

const { DQIX_ROM = "", DQIX_PARTY_SAVES = "" } = process.env;
const { a, b, x, up, left, right, down } = BUTTONS;
const state = 0x020f33d8;
const wings = 980;
const flags = 0x02108844 + 0x8c;
const equipment = state + 0x2a04 + 0x1d4;
const records = state + 0x7540;
const monsters = state + 0x75f0;

function progress({ console: { view, memory } }: Game) {
  const word = (offset: number) => view.getUint32(records + offset, true);
  return {
    victories: word(8) & 0xffffff,
    grottos: (word(0xc) >> 14) & 0x3fff,
    legacyLevel: (word(0xc) >> 7) & 127,
    accoladeCount: word(0x10) & 0x1ff,
    besideAccolades: word(0x10) >>> 9,
    accolades: memory.slice(records - 0x3c, records),
    species: word(0x14) & 0x1ff,
    items: (word(0x14) >>> 9) & 0x1ff,
    wardrobe: (word(0x14) >>> 18) & 0x7ff,
    obtained: Array.from({ length: 944 + 232 }, (_, i) => i + 1).filter((n) => {
      const bit = 0xc76 + n;
      return view.getUint8(flags + (bit >> 3)) & (1 << (bit & 7));
    }),
    hasWings: new Uint16Array(
      memory.buffer,
      memory.byteOffset + view.getUint32(state + 0x2a04, true),
      view.getUint16(state + 0x2a0c, true),
    ).includes(0x5612),
    hasBossDrop: new Uint16Array(memory.buffer, memory.byteOffset + equipment, 0xbd0 / 2).includes(0x42c7),
    heroKills: word(0x24) >>> 16,
    battles: word(0x3c) & 0xffffff,
    kills: word(0x44),
    recentBattles: word(0x78) & 0xffff,
    recentVictories: word(0x78) >>> 16,
    recentKills: word(0x88) & 0xffffff,
    bestiary: memory.slice(monsters, monsters + 0x4d0),
  };
}

async function players(db: Game["db"], boss: boolean) {
  const program = loadProgram(DQIX_ROM);
  const accounts = new Accounts(db);
  async function ready(save: Uint8Array) {
    const hero = accounts.list(accounts.provision(save).id)[0]?.id;
    if (!hero) throw new Error("Missing Hero");
    const game = await Game.open(db, program, hero, save);
    for (let i = 0; i < 2000 && !game.console.game.party_ready(0); i++)
      game.advance({ buttons: i % 60 < 4 ? a : 0 });
    expect(game.console.game.party_ready(0)).toBe(1);
    return game;
  }
  const fixture = (name: string) => readFileSync(join(DQIX_PARTY_SAVES, name));
  const host = await ready(boss ? bossReady(atGrotto(fixture("f0.sav"))) : fixture("f0.sav"));
  const save = boss ? bossReady(fixture("f1.sav")) : fixture("f1.sav");
  const guest = await ready(save);
  return { host, guest, ready, save, program };
}

function guestTest(
  name: string,
  boss: boolean,
  run: (pair: Awaited<ReturnType<typeof players>>) => Promise<void>,
) {
  test.skipIf(!DQIX_ROM || !DQIX_PARTY_SAVES)(
    name,
    async () => {
      const db = openDatabase(":memory:");
      try {
        setSystemTime(new Date(1760000000000));
        await run(await players(db, boss));
      } finally {
        setSystemTime();
        db.close();
      }
    },
    40000,
  );
}

function seconds(game: Game, offset: number) {
  const { view } = game.console;
  const at = records + offset;
  return view.getUint16(at, true) * 3600 + view.getUint8(at + 2) * 60 + view.getUint8(at + 3);
}

guestTest(
  "a guest keeps both clocks exactly once across reconnect, Visit recovery and a solo save",
  false,
  async ({ host, guest, program, ready, save }) => {
    const { view } = guest.console;
    const before = seconds(guest, 0);
    const multiplayer = seconds(guest, 4);
    // The recent timer has its own cap, independent of lifetime play.
    view.setUint16(records + 0x6c, 9999, true);
    view.setUint8(records + 0x6e, 59);
    view.setUint8(records + 0x6f, 57);
    const group = Visit.start(host, guest);
    for (let i = 0; i < 450; i++) group.advance([]);
    group.reconnect(guest);
    group.checkpoint();
    for (let i = 0; i < 120; i++) group.advance([]);
    const recovered = await Visit.open(host.db, program, host.hero);
    for (let i = 0; i < 330; i++) recovered.advance([]);
    const home = recovered.leave(1);
    expect(seconds(home, 4)).toBe(multiplayer + 15);
    expect(seconds(home, 0x6c)).toBe(10000 * 3600 - 1);
    expect(seconds(home, 0)).toBeGreaterThanOrEqual(before + 15);
    const reopened = await Game.open(host.db, program, guest.hero, save);
    const quick = reopened.console.portable(save);
    if (!quick || !hasQuickSave(quick)) throw new Error("Missing Quick Save");
    const loaded = await ready(quick);
    for (const offset of [0, 4, 0x68, 0x6c]) expect(seconds(loaded, offset)).toBe(seconds(home, offset));
  },
);

guestTest(
  "guest completion history and action counters return without the host's quest state",
  false,
  async ({ host, guest, program, save }) => {
    const { view } = guest.console;
    const quest = 174;
    const manager = 0x02109418;
    const completed = manager + 0x84 + (quest >> 3);
    const date = manager + 0x178 + quest * 4;
    const status = flags - 0x8c + 0x2cc + (quest >> 1);
    const homeStatus = view.getUint8(status);
    const count = view.getUint8(records + 11);
    const group = Visit.start(host, guest);
    for (let i = 0; i < 450; i++) group.advance([]);
    // Simulate the writes of quest action 0x7f and a gesture between frames.
    const bit = 1 << (quest & 7);
    expect(view.getUint8(completed) & bit).toBe(0);
    view.setUint8(completed, view.getUint8(completed) | bit);
    view.setUint32(date, 12345, true);
    view.setUint8(records + 11, count + 1);
    view.setUint8(status, homeStatus ^ 3);
    const gestures = view.getUint32(records + 0x28, true) + (1 << 12);
    const recent = view.getUint32(records + 0x7c, true) + 1;
    view.setUint32(records + 0x28, gestures, true);
    view.setUint32(records + 0x7c, recent, true);
    for (let i = 0; i < 30; i++) group.advance([]);
    group.leave(1);
    const returned = (await Game.open(host.db, program, guest.hero, save)).console.view;
    expect(returned.getUint8(completed) & bit).toBe(bit);
    expect(returned.getUint32(date, true)).toBe(12345);
    expect(returned.getUint8(records + 11)).toBe(count + 1);
    expect(returned.getUint8(status)).toBe(homeStatus);
    expect(returned.getUint32(records + 0x28, true)).toBe(gestures);
    expect(returned.getUint32(records + 0x7c, true)).toBe(recent);
  },
);

for (const encounter of ["field battle", "legacy boss", "legacy boss with both attacking"]) {
  const boss = encounter !== "field battle";
  const both = encounter === "legacy boss with both attacking";
  guestTest(
    `a guest keeps personal records through return and Quick Save after a ${encounter}`,
    boss,
    async ({ host, guest, ready, save, program }) => {
      // Make this a first defeat for the guest alone. Both fixtures
      // normally start with the same bestiary and battle history.
      const { view } = guest.console;
      const entry = monsters + 4 * ((boss ? 297 : 16) - 1);
      expect(view.getUint32(entry, true) & 0x3ff).toBeGreaterThan(0);
      view.setUint32(entry, 0, true);
      view.setUint32(records + 0x14, view.getUint32(records + 0x14, true) - 1, true);
      if (boss) view.setUint32(records + 0xc, view.getUint32(records + 0xc, true) & ~(127 << 7), true);
      const home = progress(guest);
      const group = Visit.start(host, guest);
      // Change an adjacent bit only in the visiting copy. Copying the
      // whole word with the accolade count must fail this round trip.
      view.setUint32(records + 0x10, view.getUint32(records + 0x10, true) ^ 0x200, true);
      if (boss) approachBoss(group);
      else {
        // Exercise an ordinary item discovery alongside the temporary Wings.
        const item = Array.from({ length: 232 }, (_, i) => 945 + i).find(
          (n) => n !== wings && !home.obtained.includes(n),
        );
        if (!item) throw new Error("No undiscovered item");
        const bit = 0xc76 + item;
        const at = flags + (bit >> 3);
        view.setUint8(at, view.getUint8(at) | (1 << (bit & 7)));
        view.setUint32(records + 0x14, view.getUint32(records + 0x14, true) + (1 << 9), true);
        const path = [left, left | up, right | up, right | down, right, right | up, right, up];
        for (let i = 0; i < 600; i++) group.advance([]);
        for (let i = 0; i < 800 && host.console.memory[0x02108eac] === 255; i++) {
          const buttons = path[Math.floor(i / 80) % path.length] ?? 0;
          group.advance([{ buttons }, { buttons }]);
        }
      }
      for (let i = 0; i < 15000; i++) {
        if (!both && group.canSuspend([0])) group.suspend([0]);
        const buttons = i % 20 < 4 ? a : 0;
        group.advance([{ buttons: both ? buttons : 0 }, { buttons }]);
        if (
          (view.getUint32(records + 8, true) & 0xffffff) > home.victories &&
          guest.console.game.party_field_ready()
        )
          break;
      }
      expect(guest.console.game.party_field_ready()).toBe(1);
      const won = progress(guest);
      if (!boss) expect(won.items).toBeGreaterThan(home.items + 1);
      expect(view.getUint32(entry, true) & 0x3ff).toBe(1);
      expect(won.species).toBe(home.species + 1);
      expect(won.victories).toBe(home.victories + 1);
      expect(won.battles).toBe(home.battles + 1);
      expect(won.grottos).toBe(home.grottos + Number(boss));
      expect(won.legacyLevel).toBe(boss ? 1 : home.legacyLevel);
      if (both) {
        expect(home.hasBossDrop).toBe(false);
        expect(won.hasBossDrop).toBe(true);
        expect(won.wardrobe).toBe(home.wardrobe + 1);
        expect(won.obtained).toContain(861);
      } else {
        expect(won.heroKills).toBe(home.heroKills + 1);
        expect(won.heroKills).not.toBe(progress(host).heroKills);
      }
      // The discovery comes home, but the temporary return item does not.
      expect(won.hasWings).toBe(true);
      expect(home.obtained).not.toContain(wings);
      expect(won.obtained).toContain(wings);
      expect(won.besideAccolades).not.toBe(home.besideAccolades);
      const expected = {
        ...won,
        hasWings: false,
        besideAccolades: home.besideAccolades,
      };
      if (boss) group.leave(1);
      else {
        const online = new Online(new Map(), new Accounts(host.db));
        const gold = view.getUint32(state + 0x3970, true);
        for (let i = 0; i < 60; i++) group.advance([]);
        group.advance([{ buttons: 0 }, openMenu]);
        group.advance([
          { buttons: 0 },
          submitMenu({ kind: "nativeItem", from: { member: "bag", item: 0x5612 } }),
        ]);
        for (let i = 0; i < 600 && group.seats.has(1); i++) {
          group.advance([{ buttons: 0 }, { buttons: i > 100 && i % 40 < 4 ? a : 0 }]);
          online.finishExits(group);
        }
        expect(group.seats.has(1)).toBeFalse();
        expect(view.getUint32(state + 0x3970, true)).toBe(gold);
      }
      expect(progress(guest)).toEqual(expected);
      const returned = await Game.open(guest.db, program, guest.hero, save);
      expect(progress(returned)).toEqual(expected);
      for (let i = 0; i < 150; i++) returned.advance({ buttons: 0 });
      const quick = returned.console.portable(save);
      if (!quick || !hasQuickSave(quick)) throw new Error("Missing Quick Save");
      const tallies = readCollection(quick)?.tallies;
      expect(tallies?.wardrobe.have).toBe(expected.wardrobe);
      expect(tallies?.items.have).toBe(expected.items);
      expect(progress(await ready(quick))).toEqual(expected);
    },
  );
}

function weapon({ console: { view, memory } }: Game) {
  const word = (at: number) => view.getUint32(at, true);
  const object = word(state + 8 + 4 * word(state + 0x3ac));
  const hero = word(object + 0x150);
  const slot = hero + 0x294;
  expect(word(slot)).toBe(hero + 0x7f0);
  expect(word(slot + 4)).toBe(hero + 0x660);
  return {
    id: view.getUint16(hero + 0x496, true),
    liveId: view.getUint16(slot + 0x18, true),
    attack: view.getUint16(hero + 0x70, true),
    nameStart: view.getUint8(word(slot + 4)),
    parameters: memory.slice(word(slot), word(slot) + 0x20),
    effects: memory.slice(hero + 0x2f4, hero + 0x320),
  };
}

guestTest(
  "a guest who unequips a weapon returns with the same combat data as a Quick Save reload",
  false,
  async ({ host, guest, ready, save }) => {
    const equipped = weapon(guest);
    expect(equipped.id).toBe(20016);
    expect(equipped.liveId).toBe(equipped.id);
    const group = Visit.start(host, guest);
    function hold(frames: number, buttons = 0) {
      for (let i = 0; i < frames; i++) group.advance([{ buttons: 0 }, { buttons }]);
    }
    hold(500);
    for (const key of [x, down, a, a, a, down, a, a, b, b, b, b]) {
      hold(4, key);
      hold(key === a ? 134 : 25);
    }
    hold(100);
    const unarmed = weapon(guest);
    expect(unarmed.id).toBe(0xffff);
    expect(unarmed.liveId).toBe(unarmed.id);
    expect(unarmed.attack).toBeLessThan(equipped.attack);
    group.leave(1);
    expect(weapon(guest)).toEqual(unarmed);
    for (let i = 0; i < 150; i++) guest.advance({ buttons: 0 });
    expect(weapon(guest)).toEqual(unarmed);
    const quick = guest.console.portable(save);
    if (!quick || !hasQuickSave(quick)) throw new Error("Missing Quick Save");
    expect(weapon(await ready(quick))).toEqual(unarmed);
  },
);
