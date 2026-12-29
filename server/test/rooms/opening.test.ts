import { expect, test } from "bun:test";
import { playerId, readOpening, startGame } from "@dqix/world/opening";
import { required } from "@dqix/world/records";
import { Accounts, openDatabase } from "../../src/accounts.ts";
import { Rooms } from "../../src/next/store.ts";
import { loadRules } from "./strides.ts";

const { DQIX_ROM: path, DQIX_STORY_TRIAL: story } = process.env;
if (!path || !story) test.skip("opening inside a room", () => {});
else {
  const { data, loaded } = loadRules(path);
  const creation = readOpening(data.rom);
  function create() {
    return startGame(
      creation,
      { gender: 0, body: 0, face: 0, hair: 1, eyes: 0, skin: 0, hairColour: 0, name: [6] },
      { id: playerId(1, 2, 3), random: { seed: 13579 }, field: { hi: 11, lo: 123 }, loading: [], seconds: 1 },
    );
  }
  test("the opening card, held script and outer receipt commit or roll back together", () => {
    const db = openDatabase(":memory:");
    try {
      const accounts = new Accounts(db),
        account = accounts.provision(),
        hero = required(accounts.create(account.id)).id;
      const rooms = new Rooms(db, loaded),
        opening = create();
      const confirm = db.transaction((fail: boolean) => {
        const room = rooms.start(hero, opening);
        if (fail) throw Error("receipt failed");
        return room;
      });
      expect(() => confirm(true)).toThrow("receipt failed");
      expect(accounts.hero(account.id, hero)?.save).toBeNull();
      expect(rooms.open(hero)).toBeUndefined();
      const room = confirm(false);
      expect(Bun.deepEquals(room, new Rooms(db, loaded).open(hero))).toBeTrue();
      expect(Buffer.compare(required(accounts.hero(account.id, hero)?.save ?? undefined), opening.card)).toBe(
        0,
      );
      expect(() => rooms.start(hero, opening)).toThrow(/empty Hero/);
      expect(Bun.deepEquals(room, rooms.open(hero))).toBeTrue();
    } finally {
      db.close();
    }
  });
}
