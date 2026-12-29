import type { MenuFact } from "@dqix/wire/facts";
import { type Member, type Menu, type MenuRefusal, type Source, slots, tactics } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import { fieldActions, prepareUse } from "@dqix/world/field";
import { count } from "@dqix/world/grotto/maps";
import { type Hero, Member as SavedMember } from "@dqix/world/hero";
import { type Item, restrictions, storage } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import type { Seat } from "@dqix/world/room";
import { capacity, sale, wearChoice } from "@dqix/world/shop";
import { baseStats, preview } from "@dqix/world/stats";
import { slots as indices } from "../appearance.ts";
import { menuChanges } from "../menu-offer.ts";
import { look, vitals } from "./field.ts";
import type { World } from "./load.ts";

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

export function menu(world: World, h: Hero, seat: Seat): Menu {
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
  const living = party.filter((m) => m.hp > 0).map((m) => m.id),
    fallen = party.filter((m) => !m.hp).map((m) => m.id);
  function options(
    request: { kind: "use"; from: Source } | { kind: "cast"; member: number; action: number },
  ) {
    const prepared = prepareUse(
      h,
      actions,
      request,
      request.kind === "use" ? [2, 7, 18, 26, 29, 79, 80] : [2, 7, 18, 43, 87],
    );
    const a =
      request.kind === "use" ? actions.items.get(request.from.item) : actions.actions.get(request.action);
    const scope: Member["actions"][number]["scope"] =
      !a || prepared === "native"
        ? "native"
        : a.party
          ? "party"
          : a.effect === 18
            ? "fallen"
            : a.id === 0xa2 || a.id === 0xa4
              ? "self"
              : "living";
    const targets =
      scope === "self" && request.kind === "cast"
        ? [request.member]
        : scope === "living"
          ? living
          : scope === "fallen"
            ? fallen
            : [];
    const disabled: MenuRefusal | null =
      typeof prepared === "string" ? prepared : scope !== "party" && !targets.length ? "target" : null;
    return { scope, targets, disabled };
  }
  function entry(from: Source) {
    const item = from.item,
      flags = items.get(item)?.flags ?? 0,
      discard = (flags >>> 14) & 3;
    const a = actions.items.get(item);
    const { targets, disabled } = options({ kind: "use", from });
    return {
      item,
      places: [],
      drops: [],
      discardable: !!discard,
      confirmTwice: discard === 2,
      use: a ? { party: a.party, targets, disabled } : null,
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
      if (!s.tree || !m.skills.has(s.id)) continue;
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
            cost: a.cost,
            ability: a.ability,
            ...options({ kind: "cast", member: v.id, action: id }),
          };
        })
      : [];
    const total = {
      ...preview(m, rules, undefined, !shop),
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
      colour: m.colour,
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
          vocations: def?.gear?.vocations ?? 0,
          cursed: !!((def?.flags ?? 0) & (1 << 18)),
        };
      }),
      tactic: v.hero ? null : (tactics.find((t) => t === m.tactic) ?? null),
      row: m.backRow ? "back" : "front",
    };
  });
  const owners = members.filter((m) => m.selectable);
  function choices(item: Item, merchant: boolean) {
    return owners.map(({ id, equipment }) => {
      const member = h.party(h.order.indexOf(id)),
        current = equipment[item.category];
      const offer = wearChoice(h, items, item, id);
      const reason = merchant
        ? offer.refusal
        : (refusal(restrictions(member, id, item)) ??
          (current?.cursed ? "cursed" : current?.item === item.id ? "unchanged" : null));
      return {
        member: id,
        refusal: reason,
        preview: reason ? null : preview(member, rules, item, !merchant),
        award: offer.award,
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
          vocations: item.gear?.vocations ?? 0,
          discard: (item.flags >>> 14) & 3,
          cursed: !!(item.flags & (1 << 18)),
          choices: choices(item, false),
        };
      }),
    };
  });
  const bag = stacks(h.bag).map(({ item, count }) => ({ ...entry({ member: "bag", item }), count }));
  const important = stacks(h.importantBag).map(({ item, count }) => ({ item, count, places: [], drops: [] }));
  const result: Menu = {
    members: shop ? owners : members,
    wardrobe,
    bag,
    important,
    bank: h.bank,
    gold: h.gold,
    medals: 0,
    minutes: Math.floor(h.playTime / 60),
    lastItems: seat.lastItems ?? "everyday",
    tactics: tactics.map((id) => ({ id, gameString: 0x109c + id })),
    maps: !!count(h),
    records: h.flags.has(0x119a),
    skills: h.flags.has(0x119c),
    callToArms: false,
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
        vocations: item.gear?.vocations ?? 0,
        choices: item.gear ? choices(item, true) : [],
      })),
    };
  }
  return result;
}

// Each attachment has its own chain. A receipt and its new offer must reach
// BrowserMenu together so it can compare the old and new inventory.
export class Offers {
  #sequence = 0;
  #menu: Menu | undefined;
  #key = "";
  revision: string | null = null;
  constructor(
    private world: World,
    private language: number,
  ) {}
  update(seat: Seat, hero: Hero, available: boolean, reply?: ActionReply): MenuFact | undefined {
    const scene = seat.trip?.scene;
    const shop = scene?.type === "service" && scene.name === "shop";
    const open = !!seat.menu || shop;
    const key = open ? (shop ? "shop" : "menu") : available ? "ready" : "";
    if (!reply && key === this.#key) return;
    const previous = this.revision;
    this.#key = key;
    const envelope = {
      type: "menuOffer" as const,
      sequence: ++this.#sequence,
      previous,
      ...(reply && { reply }),
    };
    if (!key) {
      this.#menu = undefined;
      this.revision = null;
      return { ...envelope, revision: null };
    }
    const next = menu(this.world, hero, seat);
    const changes = menuChanges(this.#menu, next);
    this.#menu = next;
    this.revision = crypto.randomUUID();
    return {
      ...envelope,
      revision: this.revision,
      open,
      language: this.language,
      changes,
      ...(open && !reply && !shop && { afterInput: 0 }),
    };
  }
}
