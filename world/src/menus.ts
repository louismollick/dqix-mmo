import type { MenuAction, MenuRefusal } from "@dqix/wire/menu";
import type { PartyChoice } from "@dqix/wire/room";
import { companion } from "./field/follow.ts";
import type { Places } from "./field/trip.ts";
import { chooseZoom, usePlace } from "./field/use.ts";
import { fieldOptions, fieldUse, menuAccess, readField } from "./field.ts";
import { treasureBooks } from "./grotto/book.ts";
import { healAll } from "./healing.ts";
import { Hero } from "./hero.ts";
import { inventory, readSort } from "./inventory.ts";
import { partyAction } from "./party.ts";
import { profileEditor } from "./profile.ts";
import { allocate, readVocations } from "./progression.ts";
import type { Seat } from "./room.ts";
import { buy, readShops, sell } from "./shop.ts";
import type { HeroRules } from "./stats.ts";
import { assignTrick, readTricks } from "./tricks.ts";

export function menus(data: Places, rules: HeroRules, language: number, code: WebAssembly.Module) {
  const editProfile = profileEditor(data.rom);
  const maps = treasureBooks(data.rom, code);
  const field = readField(data.rom, rules);
  // A shared room can have players using different item names.
  const orders = new Map<number, ReturnType<typeof readSort>>();
  function order(language: number) {
    let table = orders.get(language);
    if (!table) {
      table = readSort(data.rom, language);
      orders.set(language, table);
    }
    return table;
  }
  const tricks = readTricks(data.rom);
  const trees = readVocations(data.rom);
  const shops = readShops(data.rom, data.items);

  function apply(
    s: Seat,
    a: MenuAction | PartyChoice,
    multi: boolean,
    locale = language,
    tick = 0,
  ): MenuRefusal | undefined {
    if (!s.trip || s.serviceWait || s.pendingMap || s.examine) return "busy";
    const h = Hero.read(s.slot);
    const t = s.trip;
    const service = t.scene.type === "service" ? t.scene : null;
    if (a.kind === "buy" || a.kind === "sell") {
      const shop = service?.name === "shop" && shops.get(service.args[0] ?? -1);
      if (!shop) return "closed";
      const result = (a.kind === "buy" ? buy(h, shop, a) : sell(h, shop, a))[0];
      if (result?.kind === "refused") return result.reason;
    } else if (a.kind === "standBy" || a.kind === "call" || a.kind === "dismiss" || a.kind === "order") {
      if (!(a.kind === "order" && s.menu) && service?.name !== "party") return "closed";
      if (multi && a.kind !== "order") return "anotherSeat";
      const result = partyAction(h, rules, a)[0];
      if (result?.kind === "refused") return result.reason === "order" ? "choice" : result.reason;
      if (t.companions.length !== h.order.length - 1)
        s.trip = { ...t, companions: Array.from(h.order.slice(1), () => companion(t.leader)) };
    } else if (a.kind === "zoom" || a.kind === "nativeSpell" || a.kind === "nativeItem") {
      if (a.kind === "zoom" ? t.pending?.kind !== "zoom" : !s.menu) return "closed";
      if (t.grotto) return "native";
      const copy = structuredClone(t);
      const result = (
        a.kind === "zoom"
          ? chooseZoom(h, field, data, copy, a.id)
          : usePlace(h, field, data, copy, a, t.tick * 17500)
      )[0];
      if (result?.kind === "refused") return result.reason;
      // The completed Zoom marks the host's card (021acdf4).
      if (a.kind === "zoom" && result?.kind === "travel" && !s.home) h.flags.set(0x113d);
      if (copy.pending) delete s.menu;
      s.trip = copy;
    } else {
      if (!s.menu) return "closed";
      if (a.kind === "itemCategory") s.lastItems = a.page;
      else if (a.kind === "nativePage" || a.kind === "nativeColour" || a.kind === "leaveShop")
        return "native";
      else if (a.kind === "mapChoice") {
        if (t.grotto) return "closed";
        if (multi && a.choice !== "keep") return "anotherSeat";
        if (!maps.apply(h, a, locale)) return "choice";
      } else if (a.kind === "setColour") {
        const i = h.order.indexOf(a.member);
        if (i < 0 || h.party(i).npcKind) return "member";
        if (!Number.isInteger(a.colour) || a.colour < 0 || a.colour > 15) return "choice";
        h.party(i).colour = a.colour;
      } else if (a.kind === "setProfile") {
        if (!editProfile(h, a.changes, tick)) return "choice";
      } else if (a.kind === "setVolume") {
        if (![a.music, a.effects].every((n) => Number.isInteger(n) && n >= 1 && n <= 5)) return "choice";
        h.volume = a;
      } else if (a.kind === "assignTrick") {
        if (assignTrick(h, tricks, a.slot, a.trick).kind === "refused") return "choice";
      } else if (a.kind === "allocate") {
        if (!menuAccess(h).skills) return "closed";
        const result = allocate(h, rules, trees, a.member, a.choices)[0];
        if (result?.kind === "refused") return result.reason === "points" ? "skill" : result.reason;
      } else if (a.kind === "healAll" || a.kind === "use" || a.kind === "cast") {
        if (a.kind !== "healAll") {
          const offer = fieldOptions(h, field, a, multi);
          if (offer.disabled) return offer.disabled;
          if (a.target !== "party" && !offer.targets.includes(a.target)) return "target";
        }
        // A refused action must leave the generator untouched as well.
        const random = { ...t.field };
        const result = (a.kind === "healAll" ? healAll(h, field, random) : fieldUse(h, field, random, a))[0];
        if (result?.kind === "refused") return result.reason;
        s.trip = { ...t, field: random };
      } else {
        const sort = a.kind === "sortBag" || a.kind === "sortGear" ? order(locale) : undefined;
        const result = inventory(h, rules, a, sort)[0];
        if (result?.kind === "refused") return result.reason;
      }
    }
    s.slot = h.seal();
  }
  return { shops, apply, mapBook: maps.book };
}
