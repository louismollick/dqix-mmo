import type { BattleChange, BattlePrompt, BattleSetup, GroupTactic } from "@dqix/wire/battle";
import { tactics } from "@dqix/wire/menu";
import { cancel, confirm } from "./battle-plan.ts";
import { stepRow } from "./menu-choice.ts";
import type { MenuData } from "./menu-data.ts";

type Page = "misc" | "tactics" | "tactic" | "member" | "types" | "weapon" | "lineup";
type Member = { id: number; name: string; setup: BattleSetup };
type Row = { name: string; value?: string; item?: number; worn?: boolean };

// Each page remembers its cursor when backing out. Choices and equipment
// are renewed by the server, including after a weapon is put back in the bag.
export class BattleMisc {
  private path: Page[] = ["misc"];
  private cursor: Record<Page, number> = {
    misc: 0,
    tactics: 0,
    tactic: 0,
    member: 0,
    types: 0,
    weapon: 0,
    lineup: 0,
  };
  private own: Member[] = [];
  notice = "";
  constructor(
    private data: MenuData,
    prompt: BattlePrompt,
  ) {
    this.update(prompt);
  }
  update(prompt: BattlePrompt) {
    this.own = prompt.members.flatMap(({ id, name, setup }) => (setup ? [{ id, name, setup }] : []));
    if (!this.member && this.page !== "misc" && !this.group) this.path = ["misc"];
    this.row = Math.min(this.row, Math.max(0, this.rows.length - 1));
  }
  get page() {
    return this.path.at(-1) ?? "misc";
  }
  get row() {
    return this.cursor[this.page];
  }
  set row(value: number) {
    this.cursor[this.page] = value;
  }
  get grid() {
    return this.page === "tactic";
  }
  get perPage() {
    return this.page === "types" || this.page === "weapon" ? 4 : 6;
  }
  private get companions() {
    return this.own.filter((m) => m.setup.tactic !== null);
  }
  private get group() {
    return (
      (this.page === "tactics" || this.grid) &&
      this.companions.length > 0 &&
      this.cursor.tactics === this.companions.length
    );
  }
  private get member() {
    if (this.page === "tactics" || this.grid) return this.companions[this.cursor.tactics];
    return this.own[this.page === "lineup" ? this.cursor.lineup : this.cursor.member];
  }
  private type(item: number) {
    return this.data.kind(item).subcategory;
  }
  private get types() {
    return [...new Set(this.member?.setup.weapons.map((id) => this.type(id)))].sort((a, b) => a - b);
  }
  get rows(): Row[] {
    const d = this.data;
    switch (this.page) {
      case "misc":
        return [0, 1, 2].map((i) => ({ name: d.battle(30010 + i) }));
      case "tactics":
        return this.companions.length
          ? [
              ...this.companions.map((m) => ({
                name: m.name,
                value: d.battle(30014 + (m.setup.tactic ?? 0)),
              })),
              { name: d.standard(26) },
            ]
          : [];
      case "tactic":
        return tactics.map((t) => ({ name: d.battle(30014 + t) }));
      case "lineup":
        return this.own.map((m) => ({
          name: m.name,
          value: d.battle(m.setup.row === "front" ? 30033 : 30034),
        }));
      case "member":
        return this.own.map((m) => ({ name: m.name, value: d.item(m.setup.weapon) }));
      case "types":
        return this.types.map((t) => ({ name: d.battle(7 + t) }));
      case "weapon": {
        const m = this.member?.setup,
          type = this.types[this.cursor.types];
        return (
          m?.weapons
            .filter((id) => this.type(id) === type)
            .map((item) => ({ item, name: d.item(item), worn: item === m.weapon })) ?? []
        );
      }
    }
    return [];
  }
  private push(page: Page, row = 0) {
    this.path.push(page);
    this.row = row;
    if (!this.rows.length) {
      const name = this.member?.name ?? this.own[0]?.name ?? "";
      this.notice = this.data
        .battle(page === "types" ? 35 : 30036)
        .replace(/<(?:DEF_ART_)?ACTOR>/g, () => name)
        .replace(/<Cap>(.)/g, (_, letter: string) => letter.toUpperCase())
        .replaceAll("<1>", " ");
      this.path.pop();
    }
  }
  press(
    keys: number,
    repeat = false,
  ): BattleChange | ({ kind: "groupTactic" } & GroupTactic) | "close" | undefined {
    if (this.notice) {
      if (keys & (confirm | cancel)) this.notice = "";
      return;
    }
    if (keys & cancel) {
      if (this.path.length === 1) return "close";
      this.path.pop();
      return;
    }
    const rows = this.rows;
    if (keys & 240) {
      const across = !(keys & 192),
        step = keys & (across ? 32 : 64) ? -1 : 1;
      if (this.grid) {
        const col = Math.floor(this.row / 3),
          r = this.row % 3;
        this.row = across ? stepRow(col, step, 2, repeat) * 3 + r : col * 3 + stepRow(r, step, 3, repeat);
      } else if (!across) this.row = stepRow(this.row, step, rows.length, repeat);
      else if (rows.length > this.perPage) {
        const page = stepRow(Math.floor(this.row / 4), step, Math.ceil(rows.length / 4), repeat);
        this.row = Math.min(page * 4 + (this.row % 4), rows.length - 1);
      }
      return;
    }
    if (!(keys & confirm)) return;
    if (this.page === "misc") {
      this.push(
        this.row === 0 ? "tactics" : this.row === 1 ? (this.own.length > 1 ? "member" : "types") : "lineup",
      );
      return;
    }
    if (this.group) {
      if (!this.grid) {
        this.push("tactic");
        return;
      }
      const tactic = tactics[this.row];
      this.path.pop();
      if (tactic !== undefined && this.companions.some((m) => m.setup.tactic !== tactic))
        return { kind: "groupTactic", tactic };
      return;
    }
    const m = this.member;
    if (!m) return;
    const member = m.id;
    switch (this.page) {
      case "tactics":
        this.push("tactic", m.setup.tactic ?? 0);
        break;
      case "tactic": {
        const tactic = tactics[this.row];
        this.path.pop();
        if (tactic !== undefined && tactic !== m.setup.tactic) return { kind: "setTactics", member, tactic };
        break;
      }
      case "lineup":
        return { kind: "setLineup", member, row: m.setup.row === "front" ? "back" : "front" };
      case "member":
        this.push("types");
        break;
      case "types":
        this.push("weapon");
        break;
      case "weapon": {
        const item = rows[this.row]?.item;
        if (!item) return;
        this.path.pop();
        return item === m.setup.weapon
          ? { kind: "unequip", member, slot: "weapon" }
          : { kind: "equip", member, slot: "weapon", item };
      }
    }
  }
}
