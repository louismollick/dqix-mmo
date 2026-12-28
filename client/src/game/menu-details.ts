import type { Member, Menu, Slot } from "@dqix/wire/menu";
import { type Panel, tint } from "../render/panel.ts";
import type { MenuData } from "./menu-data.ts";

export const slots: Slot[] = ["weapon", "shield", "head", "torso", "arms", "legs", "feet", "accessory"];
export function vitals(m: Member, d: MenuData, p: Panel) {
  p.window(8, 96, 128, 88);
  p.text(32, 101, m.name, 40);
  p.vocation(m.vocation, 71, 99);
  p.text(92, 101, `${d.equip(600)} ${m.level}`);
  p.rect(10, 113, 124, 1, 0x3e3e3e);
  [`${m.hp}/${m.hpMax}`, `${m.mp}/${m.mpMax}`, m.total.attack, m.total.defence, m.total.agility].forEach(
    (n, i) => {
      p.text(18, 118 + i * 12, d.text(4350 + i), 50);
      p.number(119, 118 + i * 12, n);
    },
  );
}
const skillOrder = [
  1, 2, 3, 4, 6, 5, 7, 8, 9, 10, 12, 11, 13, 14, 15, 16, 17, 18, 19, 20, 21, 23, 22, 26, 24, 25,
];
const vocationOrder = [1, 2, 3, 4, 5, 6, 7, 9, 8, 12, 10, 11];

function groups(lists: Member["abilities"]) {
  return skillOrder.flatMap((skill) => {
    const entries = lists[skill];
    return entries?.length ? [{ entries, skill }] : [];
  });
}
export function pageCount(m: Member, category: number) {
  if (category < 2) return Math.max(1, m.vocations.length);
  if (category === 4) return 1;
  return Math.max(1, Math.ceil(groups(category === 2 ? m.abilities : m.traits).length / 2));
}
export function attributes(
  menu: Menu,
  members: Member[],
  m: Member | undefined,
  d: MenuData,
  p: Panel,
  other: Panel,
  portrait: () => void,
  category: number,
  display: number,
) {
  p.clear(false, 0x080808);
  other.clear(false, 0x080808);
  if (m) {
    p.background("data/ani/bg_st.pac", 0);
    p.rect(0, 170, 124, 22, tint(m.colour));
    portrait();
    p.rect(124, 12, 132, 180, tint(m.colour));
    other.rect(0, 176, 256, 16, tint(m.colour));
    p.window(128, 16, 124, 172, 0x0b0b0b);
    slots.forEach((slot, i) => {
      const item = m.equipment.find((piece) => piece.slot === slot)?.item ?? null;
      if (item !== null) p.icon(d.icon(item), 143, 33 + i * 20, 0.5);
      p.text(156, 28 + i * 20, d.item(item), 94);
    });
    const label = d.attribute;
    other.window(0, 0, 256, 176);
    const count = pageCount(m, category);
    const job = m.vocations[display] ?? m.vocations[0];
    if (!job) return;
    const dim = category < 2 && job.id !== m.vocation;
    const hint = (tile: number, x: number, w = 32) =>
      other.obj("data/menu/obj_sta.gp2", d.equipmentBackground, tile, 0, x, 176, w, 16);
    hint(0, 0);
    hint(8, 32, 16);
    hint(12, 120);
    hint(20, 152);
    hint(28, 184);
    hint(36, 40);
    hint(44, 72);
    hint(52, 104);
    hint(60, 200, 16);
    hint(64, 216, 8);
    hint(66, 240, 16);
    hint(70, 216);
    if (count > 1) {
      other.pageArrows(5, 250, 167);
      const number = `${display + 1}/${count}`;
      other.text(128 - (other.width(number) >> 1), 162, number);
      other.rect(2, 160, 252, 1, 0x3e3e3e);
    }
    if (category > 0) {
      const title = category === 1 ? `${label(59)} ${label(1)} ${label(4 + job.id)}` : label(58 + category);
      other.text(128 - (other.width(title) >> 1), 4, title);
      other.rect(2, 17, 252, 1, 0x3e3e3e);
      const empty = (id: number) =>
        [label(id), label(483)].forEach((l, i) => {
          other.text(128 - (other.width(l) >> 1), 78 + 14 * i, l);
        });
      if (category === 1) {
        if (!job.spells.length) empty(481);
        job.spells.forEach((id, i) => {
          other.text(12 + 115 * Math.floor(i / 10), 21 + 14 * (i % 10), label(63 + id), 113);
        });
        if (dim) other.dimText();
      } else if (category === 4) {
        const ordered = vocationOrder.flatMap((id) => m.vocations.filter((v) => v.id === id));
        ordered.forEach((v, i) => {
          const x = 27 + 113 * (i % 2),
            y = 21 + 26 * Math.floor(i / 2);
          other.text(x, y, label(4 + v.id) + (v.revocations ? ` +${v.revocations}` : ""), 105);
          other.text(x + 30, y + 12, label(497));
          other.number(x + 60, y + 12, v.level);
        });
      } else {
        const sets = groups(category === 2 ? m.abilities : m.traits);
        if (!sets.length) empty(category === 2 ? 482 : 480);
        other.rect(128, 18, 1, 142, 0x3e3e3e);
        other.rect(2, 33, 252, 1, 0x3e3e3e);
        sets.slice(display * 2, display * 2 + 2).forEach(({ entries, skill }, j) => {
          const x = 9 + 127 * j;
          const title = label(415 + skillOrder.indexOf(skill));
          const active =
            skill > 14 ||
            (skill === 13
              ? m.equipment.some((e) => e.slot === "shield" && e.item !== null)
              : d.weapon(m.equipment.find((e) => e.slot === "weapon")?.item ?? null) === skill);
          const ink = active ? undefined : 0x1d1d1d;
          other.text(x + Math.max(0, (112 - other.width(title)) >> 1), 21, title, 112, ink);
          entries.forEach((id, i) => {
            other.text(x, 41 + i * 17, d.learned(id), 114, ink);
          });
        });
      }
      return;
    }
    other.rect(128, 2, 1, 158, 0x3e3e3e);
    other.rect(2, 64, 126, 1, 0x3e3e3e);
    other.text(24, 8, m.name, 45);
    other.text(70, 8, label(1));
    other.text(78, 8, label(m.female ? 3 : 2), 46);
    other.text(45, 24, label(4 + job.id), 77);
    other.text(45, 39, label(497));
    other.number(118, 39, job.level);
    other.text(24, 51, label(45));
    other.number(118, 51, job.experience);
    if (!job.skills.length) other.text(12, 72, label(17), 108);
    job.skills.forEach((skill, i) => {
      const name = label(17 + skill.id);
      other.text(12 + Math.max(0, 74 - other.width(name)), 72 + 18 * i, name, 74);
      other.text(88, 72 + 18 * i, label(1));
      other.number(118, 72 + 18 * i, skill.points, skill.points === 100 ? 0x0a323e : undefined);
    });
    const t = job.stats ?? m.total;
    [
      t.strength,
      t.agility,
      t.resilience,
      t.deftness,
      t.charm,
      t.magicalMending,
      t.magicalMight,
      t.hp,
      job.stats?.mp ?? m.mpMax,
      job.stats?.strength ?? m.total.attack,
      job.stats?.resilience ?? m.total.defence,
      job.stats?.charm ?? m.style,
    ].forEach((value, i) => {
      other.text(138, 7 + i * 13, label(46 + i), 79);
      other.text(218, 7 + i * 13, label(1));
      other.number(245, 7 + i * 13, value);
    });
    if (dim) other.dimText();
  } else {
    other.background("data/ani/bg_slime3.pac", 0, members[0]?.colour);
    const time = d.summary(0).split(/<X=\d+>/);
    const money = d.summary(1).split(/<XY=\d+,\d+>/);
    const lines = [time[0], money[1], money[2], d.summary(2)];
    const times = time
      .slice(1)
      .join(" ")
      .replace("<val_1>", String(Math.floor(menu.minutes / 60)))
      .replace("<val_2>", String(menu.minutes % 60).padStart(2, "0"));
    const numbers = [times, menu.gold + d.label(35), menu.bank + d.label(35), String(menu.medals)];
    other.window(16, 16, 224, 24);
    other.window(16, 40, 224, 48);
    other.window(16, 88, 224, 24);
    lines.forEach((line, i) => {
      other.text(20, 22 + 24 * i, line?.split("<X=")[0] ?? "", 143);
      other.number(234, 22 + 24 * i, numbers[i] ?? "");
    });
    p.clear();
    members.forEach((member, i) => {
      const x = i * 64;
      p.window(x, 24, 64, 140);
      p.text(x + 7, 27, member.name, 51);
      p.rect(x + 3, 41, 58, 1, 0x3e3e3e);
      for (const [j, value] of [member.hp, member.mp].entries()) {
        p.text(x + 5, 53 + 25 * j, d.text(4350 + j), 16);
        p.number(x + 56, 44 + 25 * j, value);
        p.rect(x + 24, 56 + 25 * j, 32, 1, 0x3e3e3e);
        p.number(x + 56, 57 + 25 * j, j ? member.mpMax : member.hpMax);
      }
      p.text(x + 6, 100, d.attribute(4 + member.vocation), 52);
      p.text(x + 17, 114, `${d.equip(600)} ${member.level}`);
      [member.total.attack, member.total.defence, member.total.agility].forEach((value, j) => {
        p.text(x + 4, 128 + 11 * j, d.text(4352 + j), 33);
        p.number(x + 60, 128 + 11 * j, value);
      });
    });
  }
}
export const gearStats = [
  "attack",
  "defence",
  "mpAbsorption",
  "block",
  "evasion",
  "critical",
  "deftness",
  "agility",
  "magicalMight",
  "magicalMending",
  "hp",
  "mp",
] as const;

export function description(
  p: Panel,
  d: MenuData,
  item: number | null,
  m?: Member,
  choice?: Menu["wardrobe"][number]["stacks"][number]["choices"][number],
  vocations = 0,
  sources?: Pick<Menu["bag"][number], "places" | "drops"> | "shop",
) {
  p.background(m ? "data/ani/bgii21.gp2" : "data/ani/bgii22.gp2", m ? d.gearInfo : d.itemInfo);
  p.window(32, 8, 112, 16, 0x080c10);
  const name = d.item(item);
  // The name window excludes the last advance's trailing pixel.
  p.text(32 + Math.max(0, (113 - p.width(name)) >> 1), 11, name, 112);
  if (item !== null) {
    const { stars, tile } = d.kind(item);
    p.obj("data/ani/oiir.gp2", d.infoSprites, tile, 1, 16, 8, 16, 16);
    for (let i = 0; i < stars; i++)
      p.obj("data/ani/oiir.gp2", d.infoSprites, 144, 2, 203 + 8 * i, 11, 16, 16);
    for (let i = 0; i < 12; i++) {
      const job = vocationOrder[i] ?? 1;
      if (vocations & (1 << (job - 1)))
        p.vocation(job, 196 + (i % 2) * 20, 56 + Math.floor(i / 2) * 20, !!(vocations & (4096 << (job - 1))));
    }
    p.icon(d.icon(item), 39, 63);
    p.wrap(63, 37, 105, 4, d.itemDescription(item), 0x060b10, 14);
  }
  if (!m) {
    if (item !== null) {
      const { buy, sell } = d.prices(item);
      [buy, sell].forEach((price, i) => {
        const value = price ? price + d.label(35) : d.label(36 + i);
        const y = 44 + i * 32;
        if (price) p.number(242, y, value, 0x060b10);
        else p.text(190, y, value, 64, 0x060b10);
      });
    }
    if (sources === "shop") return p.finish();
    p.text(20, 108, d.label(38));
    p.text(20, 152, d.label(39));
    if (sources) {
      const places = sources.places.map(d.place),
        drops = sources.drops.map(d.drop);
      for (let i = 0; i < 3; i++) p.text(120, 108 + 11 * i, places[i] || d.label(31), 100);
      for (let i = 0; i < 2; i++) p.text(120, 152 + 11 * i, drops[i] || d.label(31), 100);
      if (places.length > 3) p.text(223, 131, d.label(30), 18);
      if (drops.length > 2) p.text(223, 162, d.label(30), 18);
    }
  } else if (choice?.refusal && choice.refusal !== "unchanged") p.text(22, 110, d.label(33));
  else {
    let y = 109;
    gearStats.forEach((key, i) => {
      if (sources === "shop" && item !== null) {
        const value = d.bonus(item, i);
        if (value && y <= 150) {
          p.text(22, y, d.label(12 + i), 105);
          p.number(154, y, String(value) + (i >= 2 && i <= 5 ? d.label(26) : ""));
          y += 13;
        }
        return;
      }
      const current = m.total[key];
      const next = choice?.preview?.[key] ?? current;
      const shield = key === "block" && item !== null && d.kind(item).tile === 112 && current;
      if (y > 150 || item === null || (!shield && !d.bonus(item, i) && current === next)) return;
      p.text(22, y, d.label(12 + i), 105);
      const format = (n: number) => (i >= 2 && i <= 5 ? n.toFixed(1) + d.label(26) : String(n));
      if (!choice?.preview) {
        p.text(113, y, d.label(34));
        p.number(167, y, format(current));
      } else {
        p.number(128, y, format(current));
        p.text(131, y, d.label(32));
        const ink = next > current ? 0x003800 : next < current ? 0x00003e : undefined;
        p.text(144, y, format(next), 28, ink);
      }
      y += 13;
    });
  }
  return p.finish();
}
