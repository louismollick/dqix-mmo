// Offsets are slot-relative (WriteSaveData_020a9eb8). The server runs little endian.
// Keep even the unused bytes. A slot may be one half of a card with two valid returns.
export const slotSize = 0x8000;
type Port = { map: number; feature: number; x: number; z: number };
const seals = [
  [16, 20, 36],
  [36, 40, 132],
  [132, 136, 28644],
] as const;

export class Bits {
  constructor(readonly bytes: Uint8Array) {}
  has(index: number) {
    if (!Number.isInteger(index) || index < 0 || index >= this.bytes.length * 8) throw new RangeError("bit");
    return !!((this.bytes[index >> 3] ?? 0) & (1 << (index & 7)));
  }
  set(index: number, on = true) {
    if (this.has(index) !== on) this.bytes[index >> 3] = (this.bytes[index >> 3] ?? 0) ^ (1 << (index & 7));
  }
}

// BuildPattyMember_020830cc packs three ten-bit fields per word.
const stats = {
  strength: 0,
  agility: 1,
  resilience: 2,
  deftness: 3,
  charm: 4,
  magicalMending: 5,
  magicalMight: 6,
  hp: 7,
  mp: 8,
  maxHp: 9,
  maxMp: 10,
  attack: 11,
  defense: 12,
  style: 13,
};
type Stat = keyof typeof stats;
function packed(word: number, shift: number, mask: number, value: number) {
  if (!Number.isInteger(value) || value < 0 || value > mask) throw new RangeError("packed value");
  return (word & ~(mask << shift)) | (value << shift);
}

export function readName(glyphs: Uint8Array) {
  let name = "";
  for (const g of glyphs) {
    if (!g) break;
    name +=
      g >= 18 && g < 70
        ? String.fromCharCode(g + (g < 44 ? 47 : 53))
        : g >= 8 && g < 18
          ? String(g - 8)
          : "?";
  }
  return name || null;
}

export class Member {
  private readonly view: DataView;
  constructor(bytes: Uint8Array) {
    this.view = new DataView(bytes.buffer, bytes.byteOffset, 0x23c);
  }
  private bytes(at: number, length: number) {
    return new Uint8Array(this.view.buffer, this.view.byteOffset + at, length);
  }
  get backRow() {
    return !!(this.view.getUint8(1) & 16);
  }
  set backRow(value: boolean) {
    this.view.setUint8(1, packed(this.view.getUint8(1), 4, 1, +value));
  }
  get npcKind() {
    return this.view.getUint8(1) >>> 5;
  }
  set npcKind(value: number) {
    this.view.setUint8(1, packed(this.view.getUint8(1), 5, 7, value));
  }
  get levels() {
    return this.bytes(2, 13);
  }
  get revocations() {
    return this.bytes(15, 13);
  }
  get xp() {
    return new Uint32Array(this.view.buffer, this.view.byteOffset + 0x1c, 13);
  }
  get vocation() {
    return this.view.getUint32(0x50, true);
  }
  set vocation(value: number) {
    this.view.setUint32(0x50, value, true);
  }
  get takenVocations() {
    return new Bits(this.bytes(0x54, 2));
  }
  get seedBonuses() {
    return this.bytes(0x58, 13 * 12);
  }
  get remainingSkillPoints() {
    return this.view.getUint16(0xf4, true);
  }
  set remainingSkillPoints(value: number) {
    this.view.setUint16(0xf4, value, true);
  }
  get skillPoints() {
    return this.bytes(0xf6, 27);
  }
  get spells() {
    return new Bits(this.bytes(0x111, 9));
  }
  get skills() {
    return new Bits(this.bytes(0x11a, 36));
  }
  get status() {
    return new Bits(this.bytes(0x13e, 1));
  }
  get tactic() {
    return this.view.getUint8(0x13f) >>> 3;
  }
  set tactic(value: number) {
    this.view.setUint8(0x13f, packed(this.view.getUint8(0x13f), 3, 31, value));
  }
  get nameGlyphs() {
    return this.bytes(0x140, 12);
  }
  stat(key: Stat) {
    const i = stats[key];
    return (this.view.getUint32(0x14c + 4 * Math.floor(i / 3), true) >>> (10 * (i % 3))) & 1023;
  }
  setStat(key: Stat, value: number) {
    const i = stats[key],
      at = 0x14c + 4 * Math.floor(i / 3);
    this.view.setUint32(at, packed(this.view.getUint32(at, true), 10 * (i % 3), 1023, value), true);
  }
  // Appearance order has ten entries, including shield and accessory at 8 and 9.
  get appearance() {
    return this.bytes(0x160, 0x1c);
  }
  get sex() {
    return this.view.getUint8(0x174) & 1;
  }
  set sex(value: number) {
    this.view.setUint8(0x174, packed(this.view.getUint8(0x174), 0, 1, value));
  }
  get equipment() {
    return new Int16Array(this.view.buffer, this.view.byteOffset + 0x160, 10);
  }
  get vocationEquipment() {
    return new Int16Array(this.view.buffer, this.view.byteOffset + 0x17c, 96);
  }
  get record() {
    return this.bytes(0, 0x23c);
  }
  get standbyId() {
    return this.view.getUint8(0) & 63;
  }
  get preset() {
    return this.view.getUint8(0x13f) & 7;
  }
  set colour(value: number) {
    this.view.setUint8(1, packed(this.view.getUint8(1), 0, 15, value));
  }
  get colour() {
    return this.view.getUint8(1) & 15;
  }
}

export const revocationFlag = (job: number) => 0x118b + job;

// World state left behind when travelling. Active quests stay at home.
// Their first-completion bits (questState + 0x84) and dates travel back.
const homeRanges = [
  [20, 21],
  [32, 36], // Quick return mode and daylight.
  [0x2cd4, 0x2d00], // Church, realm, ship and train.
  [0x2d10, 0x30f8], // Accepted quests, story, flags, counters and current objectives.
  [0x3444, 0x35d8], // Gathering spots.
  [0x69e0, 0x69fc], // Quick position and room masks.
] as const;
export class Hero {
  private readonly view: DataView;
  private constructor(private readonly slot: Uint8Array) {
    this.view = new DataView(slot.buffer, slot.byteOffset, slot.length);
  }

  static create(slot: Uint8Array, ...members: Parameters<Hero["replaceRoster"]>) {
    if (slot.length !== slotSize) throw Error("Invalid new slot");
    const hero = new Hero(slot.slice());
    hero.replaceRoster(...members);
    return hero;
  }
  static read(bytes: Uint8Array) {
    if (bytes.length !== slotSize || bytes[21] !== 1) throw new Error("Missing save slot");
    const hero = new Hero(new Uint8Array(bytes));
    for (const [at, start, end] of seals) {
      if (hero.view.getUint32(at, true) !== Bun.hash.crc32(bytes.subarray(start, end)))
        throw new Error("Broken seal");
    }
    hero.validateRoster(hero.standbyCount, hero.order);
    if (hero.storyIndex >= 5) throw Error("Invalid story index");
    return hero;
  }
  // Compare the canonical slot so saving and reloading an unchanged Hero
  // does not invalidate a running fight.
  get revision() {
    return Bun.hash.xxHash64(this.seal()).toString(16);
  }
  seal() {
    this.validateRoster(this.standbyCount, this.order);
    const out = this.slot.slice(),
      view = new DataView(out.buffer);
    for (const [at, start, end] of seals) view.setUint32(at, Bun.hash.crc32(out.subarray(start, end)), true);
    return out;
  }

  private validateRoster(standby: number, order: Uint8Array) {
    if (
      !Number.isInteger(standby) ||
      standby < 0 ||
      !order.length ||
      order.length > 4 ||
      standby + order.length > 13 ||
      order.some((id) => id >= 4) ||
      new Set(order).size !== order.length
    )
      throw Error("Invalid roster");
  }
  // Defines how the following views index records. Does not move the records.
  setRoster(standby: number, order: Uint8Array) {
    this.validateRoster(standby, order);
    this.slot[7572] = standby;
    this.slot.set(order, 7573);
    this.slot[7577] = order.length;
  }
  get extraStandbySlots() {
    return Math.min(4, this.view.getUint32(0x2cc0, true));
  }
  // The card stores standbys first, followed by active members in
  // formation order. Held items follow the same formation independently.
  replaceRoster(waiting: Member[], active: { id: number; member: Member; held: Int16Array }[]) {
    const order = Uint8Array.from(active, (x) => x.id);
    this.validateRoster(waiting.length, order);
    const records = [...waiting, ...active.map((x) => x.member)].map((m) => m.record.slice());
    const held = active.map((x) => x.held.slice());
    this.slot.fill(0, 136, 7572);
    this.slot.fill(0, 7573, 7577);
    this.slot.fill(0, 7578, 7650);
    this.setRoster(waiting.length, order);
    for (const [i, record] of records.entries()) this.slot.set(record, 136 + 572 * i);
    for (const [i, items] of held.entries()) this.held(i).set(items);
  }
  get standbyCount() {
    return this.view.getUint8(7572);
  }
  get order() {
    return this.slot.subarray(7573, 7573 + this.view.getUint8(7577));
  }
  private member(index: number, count: number, start: number) {
    if (!Number.isInteger(index) || index < 0 || index >= count) throw new RangeError("member");
    return new Member(this.slot.subarray(136 + 572 * (start + index)));
  }
  standby(index: number) {
    return this.member(index, this.standbyCount, 0);
  }
  // Saved in party order. The order entry is the member's ID, not its record index.
  party(index: number) {
    return this.member(index, this.order.length, this.standbyCount);
  }
  held(index: number) {
    if (!Number.isInteger(index) || index < 0 || index >= this.order.length)
      throw new RangeError("party index");
    return new Int16Array(this.slot.buffer, 7578 + 18 * index, 8);
  }
  private inventory(ids: number, counts: number, size: number) {
    return {
      ids: new Int16Array(this.slot.buffer, ids, size),
      counts: this.slot.subarray(counts, counts + size),
    };
  }
  get bag() {
    return this.inventory(0x1df0, 0x1f20, 152);
  }
  get equipmentBag() {
    return this.inventory(0x1fb8, 0x2798, 1008);
  }
  get importantBag() {
    return this.inventory(0x2b9c, 0x2c58, 94);
  }
  get volume() {
    const level = (value: number) => (value >= 1 && value <= 5 ? value : 3);
    return { music: level(this.view.getUint8(0x2ce0)), effects: level(this.view.getUint8(0x2ce1)) };
  }
  set volume(v: { music: number; effects: number }) {
    this.view.setUint8(0x2ce0, v.music);
    this.view.setUint8(0x2ce1, v.effects);
  }
  // Object 0xce is saved beside the volume settings, outside the roster.
  get followerKind() {
    return this.view.getUint8(0x2ce2);
  }
  set followerKind(kind: number) {
    this.view.setUint8(0x2ce2, kind);
  }
  // A field performance already counted the choice on an earlier update.
  gestureCounted?: true;
  get tricks() {
    return new Int8Array(this.slot.buffer, this.slot.byteOffset + 0x2ccc, 7);
  }
  get medals() {
    return this.view.getUint32(0x2cc4, true);
  }
  get gold() {
    return this.view.getUint32(0x2cb8, true);
  }
  set gold(value: number) {
    this.view.setUint32(0x2cb8, value, true);
  }
  get bank() {
    return this.view.getUint32(0x2cbc, true);
  }
  set bank(value: number) {
    this.view.setUint32(0x2cbc, value, true);
  }
  // The host sends the story records and 0x71 bytes of flags. The two
  // clear ranges are bit-aligned, not byte-aligned (021b0bc0).
  visitWorld(host: Hero) {
    this.followerKind = 0;
    this.storyIndex = host.storyIndex;
    this.story = host.story;
    this.storyRecords.set(host.storyRecords);
    const flags = this.flags;
    flags.bytes.set(host.flags.bytes.subarray(0, 0x71));
    for (let i = 0x38e; i < 0x776; i++) flags.set(i, false);
    for (let i = 0x79e; i < 0xa5a; i++) flags.set(i, false);
    this.spotSet = host.spotSet;
    this.spots.set(host.spots);
  }
  suspendWorld() {
    return Buffer.concat(homeRanges.map(([start, end]) => this.slot.subarray(start, end))).toString("base64");
  }
  resumeWorld(home: string) {
    const bytes = Buffer.from(home, "base64");
    // Keep the existing suspended-world layout for Visits already in progress.
    const volume = this.slot.slice(0x2ce0, 0x2ce2);
    const discoveries = this.flags.bytes.slice();
    let at = 0;
    for (const [start, end] of homeRanges) {
      this.slot.set(bytes.subarray(at, at + end - start), start);
      at += end - start;
    }
    if (at !== bytes.length) throw Error("Incomplete home world");
    this.slot.set(volume, 0x2ce0);
    // Item discoveries and one-time vocation rewards belong to the traveller.
    const flags = this.flags,
      found = new Bits(discoveries);
    for (let i = 0xc77; i <= 0x110e; i++) if (found.has(i)) flags.set(i);
    for (let job = 1; job <= 12; job++) if (found.has(revocationFlag(job))) flags.set(revocationFlag(job));
  }
  get story() {
    return {
      chapter: this.view.getInt32(0x2d30, true),
      step: this.view.getInt32(0x2d34, true),
      subStep: this.view.getInt32(0x2d38, true),
      progress: this.view.getInt32(0x2d3c, true),
    };
  }
  set story(place: { chapter: number; step: number; subStep: number; progress: number }) {
    new Int32Array(this.slot.buffer, 0x2d30, 4).set([
      place.chapter,
      place.step,
      place.subStep,
      place.progress,
    ]);
    // SetStoryChapter, SetStoryStep and SetStorySubStep mirror their low bytes.
    this.storyRecords.set([place.chapter, place.step, place.subStep], 28 * this.storyIndex);
  }
  get storyIndex() {
    return this.view.getUint8(0x3072);
  }
  set storyIndex(value: number) {
    if (!Number.isInteger(value) || value < 0 || value >= 5) throw new RangeError("story index");
    this.view.setUint8(0x3072, value);
  }
  get storyRecords() {
    return this.slot.subarray(0x2d40, 0x2dcc);
  }
  get chapterFlags() {
    const at = this.storyIndex * 28 + 3;
    return new Bits(this.storyRecords.subarray(at, at + 4));
  }
  get stepFlags() {
    const at = this.storyIndex * 28 + 16;
    return new Bits(this.storyRecords.subarray(at, at + 4));
  }

  static flags(slot: Uint8Array) {
    return new Bits(slot.subarray(0x2dcc, 0x3000));
  }
  get flags() {
    return Hero.flags(this.slot);
  }
  get storyCounters() {
    return new Int16Array(this.slot.buffer, 0x3000, 6);
  }
  get acceptedQuests() {
    return new Bits(this.slot.subarray(0x2d10, 0x2d2a));
  }
  get questState() {
    return this.slot.subarray(0x3074, 0x3114);
  }
  get questRecords() {
    return new Uint32Array(this.slot.buffer, 0x3114, 204);
  }
  quest(id: number) {
    const stage = this.questStage(id);
    const bits = this.view.getUint8(0x300c + (id >> 1)) >>> ((id & 1) * 4);
    return { stage, cancelled: !!(bits & 4), unlocked: !!(bits & 8) };
  }
  setQuest(id: number, quest: { stage: number; cancelled: boolean; unlocked: boolean }) {
    this.setQuestStage(id, quest.stage);
    const at = 0x300c + (id >> 1);
    this.view.setUint8(
      at,
      packed(this.view.getUint8(at), 2 + 4 * (id & 1), 3, +quest.cancelled + 2 * +quest.unlocked),
    );
  }
  questStage(id: number) {
    if (!Number.isInteger(id) || id < 0 || id >= 204) throw new RangeError("quest");
    return (this.view.getUint8(0x300c + (id >> 1)) >>> ((id & 1) * 4)) & 3;
  }
  setQuestStage(id: number, stage: number) {
    this.questStage(id);
    const at = 0x300c + (id >> 1);
    this.view.setUint8(at, packed(this.view.getUint8(at), (id & 1) * 4, 3, stage));
  }
  get playerId() {
    return this.slot.subarray(0x2d00, 0x2d06);
  }
  get guestbook() {
    return this.slot.subarray(0x3f48, 0x5a78);
  }
  get occupants() {
    return this.view.getUint32(0x5a78, true);
  }
  set occupants(n: number) {
    this.view.setUint32(0x5a78, n, true);
  }
  get guestTotal() {
    return this.view.getUint32(0x5a7c, true);
  }
  set guestTotal(n: number) {
    this.view.setUint32(0x5a7c, n, true);
  }
  get canvassed() {
    return (this.view.getUint32(0x3ea8, true) >>> 9) & 16383;
  }
  set canvassed(n: number) {
    this.view.setUint32(0x3ea8, packed(this.view.getUint32(0x3ea8, true), 9, 16383, n), true);
  }
  get profile() {
    return this.slot.subarray(0x6964, 0x69e0);
  }
  get title() {
    return (this.view.getUint16(0x696a, true) >>> 3) & 2047;
  }
  set title(value: number) {
    this.view.setUint16(0x696a, packed(this.view.getUint16(0x696a, true), 3, 2047, value), true);
  }
  get monsters() {
    return this.slot.subarray(0x35d8, 0x3aa8);
  }
  get alchemy() {
    return this.slot.subarray(0x3aa8, 0x3e5c);
  }
  get pals() {
    return this.slot.subarray(0x6a00, 0x6cc0);
  }
  get onlineShop() {
    return new DataView(this.slot.buffer, this.slot.byteOffset + 0x6cc0, 0x110);
  }
  get treasureMaps() {
    return this.slot.subarray(0x5e8c, 0x5e8e + 99 * 28);
  }
  // The quick-save area also holds guest records outside a grotto.
  get grottoResume() {
    return this.slot.subarray(0x6dd0, 0x6dd0 + 0x20e);
  }
  get records() {
    return this.slot.subarray(0x3e5c, 0x3f48);
  }
  get itemCount() {
    return (this.view.getUint32(0x3eac, true) >>> 9) & 511;
  }
  set itemCount(value: number) {
    this.view.setUint32(0x3eac, packed(this.view.getUint32(0x3eac, true), 9, 511, value), true);
  }
  get wardrobeCount() {
    return (this.view.getUint32(0x3eac, true) >>> 18) & 2047;
  }
  set wardrobeCount(n: number) {
    this.view.setUint32(0x3eac, packed(this.view.getUint32(0x3eac, true), 18, 2047, n), true);
  }
  get spotSet() {
    return this.view.getUint8(0x3444);
  }
  set spotSet(value: number) {
    if (!Number.isInteger(value) || value < 0 || value > 8) throw RangeError("spot set");
    this.view.setUint8(0x3444, value);
  }
  get spots() {
    return new Uint32Array(this.slot.buffer, 0x3448, 100);
  }
  get dayTimer() {
    return this.view.getFloat32(32, true);
  }
  set dayTimer(value: number) {
    this.view.setFloat32(32, value, true);
  }
  get playTime() {
    return (
      this.view.getUint16(16024, true) * 3600 + this.view.getUint8(16026) * 60 + this.view.getUint8(16027)
    );
  }
  set playTime(seconds: number) {
    if (!Number.isInteger(seconds) || seconds < 0 || seconds >= 65536 * 3600) throw new RangeError("seconds");
    this.view.setUint16(16024, Math.floor(seconds / 3600), true);
    this.view.setUint8(16026, Math.floor(seconds / 60) % 60);
    this.view.setUint8(16027, seconds % 60);
  }
  // A log write starts from the card's second slot. Neither the field
  // position nor the grotto return area is written outside Quick Save.
  keepQuickReturn(slot: Uint8Array) {
    this.slot.set(slot.subarray(0x69e0, 0x69fc), 0x69e0);
    this.slot.set(slot.subarray(0x6dd0, 0x6fe4), 0x6dd0);
  }
  get quick() {
    return this.slot[20] === 1;
  }
  set quick(quick: boolean) {
    this.slot[20] = +quick;
  }
  get trainStop() {
    return this.view.getUint8(0x2cfd);
  }
  get flying() {
    return !!this.view.getUint8(0x2cfe);
  }
  setTrainStop(stop: number, flying: boolean) {
    this.view.setUint8(0x2cfd, stop);
    this.view.setUint8(0x2cfe, Number(flying));
  }
  get departures() {
    return this.view.getUint8(0x2cff);
  }
  set departures(n: number) {
    this.view.setUint8(0x2cff, n);
  }
  get seaSteps() {
    return this.view.getInt32(0x2cf8, true);
  }
  set seaSteps(value: number) {
    this.view.setInt32(0x2cf8, value, true);
  }
  get ship() {
    return {
      map: this.view.getUint16(0x2ce4, true),
      feature: this.view.getInt16(0x2ce6, true),
      point: {
        x: this.view.getInt32(0x2ce8, true),
        y: this.view.getInt32(0x2cec, true),
        z: this.view.getInt32(0x2cf0, true),
      },
      yaw: this.view.getInt32(0x2cf4, true),
      atSea: !!this.view.getUint8(0x2cfc),
    };
  }
  set atSea(active: boolean) {
    this.slot[0x2cfc] = Number(active);
  }
  sailTo(point: { x: number; y: number; z: number }, target: number) {
    this.view.setInt32(0x2ce8, point.x, true);
    this.view.setInt32(0x2cec, point.y, true);
    this.view.setInt32(0x2cf0, point.z, true);
    this.view.setInt32(0x2cf4, target, true);
  }
  // Zoom moves only the horizontal position and the mooring reference.
  moveShip(port: Port & { y?: number }) {
    this.view.setUint16(0x2ce4, port.map, true);
    this.view.setUint16(0x2ce6, port.feature, true);
    this.view.setInt32(0x2ce8, port.x, true);
    if (port.y !== undefined) this.view.setInt32(0x2cec, port.y, true);
    this.view.setInt32(0x2cf0, port.z, true);
  }
  returnRides(port: Port | null, starflight: boolean) {
    if (port) {
      this.moveShip(port);
      this.slot[0x2cfc] = 0;
    }
    if (starflight) this.setTrainStop(1, false);
  }
  get realm() {
    return this.view.getUint8(0x2ce3);
  }
  set realm(value: number) {
    this.view.setUint8(0x2ce3, value);
  }
  get returnMap() {
    return this.view.getUint16(11476, true);
  }
  set returnMap(value: number) {
    this.view.setUint16(11476, value, true);
  }
  get map() {
    return this.quick ? this.view.getUint16(27104, true) : this.returnMap;
  }
  set map(value: number) {
    if (this.quick) this.view.setUint16(27104, value, true);
    else this.returnMap = value;
  }
  get roomMasks() {
    return { broken: this.view.getUint16(0x69f0, true), doors: this.view.getUint16(0x69f2, true) };
  }
  set roomMasks(value: { broken: number; doors: number }) {
    this.view.setUint16(0x69f0, value.broken, true);
    this.view.setUint16(0x69f2, value.doors, true);
  }
  // Quick saves also retain the nearest NPC's coordinates at 1/16 precision.
  get nearestNpcId() {
    return this.quick ? this.view.getUint8(0x69f5) : null;
  }
  setNearestNpc(id: number, position: { x: number; y: number; z: number }) {
    if (!this.quick) throw new Error("No saved position in an adventure log");
    if (!Number.isInteger(id) || id < 0 || id >= 255) throw new RangeError("Invalid NPC id");
    this.view.setUint8(0x69f5, id);
    this.setNearestNpcXZ(position.x, position.z);
    this.setNearestNpcHeight(position.y);
  }
  clearNearestNpc() {
    if (!this.quick) return;
    this.view.setUint8(0x69f5, 255);
    this.slot.fill(0, 0x69f6, 0x69fc);
  }
  get nearestNpcPosition() {
    if (!this.quick || this.nearestNpcId === 255) return null;
    return {
      x: this.view.getInt16(0x69f6, true) << 4,
      y: this.view.getInt16(0x69f8, true) << 4,
      z: this.view.getInt16(0x69fa, true) << 4,
    };
  }
  setNearestNpcHeight(y: number) {
    if (!this.quick) throw new Error("No saved position in an adventure log");
    this.view.setInt16(0x69f8, y >> 4, true);
  }
  setNearestNpcXZ(x: number, z: number) {
    if (!this.quick) throw new Error("No saved position in an adventure log");
    this.view.setInt16(0x69f6, x >> 4, true);
    this.view.setInt16(0x69fa, z >> 4, true);
  }
  get position() {
    if (!this.quick) return null;
    return {
      facing: this.view.getInt16(27106, true),
      x: this.view.getInt32(27108, true),
      y: this.view.getInt32(27112, true),
      z: this.view.getInt32(27116, true),
    };
  }
  setPosition({ facing, x, y, z }: { facing: number; x: number; y: number; z: number }) {
    if (!this.quick) throw new Error("No saved position in an adventure log");
    this.view.setInt16(27106, facing, true);
    new Int32Array(this.slot.buffer, 27108, 3).set([x, y, z]);
  }
}
