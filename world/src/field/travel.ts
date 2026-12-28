import type { Point } from "@dqix/rom/contact";
import type { Rom } from "@dqix/rom/rom";
import type { Hero } from "../hero.ts";
import { localized } from "../tables.ts";
import { commands } from "./archive.ts";
import type { mapList } from "./map.ts";

export function readTravel(rom: Rom, language = 1) {
  const destinations = [];
  for (const r of commands(localized(rom, "data/map/loola", language))) {
    if (r.op !== 103) continue;
    destinations.push({
      id: r.number(0),
      option: r.number(1),
      name: r.text(2),
      home: r.number(3),
      landing: { map: r.number(4), yaw: r.fixed(5), point: r.point(6) },
      ship: { map: r.number(9), feature: r.number(10), x: r.fixed(11), z: r.fixed(12) },
    });
  }
  const escapes = [];
  for (const r of commands(rom.file("data/map/riremito.bin"))) {
    if (r.op !== 102) continue;
    const exits = [];
    for (let i = 2; i + 4 < r.args.length; i += 5)
      exits.push({ map: r.number(i), yaw: r.fixed(i + 1), point: r.point(i + 2) });
    escapes.push({ group: r.number(0), zone: r.number(1), exits });
  }
  return { destinations, escapes };
}
type Travel = ReturnType<typeof readTravel>;

export function zoomList(hero: Hero, data: Travel) {
  return data.destinations.filter((d) => hero.flags.has(0x200 + d.id)).sort((a, b) => a.id - b.id);
}

export function zoom(hero: Hero, data: Travel, id: number) {
  const dest = zoomList(hero, data).find((d) => d.id === id);
  if (!dest) return null;
  return { landing: dest.landing, ship: hero.flags.has(0x2b) ? dest.ship : null };
}

export function evac(
  hero: Hero,
  data: Travel,
  list: ReturnType<typeof mapList>,
  map: number,
  enteredFrom: number,
  grotto?: { map: number; point: Point },
) {
  if (hero.flags.has(0x113a)) return null;
  if (grotto) return { map: grotto.map, point: { ...grotto.point, z: grotto.point.z + 0x2000 }, yaw: 0 };
  const group = list.groups.get(map);
  let landing = null;
  for (const r of data.escapes) {
    if (r.group !== group || (r.zone && r.zone !== map)) continue;
    // A zone-specific row takes priority over the group, even when it disables escape.
    if (!r.exits.length) {
      if (r.zone === map) landing = null;
      continue;
    }
    landing = r.exits.find((e) => e.map === enteredFrom) ?? r.exits.at(-1) ?? null;
    if (r.zone) break;
  }
  return landing?.map ? landing : null;
}

// Successful field travel from the Realm of the Mighty replaces the chosen
// destination. Keep the return flag until the arrival script consumes it.
export function temple(hero: Pick<Hero, "realm">, reason: "field" | "defeat" = "field") {
  if (!(hero.realm & 1)) return null;
  hero.realm |= reason === "field" ? 2 : 8;
  return { map: 0x10d0, point: { x: -0xf5, y: 0x1199, z: -0x30a3 }, yaw: 0x323d };
}

export function faint(hero: Hero, data: Travel, halveGold: boolean, map = hero.returnMap) {
  const landing = temple(hero, "defeat");
  const revived = [];
  for (const [i, id] of hero.order.entries()) {
    const m = hero.party(i);
    const dead = m.status.has(0);
    if (!dead && !landing) continue;
    m.status.bytes[0] = m.status.has(2) ? 4 : 0;
    if (!m.stat("hp") || (landing && m.stat("hp") < m.stat("maxHp"))) m.setStat("hp", m.stat("maxHp"));
    if (m.stat("mp") < m.stat("maxMp")) m.setStat("mp", m.stat("maxMp"));
    if (dead) revived.push(id);
  }
  const before = hero.gold;
  if (halveGold) hero.gold = before >>> 1;
  const { chapter, step, subStep } = hero.story;
  if (chapter === 16 && step === 2 && subStep === 1) hero.flags.set(0x113a, false);
  // Return travel searches the entire table, including hidden Zoom destinations.
  const home = map === 0x16a9 || map === 0x119a ? 0x708 : map;
  const ship = hero.flags.has(0x2b) ? (data.destinations.find((d) => d.home === home)?.ship ?? null) : null;
  const starflight = map === 0x119a;
  hero.returnRides(ship, starflight);
  return { map: landing?.map ?? map, landing, revived, lost: before - hero.gold, ship, starflight };
}
