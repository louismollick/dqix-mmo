import { expect } from "bun:test";
import type { Command } from "@dqix/wire/battle";
import type { previewRewards } from "@dqix/world/fights";
import { Hero } from "@dqix/world/hero";
import { addStack, giveItem, recordObtained, removeHeld, removeStack } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import type { World } from "../../src/next/load.ts";
import type { ChapterReference, partyCommand } from "./chapter-three.ts";

export type FourthReference = ChapterReference & {
  storyItems: [frame: number, map: number, item: number, count: number, discovery: number | null][];
  effects: [number, number, number[], number[], [number, number][], [number, number][]][];
};
type Checkpoint = ChapterReference["checkpoints"][number];
export type FifthReference = Pick<ChapterReference, "transitions"> & {
  checkpoints: (Checkpoint & { index: number; otherRecords: [number, number][] })[];
  effects: [...FourthReference["effects"][number], number][];
};
export type Spells = { barrier: number; weaken: number; strong: number; weak: number; protect: number };

export function fourthCommand(
  panel: Parameters<typeof partyCommand>[0],
  member: number,
  enemy: number,
  boss: boolean,
  { spell, herb, attack }: Parameters<typeof partyCommand>[4],
  turn: number,
  { barrier, weaken, strong, weak, protect }: Spells,
): Command {
  const members = panel.panels.members;
  const own = required(members.find((m) => m.id === member));
  const options = required(panel.prompt?.members.find((m) => m.id === member));
  const role = (vocation: number) => members.find((m) => m.vocation === vocation)?.id;
  const warrior = role(1),
    priest = role(2),
    mage = role(3);
  const hero = members.find((m) => m.hero)?.id;
  const prompt = required(panel.prompt ?? undefined);
  const can = (id: number) => options.spells.some((s) => s.id === id && !s.disabled);
  const heal = can(spell);
  const cast = (id: number, target = enemy): Command => ({ kind: "spell", member, id, target });

  if (boss) {
    const ready = (id?: number) =>
      prompt.members.some(
        (m) => m.id === id && m.control === "manual" && m.spells.some((s) => s.id === spell && !s.disabled),
      );
    const hurt = members.filter((m) => m.hp > 0 && m.hp <= m.hpMax - 16).sort((a, b) => a.hp - b.hp);
    // Let the faster Hero cover emergencies, otherwise leave healing to the priest.
    const primary = ((hurt[0]?.hp ?? Infinity) <= 35 && ready(hero)) || !ready(priest) ? hero : priest;
    const need = hurt[member === primary ? 0 : 1];
    const covered = member === priest ? ready(hero) : ready(priest) || ready(hero);
    if (member !== hero && own.hp <= 35 && covered) return { kind: "defend", member };
    if (member === priest && options.coup && !options.coup.disabled && hurt.length)
      return { kind: "coup", member };
    if (need && heal) return cast(spell, need.id);
    if (need && member === hero) {
      const item = options.items.find((i) => i.id === herb && !i.disabled);
      if (item) return { kind: "item", member, id: herb, slot: item.slot, target: need.id };
    }
    if (member === mage) {
      if (turn === 0 && can(barrier)) return { kind: "spell", member, id: barrier };
      if (turn === 1 && can(weaken)) return cast(weaken);
      if (can(strong)) return cast(strong);
      if (can(weak)) return cast(weak);
    }
    if (member === warrior && options.coup && !options.coup.disabled)
      return { kind: "coup", member, target: enemy };
    if (member === priest && can(protect) && own.mp >= 12) {
      const target = [priest, mage, warrior, hero][turn];
      if (target !== undefined && options.spells.find((s) => s.id === protect)?.targets?.includes(target))
        return cast(protect, target);
    }
  } else {
    const lows = members
      .filter((m) => m.hp > 0 && m.hp < Math.min(m.hpMax * 0.8, m.hpMax - 14))
      .sort((a, b) => a.hp - b.hp);
    const healer = members.find((m) => m.id === priest);
    const target = lows[member === hero && healer?.hp && healer.mp >= 2 ? 1 : 0];
    if (heal && target) return cast(spell, target.id);
    if (member === mage && can(attack)) return cast(attack);
  }
  return { kind: "attack", target: enemy, member };
}

type Award = ReturnType<typeof previewRewards>["result"]["participants"][number];

// The movie takes a random chest and has different purchases and encounters.
// Apply only its story changes to the verified party that actually arrived.
export function fourthLedger(
  world: World,
  entry: Hero,
  herb: number,
  ref: FourthReference,
  fifth: FifthReference,
) {
  // The event finish commits both the progress and step changes together.
  // The movie shows progress alone for one frame at 337153.
  const transitions = ref.transitions.filter(([frame]) => frame !== 337153);
  transitions.push(required(fifth.transitions.find(([frame]) => frame === 370005)));
  const stops = [350020, 354873, 356824];
  const boundary = required(ref.checkpoints.at(-1));
  const arrival = required(fifth.checkpoints.find((c) => c.frame === 370019));
  const start = required(fifth.checkpoints[0]);
  expect([start.frame, start.map, start.story, start.record, start.otherRecords]).toEqual([
    boundary.frame,
    boundary.map,
    boundary.story,
    boundary.record,
    ref.otherRecords,
  ]);
  const pickups = [...ref.fixedPickups];
  const boss = required(ref.bosses[0]);
  const expected = Hero.read(entry.seal());
  const item = (id: number) => required(world.room.items.get(id));
  let story = entry.story;
  let place = entry.map;
  let wins = 0;
  let checkpoint = required(ref.checkpoints[0]);

  // The two switches are cleared before the next story checkpoint. Check
  // their intermediate states as well as the final flag bytes.
  const switches = [901, 902];
  const changes = ref.effects.filter(([, , set, clear]) =>
    switches.some((id) => set.includes(id) || clear.includes(id)),
  );
  let previous = switches.map((id) => entry.flags.has(id));

  function receive(id: number, count = 1, recipient: number | "bag" = "bag") {
    expect(giveItem(expected, item(id), count, recipient)).toEqual([
      { kind: "received", item: id, count, recipient },
    ]);
  }

  function check(saved: Hero) {
    const { frame, record, available } = checkpoint;
    expect(saved.followerKind).toBe(frame === 337154 ? 3 : 0);
    expect(Object.values(saved.story)).toEqual(checkpoint.story);
    const next = checkpoint === arrival ? arrival : undefined;
    expect(saved.storyIndex).toBe(next?.index ?? 0);
    const records = new Uint8Array(140);
    for (const [offset, value] of record) records[offset] = value;
    for (const [offset, value] of next?.otherRecords ?? ref.otherRecords) records[28 + offset] = value;
    expect(saved.storyRecords, `records at ${frame}`).toEqual(records);
    expect(saved.storyCounters).toEqual(new Int16Array(6));
    for (const id of entry.questRecords.keys())
      expect(saved.quest(id), `quest ${id} at ${frame}`).toEqual({
        ...entry.quest(id),
        stage: id === 5 ? expected.questStage(id) : available.includes(id) ? 1 : 0,
        cancelled: false,
      });
    expect(saved.acceptedQuests.bytes).toEqual(entry.acceptedQuests.bytes);
    expect(saved.questRecords).toEqual(entry.questRecords);
    expect(saved.questState).toEqual(entry.questState);

    const flags = Hero.read(expected.seal()).flags;
    // Each movie reports cumulative changes from its own entry.
    for (const { set, clear } of next ? [boundary, next] : [checkpoint]) {
      for (const id of set) {
        if (id === ref.movieRandomPickup.flag) continue;
        if (id >= 0xc77 && id <= 0x110e) expect(flags.has(id), `discovery ${id}`).toBeTrue();
        else flags.set(id);
      }
      for (const id of clear) flags.set(id, false);
    }
    expect(saved.flags.bytes, `flags at ${frame}`).toEqual(flags.bytes);
    const book = new DataView(saved.monsters.buffer, saved.monsters.byteOffset);
    for (const [index, count] of boss.bestiary)
      expect(book.getUint32(index * 4, true)).toBe(wins ? 0x800 | count : 0);
    checkParty(saved);
  }

  function checkParty(saved: Hero) {
    expect(saved.order).toEqual(entry.order);
    expect(saved.standbyCount).toBe(0);
    expect(saved.gold, "purchases, services and awards").toBe(expected.gold);
    expect(saved.wardrobeCount).toBe(expected.wardrobeCount);
    expect(saved.itemCount).toBe(expected.itemCount);
    expect(saved.importantBag).toEqual(expected.importantBag);
    expect(saved.bag).toEqual(expected.bag);
    expect(saved.equipmentBag).toEqual(expected.equipmentBag);
    for (const i of expected.order.keys()) {
      const a = saved.party(i),
        b = expected.party(i);
      expect(a.nameGlyphs).toEqual(b.nameGlyphs);
      expect(a.npcKind).toBe(b.npcKind);
      expect(a.sex).toBe(b.sex);
      expect(a.vocation).toBe(b.vocation);
      expect(a.equipment).toEqual(b.equipment);
      expect(saved.held(i)).toEqual(expected.held(i));
      expect(a.xp, "experience by member").toEqual(b.xp);
    }
  }

  function transition(h: Hero, map: number) {
    const [frame, place, , ...progress] = required(transitions.shift());
    story = h.story;
    expect([map, ...Object.values(story)], `story change at ${frame}`).toEqual([place, ...progress]);
    // The movie delivers the important item three frames after the progress
    // change. Rooms commits both effects in a single request.
    const point =
      frame === 370005 ? arrival : required(ref.checkpoints.find((c) => Bun.deepEquals(c.story, progress)));
    visit(h, map, point);
  }

  function visit(h: Hero, map: number, point: Checkpoint) {
    checkpoint = point;
    expect(map).toBe(point.map);
    for (const [at, location, id, count, discovery] of ref.storyItems) {
      if (at !== checkpoint.frame) continue;
      expect(map).toBe(location);
      if (count > 0) receive(id, count);
      else expect(removeStack(expected, item(id), -count)).toBe(-count);
      if (discovery !== null) expect(h.flags.has(discovery)).toBeTrue();
    }
    check(h);
  }
  transition(entry, entry.map);
  return {
    check(saved: Hero, map: number) {
      // Two extra cards after a transfer but before the next conversation.
      const { frame } = checkpoint;
      expect(map).toBe(frame === 337154 ? 1308 : frame === 348281 ? 1310 : checkpoint.map);
      check(saved);
    },
    checkParty,
    stop(h: Hero, map: number) {
      const frame = required(stops.shift());
      visit(h, map, required(ref.checkpoints.find((c) => c.frame === frame)));
    },
    observe(slot: Uint8Array, map: number, trip: Seat["trip"]) {
      const h = Hero.read(slot);
      if (map !== place) {
        place = map;
        // Two stops the movie skips. Entering the armour shop offers a
        // quest, and returning to the inn starts its follow-up event.
        if (map === 107) {
          expected.setQuestStage(5, 1);
          expect(h.quest(5)).toEqual(expected.quest(5));
        }
        if (map === 50101) {
          expected.flags.set(156);
          expected.flags.set(1799);
        }
      }
      const current = switches.map((id) => h.flags.has(id));
      if (!Bun.deepEquals(previous, current)) {
        const [frame, place, set, clear] = required(changes.shift());
        expect(map).toBe(place);
        expect(current, `switches at ${frame}`).toEqual(
          switches.map((id, i) => set.includes(id) || (!!previous[i] && !clear.includes(id))),
        );
        previous = current;
      }
      if (!Bun.deepEquals(story, h.story)) transition(h, map);
      // The visitor joins after the event, travels separately from the
      // four active members, then leaves on entry to the next scene.
      if (h.story.progress >= 35 && h.story.progress <= 37) {
        const following = h.story.progress === 36;
        expect(h.followerKind).toBe(following ? 3 : 0);
        expect(!!trip?.follower).toBe(following);
        expect(trip?.companions).toHaveLength(3);
      }
    },
    pickup(map: number) {
      const p = required(pickups.shift());
      expect(map).toBe(p.map);
      expected.gold += p.gold;
      if (p.item !== null) receive(p.item);
    },
    purchase(id: number, member: number, price: number) {
      const gear = item(id);
      const worn = expected.party(expected.order.indexOf(member)).equipment;
      const slot = required(gear.gear).slot;
      const old = required(worn[slot]);
      if (old > 0) expect(addStack(expected, item(old), 1)).toBe(1);
      worn[slot] = id;
      recordObtained(expected, gear);
      expected.gold -= price;
    },
    spend(amount: number) {
      expected.gold -= amount;
    },
    consume() {
      const held = expected.held(0),
        index = held.indexOf(herb);
      expect(index).toBeGreaterThanOrEqual(0);
      removeHeld(held, index);
    },
    award(result: Award, map: number, baseXp: number, before: Hero) {
      if (map === boss.map) {
        wins++;
        expect(wins).toBe(1);
        expect(before.flags.has(1485)).toBeTrue();
        expect(before.flags.has(1488)).toBeFalse();
        expect(baseXp).toBe(boss.baseXp);
        expect(result.payout.gold).toBe(boss.gold);
        expect(result.payout.items).toEqual(
          boss.drops.map(({ item, monster, slot }) => ({
            item,
            monster,
            slot,
            thief: null,
            recipient: "bag",
          })),
        );
        expect(result.events.filter((e) => e.kind === "received")).toEqual(
          boss.drops.map(({ item }) => ({ kind: "received", item, count: 1, recipient: "bag" })),
        );
        // A solo party, alive throughout, with no experience-boosting gear.
        const weights = Array.from(before.order.keys(), (i) => {
          const m = before.party(i);
          expect(m.backRow).toBe(m.vocation !== 1);
          return required(m.levels[m.vocation]) + world.battle.adjustment(baseXp);
        });
        const total = weights.reduce((sum, w) => sum + w, 0);
        const gains = result.events.filter((e) => e.kind === "experience");
        expect(gains).toHaveLength(weights.length);
        for (const [i, id] of before.order.entries())
          expect(required(gains.find((e) => e.member === id)).xp).toBe(
            Math.ceil((baseXp * required(weights[i])) / total),
          );
      }
      expected.gold += result.payout.gold;
      for (const e of result.events) {
        if (e.kind === "experience") {
          const m = expected.party(expected.order.indexOf(e.member));
          m.xp[m.vocation] = required(m.xp[m.vocation]) + e.xp;
        }
        if (e.kind === "received") receive(e.item, e.count, e.recipient);
      }
    },
    finish() {
      expect(checkpoint.frame).toBe(arrival.frame);
      expect(stops).toHaveLength(0);
      expect(transitions).toHaveLength(0);
      expect(changes).toHaveLength(0);
      expect(pickups).toHaveLength(0);
      expect(wins).toBe(1);
    },
  };
}

// A transfer and an event restart both have a tick with no showing.
// Neither gap gives the player control. Inspect the queued scene on each
// side, applying only the original changes to our own departure card.
export function departureScene(
  entry: Hero,
  fourth: FourthReference,
  fifth: FifthReference,
  phases: ChapterReference["transitions"],
) {
  const expected = Hero.read(entry.seal());
  const effects = [...fourth.effects, ...fifth.effects].filter(
    ([frame]) => frame > 356824 && frame <= 370005,
  );
  let previous = "";
  let index = 0;
  return {
    observe(seat: Seat, controlled: boolean) {
      const current = Hero.read(seat.slot);
      const scene = seat.trip?.scene;
      const event = scene?.type === "event" ? scene.id : 0;
      const projection = [seat.map, event, ...Object.values(current.story)];
      const key = projection.join();
      const changed = key !== previous;
      if (changed) {
        const [frame, map, id, ...story] = required(phases[index++]);
        expect(projection, `departure at ${frame}`).toEqual([map, id, ...story]);
        expect(seat.showing).toBeUndefined();
        while (effects.length && required(effects[0])[0] <= frame) {
          const [, , set, clear, writes] = required(effects.shift());
          for (const flag of set) expected.flags.set(flag);
          for (const flag of clear) expected.flags.set(flag, false);
          for (const [offset, byte] of writes) expected.storyRecords[offset] = byte;
        }
        previous = key;
      }
      expect(controlled).toBe(index === phases.length);
      expect(current.storyIndex).toBe(0);
      expect(current.storyCounters).toEqual(entry.storyCounters);
      expect(current.storyRecords).toEqual(expected.storyRecords);
      expect(current.flags.bytes).toEqual(expected.flags.bytes);
      return changed;
    },
    finish() {
      expect(index).toBe(phases.length);
      expect(effects).toHaveLength(0);
    },
  };
}
