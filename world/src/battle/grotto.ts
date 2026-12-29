import type { Rom } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { required } from "./types.ts";

export type Boss = { kind: "regular"; id: number } | { kind: "legacy"; id: number; level: number };

export function grottoTables(rom: Rom) {
  const archive = Buffer.from(rom.file("data/tmap/param.pac"));
  const files = unfold(archive);
  const names = archive.readUInt16LE(12) + archive.readUInt32LE(20) + 8;
  let at = names + archive.readUInt32LE(names);
  const parameters = new Map<string, Buffer>();
  for (const file of files) {
    const size = archive.readUInt8(at++);
    parameters.set(archive.toString("ascii", at, at + size), Buffer.from(required(file()[0])));
    at += size;
  }
  const data = Buffer.from(required(required(unfold(rom.file("data/tmap/tdata.gp2"))[1])()[0]));
  const start = (index: number) => data.readUInt32LE(4 + index * 4);
  function treasures(at: number) {
    return Array.from({ length: 3 }, (_, i) => ({
      item: data.readUInt16LE(at + 3 * i),
      rate: data.readUInt8(at + 3 * i + 2),
    }));
  }
  const regular = new Map<number, number>(),
    legacy = new Map<number, { base: number; forms: number[]; drops: number }>();
  for (let i = start(14); i < start(15); i += 12) regular.set(data.readUInt8(i), i + 1);
  const drops = new Map<number, number>();
  for (let i = start(15); i < start(16); i += 92) drops.set(data.readUInt16LE(i), i + 2);
  at = start(16) + 2;
  for (let i = 0; i < data.readUInt16LE(start(16)); i++) {
    const id = data.readUInt16LE(at),
      base = data.readUInt16LE(at + 2);
    const forms = Array.from({ length: 3 }, (_, j) => data.readUInt16LE(at + 4 + j * 2));
    legacy.set(id, { base, forms, drops: required(drops.get(base)) });
    at += 10;
    for (let j = 0; j < 2; j++) at += 4 + data.readUInt16LE(at + 2);
  }
  return (boss: Boss) => {
    if (boss.kind === "regular") {
      const at = required(regular.get(boss.id));
      return { monster: data.readUInt16LE(at), treasures: treasures(at + 2), stats: null };
    }
    const { id, level } = boss;
    if (!Number.isInteger(level) || level < 1 || level > 99) throw Error("Invalid legacy level");
    const { base, forms, drops } = required(legacy.get(id));
    const file = required(parameters.get(`p_${base}.dat`)),
      at = (level - 1) * 24;
    const version = file.readUInt8(at + 14),
      list = file.readUInt8(at + 23);
    const count = file.readUInt8(99 * 24);
    if (count > 10 || version < 1 || version > 3 || list < 1 || list > 10)
      throw Error("Invalid legacy stats");
    return {
      monster: required(forms[version - 1]),
      treasures: treasures(drops + 9 * (list - 1)),
      newDrops: level < 99 && list < file.readUInt8(at + 47),
      stats: {
        forms,
        level,
        version,
        hp: file.readUInt32LE(at),
        mp: file.readUInt32LE(at + 4),
        agility: file.readUInt16LE(at + 8),
        attack: file.readUInt16LE(at + 10),
        defense: file.readUInt16LE(at + 12),
        xp: file.readUInt32LE(at + 15),
        gold: file.readUInt32LE(at + 19),
        moves: file.subarray(99 * 24 + 1, 99 * 24 + 1 + count * 4),
      },
    };
  };
}
