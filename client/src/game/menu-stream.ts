import {
  type BagRow,
  type Gear,
  type MenuFact,
  type PackedGear,
  type PackedItem,
  previewKeys,
  type Rows,
  validEnvelope,
  validMenu,
} from "@dqix/wire/facts";
import { type Menu, type MenuState, slots } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";

export type MenuUpdate =
  | { type: "menuState"; state: MenuState | null; afterInput?: number }
  | (ActionReply & { state: MenuState | null });

function unpackGear([item, count, cell, vocations, discard, cursed, choices]: PackedGear): Gear {
  return {
    item,
    count,
    cell,
    vocations,
    discard,
    cursed,
    choices: choices.map(([member, refusal, values]) => {
      if (values === null) return { member, refusal, preview: null };
      if (values.length !== previewKeys.length) throw Error("Invalid preview");
      const preview = Object.fromEntries(previewKeys.map((k, i) => [k, values[i]])) as NonNullable<
        Gear["choices"][number]["preview"]
      >;
      return { member, refusal, preview };
    }),
  };
}
function unpackItem([item, count, places, drops, use, discardable, confirmTwice]: PackedItem): BagRow {
  return { item, count, places, drops, use, discardable, confirmTwice };
}
function rows<T, P>(before: T[] | undefined, patch: Rows<P>, key: (value: T) => number, unpack: (v: P) => T) {
  const previous = new Map(before?.map((v) => [key(v), v]));
  const seen = new Set<number>();
  return patch.map((r) => {
    const v = typeof r === "number" ? previous.get(r) : unpack(r);
    if (!v || seen.has(key(v))) throw Error("Invalid menu row");
    seen.add(key(v));
    return v;
  });
}
function apply(before: Menu | undefined, f: MenuFact): MenuState | null {
  if (f.revision === null) return null;
  const { changes, revision, language, open } = f;
  const { members, bag, wardrobe, shop, ...summary } = changes;
  const next = { ...before, ...summary };
  if (members !== undefined)
    next.members = rows(
      before?.members,
      members,
      (m) => m.id,
      (m) => m,
    );
  if (bag !== undefined) next.bag = rows(before?.bag, bag, (b) => b.item, unpackItem);
  if (wardrobe !== undefined) {
    const groups = new Map(wardrobe.map((g) => [g.slot, g]));
    if (groups.size !== wardrobe.length || wardrobe.some((g) => !slots.includes(g.slot)))
      throw Error("Invalid gear");
    next.wardrobe = slots.map((slot, i) => {
      const prior = before?.wardrobe[i];
      const group = groups.get(slot);
      if (group) return { ...group, stacks: rows(prior?.stacks, group.stacks, (s) => s.item, unpackGear) };
      if (!prior) throw Error("Missing gear");
      return prior;
    });
  }
  if (shop === null) delete next.shop;
  else if (shop !== undefined) next.shop = shop;
  if (!validMenu(next)) throw Error("Invalid menu");
  return {
    revision,
    language,
    open,
    menu: next,
    ...(f.canRead && { canRead: true }),
    ...(f.pages && { pages: f.pages }),
  };
}

// Apply the receipt and its committed changes together. BrowserMenu can
// still compare the old and new values for healing, sorting and purchases.
export class MenuStream {
  #sequence = 0;
  #state: MenuState | null = null;
  receive(f: MenuFact | ActionReply): MenuUpdate {
    if (f.type === "actionReply") return { ...f, state: this.#state };
    if (
      !validEnvelope(f) ||
      f.sequence !== this.#sequence + 1 ||
      f.previous !== (this.#state?.revision ?? null)
    )
      throw Error("Missing menu revision");
    const state = apply(this.#state?.menu, f);
    if (state?.pages && state.menu.maps && !state.pages.maps) {
      const maps = this.#state?.pages?.maps;
      if (!maps) throw Error("Missing map book");
      state.pages = { ...state.pages, maps };
    }
    const book = state?.pages?.records;
    if (state?.pages && book && !book.index) {
      const index = this.#state?.pages?.records?.index;
      if (!index) throw Error("Missing record index");
      state.pages = { ...state.pages, records: { ...book, index } };
    }
    this.#sequence = f.sequence;
    this.#state = state;
    if (f.reply) return { ...f.reply, state };
    return {
      type: "menuState",
      state,
      ...(f.afterInput !== undefined && { afterInput: f.afterInput }),
    };
  }
}
