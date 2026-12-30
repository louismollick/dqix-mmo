import type { Rom } from "@dqix/rom/rom";
import { actionNames, member, strings } from "@dqix/rom/strings";
import type { Combatant } from "@dqix/wire/battle-events";
import type { World } from "./load.ts";

function resources(rom: Rom, language: number) {
  return {
    message: strings(member(rom, "data/prm/actmsg.gp2", [2, 1, 3, 0, 4], language)),
    article: strings(member(rom, "data/prm/article.gp2", [2, 3, 1, 4, 0], language)),
    actions: actionNames(rom, language),
  };
}
const catalogs = new WeakMap<Rom, Map<number, ReturnType<typeof resources>>>();

// Resolve only public names and the amount that appears on screen. Unknown
// script operands must never reach the player as raw formatting commands.
export function battleLines(world: World, language: number, actors: Combatant[]) {
  const { rom } = world.places;
  const languages = catalogs.get(rom) ?? new Map<number, ReturnType<typeof resources>>();
  catalogs.set(rom, languages);
  const data = languages.get(language) ?? resources(rom, language);
  languages.set(language, data);
  const names = new Map(
    actors.map((a) => {
      const flags = a.monster ? world.enemies(language, a.monster, 0).grammar : 0;
      const gender = "look" in a.rig ? a.rig.look.gender : (flags >>> 24) & 3;
      const article = data.article((flags >>> 12) & 63).trim();
      const definite = article ? article + (article.endsWith("<1>") ? "" : " ") + a.name : a.name;
      return [a.id, { gender, definite, name: a.name }] as const;
    }),
  );
  return (key: number, action: number, source: number, target: number | undefined, amount: number) => {
    const actor = names.get(source),
      recipient = target === undefined ? undefined : names.get(target);
    if (!key || !actor) return;
    const value = Math.abs(amount);
    const text = data
      .message(key)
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
