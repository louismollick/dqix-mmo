import { B } from "./arena.ts";

// Follow the action lists in execution order. Pool indices, including the
// message pool's allocation order, are not the order of effects on screen.
export function readTurn(mem: Buffer, base = B, address = base) {
  const coins = new Map<number, number>();
  const byte = (p: number) => mem.readUInt8(p);
  const short = (p: number) => mem.readUInt16LE(p);
  const word = (p: number) => mem.readUInt32LE(p);
  function chain(at: number, next: number, count = Infinity) {
    const list: number[] = [];
    for (let link = word(at); link && list.length < count; link = word(base + link - address + next)) {
      const index = link - address;
      if (index < 0x20 || index >= 0x8e98 || list.length >= 360) throw Error("Invalid battle link");
      list.push(base + index);
    }
    return list;
  }
  function results(at: number) {
    return chain(at, 32).map((r) => ({
      flags: word(r),
      effect: word(r + 4),
      amount: mem.readInt16LE(r + 12),
      hp: short(r + 14),
      mp: short(r + 16),
      maxHp: short(r + 18),
      maxMp: short(r + 20),
      status: word(r + 24),
      state: word(r + 28),
      messages: chain(r + 8, 4).map(short),
    }));
  }
  const events = Array.from({ length: word(base + 0x8e24) }, (_, i) => {
    const at = base + 0x821c + 40 * i;
    const actors = chain(at + 16, 48).map((p) => {
      // The coin award goes on actor list 2, separate from damage and healing.
      const id = short(p + 32);
      for (const r of results(p + 8))
        if (r.messages.includes(0x172)) coins.set(id, (coins.get(id) ?? 0) + r.amount);
      return {
        id,
        // The action actor has already paid for this move. Never retain
        // an enemy's exact MP for the party display.
        mp: id < 4 ? short(p + 36) : null,
        drained: mem.readInt16LE(p + 28),
        results: results(p + 16),
        extra: results(p + 20),
      };
    });
    // A follow-up can copy a single target with its original next pointer
    // intact (0215b278). Its target count bounds the list in that case.
    const targets = chain(at + 20, 32, byte(at + 9)).map((p) => {
      // DisplayActionResult resolves all three lists through the last slot
      // (0215ffa0). The first slot is still the target of the initial motion.
      const last = Math.max(0, Math.min(2, byte(p + 23) - 1));
      return {
        id: short(p + 14),
        recipient: short(p + 14 + 2 * last),
        results: results(p),
        extra: results(p + 4),
        counter: results(p + 8),
      };
    });
    if (actors.length !== byte(at + 8) || targets.length !== byte(at + 9))
      throw Error("Incomplete battle action");
    return {
      action: short(at),
      ...(short(at) === 0xa5 && short(at + 4) > 0 ? { stolenItem: short(at + 4) } : {}),
      item: mem.readInt16LE(at + 6),
      flags: byte(at + 11),
      actors,
      targets,
      messages: Array.from({ length: 7 }, (_, i) => short(at + 24 + 2 * i)),
    };
  });
  return { events, coins };
}

export function actions(mem: Buffer, base = B, address = base) {
  return readTurn(mem, base, address).events;
}
export type BattleAction = ReturnType<typeof actions>[number];
