import assert from "node:assert/strict";
import { readdirSync, readFileSync } from "node:fs";
import { homedir } from "node:os";
import { join } from "node:path";
import { hasQuickSave, resumeSlot } from "../../../server/src/save.ts";
import { slotSize } from "../../src/hero.ts";
import { exportCard, importCard } from "../../src/save.ts";
import { program, ready } from "./reference.ts";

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
let writes = 0;
for (const scene of ["inn", "shop"]) {
  const c = ready(p, readFileSync(join(cartridge, "field", scene, "input.sav")));
  for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
  const card = p.writeQuickSave(c.memory);
  assert(card);
  const { hero } = importCard(card),
    spot = { map: hero.map, ...hero.position };
  assert(spot.x !== undefined && hero.position);
  const field = { phase: "field", visiting: false, visible: hero.order.length } as const;
  const request = { kind: "quick", spot: { ...hero.position, map: hero.map } } as const;
  const before = hero.seal();
  for (const phase of ["church", "battle", "scene", "transition"] as const)
    assert.equal(exportCard(card, hero, { ...field, phase }, request).kind, "refused");
  for (const bad of [{ visiting: true }, { visible: 0 }])
    assert.equal(exportCard(card, hero, { ...field, ...bad }, request).kind, "refused");
  const save = exportCard(card, hero, field, request);
  assert(save.kind === "saved");
  assert.equal(Buffer.compare(save.card, card), 0);
  const church = exportCard(
    save.card,
    hero,
    { ...field, phase: "church" },
    { kind: "church", map: hero.map },
  );
  assert(church.kind === "saved");
  assert.equal(Buffer.compare(before, hero.seal()), 0);
  assert(!importCard(church.card).quick);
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
    [0, -32768, true],
    [65535, 32767, true],
    [1, 32768, false],
    [1, -32769, false],
  ] as const) {
    const back = exportCard(church.card, hero, field, {
      kind: "quick",
      spot: { ...request.spot, map, facing },
    });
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
console.log({ imports, quick, writes });
