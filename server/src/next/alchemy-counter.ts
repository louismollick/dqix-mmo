import { itemWords } from "@dqix/rom/item-words";
import { labels, strings } from "@dqix/rom/strings";
import { localized } from "@dqix/rom/tables";
import {
  matchRecipe,
  type Pot,
  type Recipe,
  recipeChance,
  recipeOffer,
  recipeState,
} from "@dqix/world/alchemy";
import type { Hero } from "@dqix/world/hero";
import { itemCount } from "@dqix/world/items";
import { required } from "@dqix/world/records";
import type { Next, Receipt, Window } from "./counter.ts";
import type { World } from "./load.ts";

type Mix = NonNullable<Pot["pending"]>;
type Parts = Recipe["ingredients"];

export function alchemyCounter(
  world: World,
  h: Hero,
  language: number,
  mix: Mix | undefined,
  receipt: Receipt | undefined,
): Window {
  const { rom, items } = world.places;
  const recipes = required(world.room.field.desks).recipes;
  const label = labels(localized(rom, "data/bin/menu/bm_rrb", language));
  const line = strings(localized(rom, "data/bin/menu/str_ren", language, "nat"));
  const { shopNoun } = itemWords(rom, language);
  const name = (item: number) => shopNoun(item, false, undefined, "").word;
  const row = (id: string, label: string, next: Next) => ({ id, label, next });
  const sex = h.party(h.order.indexOf(0)).sex;
  const leave = { kind: "close" } as const;
  const back = row("back", label(3), home);
  function confirm(text: string, yes: Next, no: Next): Window {
    return { text, options: [row("yes", label(14), yes), row("no", label(15), no)], cancel: no };
  }
  function result(id: number, item: number, count: number) {
    const gender = shopNoun(item, false, undefined, "").gender;
    return line(id)
      .replace(
        /<IF_SING(_FR)? val_1>(.*?)<ELSE_NOT_SING(?:_FR)?>(.*?)<ENDIF_SING(?:_FR)?>/gs,
        count === 1 ? "$2" : "$3",
      )
      .replace(
        /<IF_I_NAME_M>(.*?)<IF_I_NAME_F>(.*?)<IF_I_NAME_N>(.*?)<ENDIF_I_NAME_MFN>/gs,
        gender === 0 ? "$1" : gender === 1 ? "$2" : "$3",
      )
      .replace(
        /<(?:(INDEF|DEF)_ART_)?(SGL|PLR)_(?:(ACC|NOM|DAT)_)?I_NAME>/g,
        (_, article, number, form) =>
          shopNoun(item, number === "PLR", article === "DEF" ? "def" : article ? "indef" : undefined, form)
            .word,
      )
      .replaceAll("<val_1>", String(count))
      .replaceAll("<ACTOR>", "<HERO>");
  }
  function list(text: string, options: ReturnType<typeof row>[], cancel: () => Window, start = 0): Window {
    const page = options.slice(start, start + 4);
    if (start) page.push(row("previous", "<l_arrow>", () => list(text, options, cancel, start - 4)));
    if (start + 4 < options.length)
      page.push(row("next", "<r_arrow>", () => list(text, options, cancel, start + 4)));
    if (!page.length) return { text: line(2), advance: cancel };
    if (page.length === 1) page.push(row("back", label(3), cancel));
    return { text, options: page, cancel };
  }
  function quantity(
    text: string,
    limit: number,
    accept: (count: number) => Next,
    cancel: () => Window,
    count = 1,
  ): Window {
    const update = (n: number) => () => quantity(text, limit, accept, cancel, n);
    const options = [row("confirm", String(count), accept(count))];
    if (count < limit) options.push(row("increase", "+", update(count + 1)));
    if (count > 1) options.push(row("decrease", "-", update(count - 1)));
    options.push(row("back", label(3), cancel));
    return { text, options, cancel };
  }
  const available = (id: number) => itemCount(h, required(items.get(id)), true);
  const describe = (parts: Parts) => parts.map(({ item, count }) => `${name(item)}  x ${count}`).join("\n");
  function book(): Window {
    const rows = [...recipes.values()].flatMap((r) => {
      if (r.base > 0 || !recipeState(h, r.id).known) return [];
      return [
        row(`recipe-${r.id}`, name(r.result), () => {
          const offer = required(recipeOffer(h, items, r) ?? undefined);
          const description = `${describe(r.ingredients)}<PAGE>`;
          if (!offer.limit) return { text: description + line(2), advance: book };
          const batch = (count: number) => ({ kind: "recipe", recipe: r.id, count }) as const;
          return confirm(
            description + line(3),
            offer.limit === 1
              ? batch(1)
              : () =>
                  quantity(
                    line(6),
                    offer.limit,
                    (count) => () => confirm(result(7, r.result, count), batch(count), book),
                    book,
                  ),
            book,
          );
        }),
      ];
    });
    return list(label(1), rows, home);
  }
  function manual(parts: Parts): Window {
    const options = [];
    const undo = () => manual(parts.slice(0, -1));
    if (parts.length)
      options.push(
        row("mix", label(7), () => {
          if (!matchRecipe(recipes, parts)) return { text: line(11), advance: undo };
          return confirm(line(9), { kind: "manual", ingredients: parts }, () => manual(parts));
        }),
      );
    if (parts.length < 3)
      options.push(
        row("add", label(9), () => {
          const again = () => manual(parts);
          // Consumable materials precede the wardrobe, which can run to hundreds of pieces.
          const inventory = [...items.values()].sort(
            (a, b) => Number(b.category === 8) - Number(a.category === 8),
          );
          const rows = inventory.flatMap((item) => {
            if (!item.gear && item.category !== 8) return [];
            const n =
              available(item.id) - parts.reduce((sum, p) => sum + (p.item === item.id ? p.count : 0), 0);
            if (n < 1) return [];
            return [
              row(`item-${item.id}`, `${name(item.id)} x ${n}`, () =>
                quantity(
                  name(item.id),
                  Math.min(9, n),
                  (count) => () => manual([...parts, { item: item.id, count }]),
                  again,
                ),
              ),
            ];
          });
          return list(label(9), rows, again);
        }),
      );
    if (parts.length) options.push(row("undo", "<l_arrow>", undo));
    options.push(back);
    return { text: parts.length ? describe(parts) : line(36), options, cancel: parts.length ? undo : home };
  }
  function home(): Window {
    return {
      text: line(0),
      options: [
        row("book", label(1), book),
        row("manual", label(2), () => manual([])),
        row("leave", label(3), leave),
      ],
      cancel: leave,
    };
  }
  if (mix) {
    if (mix.phase !== "confirm") return { text: mix.phase === "mix" ? label(0) : line(26) };
    // A rare result has rolled but stays hidden until its mandatory save.
    const base = required(recipes.get(mix.recipe));
    const chance = recipeChance(h, required(recipes.get(base.variant)));
    const warning =
      chance === 100
        ? [13, 14 + sex, 22 + sex, 24]
        : [13, 14 + sex, chance >= 10 ? 18 : chance >= 3 ? 17 : 16, 19, 20, 21];
    return confirm(
      warning.map((id) => line(id).replaceAll("<val_2>", String(chance))).join("<PAGE>"),
      { kind: "confirmMix" },
      { kind: "cancelMix" },
    );
  }
  if (receipt?.kind === "mixed") {
    const { recipe, result: id, count, phase } = receipt.mix,
      item = required(recipes.get(id)).result;
    const extra = phase === "mix" ? [] : id === recipe ? [31, 32] : [27 + sex, 29 + sex];
    return { text: [12, 56, ...extra].map((n) => result(n, item, count)).join("<PAGE>"), advance: home };
  }
  if (receipt?.kind === "cancelMix") return { text: line(25), advance: home };
  return home();
}
