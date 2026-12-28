import assert from "node:assert/strict";
import { readdirSync, readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { hasQuickSave, resumeSlot } from "../../../server/src/save.ts";
import { slotSize } from "../../src/hero.ts";
import { canSave, exportCard, importCard, type SaveState } from "../../src/save.ts";
import { atCounter, party, program, ready, state } from "./reference.ts";

const root = process.env.DQIX_FIXTURES ?? join(homedir(), ".local/share/dqix-mmo-next/fixtures");
let imports = 0,
  quick = 0;
for (const dir of ["story-saves", "second-movie/saves", "player-saves"])
  for (const f of readdirSync(join(root, dir))) {
    if (!f.endsWith(".sav")) continue;
    const card = readFileSync(join(root, dir, f)),
      saved = importCard(card),
      offset = resumeSlot(card);
    assert(offset !== null);
    assert.equal(!!saved.quick, hasQuickSave(card));
    assert.equal(Buffer.compare(saved.hero.seal(), card.subarray(offset, offset + slotSize)), 0);
    imports++;
    if (saved.quick) quick++;
  }
assert.equal(imports, 1250);
const p = program(),
  cartridge = process.env.DQIX_CARTRIDGE;
if (!cartridge) throw Error("Set DQIX_CARTRIDGE");
let writes = 0,
  checks = 0;
for (const scene of ["inn", "shop"]) {
  const c = ready(p, readFileSync(join(cartridge, "field", scene, "input.sav")));
  for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
  const card = p.writeQuickSave(c.memory) ?? assert.fail("Cannot save");
  assert(card);
  const { hero } = importCard(card),
    spot = { map: hero.map, ...hero.position };
  assert(spot.x !== undefined && hero.position);
  const field: SaveState = {
    map: hero.map,
    scene: { type: "field" },
    controlled: true,
    fight: false,
    visit: "solo",
    visible: hero.order.length,
  };
  const request = { kind: "quick", spot: { ...hero.position, map: hero.map } } as const;
  const before = hero.seal();
  // Change one native condition at a time. Always exercise the actual
  // portable writer's decision, not a second copy of its predicate.
  function compare(change: Partial<SaveState>, mutation?: [at: number, width: 1 | 2 | 4, value: number]) {
    const current = { ...field, ...change };
    const original = mutation && c.memory.slice(mutation[0], mutation[0] + mutation[1]);
    if (mutation) {
      const [at, width, value] = mutation;
      if (width === 1) c.view.setUint8(at, value);
      else if (width === 2) c.view.setUint16(at, value, true);
      else c.view.setUint32(at, value, true);
    }
    const allowed = !!c.portable(null);
    if (mutation && original) c.memory.set(original, mutation[0]);
    assert.equal(allowed, !mutation && !change.visit, JSON.stringify({ change, mutation }));
    assert.equal(canSave(hero, current, "quick"), allowed);
    assert.equal(exportCard(card, hero, current, request).kind === "saved", allowed);
    checks++;
  }
  compare({});
  compare({ map: null }, [0x020fb3f0, 2, 0]);
  compare({ controlled: false }, [0x01ffd364, 1, 4]);
  // HostState.overlays[2] is the field overlay.
  compare({ controlled: false }, [c.game.gHost.value + 0x32c, 4, 0]);
  compare({ visible: 0 }, [0x020f8af5 + 4, 1, 0]);
  compare({ visible: hero.order.length - 1 }, [0x020f8af5 + 4, 1, hero.order.length - 1]);
  // The writer also guards a damaged live roster, before sealing a slot.
  const roster = new Uint8Array(hero.records.buffer);
  const standby = hero.standbyCount;
  roster[7572] = 13;
  compare({}, [party + 0x2c8c, 1, 13]);
  roster[7572] = standby;
  const window = c.view.getUint32(0x0210781c, true);
  assert(window);
  compare({ scene: { type: "event", id: 1 } }, [window + 0x9a0, 4, 1]);
  const resources = c.view.getUint32(state, true),
    manager = c.view.getUint32(resources + 0x3718, true);
  assert(manager);
  compare({ fight: true }, [manager + 0x6ac, 4, 0x02000000]);
  for (const visit of ["host", "guest"] as const) {
    compare({ visit }, [0x020fefec, 4, visit === "host" ? 5 : 6]);
    assert(canSave(hero, { ...atCounter(hero, "church"), visit }, "church"));
  }
  c.receiveParty = () => 0;
  compare({ visit: "joining" });
  delete c.receiveParty;
  compare({});
  assert.deepEqual(
    exportCard(card, hero, field, { ...request, spot: { ...request.spot, map: hero.map + 1 } }),
    { kind: "refused", reason: "location" },
  );
  const save = exportCard(card, hero, field, request);
  assert(save.kind === "saved");
  assert.equal(Buffer.compare(save.card, card), 0);
  const church = exportCard(save.card, hero, atCounter(hero, "church"), { kind: "church", map: hero.map });
  assert(church.kind === "saved");
  assert.equal(Buffer.compare(before, hero.seal()), 0);
  assert(!importCard(church.card).quick);
  // A damaged primary log cannot be kept alongside a new quick save.
  // Compare both forms of slot 1 and a log later than the current field.
  for (const [i, latest] of [church.card.slice(), save.card.slice(), church.card.slice()].entries()) {
    const log = importCard(church.card).hero;
    latest.set(church.card.subarray(0, slotSize));
    if (i < 2) {
      latest[136] = (latest[136] ?? 0) ^ 1;
    } else {
      log.playTime = hero.playTime + 1;
      latest.set(log.seal());
    }
    c.save.set(latest);
    assert(!c.portable(latest));
    assert.equal(exportCard(latest, hero, field, request).kind, "refused");
    checks++;
  }
  const g = c.game as typeof c.game & {
    WriteSaveData_020a9eb8(progress: number, scratch: number, options: number, quick: number): number;
  };
  const progress = 0x810000,
    scratch = 0x820000,
    at = g.gSaveMemory.value + slotSize;
  c.save.set(card);
  c.view.setUint32(progress + 4, at, true);
  c.view.setUint32(0x2108e00, at, true);
  assert.equal(g.WriteSaveData_020a9eb8(progress, scratch, 1, 0), 1);
  const expected = card.slice();
  for (const offset of [16, slotSize + 16])
    expected.set(c.save.subarray(slotSize + 16, slotSize + 0x6ff4), offset);
  if (Buffer.compare(church.card, expected)) {
    const diff = [];
    for (let i = 0; i < slotSize; i++)
      if (church.card[i] !== expected[i] && diff.length < 25)
        diff.push([i.toString(16), church.card[i], expected[i]]);
    throw Error(JSON.stringify({ scene, diff }));
  }
  // A return at exactly the log's time is allowed, an older one is not.
  for (const [map, facing, ok] of [
    [-1, 0, false],
    [65536, 0, false],
    [0, -32768, false],
    [1, -32768, true],
    [65535, 32767, true],
    [1, 32768, false],
    [1, -32769, false],
  ] as const) {
    const back = exportCard(
      church.card,
      hero,
      { ...field, map },
      {
        kind: "quick",
        spot: { ...request.spot, map, facing },
      },
    );
    assert.equal(back.kind, ok ? "saved" : "refused");
    if (back.kind === "saved") {
      const next = importCard(back.card).hero;
      assert.equal(next.map, map);
      assert.equal(next.position?.facing, facing);
    }
  }
  const earlier = importCard(church.card).hero;
  assert(earlier.playTime > 0);
  earlier.playTime--;
  assert.deepEqual(exportCard(church.card, earlier, field, request), { kind: "refused", reason: "older" });
  const broken = church.card.slice();
  broken[136] = (broken[136] ?? 0) ^ 1;
  assert(importCard(broken).mirrorOnly);
  assert.deepEqual(exportCard(broken, hero, field, request), { kind: "refused", reason: "mirror" });
  broken[slotSize + 136] = (broken[slotSize + 136] ?? 0) ^ 1;
  assert.throws(() => importCard(broken));
  writes += 2;
}
console.log({ imports, quick, writes, checks });
