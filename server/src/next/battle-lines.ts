import type { Module } from "@dqix/rom/program";
import type { Rom } from "@dqix/rom/rom";
import { actionNames, labels, member, string, strings } from "@dqix/rom/strings";
import type { Combatant } from "@dqix/wire/battle-events";
import type { Examination } from "@dqix/wire/room";
import { localized } from "@dqix/world/tables";
import type { World } from "./load.ts";

// The German noun templates carry separate tags for articles and endings.
// Enemies take a definite article and dropped items an indefinite accusative.
export function germanNouns({ bytes, base }: Module) {
  const view = Buffer.from(bytes.buffer, bytes.byteOffset, bytes.length);
  function tagsFor(form: number, indefinite = false) {
    const tags = new Map<string, string>();
    for (let at = 0x020eea50 - base; view.readUInt8(at + 8); at += 12) {
      const tag = string(bytes, view.readUInt32LE(at + 4) - base);
      const article = 0x020eea08 - base + 6 * view.readUInt8(at + form);
      tags.set(`[${tag}`, string(bytes, article));
    }
    for (let i = 0; view.readUInt8(0x020f2d2c - base + 11 * i); i++) {
      const tag = string(bytes, 0x020f2d2c - base + 11 * i);
      const ending =
        0x020ee9d8 - base + 3 * view.readUInt8(0x020eeab0 - base + 8 * i + 2 * form + Number(indefinite));
      tags.set(`[${tag}`, string(bytes, ending));
    }
    return tags;
  }
  const forms = { nominative: tagsFor(0), genitive: tagsFor(1), accusative: tagsFor(3, true) };
  return (noun: string, form: keyof typeof forms = "nominative") =>
    noun.replace(/\[[^\]]+\]/g, (t) => forms[form].get(t) ?? "");
}

function resources(rom: Rom, language: number) {
  return {
    message: strings(member(rom, "data/prm/actmsg.gp2", [2, 1, 3, 0, 4], language)),
    intro: strings(member(rom, "data/bin/strbtl.gp2", [4, 3, 0, 2, 1], language)),
    results: labels(localized(rom, "data/bin/str_bres", language)),
    article: strings(member(rom, "data/prm/article.gp2", [2, 3, 1, 4, 0], language)),
    examination: strings(localized(rom, "data/bin/menu/str_ex2", language, "nat")),
    actions: actionNames(rom, language),
  };
}
const catalogs = new WeakMap<Rom, Map<number, ReturnType<typeof resources>>>();

function catalog(world: World, language: number) {
  const { rom } = world.places;
  const languages = catalogs.get(rom) ?? new Map<number, ReturnType<typeof resources>>();
  catalogs.set(rom, languages);
  const data = languages.get(language) ?? resources(rom, language);
  languages.set(language, data);
  return data;
}

export function introduction(world: World, language: number, actors: Combatant[]) {
  const { intro, article } = catalog(world, language);
  const groups = new Map<number, Combatant[]>();
  for (const actor of actors)
    if (actor.slot >= 192 && actor.alive) {
      const group = groups.get(actor.monster) ?? [];
      group.push(actor);
      groups.set(actor.monster, group);
    }
  const lines = [...groups.values()].map((group) => {
    const first = group[0];
    if (!first) return "";
    const { name, plural, grammar } = world.enemies(language, first.monster, 0);
    const many = group.length > 1;
    const prefix = article(many ? 300 + ((grammar >>> 6) & 63) : 100 + (grammar & 63))
      .replace(/\[indef([mfn])\]/g, (_, gender) => (gender === "f" ? "eine" : "ein"))
      .trim();
    const noun = (many ? plural : name).replace(/\[[a-z]+\]/g, "");
    const label = prefix + (!prefix || prefix.endsWith("<1>") ? "" : " ") + noun;
    return intro(6)
      .replace(/<IF_SING val_1>(.*?)<ELSE_NOT_SING>(.*?)<ENDIF_SING>/g, many ? "$2" : "$1")
      .replace(/<INDEF_ART_(SGL|PLR)_M_NAME>/g, () => label)
      .replace(/<Cap>(.)/g, (_, ch: string) => ch.toUpperCase());
  });
  const body = lines.length && lines.length <= 2 ? lines.join("\x18\xff") : intro(5);
  // Two glyphs per update, including the break and page marker.
  const length = body.replace(/<[^<>]+>|.\xff/g, "#").length;
  return { text: `${body}\x1a\xff\x03\xff\x01\xff`, duration: 90 + 2 * Math.ceil((length + 1) / 2) };
}

// The first result opens a new window. Experience appends to that page.
// Both type two glyphs per update before the next confirmation is accepted.
function resultPage(body: string, append: boolean) {
  const glyphs = body.replace(/<[^<>]+>/g, "#").length;
  return {
    text: `${body}${append ? "\x0a\xff" : ""}\x0a\xff\x01\xff`,
    duration: 2 * Math.ceil((glyphs + 1) / 2) + (append ? 0 : 2),
  };
}

export function victoryLine(world: World, language: number, defeated: { monster: number; count: number }[]) {
  const { results, article } = catalog(world, language);
  const first = defeated[0];
  if (!first || defeated.some((d) => d.monster !== first.monster)) return resultPage(results(50), false);
  const { name, plural, grammar } = world.enemies(language, first.monster, 0);
  const many = defeated.length > 1 || first.count > 1;
  const gender = (grammar >>> 24) & 3;
  const prefix = article((grammar >>> (many ? 18 : 12)) & 63).trim();
  const noun = prefix + (!prefix || prefix.endsWith("<1>") ? "" : " ") + (many ? plural : name);
  const body = results(1)
    .replace(/<IF_TARGET_SING>(.*?)<ELSE_TARGET_PLR>(.*?)<ENDIF_TARGET>/g, many ? "$2" : "$1")
    .replace(
      /<IF_(?:TARGET|M_NAME)_M>(.*?)<IF_(?:TARGET|M_NAME)_F>(.*?)<IF_(?:TARGET|M_NAME)_N>(.*?)<ENDIF_(?:TARGET|M_NAME)_MFN>/g,
      gender === 0 ? "$1" : gender === 1 ? "$2" : "$3",
    )
    .replace(/<DEF_ART_(SGL|PLR)_M_NAME>/g, () => (language === 3 ? world.germanNoun(noun) : noun))
    .replace(/<Cap>(.)/g, (_, ch: string) => ch.toUpperCase());
  return resultPage(body, false);
}

export function experienceLine(world: World, language: number, names: string[]) {
  const body = catalog(world, language)
    .results(names.length > 1 ? 26 : 25)
    .replace("<DEF_ART_TARGET>", () => names[0] ?? "")
    .replace(/<Cap>(.)/g, (_, ch: string) => ch.toUpperCase())
    .replace("<ADD>", "");
  return resultPage(body, true);
}

export function examinationLines(world: World, language: number, result: Examination) {
  const data = catalog(world, language);
  return result.lines.map(({ key, monster, letter, target }) => {
    const { name, grammar } = world.enemies(language, monster, letter);
    const article = data.article(letter && language === 1 ? 0 : (grammar >>> 12) & 63).trim();
    const noun = article ? article + (article.endsWith("<1>") ? "" : " ") + name : name;
    const gender = (grammar >>> 24) & 3;
    return data
      .examination(key)
      .replace(/<IF_SOLO>(.*?)<ELSE_NOT_SOLO>(.*?)<ENDIF_SOLO>/g, result.solo ? "$1" : "$2")
      .replace(
        /<IF_M_NAME_PLRNOUN>(.*?)<ELSE_NOT_PLRNOUN>(.*?)<ENDIF_PLRNOUN>/g,
        grammar & (1 << 26) ? "$1" : "$2",
      )
      .replace(
        /<IF_M_NAME_M>(.*?)<IF_M_NAME_F>(.*?)<IF_M_NAME_N>(.*?)<ENDIF_M_NAME_MFN>/g,
        gender === 0 ? "$1" : gender === 1 ? "$2" : "$3",
      )
      .replace(
        /<IF_VOWEL_FR_M>(.*?)<ELSE_CONSONANT_FR_M>(.*?)<ENDIF_VOWEL_FR_M>/g,
        grammar & (1 << 28) ? "$1" : "$2",
      )
      .replace(
        /<IF_VOWEL_FR_LEADER>(.*?)<ELSE_CONSONANT_FR_LEADER>(.*?)<ENDIF_VOWEL_FR_LEADER>/g,
        /^[aeiouy]/i.test(result.leader) ? "$1" : "$2",
      )
      .replace(/<IF_TARGET_PR>(.*?)<ELSE_TARGET_NOT_PR>.*?<ENDIF_TARGET_PR>/g, "$1")
      .replaceAll("<LEADER>", () => result.leader)
      .replaceAll("<TARGET>", () => target ?? "")
      .replaceAll("<SGL_M_NAME>", () => name)
      .replace(/<DEF_ART_SGL_(GEN_)?M_NAME>/g, (_, genitive: string | undefined) =>
        language === 3 ? world.germanNoun(noun, genitive ? "genitive" : "nominative") : noun,
      )
      .replace(/<Cap>(.)/g, (_, letter: string) => letter.toUpperCase())
      .replace(/<[^<>]+>/g, (t) => (world.font.ids.has(t) ? t : ""));
  });
}

// Resolve only public names and the amount that appears on screen. Unknown
// script operands must never reach the player as raw formatting commands.
export function battleLines(world: World, language: number, actors: Combatant[]) {
  const data = catalog(world, language);
  const names = new Map(
    actors.map((a) => {
      const species = a.monster ? world.enemies(language, a.monster, 0) : undefined;
      const flags = species?.grammar ?? 0;
      const named = !species || (language === 1 && species.name !== a.name);
      const gender = "look" in a.rig ? a.rig.look.gender : (flags >>> 24) & 3;
      const article = named ? "" : data.article((flags >>> 12) & 63).trim();
      const noun = article ? article + (article.endsWith("<1>") ? "" : " ") + a.name : a.name;
      const definite = language === 3 ? world.germanNoun(noun) : noun;
      return [a.id, { gender, definite, name: a.name, named }] as const;
    }),
  );
  return (key: number | null, action: number, source: number, target: number | undefined, amount: number) => {
    const actor = names.get(source),
      recipient = target === undefined ? undefined : names.get(target);
    if (!actor) return;
    if (key === null) {
      // An unsupported template can still identify the actor, move and
      // intended target without exposing internal operands or counters.
      const move = data.actions
        .get(action)
        ?.replace(/<[^<>]+>/g, "")
        .trim();
      const names = [actor.name, move, recipient !== actor && recipient?.name].filter(Boolean);
      return { kind: "message" as const, key, text: `${names.join("  ")}\x01\xff` };
    }
    if (!key) return;
    const value = Math.abs(amount);
    const text = data
      .message(key)
      .replace(/<IF_TARGET_SING>(.*?)<ELSE_TARGET_PLR>(.*?)<ENDIF_TARGET>/g, "$1")
      .replace(
        /<IF_TARGET_PR>(.*?)<ELSE_TARGET_NOT_PR>(.*?)<ENDIF_TARGET_PR>/g,
        recipient?.named ? "$1" : "$2",
      )
      .replace(
        /<IF_TARGET_M>(.*?)<IF_TARGET_F>(.*?)<IF_TARGET_N>(.*?)<ENDIF_TARGET_MFN>/g,
        recipient?.gender === 0 ? "$1" : recipient?.gender === 1 ? "$2" : "$3",
      )
      .replace(/<IF_SING_FR val_1>(.*?)<ELSE_NOT_SING_FR>(.*?)<ENDIF_SING_FR>/g, value <= 1 ? "$1" : "$2")
      .replace(
        /<IF_VOWEL_FR_TARGET>(.*?)<ELSE_CONSONANT_FR_TARGET>(.*?)<ENDIF_VOWEL_FR_TARGET>/g,
        /^[aeiouyh<]/i.test(recipient?.name ?? "") ? "$1" : "$2",
      )
      .replace(/<IF_SING val_1>(.*?)<ELSE_NOT_SING>(.*?)<ENDIF_SING>/g, value === 1 ? "$1" : "$2")
      .replace(
        /<IF_ACTOR_M>(.*?)<IF_ACTOR_F>(.*?)<IF_ACTOR_N>(.*?)<ENDIF_ACTOR_MFN>/g,
        actor.gender === 0 ? "$1" : actor.gender === 1 ? "$2" : "$3",
      )
      .replaceAll("<val_1>", String(value))
      .replaceAll("<DEF_ART_ACTOR>", () => actor.definite)
      .replaceAll("<ACTOR>", () => actor.name)
      .replaceAll("<DEF_ART_TARGET>", () => recipient?.definite ?? "<TARGET>")
      .replaceAll("<TARGET>", () => recipient?.name ?? "<TARGET>")
      .replaceAll("<ACTION>", () => data.actions.get(action) ?? "<ACTION>")
      .replace(/<Cap>(.)/g, (_, letter: string) => letter.toUpperCase());
    if (!text || text.match(/<[^<>]+>/g)?.some((t) => !world.font.ids.has(t))) return;
    return { kind: "message" as const, key, text: `${text}\x01\xff` };
  };
}
