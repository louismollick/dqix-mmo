import { Q } from "@dqix/rom/contact";
import { view } from "@dqix/rom/rom";
import type { MenuFact } from "@dqix/wire/facts";
import {
  type Member,
  type Menu,
  type MenuPages,
  type MenuRefusal,
  type Source,
  slots,
  tactics,
  trickSlots,
  type WorldChart,
} from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import { fieldActions, fieldOptions, menuAccess } from "@dqix/world/field";
import { following } from "@dqix/world/grotto/maps";
import { type Hero, Member as SavedMember } from "@dqix/world/hero";
import { type Item, restrictions, storage } from "@dqix/world/items";
import { profile } from "@dqix/world/profile";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { capacity, sale, wearChoice } from "@dqix/world/shop";
import { baseStats, preview } from "@dqix/world/stats";
import { availableTricks } from "@dqix/world/tricks";
import { slots as indices } from "../appearance.ts";
import { itemSources } from "../item-sources.ts";
import { menuChanges } from "../menu-offer.ts";
import { look, vitals } from "./field.ts";
import type { World } from "./load.ts";
import { recordBook } from "./records.ts";
import { SkillSelection } from "./skills.ts";

function stacks({ ids, counts }: Hero["bag"]) {
  const rows = [];
  for (const [cell, item] of ids.entries()) {
    const n = counts[cell] ?? 0;
    if (item > 0 && n > 0) rows.push({ cell, item, count: n });
  }
  return rows;
}

function refusal(mask: number): MenuRefusal | null {
  if (mask & 256) return "heroOnly";
  if (mask & 128) return "gender";
  if (mask & 16) return "revocations";
  if (mask & 2) return "vocation";
  if (mask & 1) return "skill";
  return mask ? "choice" : null;
}

export function menu(
  world: World,
  h: Hero,
  seat: Pick<Seat, "trip" | "lastItems">,
  visit: "guest" | "host" | "solo" = "solo",
): Menu {
  const {
    actions,
    trees,
    room: { items },
    battle: { hero: rules },
  } = world;
  const scene = seat.trip?.scene;
  const shop =
    scene?.type === "service" && scene.name === "shop"
      ? world.room.field.desks?.shops.get(scene.args[0] ?? -1)
      : undefined;
  const party = vitals(h);
  const flags = h.flags,
    recipes = view(h.alchemy),
    monsters = view(h.monsters);
  const sources = itemSources(world.places.rom, {
    flag: (id) => flags.has(id),
    chapter: h.story.chapter,
    recipe: (i) => recipes.getUint16(4 + 2 * i, true),
    monster: (i) => monsters.getUint32(4 * i, true),
    zone: world.menu.zone,
    trick: world.menu.trick,
  });
  // Each visible vocation gets an icon. Only permitted vocations light up.
  let visible = 63;
  for (let job = 7; job <= 12; job++) if (flags.has(0x113f + job)) visible |= 1 << (job - 1);
  function vocationIcons(item: Item | undefined) {
    return item?.gear ? visible | ((item.gear.vocations & visible) << 12) : 0;
  }
  function entry(from: Source) {
    const item = from.item,
      flags = items.get(item)?.flags ?? 0,
      discard = (flags >>> 14) & 3;
    const { scope, targets, disabled } = fieldOptions(h, actions, { kind: "use", from }, visit !== "solo");
    return {
      item,
      ...sources(item),
      discardable: !!discard,
      confirmTwice: discard === 2,
      use: scope === "native" ? null : { party: scope === "party", targets, disabled },
    };
  }
  const members = party.map((v, i): Member => {
    const m = h.party(i),
      { worn: _, ...appearance } = look(m);
    const selectable = !m.npcKind;
    const held = Array.from(h.held(i)).flatMap((item, index) =>
      item > 0 ? [{ index, ...entry({ member: v.id, index, item }) }] : [],
    );
    const abilities: Member["abilities"] = [],
      traits: Member["traits"] = [];
    for (const s of rules.skills) {
      if (!s.tree) continue;
      const manual = world.menu.manuals.get(s.id);
      if (manual !== undefined ? !held.some((e) => e.item === manual) : !m.skills.has(s.id)) continue;
      if (!s.action && (m.skillPoints[s.tree] ?? 0) < s.points) continue;
      const group = s.action ? abilities : traits;
      group[s.tree] ??= [];
      required(group[s.tree] ?? undefined).push(s.id);
    }
    const vocations = [
      v.vocation,
      ...[1, 2, 3, 4, 5, 6, 7, 9, 8, 12, 10, 11].filter(
        (id) => id !== v.vocation && m.takenVocations.has(id),
      ),
    ].map((id) => {
      const level = m.levels[id] ?? 0;
      const spells = rules.spells.filter((s) => s.job === id && s.level && s.level <= level).map((s) => s.id);
      const skills = Array.from(trees[id] ?? [])
        .filter(Boolean)
        .map((id) => ({ id, points: m.skillPoints[id] ?? 0 }));
      let stats = null;
      if (id !== v.vocation && level > 0 && level <= 99) {
        const copy = new SavedMember(Uint8Array.from(m.record));
        copy.vocation = id;
        const {
          strength,
          agility,
          resilience,
          deftness,
          charm,
          magicalMending,
          magicalMight,
          maxHp: hp,
          maxMp: mp,
        } = baseStats(copy, rules);
        stats = { strength, agility, resilience, deftness, charm, magicalMending, magicalMight, hp, mp };
      }
      return {
        id,
        level,
        experience: m.xp[id] ?? 0,
        revocations: m.revocations[id] ?? 0,
        spells,
        skills,
        stats,
      };
    });
    const moves = selectable
      ? Array.from(fieldActions(m, actions), (id) => {
          const a = required(actions.actions.get(id));
          return {
            id,
            ability: a.ability,
            ...fieldOptions(h, actions, { kind: "cast", member: v.id, action: id }, visit !== "solo"),
          };
        })
      : [];
    const total = {
      ...preview(m, rules, undefined, !shop),
      // Story companions have fixed attributes outside the vocation curve.
      ...(m.npcKind && {
        deftness: m.stat("deftness"),
        agility: m.stat("agility"),
        magicalMending: m.stat("magicalMending"),
        magicalMight: m.stat("magicalMight"),
        mp: v.mpMax,
      }),
      strength: m.stat("strength"),
      resilience: m.stat("resilience"),
      charm: m.stat("charm"),
      attack: m.stat("attack"),
      defence: m.stat("defense"),
      hp: v.hpMax,
    };
    return {
      ...v,
      appearance,
      selectable,
      held,
      colour: world.menu.colour(m.colour),
      total,
      female: !!m.sex,
      style: m.stat("style"),
      vocations,
      abilities,
      traits,
      actions: moves,
      equipment: slots.map((slot) => {
        const item = m.equipment[indices[slot]] ?? -1,
          def = items.get(item);
        return {
          slot,
          item: item < 0 ? null : item,
          vocations: vocationIcons(def),
          cursed: !!((def?.flags ?? 0) & (1 << 18)),
        };
      }),
      tactic: v.hero ? null : (tactics.find((t) => t === m.tactic) ?? null),
      row: m.backRow ? "back" : "front",
    };
  });
  const owners = members.filter((m) => m.selectable);
  function choices(item: Item) {
    return owners.map(({ id, equipment }) => {
      const member = h.party(h.order.indexOf(id)),
        current = equipment[item.category];
      const reason =
        refusal(restrictions(member, id, item)) ??
        (current?.cursed ? "cursed" : current?.item === item.id ? "unchanged" : null);
      return {
        member: id,
        refusal: reason,
        preview: reason ? null : preview(member, rules, item, !shop),
      };
    });
  }
  const wardrobe = slots.map((slot, i) => {
    const store = storage(h, required(rules.wardrobe[i]));
    return {
      slot,
      capacity: store.ids.length,
      stacks: stacks(store).map((s) => {
        const item = required(items.get(s.item));
        return {
          ...s,
          vocations: vocationIcons(item),
          discard: (item.flags >>> 14) & 3,
          cursed: !!(item.flags & (1 << 18)),
          choices: choices(item),
        };
      }),
    };
  });
  const bag = stacks(h.bag).map(({ item, count }) => ({ ...entry({ member: "bag", item }), count }));
  const important = stacks(h.importantBag).map(({ item, count }) => ({ item, count, ...sources(item) }));
  const result: Menu = {
    members: shop ? owners : members,
    wardrobe,
    bag,
    important,
    bank: h.bank,
    gold: h.gold,
    minutes: Math.floor(h.playTime / 60),
    lastItems: seat.lastItems ?? "everyday",
    tactics: tactics.map((id) => ({ id, gameString: 0x109c + id })),
    ...menuAccess(h, visit),
  };
  if (shop) {
    const sales: NonNullable<Menu["shop"]>["sales"] = {};
    for (const { item } of [...bag, ...owners.flatMap((m) => m.held), ...wardrobe.flatMap((g) => g.stacks)]) {
      const offer = sale(required(items.get(item)));
      if (offer) sales[item] = offer;
    }
    result.shop = {
      id: shop.id,
      script: shop.script,
      sales,
      stock: Array.from(shop.stock.values(), ({ item, price }) => ({
        item: item.id,
        price,
        capacity: capacity(h, item),
        slot: slots[item.category] ?? null,
        vocations: vocationIcons(item),
        choices: item.gear
          ? owners.map(({ id }) => {
              const offer = wearChoice(h, items, item, id);
              return {
                member: id,
                ...offer,
                preview: offer.refusal ? null : preview(h.party(h.order.indexOf(id)), rules, item, false),
              };
            })
          : [],
      })),
    };
  }
  return result;
}

function chart(world: World, h: Hero, seat: Seat, language: number): WorldChart {
  const { leader, place } = required(seat.trip ?? undefined);
  const { origins, types } = world.places.list;
  const origin = origins.get(place.id);
  const position = (x: number, z: number, r: number) => ({
    x: Math.max(r, Math.min(256 - r, Math.round(128 + x / Q))),
    y: Math.max(r, Math.min(192 - r, Math.round(96 + z / Q))),
  });
  const point =
    place.id === 10000 || place.id === 10100
      ? position(leader.x, leader.z, 5)
      : origin && types.get(place.id) === 0
        ? position((leader.x + origin.x) / 6, (leader.z + origin.z) / 6, 5)
        : origin?.x && origin.z
          ? position(origin.x, origin.z, 5)
          : undefined;
  const ship = h.ship.point;
  const members = vitals(h),
    hero = required(members.find((m) => m.id === 0));
  const flags = h.flags;
  return {
    story: {
      language,
      chapter: seat.home ? 1000 : h.story.progress,
      count: world.storyFlags.filter((f) => f >= 0 && flags.has(f)).length,
      female: !!h.party(h.order.indexOf(0)).sex,
      hero: hero.name,
      leader: required(members[0]).name,
    },
    visited: Array.from({ length: 99 }, (_, i) => i + 1).filter((id) => flags.has(0xa96 + id)),
    ...(point && { leader: point }),
    ...(place.id !== 10000 && flags.has(43) && { ship: position(ship.x, ship.z, 7) }),
  };
}

function pages(world: World, h: Hero, language: number, includeMaps: boolean, first: boolean): MenuPages {
  const allocations = Array.from(h.order).flatMap((member, i) => {
    const m = h.party(i);
    if (m.npcKind || !menuAccess(h).skills) return [];
    const { allocation } = new SkillSelection(world, m, member, language);
    // In the field this flag marks a tree completed by the pending spend.
    for (const s of allocation.skills) s.maxed = false;
    return [{ member, allocation, icons: allocation.skills.map((s) => world.skillIcons.indexOf(s.id)) }];
  });
  const own = profile(h);
  const maps = includeMaps && world.room.field.desks?.mapBook(h, language);
  const available = availableTricks(h, world.trickOrder);
  return {
    allocations,
    ...(own && { profile: own }),
    ...(maps && { maps }),
    ...(menuAccess(h).records &&
      h.order.includes(0) && { records: recordBook(h, language, first ? world : undefined) }),
    tricks: trickSlots.map((i) => Math.max(0, h.tricks[i] ?? 0)),
    available: world.trickOrder.map((_, i) => {
      const id = required(world.trickOrder[(i + 1) % 32]);
      return available.includes(id) ? id : -1;
    }),
    ...h.volume,
  };
}

// Each attachment has its own chain. A receipt and its new offer must reach
// BrowserMenu together so it can compare the old and new inventory.
export class Offers {
  #sequence = 0;
  #menu: Menu | undefined;
  #maps: Uint8Array | undefined;
  #key = "";
  #choice: number | undefined;
  #room: string | undefined;
  revision: string | null = null;
  constructor(
    private world: World,
    private language: number,
  ) {}
  update(
    seat: Seat,
    hero: Hero,
    available: boolean,
    visit: "guest" | "host" | "solo",
    room: string,
    reply?: ActionReply,
  ): MenuFact | undefined {
    const scene = seat.trip?.scene;
    const shop = scene?.type === "service" && scene.name === "shop";
    const open = !!seat.menu || shop;
    const key = open ? (shop ? "shop" : "menu") : available ? "ready" : "";
    if (!reply && key === this.#key && (!key || (room === this.#room && seat.choice === this.#choice)))
      return;
    this.#room = room;
    const first = this.#key !== "menu";
    this.#choice = seat.choice;
    const previous = this.revision;
    this.#key = key;
    const envelope = {
      type: "menuOffer" as const,
      sequence: ++this.#sequence,
      previous,
      ...(reply && { reply }),
    };
    // A book has up to 99 localized names. Only rebuild and send it on
    // opening the bag or after a change to the saved maps.
    const book = open && !shop && hero.treasureMaps[0] ? hero.treasureMaps : undefined;
    const includeMaps = !!book && (!this.#maps || !Bun.deepEquals(this.#maps, book));
    this.#maps = book;
    if (!key) {
      this.#menu = undefined;
      this.revision = null;
      return { ...envelope, revision: null };
    }
    const next = menu(this.world, hero, seat, visit);
    // On an outdoor map Y belongs to the tracked treasure until it is put away.
    const canRead =
      !shop &&
      !!seat.trip &&
      hero.order.includes(0) &&
      (visit === "guest" || this.world.places.list.types.get(seat.map) !== 0 || following(hero) < 0);
    const changes = menuChanges(this.#menu, next);
    this.#menu = next;
    this.revision = crypto.randomUUID();
    return {
      ...envelope,
      revision: this.revision,
      open,
      language: this.language,
      changes,
      ...(canRead && !open && { canRead: true as const }),
      ...(open &&
        !shop && {
          pages: {
            ...pages(this.world, hero, this.language, includeMaps, first),
            ...(canRead && { chart: chart(this.world, hero, seat, this.language) }),
          },
        }),
      ...(open && !reply && !shop && { afterInput: 0 }),
    };
  }
}
