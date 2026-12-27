import type { Rom } from "@dqix/rom/rom";
import type { Member, Menu, Merchant, Stock, Trade } from "@dqix/wire/menu";
import type { GameFont } from "../render/fonts.ts";
import { Panel } from "../render/panel.ts";
import type { Point } from "./field-menu.ts";
import { stepRow, wrap } from "./menu-choice.ts";
import type { MenuData } from "./menu-data.ts";
import { description, gearStats, slots } from "./menu-details.ts";
import { linesOf, shopText } from "./shop-text.ts";

type Page =
  | "root"
  | "sell"
  | "stock"
  | "owners"
  | "categories"
  | "items"
  | "gear"
  | "quantity"
  | "recipient"
  | "wear";
type Offer = {
  item: number;
  price: number;
  max: number;
  row?: Stock;
  source?: Extract<Trade, { kind: "sell" }>["from"];
};
type Prompt = { lines: string[][]; yesNo: boolean; finish: (agree: boolean) => void };
type Press = (keys: number, point?: Point, repeat?: boolean) => void;

// The original merchant waits at Buy/Sell/Cancel throughout. A draft can
// include several recipients. No payment happens until the final decision.
export class Shop {
  #page: Page = "root";
  #rows: Partial<Record<Page, number>> = {};
  #prompt: Prompt | undefined;
  #offer: Offer | undefined;
  #count = 1;
  #stage: "quote" | "confirmed" | "paid" = "quote";
  // The game can refresh derived stats a few ticks after equipping. A
  // completed trade has no more choices to invalidate while reading its reply.
  get readingReceipt() {
    return this.#stage === "paid" && !!this.#prompt;
  }
  #equip: number[] = [];
  #yes = 0;
  #message: ReturnType<typeof shopText>;
  #speech: Panel;
  #return = 0;
  #result: (() => void) | undefined;
  press: Press = () => {};
  constructor(
    rom: Rom,
    language: number,
    script: number,
    private data: MenuData,
    face: GameFont,
    private sound: (offset: number) => void,
    private send: (a: Trade) => void,
  ) {
    this.#message = shopText(rom, language, script, data);
    this.#speech = new Panel(rom, face, 1);
  }
  get greeting() {
    return !this.#prompt && !this.#return && (this.#page === "root" || this.#page === "sell");
  }
  result(reason?: string) {
    const done = this.#result;
    this.#result = undefined;
    if (reason) {
      this.#stage = "quote";
      this.#page = "root";
      this.#offer = undefined;
      this.#prompt = undefined;
      this.#return =
        reason === "gold"
          ? 7
          : reason === "full"
            ? 27
            : reason === "limit"
              ? 28
              : reason === "protected"
                ? 18
                : 5;
    } else {
      this.#stage = "paid";
      done?.();
    }
  }
  private actions(menu: Menu, shop: Merchant, listPage: Page) {
    const { members, gold } = menu;
    const { say } = this.#message;
    const page = this.#page,
      hero = members[0];
    const next = (page: Page) => {
      if (this.#stage === "paid") this.#stage = "quote";
      // Selling keeps the selected inventory between sales, even after
      // leaving Sell. Only the two purchase questions start over.
      if (page === "wear" || page === "recipient") this.#rows[page] = 0;
      this.#page = page;
    };
    const prompt = (
      id: number,
      finish: (ok: boolean) => void,
      yesNo = false,
      target?: Member,
      item = this.#offer?.item ?? 0,
    ) => {
      const texts = say(id, item, this.#count, this.#count * (this.#offer?.price ?? 0), members, target);
      const lines = texts.flatMap((text) => {
        const lines = linesOf(text, this.#speech);
        return Array.from({ length: Math.ceil(lines.length / 3) }, (_, i) => lines.slice(3 * i, 3 * i + 3));
      });
      this.#yes = 0;
      this.#prompt = { lines, finish, yesNo };
      if (yesNo && lines.length === 1) this.sound(355);
    };
    const tell = (id: number, go: Page, target?: Member) => prompt(id, () => next(go), false, target);
    const leave = () => {
      this.#result = () => {};
      this.send({ kind: "leaveShop" });
    };
    const back = () => {
      if (page === "root") return leave();
      if (page === "recipient" || page === "wear") return buy("bag");
      if (page === "stock" || page === "sell") {
        this.#return = page === "stock" ? 10 : 5;
        next("root");
      } else if (page === "categories" || page === "owners") {
        this.#return = -1;
        next("sell");
      } else if (page === "quantity") next(listPage);
      else next(page === "gear" ? "categories" : "owners");
    };
    const buy = (recipient: number | "bag") => {
      const offer = this.#offer;
      if (!offer?.row) return;
      const member = members.find((m) => m.id === recipient);
      const held = member?.held.length ?? 0,
        overflow = held + this.#count > 8;
      const inBag = menu.bag.find((e) => e.item === offer.item)?.count ?? 0;
      const last = members.find((m) => m.id === this.#equip.at(-1));
      const message = offer.row.slot
        ? last
          ? members.length > 1 && this.#equip.length < this.#count
            ? 35
            : 8
          : 9
        : member
          ? overflow
            ? inBag === 99
              ? 34
              : member.held.some((h) => h.item === offer.item)
                ? 33
                : 22
            : member.hp
              ? 23
              : 45
          : inBag + this.#count > 99
            ? 55
            : 24;
      this.#result = () =>
        prompt(
          message,
          () => {
            if (message === 8) tell(4, "stock");
            else next("stock");
          },
          false,
          last ?? member,
        );
      this.send({ kind: "buy", item: offer.item, count: this.#count, recipient, equip: this.#equip });
    };
    const wear = (member: Member) => {
      const choice = this.#offer?.row?.choices.find((c) => c.member === member.id);
      if (!choice || choice.refusal) {
        const cursed = choice?.refusal === "cursed";
        const old = member.equipment.find((e) => e.slot === this.#offer?.row?.slot)?.item;
        prompt(
          cursed ? 30 : 25,
          () => (members.length === 1 ? buy("bag") : next("wear")),
          false,
          member,
          cursed ? (old ?? 0) : undefined,
        );
        return;
      }
      const apply = () => {
        this.#equip.push(member.id);
        if (this.#equip.length >= this.#count || members.length === 1) return buy("bag");
        prompt(8, () => prompt(29, (ok) => (ok ? next("wear") : buy("bag")), true), false, member);
      };
      if (choice.award && !this.#equip.includes(member.id))
        prompt(46, (ok) => (ok ? apply() : buy("bag")), true, member);
      else apply();
    };
    const confirm = (warning = false) => {
      const offer = this.#offer;
      if (!offer) return;
      if (offer.row) {
        prompt(
          this.#count === 1 ? 2 : 31,
          (ok) => {
            if (!ok) return tell(47, "stock");
            this.#stage = "confirmed";
            if (!offer.row?.slot) return next("recipient");
            if (members.length === 1 && offer.row.choices[0]?.refusal === "vocation") return buy("bag");
            prompt(
              3,
              (yes) => {
                if (!yes) return buy("bag");
                if (members.length === 1 && hero) wear(hero);
                else next("wear");
              },
              true,
            );
          },
          true,
        );
      } else if (offer.source) {
        const from = offer.source;
        const to = from.member === "wardrobe" ? "categories" : "owners";
        if (!warning && shop.sales[offer.item]?.warning) {
          prompt(17, (ok) => (ok ? confirm(true) : tell(48, listPage)), true);
          return;
        }
        prompt(
          warning ? 16 : this.#count === 1 ? 13 : 32,
          (ok) => {
            if (!ok) return tell(48, listPage);
            this.#result = () => tell(14, to);
            this.send({ kind: "sell", from, count: this.#count });
          },
          true,
        );
      }
    };
    const choose = (offer: Offer) => {
      this.#stage = "quote";
      this.#count = 1;
      this.#offer = offer;
      this.#equip = [];
      if (offer.row && offer.row.capacity <= 0) return prompt(27, () => tell(4, "stock"));
      if (offer.max < 1) {
        this.#return = 5;
        tell(offer.row ? 7 : 28, "root");
        return;
      }
      if (offer.max === 1) confirm();
      else next("quantity");
    };
    const sell = (item: number, count: number, source: NonNullable<Offer["source"]>) => {
      this.#stage = "quote";
      const sale = shop.sales[item];
      if (!sale) {
        this.#count = 1;
        this.#offer = { item, price: 0, max: 0, source };
        tell(18, page);
        return;
      }
      choose({
        item,
        price: sale.price,
        max: Math.min(count, Math.floor((9999999 - gold) / (sale.price || 1))),
        source,
      });
    };
    return { next, tell, leave, back, buy, wear, confirm, choose, sell };
  }
  draw(menu: Menu, shop: Merchant, p: Panel, other: Panel) {
    const { members, gold } = menu;
    const { label, say } = this.#message,
      d = this.data,
      page = this.#page;
    const row = (name: Page) => this.#rows[name] ?? 0;
    const hero = members[0],
      owner = members[row("owners")];
    const slot = slots[row("categories")];
    const gear = menu.wardrobe.find((g) => g.slot === slot)?.stacks ?? [];
    const items = owner?.held ?? menu.bag;
    const listPage =
      page === "quantity"
        ? this.#offer?.row
          ? "stock"
          : this.#offer?.source?.member === "wardrobe"
            ? "gear"
            : "items"
        : page;
    const selection = shop.stock[row("stock")];
    const price = this.#offer?.price ?? 0;
    const { next, tell, leave, back, buy, wear, confirm, choose, sell } = this.actions(menu, shop, listPage);
    const drawText = (words: string[]) => {
      p.window(2, 116, 252, 74);
      p.picture.letters.push(...this.#speech.speech(words, 126));
    };
    const chooseRow = (
      name: Page,
      n: number,
      size: number,
      x: number,
      y: number,
      w: number,
      step: number,
      go: (i: number) => void,
      top = y - 3,
    ) => {
      const index = Math.min(row(name), Math.max(0, n - 1));
      this.#rows[name] = index;
      const start = Math.floor(index / size) * size;
      if (page === name)
        this.press = (keys, point, repeat) => {
          if (keys & 2) return back();
          if (point) {
            const bag = name === "items" && !owner;
            if (
              point.x < x ||
              point.x >= x + w ||
              point.y < (bag ? 16 : top) ||
              point.y >= y + size * step + (!bag && n > size ? 18 : 4)
            )
              return back();
            const i = Math.floor((point.y - y) / step);
            if (n > size && (bag ? i < 0 : i >= size)) keys = point.x < x + w / 2 ? 32 : 16;
            else if (i < 0 || i >= size || start + i >= n) return;
            else if (start + i !== index) {
              this.#rows[name] = start + i;
              return;
            } else keys = 1;
          }
          // A press wraps within this page. Repeats stop at its edges.
          if (keys & 192) {
            const length = Math.min(size, n - start);
            this.#rows[name] = start + stepRow(index - start, keys & 128 ? 1 : -1, length, !!repeat);
          } else if (keys & 48 && n > size) {
            const offset = name === "stock" ? 0 : index - start;
            const page = wrap(start / size + (keys & 16 ? 1 : -1), Math.ceil(n / size));
            this.#rows[name] = Math.min(page * size + offset, n - 1);
          } else if (keys & 0x401) {
            this.sound(324);
            go(index);
          }
        };
      return { index, start };
    };
    const list = (
      name: Page,
      labels: string[],
      x: number,
      y: number,
      w: number,
      step: number,
      go: (i: number) => void,
      title?: string,
    ) => {
      const { index } = chooseRow(
        name,
        labels.length,
        labels.length,
        x,
        y + (title ? 25 : 3),
        w,
        step,
        go,
        y,
      );
      p.list(x, y, w, labels, index, title, step, page !== name || !!this.#prompt);
    };
    const arrow = (
      start: number,
      n: number,
      size: number,
      x: number,
      w: number,
      y: number,
      header = false,
    ) => {
      if (n <= size) return;
      for (let i = 0; i < 7; i++) {
        p.rect(x + 10 - i, y - 3 + i, i + 1, 1, 0x3e3e3e);
        p.rect(x + w - 11, y - 3 + i, i + 1, 1, 0x3e3e3e);
      }
      if (!header) p.text(x + w / 2 - 9, y - 5, `${1 + start / size}/${Math.ceil(n / size)}`);
    };
    this.press = () => {};
    const pending = this.#stage === "confirmed";
    p.window(160, 0, 88, 16);
    p.number(243, 3, String(gold - (pending ? price * this.#count : 0)) + label(3));
    let info: ReturnType<typeof description> | undefined;
    if (page === "root" || page === "sell") {
      list("root", (page === "sell" ? [6, 7] : [6, 7, 8]).map(label), 176, 16, 72, 13, (i) => {
        if (i === 2) leave();
        else if (i === 1) {
          this.#rows.sell = 0;
          next("sell");
        } else {
          this.#offer = undefined;
          this.#rows.stock = 0;
          tell(1, "stock");
        }
      });
      if (page === "sell")
        list("sell", [19, 20].map(label), 176, 48, 72, 18, (i) =>
          tell(i ? 12 : 11, i ? "categories" : "owners"),
        );
      if (this.#return > 0 && !this.#prompt)
        drawText(linesOf(say(this.#return, 0, 1, 0, members)[0] ?? "", this.#speech));
    } else if (listPage === "stock" || page === "recipient" || page === "wear") {
      const rowItem = this.#offer?.row && this.#prompt ? this.#offer.row : selection;
      const wearer = page === "wear" && !this.#prompt ? members[row("wear")] : undefined;
      if (rowItem && hero) {
        const choice = rowItem.choices.find((c) => c.member === wearer?.id);
        const wearing =
          wearer &&
          (this.#equip.includes(wearer.id) || wearer.equipment.some((e) => e.item === rowItem.item));
        const current =
          wearing && choice?.preview ? { ...wearer, total: { ...wearer.total, ...choice.preview } } : wearer;
        info = description(
          other,
          d,
          rowItem.item,
          rowItem.slot ? (current ?? hero) : undefined,
          wearing ? undefined : choice,
          rowItem.vocations,
          wearer ? undefined : "shop",
        );
        if (!this.#prompt && listPage === "stock") {
          const { index, start } = chooseRow("stock", shop.stock.length, 6, 8, 19, 240, 14, (i) => {
            const r = shop.stock[i];
            if (r)
              choose({
                row: r,
                item: r.item,
                price: r.price,
                max: Math.min(r.capacity, Math.floor(gold / (r.price || 1))),
              });
          });
          p.window(8, 16, 240, 104);
          shop.stock.slice(start, start + 6).forEach((r, j) => {
            const y = 22 + 14 * j;
            p.obj("data/ani/oiir.gp2", d.infoSprites, d.kind(r.item).tile, 1, 20, y - 2, 16, 16);
            p.text(36, y, d.item(r.item), 147);
            p.number(241, y, String(r.price) + label(3));
          });
          p.cursor(6, 22 + 14 * (index - start), page === "quantity");
          arrow(start, shop.stock.length, 6, 8, 240, 112);
          this.comparison(p, menu, rowItem);
        }
      }
      if (!this.#prompt && (page === "wear" || page === "recipient")) {
        const names = members.map((m) => m.name);
        if (page === "recipient") names.push(label(21));
        list(
          page,
          names,
          page === "wear" ? 144 : 184,
          page === "wear" ? 24 : 16,
          page === "wear" ? 80 : 70,
          14,
          (i) => {
            const m = members[i];
            if (page === "recipient") buy(m?.id ?? "bag");
            else if (m) wear(m);
          },
          label(17),
        );
        if (page === "recipient") drawText(linesOf(say(21, 0, 1, 0, members)[0] ?? "", this.#speech));
        else if (selection && wearer) {
          p.window(8, 24, 136, 160);
          slots.forEach((slot, i) => {
            const item =
              slot === selection.slot && this.#equip.includes(wearer.id)
                ? selection.item
                : wearer.equipment.find((e) => e.slot === slot)?.item;
            const y = 35 + i * 18;
            const tile = [d.shopSprites === 3 ? 124 : 120, 72, 84, 76, 88, 80, 92, 96][i];
            if (tile)
              p.obj(
                "data/ani/obj_shop.gp2",
                d.shopSprites,
                tile,
                6,
                i === 0 || i === 6 ? 14 : 16,
                i === 0 || i === 6 ? y : y + 2,
                16,
                16,
              );
            p.text(28, y + 4, item ? d.item(item) : label(18), 110, item ? undefined : 0x262626);
          });
          this.gearComparison(p, [wearer], selection);
        }
      }
    } else {
      const isGear = listPage === "gear" || page === "categories";
      const entries = isGear ? gear : items;
      const title = isGear ? label(24 + row("categories")) : (owner?.name ?? label(21));
      const size = isGear ? 5 : 8;
      const name = isGear ? "gear" : "items";
      const current = entries[row(name)];
      if (current && listPage === name && !this.readingReceipt) {
        info = description(
          other,
          d,
          current.item,
          isGear ? hero : undefined,
          undefined,
          "vocations" in current ? current.vocations : 0,
          "shop",
        );
      }
      if (!this.#prompt) {
        if (page === "categories" || page === "owners" || (owner && listPage === "items")) {
          const labels = isGear
            ? slots.map((_, i) => label(24 + i))
            : [...members.map((m) => m.name), label(21)];
          list(
            isGear ? "categories" : "owners",
            labels,
            184,
            16,
            72,
            14,
            () => {
              if (!entries.length) return tell(isGear ? 36 : owner ? 19 : 20, page, owner);
              this.#rows[name] = 0;
              next(name);
            },
            isGear ? label(23) : label(17),
          );
        }
        const bag = !isGear && !owner && listPage === "items";
        const width = bag ? 240 : 176,
          step = bag ? 16 : 14;
        const { index, start } = chooseRow(name, entries.length, size, 8, 37, width, step, (i) => {
          const entry = entries[i];
          if (!entry) return;
          const { item } = entry;
          sell(
            item,
            "count" in entry ? entry.count : 1,
            isGear
              ? { member: "wardrobe", item }
              : owner
                ? { member: owner.id, index: "index" in entry ? entry.index : i, item }
                : { member: "bag", item },
          );
        });
        p.window(8, 16, width, listPage === "gear" ? 104 : 160);
        if (listPage === "gear" && current && "choices" in current) this.gearComparison(p, members, current);
        p.text(bag ? 27 : 21, 20, title);
        if (bag) p.text(211, 20, `${1 + start / size}/${Math.ceil(entries.length / size)}`);
        p.rect(10, 32, width - 4, 1, 0x353535);
        if (!entries.length) {
          for (const [i, line] of [label(44), label(45)].entries())
            p.text(96 - p.width(line) / 2, 94 + i * 13, line, 160);
        }
        entries.slice(start, start + size).forEach((e, i) => {
          const y = (bag ? 40 : 38) + step * i,
            sale = shop.sales[e.item];
          p.text(bag ? 21 : 19, y, d.item(e.item), bag ? 117 : 94);
          if ("count" in e) {
            if (bag) p.text(207, y, "×");
            p.number(bag ? 224 : 129, y, e.count);
          }
          p.number(178, y, sale ? String(sale.price) + label(3) : label(33));
        });
        if (listPage === name) p.cursor(7, (bag ? 40 : 38) + step * (index - start), page === "quantity");
        arrow(start, entries.length, size, 8, width, bag ? 25 : isGear ? 112 : 163, bag);
      }
    }
    const promptState = this.#prompt;
    if (promptState) {
      drawText(promptState.lines[0] ?? []);
      const choice = promptState.yesNo && promptState.lines.length <= 1;
      if (choice) p.list(208, 72, 40, [label(4), label(5)], this.#yes, undefined, 16);
      else for (let i = 0; i < 5; i++) p.rect(123 + i, 181 + i, 10 - 2 * i, 1, 0x3e3e3e);
      this.press = (keys, point, repeat) => {
        if (choice && keys & 192) {
          this.#yes = stepRow(this.#yes, keys & 128 ? 1 : -1, 2, !!repeat);
          return;
        }
        if (point && choice) {
          if (point.x < 208 || point.y < 72 || point.y > 112) return;
          this.#yes = point.y < 92 ? 0 : 1;
        }
        if (repeat || (!point && !(keys & (choice ? 0x603 : 0x7f3)))) return;
        if (!choice || !(keys & 2)) this.sound(324);
        if (promptState.lines.length > 1) {
          promptState.lines.shift();
          if (promptState.yesNo && promptState.lines.length === 1) this.sound(355);
          return;
        }
        this.#prompt = undefined;
        promptState.finish(!choice || (!(keys & 2) && !this.#yes));
      };
    } else if (page === "quantity" && this.#offer) {
      const max = this.#offer.max;
      p.dimText();
      p.window(136, 16, 112, 48);
      p.text(165, 21, label(16));
      p.rect(139, 35, 106, 1, 0x383838);
      p.number(195, 41, this.#count);
      const sheet = "data/ani/obj_shop.gp2",
        language = d.shopSprites;
      const wide = language === 3,
        left = wide || language === 0;
      p.obj(sheet, language, wide ? 128 : 124, 2, 152, 38, 16, 8);
      p.obj(sheet, language, wide ? 130 : 126, 2, 152, 48, 16, 8);
      p.window(136, 64, 112, 48);
      p.number(242, 76, String(price * this.#count) + label(3));
      // Each localized button sprite includes its caption, split over two objects.
      p.obj(sheet, language, 108, 4, left ? 140 : 144, 98, wide ? 32 : 16, 16);
      p.obj(sheet, language, 104, 4, wide ? 164 : left ? 156 : 160, 98, 32, 8);
      p.obj(sheet, language, wide ? 120 : 116, 4, left ? 194 : 200, 98, 16, 16);
      p.obj(sheet, language, wide ? 116 : 112, 4, left ? 210 : 216, 98, 32, 8);
      this.press = (keys, point) => {
        if (keys & 2) return back();
        if (point) {
          const { x, y } = point;
          if (y >= 93 && y <= 110 && x >= 136 && x < 248) {
            if (x >= 192) return back();
            keys = 1;
          } else if (x >= 148 && x <= 167 && y >= 36 && y <= 45) keys = 64;
          else if (x >= 148 && x <= 167 && y >= 48 && y <= 57) keys = 128;
          else return;
        }
        if (keys & 0x401) {
          this.sound(324);
          return confirm();
        }
        if (keys & 48) this.#count = keys & 32 ? max : 1;
        else if (keys & 192) this.#count = Math.max(1, Math.min(max, this.#count + (keys & 64 ? 1 : -1)));
      };
    }
    if (this.#result) this.press = () => {};
    return info;
  }
  private comparison(p: Panel, menu: Menu, stock: Stock) {
    const { members } = menu;
    const { label } = this.#message;
    if (!stock.slot) {
      const step = members.length === 4 ? 13 : 16;
      p.window(56, 120, 144, 20 + members.length * step);
      members.forEach((m, i) => {
        const held = m.held.filter((h) => h.item === stock.item).length;
        const y = 125 + step * i;
        p.text(64, y, m.name, 66);
        if (!held) p.text(132, y, label(14), 62);
        else p.number(183, y, held);
      });
      const y = 125 + members.length * step;
      p.text(64, y, label(21));
      p.number(183, y, menu.bag.find((s) => s.item === stock.item)?.count ?? 0);
      return;
    }
    this.gearComparison(p, members, stock);
    p.window(160, 120, 88, 40);
    p.text(174, 123, label(15), 69);
    p.rect(162, 136, 84, 1, 0x353535);
    const stacks = menu.wardrobe.find((g) => g.slot === stock.slot)?.stacks;
    const count = stacks?.find((s) => s.item === stock.item)?.count ?? 0;
    const worn = members.filter((m) => m.equipment.some((e) => e.item === stock.item)).length;
    p.number(206, 146, count + worn);
  }
  private gearComparison(
    p: Panel,
    members: Member[],
    stock: Pick<Menu["wardrobe"][number]["stacks"][number], "item" | "choices">,
  ) {
    const { label } = this.#message;
    // The item specifies which stat the merchant compares, including for multi-stat gear.
    const comparison = this.data.kind(stock.item).comparison;
    const index = [0, 0, 3, 1, 6, 4, 7, 8, 9, 10, 11][comparison] ?? 1;
    const stat = (n: number) => (index === 3 || index === 4 ? n.toFixed(1) + label(46) : String(n));
    const key = gearStats[index] ?? "defence";
    const heading = label(
      comparison === 1 ? 10 : comparison === 3 ? 11 : comparison === 2 ? 35 : 32 + comparison,
    );
    const wear = this.#page === "wear";
    if (wear) {
      p.window(144, 105, 112, 54);
      p.text(151, 109, this.data.item(stock.item), 98);
      p.rect(146, 122, 108, 1, 0x353535);
      p.text(161, 125, heading, 90);
    } else {
      p.window(8, 120, 152, Math.max(40, 20 + members.length * 12));
      p.text(55, 123, heading, 99);
      p.rect(10, 136, 148, 1, 0x353535);
    }
    const x = wear ? 171 : 83;
    members.forEach((m, i) => {
      const y = 139 + 12 * i,
        choice = stock.choices.find((c) => c.member === m.id);
      if (!wear) p.text(16, y, m.name, 50);
      if ((wear && this.#equip.includes(m.id)) || m.equipment.some((e) => e.item === stock.item))
        p.text(x, y, label(32), 79);
      else if (choice?.preview) {
        p.number(x + 20, y, stat(m.total[key]));
        p.text(x + 28, y, label(13));
        const value = choice.preview[key];
        p.number(
          x + 69,
          y,
          stat(value),
          value > m.total[key] ? 0x063014 : value < m.total[key] ? 0x00003e : undefined,
        );
      } else p.text(x, y, label(12), 79);
    });
  }
}
