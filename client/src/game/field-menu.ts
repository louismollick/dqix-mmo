import type { Rom } from "@dqix/rom/rom";
import type {
  Member,
  Menu,
  MenuAction,
  MenuRequest,
  MenuState,
  NativeChoice,
  PageAction,
  Piece,
  Source,
} from "@dqix/wire/menu";
import type { NativeList } from "@dqix/wire/picture";
import type { DisplayGhost } from "@dqix/wire/stream";
import type { PartyVitals } from "@dqix/wire/vitals";
import { type FlatPicture, WIDTH } from "../render/flat.ts";
import type { GameFont } from "../render/fonts.ts";
import { MenuWindows } from "../render/menu-windows.ts";
import { type ListLabel, Panel } from "../render/panel.ts";
import { previewStory, storyCanvas } from "../render/story.ts";
import { worldChart } from "../render/world-chart.ts";
import { HeldButtons, SpeechFont } from "./dialogue.ts";
import { MenuRepeat, predict, stepRow, wrap } from "./menu-choice.ts";
import { type MenuData, menuData } from "./menu-data.ts";
import { attributes, description, pageCount, slots, vitals } from "./menu-details.ts";
import { Equipment } from "./menu-equipment.ts";
import { MenuLooks } from "./menu-look.ts";
import type { MenuUpdate } from "./menu-stream.ts";
import { Shop } from "./merchant.ts";
import { Settings } from "./settings.ts";

export type Page =
  | "summary"
  | "merchant"
  | "root"
  | "items"
  | "important"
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
  | "gearDiscard"
  | "gearAgain"
  | "move"
  | "attributes"
  | "detail"
  | "spells"
  | "list"
  | "cast"
  | "misc"
  | "tactics"
  | "tactic";
export type Point = { x: number; y: number };
type Choice = MenuRequest["action"];
const pageChanges = {
  mapChoice: true,
  allocate: true,
  setVolume: true,
  setColour: true,
  setProfile: true,
  assignTrick: true,
} satisfies Record<PageAction["kind"], true>;
const changesPage = (action: Choice) => action.kind in pageChanges;

const back = 2,
  xButton = 1024,
  accept = 1,
  direction = 240;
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
  #bagSort = 0;
  canSort = false;
  readonly hasSelectPrompt: (list: NativeList, picture: FlatPicture) => boolean;
  #equipment = new Equipment();
  readonly buttons = new HeldButtons();
  #category = 0;
  #shop: Shop | undefined;
  #settings: Settings | undefined;
  #summary:
    | { page: FlatPicture; draw: ReturnType<typeof worldChart>; weight: number; start: number }
    | undefined;
  get window() {
    return this.#settings?.page;
  }
  get hideMessage() {
    return !!this.#shop && !this.#shop.greeting;
  }
  #repeat = new MenuRepeat();
  #message = "";
  // Buffer navigation from the native action request until its first game picture.
  #native = false;
  #nativeKeys: number[] = [];
  #retryOpen = false;
  #closingUntil = 0;
  #greeting = "";
  #deferred = 0;
  #press: (buttons: number, point?: Point, repeat?: boolean) => void = () => {};
  readonly looks: MenuLooks;
  actor: DisplayGhost | undefined;
  picture: FlatPicture | undefined;
  info: FlatPicture | undefined;
  party: PartyVitals | null = null;
  dirty = false;

  constructor(
    private rom: Rom,
    private font: GameFont,
    private send: (m: MenuRequest) => void,
    private sound: (offset: number) => void,
    private speech: GameFont = font,
  ) {
    this.looks = new MenuLooks(rom);
    this.#main = new Panel(rom, font);
    this.#other = new Panel(rom, font);
    // Native list headers reuse the bag's Select button. Only its white
    // lettering is shared across the different background palettes.
    this.#main.clear();
    this.#main.obj("data/ani/obj_tm.gp2", 4, 177, 4, 0, 0, 32, 16);
    const mask = Array.from({ length: 26 * 9 }, (_, i) => {
      const offset = Math.floor(i / 26) * WIDTH + (i % 26);
      return { at: 18 * WIDTH + 178 + offset, white: this.#main.picture.front[offset] === 0x3e3e3e };
    });
    // A popup can leave the prompt behind it. The list itself has its
    // first cursor in the left margin, unlike the inset action window.
    this.hasSelectPrompt = (list, p) =>
      (list.rows[0]?.[0] ?? WIDTH) < 16 &&
      mask.every(({ at, white }) => (((p.front[at] ?? 0) & 0xffffff) === 0x3e3e3e) === white);
  }
  get active() {
    return this.#stack.length > 0;
  }
  get memberDetails() {
    return (
      this.page === "detail" &&
      this.#index("attributes") !== (this.#state?.menu.members.filter((m) => m.selectable).length ?? 0)
    );
  }
  get page() {
    return this.#stack.at(-1);
  }
  #index(page: Page) {
    return this.#rows[page] ?? 0;
  }
  #push(page: Page, row = 0) {
    if (page === "detail") this.#category = 0;
    this.#stack.push(page);
    this.#rows[page] = row;
  }
  #pop() {
    this.#stack.pop();
    if (!this.active) this.#submit({ kind: "closeMenu" });
  }
  #submit(action: Choice) {
    if (action.kind === "closeMenu" && this.#queue.at(-1)?.kind === "openMenu") {
      this.#queue.pop();
      return;
    }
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
  receive(
    event: MenuUpdate,
    unanswered?: ReadonlyMap<number, { pressed: number; touch?: Point | undefined }>,
  ) {
    // A previous field frame can withdraw the offer while X is in flight.
    // The reply settles the newer revision. Keep the local page and queued B.
    if (event.type === "menuState" && !event.state && this.#pending?.action.kind === "openMenu") return;
    const old = this.#state;
    const state = event.state;
    if (event.type === "actionReply") {
      if (this.#pending?.id !== event.id) return;
      const { action } = this.#pending;
      this.#pending = undefined;
      if (action.kind === "openMenu" && !event.reason) this.#retryOpen = false;
      if (this.#shop) this.#shop.result(event.reason);
      else if (
        action.kind === "openMenu" &&
        event.reason === "stale" &&
        this.active &&
        !state?.open &&
        !this.#retryOpen
      ) {
        // A released B can leave a brief gap before the next field offer.
        this.#retryOpen = true;
        if (state) this.#queue.unshift(action);
        else {
          this.closingDialogue(performance.now());
          this.#deferred = xButton;
        }
      } else if (event.reason) {
        this.#nativeKeys.length = 0;
        this.#queue = [];
        if (this.active) this.#message = this.#data?.text(event.reason === "mp" ? 9007 : 9003) ?? "";
        else if (state?.open) this.#queue.push({ kind: "closeMenu" });
      } else if (action.kind === "sortGear" && state && old && slots[this.#index("slots")] === action.slot) {
        const selected = old.menu.wardrobe
          .find((w) => w.slot === action.slot)
          ?.stacks.find((s) => s.cell === this.#index("grid") - 1);
        const next = state.menu.wardrobe
          .find((w) => w.slot === action.slot)
          ?.stacks.find((s) => s.item === selected?.item);
        if (next) this.#rows.grid = next.cell + 1;
      } else if (action.kind === "use" || action.kind === "cast" || action.kind === "healAll") {
        const healed = state?.menu.members.flatMap((m) => {
          const before = old?.menu.members.find((v) => v.id === m.id);
          return before && before.hp < m.hp ? [`${m.name} +${m.hp - before.hp}`] : [];
        });
        if (this.active) this.#message = healed?.join("   ") ?? "";
      } else if (
        action.kind === "nativeColour" ||
        action.kind === "nativePage" ||
        action.kind === "nativeItem" ||
        action.kind === "nativeSpell"
      ) {
        this.#queue = [];
        // Only the classic server takes over drawing after native actions.
        this.#native = !old?.pages;
        if (!this.#native) this.#nativeKeys.length = 0;
      }
    }
    if (this.page === "important" && state && old) {
      const selected = old.menu.important[this.#index("important")];
      if (!state.menu.important.length) this.#pop();
      else if (selected) {
        const next = state.menu.important.findIndex((entry) => entry.item === selected.item);
        if (next >= 0) this.#rows.important = next;
      }
    }
    if (
      !state?.open ||
      !state.pages ||
      state.language !== old?.language ||
      event.type === "menuState" ||
      (this.window && "maps" in this.window && state.pages.maps !== old?.pages?.maps)
    )
      this.#settings = undefined;
    this.#state = state;
    if (state && old?.language !== state.language) this.#data = menuData(this.rom, state.language);
    if (state?.menu.shop && this.#data) {
      if (
        !this.#shop ||
        (event.type === "menuState" && !this.#shop.readingReceipt) ||
        old?.menu.shop?.id !== state.menu.shop.id ||
        old.language !== state.language
      ) {
        this.buttons.beginMenu();
        this.#shop = new Shop(
          this.rom,
          state.language,
          state.menu.shop.script,
          this.#data,
          this.speech,
          this.sound,
          (action) => this.#submit(action),
        );
        this.#stack = ["merchant"];
      }
    } else if (this.#shop) {
      this.#shop = undefined;
      this.#stack = [];
    }
    const afterInput = event.type === "menuState" && state?.open ? event.afterInput : undefined;
    if (afterInput !== undefined) {
      this.#native = false;
      this.buttons.beginMenu();
      this.#stack = ["root"];
    }
    if (this.#native) return;
    if (
      !state ||
      (!state.open &&
        !this.#queue.some((a) => a.kind === "openMenu") &&
        this.#pending?.action.kind !== "openMenu")
    ) {
      this.#stack = [];
      this.#message = "";
      if (!state) {
        this.#nativeKeys.length = 0;
        this.#queue = [];
      }
    }
    const key = state && performance.now() < this.#closingUntil ? this.#deferred : 0;
    if (state) this.#deferred = this.#closingUntil = 0;
    if (key === xButton && !state?.open && !this.#greeting) this.#open(this.#retryOpen);
    this.#flush();
    this.#render();
    if (afterInput !== undefined && unanswered) {
      // Replay every later edge in order. Even after B closes the root
      // a subsequent X in the same batch can open a fresh menu.
      for (const [number, { pressed, touch }] of unanswered) {
        if (number > afterInput) this.#edge(pressed, touch);
      }
    }
    if (key && this.#shop && this.#greeting) {
      this.#shop.press(key);
      this.#render();
    }
  }
  // Bridge the last line to the next menu. Repeated frames of one
  // merchant greeting must never extend the wait if no shop follows.
  closingDialogue(now: number, greeting = "") {
    if (greeting && (greeting === this.#greeting || this.#shop)) return;
    if (greeting !== this.#greeting || now >= this.#closingUntil) this.#deferred = 0;
    this.#greeting = greeting;
    this.#closingUntil = now + 400;
  }
  get #waitingForShop() {
    return !!this.#greeting && !this.#state && performance.now() < this.#closingUntil;
  }
  get ownsInput() {
    return !this.#native && (this.active || !!this.#pending || this.#waitingForShop);
  }
  #open(retry = false, summary = false) {
    this.#retryOpen = retry;
    this.buttons.beginMenu();
    this.#rows = {};
    this.#bagSort = 0;
    this.#equipment = new Equipment();
    this.#push(summary ? "summary" : "root");
    this.#submit({ kind: "openMenu" });
  }
  frame(now: number, native: boolean) {
    if (this.#native && (native || this.#state)) {
      this.#native = false;
      this.#stack = [];
      this.#render();
      const keys = this.#nativeKeys.splice(0);
      if (native && !this.#state) return keys;
    }
    if (!this.active) return;
    if (this.#summary) {
      const step = Math.floor((now - this.#summary.start) / 43) % 32;
      const weight = Math.min(16, 5 + Math.floor(Math.abs(16 - step) * 0.75));
      if (weight !== this.#summary.weight) {
        this.#summary.weight = weight;
        this.info = this.#summary.draw(weight);
        this.dirty = true;
      }
    }
    if (this.#settings?.animate(now)) this.#render();
    const held = this.buttons.held;
    if (this.actor && this.looks.turn(now, held & 768)) this.dirty = true;
    const key = held & direction;
    if (!key || this.#message || !this.#repeat.due(now)) return;
    this.#press(key, undefined, true);
    this.#render();
  }
  input(point?: Point) {
    return this.#edge(this.buttons.edges, this.buttons.tapped ? point : undefined);
  }
  #edge(pressed: number, tapped?: Point) {
    // Settings copy the room's values on open. Don't create a second draft
    // from old facts while the first change is queued or awaiting a reply.
    if ((this.#pending && changesPage(this.#pending.action)) || this.#queue.some(changesPage)) return true;
    if (
      this.#native ||
      this.#pending?.action.kind.startsWith("native") ||
      this.#queue.some((a) => a.kind.startsWith("native"))
    ) {
      // Never confirm an unseen native prompt.
      const keys = pressed & (back | direction);
      if (keys && this.#nativeKeys.length < 8) this.#nativeKeys.push(keys);
      return true;
    }
    if (!this.active) {
      if (this.#waitingForShop) {
        this.#deferred ||= pressed & (accept | back | xButton);
        return true;
      }
      if (!this.#state && pressed & xButton && performance.now() < this.#closingUntil) {
        this.#deferred = xButton;
        this.buttons.beginMenu();
        return true;
      }
      if (pressed & back) this.#deferred = 0;
      const summary = !!(pressed & 2048 && this.#state?.canRead);
      if (!this.#state || !(summary || pressed & xButton || (tapped && tapped.x >= 210 && tapped.y <= 42)))
        return !!this.#pending;
      this.#open(false, summary);
    } else if (this.page === "summary") {
      if (pressed & (2048 | back | accept) || tapped) this.#pop();
    } else if (!pressed && !tapped) return true;
    else if (this.#message) this.#message = "";
    else if (pressed & back && !this.#shop && !this.window) {
      if (this.page === "grid") this.sound(624);
      this.#pop();
    } else this.#press(pressed, tapped);
    this.#repeat.start(performance.now(), this.#shop ? 22 : 20);
    this.#render();
    return true;
  }
  #render() {
    this.canSort = false;
    this.actor = undefined;
    this.dirty = true;
    this.picture = this.info = undefined;
    this.party = null;
    const state = this.#state,
      d = this.#data;
    if (this.page !== "summary") this.#summary = undefined;
    if (!this.active || !state || !d) return;
    if (this.page === "summary") {
      const chart = state.pages?.chart,
        leader = state.menu.members[0];
      if (!state.open) return;
      if (chart && leader) {
        if (!this.#summary) {
          const face = new SpeechFont(this.rom.file("data/pack_lv5/fi_me.bin"), this.speech);
          const canvas = storyCanvas(this.rom, face, this.speech, chart.story);
          this.#summary = {
            draw: worldChart(this.rom, chart, leader),
            page: previewStory(canvas, [this.font, this.speech], false),
            start: performance.now(),
            weight: 16,
          };
        }
        this.picture = this.#summary.page;
        this.info = this.#summary.draw(this.#summary.weight);
        return;
      }
      this.#stack = ["root"];
    }
    if (this.#shop && state.menu.shop) {
      this.#main.clear();
      this.info = this.#shop.draw(state.menu, state.menu.shop, this.#main, this.#other);
      this.picture = this.#main.finish();
      this.#press = this.#shop.press;
      return;
    }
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
    this.canSort = this.page === "grid";
    this.#draw(menu, d, p);
    const settings = this.#settings,
      pages = state.pages;
    if (settings?.page && pages) {
      this.canSort = "maps" in settings.page;
      this.info = settings.draw(p, menu, pages);
      this.#press = (key, point) => settings.press(menu, pages, key, point);
    }
    if (this.#message) {
      this.canSort = false;
      p.window(8, 136, 240, 48);
      p.wrap(16, 144, 222, 3, this.#message);
    }
    this.picture = p.finish();
  }
  #draw(menu: Menu, d: MenuData, p: Panel) {
    const page = this.page;
    const { standard: s, text: t } = d;
    const own = menu.members.filter((m) => m.selectable);
    // GetPartyMemberTextColor uses inclusive thresholds at 8% and 25%.
    const names = own.map(({ name, hp, hpMax }) => {
      const ratio = hp / hpMax;
      const ink = !hp ? 0x00003e : ratio <= 0.08 ? 0x0c1c3e : ratio <= 0.25 ? 0x00303e : undefined;
      return { text: name, ink };
    });
    const row = (name: Page) => this.#index(name);
    const has = (name: Page) => this.#stack.includes(name);
    const push = (
      name: Page,
      index = ["holders", "misc", "equip", "attributes", "spells", "tactics", "item", "transfer"].includes(
        name,
      )
        ? row(name)
        : 0,
    ) => this.#push(name, index);
    const native = (choice: NativeChoice) => {
      const state = this.#state;
      if (state?.pages && (choice.kind === "nativePage" || choice.kind === "nativeColour")) {
        this.#settings ??= new Settings(
          new MenuWindows(this.rom, this.font, state.language),
          state.language,
          d,
          this.#other,
          (a) => this.#submit(a),
        );
        if (this.#settings.open(choice, menu, state.pages)) return;
      }
      this.#submit(choice);
    };
    const pick = (
      name: Page,
      n: number,
      x: number,
      y: number,
      width: number,
      go: ((i: number) => void) | undefined,
      step = 13,
      size = n,
      side?: (dx: number, repeat: boolean) => void,
      labels?: string[],
    ) => {
      const i = Math.min(row(name), Math.max(0, n - 1));
      this.#rows[name] = i;
      if (name !== page || !n) return;
      const confirm = () => {
        if (!go) return;
        this.sound(324);
        go(i);
      };
      this.#press = (keys, point, repeat = false) => {
        if (name === "tactics" && point && point.y >= y && point.y < y + 5 * step) {
          // The last row is drawn below four party slots, including empty ones.
          const line = Math.floor((point.y - y) / step);
          if (line === 4) point = { x: point.x, y: y + (n - 1) * step };
          else if (line >= n - 1) return;
          const column = point.x < 158 ? 0 : point.x < 207 ? 1 : 2;
          if (column !== this.#column) {
            this.#column = column;
            this.#rows.tactics = Math.floor((point.y - y) / step);
            return;
          }
        }
        const dx = keys & 16 ? 1 : keys & 32 ? -1 : 0;
        const dy = keys & 64 ? -1 : keys & 128 ? 1 : 0;
        if (point) {
          if (point.x < x - 6 || point.x >= x + width || point.y < y) return;
          const line = Math.floor((point.y - y) / step);
          if (line >= size) {
            // Only the two corner tiles at either end of the footer turn pages.
            if (size < n && point.y < y + step * size + 16 && point.x >= x) {
              if (point.x < x + 16) this.#press(32);
              else if (point.x >= x + width - 16) this.#press(16);
            }
            return;
          }
          const target = i - (i % size) + line;
          if (target >= n) return;
          if (labels) {
            const dx = point.x - x - 12;
            if ((point.y - y) % step >= 12 || dx < 0 || dx >= p.width(labels[target] ?? "")) return;
          }
          if (target === i) confirm();
          else this.#rows[name] = target;
        } else if (dx && side) side(dx, repeat);
        else if (dx && size < n)
          this.#rows[name] = Math.min(
            n - 1,
            wrap(Math.floor(i / size) + dx, Math.ceil(n / size)) * size + (i % size),
          );
        else if (dy) {
          const start = i - (i % size);
          this.#rows[name] = start + stepRow(i % size, dy, Math.min(size, n - start), repeat);
        } else if (keys & 0x601) confirm();
      };
    };
    const list = (
      name: Page,
      x: number,
      y: number,
      w: number,
      title: string,
      labels: ListLabel[],
      go: (i: number) => void,
      step = 13,
    ) => {
      pick(name, labels.length, x, y + (title ? 25 : 3), w, go, step);
      p.list(x, y, w, labels, row(name), title, step, name !== page, name === "items" ? 7 : 5);
    };
    const gold = () => {
      p.window(168, 168, 80, 16);
      p.number(241, 170, menu.gold + d.label(35));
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
        if (i === row("root")) p.cursor(x - 16, y, page !== "root");
      }
      if (page === "root") {
        this.#press = (keys, point, repeat = false) => {
          const i = row("root");
          if (point) {
            if (point.x < 6 || point.x > 160 || point.y < 10 || point.y >= 52) return;
            const target = (point.x >= 74 ? 3 : 0) + Math.floor((point.y - 10) / 14);
            if (target !== i) {
              this.#rows.root = target;
              return;
            }
          } else if (keys & 48) {
            this.#rows.root = 3 * stepRow(Math.floor(i / 3), keys & 16 ? 1 : -1, 2, repeat) + (i % 3);
            return;
          } else if (keys & 192) {
            this.#rows.root = i - (i % 3) + stepRow(i % 3, keys & 128 ? 1 : -1, 3, repeat);
            return;
          } else if (!(keys & 0x601)) return;
          this.sound(324);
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
      else {
        const view = this.#equipment.draw(menu, own, d, p, this.#other, {
          page,
          row,
          rows: this.#rows,
          push,
          pop: () => this.#pop(),
          sound: this.sound,
          submit: (action) => this.#submit(action),
          portrait: (member, piece) => this.#portrait(member, d, p, piece),
          message: (text) => {
            this.#message = text;
          },
          stopRepeat: () => this.buttons.beginMenu(),
          rotate: (step) => {
            this.looks.rotate(step);
          },
        });
        if (view) {
          this.info = view.info;
          this.#press = view.press;
        }
      }
      return;
    }
    if (has("attributes")) {
      list("attributes", 8, 8, 72, s(19), [...names, s(26)], () => push("detail"));
      if (page === "detail") this.#stats(menu, own, d, p);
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
          null,
          "call",
        ] as const;
        const ids = [0, 1, ...(menu.skills ? [2] : []), 3, 4, 5, ...(menu.callToArms ? [8] : [])];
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
          if (this.#column === 2) native({ kind: "nativeColour", member: m.id });
        },
        13,
        own.length + 1,
        (dx, repeat) => {
          this.#column = stepRow(this.#column, dx, 3, repeat);
        },
      );
      p.window(8, 8, 240, 88);
      p.text(113, 11, t(4002));
      p.rect(10, 23, 236, 1, 0x3e3e3e);
      own.forEach((member, i) => {
        const y = 29 + 13 * i;
        p.text(12, y, member.name, 52, names[i]?.ink);
        p.text(82, y, t(4252 + (member.tactic ?? -1)), 88);
        p.obj(
          "data/ani/obj_tm.gp2",
          d.equipmentBackground,
          member.row === "front" ? 109 : 113,
          8,
          176,
          y,
          32,
          8,
        );
        p.obj("data/ani/obj_tm.gp2", d.equipmentBackground, 137, 9 + member.id, 218, y, 32, 8, member.colour);
      });
      p.text(82, 82, t(4602));
      p.cursor(
        m ? ([66, 160, 204][this.#column] ?? 66) : 66,
        m ? 29 + 13 * row("tactics") : 82,
        page !== "tactics",
      );
      if (m) {
        vitals(m, d, p);
        p.window(136, 96, 112, 88);
        p.wrap(142, 104, 101, 6, t(4030 + this.#column));
        if (page === "tactic") {
          p.dimText();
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
    const categories = entries(menu.maps ? 3 : 2, (i) => t(1002 + i));
    // The category window is sized to its localized labels in whole tiles.
    const categoryWidth = Math.ceil((Math.max(...categories.map((s) => p.width(s))) + 16) / 8) * 8;
    const pages = (name: "held" | "list" | "important", labels: string[], go?: (i: number) => void) => {
      const w = name === "list" ? 128 : 144;
      const x = name === "important" ? 8 + categoryWidth : 96;
      const preview = name === "held" && has("transfer");
      if (!preview) pick(name, labels.length, x, 16, w, go, 13, 8, undefined, labels);
      const index = preview ? 0 : row(name),
        start = index - (index % 8);
      p.window(x, 8, w, 128);
      labels.slice(start, start + 8).forEach((label, i) => {
        p.text(x + 12, 16 + i * 13, label, w - 22, name === page ? undefined : dim);
      });
      if (has(name) && !preview) p.cursor(x - 4, 16 + (index % 8) * 13, page !== name);
      if (labels.length > 8) {
        p.pageArrows(x + 5, x + w - 14, 126);
        const count = `${1 + start / 8}/${Math.ceil(labels.length / 8)}`;
        p.text(x + ((w + 1 - p.width(count)) >> 1), 123, count);
      }
    };
    if (has("spells")) {
      list("spells", 8, 8, 88, s(20), names, (i) => {
        if (own[i]?.actions.length) push("list");
        else this.#message = t(9006).replace("<DEF_ART_ACTOR>", own[i]?.name ?? "");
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
    if (page !== "held" || own[row("holders")]) gold();
    list(
      "items",
      8,
      8,
      categoryWidth,
      t(1000),
      categories,
      (i) => {
        if (i === 2) return native({ kind: "nativePage", page: "maps" });
        const category = i ? "important" : "everyday";
        if (category !== menu.lastItems) this.#submit({ kind: "itemCategory", page: category });
        if (!i) push("holders");
        else if (menu.important.length) push("important");
        else this.#message = t(9109);
      },
      16,
    );
    if (page === "items") return;
    if (page === "important") {
      pages(
        "important",
        menu.important.map((h) => d.item(h.item)),
      );
      const index = row("important");
      const start = index - (index % 8);
      menu.important.slice(start, start + 8).forEach((h, i) => {
        p.number(8 + categoryWidth + 139, 16 + i * 13, h.count);
      });
      const stack = menu.important[index];
      if (stack) this.info = description(this.#other, d, stack.item, undefined, undefined, 0, stack);
      return;
    }
    list("holders", 8, 32, 88, t(1100), [...names, t(1101), t(1102)], (i) => {
      if (i > own.length) push("organise");
      else if ((own[i]?.held ?? menu.bag).length) push("held");
      else this.#message = own[i] ? t(9050).replace("<DEF_ART_ACTOR>", own[i]?.name ?? "") : t(9065);
    });
    const yes = (name: Page, prompt: string, go: () => void) => {
      p.window(0, 116, 256, 76);
      p.wrap(14, 127, 224, 4, prompt);
      list(name, 212, 72, 44, "", [s(27), s(28)], (i) => (i ? this.#pop() : go()));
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
    const previewOwner = has("transfer") ? own[row("transfer")] : owner;
    pages(
      "held",
      (previewOwner?.held ?? menu.bag).map((h) => d.item(h.item)),
      () => {
        // Using or transferring an item can put a different item under the cursor.
        const changesItems = (action: Choice) => action.kind === "transfer" || action.kind === "use";
        if (this.#pending && changesItems(this.#pending.action)) return;
        if (!this.#queue.some(changesItems)) push("item", row("item"));
      },
    );
    if (!previewOwner) {
      const offset = has("transfer") ? 0 : row("held") - (row("held") % 8);
      menu.bag.slice(offset, offset + 8).forEach((h, i) => {
        p.number(235, 16 + i * 13, h.count);
      });
    }
    if (page === "holders") return;
    const item = held[row("held")];
    if (!item) return;
    const from: Source =
      owner && "index" in item
        ? { member: owner.id, index: item.index, item: item.item }
        : { member: "bag", item: item.item };
    this.info = description(this.#other, d, item.item, undefined, undefined, 0, item);
    if (page === "held") {
      if (!owner) {
        this.canSort = true;
        p.window(172, 152, 80, 32);
        const hint = (tile: number, x: number, w = 32) => {
          p.obj("data/ani/obj_tm.gp2", d.equipmentBackground, tile, 4, x, 157, w, 16);
        };
        hint(177, 175);
        hint(185, 207);
        hint(193, 239, 8);
        const order = this.#bagSort ? (this.#bagSort % 2 ? 211 : 203) : 195;
        p.obj("data/ani/obj_tm.gp2", d.equipmentBackground, order, 2, 180, 172, 32, 8);
        p.obj("data/ani/obj_tm.gp2", d.equipmentBackground, order + 4, 2, 212, 172, 32, 8);
        p.rect(175, 168, 74, 1, 0x3e3e3e);
        const select = this.#press;
        this.#press = (keys, point, repeat) => {
          if (keys & 2052 || (point && point.y >= 152 && point.x >= 172)) {
            this.#submit({ kind: "sortBag", by: this.#bagSort++ % 2 ? "name" : "type" });
            this.#rows.held = 0;
          } else select(keys, point, repeat);
        };
      }
      return;
    }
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
      yes(page, d.prompt(t(page === "again" ? 9063 : 9061), item.item), () => {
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
        else push("replace", m.held.length % 8);
      });
      const m = own[row("transfer")];
      if (m && page === "replace")
        list(
          "replace",
          96,
          8,
          144,
          m.name,
          [...m.held.map((h) => d.item(h.item)), ...(m.held.length < 8 ? [""] : [])],
          (i) => move(m, i),
        );
    }
  }

  #stats(menu: Menu, members: Member[], d: MenuData, p: Panel) {
    const row = this.#index("attributes");
    const m = members[row];
    const other = this.#other;
    attributes(
      menu,
      members,
      m,
      d,
      p,
      other,
      () => {
        if (m) this.#portrait(m, d, p);
      },
      this.#category,
      this.#index("detail"),
    );
    this.info = other.finish();
    this.#press = (keys, point) => {
      if (keys & 768 || (point && point.x < 128)) {
        this.looks.rotate(keys & 512 || (point && point.x < 64) ? -1 : 1);
      } else if (m && keys & 2048) {
        this.sound(324);
        this.#rows.attributes = wrap(row + 1, members.length);
        this.#rows.detail = 0;
      } else if (m && keys & 48) {
        this.#rows.detail = wrap(this.#index("detail") + (keys & 32 ? -1 : 1), pageCount(m, this.#category));
      } else if (m && (keys & 0x401 || point)) {
        this.sound(324);
        this.#category = wrap(this.#category + 1, 5);
        if (this.#category !== 1) this.#rows.detail = 0;
      }
    };
  }
  #portrait(m: Member, d: MenuData, p: Panel, piece: Piece = null) {
    this.actor = this.looks.show(m, piece);
    if (this.actor) p.model(0, 0, 128, 165, 0x051122);
    const y = this.page === "detail" ? 172 : 158;
    p.window(3, y, 121, 18, 0x080808);
    p.text(16, y + 4, m.name, 48);
    p.vocation(m.vocation, 63, y + 1);
    p.text(79, y + 4, `${d.equip(600)} ${m.level}`);
  }
}
