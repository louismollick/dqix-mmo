import { expect } from "bun:test";
import type { Command } from "@dqix/wire/battle";
import type { MenuAction } from "@dqix/wire/menu";
import type { Hero } from "@dqix/world/hero";
import { addStack, itemCount, removeStack } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import { refreshStats } from "@dqix/world/stats";
import type { World } from "../../src/next/load.ts";
import type { Spells } from "./chapter-four.ts";
import type { SixthRoute } from "./chapter-six.ts";
import type { partyCommand, Walk } from "./chapter-three.ts";

type Strategy = { reserve: number; defend: number; supportTurns: number };
export type SeventhRoute = {
  inputs: {
    recoverBefore: number;
    strategies: Record<number, Strategy>;
    moves: (
      | Walk
      | { zoom: number }
      | { buy: number; count: number }
      | Extract<MenuAction, { kind: "equip" }>
      | { walks: Record<number, Walk[]> }
      | "leave"
      | "night"
      | "close"
      | "boss"
      | "save"
    )[];
  };
  phases: SixthRoute["phases"];
  reference: Omit<SixthRoute["reference"], "boundary"> & {
    boundary: {
      inn: number;
      preBattleCard: number;
      progress54: number;
      chapterNineAdvance: number;
      recovery: number;
      nextLibraryCard: number;
    };
  };
};

// The Hero takes the urgent heal when both casters are ready. Keep enough
// MP for later rounds and let the warrior cover a third casualty.
export function portCommand(
  panel: Parameters<typeof partyCommand>[0],
  member: number,
  enemy: number,
  { spell, herb }: Parameters<typeof partyCommand>[4],
  turn: number,
  { strong, weak, weaken, barrier, protect }: Spells,
  { reserve, defend, supportTurns }: Strategy,
): Command {
  const members = panel.panels.members;
  const own = required(members.find((m) => m.id === member));
  const options = required(panel.prompt?.members.find((m) => m.id === member));
  const can = (id: number) => options.spells.some((s) => s.id === id && !s.disabled);
  const hurt = members.filter((m) => m.hp > 0 && m.hp <= m.hpMax - 18).sort((a, b) => a.hp - b.hp);
  const cast = (id: number, target = enemy): Command => ({ kind: "spell", id, member, target });
  const priest = required(members.find((m) => m.id === 2));
  const urgent = (hurt[0]?.hp ?? Infinity) <= 35 && required(members[0]).mp >= 2;
  const primary = !priest.hp || priest.mp < 2 || urgent ? 0 : 2;
  if (options.coup && !options.coup.disabled) {
    if (member === 2 && hurt.length) return { kind: "coup", member };
    if (member === 3) return { kind: "coup", member, target: enemy };
  }
  if (member === 2 || member === 0) {
    const who = hurt[member === primary ? 0 : 1];
    if (who && can(spell)) return cast(spell, who.id);
    const target = [2, 3, 1, 0, 2, 3][turn];
    if (member === 2 && target !== undefined && can(protect)) return cast(protect, target);
    if (member === 0 && own.mp >= reserve && can(strong)) return cast(strong);
  } else if (own.hp <= defend) return { kind: "defend", member };
  if (member === 1) {
    if (turn % 6 === 0 && can(weaken)) return cast(weaken);
    if (turn === 1 && can(barrier)) return { kind: "spell", id: barrier, member };
    if (can(strong)) return cast(strong);
    if (can(weak)) return cast(weak);
  }
  const item = options.items.find((i) => i.id === herb && !i.disabled);
  if (member === 3 && turn < supportTurns && hurt[2] && item)
    return { kind: "item", member, slot: item.slot, id: herb, target: hurt[2].id };
  return { kind: "attack", member, target: enemy };
}

export function portLedger(
  world: World,
  expected: Hero,
  ref: Pick<SeventhRoute["reference"], "movieEquipment" | "movieTrades">,
) {
  const trades = ref.movieTrades.slice();
  // Some pieces from the movie are already worn on these histories.
  const worn = (id: number) => expected.party(expected.order.indexOf(id));
  const changes = ref.movieEquipment.filter(([, id, slot, , item]) => worn(id).equipment[slot] !== item);
  let stays = 0,
    recoveries = 0;
  return {
    purchase(map: number, item: number, count: number, price: number) {
      const [, , place, goods, quantity, delta] = required(trades.shift());
      expect([map, item, count, -price * count]).toEqual([place, goods, quantity, delta]);
      expected.gold += delta;
    },
    equip(member: number, item: number) {
      const [, id, slot, , next] = required(changes.shift());
      const gear = required(world.room.items.get(item));
      expect([member, required(gear.gear).slot, item]).toEqual([id, slot, next]);
      const m = worn(member);
      const old = world.room.items.get(required(m.equipment[slot]));
      if (old && itemCount(expected, gear) === 1 && !itemCount(expected, old)) {
        const ids = expected.equipmentBag.ids;
        const index = ids.indexOf(item);
        expect(index).toBeGreaterThanOrEqual(0);
        ids[index] = old.id;
      } else {
        expect(removeStack(expected, gear, 1)).toBe(1);
        if (old) expect(addStack(expected, old, 1)).toBe(1);
      }
      m.equipment[slot] = item;
      // This torso has a matching base model in the appearance record.
      if (slot === 0)
        new DataView(m.appearance.buffer, m.appearance.byteOffset).setInt16(22, 14000 + (item % 1000), true);
      refreshStats(m, world.battle.hero);
    },
    restore(source: "inn" | "story") {
      if (source === "inn") {
        expect(++stays).toBe(1);
        expected.gold -= 20;
      } else recoveries++;
      for (const i of expected.order.keys()) {
        const m = expected.party(i);
        if (source === "story") m.status.bytes[0] = m.status.has(2) ? 4 : 0;
        m.setStat("hp", m.stat("maxHp"));
        m.setStat("mp", m.stat("maxMp"));
      }
    },
    finish() {
      expect(trades).toHaveLength(0);
      expect(changes).toHaveLength(0);
      expect([stays, recoveries]).toEqual([1, 2]);
    },
  };
}
