import { expect, test } from "bun:test";
import { readFileSync } from "node:fs";
import { resolve } from "@dqix/rom/walk";
import { collect, containers, looted, treasure } from "../../src/field/loot.ts";
import { readSpecies } from "../../src/field/monsters.ts";
import { breakablePrompt, chestPrompt } from "../../src/field/prompts.ts";
import { Hero } from "../../src/hero.ts";
import { itemCount, readItems } from "../../src/items.ts";
import { importCard } from "../../src/save.ts";
import { program, ready, state } from "../kit/reference.ts";

const save = process.env.DQIX_BASE_SAVE;
const heap = 0x800000,
  manager = heap + 0x100,
  name = heap + 0x200,
  arc = heap + 0x1000,
  seed = 0x20eef30;

test.skipIf(!save || !process.env.DQIX_ROM)(
  "container placement, rolls and draw order match LoadZoneContainers",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      card = readFileSync(save),
      c = ready(p, card),
      tables = treasure(p.rom);
    const g = c.game as typeof c.game & {
      _ZN13SafeAllocator11CreateTypeAEPvj(heap: number, start: number, size: number): void;
      _ZN13SafeAllocator5ResetEv(heap: number): void;
      _ZN24LootableContainerManager5ResetEv(manager: number): void;
      _ZN24LootableContainerManager18LoadZoneContainersEPKvjPKcP13SafeAllocator(
        manager: number,
        archive: number,
        size: number,
        name: number,
        heap: number,
      ): void;
    };
    const arcData = p.rom.file("data/scenario/treasure.nsarc");
    c.memory.set(arcData, arc);
    const w = (p: number) => c.view.getInt32(p, true),
      u = (p: number) => c.view.getUint16(p, true);
    g._ZN13SafeAllocator11CreateTypeAEPvj(heap, heap + 0x20000, 0x50000);
    const slot = importCard(card).hero.seal(),
      items = readItems(p.rom);
    for (const initial of [0, 1, 0xdeadbeef, 0xffffffff]) {
      const random = { seed: initial };
      c.view.setUint32(seed, initial, true);
      for (const map of tables.maps.keys()) {
        g._ZN13SafeAllocator5ResetEv(heap);
        g._ZN24LootableContainerManager5ResetEv(manager);
        c.memory.set(new TextEncoder().encode(`${map}\0`), name);
        g._ZN24LootableContainerManager18LoadZoneContainersEPKvjPKcP13SafeAllocator(
          manager,
          arc,
          arcData.length,
          name,
          heap,
        );
        const room = containers(tables, map, random);
        expect(room.length, map).toBe(u(manager + 8));
        expect(random.seed, map).toBe(c.view.getUint32(seed, true));
        let at = w(manager + 4);
        for (const row of room) {
          const flags = u(at + 4),
            kind = (flags >>> 4) & 7;
          const expected = (["chest", "pot", "barrel", "cupboard", "blue"] as const)[kind];
          if (!expected) throw Error("Unknown container kind");
          expect(row, map).toEqual({
            kind: expected,
            id: u(at),
            lock: flags & 3,
            point: { x: w(at + 8), y: w(at + 12), z: w(at + 16) },
            // Pot and barrel orientation is an uninitialized stack read in the original.
            orientation: kind === 1 || kind === 2 ? 0 : c.view.getInt16(at + 6, true),
            loot: { type: (flags >>> 2) & 3, value: u(at + 2) },
          });
          if (initial === 0) {
            const hero = Hero.read(slot);
            hero.flags.bytes.fill(0);
            const { ids, counts } = hero.importantBag;
            ids.fill(0);
            counts.fill(0);
            if (row.lock) {
              // Cover all key levels even when a particular map uses only the first.
              for (const lock of [1, 2, 3]) {
                for (const [level, key] of [0x5619, 0x561a, 0x561b, 0x561c].entries()) {
                  const probe = Hero.read(hero.seal());
                  probe.importantBag.ids[0] = key;
                  probe.importantBag.counts[0] = 1;
                  expect(collect(probe, { ...row, lock }, items)[0]?.kind).toBe(
                    level >= lock ? "opened" : "locked",
                  );
                }
              }
              const before = hero.seal();
              expect(collect(hero, row, items)[0]?.kind).toBe("locked");
              expect(hero.seal()).toEqual(before);
              ids[0] = 0x5619 + row.lock;
              counts[0] = 1;
            }
            const item = row.loot.type === 2 ? items.get(row.loot.value) : undefined;
            const before = item ? itemCount(hero, item, true) : 0;
            const events = collect(hero, row, items);
            expect(events[0]?.kind).toBe("opened");
            const after = hero.seal(),
              copy = Hero.read(after);
            expect(looted(copy, row)).toBeTrue();
            expect(collect(copy, row, items)[0]?.kind).toBe("searched");
            expect(copy.seal()).toEqual(after);
            if (item)
              expect(itemCount(copy, item, true)).toBe(before + Number(events[1]?.kind === "received"));
          }
          at = w(at + 20);
        }
        expect(at).toBe(0);
      }
    }
  },
  30000,
);

test.skipIf(!save || !process.env.DQIX_ROM)(
  "chest, pot and barrel targeting at every placed container",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      card = readFileSync(save),
      c = ready(p, card),
      hero = importCard(card).hero;
    const g = c.game as typeof c.game & {
      ResetInteractionPrompt_ov017_0219a674(prompt: number): void;
      SubmitChestPrompt_ov017_02197e2c(resources: number): void;
      UpdatePotOrBarrelContact_ov017_0218dfd8(object: number): void;
    };
    for (let i = 0; i < 120; i++) c.frame({ buttons: 0 });
    hero.flags.bytes.fill(0);
    const v = c.view,
      w = (p: number) => v.getInt32(p, true),
      h = (p: number) => v.getInt16(p, true),
      set = (p: number, x: number) => v.setInt32(p, x, true);
    const resources = w(state),
      prompt = resources + 0x36b4,
      leader = w(state + 8 + 4 * w(state + 0x3ac)),
      zone = 0x20fb3f0;
    for (const [map, room] of treasure(p.rom).maps) {
      for (const chest of [true, false]) {
        const rows = room.filter((c) =>
          chest ? c.kind === "chest" || c.kind === "blue" : c.kind === "pot" || c.kind === "barrel",
        );
        if (!rows.length) continue;
        const stride = chest ? 36 : 0x368;
        c.memory.fill(0, heap, heap + stride * rows.length);
        set(zone + (chest ? 0x47c : 0x478), heap);
        c.memory[zone + (chest ? 0x477 : 0x476)] = rows.length;
        for (const [i, row] of rows.entries()) {
          const at = heap + stride * i + (chest ? 0 : 36);
          set(at, row.point.x);
          set(at + 4, row.point.y);
          set(at + 8, row.point.z);
          if (chest) c.memory[at + 22] = 1;
        }
        for (const row of rows)
          for (const dz of [3000, 4096, 5016, 5017, 5119, 5120])
            for (const yaw of [0, 3216, 3217, 12868, 22520]) {
              const pose = { ...row.point, z: row.point.z - dz, yaw };
              set(leader + 68, pose.x);
              set(leader + 72, pose.y);
              set(leader + 76, pose.z);
              set(leader + 84, yaw);
              g.ResetInteractionPrompt_ov017_0219a674(prompt);
              if (chest) g.SubmitChestPrompt_ov017_02197e2c(resources);
              else g.UpdatePotOrBarrelContact_ov017_0218dfd8(leader);
              const action = chest ? chestPrompt(hero, rows, pose) : breakablePrompt(rows, [], pose);
              const key = [map, row.kind, row.id, dz, yaw].join(" ");
              expect(action ? [rows.indexOf(action.container), action.offset] : null, key).toEqual(
                c.memory[prompt] === 15 ? null : [h(prompt + 2), h(prompt + 16)],
              );
            }
      }
    }
  },
  60000,
);

test.skipIf(!save || !process.env.DQIX_ROM)(
  "roaming monster bodies slide around each placed chest",
  () => {
    if (!save) throw Error("Missing field save");
    const p = program(),
      c = ready(p, readFileSync(save));
    const g = c.game as typeof c.game & {
      UpdateGameObjectCollision_ov017_0219344c(
        obj: number,
        wall: number,
        prev: number,
        steps: number,
        npc: number,
        obstacle: number,
      ): number;
    };
    for (let i = 0; i < 60; i++) c.frame({ buttons: 0 });
    const v = c.view,
      w = (p: number) => v.getInt32(p, true),
      set = (p: number, value: number) => v.setInt32(p, value, true);
    const zone = 0x20fb3f0,
      monster = w(state + 8 + 112 * 4),
      species = [...readSpecies(p.rom).values()];
    set(zone + 0x82c, 0);
    set(zone + 0x47c, heap);
    v.setInt16(monster, 32, true);
    set(monster + 0x6c, 0);
    let probe = 0;
    for (const [map, room] of treasure(p.rom).maps) {
      const chests = room
        .filter((c) => c.kind === "blue" || c.kind === "chest")
        .map((row) => ({ ...row.point, chest: row.orientation, closed: true }));
      c.memory[zone + 0x477] = chests.length;
      for (const [i, row] of chests.entries()) {
        const at = heap + 36 * i;
        set(at, row.x);
        set(at + 4, row.y);
        set(at + 8, row.z);
        v.setInt16(at + 12, row.chest, true);
      }
      for (const row of chests)
        for (let i = 0; i < 16; i++) {
          const s = species[probe++ % species.length];
          if (!s) throw Error("Missing monster");
          const a = (i * Math.PI) / 8;
          const pos = {
            x: row.x + Math.round(3200 * Math.sin(a)),
            y: row.y,
            z: row.z + Math.round(3200 * Math.cos(a)),
          };
          set(monster + 68, pos.x);
          set(monster + 72, pos.y);
          set(monster + 76, pos.z);
          set(monster + 0x64, s.body.radius);
          set(monster + 0x68, s.body.height);
          g.UpdateGameObjectCollision_ov017_0219344c(monster, 0, 0, 0, 0, 0);
          const hit = resolve(
            { blocks: [], prompts: [], exits: [] },
            pos,
            chests,
            null,
            0,
            undefined,
            pos.y,
            true,
            s.body,
          );
          const wall = hit?.wallNormal;
          expect(
            [hit?.x, hit?.y, hit?.z, ...(wall ? [wall.x, wall.y, wall.z] : [])],
            `${map} ${probe} ${i} ${row.chest} ${s.body.radius}`,
          ).toEqual([
            w(monster + 68),
            w(monster + 72),
            w(monster + 76),
            ...(v.getUint8(monster + 0xe0) & 64
              ? [w(monster + 0x108), w(monster + 0x10c), w(monster + 0x110)]
              : []),
          ]);
        }
    }
    expect(probe).toBeGreaterThan(0);
  },
  60000,
);
