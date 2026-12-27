import type { Rom } from "@dqix/rom/rom";
import type {
  LookReply,
  Member,
  Menu,
  MenuAction,
  MenuLook,
  MenuRequest,
  MenuState,
  MenuUpdate,
  NativeChoice,
  Slot,
  Source,
} from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import type { Decoder, DisplayGhost } from "@dqix/wire/stream";
import type { PartyVitals } from "@dqix/wire/vitals";
import type { FlatPicture } from "../render/flat.ts";
import type { GameFont } from "../render/fonts.ts";
import { Panel } from "../render/panel.ts";
import { predict } from "./menu-choice.ts";
import { type MenuData, menuData } from "./menu-data.ts";
import { MenuLooks } from "./menu-look.ts";

type Page =
  | "root"
  | "items"
  | "holders"
  | "held"
  | "item"
  | "organise"
  | "sort"
  | "transfer"
  | "replace"
  | "discard"
  | "again"
  | "use"
  | "equip"
  | "slots"
  | "grid"
  | "wear"
  | "attributes"
  | "detail"
  | "spells"
  | "list"
  | "cast"
  | "misc"
  | "tactics"
  | "tactic";
type Point = { x: number; y: number };
type Choice = MenuRequest["action"];
const slots: Slot[] = ["weapon", "shield", "head", "torso", "arms", "legs", "feet", "accessory"];
const back = 2,
  xButton = 1024,
  accept = 1,
  direction = 240;
const wrap = (i: number, n: number) => (n + (i % n)) % n;
const entries = (length: number, fn: (i: number) => string) => Array.from({ length }, (_, i) => fn(i));
const dim = 0x292929;

export class BrowserMenu {
  #state: MenuState | null = null;
  #pending: MenuRequest | undefined;
  #queue: Choice[] = [];
  #data: MenuData | undefined;
  #main: Panel;
  #other: Panel;
  #stack: Page[] = [];
  #rows: Partial<Record<Page, number>> = {};
  #column = 0;
  #point = false;
  #buttons = 0;
  #repeat = 0;
  #message = "";
  #native = false;
  #press = (buttons: number, point?: Point) => {
    void buttons;
    void point;
  };
  readonly looks: MenuLooks;
  actor: DisplayGhost | undefined;
  picture: FlatPicture | undefined;
  info: FlatPicture | undefined;
  party: PartyVitals | null = null;
  dirty = false;

  constructor(
    private rom: Rom,
    font: GameFont,
    private send: (m: MenuRequest) => void,
    private confirm: () => void,
    sendLook: (look: MenuLook) => void = () => {},
  ) {
    this.looks = new MenuLooks(sendLook);
    this.#main = new Panel(rom, font);
    this.#other = new Panel(rom, font);
  }
  look(reply: LookReply, decoder: Decoder) {
    if (this.looks.receive(reply, decoder)) this.#render();
  }
  get active() {
    return this.#stack.length > 0;
  }
  get page() {
    return this.#stack.at(-1);
  }
  #index(page: Page) {
    return this.#rows[page] ?? 0;
  }
  #push(page: Page, row = 0) {
    this.#stack.push(page);
    this.#rows[page] = row;
  }
  #pop() {
    this.#stack.pop();
    if (!this.active) this.#submit({ kind: "closeMenu" });
  }
  close() {
    if (!this.active) return;
    this.#message = "";
    this.#stack = [];
    this.#submit({ kind: "closeMenu" });
    this.#render();
  }
  #submit(action: Choice) {
    this.#queue.push(action);
    this.#flush();
  }
  #flush() {
    if (this.#pending || !this.#state) return;
    const action = this.#queue.shift();
    if (!action) return;
    this.#pending = { type: "menu", action, id: crypto.randomUUID(), revision: this.#state.revision };
    this.send(this.#pending);
  }
  receive(event: MenuUpdate | ActionReply) {
    const old = this.#state;
    const state = event.state ?? null;
    if (event.type === "actionReply") {
      if (this.#pending?.id !== event.id) return;
      const { action } = this.#pending;
      this.#pending = undefined;
      if (event.reason) {
        this.#queue = [];
        if (this.active) this.#message = this.#data?.text(event.reason === "mp" ? 9007 : 9003) ?? "";
        else if (state?.open) this.#queue.push({ kind: "closeMenu" });
      } else if (action.kind === "use" || action.kind === "cast" || action.kind === "healAll") {
        const healed = state?.menu.members.flatMap((m) => {
          const before = old?.menu.members.find((v) => v.id === m.id);
          return before && before.hp < m.hp ? [`${m.name} +${m.hp - before.hp}`] : [];
        });
        if (this.active) this.#message = healed?.join("   ") ?? "";
      } else if (
        action.kind === "nativePage" ||
        action.kind === "nativeItem" ||
        action.kind === "nativeSpell"
      ) {
        this.#queue = [];
        this.#native = true;
      }
    }
    this.#state = state;
    if (state && old?.language !== state.language) this.#data = menuData(this.rom, state.language);
    if (this.#native) return;
    if (
      !state ||
      (!state.open &&
        !this.#queue.some((a) => a.kind === "openMenu") &&
        this.#pending?.action.kind !== "openMenu")
    ) {
      this.#stack = [];
      this.#message = "";
      if (!state) this.#queue = [];
    }
    this.#flush();
    this.#render();
  }
  frame(now: number, native: boolean) {
    if (this.#native && (native || this.#state)) {
      this.#native = false;
      this.#stack = [];
      this.#render();
    }
    if (this.active && this.#buttons & direction && now >= this.#repeat) {
      this.#repeat = now + 120;
      this.#press(this.#buttons & direction);
      this.#render();
    }
  }
  input(buttons: number, point?: Point) {
    const pressed = buttons & ~this.#buttons;
    const tapped = point && !this.#point ? point : undefined;
    const wasDown = this.#buttons || this.#point;
    this.#buttons = buttons;
    this.#point = !!point;
    if (
      this.#pending?.action.kind.startsWith("native") ||
      this.#queue.some((a) => a.kind.startsWith("native"))
    )
      return true;
    if (!this.active) {
      if (!this.#state || !(pressed & xButton || (tapped && tapped.x >= 210 && tapped.y <= 42)))
        return !!wasDown && !buttons && !point && !!this.#pending;
      this.#push("root");
      this.#submit({ kind: "openMenu" });
    } else if (this.#native || (!pressed && !tapped)) return true;
    else if (this.#message) this.#message = "";
    else if (pressed & back) this.#pop();
    else {
      if (pressed & (accept | 512 | 1024)) this.confirm();
      this.#press(pressed, tapped);
    }
    this.#repeat = performance.now() + 330;
    this.#render();
    return true;
  }
  #render() {
    this.actor = undefined;
    this.looks.hide();
    this.dirty = true;
    this.picture = this.info = undefined;
    this.party = null;
    const state = this.#state,
      d = this.#data;
    if (!this.active || !state || !d) return;
    const pending = [...(this.#pending ? [this.#pending.action] : []), ...this.#queue].filter(
      (a): a is MenuAction => a.kind !== "openMenu" && a.kind !== "closeMenu",
    );
    const menu = pending.length ? structuredClone(state.menu) : state.menu;
    for (const action of pending) predict(menu, action);
    const members = menu.members.map(({ id, name, hero, hp, hpMax, mp, mpMax, level, vocation }) => ({
      id,
      name,
      hero,
      hp,
      hpMax,
      mp,
      mpMax,
      level,
      vocation,
    }));
    this.party = { members, battle: false, active: -1 };
    const p = this.#main;
    p.clear();
    this.#press = () => {};
    this.#draw(menu, d, p);
    if (this.#message) {
      p.window(8, 136, 240, 48);
      p.wrap(16, 144, 222, 3, this.#message);
    }
    this.picture = p.finish();
  }
  #draw(menu: Menu, d: MenuData, p: Panel) {
    const page = this.page;
    const { standard: s, text: t } = d;
    const own = menu.members.filter((m) => m.selectable);
    const names = own.map((m) => m.name);
    const row = (name: Page) => this.#index(name);
    const has = (name: Page) => this.#stack.includes(name);
    const push = (name: Page, index = 0) => this.#push(name, index);
    const native = (choice: NativeChoice) => this.#submit(choice);
    const pick = (
      name: Page,
      n: number,
      x: number,
      y: number,
      width: number,
      go: (i: number) => void,
      step = 13,
      size = n,
      side?: (dx: number) => void,
    ) => {
      const i = Math.min(row(name), Math.max(0, n - 1));
      this.#rows[name] = i;
      if (name !== page || !n) return;
      this.#press = (keys, point) => {
        const dx = keys & 16 ? 1 : keys & 32 ? -1 : 0;
        const dy = keys & 64 ? -1 : keys & 128 ? 1 : 0;
        if (point) {
          if (point.x < x - 6 || point.x >= x + width || point.y < y) return;
          const line = Math.floor((point.y - y) / step);
          if (line >= size) {
            if (size < n && line === size) this.#press(point.x < x + width / 2 ? 32 : 16);
            return;
          }
          const target = i - (i % size) + line;
          if (target >= n) return;
          if (target === i) go(i);
          else this.#rows[name] = target;
        } else if (dx && side) side(dx);
        else if (dx && size < n)
          this.#rows[name] = Math.min(
            n - 1,
            wrap(Math.floor(i / size) + dx, Math.ceil(n / size)) * size + (i % size),
          );
        else if (dy) this.#rows[name] = wrap(i + dy, n);
        else if (keys & 0x601) go(i);
      };
    };
    const list = (
      name: Page,
      x: number,
      y: number,
      w: number,
      title: string,
      labels: string[],
      go: (i: number) => void,
      step = 13,
    ) => {
      pick(name, labels.length, x, y + (title ? 25 : 3), w, go, step);
      p.list(x, y, w, labels, name === page ? row(name) : -1, title, step);
    };
    const gold = () => {
      p.window(168, 168, 80, 16);
      p.number(242, 170, menu.gold + d.label(35));
    };
    if (page === "root" || page === "items" || has("attributes") || has("equip")) {
      gold();
      p.window(8, 8, 152, 48);
      for (let i = 0; i < 6; i++) {
        const x = i < 3 ? 20 : 82,
          y = 13 + (i % 3) * 14;
        p.text(
          x,
          y,
          s(17 + i),
          i < 3 ? 58 : 74,
          page !== "root" || (i === 4 && !menu.records) ? dim : undefined,
        );
        if (i === row("root") && page === "root") p.cursor(x - 16, y);
      }
      if (page === "root") {
        this.#press = (keys, point) => {
          const i = row("root");
          if (point) {
            if (point.x < 6 || point.x > 160 || point.y < 10 || point.y >= 53) return;
            const target = (point.x >= 74 ? 3 : 0) + Math.floor((point.y - 10) / 14);
            if (target !== i) {
              this.#rows.root = target;
              return;
            }
          } else if (keys & 48) {
            this.#rows.root = (i + 3) % 6;
            return;
          } else if (keys & 192) {
            this.#rows.root = i - (i % 3) + wrap((i % 3) + (keys & 128 ? 1 : -1), 3);
            return;
          } else if (!(keys & 0x601)) return;
          if (i === 4) {
            if (menu.records) native({ kind: "nativePage", page: "records" });
            return;
          }
          if (i === 1 && own.length === 1) {
            this.#rows.equip = 0;
            push("slots");
            return;
          }
          push((["items", "equip", "attributes", "spells", "root", "misc"] as const)[i] ?? "root");
        };
        return;
      }
    }
    if (has("equip") || has("slots")) {
      if (page === "equip") list("equip", 8, 8, 72, s(18), names, () => push("slots"));
      else this.#gear(menu, own, d, p);
      return;
    }
    if (has("attributes")) {
      list("attributes", 8, 8, 72, s(19), [...names, s(26)], () => push("detail"));
      if (page === "detail") this.#stats(own, d, p);
      return;
    }
    if (has("misc")) {
      if (page === "misc") {
        const options = [
          "heal",
          "tactics",
          "skills",
          "tricks",
          "profile",
          "volume",
          null,
          "save",
          "call",
        ] as const;
        const ids = [0, 1, ...(menu.skills ? [2] : []), 3, 4, 5, 7, ...(menu.callToArms ? [8] : [])];
        list(
          "misc",
          8,
          8,
          104,
          t(4000),
          ids.map((id) => t(4001 + id)),
          (i) => {
            const choice = options[ids[i] ?? -1];
            if (choice === "heal") this.#submit({ kind: "healAll" });
            else if (choice === "tactics") {
              this.#column = 0;
              push("tactics");
            } else if (choice) native({ kind: "nativePage", page: choice });
          },
          14,
        );
        const description = t(4020 + (ids[row("misc")] ?? 0));
        p.window(112, 8, 96, 80);
        p.wrap(118, 13, 85, 6, description);
        gold();
        return;
      }
      const m = own[row("tactics")];
      pick(
        "tactics",
        own.length + 1,
        8,
        27,
        240,
        () => {
          if (!m) return this.#pop();
          if (this.#column === 0 && m.tactic !== null) push("tactic", m.tactic);
          if (this.#column === 1)
            this.#submit({ kind: "setLineup", member: m.id, row: m.row === "front" ? "back" : "front" });
          if (this.#column === 2) native({ kind: "nativePage", page: "colours" });
        },
        13,
        own.length + 1,
        (dx) => {
          this.#column = wrap(this.#column + dx, 3);
        },
      );
      p.window(8, 8, 240, 88);
      p.text(113, 11, t(4002));
      p.rect(10, 23, 236, 1, 0x3e3e3e);
      own.forEach((member, i) => {
        const y = 29 + 13 * i;
        p.text(12, y, member.name, 52);
        p.text(82, y, t(4252 + (member.tactic ?? -1)), 88);
        p.text(176, y, t(member.row === "front" ? 4301 : 4302), 30);
        p.text(219, y, t(4400), 24);
      });
      p.text(82, 82, t(4602));
      if (page === "tactics")
        p.cursor(m ? ([66, 160, 204][this.#column] ?? 66) : 66, m ? 29 + 13 * row("tactics") : 82);
      if (m) {
        this.#vitals(m, d, p);
        p.window(136, 96, 112, 88);
        p.wrap(142, 104, 101, 6, t(4030 + this.#column));
        if (page === "tactic")
          list(
            "tactic",
            136,
            8,
            120,
            t(4250),
            menu.tactics.map((c) => t(c.gameString)),
            (i) => {
              const choice = menu.tactics[i];
              if (choice && m.tactic !== choice.id)
                this.#submit({ kind: "setTactics", member: m.id, tactic: choice.id });
              this.#pop();
            },
          );
      }
      return;
    }
    const target = (kind: "use" | "cast", go: (id: number) => void) => {
      const item = kind === "use";
      list(kind, item ? 176 : 8, item ? 8 : 96, 72, t(1300), names, (i) => {
        const m = own[i];
        if (m) go(m.id);
      });
      const m = own[row(kind)];
      if (m) {
        const x = item ? 176 : 96,
          y = item ? 96 : 104;
        p.window(x, y, 72, 32);
        p.text(x + 25, y + 4, s(201));
        p.number(x + 56, y + 17, `${m.hp}/${m.hpMax}`);
      }
    };
    const pages = (name: "held" | "list", labels: string[], go: (i: number) => void) => {
      const w = name === "list" ? 128 : 144;
      pick(name, labels.length, 96, 15, w, go, 13, 8);
      const index = row(name),
        start = index - (index % 8);
      p.window(96, 8, w, 128);
      labels.slice(start, start + 8).forEach((label, i) => {
        p.text(108, 16 + i * 13, label, w - 22, name === page ? undefined : dim);
      });
      if (page === name) p.cursor(92, 16 + (index % 8) * 13);
      if (labels.length > 8) {
        p.text(101, 121, "<tri_pl>");
        p.text(82 + w, 121, "<tri_pr>");
        p.text(89 + w / 2, 121, `${1 + start / 8}/${Math.ceil(labels.length / 8)}`);
      }
    };
    if (has("spells")) {
      list("spells", 8, 8, 88, s(20), names, (i) => {
        if (own[i]?.actions.length) push("list");
        else this.#message = t(9006).replace("<DEF_ART_ACTOR>", names[i] ?? "");
      });
      const m = own[row("spells")];
      if (!m) return;
      if (page === "spells") gold();
      pages(
        "list",
        m.actions.map((a) => d.skill(a.id)),
        (i) => {
          const a = m.actions[i];
          if (!a) return;
          if (a.scope === "native") native({ kind: "nativeSpell", member: m.id, action: a.id });
          else if (a.disabled) this.#message = t(a.disabled === "mp" ? 9007 : 9003);
          else if (a.scope === "party" || a.scope === "self")
            this.#submit({
              kind: "cast",
              member: m.id,
              action: a.id,
              target: a.scope === "party" ? "party" : m.id,
            });
          else push("cast");
        },
      );
      if (page === "spells") return;
      const a = m.actions[row("list")];
      if (!a) return;
      p.window(96, 136, 128, 56);
      p.wrap(101, 142, 117, 4, d.actionDescription(a.id));
      p.window(24, 96, 72, 32);
      p.text(31, 101, t(3000).split("<XY=31")[0] ?? "", 60);
      p.rect(26, 112, 68, 1, 0x3e3e3e);
      p.number(81, 115, `${a.cost} / ${m.mp}`);
      if (page === "cast")
        target("cast", (id) => this.#submit({ kind: "cast", member: m.id, action: a.id, target: id }));
      return;
    }
    gold();
    list(
      "items",
      8,
      8,
      88,
      t(1000),
      entries(3, (i) => t(1002 + i)),
      (i) => {
        if (!i) push("holders");
        else native({ kind: "nativePage", page: i === 1 ? "important" : "maps" });
      },
      16,
    );
    if (page === "items") return;
    list("holders", 8, 32, 88, t(1100), [...names, t(1101), t(1102)], (i) => {
      if (i > own.length) push("organise");
      else if ((own[i]?.held ?? menu.bag).length) push("held");
      else this.#message = own[i] ? t(9050).replace("<DEF_ART_ACTOR>", own[i]?.name ?? "") : t(9065);
    });
    const yes = (name: Page, prompt: string, go: () => void) => {
      p.window(8, 136, 240, 48);
      p.wrap(16, 144, 224, 3, prompt);
      list(name, 184, 96, 64, "", [s(27), s(28)], (i) => (i ? this.#pop() : go()));
    };
    if (has("organise")) {
      const one = own.length === 1;
      list("organise", 40, 8, 72, t(1900), one ? names : [t(1901), ...names], () => push("sort"));
      const member = own[row("organise") - (one ? 0 : 1)];
      if (page === "sort")
        yes(
          "sort",
          t(9101)
            .replace(/<IF_SING val_1>(.*?)<ELSE_NOT_SING>(.*?)<ENDIF_SING>/, member ? "$1" : "$2")
            .replace("<ACTOR>", member?.name ?? ""),
          () => {
            this.#submit({ kind: "organise", member: member?.id ?? "all" });
            this.#pop();
            this.#pop();
          },
        );
      return;
    }
    if (row("holders") > own.length) return;
    const owner = own[row("holders")];
    const held = owner?.held ?? menu.bag;
    pages(
      "held",
      held.map((h) => d.item(h.item)),
      () => push("item", row("item")),
    );
    if (!owner) {
      const offset = row("held") - (row("held") % 8);
      menu.bag.slice(offset, offset + 8).forEach((h, i) => {
        p.number(233, 16 + i * 13, h.count);
      });
    }
    if (page === "holders") return;
    const item = held[row("held")];
    if (!item) return;
    const from: Source =
      owner && "index" in item
        ? { member: owner.id, index: item.index, item: item.item }
        : { member: "bag", item: item.item };
    this.#description(d, item.item);
    if (page === "held") return;
    const done = () => {
      while (this.page && this.page !== "held") this.#pop();
      if (held.length === 1 && owner) this.#pop();
    };
    list(
      "item",
      16,
      96,
      128,
      t(1200),
      entries(4, (i) => t(1201 + i)),
      (i) => {
        if (i === 3) this.#pop();
        if (i === 2) {
          if (item.discardable) push("discard");
          else this.#message = t(9003);
        }
        if (i === 1) push("transfer", row("transfer"));
        if (i === 0) {
          if (!item.use) native({ kind: "nativeItem", from });
          else if (item.use.party) {
            this.#submit({ kind: "use", from, target: "party" });
            done();
          } else push("use");
        }
      },
    );
    if (page === "use")
      target("use", (id) => {
        this.#submit({ kind: "use", from, target: id });
        done();
      });
    if (page === "discard" || page === "again") {
      yes(page, t(9061).replace("<DEF_ART_SGL_I_NAME>", d.item(item.item)), () => {
        if (item.confirmTwice && page === "discard") push("again");
        else {
          this.#submit({ kind: "discard", from });
          done();
        }
      });
    }
    if (has("transfer")) {
      const move = (m?: Member, index = 0) => {
        this.#submit({
          kind: "transfer",
          from,
          to: m ? { member: m.id, index, item: m.held[index]?.item ?? null } : "bag",
        });
        done();
      };
      list("transfer", 32, 8, 72, t(1300), [...names, t(1301)], (i) => {
        const m = own[i];
        if (!m) move();
        else if (m.held.length === 8 || m === owner) push("replace");
        else move(m, m.held.length);
      });
      const m = own[row("transfer")];
      if (m && page === "replace")
        list(
          "replace",
          96,
          8,
          144,
          m.name,
          m.held.map((h) => d.item(h.item)),
          (i) => move(m, i),
        );
    }
  }

  #vitals(m: Member, d: MenuData, p: Panel) {
    p.window(8, 96, 128, 88);
    p.text(32, 101, m.name, 58);
    p.text(92, 101, `${d.equip(600)} ${m.level}`);
    p.rect(10, 113, 124, 1, 0x3e3e3e);
    [`${m.hp}/${m.hpMax}`, `${m.mp}/${m.mpMax}`, m.total.attack, m.total.defence, m.total.agility].forEach(
      (n, i) => {
        p.text(18, 118 + i * 12, d.text(4350 + i), 50);
        p.number(119, 118 + i * 12, n);
      },
    );
  }
  #stats(members: Member[], d: MenuData, p: Panel) {
    const row = this.#index("attributes");
    const m = members[row];
    const other = this.#other;
    p.clear(false, 0x080808);
    other.clear(false, 0x080808);
    if (m) {
      p.background("data/ani/bg_st.pac", 0);
      this.#portrait(m, d, p);
      p.window(128, 16, 128, 176);
      slots.forEach((slot, i) => {
        const item = m.equipment.find((piece) => piece.slot === slot)?.item ?? null;
        if (item !== null) p.icon(d.icon(item), 143, 33 + i * 20, 0.5);
        p.text(156, 28 + i * 20, d.item(item), 94);
      });
      const label = d.attribute;
      other.window(0, 0, 256, 176);
      other.rect(128, 2, 1, 172, 0x3e3e3e);
      other.rect(2, 64, 126, 1, 0x3e3e3e);
      other.text(24, 8, m.name, 52);
      other.text(78, 8, label(m.female ? 4 : 3), 46);
      other.text(45, 24, label(5 + m.vocation), 77);
      other.text(45, 39, label(45));
      other.number(118, 39, m.level);
      other.text(24, 51, label(46));
      other.number(118, 51, m.experience);
      if (!m.vocationSkills.length) other.text(12, 72, label(18), 108);
      m.vocationSkills.forEach((skill, i) => {
        other.text(12, 72 + 18 * i, label(18 + skill.id), 82);
        other.number(118, 72 + 18 * i, skill.points);
      });
      const t = m.total;
      [
        t.strength,
        t.agility,
        t.resilience,
        t.deftness,
        t.charm,
        t.magicalMending,
        t.magicalMight,
        t.hp,
        t.mp,
        t.attack,
        t.defence,
        m.style,
      ].forEach((value, i) => {
        other.text(138, 7 + i * 13, label(47 + i), 82);
        other.number(245, 7 + i * 13, value);
      });
    } else {
      members.forEach((m, i) => {
        const v = i < 2 ? p : other;
        const y = 8 + 88 * (i % 2);
        v.window(8, y, 240, 88);
        v.text(18, y + 6, m.name);
        v.text(128, y + 6, d.text(2100 + m.vocation));
        [`${m.hp}/${m.hpMax}`, `${m.mp}/${m.mpMax}`, m.total.attack, m.total.defence].forEach((n, j) => {
          v.text(18, y + 24 + j * 14, d.text(4350 + j));
          v.number(220, y + 24 + j * 14, n);
        });
      });
    }
    this.info = other.finish();
    this.#press = (keys, point) => {
      if (keys & 768 || point)
        this.looks.angle += ((keys & 512 || (point && point.x < 64) ? -1 : 1) * Math.PI) / 8;
      else if (keys & 0x31) this.#rows.attributes = wrap(row + (keys & 32 ? -1 : 1), members.length + 1);
    };
  }
  #description(
    d: MenuData,
    item: number | null,
    m?: Member,
    choice?: Menu["wardrobe"][number]["stacks"][number]["choices"][number],
  ) {
    const p = this.#other;
    p.background(m ? "data/ani/bgii21.gp2" : "data/ani/bgii22.gp2", m ? d.gearInfo : d.itemInfo);
    p.window(30, 8, 113, 16);
    p.text(36, 11, d.item(item), 102);
    if (item !== null) {
      p.icon(d.icon(item), 39, 63);
      p.wrap(64, 39, 103, 4, d.itemDescription(item), 0x060b10);
    }
    if (!m) {
      if (item !== null) {
        const { buy, sell } = d.prices(item);
        [buy, sell].forEach((price, i) => {
          const value = price ? price + d.label(35) : d.label(36 + i);
          p.text(184 + Math.max(0, (60 - p.width(value)) >> 1), 46 + i * 33, value, 60, 0x060b10);
        });
      }
      p.text(21, 109, d.label(38));
      p.text(21, 151, d.label(39));
    } else if (choice?.refusal && choice.refusal !== "unchanged") p.text(22, 110, d.label(33));
    else {
      const keys = [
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
      let y = 109;
      keys.forEach((key, i) => {
        const current = m.total[key];
        const next = choice?.preview?.[key] ?? current;
        if (y > 166 || (key !== "attack" && key !== "defence" && current === next)) return;
        p.text(22, y, d.label(12 + i), 105);
        p.number(128, y, Math.round(current * 10) / 10);
        if (next !== current) {
          p.text(131, y, d.label(32));
          p.text(144, y, String(Math.round(next * 10) / 10), 27, next > current ? 0x123e20 : 0x15153e);
        }
        y += 13;
      });
    }
    this.info = p.finish();
  }
  #portrait(m: Member, d: MenuData, p: Panel, piece: MenuLook["piece"] = null) {
    const revision = this.#state?.open && !this.#pending ? this.#state.revision : undefined;
    this.actor = this.looks.show(m, piece, revision);
    if (this.actor) p.model(0, 0, 128, 165, 0x051122);
    p.window(3, 172, 123, 19);
    p.text(16, 176, m.name, 60);
    p.text(79, 176, `${d.equip(600)} ${m.level}`);
  }
  #gear(menu: Menu, own: Member[], d: MenuData, p: Panel) {
    const m = own[this.#index("equip")];
    if (!m) return;
    const slot = slots[this.#index("slots")];
    const equipped = m.equipment.find((e) => e.slot === slot);
    if (!equipped || !slot) return;
    const stacks = menu.wardrobe.find((w) => w.slot === slot)?.stacks.filter((s) => s.count) ?? [];
    const index = this.#index("grid");
    const stack = this.page === "slots" ? undefined : stacks[index - 1];
    const choice = stack?.choices.find((c) => c.member === m.id);
    this.#description(d, stack?.item ?? equipped.item, m, choice);
    p.background("data/ani/bg_eq.gp2", d.equipmentBackground);
    this.#portrait(m, d, p, stack && !choice?.refusal ? { slot, item: stack.item } : null);
    if (this.page === "slots") {
      slots.forEach((s, i) => {
        const item = m.equipment.find((e) => e.slot === s)?.item ?? null;
        const y = i * 24;
        p.window(128, y, 128, 24);
        if (item !== null) p.icon(d.icon(item), 145, y + 12, 0.5);
        p.text(160, y + 7, d.item(item), 90, i === this.#index("slots") ? 0x133623 : undefined);
        if (i === this.#index("slots")) p.cursor(118, y + 7);
      });
    } else {
      p.window(128, 8, 128, 176);
      p.text(145, 16, d.item(equipped.item), 104);
      const start = Math.floor(Math.max(0, index - 1) / 16) * 16;
      stacks.slice(start, start + 16).forEach((s, i) => {
        const x = 147 + (i % 4) * 29,
          y = 58 + Math.floor(i / 4) * 27;
        const selected = i + 1 + start === index;
        p.rect(x - 13, y - 13, 26, 26, selected ? 0x0b283c : 0x03070b);
        p.icon(d.icon(s.item), x, y, 0.65);
        p.number(x + 12, y + 2, s.count);
        if (selected) p.cursor(x - 19, y - 5);
      });
      if (!index) p.cursor(126, 16);
      p.text(180, 164, `${1 + start / 16} / ${Math.max(1, Math.ceil(stacks.length / 16))}`);
      if (this.page === "wear") p.list(32, 38, 92, [d.equip(index ? 0 : 4), d.equip(3)], this.#index("wear"));
    }
    this.#press = (keys, point) => {
      const dx = keys & 16 ? 1 : keys & 32 ? -1 : 0,
        dy = keys & 128 ? 1 : keys & 64 ? -1 : 0;
      if (this.page === "wear") {
        if (dy) {
          this.#rows.wear = 1 - this.#index("wear");
          return;
        }
        if (point) {
          if (point.x < 32 || point.x >= 124 || point.y < 41 || point.y >= 69) return;
          const row = point.y >= 55 ? 1 : 0;
          if (row !== this.#index("wear")) {
            this.#rows.wear = row;
            return;
          }
        } else if (!(keys & 0x601)) return;
        this.#pop();
        if (this.#index("wear")) return;
        this.#submit(
          stack
            ? { kind: "equip", member: m.id, slot, item: stack.item }
            : { kind: "unequip", member: m.id, slot },
        );
        this.#pop();
        return;
      }
      if ((point && point.x < 124) || (this.page === "slots" && dx)) {
        this.looks.angle += ((point ? (point.x < 64 ? -1 : 1) : dx) * Math.PI) / 8;
        return;
      }
      if (keys & 768) {
        this.#rows.equip = wrap(this.#index("equip") + (keys & 512 ? -1 : 1), own.length);
        this.#rows.grid = 0;
        return;
      }
      if (this.page === "slots") {
        if (point && point.x >= 124) {
          const next = Math.floor(point.y / 24);
          if (next !== this.#index("slots")) {
            this.#rows.slots = next;
            return;
          }
        } else if (dy) {
          this.#rows.slots = wrap(this.#index("slots") + dy, 8);
          return;
        } else if (!(keys & 0x401)) return;
        this.#push("grid");
      } else if (point && point.x >= 128) {
        const next =
          point.y < 40 ? 0 : 1 + Math.floor((point.y - 44) / 27) * 4 + Math.floor((point.x - 132) / 29);
        if (next < 0 || next > stacks.length) return;
        if (next !== index) {
          this.#rows.grid = next;
          return;
        }
        this.#press(accept);
      } else if (dy || dx) {
        this.#rows.grid =
          index === 0
            ? dy === 1
              ? Math.min(stacks.length, 1)
              : stacks.length
            : dy === -1 && index <= 4
              ? 0
              : wrap(index + dx + 4 * dy, stacks.length + 1);
      } else if (keys & 0x401) {
        if ((!stack && equipped.item === null) || choice?.refusal) {
          this.#message = d.label(33);
          return;
        }
        this.#push("wear");
      }
    };
  }
}
