import { type Rom, view } from "@dqix/rom/rom";
import { labels, member, string, strings } from "@dqix/rom/strings";
import type { DeliveredDrop } from "@dqix/world/battle/rewards";
import { type Fight, participants } from "@dqix/world/fights";
import { Hero, readName } from "@dqix/world/hero";
import { required } from "@dqix/world/records";
import type { Room } from "@dqix/world/room";
import { localized } from "@dqix/world/tables";
import type { World } from "./load.ts";

function results(rom: Rom, language: number) {
  const text = labels(localized(rom, "data/bin/str_bres", language));
  const articles = strings(member(rom, "data/prm/article.gp2", [2, 3, 1, 4, 0], language));
  const nouns = member(rom, "data/prm/itemname.gp2", [1, 0, 3, 2, 4], language);
  const items = view(nouns);
  const pool = 4 + 16 * (items.getUint16(0, true) & 4095);
  const byId = new Map<number, number>();
  for (let at = 4; at < pool; at += 16) byId.set(items.getUint16(at + 12, true), at);
  const article = (id: number, name: string) => {
    const prefix = articles(id).trim();
    return prefix + (!prefix || prefix.endsWith("<1>") ? "" : " ") + name;
  };
  return {
    text,
    article,
    item(id: number) {
      const at = required(byId.get(id));
      const flags = items.getUint32(at + 8, true);
      const name = string(nouns, pool + items.getUint32(at, true));
      return { flags, noun: article(100 + (flags & 63), name) };
    },
  };
}

const catalogs = new WeakMap<Rom, Map<number, ReturnType<typeof results>>>();

export function rewardMessages(world: World, language: number, room: Room, fight: Fight, seat: number) {
  const { rom } = world.places;
  const languages = catalogs.get(rom) ?? new Map<number, ReturnType<typeof results>>();
  catalogs.set(rom, languages);
  const data = languages.get(language) ?? results(rom, language);
  languages.set(language, data);
  const party = participants(room, fight).map((s) => Hero.read(s.slot));
  const hero = required(party[seat]);
  const leader = readName(hero.party(0).nameGlyphs) ?? "";
  const { members } = fight.battle.party;
  const { actors } = fight.battle.round;
  const living = members.find((m, i) => m.seat === seat && !m.npc && actors[i]?.hp);
  const localName = (id: number) => readName(hero.party(hero.order.indexOf(id)).nameGlyphs) ?? "";
  function name(id: number) {
    const actor = required(members.find((m) => m.id === id));
    const h = required(party[actor.seat]);
    const person = h.party(h.order.indexOf(actor.seat || !fight.battle.party.local.includes(0) ? 0 : id));
    return readName(person.nameGlyphs) ?? "";
  }
  function page(value: string) {
    const text = value.replace(/<Cap>(.)/g, (_, c: string) => c.toUpperCase());
    return { kind: "message" as const, key: null, text: `${text}\x01\xff` };
  }
  return {
    gold(gold: number) {
      return page(
        data
          .text(16)
          .replace(
            /<IF_SOLO>(.*?)<ELSE_NOT_SOLO>(.*?)<ENDIF_SOLO>/g,
            members.filter((m) => m.seat === seat).length === 1 ? "$1" : "$2",
          )
          .replaceAll("<LEADER>", () => leader)
          .replace(
            /<IF_SING(?:_FR)? val_1>(.*?)<ELSE_NOT_SING(?:_FR)?>(.*?)<ENDIF_SING(?:_FR)?>/g,
            gold === 1 ? "$1" : "$2",
          )
          .replaceAll("<val_1>", String(gold)),
      );
    },
    item(drop: DeliveredDrop) {
      const { flags, noun } = data.item(drop.item);
      const gender = (flags >>> 24) & 3;
      const enemy = world.enemies(language, drop.monster, 0);
      const definite = data.article((enemy.grammar >>> 12) & 63, enemy.name);
      const target =
        drop.recipient === "bag" ? (living ? name(living.id) : leader) : localName(drop.recipient);
      const body =
        drop.thief === null ? data.text(17) + data.text(drop.recipient === "bag" ? 19 : 18) : data.text(37);
      return body
        .replace(
          /<IF_I_NAME_PLRNOUN>(.*?)<ELSE_NOT_PLRNOUN>(.*?)<ENDIF_PLRNOUN>/g,
          flags & (1 << 26) ? "$1" : "$2",
        )
        .replace(
          /<IF_I_NAME_M>(.*?)<IF_I_NAME_F>(.*?)<IF_I_NAME_N>(.*?)<ENDIF_I_NAME_MFN>/g,
          gender === 0 ? "$1" : gender === 1 ? "$2" : "$3",
        )
        .replaceAll("<DEF_ART_SGL_M_NAME>", () => (language === 3 ? world.germanNoun(definite) : definite))
        .replace(/<INDEF_ART_SGL_(?:ACC_)?I_NAME>/g, () =>
          language === 3 ? world.germanNoun(noun, "accusative") : noun,
        )
        .replaceAll("<DEF_ART_TARGET>", () => target)
        .replaceAll("<DEF_ART_ACTOR>", () => (drop.thief === null ? leader : name(drop.thief)))
        .split("<PAGE>")
        .map(page);
    },
  };
}
