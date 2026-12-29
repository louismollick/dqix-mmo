import { readProgram } from "@dqix/rom/program";
import { type Rom, view } from "@dqix/rom/rom";
import { unfold } from "@dqix/rom/unfold";
import { addPlayTime } from "./clock.ts";
import { createHero, readCreator } from "./creation.ts";
import { initSpots, tickSpots } from "./field/gather.ts";
import { draw, type LootRandom } from "./field/loot.ts";
import { landScene } from "./field/scene.ts";
import { area, arrive, readPlaces } from "./field/trip.ts";
import { Hero, type Member, slotSize } from "./hero.ts";
import { recordObtained } from "./items.ts";
import { type FieldRandom, next } from "./random.ts";
import { records, required } from "./records.ts";
import { readStarters, startingParty } from "./starting.ts";
import { readHeroRules } from "./stats.ts";

export function readOpening(rom: Rom, language = 1, modules = readProgram(rom)) {
  const main = required(modules.find((m) => m.name === "main"));
  const bytes = (address: number, length: number) =>
    main.bytes.subarray(address - main.base, address - main.base + length);
  const places = readPlaces(rom, modules);
  const ids = required(unfold(rom.file("data/scenario/questidtbl.bin"))[0]?.()[0]);
  const extras: number[] = [];
  for (const { args } of records(view(ids))) {
    const [id, number] = args;
    if (id !== undefined && id < 204 && number !== undefined && number >= 121 && number <= 184)
      extras.push(id);
  }
  return {
    places,
    extras,
    creator: readCreator(rom, modules),
    starters: readStarters(rom, language, modules),
    rules: readHeroRules(rom, places.items),
    signature: bytes(0x20f1bf8, 16),
    version: bytes(0x20f1bf0, 8),
    appearance: bytes(0x20e8bd8, 20),
  };
}
type Opening = ReturnType<typeof readOpening>;

// Formatting writes just the signature and two empty headers. The empty
// network record is shorter than the one written with a full slot.
export function blankCard(data: Opening) {
  const card = new Uint8Array(slotSize * 2).fill(255),
    v = view(card);
  card.set(data.signature);
  for (const offset of [0, slotSize]) {
    card.fill(0, offset + 16, offset + 0x78);
    card.set(data.version, offset + 24);
    for (const [at, end] of [
      [16, 36],
      [36, 0x78],
    ] as const)
      v.setUint32(offset + at, Bun.hash.crc32(card.subarray(offset + at + 4, offset + end)), true);
  }
  return card;
}

// GeneratePlayerId uses six independent seeds. Its timer samples count
// 64 bus cycles each, including the interval spent reading the wall clock.
export function playerId(seconds: number, ticks: number, mac: number) {
  const seeds = [
    Math.trunc(seconds / 3600) % 24,
    Math.trunc(seconds / 60) % 60,
    seconds % 60,
    Math.trunc(((ticks << 6) >>> 0) / 0x82ea),
    Math.trunc((Math.imul(ticks + 1, 0xfa00) >>> 0) / 0x82ea),
    mac | 0,
  ];
  return Uint8Array.from(seeds, (lo) => {
    const r = { hi: lo < 0 ? 0xffffffff : 0, lo: lo >>> 0 };
    next(r);
    return r.hi & 255;
  });
}

function firstSlot(data: Opening, id: Uint8Array, first: Member) {
  if (id.length !== 6) throw RangeError("Invalid player id");
  const slot = new Uint8Array(slotSize),
    v = view(slot);
  slot.fill(255, 0, 16);
  slot.set(data.version, 24);
  slot[20] = slot[21] = 1;
  // The two serialized bag descriptors contain the original addresses of
  // their id and count arrays. The equipment inventory has no descriptor.
  const party = 0x20f33d8 + 0x2a04;
  for (const [at, base, count] of [
    [0x1de4, party, 152],
    [0x2b90, party + 0xe04, 94],
  ] as const) {
    v.setUint32(at, base + 12, true);
    v.setUint32(at + 4, base + 12 + 2 * count, true);
    v.setUint16(at + 8, count, true);
  }
  slot.fill(3, 0x2ce0, 0x2ce2);
  slot.set(id, 0x2d00);
  // WriteSaveData reuses the freed party buffer for field items. Only
  // the set index and spot words are written, leaving three roster bytes.
  slot.set(first.record.subarray(1, 4), 0x3445);
  // UnlockExtras runs on the first field load as well as after a restart.
  const guests = (1 << 24) - 2;
  v.setUint32(0x2d08, guests, true);
  v.setUint32(0x2d0c, guests, true);
  slot[0x5a84] = slot[0x5a86] = 1;
  const profile = (at: number) => {
    v.setUint32(at, 2000 | (1 << 12) | (1 << 16) | (1 << 30), true);
    v.setUint32(at + 4, 511 | (300 << 9) | (706 << 19), true);
  };
  profile(0x6964);
  for (let i = 0; i < 30; i++) {
    const at = 0x3f48 + i * 0xe8;
    profile(at + 0x6c);
    slot.set(data.appearance, at + 0x1a);
    slot[at + 0x2e] = 4;
    v.setUint16(at + 0x30, 0x36b7, true);
    v.setUint16(at + 0x32, 0x1000, true);
    v.setUint16(at + 0x34, 0x1000, true);
  }
  // Unwritten padding remains erased.
  slot.fill(255, 0x6962, 0x6964);
  slot.fill(255, 0x6fe0);
  for (let i = 0; i < 6; i++) v.setInt16(0x6cc4 + i * 40, -1, true);
  v.setInt16(0x6db8, -1, true);
  return slot;
}

// Loading screen colour rolls and effective field deltas (in ms) share
// one random stream. Their order depends on how long loading takes.
type OpeningInputs = {
  id: Uint8Array;
  random: LootRandom;
  field: FieldRandom;
  loading: readonly ("colour" | number)[];
  seconds: number;
};
export function startGame(
  data: Opening,
  choice: Parameters<typeof createHero>[1],
  { id, random, field, loading, seconds }: OpeningInputs,
) {
  const member = createHero(data.creator, choice);
  if (!member) throw RangeError("Invalid character");
  const roster = startingParty(data.starters, data.rules, field, member);
  const hero = Hero.create(firstSlot(data, id, required(roster.waiting[0])), roster.waiting, roster.active);
  hero.bag.ids.fill(-1);
  hero.importantBag.ids.fill(-1);
  hero.equipmentBag.ids.fill(-1);
  for (const id of hero.party(0).equipment) {
    const item = data.places.items.get(id);
    if (item) recordObtained(hero, item);
  }
  hero.tricks.fill(-1);
  hero.tricks[0] = 3;
  hero.returnMap = 0x452;
  hero.moveShip({ map: 0x76c, feature: 0, x: 0x19000, y: 0x199, z: 0x38ccc });
  hero.seaSteps = 80;
  hero.setTrainStop(2, false);
  for (let i = 0; i < 5; i++) hero.storyRecords.set([1, 1, 1], 28 * i);
  hero.story = { chapter: 1, step: 1, subStep: 1, progress: 1 };
  hero.dayTimer = data.places.cycle.day;
  if (data.extras.length) hero.flags.set(0x797);
  for (const id of data.extras) hero.setQuest(id, { stage: 0, cancelled: false, unlocked: true });
  hero.spotSet = 8;
  initSpots(hero, data.places.spots(draw(random) % 8));
  // RunGameLoop also rolls a seed for the first field load.
  draw(random);
  hero.clearNearestNpc();
  const room = area(data.places, 1112);
  // MarkZoneVisited runs in the staging zone and again on the event map.
  for (const map of [0x1905, room.id]) data.places.markVisited(hero, map);
  // KeyManager records the button press that confirms creation.
  hero.flags.set(0x113e);
  hero.map = room.id;
  hero.setPosition({ ...room.layout.start.point, facing: room.layout.start.yaw });
  const trip = arrive(hero, data.places, room, {
    random,
    field,
    clock: { index: 0, seconds: 60 },
    tick: 0,
    cooldown: 0,
    repel: null,
  });
  landScene(hero, data.places, room, trip);
  trip.scene = { type: "event", id: 0x53fc };
  for (const step of loading) {
    if (step === "colour") draw(random);
    else tickSpots(hero, trip.clock, random, step, 0);
  }
  addPlayTime(hero, seconds);
  // The initial portable checkpoint accompanies a held event. Player
  // quick saves still require control of the field.
  const card = blankCard(data);
  card.set(hero.seal(), slotSize);
  return { hero, trip, card };
}
