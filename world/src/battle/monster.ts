// A zone may replace a subset of a monster's battle row. Keep the ROM shared
// between fights and apply the same changes to setup, the chooser and loot.
export function zoneMonster(row: Buffer) {
  if (row.length !== 64) throw Error("Invalid zone monster");
  const flags = row.readUInt32LE(12);
  return {
    monster: row.readUInt16LE(),
    hp: row.readUInt16LE(2),
    mp: row.readUInt16LE(4),
    agility: row.readUInt16LE(6),
    attack: row.readUInt16LE(8),
    defense: row.readUInt16LE(10),
    selector: flags & 7,
    limited: (flags >>> 3) & 63,
    pattern: (flags >>> 9) & 7,
    behaviour: (flags >>> 12) & 3,
    evasion: (flags >>> 14) & 7,
    block: (flags >>> 17) & 7,
    timing: (flags >>> 20) & 3,
    resistances: Array.from(row.subarray(16, 40)),
    xp: row.readUInt32LE(40),
    gold: row.readUInt16LE(44),
    common: row.readUInt8(48),
    rare: row.readUInt8(49),
    actions: Array.from({ length: 6 }, (_, i) => row.readUInt16LE(50 + 2 * i)),
  };
}
export type ZoneMonster = ReturnType<typeof zoneMonster>;

export function adjustMonster(row: Buffer, v: ZoneMonster) {
  if (
    row.length !== 132 ||
    (row.readUInt16LE() & 32767) !== v.monster ||
    v.actions.length !== 6 ||
    v.resistances.length !== 24
  )
    throw Error("Invalid monster override");
  row[2] = v.common;
  row[3] = v.rare;
  row.writeUInt32LE(v.xp, 8);
  row.writeUInt16LE(v.gold, 12);
  const flags =
    (row.readUInt32LE(16) & 0xfc080007) |
    (v.timing << 3) |
    (v.selector << 5) |
    (v.pattern << 8) |
    (v.behaviour << 11) |
    (v.evasion << 13) |
    (v.block << 16) |
    (v.limited << 20);
  row.writeUInt32LE(flags >>> 0, 16);
  v.actions.forEach((value, i) => {
    row.writeUInt16LE(value, 24 + 2 * i);
  });
  [v.hp, v.mp, v.attack, v.defense, v.agility].forEach((value, i) => {
    row.writeUInt16LE(value, 92 + 2 * i);
  });
  row.set(v.resistances, 108);
}
