import { Bits, type Hero } from "./hero.ts";
import { type Command, required } from "./records.ts";

// Values supplied by the interaction or by the field. Missing world inputs must
// never quietly select a different branch.
export type FieldContext = {
  npc?: number;
  talkCount?: number;
  zoneTalkCount?: number;
  npcPosition?: [number, number, number];
  entrance?: number;
  event?: number;
  map?: number;
  battle?: number;
  message?: number;
  target?: number;
  choice?: number;
  timeOfDay?: number;
  party?: "solo" | "host" | "guest";
  partySize?: number;
  item?: number;
  door?: { id: number; side: number; angle: number };
  eventResult?: number;
  gestures?: number[];
  areas?: [number, number, number, number][];
  gearMarks?: number;
  styles?: number[];
  zoneFloor?: number;
  zoneType?: number;
  zoneLevel?: number;
  zoneSignal?: number;
  zoneEntry?: number;
  companion?: boolean;
  travelMode?: number;
  month?: number;
  day?: number;
  birthdayMonth?: number;
  birthdayDay?: number;
  realm?: number;
  equipmentMask?: number;
  selection?: number;
  traits?: number[];
  inactive?: boolean[];
};
export function owned(hero: Hero, id: number) {
  if (id < 0) return 0;
  let count = 0;
  for (const bag of [hero.bag, hero.importantBag, hero.equipmentBag]) {
    const i = bag.ids.indexOf(id);
    if (i >= 0) count += required(bag.counts[i]);
  }
  for (let i = 0; i < hero.order.length; i++) {
    for (const held of hero.held(i)) if (held === id) count++;
    if (hero.party(i).equipment.includes(id)) count++;
  }
  return count;
}
export function activeQuest(hero: Hero, id: number) {
  const state = hero.questState;
  const slots = new DataView(state.buffer, state.byteOffset + 4, 128);
  for (let i = 0; i < required(state[0]); i++)
    if ((slots.getUint16(i * 16, true) & 511) === id)
      return new DataView(slots.buffer, slots.byteOffset + i * 16, 16);
  return undefined;
}
export function counter(index: number) {
  return required([10, 10, 12, 14, 4, 6, 8, 10, 12, 14][index]);
}
export function questMatches(hero: Hero, id: number, state: number, guest = false) {
  if (guest && id < 174) return false;
  const q = hero.quest(id);
  switch (state) {
    case -1:
    case 65535:
    case 5:
      return q.stage === 0;
    case 0:
      return q.stage === 2;
    case 1:
      return q.cancelled;
    case 2:
      return q.stage === 3;
    case 3:
      return q.stage === 1;
    default:
      return false;
  }
}
export function radians(degrees: number) {
  const f = Math.fround,
    pi = f(Math.PI);
  let angle = f(f(pi * degrees) / 180);
  if (angle > pi * 2) angle = f(angle - pi * 2);
  else if (angle < 0) angle = f(angle + pi * 2);
  return Math.trunc(4096 * angle);
}
export function scriptFlag(index: number) {
  return index >= 1024 ? index + 0x6fa : index;
}
function mask(bits: Bits, index: number) {
  return bits.has(index) ? 1 << (index & 7) : 0;
}
const signed = (n: number) => (n << 16) >> 16;
// Equipment conditions expand to two nodes. The first leaves a party mask.
// The second can match only those same members.
export function equipmentCheck(
  hero: Hero,
  ctx: FieldContext,
  { code, value, extra }: Command,
  first: boolean,
) {
  const [a = 0, b = 0, c = 0, d = 0] = extra;
  const wanted = first ? [value, a >>> 16, a & 65535, b >>> 16] : [b & 65535, c >>> 16, c & 65535, d];
  const indices = first ? [0, 1, 4, 5] : [6, 7, 8, 9];
  let mask = ctx.equipmentMask ?? 0;
  for (let i = 0; i < (code === 82 ? 1 : hero.order.length); i++) {
    // Condition 82 tests only the protagonist, still using bit zero for both nodes.
    const index = code === 82 ? hero.order.indexOf(0) : i;
    if (index < 0 || ctx.inactive?.[index] || (!first && !(mask & (1 << i)))) continue;
    const eq = hero.party(index).equipment;
    if (
      wanted.every(
        (v, j) => signed(v) === 0 || (first && signed(v) < 0) || eq[required(indices[j])] === signed(v),
      )
    ) {
      if (!first) return 1;
      mask |= 1 << i;
    }
  }
  if (!first) return 0;
  ctx.equipmentMask = mask;
  return mask;
}
export function condition(hero: Hero, c: FieldContext, cmd: Command): number {
  const { code: k, value: v, extra } = cmd;
  const [x = 0, y = 0] = extra,
    a = x >>> 16,
    b = x & 65535,
    d = y >>> 16,
    e = y & 65535;
  const party = c.party ?? "solo",
    guest = party === "guest",
    size = c.partySize ?? hero.order.length;
  const network = (mode: number) => [party === "solo", party !== "solo", !guest, guest][mode] ?? false;
  const available = !guest || v >= 174;
  const has = (id: number) => hero.flags.has(scriptFlag(id));
  const protagonist = () => hero.party(hero.order.indexOf(0));
  const alive = (i: number) => !c.inactive?.[i] && hero.party(i).stat("hp") > 0;
  const flag = (bits: Bits, i: number) => (k % 2 ? Number(!bits.has(i)) : mask(bits, i));
  const yes = Number;
  if (k >= 53 && k <= 61 && (v !== c.npc || !questMatches(hero, a, b, guest))) return 0;
  switch (k) {
    case 0:
    case 1:
      return flag(hero.flags, v);
    case 2:
    case 3:
      return flag(hero.chapterFlags, v);
    case 4:
    case 5:
      return flag(hero.stepFlags, v);
    case 6:
    case 7:
    case 8:
    case 9:
    case 11:
    case 12:
      return yes(v === ([c.npc, c.entrance, c.event, c.map, c.battle, c.message, c.target][k - 6] ?? 0));
    case 13:
      return yes(size >= v);
    case 15:
      return yes(size === v);
    case 16:
      return yes(v === c.choice);
    case 17:
      return yes((required(c.timeOfDay) === 0) === (v === 1));
    case 18:
    case 19:
      return yes(owned(hero, signed(v)) > 0 === (k === 18));
    case 20:
    case 21:
    case 22:
    case 25:
    case 28:
      return yes(questMatches(hero, v, k === 25 ? 3 : k === 28 ? 5 : k - 20, guest));
    case 23:
      return yes(network(v));
    case 26:
      return mask(hero.flags, scriptFlag(v));
    case 27:
      return yes(!has(v));
    case 29:
      return yes(c.door?.id === v && c.door.side === x && c.door.angle === radians(y));
    case 31:
      return yes(signed(v) === (c.eventResult ?? 0));
    case 32:
    case 33: {
      const gestures = c.gestures?.slice() ?? [];
      for (let i = 0; i < 4; i++) {
        const id = (x >>> (24 - 8 * i)) & 255;
        if (!id) continue;
        if (k === 32) {
          if (gestures[i] !== id) return 0;
        } else {
          const at = gestures.indexOf(id);
          if (at < 0) return 0;
          gestures.splice(at, 1);
        }
      }
      return 1;
    }
    case 34:
      return yes(hero.order.length > 1 === !!v);
    case 35:
      return yes(hero.story.subStep === v);
    case 36:
      return yes((protagonist().stat("hp") === 0) === !!v);
    case 37:
    case 38:
      return yes(available && new Bits(hero.questState.subarray(0x84)).has(v) === (k === 37));
    case 41: {
      if (!c.areas) return 0;
      const pos = required(hero.position ?? undefined);
      return yes(
        c.areas.some(([x1, z1, x2, z2]) => pos.x < x1 && pos.z < z1 && pos.x > x2 && pos.z > z2) === !!v,
      );
    }
    case 42:
      return yes(protagonist().vocation === v);
    case 43:
      return yes(hero.title === v);
    case 44:
      // Also used by quest prerequisites, independently of zone triggers.
      return yes(hero.order.some((_, i) => alive(i) && required(hero.party(i).skillPoints[v]) >= x));
    case 45:
    case 46: {
      // Six equipment style scores include charm. The comparison subtracts
      // base charm after applying the cap to each style.
      const stats = required(c.styles);
      const value = required(stats[v]);
      return yes(k === 45 ? value === Math.max(...stats) : value - protagonist().stat("charm") <= a === !!b);
    }
    case 47:
      return yes(required(c.gearMarks) >= x === !!v);
    case 48:
      return yes(owned(hero, signed(v)) >= x);
    case 49:
    case 80:
      return yes(
        hero.order.some((_, i) => {
          const m = hero.party(i);
          return (
            alive(i) && (k === 80 || m.vocation === v) && required(m.levels[m.vocation]) >= (k === 80 ? v : x)
          );
        }),
      );
    case 50:
    case 82:
      return equipmentCheck(hero, c, cmd, true) && equipmentCheck(hero, c, cmd, false);
    case 51:
      return yes(((activeQuest(hero, v)?.getUint16(0, true) ?? 0) & 32768) !== 0);
    case 52:
      return yes(v === c.npc && !hero.stepFlags.has(a) && network(b));
    case 53:
      return yes(c.message === d && c.choice === e);
    case 54:
      return yes(owned(hero, signed(d)) > 0);
    case 55:
      return 1;
    case 56:
      return yes((protagonist().stat("hp") === 0) === !!d);
    case 57:
    case 58:
      return yes(has(d) === (k === 57) && network(e));
    case 59:
    case 60:
      return yes(has(d) === (k === 59));
    case 61:
      return yes(network(d));
    case 62:
    case 63:
      return yes(v === c.npc && hero.flags.has(a) === (k === 62) && network(b));
    case 67:
      return mask(hero.flags, v + 0x1136);
    case 68:
      return yes(!hero.flags.has(v + 0x1136));
    case 73:
      return yes(required(hero.storyCounters[5]) >= x === !!v);
    case 74:
      return yes((c.item ?? 0) === x);
    case 75:
    case 76:
      return yes((c.selection ?? 0) === b);
    case 78: {
      const n = activeQuest(hero, v)?.getUint16(counter(a), true);
      return yes(n !== undefined && (y === 0 ? n >= b : y === 1 ? n < b : y === 2 && n === b));
    }
    case 81:
      return yes((party !== "solo") === !!v);
    case 84:
      return yes(required(c.travelMode) === v);
    case 86: {
      for (let i = 0; i < hero.order.length; i++)
        if (hero.party(i).npcKind) return yes(hero.party(i).stat("hp") > 0 === (v === 1));
      return yes(!!c.companion === (v === 1));
    }
    case 87:
      return yes((required(hero.questState[0]) === 8) === !!v);
    case 88:
      return v < 73 ? mask(hero.flags, v + 0x33e) : 0;
    case 89:
      return yes(v >= 73 || !hero.flags.has(v + 0x33e));
    case 90:
      return yes(required(c.month) === v && c.day === x);
    case 94:
      return yes(required(c.zoneFloor) === v);
    case 95:
      return yes(required(c.zoneType) === signed(v));
    case 97:
      return 0;
    case 98:
      return yes(required(c.zoneLevel) <= v);
    case 99:
      return yes(required(c.zoneLevel) >= v);
    case 500: {
      const i = required(c.traits).indexOf(v);
      return yes(v !== 0 && i >= 0 && x === Number(!c.inactive?.[i]));
    }
    case 501:
      return yes(required(c.timeOfDay) === v);
    case 502: {
      const signal = required(c.zoneSignal);
      c.zoneSignal = 0;
      return signal;
    }
    case 503:
      return v ? mask(hero.flags, 0x798) : yes(!hero.flags.has(0x798));
    case 504:
      return yes(required(c.month) === required(c.birthdayMonth) && c.day === c.birthdayDay);
    case 505:
      return required(c.realm) & 1;
    case 506:
      return hero.quest(v).unlocked ? 8 << ((v & 1) * 4) : 0;
    case 507:
      return yes(required(c.zoneEntry) === v);
    default:
      throw Error(`Unsupported condition ${k}`);
  }
}
