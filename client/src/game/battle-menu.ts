import type { Rom } from "@dqix/rom/rom";
import type { BattleMove, BattlePrompt, BattleRequest } from "@dqix/wire/battle";
import type { MenuRequest } from "@dqix/wire/menu";
import type { ActionReply } from "@dqix/wire/messages";
import type { FlatPicture } from "../render/flat.ts";
import type { GameFont } from "../render/fonts.ts";
import { Panel, tint } from "../render/panel.ts";
import { BattleMisc } from "./battle-misc.ts";
import { BattlePlan, cancel, confirm } from "./battle-plan.ts";
import type { HeldButtons } from "./dialogue.ts";
import type { Point } from "./field-menu.ts";
import { MenuRepeat } from "./menu-choice.ts";
import { type MenuData, menuData } from "./menu-data.ts";

const opener = { fight: 30000, flee: 30001, examine: 30002, misc: 30003 };
const white = 0x3e3e3e,
  dim = 0x242424;
type Rect = Point & { w: number; h: number };
type Arrow = { x: number; y: number; tile: number; active: boolean };
export type BattleWindows =
  | { mode: "waiting" }
  | {
      picture: FlatPicture;
      bounds: Rect;
      arrows: Arrow[];
      mode: "command" | "joint";
    };
function shade(rgb: number, colour: number) {
  let result = 0;
  for (let shift = 0; shift < 24; shift += 8)
    result |= Math.round((((rgb >> shift) & 63) * ((colour >> shift) & 63)) / 62) << shift;
  return result;
}

export class BattleMenu {
  private panel: Panel;
  private data: MenuData | undefined;
  private language = 0;
  private plan: BattlePlan | undefined;
  private misc: BattleMisc | undefined;
  private pending: string | undefined;
  private examination: string[] = [];
  private repeat = new MenuRepeat();
  private hits: (Rect & { row: number })[] = [];
  windows: BattleWindows | undefined;
  dirty = false;
  constructor(
    private rom: Rom,
    font: GameFont,
    private buttons: HeldButtons,
    private send: (request: BattleRequest | MenuRequest) => void,
    private sound: () => void,
  ) {
    this.panel = new Panel(rom, font);
  }
  get ownsInput() {
    return !!this.plan;
  }
  get position() {
    return this.misc?.row ?? this.plan?.position;
  }
  get partyCommand() {
    const p = this.plan;
    return !this.misc && !this.examination.length && p?.page === "party"
      ? p.prompt.commands[p.root]
      : undefined;
  }
  get member() {
    return this.plan?.page === "sent" || this.plan?.page === "party" ? undefined : this.plan?.member?.id;
  }
  // A reconnect can start on the waiting panels, without a local prompt.
  private load(language: number) {
    if (this.language !== language || !this.data) {
      this.language = language;
      this.data = menuData(this.rom, language);
    }
    return this.data;
  }
  waitingLabel(language: number) {
    return this.load(language).battle(30030);
  }
  // Room updates can repeat a prompt while another player makes a choice.
  refresh(prompt: BattlePrompt | null) {
    if (prompt && prompt.revision === this.plan?.prompt.revision) return;
    if (this.misc && this.plan && prompt?.commands.includes("misc") && prompt.members.some((m) => m.setup)) {
      this.misc.update(prompt);
      this.plan.prompt = prompt;
      this.plan.root = prompt.commands.indexOf("misc");
      this.pending = undefined;
      return this.draw();
    }
    this.show(prompt);
  }
  reply(reply: ActionReply) {
    if (reply.id !== this.pending) return false;
    if (reply.reason || reply.examination) this.pending = undefined;
    if (reply.examination) {
      this.examination = reply.examination;
      this.draw();
    }
    return true;
  }
  show(prompt: BattlePrompt | null) {
    this.pending = undefined;
    this.misc = undefined;
    this.examination = [];
    this.plan = prompt ? new BattlePlan(prompt) : undefined;
    this.windows = undefined;
    this.dirty = true;
    if (!prompt) return;
    this.buttons.beginMenu();
    this.load(prompt.language);
    this.draw();
  }
  frame(now: number) {
    const keys = this.buttons.held & 240;
    if (!this.plan || !keys || this.plan.page === "sent" || !this.repeat.due(now)) return;
    this.press(keys, true);
  }
  input(point: Point | undefined, touch: boolean, now = performance.now()) {
    const p = this.plan;
    if (!p) return false;
    if (this.pending) return true;
    let keys = this.buttons.edges;
    if (p.page === "sent") return !(keys & cancel || touch);
    if (this.buttons.tapped && touch) {
      const hit =
        point &&
        this.hits.findLast(
          (h) => point.x >= h.x && point.y >= h.y && point.x < h.x + h.w && point.y < h.y + h.h,
        );
      if (!hit) return true;
      if (hit.row < 0) keys = hit.row === -1 ? 32 : 16;
      else if (hit.row !== this.position) {
        if (this.misc) this.misc.row = hit.row;
        else p.select(hit.row);
        this.draw();
        return true;
      } else keys = confirm;
    }
    if (keys & (240 | cancel | confirm)) {
      // Group selection is half as fast as moving between individual monsters.
      if (p.page === "target" && p.enemy && keys & 192) this.repeat.start(now, 40, 20);
      else this.repeat.start(now);
      this.press(keys);
    }
    return true;
  }
  private press(keys: number, repeat = false) {
    const p = this.plan;
    if (!p) return;
    if (this.pending) return;
    if (this.examination.length) {
      if (keys & cancel) this.examination = [];
      else if (keys & confirm) this.examination.shift();
      return this.draw();
    }
    if (this.partyCommand === "examine" && keys & confirm && p.prompt.members.some((m) => m.setup)) {
      this.pending = crypto.randomUUID();
      this.sound();
      this.send({ type: "battleMenu", page: "examine", id: this.pending, revision: p.prompt.revision });
      return;
    }
    if (this.misc) {
      const action = this.misc.press(keys, repeat);
      if (action === "close") this.misc = undefined;
      else if (action) {
        this.pending = crypto.randomUUID();
        const base = { id: this.pending, revision: p.prompt.revision };
        this.send(
          action.kind === "groupTactic"
            ? { type: "battleMenu", page: "misc", tactic: action.tactic, ...base }
            : { type: "menu", action, ...base },
        );
      }
      if (keys & confirm) this.sound();
      return this.draw();
    }
    if (
      this.partyCommand === "misc" &&
      keys & confirm &&
      this.data &&
      p.prompt.members.some((m) => m.setup)
    ) {
      this.misc = new BattleMisc(this.data, p.prompt);
      this.sound();
      return this.draw();
    }
    const before = p.position,
      page = p.page,
      member = p.chosen.length,
      error = p.error;
    const request = p.press(keys, repeat);
    if (request) {
      this.send(request);
      // The next press already belongs to Misc or Examine, even in flight.
      if (request.type === "battleMenu") return this.show(null);
    }
    if (member === p.chosen.length && before === p.position && page === p.page && error === p.error) return;
    // The native selector plays its own confirm when it accepts the round.
    if (!request && !error && keys & confirm) this.sound();
    this.draw();
  }
  private draw() {
    const p = this.plan,
      d = this.data,
      w = this.panel;
    if (!p || !d) return;
    this.dirty = true;
    this.hits = [];
    if (p.page === "sent") {
      this.windows = { mode: "waiting" };
      return;
    }
    w.clear(false);
    // Keep the native window coordinates. The renderer crops them to the
    // command area and inverts that transform for the pen.
    let left = 256,
      top = 192,
      right = 0,
      bottom = 0;
    const box = (x: number, y: number, width: number, h: number) => {
      left = Math.min(left, x);
      top = Math.min(top, y);
      right = Math.max(right, x + width);
      bottom = Math.max(bottom, y + h);
      w.window(x, y, width, h, 0x0c0c0c);
    };
    const hit = (row: number, x: number, y: number, width: number, h: number) =>
      this.hits.push({ row, x, y, w: width, h });
    const center = (x: number, y: number, width: number, text: string) =>
      w.text(x + Math.max(0, Math.floor((width - w.width(text)) / 2)), y, text, width);
    const target = p.page === "target";
    const list = p.page === "list" || (target && p.kind !== "attack");
    const line = this.examination[0];
    if (line !== undefined) {
      box(6, 8, 244, 60);
      w.wrap(14, 16, 228, 3, line, white, 14);
      hit(p.position, 6, 8, 244, 60);
    } else if (this.misc) {
      const menu = this.misc;
      const rows = menu.rows;
      const start = Math.floor(menu.row / menu.perPage) * menu.perPage;
      const list = rows.slice(start, start + menu.perPage);
      const pages = Math.ceil(rows.length / menu.perPage);
      const columns = menu.grid ? 2 : 1;
      const height = 14 * Math.ceil(list.length / columns) + 14 + (pages > 1 ? 14 : 0);
      const width = menu.grid
        ? 216
        : list.some((r) => r.value)
          ? 192
          : Math.min(176, Math.max(80, ...list.map((r) => w.width(r.name) + 38)));
      const x = Math.min(80, 256 - width),
        y = 8,
        cell = Math.floor(width / columns);
      box(x, y, width, height);
      list.forEach((r, i) => {
        const col = menu.grid ? Math.floor(i / 3) : 0;
        const left = x + cell * col;
        const top = y + 7 + 14 * (menu.grid ? i % 3 : i);
        if (menu.row === start + i) w.cursor(left - 4, top);
        if (r.worn) w.icon("data/ani/spr_eq.pac", left + 17, top + 3, 1, d.equippedMark);
        const inset = r.item !== undefined ? 27 : 13;
        w.text(left + inset, top, r.name, r.value ? 68 : cell - inset - 4);
        if (r.value) w.text(left + 84, top, r.value, cell - 90);
        hit(start + i, left, top - 2, cell, 14);
      });
      if (pages > 1) {
        center(x, y + height - 16, width, `${1 + start / menu.perPage}/${pages}`);
        w.pageArrows(x + 9, x + width - 6, y + height - 10);
        hit(-1, x, y + height - 17, width / 2, 17);
        hit(-2, x + width / 2, y + height - 17, width / 2, 17);
      }
      const item = rows[menu.row]?.item;
      if (menu.notice || item) {
        const top = y + height;
        box(56, top, 200, 58);
        w.wrap(65, top + 7, 182, 3, menu.notice || d.itemDescription(item ?? 0), white, 14);
        if (menu.notice) {
          this.hits = [];
          hit(menu.row, 56, top, 200, 58);
        }
      }
    } else if (p.page === "party") {
      const labels = p.prompt.commands.map((k) => d.battle(opener[k]));
      const width = Math.max(64, ...labels.map((t) => Math.ceil((w.width(t) + 18) / 8) * 8));
      box(72, 8, width, 56);
      labels.forEach((text, i) => {
        w.text(84, 14 + i * 11, text, width - 16);
        if (i === p.root) w.cursor(68, 14 + i * 11);
        hit(i, 72, 8 + i * 12, width, 14);
      });
    } else {
      if (!p.joint) {
        box(72, 8, 136, 56);
        for (let i = 0; i < 6; i++) {
          const x = i < 3 ? 84 : 141,
            y = 17 + (i % 3) * 14;
          w.text(
            x,
            y,
            d.battle(30004 + i),
            i < 3 ? 56 : 64,
            i === 5 && p.member?.coup?.disabled ? 0x171717 : white,
          );
          if (i === p.command) w.cursor(x - 16, y, p.page !== "member");
          if (p.page === "member") hit(i, x - 12, y - 3, i < 3 ? 57 : 75, 14);
        }
        if (p.page !== "member" && !list) w.dimWindow();
      }
      if (list || p.joint) {
        if (!target && !p.joint) w.dimWindow();
        const item = !p.joint && p.kind === "item",
          coup = !p.joint && p.kind === "coup";
        const x = p.joint ? 40 : item ? 112 : 128,
          width = p.joint ? 176 : item ? 144 : 128;
        const visible = p.visible,
          number = Math.floor(p.slot / 4),
          paged = p.pages > 1 && !p.joint;
        const height = p.joint ? 24 + 14 * visible.length : coup ? 24 : 72;
        box(x, 0, width, height);
        if (p.joint) {
          center(x, 5, width, d.battle(33));
          w.rect(x + 2, 17, width - 4, 1, white);
        }
        visible.forEach((index, i) => {
          const move = p.list[index];
          if (!move) return;
          const text = item ? d.item(move.id) : !move.id ? d.battle(31) : d.skill(move.id);
          const y = p.joint ? 21 + i * 14 : 8 + i * 12;
          w.text(
            x + (item ? 20 : 12),
            y,
            text,
            width - (item ? 24 : 16),
            move.disabled === "equipment" ? dim : white,
          );
          if (index === p.row) w.cursor(x - 4, y, target);
          if (!target) hit(index, x, y - 3, width, p.joint ? 14 : 12);
        });
        if (paged) {
          center(x, 59, width, `${number + 1}/${p.pages}`);
          w.pageArrows(x + 9, x + width - 6, 64);
          if (!target) {
            hit(-1, x, 55, width / 2, 17);
            hit(-2, x + width / 2, 55, width / 2, 17);
          }
        }
        const move = p.selected;
        if (target) w.dimWindow();
        else if (move) {
          const y = height;
          const start = p.joint ? x : item || coup || p.kind === "spell" ? 128 : 120;
          const width = p.joint ? 176 : 256 - start;
          box(start, y, width, p.joint ? 56 : item ? 64 : 80);
          const text = item
            ? d.itemDescription(move.id)
            : move.id
              ? d.actionDescription(move.id).replaceAll("[-]", "")
              : d.battle(32);
          const inset = p.joint ? 12 : 6;
          w.wrap(start + inset, y + 6, width - 2 * inset, p.joint ? 3 : 4, text, white, 14);
          if (coup || move.mp !== undefined || move.gold !== undefined) {
            w.rect(start + 2, y + 64, width - 4, 1, white);
            center(
              start,
              y + 65,
              width,
              move.gold === undefined ? `${move.mp ?? 0}/${p.member?.mp}` : String(move.gold),
            );
          }
        }
      }
      if (target) {
        if (p.enemy) {
          const groups = new Set(p.prompt.enemies.map((e) => e.group));
          const selected = p.prompt.enemies[p.target];
          const x = list ? 120 : 112;
          box(x, 0, 136, 8 + 16 * groups.size);
          let i = 0;
          for (const group of groups) {
            const rows = p.prompt.enemies.filter((e) => e.group === group);
            const current = selected && rows.includes(selected),
              enemy = current ? selected : rows[0];
            if (!enemy) continue;
            const y = 7 + 16 * i++;
            w.text(
              x + 12,
              y,
              enemy.name.replace(/^[a-z]/, (s) => s.toUpperCase()),
              102,
            );
            w.number(x + 130, y, `<x> ${rows.length}`);
            if (current) w.cursor(x - 4, y);
            hit(current ? enemy.slot : (rows[0]?.slot ?? 0), x, y - 5, 136, 16);
          }
        } else {
          const ids = p.targets;
          box(160, 0, 96, Math.ceil((ids.length * 11 + 8) / 8) * 8);
          ids.forEach((id, i) => {
            const y = 6 + i * 11;
            w.text(
              172,
              y,
              p.prompt.members.find((m) => m.id === id)?.name ?? "",
              80,
              p.selected?.targets?.includes(id) ? white : dim,
            );
            if (i === p.target) w.cursor(156, y);
            hit(i, 160, y - 4, 96, 12);
          });
        }
      }
      if (p.error) {
        this.hits = [];
        hit(p.position, 88, 64, 160, 52);
        box(88, 64, 160, 52);
        const text = d
          .battle(p.error)
          .replace("<Cap><DEF_ART_ACTOR>", p.member?.name ?? "")
          .replace("<str_2>", d.battle(p.kind === "spell" ? 30021 : 30022));
        w.wrap(96, 70, 144, 3, text);
      }
    }
    const arrows: Arrow[] = [];
    // The spare strip below the windows holds the tinted ROM sprites.
    // Place them at world scale, separately from the scaled command box.
    const mark = (member: number, move: BattleMove | undefined, id: number | undefined, active: boolean) => {
      if (!move || !["enemy", "group", "allEnemies"].includes(move.scope)) return;
      const source = p.prompt.members.find((m) => m.id === member);
      if (!source) return;
      const colour = tint(source.colour),
        slot = source.id + (active ? 4 : 0);
      const group = p.prompt.enemies.find((e) => e.id === id)?.group;
      for (const e of p.prompt.enemies) {
        if (move.scope !== "allEnemies" && !(move.scope === "group" && e.group === group) && e.id !== id)
          continue;
        w.icon("data/bin/btarc.nsarc", 8 + 16 * slot, 180, 1, active ? 27 : 28, (rgb) => shade(rgb, colour));
        arrows.push({
          x: e.x,
          y: e.y - (active ? (move.scope === "group" && id === e.id ? 29 : 21) : 24),
          tile: slot,
          active,
        });
      }
    };
    if (!p.joint) {
      for (const c of p.chosen) {
        const m = p.prompt.members.find((m) => m.id === c.member);
        if (!m) continue;
        const move =
          c.kind === "item"
            ? m.items.find((i) => i.slot === c.slot)
            : c.kind === "spell"
              ? m.spells.find((i) => i.id === c.id)
              : c.kind === "ability"
                ? m.abilities.find((i) => i.id === c.id)
                : m[c.kind];
        mark(m.id, move, c.target ?? p.prompt.enemies[0]?.id, false);
      }
    }
    if (target && p.enemy && p.member) mark(p.member.id, p.selected, p.targets[p.target], true);
    const picture = w.finish();
    for (let i = 0; i < picture.layers.length; i++)
      if (picture.order[i] !== 191) picture.layers[i] = (picture.layers[i] ?? 0) | 64;
    const bounds = { x: left, y: top, w: right - left, h: bottom - top };
    this.windows = {
      picture,
      bounds,
      arrows,
      mode: p.page === "joint" ? "joint" : "command",
    };
  }
}
