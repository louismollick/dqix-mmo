import { expect, test } from "bun:test";
import { Accounts } from "../src/accounts.ts";
import { recordMaps, registry } from "../src/collection.ts";
import { crc32, resumeSlot, SLOT, summarize } from "../src/save.ts";
import { Carryover, type SyntheticExport } from "../tools/carryover.ts";

const a = "aaaaaaaaaaaaaaaa";
const b = "bbbbbbbbbbbbbbbb";
const c = "cccccccccccccccc";
const first = "11111111-1111-4111-a111-111111111111";
const second = "22222222-2222-4222-b222-222222222222";
const third = "33333333-3333-4333-a333-333333333333";
const spare = "44444444-4444-4444-a444-444444444444";

function seal(slot: Buffer) {
  for (const [at, end] of [
    [16, 36],
    [36, 132],
    [132, 28644],
  ] as const)
    slot.writeUInt32LE(crc32(slot.subarray(at + 4, end)), at);
}

// Two synthetic slots. The latest one has a quick save and a previously credited map.
function save(quick: boolean) {
  const bytes = Buffer.alloc(SLOT * 2);
  bytes[21] = 1;
  bytes[136 + 2] = 5;
  bytes[136 + 320] = 18;
  seal(bytes);
  bytes.copy(bytes, SLOT, 0, SLOT);
  if (quick) {
    const slot = bytes.subarray(SLOT);
    slot[20] = 1;
    slot[136 + 2] = 6;
    slot[24204] = 1;
    slot[24206] = 8 | 4;
    slot[24207] = 18;
    slot[24206 + 21] = 5;
    slot[24206 + 23] = 2;
    slot[24206 + 26] = 50;
    seal(slot);
  }
  return bytes;
}

function snapshot() {
  const empty = {
    created: 1,
    updated: null,
    save: null,
    backup: null,
    backup_at: null,
    summary: null,
    collection: null,
    portrait: null,
    source: null,
    caught: 0,
  };
  const latest = save(true);
  const hero = {
    id: first,
    created: 1,
    updated: 9,
    save: latest,
    backup: save(false),
    backup_at: 7,
    summary: JSON.stringify(summarize(latest)),
    collection: JSON.stringify({ v: 2, maps: { held: 1 } }),
    portrait: Uint8Array.of(255, 216, 1, 2, 255, 217),
    source: "shadow",
    caught: 2,
  } as const;
  const profile = (id: string, hero: string, name: string, code: string) => ({
    id,
    hero,
    code,
    card: JSON.stringify({ name, hero, level: 6, vocation: 0, title: null }),
  });
  const data: SyntheticExport = {
    synthetic: true,
    accounts: [
      { id: a, heroes: [hero, { id: spare, ...empty }] },
      { id: b, heroes: [{ id: second, ...empty }] },
      { id: c, heroes: [{ id: third, ...empty }] },
    ],
    profiles: [
      profile(a, first, "A", "ABCDEFGH"),
      profile(b, second, "B", "BCDEFGHJ"),
      profile(c, third, "C", "CDEFGHJK"),
    ],
    friends: [
      { sender: first, recipient: second, accepted: 1 },
      { sender: second, recipient: third, accepted: 0 },
    ],
    protections: [
      { owner: a, id: c, name: "C", mode: "block" },
      { owner: b, id: a, name: "A", mode: "mute" },
    ],
    suspended: [{ id: c }],
    maps: [
      {
        key: "g2-50",
        kind: "regular",
        name: "Test",
        level: 1,
        boss: 1,
        tier: 3,
        location: 5,
        found_by: "Other",
        seen: 2,
        d_player: a,
        d_hero: first,
        d_name: "A",
        d_at: 4,
      },
      {
        key: "l1-99",
        kind: "legacy",
        name: "Test 2",
        level: 99,
        boss: 1,
        tier: 0,
        location: 6,
        found_by: null,
        seen: 3,
        d_player: null,
        d_hero: null,
        d_name: null,
        d_at: null,
      },
    ],
    fresh: [{ key: "g2-50", hero: first }],
    clears: [
      { key: "g2-50", player: a, hero: first, name: "A", at: 5 },
      { key: "l1-99", player: b, hero: second, name: "B", at: 6 },
    ],
    counts: {
      accounts: 3,
      heroes: 4,
      saves: 1,
      backups: 1,
      portraits: 1,
      profiles: 3,
      friends: 2,
      protections: 2,
      suspended: 1,
      maps: 2,
      fresh: 1,
      clears: 2,
    },
  };
  return { data, hero };
}

test("rehearse a synthetic export twice with identical results and no sign-in or source changes", () => {
  const { data, hero } = snapshot();
  const original = snapshot().data;
  using run = new Carryover();
  using replay = new Carryover();
  expect(run.run(data)).toEqual(data.counts);
  expect(replay.run(data)).toEqual(data.counts);
  const { db, social } = run;
  expect(db.serialize().equals(replay.db.serialize())).toBe(true);
  expect(data).toEqual(original);
  const accounts = new Accounts(db);
  expect(accounts.signIn(`disabled:${a}`)).toBeUndefined();
  expect(db.query("SELECT * FROM sessions").all()).toEqual([]);
  expect(accounts.hero(b, first)).toBeNull();
  expect(accounts.hero(a, spare)).toEqual({ save: null });
  expect(accounts.list(a)).toMatchObject([
    { id: first, updated: 9, summary: { name: "A", level: 6 } },
    { id: spare, updated: 1 },
  ]);
  const stored = db
    .query<{ save: Uint8Array; backup: Uint8Array }, [string]>("SELECT save, backup FROM heroes WHERE id=?")
    .get(first);
  if (!stored) throw new Error("Missing Hero");
  expect(hero.save.equals(stored.save)).toBe(true);
  expect(hero.backup.equals(stored.backup)).toBe(true);
  expect(resumeSlot(stored.save)).toBe(SLOT);
  expect(resumeSlot(stored.backup)).toBe(0);
  expect(db.query("SELECT * FROM legacy_heroes WHERE hero=?").get(first)).toMatchObject({
    created: 1,
    updated: 9,
    summary: hero.summary,
    collection: hero.collection,
    source: "shadow",
    caught: 2,
    backup_at: 7,
    portrait: hero.portrait,
  });
  expect(social.list(b, second, () => false)).toMatchObject({
    friends: [
      { id: first, state: "friend" },
      { id: third, state: "pending" },
    ],
    protections: [{ id: first, name: "A", mode: "mute" }],
  });
  expect(social.list(c, third, () => false).friends).toMatchObject([{ id: second, state: "incoming" }]);
  expect(social.visible(third, first)).toBe(false);
  expect(social.muted(b, a)).toBe(true);
  expect(db.query("SELECT * FROM suspended").all()).toEqual([{ id: c }]);
  expect(db.query("SELECT code FROM social_cards WHERE hero=?").get(first)).toEqual({ code: "ABCDEFGH" });
  expect(db.query("SELECT card FROM legacy_cards WHERE hero=?").get(first)).toEqual({
    card: data.profiles[0]?.card,
  });
  expect(registry(db)).toMatchObject([
    {
      key: "g2-50",
      map: { quality: 2, seed: 50, discoveredBy: "Other" },
      discoverer: "A",
      clears: 1,
      clearers: ["A"],
    },
    { key: "l1-99", map: { boss: 1, level: 99 }, discoverer: null, clears: 1, clearers: ["B"] },
  ]);
  expect(db.query("SELECT owner,seen,discovered FROM maps WHERE key='g2-50'").get()).toEqual({
    owner: first,
    seen: 2,
    discovered: 4,
  });
  expect(db.query("SELECT * FROM clears WHERE hero=?").get(second)).toEqual({
    key: "l1-99",
    hero: second,
    name: "B",
    at: 6,
  });
  expect(recordMaps(db, first, stored.save)).toEqual([]);
  expect(() => run.run(data)).toThrow("nonempty target");
  expect(db.serialize().equals(replay.db.serialize())).toBe(true);
});

test("reject bad slots, checksums and inconsistent metadata, even when the other slot resumes", () => {
  using run = new Carryover();
  for (const key of ["save", "backup"] as const) {
    for (const slot of [0, SLOT]) {
      const { data, hero } = snapshot();
      hero[key][slot + 140] = 1;
      expect(() => run.run(data)).toThrow("checksum");
    }
  }
  const { data, hero } = snapshot();
  hero.save[20] = 1;
  seal(hero.save);
  expect(() => run.run(data)).toThrow("quick save slot");
  hero.save[20] = 0;
  hero.save.writeUInt16LE(1, 16024);
  seal(hero.save);
  expect(() => run.run(data)).toThrow("save slots");
  hero.save.writeUInt16LE(0, 16024);
  seal(hero.save);
  hero.save[SLOT + 136 + 2] = 8;
  seal(hero.save.subarray(SLOT));
  expect(() => run.run(data)).toThrow("summary");
  hero.portrait[0] = 1;
  hero.save[SLOT + 136 + 2] = 6;
  seal(hero.save.subarray(SLOT));
  expect(() => run.run(data)).toThrow("portrait");
});

function row<T>(rows: T[], i = 0) {
  const value = rows[i];
  if (!value) throw new Error("Missing synthetic row");
  return value;
}

test("fail closed on conflicts, missing ownership and invented provenance", () => {
  using run = new Carryover();
  const reject = (change: (data: SyntheticExport) => void, message: string) => {
    const { data } = snapshot();
    change(data);
    expect(() => run.run(data)).toThrow(message);
    expect(run.db.query("SELECT * FROM accounts").all()).toEqual([]);
  };
  reject((d) => d.accounts.push({ id: a, heroes: [] }), "UNIQUE");
  reject((d) => row(d.accounts, 1).heroes.push(row(row(d.accounts).heroes)), "UNIQUE");
  reject(
    (d) => row(d.accounts).heroes.push(...Array.from({ length: 3 }, () => row(row(d.accounts).heroes))),
    "Hero limit",
  );
  reject((d) => {
    row(d.profiles).id = b;
  }, "card owner");
  reject((d) => {
    row(d.profiles).code = row(d.profiles, 1).code;
  }, "UNIQUE");
  reject((d) => {
    row(d.friends, 1).recipient = first;
  }, "duplicate");
  reject((d) => {
    row(d.friends).recipient = third;
  }, "blocked");
  reject((d) => {
    row(d.protections).name = "";
  }, "protection name");
  reject((d) => {
    row(d.suspended).id = "dddddddddddddddd";
  }, "FOREIGN KEY");
  reject((d) => {
    row(d.fresh).key = "g2-51";
  }, "FOREIGN KEY");
  reject((d) => {
    row(d.maps).d_player = b;
  }, "discovery owner");
  reject((d) => {
    row(d.maps, 1).key = "l2-99";
  }, "map key");
  reject((d) => {
    row(d.fresh).hero = second;
  }, "provenance");
  reject((d) => {
    row(d.clears, 1).player = a;
  }, "clear owner");
  reject((d) => {
    d.counts.backups = 0;
  }, "counts");
});

test("a late SQLite failure rolls back every table and allows a clean retry", () => {
  const { data } = snapshot();
  using run = new Carryover();
  const db = run.db;
  db.exec("CREATE TRIGGER fail AFTER INSERT ON clears BEGIN SELECT RAISE(ABORT,'forced failure'); END");
  expect(() => run.run(data)).toThrow("forced failure");
  for (const { name } of db
    .query<{ name: string }, []>("SELECT name FROM sqlite_schema WHERE type='table'")
    .all())
    expect(db.query(`SELECT 1 FROM ${name} LIMIT 1`).get()).toBeNull();
  db.exec("DROP TRIGGER fail");
  expect(run.run(data)).toEqual(data.counts);
  expect(data).toEqual(snapshot().data);
});

test("moderation survives stale names and multiple independent Heroes with the same name", () => {
  using run = new Carryover();
  const { data } = snapshot();
  row(data.protections).name = "Someone";
  data.profiles.push({
    ...row(data.profiles),
    hero: spare,
    code: "DDDDDDDD",
    card: JSON.stringify({ name: "A", level: 1, vocation: 0 }),
  });
  data.counts.profiles++;
  data.friends.push({ sender: second, recipient: spare, accepted: 0 });
  data.counts.friends++;
  expect(run.run(data)).toEqual(data.counts);
  const { social } = run;
  expect(social.visible(spare, third)).toBe(false);
  expect(social.muted(b, a)).toBe(true);
  const unknown = row(social.list(a, spare, () => false).protections);
  expect(unknown.name).toBe("Someone");
  expect(unknown.id).toHaveLength(36);
  expect(unknown.id).not.toContain(c);
  const muted = row(social.list(b, second, () => false).protections);
  expect(muted.name).toBe("A");
  expect([first, spare]).not.toContain(muted.id);
  social.change(b, undefined, { type: "protect", mode: "allow", id: unknown.id });
  expect(social.visible(first, third)).toBe(false);
  social.change(a, undefined, { type: "protect", mode: "allow", id: unknown.id });
  expect(social.visible(first, third)).toBe(true);
  expect(social.list(a, first, () => true).friends).toEqual([
    { id: second, state: "friend", name: "B", online: true },
  ]);
  expect(social.list(a, spare, () => true).friends).toEqual([
    { id: second, state: "incoming", name: "B", online: false },
  ]);
  social.change(a, { id: spare, name: "A" }, { type: "friend", id: second, action: "accept" });
  expect(
    social
      .list(b, second, () => true)
      .friends.filter((f) => f.state === "friend")
      .map((f) => f.id)
      .sort(),
  ).toEqual([first, spare]);
});

test("retired Heroes keep their Registry credit without appearing as playable slots", () => {
  using run = new Carryover();
  const { data } = snapshot();
  const retired = "55555555-5555-4555-a555-555555555555",
    holder = "66666666-6666-4666-a666-666666666666";
  row(data.maps).d_hero = retired;
  row(data.fresh).hero = retired;
  row(data.clears).hero = retired;
  data.fresh.push({ key: "g2-50", hero: holder });
  data.counts.fresh++;
  expect(run.run(data)).toEqual(data.counts);
  const accounts = new Accounts(run.db);
  expect(accounts.list(a).map((h) => h.id)).toEqual([first, spare]);
  expect(accounts.hero(a, retired)).toBeNull();
  expect(run.social.owner(holder)).toBeUndefined();
  expect(run.db.query("SELECT owner FROM maps WHERE key='g2-50'").get()).toEqual({ owner: retired });
  expect(run.db.query("SELECT hero,name FROM clears WHERE key='g2-50'").get()).toEqual({
    hero: retired,
    name: "A",
  });
  expect(run.db.query("PRAGMA foreign_key_check").all()).toEqual([]);
});

test("two different accounts cannot claim the same retired Hero", () => {
  using run = new Carryover();
  const { data } = snapshot();
  const id = "55555555-5555-4555-a555-555555555555";
  row(data.maps).d_hero = id;
  row(data.fresh).hero = id;
  row(data.clears, 1).hero = id;
  expect(() => run.run(data)).toThrow("clear owner");
  expect(run.db.query("SELECT * FROM heroes").all()).toEqual([]);
});
